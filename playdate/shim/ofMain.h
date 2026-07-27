// Mini-openFrameworks for the Playdate build.
//
// Drop-in replacement for the slice of oF 0.7.1 that the game code in
// ../src/game actually uses (surveyed: ~45 symbols). The game TUs are
// compiled UNMODIFIED against this header instead of the real ofMain.h:
//   * geometry   -> ofxShapeBatchRenderer (shim) -> flat-triangle rasterizer
//                   into an 8-bit framebuffer -> pdof_present() 2x2-Bayer
//                   dithers onto the 1-bit LCD (all via pd->graphics; no SDL)
//   * text       -> queued here, drawn with pd->graphics after the dither pass
//   * sound      -> pd->sound (FilePlayer for music, SamplePlayer for SFX)
//   * settings   -> ofxXmlSettings (shim) -> pd->file key=value store
// Everything game-side works in the original's fixed 768x480 logical space;
// the shim applies a fill (non-uniform-scale, no letterbox bars) transform
// onto the 400x240 LCD when it emits vertices/text (see pdof.cpp
// PDOF_SCALE_X/PDOF_SCALE_Y).
//
// No pd_api.h here: game TUs stay platform-clean; all backends live in
// pdof.cpp behind opaque pointers.
#pragma once

#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>

// ---------------------------------------------------------------- log levels
enum ofLogLevel {
    OF_LOG_VERBOSE,
    OF_LOG_NOTICE,
    OF_LOG_WARNING,
    OF_LOG_ERROR,
    OF_LOG_FATAL_ERROR,
    OF_LOG_SILENT,
};

void ofLog(ofLogLevel level, const char *fmt, ...);
void ofLog(ofLogLevel level, const std::string &msg);
void pdof_log(const std::string &msg);   // backend for the stream logger

// `ofLogNotice("tag") << a << b;` — accumulate, flush to the console on scope exit.
class ofLogNotice {
public:
    ofLogNotice() {}
    explicit ofLogNotice(const std::string &tag) { ss << "[" << tag << "] "; }
    template <typename T> ofLogNotice &operator<<(const T &v) { ss << v; return *this; }
    ~ofLogNotice() { pdof_log(ss.str()); }
private:
    std::ostringstream ss;
};

// ------------------------------------------------------------------ geometry
class ofVec3f {
public:
    float x, y, z;
    ofVec3f() : x(0), y(0), z(0) {}
    ofVec3f(float _x, float _y, float _z = 0) : x(_x), y(_y), z(_z) {}
    void set(float _x, float _y, float _z = 0) { x = _x; y = _y; z = _z; }
};
typedef ofVec3f ofPoint;

class ofRectangle {
public:
    float x, y, width, height;
    ofRectangle() : x(0), y(0), width(0), height(0) {}
    void set(float _x, float _y, float _w, float _h) { x = _x; y = _y; width = _w; height = _h; }
};

// ------------------------------------------------------------------- texture
// The GL build cached pre-rendered HUD strings in textures via print() +
// loadScreenData() (screen grab). Here a "texture" records the *text* that was
// just drawn instead of its pixels: loadScreenData() captures the last
// drawString() (and unqueues its on-screen draw), draw() re-queues it. The
// live HUD path (flag14845==0) never draws textures, so this is belt-and-braces.
#ifndef GL_RGB
#define GL_RGB 0x1907
#endif

class ofTexture {
public:
    std::string txt;        // captured text ("" = nothing)
    int   fontsize;         // captured font size class (1..5)
    float w, h;             // logical-space size, as reported to the game
    bool  allocated;
    ofTexture() : fontsize(1), w(0), h(0), allocated(false) {}
    void  allocate(int _w, int _h, int /*glFormat*/) { allocated = true; w = (float)_w; h = (float)_h; }
    bool  bAllocated() const { return allocated; }
    float getWidth()  const { return w; }
    float getHeight() const { return h; }
    void  clear() { allocated = false; txt.clear(); w = h = 0; }
    void  loadScreenData(int x, int y, int _w, int _h);   // pdof.cpp
    void  draw(float x, float y);                          // pdof.cpp
};

// ---------------------------------------------------------------------- font
// Backed by a Playdate system font chosen by pixel size (pdof.cpp). Metrics
// are converted back to the game's logical units so len()/hig() layout math
// is unchanged.
class ofTrueTypeFont {
public:
    void *lcdfont;          // LCDFont*, opaque here
    int   sizepx;           // requested logical pixel size
    ofTrueTypeFont() : lcdfont(0), sizepx(12) {}
    void  loadFont(std::string path, int size, bool antialiased = true,
                   bool fullCharSet = false, bool contours = false,
                   float simplify = 0.3f, int dpi = 0);
    void  setSpaceSize(float) {}
    void  setLetterSpacing(float) {}
    float stringWidth(std::string s);
    float stringHeight(std::string s);
    void  drawString(std::string s, float x, float y);   // y = baseline, logical
};

// --------------------------------------------------------------------- sound
class ofSoundPlayer {
public:
    void *player;           // FilePlayer* or SamplePlayer*, opaque
    void *sample;           // AudioSample* (SFX only)
    int   kind;             // 0 = not loaded, 1 = streamed file, 2 = sample
    bool  looping;
    ofSoundPlayer() : player(0), sample(0), kind(0), looping(false) {}
    void loadSound(std::string path, bool stream = false);
    void setLoop(bool b);
    void play();
    void stop();
    void setVolume(float v);
    void setPositionMS(int ms);
    int  getPositionMS();
};

void ofSoundSetVolume(float v);

// ------------------------------------------------------------------ app base
class ofMessage  { public: std::string message; };
class ofDragInfo { public: std::vector<std::string> files; };

class ofBaseApp {
public:
    ofBaseApp() : mouseX(0), mouseY(0) {}
    virtual ~ofBaseApp() {}
    virtual void setup() {}
    virtual void update() {}
    virtual void draw() {}
    virtual void exit() {}
    virtual void windowResized(int, int) {}
    virtual void keyPressed(int) {}
    virtual void keyReleased(int) {}
    virtual void mouseMoved(int, int) {}
    virtual void mouseDragged(int, int, int) {}
    virtual void mousePressed(int, int, int) {}
    virtual void mouseReleased(int, int, int) {}
    virtual void gotMessage(ofMessage) {}
    virtual void dragEvent(ofDragInfo) {}
    int mouseX, mouseY;
};

// Base-class stubs superhex.h's comment block mentions; harmless empties.
class ofBaseSoundInput  { public: virtual ~ofBaseSoundInput()  {} };
class ofBaseSoundOutput { public: virtual ~ofBaseSoundOutput() {} };

// -------------------------------------------------------------------- events
template <typename T> class ofEvent {};
template <typename Ev, typename Obj, typename Method>
inline void ofAddListener(Ev &, Obj *, Method) {}

// ------------------------------------------------------------ free functions
float ofRandom(float max);
float ofRandom(float min, float max);

template <typename T> std::string ofToString(const T &v) {
    std::ostringstream ss;
    ss << v;
    return ss.str();
}
// Explicit specializations (not overloads: several src/game/ call sites use
// explicit-template-argument syntax like ofToString<int>(x), which can only
// ever bind to a template — a plain non-template overload is invisible to
// that syntax and wouldn't be selected) for the only three types ever
// actually instantiated (int, char, std::string). <sstream>'s operator<<
// pulls in libstdc++'s locale/num_put facet machinery unconditionally (one
// generic path handles ALL numeric types, float included), which calls
// vsnprintf internally — dragging in newlib's dtoa (and its own internal
// assert()) even though nothing here ever streams a float. See
// playdate/src/pd_syscalls.c. These hand-rolled bodies avoid the C++ stream
// formatter entirely, so they can't pull any of that in; the primary
// template above is never actually instantiated for THIS build (kept only
// so a genuinely new type wouldn't hard-fail to compile) as long as every
// call site's argument type stays one of these three.
template <> inline std::string ofToString<int>(const int &v) {
    char buf[16];   // INT_MIN "-2147483648" + nul = 12 bytes
    char *p = buf + sizeof(buf);
    *--p = '\0';
    bool neg = v < 0;
    unsigned uv = neg ? (unsigned)(-(v + 1)) + 1u : (unsigned)v;  // no INT_MIN negation UB
    do { *--p = (char)('0' + uv % 10); uv /= 10; } while (uv);
    if (neg) *--p = '-';
    return std::string(p);
}
template <> inline std::string ofToString<char>(const char &v) { return std::string(1, v); }
template <> inline std::string ofToString<std::string>(const std::string &v) { return v; }
int ofToInt(const std::string &s);
std::vector<std::string> ofSplitString(const std::string &s, const std::string &delim);

std::string ofToDataPath(std::string path, bool absolute = false);
void ofDisableDataPath();

// The game's fixed logical space; the shim letterboxes it onto the LCD.
int ofGetWidth();
int ofGetHeight();
int ofGetScreenWidth();
int ofGetScreenHeight();

unsigned long ofGetElapsedTimeMillis();
float ofGetElapsedTimef();

void ofBackground(int r, int g, int b, int a = 255);
void ofSetColor(int r, int g, int b, int a = 255);
void ofRect(float x, float y, float w, float h);
void ofPushMatrix();
void ofPopMatrix();
void ofTranslate(float x, float y, float z = 0);
void ofScale(float sx, float sy, float sz = 1);

// window/system calls that have no Playdate meaning -> no-ops in pdof.cpp
void ofSetFrameRate(int fps);
void ofSetVerticalSync(bool on);
void ofSetWindowTitle(std::string title);
void ofSetWindowPosition(int x, int y);
void ofSetEscapeQuitsApp(bool q);
void ofToggleFullscreen();
void ofShowCursor();
void ofHideCursor();
void ofExit(int status = 0);
void ofLaunchBrowser(std::string url);
