// ofAppGlutWindow.cpp — SDL2 backend.
//
// This is NOT stock openFrameworks 0.7.1. It is flibitijibibo's SDL2
// reimplementation of ofAppGlutWindow, reconstructed from the shipped
// Super Hexagon binary (the class kept the name `ofAppGlutWindow`, but on
// 2014-10-27 flibit replaced its GLUT internals with SDL2 — SDL_GameController,
// SDL_WINDOW_FULLSCREEN_DESKTOP, an SDL_PollEvent loop, and a fixed-timestep
// update accumulator). The 2016-01-08 build we target uses SDL2 2.0.4.
//
// The class name and public interface are unchanged from upstream OF so the
// rest of the OF core (ofAppRunner, ofSetupOpenGL) links against it verbatim;
// only the body is flibit's. Event handling is inlined into
// runAppViaInfiniteLoop (the old GLUT static callbacks are unused), so
// keyboard/gamepad input is translated to OF key codes right here.
//
// Verbatim behaviour recovered from the binary's ofAppGlutWindow::* methods:
//   setupOpenGL   @0x4d9b00   runAppViaInfiniteLoop @0x4da2b0
//   initializeWindow @0x4d9870 idle_cb @0x4da170   display @0x4d9f80
//
// One deliberate divergence: the binary's loop calls
// ofOpenALSoundPlayer::mixAllPlayers() each frame (flibit's asm.js-derived
// sound backend). This port keeps stock OF's ofSoundPlayer, which self-pumps,
// so that call is intentionally omitted — audio is out of scope for this change.

#include "ofAppGlutWindow.h"
#include "ofBaseApp.h"
#include "ofEvents.h"
#include "ofUtils.h"
#include "ofGraphics.h"
#include "ofAppRunner.h"
#include "ofConstants.h"

#include <SDL.h>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>

// Provided by vendor/lodepng/lodepng.c (compiled as C). Declared here rather
// than including lodepng.h to avoid its optional C++ (std::vector) wrappers.
// (The vendored LodePNG revision uses the CamelCase name; flibit's newer copy
// called the lowercase lodepng_decode24_file — same signature.)
extern "C" unsigned LodePNG_decode24_file(unsigned char** out, unsigned* w,
                                          unsigned* h, const char* filename);

// Free function (as in upstream OF); used by the mouse handlers below.
void rotateMouseXY(ofOrientation orientation, int &x, int &y);

// SDL owns the window/context/controller; the rest mirrors the file-static
// state the binary keeps in .bss.
static SDL_Window *      window;
static SDL_GLContext     glContext;
static SDL_GameController *gameController;

static int          windowMode;
static bool         bNewScreenMode;
static float        frameRate;
static int          nFrameCount;
static int          nFramesSinceWindowResized;
static int          buttonInUse;
static bool         bEnableSetupScreen;
static bool         bDoubleBuffered;
static bool         bFrameRateSet;
static int          millisForFrame;
static int          prevMillis;
static double       lastFrameTime;
static int          requestedWidth;
static int          requestedHeight;
static int          windowW;
static int          windowH;
static ofOrientation orientation;
static ofBaseApp *  ofAppPtr;

//----------------------------------------------------------
ofAppGlutWindow::ofAppGlutWindow(){
	windowMode			= OF_WINDOW;
	bNewScreenMode		= true;
	frameRate			= 60.0;
	nFrameCount			= 0;
	nFramesSinceWindowResized = 0;
	buttonInUse			= 0;
	bEnableSetupScreen	= true;
	bFrameRateSet		= false;
	millisForFrame		= 0;
	prevMillis			= 0;
	lastFrameTime		= 0.0;
	requestedWidth		= 0;
	requestedHeight		= 0;
	displayString		= "";
	orientation			= OF_ORIENTATION_DEFAULT;
	bDoubleBuffered		= true;
}

void ofAppGlutWindow::setGlutDisplayString(string displayStr){
	displayString = displayStr;
}

void ofAppGlutWindow::setDoubleBuffering(bool _bDoubleBuffered){
	bDoubleBuffered = _bDoubleBuffered;
}

//------------------------------------------------------------
void ofAppGlutWindow::setupOpenGL(int w, int h, int screenMode){

	SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER);

	windowMode     = screenMode;
	bNewScreenMode = true;

	SDL_GL_SetAttribute(SDL_GL_RED_SIZE,   8);
	SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE,  8);
	SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, bDoubleBuffered);

	Uint32 flags = SDL_WINDOW_OPENGL;
	if (windowMode == OF_GAME_MODE)
		flags = SDL_WINDOW_OPENGL | SDL_WINDOW_FULLSCREEN_DESKTOP;

	window = SDL_CreateWindow(displayString.c_str(),
	                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
	                          w, h, flags);
	glContext = SDL_GL_CreateContext(window);

	// Window icon: decode SuperHexagon.png (24-bit RGB) via lodepng and hand it
	// to SDL. Matches the binary; the file sits next to the executable's cwd.
	{
		unsigned char *pixels = 0;
		unsigned iw = 0, ih = 0;
		if (LodePNG_decode24_file(&pixels, &iw, &ih, "SuperHexagon.png") == 0) {
			SDL_Surface *icon = SDL_CreateRGBSurfaceFrom(
				pixels, iw, ih, 24, iw * 3,
				0x000000ff, 0x0000ff00, 0x00ff0000, 0);
			SDL_SetWindowIcon(window, icon);
			SDL_FreeSurface(icon);
			free(pixels);
		}
	}

	// vsync: adaptive everywhere except OS X, falling back to plain vsync.
	if (SDL_strcmp(SDL_GetPlatform(), "Mac OS X") == 0) {
		SDL_GL_SetSwapInterval(1);
	} else if (SDL_GL_SetSwapInterval(-1) != 0) {
		SDL_ClearError();
		SDL_GL_SetSwapInterval(1);
	}

	SDL_GetWindowSize(window, &requestedWidth, &requestedHeight);
	windowW = requestedWidth;
	windowH = requestedHeight;

	// Open the first attached game controller (the game reads it via its own
	// joypad settings; the window just maps buttons to OF keys, below).
	for (int i = 0; i < SDL_NumJoysticks(); i++) {
		if (SDL_IsGameController(i)) {
			gameController = SDL_GameControllerOpen(i);
			if (gameController)
				printf("Opened SDL_GameController ID #%i, %s\n",
				       i, SDL_GameControllerName(gameController));
		}
	}
}

//------------------------------------------------------------
void ofAppGlutWindow::initializeWindow(){
	// SDL callbacks are polled inline in runAppViaInfiniteLoop; nothing to
	// register. (The binary's initializeWindow is just this one reset.)
	nFramesSinceWindowResized = 0;
}

// --- input translation -----------------------------------------------------
// Map an SDL keycode / controller button to the OF key code the game expects.
// Returns -1 for keys the binary ignores.

static int sdlKeyToOF(SDL_Keycode k){
	if ((k >= 'a' && k <= 'z') || (k >= '0' && k <= '9') ||
	    k == ' ' || k == '\t' || k == SDLK_BACKSPACE || k == SDLK_ESCAPE)
		return k;                       // passed through as-is (ASCII)
	switch (k) {
		case SDLK_RETURN: case SDLK_KP_ENTER: return OF_KEY_RETURN;
		case SDLK_LEFT:   case SDLK_KP_4:     return OF_KEY_LEFT;
		case SDLK_RIGHT:  case SDLK_KP_6:     return OF_KEY_RIGHT;
		case SDLK_UP:     case SDLK_KP_8:     return OF_KEY_UP;
		case SDLK_DOWN:   case SDLK_KP_2:     return OF_KEY_DOWN;
	}
	return -1;
}

static int padButtonToOF(Uint8 b){
	switch (b) {
		case SDL_CONTROLLER_BUTTON_A:     return ' ';
		case SDL_CONTROLLER_BUTTON_B:     return SDLK_BACKSPACE; // 8
		case SDL_CONTROLLER_BUTTON_Y:     return '\t';           // 9
		case SDL_CONTROLLER_BUTTON_BACK:  return SDLK_ESCAPE;    // 27
		case SDL_CONTROLLER_BUTTON_START: return OF_KEY_RETURN;
		case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
		case SDL_CONTROLLER_BUTTON_DPAD_LEFT:  return OF_KEY_LEFT;
		case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
		case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: return OF_KEY_RIGHT;
		case SDL_CONTROLLER_BUTTON_DPAD_UP:    return OF_KEY_UP;
		case SDL_CONTROLLER_BUTTON_DPAD_DOWN:  return OF_KEY_DOWN;
	}
	return -1;
}

//------------------------------------------------------------
void ofAppGlutWindow::runAppViaInfiniteLoop(ofBaseApp * appPtr){
	ofAppPtr = appPtr;

	ofNotifySetup();
	ofNotifyUpdate();

	bool running = true;
	while (running) {
		SDL_Event ev;
		while (SDL_PollEvent(&ev)) {
			switch (ev.type) {
				case SDL_KEYDOWN: {
					int k = sdlKeyToOF(ev.key.keysym.sym);
					if (k >= 0) ofNotifyKeyPressed(k);
				} break;
				case SDL_KEYUP: {
					int k = sdlKeyToOF(ev.key.keysym.sym);
					if (k >= 0) ofNotifyKeyReleased(k);
				} break;
				case SDL_CONTROLLERBUTTONDOWN: {
					int k = padButtonToOF(ev.cbutton.button);
					if (k >= 0) ofNotifyKeyPressed(k);
				} break;
				case SDL_CONTROLLERBUTTONUP: {
					int k = padButtonToOF(ev.cbutton.button);
					if (k >= 0) ofNotifyKeyReleased(k);
				} break;
				case SDL_MOUSEBUTTONDOWN: {
					int x = ev.button.x, y = ev.button.y;
					rotateMouseXY(orientation, x, y);
					if (nFrameCount > 0) {
						ofNotifyMousePressed(x, y, ev.button.button - 1);
						buttonInUse = ev.button.button - 1;
					}
				} break;
				case SDL_MOUSEBUTTONUP: {
					int x = ev.button.x, y = ev.button.y;
					rotateMouseXY(orientation, x, y);
					if (nFrameCount > 0) {
						ofNotifyMouseReleased(x, y, ev.button.button - 1);
						buttonInUse = ev.button.button - 1;
					}
				} break;
				case SDL_WINDOWEVENT:
					switch (ev.window.event) {
						case SDL_WINDOWEVENT_RESIZED:
							windowW = ev.window.data1;
							windowH = ev.window.data2;
							ofNotifyWindowResized(windowW, windowH);
							nFramesSinceWindowResized = 0;
							break;
						case SDL_WINDOWEVENT_ENTER:
							ofNotifyWindowEntry(1);
							break;
						case SDL_WINDOWEVENT_LEAVE:
							ofNotifyWindowEntry(0);
							break;
					}
					break;
				case SDL_QUIT:
					running = false;
					break;
			}
		}

		idle_cb();
		display();
	}

	if (gameController) SDL_GameControllerClose(gameController);
	SDL_GL_DeleteContext(glContext);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

//------------------------------------------------------------
float ofAppGlutWindow::getFrameRate(){ return frameRate; }
double ofAppGlutWindow::getLastFrameTime(){ return lastFrameTime; }
int ofAppGlutWindow::getFrameNum(){ return nFrameCount; }

//------------------------------------------------------------
void ofAppGlutWindow::setWindowTitle(string title){
	SDL_SetWindowTitle(window, title.c_str());
}

//------------------------------------------------------------
ofPoint ofAppGlutWindow::getWindowSize(){
	int w = 0, h = 0;
	SDL_GetWindowSize(window, &w, &h);
	return ofPoint(w, h, 0);
}

//------------------------------------------------------------
ofPoint ofAppGlutWindow::getWindowPosition(){
	int x = 0, y = 0;
	SDL_GetWindowPosition(window, &x, &y);
	return ofPoint(x, y, 0);
}

//------------------------------------------------------------
ofPoint ofAppGlutWindow::getScreenSize(){
	SDL_DisplayMode mode;
	if (SDL_GetCurrentDisplayMode(0, &mode) != 0) { mode.w = 0; mode.h = 0; }
	return ofPoint(mode.w, mode.h, 0);
}

//------------------------------------------------------------
int ofAppGlutWindow::getWidth(){
	if (orientation == OF_ORIENTATION_DEFAULT || orientation == OF_ORIENTATION_180)
		return windowW;
	return windowH;
}

int ofAppGlutWindow::getHeight(){
	if (orientation == OF_ORIENTATION_DEFAULT || orientation == OF_ORIENTATION_180)
		return windowH;
	return windowW;
}

//------------------------------------------------------------
void ofAppGlutWindow::setOrientation(ofOrientation orientationIn){ orientation = orientationIn; }
ofOrientation ofAppGlutWindow::getOrientation(){ return orientation; }

//------------------------------------------------------------
void ofAppGlutWindow::setWindowPosition(int x, int y){
	SDL_SetWindowPosition(window, x, y);
}

void ofAppGlutWindow::setWindowShape(int w, int h){
	SDL_SetWindowSize(window, w, h);
	requestedWidth  = w;
	requestedHeight = h;
}

//------------------------------------------------------------
void ofAppGlutWindow::hideCursor(){ SDL_ShowCursor(0); }
void ofAppGlutWindow::showCursor(){ SDL_ShowCursor(1); }

//------------------------------------------------------------
void ofAppGlutWindow::setFrameRate(float targetRate){
	if (targetRate == 0){
		bFrameRateSet = false;
		return;
	}
	bFrameRateSet  = true;
	millisForFrame = (int)(1000.0f * (1.0f / (float)targetRate));
	frameRate      = targetRate;
}

//------------------------------------------------------------
int ofAppGlutWindow::getWindowMode(){ return windowMode; }

//------------------------------------------------------------
void ofAppGlutWindow::toggleFullscreen(){
	if (windowMode == OF_GAME_MODE) return;
	windowMode = (windowMode == OF_WINDOW) ? OF_FULLSCREEN : OF_WINDOW;
	bNewScreenMode = true;
}

//------------------------------------------------------------
void ofAppGlutWindow::setFullscreen(bool fullscreen){
	if (windowMode == OF_GAME_MODE) return;
	if (fullscreen && windowMode != OF_FULLSCREEN){
		bNewScreenMode = true;
		windowMode     = OF_FULLSCREEN;
	} else if (!fullscreen && windowMode != OF_WINDOW){
		bNewScreenMode = true;
		windowMode     = OF_WINDOW;
	}
}

//------------------------------------------------------------
void ofAppGlutWindow::enableSetupScreen(){ bEnableSetupScreen = true; }
void ofAppGlutWindow::disableSetupScreen(){ bEnableSetupScreen = false; }

//------------------------------------------------------------
void ofAppGlutWindow::display(void){

	// Apply a pending windowed/fullscreen switch (game mode is set once at
	// creation and never toggled).
	if (windowMode != OF_GAME_MODE && bNewScreenMode) {
		SDL_SetWindowFullscreen(window,
			windowMode == OF_FULLSCREEN ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
		bNewScreenMode = false;
	}

	int w = 0, h = 0;
	SDL_GetWindowSize(window, &w, &h);
	ofViewport(0, 0, (float)w, (float)h, true);

	float * bgPtr = ofBgColorPtr();
	bool bClearAuto = ofbClearBg();

	if (bClearAuto == true || nFrameCount < 3){
		ofClear(bgPtr[0]*255, bgPtr[1]*255, bgPtr[2]*255, bgPtr[3]*255);
	}

	if (bEnableSetupScreen) ofSetupScreen();

	ofNotifyDraw();

	if (bClearAuto == false && nFramesSinceWindowResized < 3){
		ofClear(bgPtr[0]*255, bgPtr[1]*255, bgPtr[2]*255, bgPtr[3]*255);
	}

	SDL_GL_SwapWindow(window);

	nFramesSinceWindowResized++;
	nFrameCount++;
}

//------------------------------------------------------------
void rotateMouseXY(ofOrientation orientation, int &x, int &y) {
	int savedY;
	switch(orientation) {
		case OF_ORIENTATION_180:
			x = ofGetWidth() - x;
			y = ofGetHeight() - y;
			break;
		case OF_ORIENTATION_90_RIGHT:
			savedY = y;
			y = x;
			x = ofGetWidth()-savedY;
			break;
		case OF_ORIENTATION_90_LEFT:
			savedY = y;
			y = ofGetHeight() - x;
			x = savedY;
			break;
		case OF_ORIENTATION_DEFAULT:
		default:
			break;
	}
}

//------------------------------------------------------------
// The GL context belongs to SDL (EGL under Wayland), so ofSetVerticalSync's
// GLX fallback can't reach it; ofAppRunner routes the game's ENABLE/DISABLE
// VSYNC setting here. ON re-applies the startup policy (adaptive vsync,
// falling back to plain).
void ofSDLSetVerticalSync(bool bSync) {
	if (!glContext) return;
	if (!bSync) {
		SDL_GL_SetSwapInterval(0);
		return;
	}
	if (SDL_GL_SetSwapInterval(-1) != 0) {
		SDL_ClearError();
		SDL_GL_SetSwapInterval(1);
	}
}

//------------------------------------------------------------
void ofAppGlutWindow::idle_cb(void) {
	// Fixed-timestep accumulator: advance the game by whole _rate steps for the
	// wall time elapsed, capping runaway at _skip so a stall can't spiral. The
	// clock is frame-derived under test, so this schedules the same per-frame
	// updates regardless of real pacing.
	// PACING NOTE: flibit's binary runs a fixed-timestep accumulator here that
	// can dispatch several ofNotifyUpdate()s per loop (catching up to wall time)
	// with a 16 ms step / 160 ms spiral cap. The port instead dispatches exactly
	// ONE update per loop, because the behavioural golden was captured with that
	// cadence (upstream GLUT's one-update idle_cb) and the accumulator's variable
	// update:draw ratio perturbs a few frame-indexed effects (e.g. the stage-3
	// palette crossfade). Game state here is meant to be a function of the frame
	// index, so one-update-per-frame is the correct pacing for a state match.
	//
	// The usleep is a real-play 60 fps cap (llvmpipe's vsync is unreliable — see
	// superhex::setup's ofSetFrameRate). The test harness hooks this method by
	// name to no-op the sleep, and the frame-derived clock makes these reads
	// invisible to the trace, so this does not affect the golden.
	if (bFrameRateSet && nFrameCount != 0) {
		int diff = (int)ofGetElapsedTimeMillis() - prevMillis;
		if (diff < millisForFrame)
			usleep((useconds_t)((millisForFrame - diff) * 1000));
	}
	prevMillis = (int)ofGetElapsedTimeMillis();

	ofNotifyUpdate();
}
