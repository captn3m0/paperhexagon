// Super Hexagon `superhex` — the ofBaseApp driver. Port-only (see PORT.md):
// approximate, compiling C++ reconstructed from the disassembly of main()
// (0x410590, fully inlined ctor) and ~superhex() (0x467c60/0x468090). Not
// part of the byte-matching corpus, so no ordering/matching constraints.
#include "superhex.h"
#include "ofMain.h"
#include "ofxShapeBatchRenderer.h"
#include "gameclass.h"
#include "graphicsclass.h"
#include "musicclass.h"
#include "helpclass.h"
#include "deviceclass.h"
#include <cstring>
#include <cmath>
#include <new>
#include <string>

superhex::superhex() : _gc(), _gfx(), _music(), _help(), _device() {
    memset(_tail, 0, sizeof(_tail));
    for (int i = 0; i < 100; i++)
        *(int *)(_tail + (0x3e930 - 0x3e220) + 4 * i) = -1;
    *(double *)(_tail + (0x3ecc8 - 0x3e220)) = 0.4;
}

superhex::~superhex() {
    // sub-objects destroyed implicitly in reverse declaration order.
}

extern float startTime;
float startTime;

// ---- secret-ending exact-replay (movie/validation TOOL — off by default) -----
// The shipped ending GENERATES itself: seeded identically, the port reproduces
// the original's ofRandom wall layouts + rotation + polygon morph on its own
// (secret_ending_schedule.inc + the ENDING_SEED hook in superhex_gamelogic.cpp),
// so nothing is injected. This block is a separate diagnostic that OVERRIDES the
// generated walls/rotation each ending frame with an exact arrangement captured
// from the original binary — only useful for a frame-identical colour-vs-1-bit
// side-by-side. Compile it in with -DPLAYAGON_ENDING_REPLAY; then set
// ENDING_REPLAY=<file> at runtime to activate. Never built for the Playdate
// device (arm-none-eabi/newlib has no filesystem — fopen would break the link on
// _open). Line format: "<ef> <rot> <scam> <coff> <sdiv> <p144> s,d,w s,d,w ...".
#if defined(PLAYAGON_ENDING_REPLAY) && !defined(TARGET_PLAYDATE)
#define ENDING_REPLAY_TOOL 1
#include <cstdio>
#include <cstdlib>
#include <vector>
extern int g_ending_frame;   // defined in secret_ending_schedule.inc
namespace {
struct EndSample { int ef; int rot; int scam; int coff; int sdiv; int p144; std::vector<int> w; };
std::vector<EndSample> g_replay;
int g_replay_loaded = 0;
void load_ending_replay() {
    g_replay_loaded = 1;
    const char *path = getenv("ENDING_REPLAY");
    if (!path) return;
    FILE *f = fopen(path, "r");
    if (!f) return;
    char line[8192];
    while (fgets(line, sizeof line, f)) {
        EndSample s; char *p = line;
        s.ef = (int)strtol(p, &p, 10);
        s.rot = (int)strtol(p, &p, 10);
        s.scam = (int)strtol(p, &p, 10);
        s.coff = (int)strtol(p, &p, 10);
        s.sdiv = (int)strtol(p, &p, 10);
        s.p144 = (int)strtol(p, &p, 10);
        while (*p) {
            char *q = p;
            int side = (int)strtol(p, &p, 10);
            if (p == q) break;
            if (*p == ',') p++; else break;
            int dist = (int)strtol(p, &p, 10);
            if (*p == ',') p++; else break;
            int wid = (int)strtol(p, &p, 10);
            s.w.push_back(side); s.w.push_back(dist); s.w.push_back(wid);
        }
        g_replay.push_back(s);
    }
    fclose(f);
}
}  // namespace
#endif

void superhex::setup() {
    gameclass *gc = (&_gc);

    ofDisableDataPath();
    /* Deliberate deviation from the original disassembly: the original never
       calls ofSetFrameRate() anywhere (checked main()/setup()/prepareGame()
       disasm) and relies entirely on vsync to pace the ~60fps-per-frame game
       logic (every timer in gamelogic()/gameinput() assumes one tick == one
       frame at that rate). vsync alone doesn't reliably throttle in this
       environment, so without a cap every frame-based timer (flashes,
       countdowns, wave cadence) runs far faster than intended. This is the
       one place PORT.md's "approximate C" allows adding something the
       original didn't have. */
    ofSetFrameRate(60);
    ofBackground(0, 0, 0, 0xff);
    ofSetWindowTitle("Super Hexagon");

    int screenH = ofGetScreenHeight();
    int screenW = ofGetScreenWidth();
    ofSetWindowPosition(screenW / 2 - 0x180, screenH / 2 - 0xf0);
    ofSetEscapeQuitsApp(false);

    /* SCOPE-CUT: score/settings — original re-saves gameclass::savesettings()
       twice here (a one-time vsync-setting migration via disk IO); the disk
       write is skipped, the in-memory flag update is kept. */
    int vsyncFlag = _gc.field_c1a8;
    if (vsyncFlag == 1) {
        ofSetVerticalSync(true);
        vsyncFlag = 0;
    }
    if (vsyncFlag == 0)
        ofSetVerticalSync(_gc.field_c1a4 == 1);

    startTime = (float)ofGetElapsedTimeMillis();
    (&_help)->init();

    // Music restored (orig 0x467ab8): load the 6 streamed tracks + 16 SFX,
    // then apply the mute settings — byte @+0x3e120 (mute flag) or
    // soundenabled==0 (gc+0xc, read as this+0x24) zero the global volume.
    {
        musicclass *mc = (&_music);
        mc->loadmusic();
        mc->stop();
        if (_music.effectsmuted != 0)
            ofSoundSetVolume(0.0f);
        else if (_gc.soundenabled == 0)
            ofSoundSetVolume(0.0f);
    }

    (_gc.field_a4) = 0;
    gc->start(_music);
    _gc.field_38 = 2;
    (_gc.splash_fade_active) = 1;
    (_gc.splash_fade_timer) = 45;

    prepareGame();
    // Boot to the title (curstage=-1, as the ctor sets) — the original renders
    // the spinning title hexagon there. No synthetic play state (see oracle
    // findings: forcing curstage=0/changetostage took the wrong geometry path).
}

void superhex::update() {
    gameinput();
    gamelogic();
    (&_help)->updateglow();
    (&_music)->processmusic();
    if ((*(_tail + 0x3ee)) != 0)
        (*(_tail + 0x3ec)) = 0;
}

void superhex::draw() {
    (*(unsigned int *)(_tail + 0xab0)) =
        (unsigned int)ofGetElapsedTimeMillis();
    gamerender();
}

void superhex::exit() {
    // Persist settings on quit (orig behaviour). savesettings() is implemented
    // (writes settings.dat via ofxXmlSettings); readsettings() loads it at boot.
    _gc.savesettings();
}

void superhex::windowResized(int w, int h) {
    ofLog(OF_LOG_NOTICE, "windowResized(%d, %d)", w, h);
    if (_gc.fullscreen != 0) {
        // Game fullscreen: project natively at the real resolution, like the
        // original (screen-based sx/sy/ox/oy + transformflag draws) — text is
        // rasterised at the scaled font sizes instead of being upscaled from
        // the 768x480 frame, so glyph edges stay crisp. Fonts were last built
        // by updategraphicsmode BEFORE the mode switch landed (stale sy);
        // rebuild them now that the true size is known.
        _gfx.setwindowsize(_device, 1, w, h);
        _gfx.updategraphicsmode(_gc, false);
        return;
    }
    // PORT: windowed, the game renders in a fixed 768x480 logical space (its
    // 3D scene is pre-projected to those pixel coordinates; the 2D
    // getcoorx/getcoory are identity). The shipped game forced the window back
    // to 768x480 here, which a compositor that fullscreens the window itself
    // (sway/wlroots) ignores, leaving the scene in a 768x480 corner. Instead
    // we keep the native logical size and let gamerender() letterbox-scale the
    // whole frame to the actual framebuffer, so any window size fills
    // correctly and uniformly.
    _gfx.setwindowsize(_device, 1, 768, 480);
    if (_gfx.fontsizes[0] != 0xc)      // returning from fullscreen-scaled fonts
        _gfx.updategraphicsmode(_gc, false);
}

// Route an OF key event into the game's keystate blob. The game reads the four
// arrow keys at fixed slots (_tail+0x168..0x16b = LEFT/UP/RIGHT/DOWN); map OF's
// arrow key *constants* there, so steering is correct whatever numeric value the
// OF version assigns them (0x164.. on GLUT-era OF, 0xe00C.. on OF 0.12/GLFW).
// Every other key the game reads is ASCII and stored by its own code (< 2740,
// which fits the blob). On Playdate the shim feeds the small legacy codes
// directly, so the arrow switch is desktop-only.
static void setkeydown(char *tail, int key, char v) {
#ifndef PLAYAGON_PLAYDATE
    switch (key) {
    case OF_KEY_LEFT:  tail[0x168] = v; return;
    case OF_KEY_UP:    tail[0x169] = v; return;
    case OF_KEY_RIGHT: tail[0x16a] = v; return;
    case OF_KEY_DOWN:  tail[0x16b] = v; return;
    default: break;
    }
#endif
    if (key >= 0 && 0x3e224 + key < 0x3ecd8)   // in-bounds ASCII/other keys
        tail[0x4 + key] = v;
}
void superhex::keyPressed(int key)  { setkeydown(_tail, key, 1); }
void superhex::keyReleased(int key) { setkeydown(_tail, key, 0); }
void superhex::mouseMoved(int x, int y) {}
void superhex::mouseDragged(int x, int y, int button) {}
void superhex::mousePressed(int x, int y, int button) {
    if (button <= 4)
        (*(_tail + 0x0 + (button))) = 1;
    (*(_tail + 0x3ed)) = 1;
}
void superhex::mouseReleased(int x, int y, int button) {
    (*(_tail + 0x0)) = 0;
    (*(_tail + 0x1)) = 0;
    (*(_tail + 0x2)) = 0;
    (*(_tail + 0x3)) = 0;
    (*(_tail + 0x3ed)) = 0;
}
void superhex::gotMessage(ofMessage msg) {}
void superhex::dragEvent(ofDragInfo dragInfo) {}

void superhex::prepareGame() {
    graphicsclass *gfx = (&_gfx);
    deviceclass   *dev = (&_device);
    gameclass     *gc  = (&_gc);

    ofLog(OF_LOG_NOTICE, "prepareGame()");

    _device.width = 0x300;  // dev->width  default 768
    _device.height = 0x1e0;  // dev->height default 480
    dev->init(0, 0);
    gfx->init(*dev);

    (_gc.field_5538) = _gfx.center_x;

    static int gfxResume = 0;
    if (gfxResume == 0) {
        gfx->setpal(100, true);
        gfxResume = 1;
    } else {
        gfx->setpal((_gfx._pad3[0]), false);
    }

    int gfxW = _gfx.design_w;
    int gfxH = _gfx.design_h;
    _device.width = gfxW;
    (_gc._p_5504[0]) = gfxW;
    _device.height = gfxH;
    _gc.field_5508 = gfxH;
    // PORT DEVIATION: the faithful call is setwindowsize(*dev, 0, 0, 0), whose
    // param2==0 path sizes the 3D projection to the whole SCREEN
    // (ofGetScreenWidth/Height). That's right for the fullscreen original, but
    // this port runs in a 768x480 window, so a screen-sized projection throws
    // the entire 3D scene off the window (hexagon lands near screen-centre,
    // far outside the viewport). Project for the actual window instead.
    gfx->setwindowsize(*dev, 1, ofGetWidth(), ofGetHeight());

    // gameclass keeps a working copy of deviceclass's default control-name
    // strings (gameclass-relative +0x5458, raw offset here since
    // gameclass.h doesn't name this tail region); gameinput's SCOPE-CUT
    // menu-text logic reads it later, but the copy itself is unconditional.
    for (int i = 0; i < 20; i++)
        _gc.levelnames[i].assign(_device.text[i]);
    (_gc._p_54f8[0]) = _device.devicemode;
    _gc.graphicsmode = _device.deviceparam;

    gc->initfov();

    (_gc.field_1c) = gfxW;
    (_gc.field_20) = gfxH;
    gfx->updategraphicsmode(*gc, false);

    if (_gc.fullscreen != 0)
        ofToggleFullscreen();

    (_gfx._pad8a[0]) = 1;
}
void superhex::gamerender() {
    helpclass     *hc  = (&_help);
    graphicsclass *gfx = (&_gfx);
    gameclass     *gc  = (&_gc);

    // Warm the HUD text cache once per graphics-mode change (original
    // 0x46348d). Restored from an early SCOPE-CUT: without it gametext[]
    // stays empty, so every len(gametext[i]) HUD box collapses to its pad
    // width — most visibly the flashing NEW RECORD banner, whose backing
    // box came out 30px wide under 330px of text.
    if ((_gfx._pad8a[0]) != 0)
        gfx->precache(*hc);
    if (gc->start_pulse > 0) {
        int v = 0xff - hc->glow;
        (_gc._p1c[0]) = v;
        gfx->updatepal(v);
    }
    if ((_gc.whiteout_timer) > 0)
        gfx->flashlight();

    if (_gc.curstage == 4) {
#ifdef ENDING_REPLAY_TOOL
        // Diagnostic override (see -DPLAYAGON_ENDING_REPLAY above): stamp the
        // captured original arrangement over the port's generated ending.
        if (!g_replay_loaded) load_ending_replay();
        for (size_t k = 0; k < g_replay.size(); k++) {
            if (g_replay[k].ef != g_ending_frame) continue;
            EndSample &s = g_replay[k];
            gc->clearenemies();
            for (size_t i = 0; i + 2 < s.w.size(); i += 3)
                gc->spawnwall(s.w[i], s.w[i + 1], s.w[i + 2], 0);
            _gc.scene_rotation = s.rot;              // rotation
            _gc.start_camera = s.scam;         // zoom base
            _gc.camera_offset = s.coff;        // zoom pulse (the beat "breathing")
            _gc.start_divisor = s.sdiv;        // polygon side count (hexagon/pentagon/square morph)
            _gc._p_144[0] = s.p144;            // angle per side (follows the morph)
            break;
        }
#endif
        gfx->compose3dframe_ending(*gc, *hc);
    } else
        gfx->compose3dframe(*gc, *hc);
    gc->transformscene(*gfx);

    int total = _gc.field_5418 +
                _gc.field_541c +
                _gc.field_5420;
    // Defensive: the per-vertex arrays hold 300 entries and the original scene
    // runs right up against that. Clamp so a heavy frame degrades (drops a few
    // trailing verts) instead of walking off the array — never a crash.
    if (total > 300) total = 300;
    _gfx.vcount = 0;
    _gfx.index_count = 0;
    _gc.field_542c = total;
    for (int i = 0; i < total; i++) {
        int idx = _gc.lastflags[i];
        int x   = _gc.screenx[i];
        int y   = _gc.screeny[i];
        // idx is a palette index into light_r/g/b[10]; culled-wall slots can leave
        // an unset (garbage) flag, so treat anything out of range as "no colour".
        if (idx < 0 || idx >= 10)
            gfx->addvertex(x, y, 0, 0, 0, 0);
        else
            gfx->addvertex(x, y, 0, gfx->light_r[idx], gfx->light_g[idx], gfx->light_b[idx]);
    }

    ofBackground(gfx->light_r[0], gfx->light_g[0], gfx->light_b[0], 0xff);
    ofxShapeBatchRenderer *sbr = _gfx.batch;
    sbr->clear();

    // PORT: in WINDOWED mode everything below draws in the fixed 768x480
    // logical space. When the real framebuffer is larger (a compositor-
    // fullscreened window under sway/wlroots), letterbox-scale the whole
    // frame to fill it, aspect-preserved and centred, so the scene, shapes
    // and HUD all scale together (the background clear above already covers
    // the full window, so it shows through as the letterbox border). At
    // 768x480 the scale is 1. In GAME fullscreen this must stay OFF: the
    // original's transformflag path already projects every draw natively via
    // gfx sx/sy/ox/oy (windowResized feeds it the real size), and stacking
    // the frame upscale on top would double-transform — and blur the text
    // that fullscreen re-rasterises at scaled font sizes.
    const double LOGW = 768.0, LOGH = 480.0;
    double winW = ofGetWidth(), winH = ofGetHeight();
    double fitScale = winW / LOGW; if (winH / LOGH < fitScale) fitScale = winH / LOGH;
    bool doScale = _gc.fullscreen == 0 &&
                   fitScale > 0.0 && (winW != LOGW || winH != LOGH);
    if (doScale) {
        ofPushMatrix();
        ofTranslate((float)((winW - LOGW * fitScale) * 0.5),
                    (float)((winH - LOGH * fitScale) * 0.5));
        ofScale((float)fitScale, (float)fitScale);
    }

    if (_gc.curstage == 4) {
        gfx->draw3dscene_ending(*gc);
        sbr->draw();
        // GAME COMPLETE screen (special_screen==2): draw the CONGRATULATIONS /
        // GAME COMPLETE results HUD over the ending scene. The main ending
        // (551c==3) stays HUD-free.
        if (_gc.special_screen == 2) {
            gc->drawgui_shapes(*gfx, *hc);
            sbr->draw();
            gc->drawgui_text(*gfx, *hc);
        }
    } else {
        gfx->draw3dscene(*gc);
        if ((_gc.whiteout_timer) < 1) {
            gc->drawgui_shapes(*gfx, *hc);
            sbr->draw();
            // HUD/menu text: the real C++ hand-port (orig call @0x4634e4,
            // right after the shape batch flush).
            gc->drawgui_text(*gfx, *hc);
        }
    }

    if (doScale)
        ofPopMatrix();

    ofSetColor(0, 0, 0);
    if (_gc.fullscreen == 0)
        return;

    // Letterbox bars when the window aspect ratio doesn't match the game's.
    double barTop  = _gfx.oy;
    double barSide = _gfx.ox;
    int fullW = _gfx.winw;
    int fullH = _gfx.winh;
    float x, y, w, h;
    if (barTop > 0.0) {
        ofRect(0.0f, 0.0f, (float)fullW, (float)barTop);
        x = 0.0f; w = (float)fullW; h = (float)barTop;
        y = (float)(fullH - barTop);
    } else {
        if (barSide <= 0.0) return;
        ofRect(0.0f, 0.0f, (float)barSide, (float)fullH);
        y = 0.0f; h = (float)fullH; w = (float)barSide;
        x = (float)(fullW - barSide);
    }
    ofRect(x, y, w, h);
}
void superhex::generickeypoll() {
    // Consolidated input flags (0x3d..0x44): up, down, left, right, confirm,
    // (unused here), clear/esc, tab -- each ORs together its arrow/WASD/alt
    // key bindings, keyed off the raw keystate array built by keyPressed().
    for (int i = 0; i < 8; i++)   // _gc.assigned[] is at superhex+0x3d
        _gc.assigned[i] = 0;

    if ((*(_tail + 0x168)) || (*(_tail + 0x45)) || (*(_tail + 0x65)))  // LEFT/A/a
        _gc.assigned[2] = 1;
    if ((*(_tail + 0x16a)) || (*(_tail + 0x48)) || (*(_tail + 0x68)) ||
        (*(_tail + 0x50)) || (*(_tail + 0x70)))  // RIGHT/D/d/L/l
        _gc.assigned[3] = 1;
    if ((*(_tail + 0x169)) || (*(_tail + 0x5b)) || (*(_tail + 0x7b)))  // UP/W/w
        _gc.assigned[0] = 1;
    if ((*(_tail + 0x16b)) || (*(_tail + 0x57)) || (*(_tail + 0x78)))  // DOWN/S/t
        _gc.assigned[1] = 1;
    if ((*(_tail + 0x5e)) || (*(_tail + 0x24)) || (*(_tail + 0x5a)) ||
        (*(_tail + 0x11)))  // Z/SPACE/V/RETURN
        _gc.assigned[4] = 1;
    if ((*(_tail + 0x1f)))  // ESC
        _gc.assigned[6] = 1;
    if ((*(_tail + 0xd)))  // TAB
        _gc.assigned[7] = 1;

    if ((*(_tail + 0x3ed))) {  // any mouse button down
        if (!(*(_tail + 0x0))) {
            if ((*(_tail + 0x2)))
                _gc.assigned[3] = 1;
            else if ((*(_tail + 0x1)))
                _gc.assigned[6] = 1;
        } else if (!(*(_tail + 0x2))) {
            _gc.assigned[2] = 1;
        } else {
            _gc.assigned[4] = 1;
        }
    }

    /* SCOPE-CUT: settings — control-remap capture (this+0xb1 "waiting for a
       key to bind" mode): the original waits for any key/mouse press here,
       reassigns a control-name string via gameclass::assigncontrol() and
       calls gameclass::savesettings() (disk IO). Unreachable without the
       SCOPE-CUT settings/remap menu, and out of scope even if it were. */

    // this+0x5510 (gameclass's copy of deviceclass::devicemode) == 1 selects
    // touch-UI menu-hover/credits-URL handling; this port only ever runs
    // devicemode 0 (desktop/keyboard, see prepareGame()), so that whole
    // branch is unreachable and omitted (SCOPE-CUT: touch UI / menu-text).

    if (_gc.await_key_release) {
        if (!(_gc.assigned[4] || _gc.assigned[3] || _gc.assigned[2] || _gc.assigned[5] ||
              _gc.assigned[1] || _gc.assigned[0] || _gc.assigned[6])) {
            _gc.await_key_release = 0;
        } else {
            _gc.assigned[4] = 0;
            _gc.assigned[5] = 0;
            _gc.assigned[0] = 0;
            _gc.assigned[1] = 0;
            _gc.assigned[2] = 0;
            _gc.assigned[3] = 0;
            _gc.assigned[6] = 0;
        }
    }
}
