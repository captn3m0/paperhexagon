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

static inline char *raw(superhex *self, long off) {
    return reinterpret_cast<char *>(self) + off;
}

superhex::superhex() {
    // main() memsets the whole 0x3ecd8-byte object before running any ctor;
    // our _m blob starts at +0x18, matching everything past the two vptrs +
    // ofBaseApp's mouseX/mouseY (already zeroed by ofBaseApp's own ctor).
    memset(_m, 0, sizeof(_m));

    new (raw(this, 0x18))    gameclass();
    new (raw(this, 0xc1d8))  graphicsclass();
    new (raw(this, 0x20a20)) musicclass();
    // helpclass: sintable (0x3e128) + costable (0x3e140), both empty
    // std::vector<double> until helpclass::init() (called from setup())
    // fills them; glow/glow_counter/glow_dir already 0 from the memset.
    new (raw(this, 0x3e128)) helpclass();
    // deviceclass: 20 default-constructed control-name strings + mode/
    // param/width/height ints, all value-initialised (matches the 20-qword
    // 0xbabbb8 store loop + explicit zeroing seen in main()'s inlined ctor).
    new (raw(this, 0x3e170)) deviceclass();

    // int[100] at +0x3e930 initialised to -1 (everything else in the tail
    // POD region is already correctly zero from the memset above).
    for (int i = 0; i < 100; i++)
        *reinterpret_cast<int *>(raw(this, 0x3e930 + 4 * i)) = -1;

    *reinterpret_cast<double *>(raw(this, 0x3ecc8)) = 0.4;
}

superhex::~superhex() {
    reinterpret_cast<deviceclass *>(raw(this, 0x3e170))->~deviceclass();
    reinterpret_cast<helpclass *>(raw(this, 0x3e128))->~helpclass();

    // SCOPE-CUT: music. The original inlines musicclass's own cleanup
    // (2 ofSoundPlayer arrays) directly into ~superhex(); we deliberately do
    // NOT call musicclass::~musicclass() here, matching the original — the
    // members are left unfreed, harmless at process exit.

    reinterpret_cast<graphicsclass *>(raw(this, 0xc1d8))->~graphicsclass();
    reinterpret_cast<gameclass *>(raw(this, 0x18))->~gameclass();
}

extern float startTime;
float startTime;

void superhex::setup() {
    gameclass *gc = reinterpret_cast<gameclass *>(raw(this, 0x18));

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
    int vsyncFlag = *reinterpret_cast<int *>(raw(this, 0xc1c0));
    if (vsyncFlag == 1) {
        ofSetVerticalSync(true);
        vsyncFlag = 0;
    }
    if (vsyncFlag == 0)
        ofSetVerticalSync(*reinterpret_cast<int *>(raw(this, 0xc1bc)) == 1);

    startTime = (float)ofGetElapsedTimeMillis();
    reinterpret_cast<helpclass *>(raw(this, 0x3e128))->init();

    // Music restored (orig 0x467ab8): load the 6 streamed tracks + 16 SFX,
    // then apply the mute settings — byte @+0x3e120 (mute flag) or
    // soundenabled==0 (gc+0xc, read as this+0x24) zero the global volume.
    {
        musicclass *mc = reinterpret_cast<musicclass *>(raw(this, 0x20a20));
        mc->loadmusic();
        mc->stop();
        if (*raw(this, 0x3e120) != 0)
            ofSoundSetVolume(0.0f);
        else if (*reinterpret_cast<int *>(raw(this, 0x24)) == 0)
            ofSoundSetVolume(0.0f);
    }

    *reinterpret_cast<int *>(raw(this, 0xbc)) = 0;
    gc->start(*reinterpret_cast<musicclass *>(raw(this, 0x20a20)));
    *reinterpret_cast<int *>(raw(this, 0x50)) = 2;
    *raw(this, 0x55b0) = 1;
    *reinterpret_cast<int *>(raw(this, 0x55b4)) = 0x2d;

    prepareGame();
    // Boot to the title (curstage=-1, as the ctor sets) — the original renders
    // the spinning title hexagon there. No synthetic play state (see oracle
    // findings: forcing curstage=0/changetostage took the wrong geometry path).
}

void superhex::update() {
    gameinput();
    gamelogic();
    reinterpret_cast<helpclass *>(raw(this, 0x3e128))->updateglow();
    reinterpret_cast<musicclass *>(raw(this, 0x20a20))->processmusic();
    if (*raw(this, 0x3e60e) != 0)
        *raw(this, 0x3e60c) = 0;
}

void superhex::draw() {
    *reinterpret_cast<unsigned int *>(raw(this, 0x3ecd0)) =
        (unsigned int)ofGetElapsedTimeMillis();
    gamerender();
}

void superhex::exit() {
    /* SCOPE-CUT: score/settings — gameclass::savesettings() writes to the
       real user config dir; not needed for rendering+input only. */
}

void superhex::windowResized(int w, int h) {
    ofLog(OF_LOG_NOTICE, "windowResized(%d, %d)", w, h);
    // gameclass+0x14: "3D-projection enabled" flag. When off, the game
    // doesn't support arbitrary window sizes, so force it back.
    if (*raw(this, 0x2c) == 0) {
        ofSetWindowShape(768, 480);
        w = 768; h = 480;
    }
    // PORT: recompute the 3D projection for the actual window size (see the
    // prepareGame note) so the scene stays centred after any resize.
    reinterpret_cast<graphicsclass *>(raw(this, 0xc1d8))
        ->setwindowsize(*reinterpret_cast<deviceclass *>(raw(this, 0x3e170)), 1, w, h);
}

void superhex::keyPressed(int key) {
    if (key < 0 || 0x3e224 + key >= 0x3ecd8) return;  // guard OOB keycodes
    *raw(this, 0x3e224 + key) = 1;
}
void superhex::keyReleased(int key) {
    if (key < 0 || 0x3e224 + key >= 0x3ecd8) return;
    *raw(this, 0x3e224 + key) = 0;
}
void superhex::mouseMoved(int x, int y) {}
void superhex::mouseDragged(int x, int y, int button) {}
void superhex::mousePressed(int x, int y, int button) {
    if (button <= 4)
        *raw(this, 0x3e220 + button) = 1;
    *raw(this, 0x3e60d) = 1;
}
void superhex::mouseReleased(int x, int y, int button) {
    *raw(this, 0x3e220) = 0;
    *raw(this, 0x3e221) = 0;
    *raw(this, 0x3e222) = 0;
    *raw(this, 0x3e223) = 0;
    *raw(this, 0x3e60d) = 0;
}
void superhex::gotMessage(ofMessage msg) {}
void superhex::dragEvent(ofDragInfo dragInfo) {}

void superhex::prepareGame() {
    graphicsclass *gfx = reinterpret_cast<graphicsclass *>(raw(this, 0xc1d8));
    deviceclass   *dev = reinterpret_cast<deviceclass *>(raw(this, 0x3e170));
    gameclass     *gc  = reinterpret_cast<gameclass *>(raw(this, 0x18));

    ofLog(OF_LOG_NOTICE, "prepareGame()");

    *reinterpret_cast<int *>(raw(this, 0x3e218)) = 0x300;  // dev->width  default 768
    *reinterpret_cast<int *>(raw(this, 0x3e21c)) = 0x1e0;  // dev->height default 480
    dev->init(0, 0);
    gfx->init(*dev);

    *reinterpret_cast<int *>(raw(this, 0x5550)) = *reinterpret_cast<int *>(raw(this, 0xc1e0));

    static int gfxResume = 0;
    if (gfxResume == 0) {
        gfx->setpal(100, true);
        gfxResume = 1;
    } else {
        gfx->setpal(*reinterpret_cast<int *>(raw(this, 0xebcc)), false);
    }

    int gfxW = *reinterpret_cast<int *>(raw(this, 0xc1d8));
    int gfxH = *reinterpret_cast<int *>(raw(this, 0xc1dc));
    *reinterpret_cast<int *>(raw(this, 0x3e218)) = gfxW;
    *reinterpret_cast<int *>(raw(this, 0x551c)) = gfxW;
    *reinterpret_cast<int *>(raw(this, 0x3e21c)) = gfxH;
    *reinterpret_cast<int *>(raw(this, 0x5520)) = gfxH;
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
        reinterpret_cast<std::string *>(raw(this, 0x5470 + 8 * i))
            ->assign(*reinterpret_cast<std::string *>(raw(this, 0x3e170 + 8 * i)));
    *reinterpret_cast<int *>(raw(this, 0x5510)) = *reinterpret_cast<int *>(raw(this, 0x3e210));
    *reinterpret_cast<int *>(raw(this, 0x5514)) = *reinterpret_cast<int *>(raw(this, 0x3e214));

    gc->initfov();

    *reinterpret_cast<int *>(raw(this, 0x34)) = gfxW;
    *reinterpret_cast<int *>(raw(this, 0x38)) = gfxH;
    gfx->updategraphicsmode(*gc, false);

    if (*raw(this, 0x2c) != 0)
        ofToggleFullscreen();

    *raw(this, 0x1e634) = 1;
}
void superhex::gamerender() {
    helpclass     *hc  = reinterpret_cast<helpclass *>(raw(this, 0x3e128));
    graphicsclass *gfx = reinterpret_cast<graphicsclass *>(raw(this, 0xc1d8));
    gameclass     *gc  = reinterpret_cast<gameclass *>(raw(this, 0x18));

    if (*raw(this, 0x1e634) != 0) {
        /* SCOPE-CUT: text — graphicsclass::precache() pre-renders every HUD
           string into a texture cache for gameclass::drawgui_text(), which
           is itself SCOPE-CUT (see PORT.md hard rules: its asm stub is
           unusable in the port). Calling precache() here draws text with a
           font initfont() never successfully allocated in this environment,
           producing "font not allocated" spam and oversized-texture
           uploads for no visible benefit. */
    }
    if (gc->start_pulse > 0) {
        int v = 0xff - hc->glow;
        *reinterpret_cast<int *>(raw(this, 0x10c)) = v;
        gfx->updatepal(v);
    }
    if (*reinterpret_cast<int *>(raw(this, 0xe0)) > 0)
        gfx->flashlight();

    if (*reinterpret_cast<int *>(raw(this, 0x53d4)) == 4)
        gfx->compose3dframe_ending(*gc, *hc);
    else
        gfx->compose3dframe(*gc, *hc);
    gc->transformscene(*gfx);

    int total = *reinterpret_cast<int *>(raw(this, 0x5430)) +
                *reinterpret_cast<int *>(raw(this, 0x5434)) +
                *reinterpret_cast<int *>(raw(this, 0x5438));
    *reinterpret_cast<int *>(raw(this, 0x149c0)) = 0;
    *reinterpret_cast<int *>(raw(this, 0x149c4)) = 0;
    *reinterpret_cast<int *>(raw(this, 0x5444)) = total;
    for (int i = 0; i < total; i++) {
        int idx = *reinterpret_cast<int *>(raw(this, 0x4560 + 4 * i));
        int x   = *reinterpret_cast<int *>(raw(this, 0x4a10 + 4 * i));
        int y   = *reinterpret_cast<int *>(raw(this, 0x4ec0 + 4 * i));
        if (idx == -1)
            gfx->addvertex(x, y, 0, 0, 0, 0);
        else
            gfx->addvertex(x, y, 0, gfx->light_r[idx], gfx->light_g[idx], gfx->light_b[idx]);
    }

    ofBackground(gfx->light_r[0], gfx->light_g[0], gfx->light_b[0], 0xff);
    ofxShapeBatchRenderer *sbr = *reinterpret_cast<ofxShapeBatchRenderer **>(raw(this, 0x1e608));
    sbr->clear();

    if (*reinterpret_cast<int *>(raw(this, 0x53d4)) == 4) {
        gfx->draw3dscene_ending(*gc);
        sbr->draw();
    } else {
        gfx->draw3dscene(*gc);
        if (*reinterpret_cast<int *>(raw(this, 0xe0)) < 1) {
            gc->drawgui_shapes(*gfx, *hc);
            sbr->draw();
            // HUD/menu text: the real C++ hand-port (orig call @0x4634e4,
            // right after the shape batch flush).
            gc->drawgui_text(*gfx, *hc);
        }
    }

    ofSetColor(0, 0, 0);
    if (*raw(this, 0x2c) == 0)
        return;

    // Letterbox bars when the window aspect ratio doesn't match the game's.
    double barTop  = *reinterpret_cast<double *>(raw(this, 0xc210));
    double barSide = *reinterpret_cast<double *>(raw(this, 0xc208));
    int fullW = *reinterpret_cast<int *>(raw(this, 0xc1f0));
    int fullH = *reinterpret_cast<int *>(raw(this, 0xc1f4));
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
void superhex::gamelogic() {
    gameclass *gc = reinterpret_cast<gameclass *>(raw(this, 0x18));
    graphicsclass *gfx = reinterpret_cast<graphicsclass *>(raw(this, 0xc1d8));
    int iVar1, iVar6, iVar7;
    int rRoll, seedRoll, prevSeedRoll;  // scratch vars for goto-crossed dice rolls
    unsigned int uVar4;

    /* SCOPE-CUT: score — scoreclass::updatescoreapi() */

    // Splash-icon fade-out flag/timer set by setup() (0x55b0/0x55b4).
    if (*raw(this, 0x55b0)) {
        if (*reinterpret_cast<int *>(raw(this, 0x55b4)) < 1) {
            *raw(this, 0x55b0) = 0;
            // orig 0x45cfc6: the title "begin" chime fires when the countdown
            // expires (frame 45); the call itself is traced game logic.
            reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(15);
        } else {
            (*reinterpret_cast<int *>(raw(this, 0x55b4)))--;
        }
    }

    // Mode-select wheel: live palette preview for the currently-hovered wedge.
    if (*reinterpret_cast<int *>(raw(this, 0x53d4)) == -2) {
        int wedge = *reinterpret_cast<int *>(raw(this, 0x5414));
        int wantPal = -1;
        if (wedge == 0) wantPal = 0;
        else if (wedge == 5) wantPal = 5;
        else if (wedge == 4) wantPal = 10;
        else if (wedge == 3) { if (*reinterpret_cast<int *>(raw(this, 0x53e0)) == 1) wantPal = 3; }
        else if (wedge == 2) { if (*reinterpret_cast<int *>(raw(this, 0x53e4)) == 1) wantPal = 6; }
        else if (wedge == 1) { if (*reinterpret_cast<int *>(raw(this, 0x53e8)) == 1) wantPal = 9; }
        if (wantPal < 0) wantPal = 100;
        if (*reinterpret_cast<int *>(raw(this, 0xebcc)) != wantPal)
            gfx->setpal(wantPal, false);
    }

    gc->updatevisualeffects(*reinterpret_cast<helpclass *>(raw(this, 0x3e128)));

    if (*reinterpret_cast<int *>(raw(this, 0x5418)) > 0)
        (*reinterpret_cast<int *>(raw(this, 0x5418)))--;

    iVar1 = *reinterpret_cast<int *>(raw(this, 0xfc));
    if (iVar1 < 1) {
        // Level-up ramp: five thresholds (bar_start..bar_cur-ish fields at
        // 0x5448/0x544c/0x5450/0x5454/0x5458/0x545c) advance this+0x28f0
        // 0->6, each calling gc->levelup(n); the fifth calls gc->winlevel().
        if (!*raw(this, 0x5525) && *reinterpret_cast<int *>(raw(this, 0x53d4)) >= -1 &&
            *reinterpret_cast<int *>(raw(this, 0x5420)) < 2 &&
            *reinterpret_cast<int *>(raw(this, 0x53d4)) < 4) {
            int best = gc->getbesttime_stage();
            int &dist = *reinterpret_cast<int *>(raw(this, 0x28d0));
            if (dist < best) {
                dist++;
                if (gc->getbesttime_stage() <= dist) {
                    // Record-cross frame (orig 0x45c98d): save it, start the
                    // 45-frame "NEW RECORD" flash, voice "excellent" + chime.
                    gc->setbesttime(dist);
                    *reinterpret_cast<int *>(raw(this, 0x28e0)) = 0x2d;
                    musicclass *m = reinterpret_cast<musicclass *>(raw(this, 0x20a20));
                    m->playef(1);
                    m->playef(3);
                }
            } else {
                dist++;
                gc->setbesttime(dist);
            }
            iVar1 = dist;
            int &prog = *reinterpret_cast<int *>(raw(this, 0x28f0));
            if (*reinterpret_cast<int *>(raw(this, 0x5448)) < iVar1 && prog == 0) {
                prog = 1;
                *reinterpret_cast<int *>(raw(this, 0x28e8)) = 0x1e;
                if (*reinterpret_cast<int *>(raw(this, 0x28ec)) < 1) gc->levelup(1);
                { musicclass *m = reinterpret_cast<musicclass *>(raw(this, 0x20a20)); m->playef(5); m->playef(6); }
            } else if (*reinterpret_cast<int *>(raw(this, 0x544c)) < iVar1 && prog == 1) {
                prog = 2;
                *reinterpret_cast<int *>(raw(this, 0x28e8)) = 0x1e;
                if (*reinterpret_cast<int *>(raw(this, 0x28ec)) < 2) gc->levelup(2);
                { musicclass *m = reinterpret_cast<musicclass *>(raw(this, 0x20a20)); m->playef(5); m->playef(7); }  // triangle
            } else if (*reinterpret_cast<int *>(raw(this, 0x5450)) < iVar1 && prog == 2) {
                prog = 3;
                *reinterpret_cast<int *>(raw(this, 0x28e8)) = 0x1e;
                if (*reinterpret_cast<int *>(raw(this, 0x28ec)) < 3) gc->levelup(3);
                { musicclass *m = reinterpret_cast<musicclass *>(raw(this, 0x20a20)); m->playef(5); m->playef(8); }  // square
            } else if (*reinterpret_cast<int *>(raw(this, 0x5454)) < iVar1 && prog == 3) {
                prog = 4;
                *reinterpret_cast<int *>(raw(this, 0x28e8)) = 0x1e;
                if (*reinterpret_cast<int *>(raw(this, 0x28ec)) < 4) gc->levelup(4);
                { musicclass *m = reinterpret_cast<musicclass *>(raw(this, 0x20a20)); m->playef(5); m->playef(9); }  // pentagon
            } else if (*reinterpret_cast<int *>(raw(this, 0x5458)) < iVar1 && prog == 4) {
                prog = 5;
                *reinterpret_cast<int *>(raw(this, 0x28e8)) = 0x1e;
                if (*reinterpret_cast<int *>(raw(this, 0x28ec)) < 5) gc->levelup(5);
                { musicclass *m = reinterpret_cast<musicclass *>(raw(this, 0x20a20)); m->playef(5); m->playef(10); }  // hexagon
                gc->winlevel();
            } else if (*reinterpret_cast<int *>(raw(this, 0x545c)) < iVar1 && prog == 5) {
                prog = 6;
                *reinterpret_cast<int *>(raw(this, 0x28e8)) = 0x1e;
                if (*reinterpret_cast<int *>(raw(this, 0x28ec)) < 5) gc->levelup(5);
                { musicclass *m = reinterpret_cast<musicclass *>(raw(this, 0x20a20)); m->playef(5); m->playef(13); }  // awesome
            }
            iVar1 = *reinterpret_cast<int *>(raw(this, 0xfc));
        }
        // Camera zoom-out (0x108) relaxes back toward its resting value.
        if (*reinterpret_cast<int *>(raw(this, 0x108)) > 0x28) {
            int z = *reinterpret_cast<int *>(raw(this, 0x108)) - 0x14;
            *reinterpret_cast<int *>(raw(this, 0x108)) = z;
            if (z < 0x28) {
                *reinterpret_cast<int *>(raw(this, 0x108)) = 0x28;
                *reinterpret_cast<int *>(raw(this, 0x28b0)) = 1;
                *reinterpret_cast<int *>(raw(this, 0x2888)) = 100;
            }
        }
    } else {
        // Post-win countdown (started by winlevel() setting this+0x5420=1,
        // handled below): tick up to 100.
        if (iVar1 < 100) {
            iVar1++;
            *reinterpret_cast<int *>(raw(this, 0xfc)) = iVar1;
            /* SCOPE-CUT: score — at iVar1==10 the original reports the run's
               score/achievement via scoreclass::reportScore()/
               reportAchievement() and gameclass::savescore() (disk IO and
               network); no state needed by the rest of this function
               depends on their result. */
            if (iVar1 == 10) {
                // orig 0x45c33c: run-end sting + arcade highscore check fire
                // at pulse tick 10 (the network reporting above stays cut).
                if (!*raw(this, 0x5525) &&
                    *reinterpret_cast<int *>(raw(this, 0x5534)) == 0) {
                    if (!*raw(this, 0x5758)) {
                        if (*raw(this, 0xc1c8)) {
                            *raw(this, 0xc1c8) = 0;
                        } else {
                            reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(2);
                        }
                    } else {
                        gc->checkhighscore();
                        if (*reinterpret_cast<int *>(raw(this, 0x5760)) == -1)
                            reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(2);
                    }
                }
            }
        }
        // (A former port-only "titleRot" override of gc+0xec lived here; it
        // papered over updatevisualeffects deriving the rotation phase from
        // start_camera@0xf0 instead of self-advancing [0xec]. That is fixed
        // at the source — gameclass::updatevisualeffects — so the phase now
        // spins faithfully with no per-frame overwrite.)
        if (iVar1 > 0x3b) {
            if (!*raw(this, 0x5525)) {
                int z = *reinterpret_cast<int *>(raw(this, 0x108)) + 0x14;
                *reinterpret_cast<int *>(raw(this, 0x2888)) = -40;
                *reinterpret_cast<int *>(raw(this, 0x108)) = z;
                if (z > 199) {
                    if (*reinterpret_cast<int *>(raw(this, 0x5534)) == 3) {
                        /* SCOPE-CUT: secret ending —
                           gameclass::secretending(gfx, music) */
                        z = *reinterpret_cast<int *>(raw(this, 0x108));
                    } else {
                        // Run-end "wonderful" stinger (orig 0x45ce26), one-shot
                        // gated on gfx+0x2884 (this+0xea5c, set by attach()).
                        if (!*raw(this, 0xea5c)) {
                            int sp = *reinterpret_cast<int *>(raw(this, 0x5534));
                            if (sp > 0 ||
                                (*raw(this, 0x5758) &&
                                 *reinterpret_cast<int *>(raw(this, 0x5760)) >= 0))
                                reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(14);
                        }
                        gfx->attach();
                        z = *reinterpret_cast<int *>(raw(this, 0x108));
                    }
                    if (z > 0x140) {
                        *reinterpret_cast<int *>(raw(this, 0x558c)) = -1;
                        *reinterpret_cast<int *>(raw(this, 0x5594)) = -1;
                        *reinterpret_cast<int *>(raw(this, 0x108)) = 0x140;
                        *reinterpret_cast<int *>(raw(this, 0x28b0)) = 1;
                        reinterpret_cast<musicclass *>(raw(this, 0x20a20))->stop();  // orig 0x45cea7
                        iVar1 = *reinterpret_cast<int *>(raw(this, 0xfc));
                        goto post_snap_loop;
                    }
                }
                if (z < 300) {
                    *reinterpret_cast<int *>(raw(this, 0x50)) = 2;
                    *reinterpret_cast<int *>(raw(this, 0x5410)) = 0;
                    *reinterpret_cast<int *>(raw(this, 0x5418)) = 10;
                }
                iVar1 = *reinterpret_cast<int *>(raw(this, 0xfc));
            } else {
                int z = *reinterpret_cast<int *>(raw(this, 0x108)) + 0x14;
                *reinterpret_cast<int *>(raw(this, 0x2888)) = -40;
                *reinterpret_cast<int *>(raw(this, 0x108)) = z;
                if (z > 0xa0) {
                    *reinterpret_cast<int *>(raw(this, 0x5528)) = 2;
                    *reinterpret_cast<int *>(raw(this, 0x552c)) = 0;
                    gc->restart();
                    iVar1 = *reinterpret_cast<int *>(raw(this, 0xfc));
                }
            }
        }
    }
  post_snap_loop:
    // Per-lane wall proximity: recompute the player's current side from the
    // display angle, and for the nearest wall on that side either snap the
    // display angle back in sync (very wide "solid" segments) or mark that
    // a wall was just safely passed (this+0x28ac).
    if (*reinterpret_cast<int *>(raw(this, 0x28ac)) > 0)
        (*reinterpret_cast<int *>(raw(this, 0x28ac)))--;

    {
        int angle = *reinterpret_cast<int *>(raw(this, 0x28a0));
        int sides = *reinterpret_cast<int *>(raw(this, 0x114));
        int degPerSide = 0x168 / sides;
        *reinterpret_cast<int *>(raw(this, 300)) = angle / degPerSide;

        int enemyCount = *reinterpret_cast<int *>(raw(this, 0x2878));
        if (enemyCount > 0) {
            for (int i = 0; i < enemyCount; i++) {
                char *elem = raw(this, 0x168 + i * 0x14);
                bool active = elem[0x10] != 0;
                int side = *reinterpret_cast<int *>(elem + 0);
                int dist = *reinterpret_cast<int *>(elem + 4);
                int mySide = *reinterpret_cast<int *>(raw(this, 300));
                if (!active || side != mySide || dist > 0x96) continue;
                if (dist < 0x91 - *reinterpret_cast<int *>(raw(this, 0x2890))) {
                    int width = *reinterpret_cast<int *>(elem + 8);
                    if (width > 199) {
                        // orig 0x45c6e4..0x45c702: the snap WRITES the live
                        // angle (0x28a0) back to prev (0x289c) — this is the
                        // lateral wall-block (rotation into a wide wall is
                        // rejected for the frame). Dropping the 0x28a0 store
                        // let the port rotate through walls (7°/frame drift
                        // from frame 349 of steer_and_die).
                        *reinterpret_cast<int *>(raw(this, 0x5558)) = 0;
                        angle = *reinterpret_cast<int *>(raw(this, 0x289c));
                        *reinterpret_cast<int *>(raw(this, 0x28a0)) = angle;
                        *reinterpret_cast<int *>(raw(this, 300)) = angle / degPerSide;
                    }
                    continue;
                }
                *reinterpret_cast<int *>(raw(this, 0x28ac)) = 1;
            }
            angle = *reinterpret_cast<int *>(raw(this, 0x28a0));
        }
        *reinterpret_cast<int *>(raw(this, 0x289c)) = angle;
    }

    // Per-frame obstacle-timer tick + the winlevel()-triggered flash/clear
    // sequence. iVar1 here still carries gc->start_pulse from above.
    if (*reinterpret_cast<int *>(raw(this, 0x53d4)) == 4 &&
        *reinterpret_cast<int *>(raw(this, 0x5534)) == 3) {
        *reinterpret_cast<int *>(raw(this, 0x28ac)) = 0;
        iVar7 = *reinterpret_cast<int *>(raw(this, 0x2888));
      tick_dispatch:
        if (iVar1 == 0) {
            if (*reinterpret_cast<int *>(raw(this, 0x288c)) < 1) {
                if (iVar7 < 10) {
                    iVar7++;
                    *reinterpret_cast<int *>(raw(this, 0x2888)) = iVar7;
                    goto tick_check2;
                }
            } else {
                int v = *reinterpret_cast<int *>(raw(this, 0x288c)) - 1;
                *reinterpret_cast<int *>(raw(this, 0x288c)) = v;
                if (iVar7 < 8) goto tick_check2;
                if (v < 400) *reinterpret_cast<int *>(raw(this, 0x2888)) = iVar7 - 1;
            }
        } else {
          tick_check2:
            if (iVar7 < 2) goto tick_decay;
        }
        if (*reinterpret_cast<int *>(raw(this, 0x53cc)) < 1) {
            int cnt = *reinterpret_cast<int *>(raw(this, 0x2878));
            if (cnt > 0) {
                int step = *reinterpret_cast<int *>(raw(this, 0x2890));
                // elem layout matches enemyclass: field0@0, distance@4,
                // width@8, fieldc@0xc, active@0x10.
                for (int i = 0; i < cnt; i++) {
                    char *elem = raw(this, 0x168 + i * 0x14);
                    int t0 = *reinterpret_cast<int *>(elem + 4) - step;
                    *reinterpret_cast<int *>(elem + 4) = t0;
                    if (t0 < 1) {
                        int field0 = *reinterpret_cast<int *>(elem + 0);
                        *reinterpret_cast<int *>(elem + 4) = 0;
                        if (field0 < 10) {
                            int width = *reinterpret_cast<int *>(elem + 8);
                            if (width < 1) continue;
                            width -= step;
                            *reinterpret_cast<int *>(elem + 8) = width;
                            if (width > 0) continue;
                        } else if (elem[0x10] != 0) {
                            if (field0 == 0x14) {
                                *reinterpret_cast<int *>(raw(this, 0x158)) = 1;
                                *reinterpret_cast<int *>(raw(this, 0x542c)) = 0;
                            } else if (field0 == 0x15) {
                                *reinterpret_cast<int *>(raw(this, 0x158)) = 2;
                                *reinterpret_cast<int *>(raw(this, 0x542c)) = 0;
                            } else if (field0 == 0x16) {
                                *reinterpret_cast<int *>(raw(this, 0x53a8)) = 1;
                            }
                        }
                        elem[0x10] = 0;
                    }
                }
            }
        } else {
            (*reinterpret_cast<int *>(raw(this, 0x2880)))++;
        }
    } else {
        if (*reinterpret_cast<int *>(raw(this, 0x28ac)) < 1) {
            iVar7 = *reinterpret_cast<int *>(raw(this, 0x2888));
            goto tick_dispatch;
        }
        if (iVar1 != 0) {
            iVar7 = *reinterpret_cast<int *>(raw(this, 0x2888));
            goto tick_check2;
        }
        if (*reinterpret_cast<int *>(raw(this, 0x5420)) == 1) {
            // winlevel() fired: flash + clear + begin the post-win countdown.
            gfx->changepal(0x1e);
            float r = ofRandom(2.0f);
            *reinterpret_cast<int *>(raw(this, 0x53a8)) = 1;
            *reinterpret_cast<int *>(raw(this, 0x53cc)) = 0xb4;
            *reinterpret_cast<int *>(raw(this, 0xe0)) = 10;
            *reinterpret_cast<int *>(raw(this, 0xdc)) = 0x14;
            *reinterpret_cast<int *>(raw(this, 0x28b0)) = (int)r + 8;
            gc->clearenemies();
            reinterpret_cast<musicclass *>(raw(this, 0x20a20))->play(4);  // orig 0x45d240
            *reinterpret_cast<int *>(raw(this, 0x5420)) = 2;
            *reinterpret_cast<int *>(raw(this, 0xfc)) = 0;
            iVar7 = *reinterpret_cast<int *>(raw(this, 0x2888));
            goto tick_dispatch;
        }
        if (!*raw(this, 0x5525))
            reinterpret_cast<musicclass *>(raw(this, 0x20a20))->fadeout();  // orig 0x45d075
        reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(4);
        *raw(this, 0x28fa) = 0;
        *reinterpret_cast<int *>(raw(this, 0xfc)) = 1;
        *reinterpret_cast<int *>(raw(this, 0x2888)) = 0;
        *reinterpret_cast<int *>(raw(this, 0xe0)) = 5;
        *reinterpret_cast<int *>(raw(this, 0x5420)) = 0;
        iVar7 = 0;
      tick_decay:
        int cnt = *reinterpret_cast<int *>(raw(this, 0x2878));
        if (cnt > 0) {
            for (int i = 0; i < cnt; i++) {
                char *elem = raw(this, 0x168 + i * 0x14);
                int t0 = *reinterpret_cast<int *>(elem + 4) + iVar7 * -5;
                *reinterpret_cast<int *>(elem + 4) = t0;
                if (t0 < 1) {
                    *reinterpret_cast<int *>(elem + 4) = 0;
                    if (*reinterpret_cast<int *>(elem + 8) > 0) {
                        int t1 = *reinterpret_cast<int *>(elem + 8) + iVar7 * -5;
                        *reinterpret_cast<int *>(elem + 8) = t1;
                        if (t1 < 1) elem[0x10] = 0;
                    }
                }
            }
        }
    }

    gc->cleanup();

    // Damage/hit palette-flash decay (0x110 state machine drives 0x10c
    // toward 0/255; 0xebc8 layers a second "palette swap mid-flash" state).
    iVar1 = *reinterpret_cast<int *>(raw(this, 0x110));
    if (iVar1 == 0) {
        *reinterpret_cast<int *>(raw(this, 0x110)) = 1;
    } else if (iVar1 == 1) {
        int v = *reinterpret_cast<int *>(raw(this, 0x10c)) + 4;
        *reinterpret_cast<int *>(raw(this, 0x10c)) = v;
        if (v > 0xfe) {
            *reinterpret_cast<int *>(raw(this, 0x10c)) = 0xff;
            *reinterpret_cast<int *>(raw(this, 0x110)) = 2;
        }
    } else if (iVar1 == 2) {
        int v = *reinterpret_cast<int *>(raw(this, 0x10c)) - 4;
        *reinterpret_cast<int *>(raw(this, 0x10c)) = v;
        if (v < 1) {
            *reinterpret_cast<int *>(raw(this, 0x10c)) = 0;
            *reinterpret_cast<int *>(raw(this, 0x110)) = 0;
        }
    }
    iVar1 = *reinterpret_cast<int *>(raw(this, 0xebc8));
    if (iVar1 == 0) {
        gfx->updatepal(*reinterpret_cast<int *>(raw(this, 0x10c)));
    } else if (iVar1 == 1) {
        int v = *reinterpret_cast<int *>(raw(this, 0x10c)) - 0x19;
        *reinterpret_cast<int *>(raw(this, 0x10c)) = v;
        if (v < 1) {
            *reinterpret_cast<int *>(raw(this, 0x10c)) = 0;
            gfx->setpal(*reinterpret_cast<int *>(raw(this, 0xebd0)), false);
            gfx->setpal(1000, false);
            *reinterpret_cast<int *>(raw(this, 0xebc8)) = 2;
        }
    } else if (iVar1 == 2) {
        gfx->updatepal(*reinterpret_cast<int *>(raw(this, 0x10c)));
        int v = *reinterpret_cast<int *>(raw(this, 0x10c)) + 4;
        *reinterpret_cast<int *>(raw(this, 0x10c)) = v;
        if (v > 0xfe) {
            *reinterpret_cast<int *>(raw(this, 0x10c)) = 0xff;
            *reinterpret_cast<int *>(raw(this, 0x110)) = 2;
            *reinterpret_cast<int *>(raw(this, 0xebc8)) = 0;
            gfx->setpal(*reinterpret_cast<int *>(raw(this, 0xebd0)), false);
        }
    }

    if (*raw(this, 0x5428))
        *reinterpret_cast<int *>(raw(this, 0x28d0)) += 0xe10;

    // Hyper-mode unlock signals (set elsewhere on completing a run) swap the
    // active difficulty into its Hyper variant and rebase the distance
    // counter for the new stage.
    if (*reinterpret_cast<int *>(raw(this, 0x5594)) == 1) {
        *reinterpret_cast<int *>(raw(this, 0x53d4)) = 1;
        *raw(this, 0x5428) = 1;
        *reinterpret_cast<int *>(raw(this, 0x28d0)) -= 0x1c20;
    }
    if (*reinterpret_cast<int *>(raw(this, 0x558c)) == 2) {
        *reinterpret_cast<int *>(raw(this, 0x53d4)) = 2;
        *raw(this, 0x5428) = 1;
        *reinterpret_cast<int *>(raw(this, 0x28d0)) -= 0x1c20;
    } else if (*reinterpret_cast<int *>(raw(this, 0x53d4)) == 1) {
        gc->otisrotate();
    }

    // Camera-zoom target driven by the current track's beat table (orig
    // 0x45c5a9): playing position (ms) * 60 / 1000 = the game jiffy, which
    // indexes musicclass's beat buffer (musicbuf @+0x18, this+0x20a38);
    // the value lands in the zoom target @+0x28dc. Track index -1 = silent.
    {
        int track = *reinterpret_cast<int *>(raw(this, 0x3e110));  // musicclass+0x1d6f0
        if (track >= 0) {
            ofSoundPlayer *p = reinterpret_cast<ofSoundPlayer *>(
                raw(this, 0x3df00 + (long)track * 0x18));          // musicclass+0x1d4e0
            int jiffy = (p->getPositionMS() * 60) / 1000;
            *reinterpret_cast<int *>(raw(this, 0x28dc)) =
                *reinterpret_cast<int *>(raw(this, 0x20a38 + (long)jiffy * 4));
        }
    }

    // Zoom-timer target (this+0x28dc, "how tight the tunnel funnel looks")
    // eases toward a per-state target; the same clamp/dispatch tail is
    // shared by all three entry shapes below (the original reaches it via
    // several gotos into one physical block).
    iVar1 = *reinterpret_cast<int *>(raw(this, 0x53d4));
    if (iVar1 == -2) {
        *reinterpret_cast<int *>(raw(this, 0x28dc)) = 0x78;
        iVar7 = 0x3c;
        /* The original nests a curstage==4 "secret ending" state machine
           here (LAB_0045cc2e in the raw disassembly), gated on iVar1==4
           inside this iVar1==-2 branch — unreachable given iVar1 is not
           reassigned between the two checks (confirmed dead code in the
           decompiled control flow), so nothing to port. */
    } else if (iVar1 != 2) {
        iVar7 = (int)fabs((double)*reinterpret_cast<int *>(raw(this, 0x28dc)) * 0.5);
    } else if (*reinterpret_cast<int *>(raw(this, 0x53cc)) < 1) {
        iVar7 = (int)fabs((double)*reinterpret_cast<int *>(raw(this, 0x28dc)) / 3.0);
    } else {
        *reinterpret_cast<int *>(raw(this, 0x28dc)) = 0x3c;
        iVar7 = 0x14;
    }
    *reinterpret_cast<int *>(raw(this, 300)) = iVar7;
    if (*reinterpret_cast<int *>(raw(this, 0x28d4)) < iVar7) {
        *reinterpret_cast<int *>(raw(this, 0x28d4)) = iVar7;
        if (iVar7 > 0)
            *reinterpret_cast<int *>(raw(this, 0x28d4)) = iVar7 - 1;
    } else {
        int v = *reinterpret_cast<int *>(raw(this, 0x28d4)) - 1;
        if (v > 0)
            *reinterpret_cast<int *>(raw(this, 0x28d4)) = v - 1;
        else
            *reinterpret_cast<int *>(raw(this, 0x28d4)) = 0;
    }

    if (*reinterpret_cast<int *>(raw(this, 0x5420)) >= 2) {
        // Mid win-flash / on the title wheel: hold a placeholder wave
        // instead of the difficulty-specific generator below.
        *reinterpret_cast<int *>(raw(this, 0x2890)) = 0xf;
        int c = *reinterpret_cast<int *>(raw(this, 0x2880));
        if (*reinterpret_cast<int *>(raw(this, 0x542c)) == 0) {
            c--;
            *reinterpret_cast<int *>(raw(this, 0x2880)) = c;
        }
        if (c < 1) gc->generatewave(1000);
    } else if (!*raw(this, 0x5525)) {
        // Per-difficulty wave-generation cadence + pattern selection.
        if (iVar1 == 0) {
            if (*reinterpret_cast<int *>(raw(this, 0xfc)) == 0) {
                gc->seekangle(0x1e);
                int dist = *reinterpret_cast<int *>(raw(this, 0x28d0));
                if (dist < 0x2a31) {
                    if (dist < 0x1c21) {
                        if (dist > 0xe10 && *reinterpret_cast<int *>(raw(this, 0xebcc)) == 0) {
                            gfx->changepal(3);
                            *reinterpret_cast<int *>(raw(this, 0x53a8)) = 1;
                        }
                    } else if (*reinterpret_cast<int *>(raw(this, 0xebcc)) == 3 &&
                               *reinterpret_cast<int *>(raw(this, 0xebc8)) == 0) {
                        gfx->changepal(1);
                        *reinterpret_cast<int *>(raw(this, 0x53a8)) = 1;
                    }
                } else {
                    gc->changetostage(1, *gfx, *reinterpret_cast<musicclass *>(raw(this, 0x20a20)));
                }

                int spawnTimer = *reinterpret_cast<int *>(raw(this, 0x2880));
                if (*reinterpret_cast<int *>(raw(this, 0x542c)) == 0) {
                    spawnTimer--;
                    *reinterpret_cast<int *>(raw(this, 0x2880)) = spawnTimer;
                }
                if (spawnTimer < 1) {
                    unsigned int tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                    if (tick < 0xc) {
                        *reinterpret_cast<int *>(raw(this, 0x2890)) = 0x16;
                    } else {
                        int gap = *reinterpret_cast<int *>(raw(this, 0x2890));
                        if (tick < 0x1e) {
                            if (gap < 0x19) *reinterpret_cast<int *>(raw(this, 0x2890)) = gap + 1;
                        } else if (gap < 0x1c) {
                            *reinterpret_cast<int *>(raw(this, 0x2890)) = gap + 1;
                        }
                    }
                    if (dist > 0xe10 && *reinterpret_cast<int *>(raw(this, 0x2890)) < 0x21)
                        (*reinterpret_cast<int *>(raw(this, 0x2890)))++;

                    int seed;
                    if (tick == 5) {
                        int prev = *reinterpret_cast<int *>(raw(this, 0x28b0));
                        do { seed = (int)ofRandom(2.0f); } while (seed == prev);
                        *reinterpret_cast<int *>(raw(this, 0x28b0)) = seed;
                        *reinterpret_cast<int *>(raw(this, 0x28d4)) = 0xc;
                        tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                    }
                    if ((tick & 3) == 0) {
                        if ((int)tick > 5) {
                            int prev = *reinterpret_cast<int *>(raw(this, 0x28b0));
                            if (dist < 0xe11) {
                                do { seed = (int)ofRandom(2.0f); } while (prev == seed + 2);
                                *reinterpret_cast<int *>(raw(this, 0x28b0)) = seed + 2;
                            } else {
                                do { seed = (int)ofRandom(2.0f); } while (prev == seed + 4);
                                *reinterpret_cast<int *>(raw(this, 0x28b0)) = seed + 4;
                            }
                            tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                            *reinterpret_cast<int *>(raw(this, 0x28d4)) = 0xc;
                        }
                        if (tick != 0) goto s0_generic_check;
                      s0_gen100:
                        *reinterpret_cast<int *>(raw(this, 0x5424)) = 0;
                        gc->generatewave(100);
                        tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                    } else {
                      s0_generic_check:
                        if (*reinterpret_cast<int *>(raw(this, 0x5424)) > 0) goto s0_gen100;
                    }
                    if (tick == 10 || (tick == (tick / 20) * 20 && (int)tick > 21)) {
                        seed = (int)ofRandom(2.0f);
                        *reinterpret_cast<int *>(raw(this, 0x2880)) = 5;
                        tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                        *reinterpret_cast<int *>(raw(this, 0x53b4)) = seed + 1;
                        goto s0_tail;
                    }
                    if ((tick & 3) == 0) {
                        if ((int)tick > 0) {
                            if (*reinterpret_cast<int *>(raw(this, 0x114)) == 6) {
                                if (*reinterpret_cast<int *>(raw(this, 0x158)) == 0 &&
                                    *reinterpret_cast<int *>(raw(this, 0x160)) == 0) {
                                    gc->generatewave(0x65);
                                    tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                                }
                                goto s0_tail;
                            }
                            goto s0_sub_d73c;
                        }
                      s0_gen200:
                        gc->generatewave(200);
                        tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                    } else {
                      s0_sub_d73c:
                        if ((int)tick < 6) goto s0_gen200;
                        if ((int)tick < 0xc) {
                            *reinterpret_cast<int *>(raw(this, 0x164)) = 5;
                            if (ofRandom(100.0f) > 10.0f) goto s0_gen200;
                            int r = (int)ofRandom(3.0f);
                            if (r == 0) {
                                gc->generatewave(0x67); tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                            } else if (r == 1) {
                                gc->generatewave(0x6b); tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                            } else if (r == 2) {
                                if (*reinterpret_cast<int *>(raw(this, 0x2890)) < 0x1a) {
                                    gc->generatewave(0x69);
                                } else {
                                    gc->generatewave(0x6c);
                                }
                                tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                            } else {
                                tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                            }
                        } else {
                            int prog = *reinterpret_cast<int *>(raw(this, 0x164));
                            *reinterpret_cast<int *>(raw(this, 300)) = 4;
                            *reinterpret_cast<int *>(raw(this, 0x164)) = prog + 1;
                            int sides = *reinterpret_cast<int *>(raw(this, 0x114));
                            if (prog + 1 < 4) {
                                *reinterpret_cast<int *>(raw(this, 300)) = sides;
                                if (*reinterpret_cast<int *>(raw(this, 0x158)) == 1) {
                                    sides--;
                                    *reinterpret_cast<int *>(raw(this, 300)) = sides;
                                }
                                if (sides == 4) {
                                    if (ofRandom(100.0f) < 81.0f) gc->generatewave(0x12d);
                                    else gc->generatewave(0x1f5);
                                    tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                                } else if (sides < 5) {
                                    if (sides == 3) {
                                        if (ofRandom(100.0f) < 81.0f) {
                                            gc->generatewave(0x12e);
                                            goto s0_generic_check2;
                                        }
                                        gc->generatewave(0x1f6);
                                        tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                                    }
                                } else if (sides == 5) {
                                    if (ofRandom(100.0f) < 81.0f) gc->generatewave(300);
                                    else gc->generatewave(500);
                                    tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                                } else if (sides == 6) {
                                    if (ofRandom(100.0f) > 30.0f) {
                                        ofRandom(100.0f);
                                        gc->generatewave(0xca);
                                        goto s0_generic_check2;
                                    }
                                    int r = (int)ofRandom(3.0f);
                                    if (r == 0) { gc->generatewave(0x67); goto s0_generic_check2; }
                                    if (r == 1) { gc->generatewave(0x6b); goto s0_generic_check2; }
                                    if (r != 2) goto s0_generic_check2;
                                    if (*reinterpret_cast<int *>(raw(this, 0x2890)) < 0x1a) {
                                        gc->generatewave(0x69);
                                        goto s0_generic_check2;
                                    }
                                    if (dist < 0xe11 || ofRandom(100.0f) > 50.0f) {
                                        gc->generatewave(0x6c);
                                        goto s0_generic_check2;
                                    }
                                    if (ofRandom(100.0f) < 51.0f) gc->generatewave(0x78);
                                    else gc->generatewave(0x79);
                                    tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                                }
                            } else {
                                if (sides == 4) {
                                    gc->generatewave(0x196);
                                    tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                                } else if (sides < 5) {
                                    if (sides == 3) {
                                        gc->generatewave(0x195);
                                        tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                                    }
                                } else if (sides == 5) {
                                    if (ofRandom(100.0f) < 51.0f) {
                                        gc->generatewave(0x197);
                                    } else if (ofRandom(100.0f) < 51.0f) {
                                        gc->generatewave(0x193);
                                    } else {
                                        gc->generatewave(0x192);
                                    }
                                    tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                                } else if (sides == 6) {
                                    if (ofRandom(100.0f) < 51.0f) gc->generatewave(0x191);
                                    else gc->generatewave(400);
                                    tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                                }
                                *reinterpret_cast<int *>(raw(this, 0x164)) = 0;
                            }
                        }
                    }
                  s0_generic_check2:
                    tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                  s0_tail:
                    *reinterpret_cast<unsigned int *>(raw(this, 0x2884)) = tick + 1;
                }
            } else if (*reinterpret_cast<int *>(raw(this, 0xfc)) > 0x27) {
                gc->seekangle(0);
            }
            if (*reinterpret_cast<int *>(raw(this, 0x108)) > 0x13f &&
                *reinterpret_cast<int *>(raw(this, 0x114)) < 6 &&
                *reinterpret_cast<int *>(raw(this, 0x158)) == 0) {
                *reinterpret_cast<int *>(raw(this, 0x158)) = 4;
            }
        } else if (iVar1 == 1) {
            gc->seekangle(0x14);
            if (*reinterpret_cast<int *>(raw(this, 0xfc)) == 0) {
                int dist = *reinterpret_cast<int *>(raw(this, 0x28d0));
                if (dist < 0x2a31) {
                    if (dist < 0x1c21) {
                        if (dist > 0xe10 && *reinterpret_cast<int *>(raw(this, 0xebcc)) == 5 &&
                            *reinterpret_cast<int *>(raw(this, 0xebc8)) == 0) {
                            gfx->changepal(6);
                        }
                    } else if (*reinterpret_cast<int *>(raw(this, 0xebcc)) == 6 &&
                               *reinterpret_cast<int *>(raw(this, 0xebc8)) == 0) {
                        gfx->changepal(7);
                    }
                } else {
                    gc->changetostage(0, *gfx, *reinterpret_cast<musicclass *>(raw(this, 0x20a20)));
                }

                int spawnTimer = *reinterpret_cast<int *>(raw(this, 0x2880)) - 1;
                *reinterpret_cast<int *>(raw(this, 0x2880)) = spawnTimer;
                if (spawnTimer < 1) {
                    unsigned int tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                    if ((int)tick < 0xc) {
                        *reinterpret_cast<int *>(raw(this, 0x2890)) = 0x18;
                    } else if ((int)tick < 0x1e && *reinterpret_cast<int *>(raw(this, 0x2890)) < 0x1c) {
                        (*reinterpret_cast<int *>(raw(this, 0x2890)))++;
                    }
                    if (dist > 0xe10 && *reinterpret_cast<int *>(raw(this, 0x2890)) < 0x21)
                        (*reinterpret_cast<int *>(raw(this, 0x2890)))++;

                                        if (tick == 5) {
                        prevSeedRoll = *reinterpret_cast<int *>(raw(this, 0x28b0));
                        do { seedRoll = (int)ofRandom(2.0f); } while (seedRoll == prevSeedRoll);
                        *reinterpret_cast<int *>(raw(this, 0x28b0)) = seedRoll;
                        *reinterpret_cast<int *>(raw(this, 0x28d4)) = 0xc;
                        tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                    }
                    if ((tick & 3) == 0) {
                        if ((int)tick > 5) {
                            prevSeedRoll = *reinterpret_cast<int *>(raw(this, 0x28b0));
                            if (dist < 0xe11) {
                                do { seedRoll = (int)ofRandom(2.0f); } while (prevSeedRoll == seedRoll + 2);
                                *reinterpret_cast<int *>(raw(this, 0x28b0)) = seedRoll + 2;
                            } else {
                                do { seedRoll = (int)ofRandom(2.0f); } while (prevSeedRoll == seedRoll + 4);
                                *reinterpret_cast<int *>(raw(this, 0x28b0)) = seedRoll + 4;
                            }
                            tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                            *reinterpret_cast<int *>(raw(this, 0x28d4)) = 0xc;
                        }
                        if (tick != 0) goto s1_check_generic;
                      s1_gen100:
                        *reinterpret_cast<int *>(raw(this, 0x5424)) = 0;
                        gc->generatewave(100);
                        tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                    } else {
                      s1_check_generic:
                        if (*reinterpret_cast<int *>(raw(this, 0x5424)) > 0) goto s1_gen100;
                    }
                    if (tick == (tick / 20) * 20) {
                        if ((int)tick < 1) {
                            if ((tick & 3) != 0) {
                              s1_ead3:
                                if (tick == 1) {
                                  s1_eadc:
                                    rRoll = (int)ofRandom(5.0f);
                                    if (rRoll != 0) {
                                        if (rRoll != 1) {
                                            if (rRoll == 2) goto s1_f0c8;
                                            if (rRoll == 3) { gc->generatewave(0x6f); goto s1_e9b2; }
                                            if (rRoll != 4) goto s1_e9b2;
                                            goto s1_eb19;
                                        }
                                        goto s1_ec3b;
                                    }
                                    goto s1_ec51;
                                }
                            }
                          s1_ec6c:
                            gc->generatewave(200);
                        } else {
                            *reinterpret_cast<int *>(raw(this, 0x53a8)) = 1;
                            rRoll = (int)ofRandom(4.0f);
                            if (rRoll != 0) {
                                if (rRoll != 1) {
                                    if (rRoll == 2) goto s1_eb83;
                                    if (rRoll != 3) goto s1_e9b2;
                                  s1_eb19:
                                    if (ofRandom(100.0f) < 51.0f) gc->generatewave(0x71);
                                    else gc->generatewave(0x70);
                                    goto s1_e9b2;
                                }
                              s1_ec3b:
                                gc->generatewave(0x67);
                                goto s1_e9b2;
                            }
                          s1_ec51:
                            gc->generatewave(0x65);
                        }
                    } else {
                        if ((tick & 3) == 0) {
                          s1_ec4d:
                            if ((int)tick < 1) goto s1_ec6c;
                            goto s1_ec51;
                        }
                        if ((int)tick < 6) goto s1_ead3;
                        if ((int)tick < 0xc) {
                            if (ofRandom(100.0f) > 20.0f) goto s1_ec6c;
                            goto s1_eadc;
                        }
                        if ((int)tick < 0x19) {
                            if (ofRandom(100.0f) < 31.0f) {
                                rRoll = (int)ofRandom(6.0f);
                                if (rRoll == 0) goto s1_ec51;
                                if (rRoll == 1) goto s1_ec3b;
                                if (rRoll == 2) goto s1_f0c8;
                                if (rRoll == 3) goto s1_eb83;
                                if (rRoll != 4) goto s1_e9b2;
                                goto s1_eb19;
                            }
                            if (ofRandom(100.0f) < 51.0f) goto s1_ec6c;
                        } else {
                            if ((int)tick > 0x31) {
                                if (ofRandom(100.0f) < 61.0f) {
                                    rRoll = (dist < 0xe11) ? (int)ofRandom(5.0f) : (int)ofRandom(6.0f);
                                    if (rRoll == 0) goto s1_ec51;
                                    if (rRoll == 1) goto s1_ef68;
                                    if (rRoll == 2) {
                                        gc->generatewave(0x6b);
                                    } else {
                                        if (rRoll == 3) goto s1_eb83;
                                        if (rRoll == 4) goto s1_eff2;
                                        if (rRoll == 5) gc->generatewave(0x7b);
                                    }
                                } else {
                                    if (ofRandom(100.0f) < 51.0f) goto s1_ecb3;
                                    gc->generatewave(0xca);
                                }
                                goto s1_e9b2;
                            }
                            if (ofRandom(100.0f) < 41.0f) goto s1_eeb2;
                        }
                      s1_ecb3:
                        gc->generatewave(0xc9);
                        goto s1_e9b2;
                      s1_eb83:
                        gc->generatewave(0x6c);
                        goto s1_e9b2;
                      s1_ef68:
                        gc->generatewave(0x66);
                        goto s1_e9b2;
                      s1_f0c8:
                        gc->generatewave(0x68);
                        goto s1_e9b2;
                      s1_eeb2: {
                        rRoll = (int)ofRandom(4.0f);
                        if (rRoll == 0) goto s1_ec51;
                        if (rRoll == 1) goto s1_ef68;
                        if (rRoll == 2) goto s1_f0c8;
                        if (rRoll == 3) goto s1_eb83;
                        goto s1_e9b2;
                      }
                      s1_eff2:
                        if (ofRandom(100.0f) < 51.0f) gc->generatewave(0x6e);
                        else gc->generatewave(0x6d);
                    }
                  s1_e9b2:
                    (*reinterpret_cast<int *>(raw(this, 0x2884)))++;
                }
            } else if (*reinterpret_cast<int *>(raw(this, 0xfc)) > 0x27) {
                gc->seekangle(0);
            }
        } else if (iVar1 == 2) {
            gc->seekangle(0);
            if (*reinterpret_cast<int *>(raw(this, 0xfc)) == 0) {
                int dist = *reinterpret_cast<int *>(raw(this, 0x28d0));
                if (dist < 0x1c21) {
                    if (dist < 0xe11) {
                        if (dist > 0 && dist == (dist / 0x78) * 0x78) {
                            gfx->changepal((*reinterpret_cast<int *>(raw(this, 0xebcc)) - 9) % 6 + 10);
                        }
                    } else if (*reinterpret_cast<int *>(raw(this, 0xebcc)) > 9 &&
                               *reinterpret_cast<int *>(raw(this, 0xebc8)) == 0) {
                        gfx->changepal(9);
                        *reinterpret_cast<int *>(raw(this, 0x53a8)) = 1;
                    }
                } else if (*reinterpret_cast<int *>(raw(this, 0xebcc)) != 0x1e &&
                           *reinterpret_cast<int *>(raw(this, 0xebc8)) == 0) {
                    gfx->changepal(0x1e);
                    int r8 = (int)ofRandom(2.0f);
                    *reinterpret_cast<int *>(raw(this, 0x53a8)) = 1;
                    *reinterpret_cast<int *>(raw(this, 0x53cc)) = 0xb4;
                    *reinterpret_cast<int *>(raw(this, 0xe0)) = 10;
                    *reinterpret_cast<int *>(raw(this, 0xdc)) = 0x14;
                    *reinterpret_cast<int *>(raw(this, 0x28b0)) = r8 + 8;
                    gc->clearenemies();
                    reinterpret_cast<musicclass *>(raw(this, 0x20a20))->play(4);  // orig 0x45ed69
                }

                int spawnTimer = *reinterpret_cast<int *>(raw(this, 0x2880)) - 1;
                *reinterpret_cast<int *>(raw(this, 0x2880)) = spawnTimer;
                if (spawnTimer < 1) {
                    unsigned int tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                    if ((int)tick < 0xc) *reinterpret_cast<int *>(raw(this, 0x2890)) = 0x23;
                    if (dist > 0xe10) *reinterpret_cast<int *>(raw(this, 0x2890)) = 0x28;

                    if (tick == 5) {
                        prevSeedRoll = *reinterpret_cast<int *>(raw(this, 0x28b0));
                        do { seedRoll = (int)ofRandom(2.0f); } while (prevSeedRoll == seedRoll + 2);
                        *reinterpret_cast<int *>(raw(this, 0x28b0)) = seedRoll + 2;
                        *reinterpret_cast<int *>(raw(this, 0x28d4)) = 0xc;
                        tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                    }
                    if ((tick & 3) == 0) {
                        if ((int)tick > 5) {
                            prevSeedRoll = *reinterpret_cast<int *>(raw(this, 0x28b0));
                            if (dist < 0x1c21) {
                                if (dist < 0xe11) {
                                    do { seedRoll = (int)ofRandom(2.0f); } while (prevSeedRoll == seedRoll + 4);
                                    *reinterpret_cast<int *>(raw(this, 0x28b0)) = seedRoll + 4;
                                } else {
                                    do { seedRoll = (int)ofRandom(2.0f); } while (prevSeedRoll == seedRoll + 6);
                                    *reinterpret_cast<int *>(raw(this, 0x28b0)) = seedRoll + 6;
                                }
                            } else {
                                do { seedRoll = (int)ofRandom(2.0f); } while (prevSeedRoll == seedRoll + 8);
                                *reinterpret_cast<int *>(raw(this, 0x28b0)) = seedRoll + 8;
                            }
                            tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                            *reinterpret_cast<int *>(raw(this, 0x28d4)) = 0xc;
                        }
                        if (tick != 0) goto s2_check_generic;
                      s2_gen100:
                        *reinterpret_cast<int *>(raw(this, 0x5424)) = 0;
                        gc->generatewave(100);
                        tick = *reinterpret_cast<unsigned int *>(raw(this, 0x2884));
                    } else {
                      s2_check_generic:
                        if (*reinterpret_cast<int *>(raw(this, 0x5424)) > 0) goto s2_gen100;
                    }
                    if (tick == 0xc || tick == 0x18 || tick == 0x30)
                        *reinterpret_cast<int *>(raw(this, 0x53c0)) = 1;
                    if (dist > 8000 && tick == ((int)tick / 5) * 5U)
                        *reinterpret_cast<int *>(raw(this, 0x53c0)) = 1;

                    if (tick == (tick / 20) * 20) {
                        if ((int)tick < 1) goto s2_ec6c;
                        *reinterpret_cast<int *>(raw(this, 0x53a8)) = 1;
                      s2_eeb2:
                        rRoll = (int)ofRandom(4.0f);
                        if (rRoll == 0) goto s2_ec51;
                        if (rRoll == 1) goto s2_ef68;
                        if (rRoll == 2) goto s2_f0c8;
                        if (rRoll == 3) goto s2_eb83;
                    } else {
                        if ((tick & 3) == 0) goto s2_ec4d;
                        if ((int)tick < 6) goto s2_ec6c;
                        if ((int)tick < 0xc) {
                            if (ofRandom(100.0f) < 21.0f) goto s2_eeb2;
                            goto s2_ec6c;
                        }
                        if ((int)tick > 0x18) {
                            if ((int)tick < 0x32) {
                                if (ofRandom(100.0f) > 40.0f) goto s2_ecb3;
                                rRoll = (int)ofRandom(4.0f);
                                if (rRoll == 0) goto s2_ec51;
                                if (rRoll == 1) goto s2_ef68;
                                if (rRoll == 2) goto s2_eb83;
                                if (rRoll != 3) goto s2_e9b2;
                              s2_eff2:
                                if (ofRandom(100.0f) < 51.0f) gc->generatewave(0x6e);
                                else gc->generatewave(0x6d);
                            } else {
                                if (ofRandom(100.0f) > 60.0f) goto s2_f054;
                                if (dist < 0x1c21) {
                                    rRoll = (dist < 0xe11) ? (int)ofRandom(3.0f) : (int)ofRandom(4.0f);
                                } else {
                                    rRoll = (int)ofRandom(7.0f);
                                }
                                if (rRoll == 0) goto s2_ec51;
                                if (rRoll == 1) goto s2_ef68;
                                if (rRoll == 2) goto s2_eff2;
                                if (rRoll == 3) { gc->generatewave(0x7d); goto s2_e9b2; }
                                if (rRoll == 4) goto s2_eb19;
                                if (rRoll == 5) {
                                    if (ofRandom(100.0f) < 51.0f) gc->generatewave(600);
                                    else gc->generatewave(0x78);
                                } else if (rRoll == 6) {
                                    if (ofRandom(100.0f) > 50.0f) goto s2_ef56;
                                    goto s2_ec3b;
                                } else {
                                    goto s2_e9b2;
                                }
                            }
                            goto s2_e9b2;
                        }
                        if (ofRandom(100.0f) > 30.0f) goto s2_f097;
                        rRoll = (int)ofRandom(5.0f);
                        if (rRoll == 0) goto s2_ec51;
                        if (rRoll == 1) goto s2_ef68;
                        if (rRoll == 2) goto s2_f0c8;
                        if (rRoll != 3) {
                            if (rRoll != 4) goto s2_e9b2;
                            goto s2_eff2;
                        }
                      s2_eb83:
                        gc->generatewave(0x6c);
                    }
                    goto s2_e9b2;
                  s2_ec6c:
                    gc->generatewave(200);
                    goto s2_e9b2;
                  s2_ec4d:
                    if ((int)tick < 1) goto s2_ec6c;
                  s2_ec51:
                    gc->generatewave(0x65);
                    goto s2_e9b2;
                  s2_f097:
                    if (ofRandom(100.0f) < 51.0f) goto s2_ec6c;
                    goto s2_e9b2;
                  s2_ecb3:
                    gc->generatewave(0xc9);
                    goto s2_e9b2;
                  s2_f054:
                    if (ofRandom(100.0f) < 51.0f) goto s2_ecb3;
                    gc->generatewave(0xca);
                    goto s2_e9b2;
                  s2_ef68:
                    gc->generatewave(0x66);
                    goto s2_e9b2;
                  s2_f0c8:
                    gc->generatewave(0x68);
                    goto s2_e9b2;
                  s2_eb19:
                    if (ofRandom(100.0f) < 51.0f) gc->generatewave(0x71);
                    else gc->generatewave(0x70);
                    goto s2_e9b2;
                  s2_ec3b:
                    gc->generatewave(0x67);
                    goto s2_e9b2;
                  s2_ef56:
                    gc->generatewave(0x7b);
                  s2_e9b2:
                    (*reinterpret_cast<int *>(raw(this, 0x2884)))++;
                }
            }
        } else if (iVar1 == -2) {
            // Stage-select-carousel re-entry camera pan: face the wheel and
            // ease the display angle around to the opposite side.
            *reinterpret_cast<int *>(raw(this, 0x28a8)) = 4;
            *reinterpret_cast<int *>(raw(this, 0x28b0)) = -1;
            *reinterpret_cast<int *>(raw(this, 0x104)) =
                (0x21c - *reinterpret_cast<int *>(raw(this, 0x289c))) % 0x168;
            // orig really does step the seek TWICE per -2 frame (trace-proven:
            // two seekangle(45) events at wheel entry; a lone 0x45d2fd grep is
            // misleading — don't "deduplicate" this again).
            gc->seekangle(0x2d);
            gc->seekangle(0x2d);
        }
    } else {
        // Exiting stage-select back into the wheel: a short 5-state camera
        // pan/settle animation (this+0x5528), ending in savescore()+detach().
        *reinterpret_cast<int *>(raw(this, 0x28d0)) = 0;
        if (*reinterpret_cast<int *>(raw(this, 0xfc)) == 0) {
            gc->seekangle(0x1e);
            int st = *reinterpret_cast<int *>(raw(this, 0x5528));
            if (st == 0) {
                *reinterpret_cast<int *>(raw(this, 0x5418)) = 10;
                *reinterpret_cast<int *>(raw(this, 0x5528)) = 1;
                *reinterpret_cast<int *>(raw(this, 0x552c)) = 0;
            } else if (st == 1) {
                int &cnt = *reinterpret_cast<int *>(raw(this, 0x552c));
                if (cnt > 2) {
                    cnt++;
                    if (cnt > 0x3b) {
                        int v = *reinterpret_cast<int *>(raw(this, 0x5418)) + 2;
                        *reinterpret_cast<int *>(raw(this, 0x5418)) = v;
                        if (v > 10) {
                            *reinterpret_cast<int *>(raw(this, 0x5528)) = 2;
                            *reinterpret_cast<int *>(raw(this, 0x552c)) = 0;
                        }
                    }
                }
            } else if (st == 2) {
                *reinterpret_cast<int *>(raw(this, 0x2890)) = 0x12;
                int cnt = *reinterpret_cast<int *>(raw(this, 0x552c)) + 1;
                *reinterpret_cast<int *>(raw(this, 0x552c)) = cnt;
                int spawnTimer = *reinterpret_cast<int *>(raw(this, 0x2880));
                if (*reinterpret_cast<int *>(raw(this, 0x542c)) == 0) {
                    spawnTimer--;
                    *reinterpret_cast<int *>(raw(this, 0x2880)) = spawnTimer;
                }
                if (spawnTimer < 1) {
                    gc->generatewave(0xcd);
                    cnt = *reinterpret_cast<int *>(raw(this, 0x552c));
                }
                if (cnt > 299) {
                    int v = *reinterpret_cast<int *>(raw(this, 0x5418)) + 2;
                    *reinterpret_cast<int *>(raw(this, 0x5418)) = v;
                    if (v > 10) {
                        *reinterpret_cast<int *>(raw(this, 0x5528)) = 3;
                        *reinterpret_cast<int *>(raw(this, 0x552c)) = 0;
                    }
                }
            } else if (st == 3) {
                int cnt = *reinterpret_cast<int *>(raw(this, 0x552c));
                *reinterpret_cast<int *>(raw(this, 0x2890)) = 0x16;
                *reinterpret_cast<int *>(raw(this, 0x552c)) = cnt + 1;
                if (cnt + 1 > 0x77) {
                    int v = *reinterpret_cast<int *>(raw(this, 0x5418)) + 2;
                    *reinterpret_cast<int *>(raw(this, 0x5418)) = v;
                    if (v > 10) {
                        *reinterpret_cast<int *>(raw(this, 0x5528)) = 4;
                        *reinterpret_cast<int *>(raw(this, 0x552c)) = 0;
                    }
                }
            } else if (st == 4) {
                *raw(this, 0x5525) = 0;
                *reinterpret_cast<int *>(raw(this, 0x552c)) = 0;
                *reinterpret_cast<int *>(raw(this, 0x5528)) = 0;
                *reinterpret_cast<int *>(raw(this, 0x5530)) = 1;
                /* SCOPE-CUT: score — gameclass::savescore() */
                gfx->detach();
            }
        }
    }

    // HexagonER/HexagonEST unlock finalize: on completing a run at the
    // matching difficulty, latch the new curstage/hyperflag and rebase the
    // distance counter (mirrors the mid-run swap above).
    bool hyper;
    if (*reinterpret_cast<int *>(raw(this, 0x5594)) == 1) {
        *reinterpret_cast<int *>(raw(this, 0x53d4)) = *reinterpret_cast<int *>(raw(this, 0x5588));
        *raw(this, 0x5428) = *raw(this, 0x5584);
        if (*reinterpret_cast<int *>(raw(this, 0x5598)) != 1) {
            *reinterpret_cast<int *>(raw(this, 0x28d0)) += 0x1c20;
            iVar1 = *reinterpret_cast<int *>(raw(this, 0x558c));
            goto finalize_558c;
        }
        *reinterpret_cast<int *>(raw(this, 0x5598)) = 0;
    }
    iVar1 = *reinterpret_cast<int *>(raw(this, 0x558c));
  finalize_558c:
    if (iVar1 == 2) {
        *reinterpret_cast<int *>(raw(this, 0x53d4)) = *reinterpret_cast<int *>(raw(this, 0x5588));
        hyper = *raw(this, 0x5584) != 0;
        *raw(this, 0x5428) = hyper;
        if (*reinterpret_cast<int *>(raw(this, 0x5590)) == 1) {
            *reinterpret_cast<int *>(raw(this, 0x5590)) = 0;
        } else {
            *reinterpret_cast<int *>(raw(this, 0x28d0)) += 0x1c20;
        }
    } else {
        hyper = *raw(this, 0x5428) != 0;
    }
    if (hyper)
        *reinterpret_cast<int *>(raw(this, 0x28d0)) -= 0xe10;
}

void superhex::gameinput() {
    gameclass *gc = reinterpret_cast<gameclass *>(raw(this, 0x18));
    graphicsclass *gfx = reinterpret_cast<graphicsclass *>(raw(this, 0xc1d8));

    generickeypoll();
    *raw(this, 0x28f8) = 0;
    *raw(this, 0x28f9) = 0;

    // Debounce so holding Tab doesn't repeatedly re-trigger while its
    // one-shot action (below) is still pending.
    if (*raw(this, 0x54)) {
        if (!*raw(this, 0x45) && !*raw(this, 0x44))
            *raw(this, 0x54) = 0;
        else {
            *raw(this, 0x44) = 0;
            *raw(this, 0x45) = 0;
        }
    }

    /* SCOPE-CUT: score — arcade-mode high-score-slot letter entry and the
       profile-username text editor (gated on this+0x5758 "arcade mode" and
       this+0x5410==9). Both cycle A-Z via letter keys into std::string
       slots and call gameclass::save{arcade,}scores()/savesettings() (disk
       IO). Unreachable in this port: arcade mode is never entered (its
       toggle in the options menu is scope-cut below) and state 9 is never
       transitioned into. */

    // Stage-select left/right debounce (mouse-drag vs single-press lock).
    if (*raw(this, 0x5525) && *reinterpret_cast<int *>(raw(this, 0x5528)) == 1) {
        int st = *reinterpret_cast<int *>(raw(this, 0x552c));
        if (st == 0) {
            if (*raw(this, 0x3f)) *reinterpret_cast<int *>(raw(this, 0x552c)) = 1;
            if (*raw(this, 0x40)) *reinterpret_cast<int *>(raw(this, 0x552c)) = 2;
        } else {
            bool hit = (st == 1) ? *raw(this, 0x40) : (st == 2) ? *raw(this, 0x3f) : false;
            if (hit) *reinterpret_cast<int *>(raw(this, 0x552c)) = 3;
        }
    }

    if (*reinterpret_cast<int *>(raw(this, 0xfc)) == 0) {  // gc->start_pulse settled
        int state = *reinterpret_cast<int *>(raw(this, 0x53d4));
        if (state == -2) {
            // Title-screen mode-select wheel: 6 wedges (0=Hexagon,
            // 1=HyperHexagonest,2=HyperHexagoner,3=HyperHexagon,4=Hexagonest,
            // 5=Hexagoner), spinning/easing this+0x28a0 (display angle)
            // toward the wedge at this+0x5414.
            {
                // The button-bounce cooldown (0xb4) suppresses only NEW
                // left/right triggers; a spin already in flight advances
                // every frame (orig 0x4599f0: the 0xb4>0 path still
                // dispatches the spin step, and with spin==0 it eases
                // 0x28a4 without reading input). Gating the whole machine
                // on the cooldown made held-key wedge cycling take 18
                // frames instead of the original's 10.
                bool cooldown = *reinterpret_cast<int *>(raw(this, 0xb4)) > 0;
                if (cooldown)
                    (*reinterpret_cast<int *>(raw(this, 0xb4)))--;
                int spin = *reinterpret_cast<int *>(raw(this, 0x541c));
                int angle;
                if (spin == 0) {
                    if (!cooldown) {
                        if (!*raw(this, 0x3f) && *raw(this, 0x40)) {
                            *reinterpret_cast<int *>(raw(this, 0x541c)) = 10;
                            *reinterpret_cast<int *>(raw(this, 0xb4)) = 8;
                            reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(12);  // orig 0x45a8a6
                            spin = 10;
                        } else if (*raw(this, 0x3f)) {
                            *reinterpret_cast<int *>(raw(this, 0x541c)) = -10;
                            *reinterpret_cast<int *>(raw(this, 0xb4)) = 8;
                            reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(12);  // orig 0x45ae72
                            spin = -10;
                        }
                    }
                    if (spin != 0) goto spin_step;
                    int wedge = *reinterpret_cast<int *>(raw(this, 0x28a4));
                    if (wedge < 0) *reinterpret_cast<int *>(raw(this, 0x28a4)) = wedge + 1;
                    else if (wedge > 0) *reinterpret_cast<int *>(raw(this, 0x28a4)) = wedge - 1;
                    angle = *reinterpret_cast<int *>(raw(this, 0x28a0));
                } else {
                  spin_step:
                    if (spin < 0) {
                        *reinterpret_cast<int *>(raw(this, 0x541c)) = spin + 1;
                        angle = *reinterpret_cast<int *>(raw(this, 0x289c)) + 6;
                        if (spin + 1 == 0) {
                            int w = (*reinterpret_cast<int *>(raw(this, 0x5414)) + 1) % 6;
                            *reinterpret_cast<int *>(raw(this, 0x5414)) = w;
                            angle = w * 0x3c + 0x1e;
                        }
                        *reinterpret_cast<int *>(raw(this, 0x28a0)) = angle;
                        *reinterpret_cast<int *>(raw(this, 0x28a4)) -= 1;
                    } else {
                        *reinterpret_cast<int *>(raw(this, 0x541c)) = spin - 1;
                        angle = *reinterpret_cast<int *>(raw(this, 0x289c)) - 6;
                        if (spin - 1 == 0) {
                            int w = (*reinterpret_cast<int *>(raw(this, 0x5414)) + 5) % 6;
                            *reinterpret_cast<int *>(raw(this, 0x5414)) = w;
                            angle = w * 0x3c + 0x1e;
                        }
                        *reinterpret_cast<int *>(raw(this, 0x28a0)) = angle;
                        *reinterpret_cast<int *>(raw(this, 0x28a4)) += 1;
                    }
                    int wnew = *reinterpret_cast<int *>(raw(this, 0x28a4));
                    if (wnew >= 0xb) *reinterpret_cast<int *>(raw(this, 0x28a4)) = 10;
                    angle = *reinterpret_cast<int *>(raw(this, 0x28a0));
                }
                if (angle < 0) *reinterpret_cast<int *>(raw(this, 0x28a0)) = angle + 0x168;
                else if (angle > 0x167) *reinterpret_cast<int *>(raw(this, 0x28a0)) = angle - 0x168;
            }

            if (*raw(this, 0x41)) {  // confirm wedge selection
                int wedge = *reinterpret_cast<int *>(raw(this, 0x5414));
                bool enteredPlay = true;
                *reinterpret_cast<int *>(raw(this, 0x130)) = 0;
                if (wedge == 0) { *raw(this, 0x5428) = 0; state = 0; }
                else if (wedge == 5) { *raw(this, 0x5428) = 0; state = 1; }
                else if (wedge == 4) { *raw(this, 0x5428) = 0; state = 2; }
                else if (wedge == 3 && *reinterpret_cast<int *>(raw(this, 0x53e0)) == 1) {
                    *raw(this, 0x5428) = 1; state = 0;
                } else if (wedge == 2 && *reinterpret_cast<int *>(raw(this, 0x53e4)) == 1) {
                    *raw(this, 0x5428) = 1; state = 1;
                } else if (wedge == 1 && *reinterpret_cast<int *>(raw(this, 0x53e8)) == 1) {
                    *raw(this, 0x5428) = 1; state = 2;
                } else {
                    *reinterpret_cast<int *>(raw(this, 0x130)) = 1;
                    enteredPlay = false;
                }
                if (enteredPlay) {
                    *reinterpret_cast<int *>(raw(this, 0x53d4)) = state;
                    int pal = (state == 0) ? 0 : (state == 1) ? 5 : 10;
                    gfx->setpal(pal, false);
                    /* SCOPE-CUT: score — gameclass::doscorereport() calls
                       scoreclass::reportScore() on the gameclass+0x5760
                       scoreclass member, which is never placement-new'd
                       anywhere in this corpus (neither gameclass's ctor nor
                       superhex's touch it) — it's raw zeroed memory, and
                       reportScore() dereferences its std::string members,
                       segfaulting. Score reporting is out of scope anyway. */
                }
                if (*reinterpret_cast<int *>(raw(this, 0x130)) == 0) {
                    *reinterpret_cast<int *>(raw(this, 0xb4)) = 0;
                    *reinterpret_cast<int *>(raw(this, 0xe0)) = 5;
                    *reinterpret_cast<int *>(raw(this, 0xdc)) = 10;
                    *reinterpret_cast<int *>(raw(this, 0x108)) = 0x140;
                    *reinterpret_cast<int *>(raw(this, 0xfc)) = 0x3c;
                }
            }

            // Tab from the wheel -> leaderboard view (state 5); leaderboard
            // content itself is SCOPE-CUT (score), but the state transition
            // is kept so Esc can navigate back out cleanly.
            if (*reinterpret_cast<int *>(raw(this, 0xc1cc)) == 0 && *raw(this, 0x44) &&
                !*raw(this, 0x5758)) {
                reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(5);  // orig 0x45a146
                *reinterpret_cast<int *>(raw(this, 0x53d4)) = -1;
                gfx->setpal(100, true);
                *reinterpret_cast<int *>(raw(this, 0x53a0)) = 0;
                *reinterpret_cast<int *>(raw(this, 0x5410)) = 5;
                *reinterpret_cast<int *>(raw(this, 0xc1d0)) = 0;
                *reinterpret_cast<int *>(raw(this, 0xfc)) = 0x3c;
                *reinterpret_cast<int *>(raw(this, 0x28b0)) = 1;
                *reinterpret_cast<int *>(raw(this, 0x108)) = 300;
                *raw(this, 0x4c) = 1;
                *reinterpret_cast<int *>(raw(this, 0x50)) = 2;
                /* SCOPE-CUT: score — scoreclass::resetleaderboards() */
            }

            if (*reinterpret_cast<int *>(raw(this, 0xfc)) != 0)
                goto after_menu;
            state = *reinterpret_cast<int *>(raw(this, 0x53d4));
        }

        if (state > -2) {
            // Background hexagon rotation effect, active during both menus
            // and actual play; also the Esc-to-pause trigger.
            int angle = 0, wedge = 0;
            if (!*raw(this, 0x3f) && *raw(this, 0x40)) {
                angle = *reinterpret_cast<int *>(raw(this, 0x289c)) - *reinterpret_cast<int *>(raw(this, 0x28a8));
                *reinterpret_cast<int *>(raw(this, 0x5558)) = -1;
                wedge = *reinterpret_cast<int *>(raw(this, 0x28a4)) + 1;
                *reinterpret_cast<int *>(raw(this, 0x28a4)) = wedge;
                *reinterpret_cast<int *>(raw(this, 0x28a0)) = angle;
                goto rot_clamp;
            } else if (*raw(this, 0x3f)) {
                angle = *reinterpret_cast<int *>(raw(this, 0x289c)) + *reinterpret_cast<int *>(raw(this, 0x28a8));
                *reinterpret_cast<int *>(raw(this, 0x5558)) = 1;
                wedge = *reinterpret_cast<int *>(raw(this, 0x28a4)) - 1;
                *reinterpret_cast<int *>(raw(this, 0x28a4)) = wedge;
                *reinterpret_cast<int *>(raw(this, 0x28a0)) = angle;
                if (wedge > 10) {
                    *reinterpret_cast<int *>(raw(this, 0x28a4)) = 10;
                    goto rot_clamp2;
                }
            } else {
                // Idle: gently ease this+0x28a0 back to the resting phase
                // (a period-6 slot pattern derived from the wall spacing).
                if (*raw(this, 0x5554)) {
                    int period = (int)(6.0 / (double)(*reinterpret_cast<int *>(raw(this, 0x114)) -
                                                       *reinterpret_cast<double *>(raw(this, 0x150))));
                    int cur = *reinterpret_cast<int *>(raw(this, 0x289c));
                    int phase = cur % period;
                    *reinterpret_cast<int *>(raw(this, 0x15c)) = period;
                    int half = period / 2;
                    if (phase != half) {
                        int lock = *reinterpret_cast<int *>(raw(this, 0x5558));
                        if (lock <= 0) {
                            if (lock != 0) {
                                cur -= *reinterpret_cast<int *>(raw(this, 0x28a8));
                                *reinterpret_cast<int *>(raw(this, 0x28a0)) = cur;
                                int ph2 = cur % period;
                                if (ph2 < half && half <= phase) {
                                    int snap = (cur - ph2) / period;
                                    *raw(this, 300) = (char)snap;
                                    *reinterpret_cast<int *>(raw(this, 0x28a0)) = half + snap * period;
                                }
                            }
                        } else {
                            cur += *reinterpret_cast<int *>(raw(this, 0x28a8));
                            *reinterpret_cast<int *>(raw(this, 0x28a0)) = cur;
                            int ph2 = cur % period;
                            if (half < ph2 && phase <= half) {
                                int snap = (cur - ph2) / period;
                                *reinterpret_cast<int *>(raw(this, 0x28a0)) = half + snap * period;
                            }
                        }
                    }
                }
                wedge = *reinterpret_cast<int *>(raw(this, 0x28a4));
                if (wedge < 0) *reinterpret_cast<int *>(raw(this, 0x28a4)) = wedge + 1;
                else if (wedge > 0) { *reinterpret_cast<int *>(raw(this, 0x28a4)) = wedge - 1; goto rot_clamp; }
                angle = *reinterpret_cast<int *>(raw(this, 0x28a0));
            }
          rot_clamp:
            if (wedge > 10) { *reinterpret_cast<int *>(raw(this, 0x28a4)) = 10; goto rot_clamp2; }
            if (wedge < -10) *reinterpret_cast<int *>(raw(this, 0x28a4)) = -10;
          rot_clamp2:
            if (angle < 0) *reinterpret_cast<int *>(raw(this, 0x28a0)) = angle + 0x168;
            else if (angle > 0x167) *reinterpret_cast<int *>(raw(this, 0x28a0)) = angle - 0x168;

            if (!*raw(this, 0x43)) return;
            if (*raw(this, 0x4c)) return;
            *reinterpret_cast<int *>(raw(this, 0x28ac)) = 2;
            *raw(this, 0x4c) = 1;
            *raw(this, 0xc1c8) = 1;  // pause-menu trigger
            return;
        }
    }

  after_menu:
    // Initial splash: wait ~1s (this+0x108==camera settled), then Enter
    // opens the mode-select wheel (0x5534==1) for the very first time, or
    // (==2) returns to a plain title/arcade state.
    {
        int splash = *reinterpret_cast<int *>(raw(this, 0x5534));
        if (splash > 0 && *reinterpret_cast<int *>(raw(this, 0x108)) == 0x140) {
            int &timer = *reinterpret_cast<int *>(raw(this, 0x5538));
            timer++;
            if (timer < 0x3c) return;
            if (splash == 1) {
                if (!*raw(this, 0x41) || *raw(this, 0xc1)) return;
                *reinterpret_cast<int *>(raw(this, 0x5534)) = 0;
                *reinterpret_cast<int *>(raw(this, 0x5538)) = 0;
                reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(5);  // orig 0x45a2cb
                int unlocked = gc->lastunlocked();
                *reinterpret_cast<int *>(raw(this, 0x53d4)) = 6 - unlocked;
                *reinterpret_cast<int *>(raw(this, 0x5414)) = 6 - unlocked;
                gc->stageselect();
                *reinterpret_cast<int *>(raw(this, 0xe0)) = 5;
                *reinterpret_cast<int *>(raw(this, 0xdc)) = 10;
                *reinterpret_cast<int *>(raw(this, 0x114)) = 6;
                *raw(this, 0x3e11c) = 0;
                *reinterpret_cast<int *>(raw(this, 0x50)) = 1;
                *reinterpret_cast<int *>(raw(this, 0x5410)) = 0;
                *reinterpret_cast<int *>(raw(this, 0xc1d0)) = 0;
                *reinterpret_cast<int *>(raw(this, 0x28a0)) =
                    *reinterpret_cast<int *>(raw(this, 0x5414)) * 0x3c + 0x1e;
                return;
            }
            if (splash != 2) return;
            if (!*raw(this, 0x41) || *raw(this, 0xc1)) return;
            *reinterpret_cast<int *>(raw(this, 0x5534)) = 0;
            *reinterpret_cast<int *>(raw(this, 0x5538)) = 0;
            reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(5);  // orig 0x459c0c
            gc->stageselect();
            reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(5);  // orig 0x459c22
            *reinterpret_cast<int *>(raw(this, 0xe0)) = 5;
            *reinterpret_cast<int *>(raw(this, 0xdc)) = 10;
            *reinterpret_cast<int *>(raw(this, 0x114)) = 6;
            *raw(this, 0x3e11c) = 0;
            *reinterpret_cast<int *>(raw(this, 0x53d4)) = -1;
            gfx->setpal(100, true);
            *reinterpret_cast<int *>(raw(this, 0x53a0)) = 0;
            *reinterpret_cast<int *>(raw(this, 0xfc)) = 0x3c;
            *reinterpret_cast<int *>(raw(this, 0x28b0)) = 1;
            *reinterpret_cast<int *>(raw(this, 0x108)) = 300;
            *reinterpret_cast<int *>(raw(this, 0x5410)) = 1;
            *raw(this, 0x4c) = 1;
            *reinterpret_cast<int *>(raw(this, 0x5414)) = 0;
            *reinterpret_cast<int *>(raw(this, 0x50)) = 3;
            return;
        }
    }

    /* SCOPE-CUT: credits — the 'C'/'c' launch-URL flags (this+0x28f8/9,
       set above but never fed by a producer in this port since the
       credits-link menu items are cut) would open a browser here via
       gameclass::gotourl(); no-op. */

    // this+0x53d4 == -1: the "-1 menu" key dispatch on this+0x5410
    // (0=title,1=mode2,2=credits,3=?,4=options,5..7=leaderboard,8=options
    // submenu,9=username entry). Original 0x45957d -> 0x459930. NOTE this
    // runs on the pulse!=0 path (this+0xfc is 100 the whole time the title
    // is up), NOT inside the 0xfc==0 gate above — that gate only covers the
    // wheel/rotation machines. Title (menu 0), options (menu 4) and mode2
    // (menu 1) navigation are kept faithful; the other screens' *action*
    // bodies are SCOPE-CUT (score/settings/arcade/credits/text) but Esc
    // back out is honoured below so the player is never stuck.
    // this+0xc1cc (touch mode) is always 0 in this port.
    if (*reinterpret_cast<int *>(raw(this, 0x53d4)) == -1) {
        int menu = *reinterpret_cast<int *>(raw(this, 0x5410));
        if (menu == 0) {
            // Title: 3 rows on this+0xc1d0 (0=start,1=options,2=mode2),
            // left/right cycle, this+0xb4 is the button-bounce cooldown.
            if (*reinterpret_cast<int *>(raw(this, 0xb4)) > 0) {
                (*reinterpret_cast<int *>(raw(this, 0xb4)))--;
            } else {
                if (*raw(this, 0x3f)) {
                    *reinterpret_cast<int *>(raw(this, 0xb4)) = 8;
                    *reinterpret_cast<int *>(raw(this, 0xc1d0)) =
                        (*reinterpret_cast<int *>(raw(this, 0xc1d0)) + 2) % 3;
                    reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(12);
                }
                if (*raw(this, 0x40)) {
                    *reinterpret_cast<int *>(raw(this, 0xb4)) = 8;
                    *reinterpret_cast<int *>(raw(this, 0xc1d0)) =
                        (*reinterpret_cast<int *>(raw(this, 0xc1d0)) + 1) % 3;
                    reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(12);
                }
            }
            if (*raw(this, 0x41)) {
                int row = *reinterpret_cast<int *>(raw(this, 0xc1d0));
                if (row == 0) {
                    // START: open the mode-select wheel. stageselect() sets
                    // curstage=-2 AND resets this+0xfc to 0, re-arming the
                    // pulse-gated wheel machine above for the next frame.
                    gc->stageselect();
                    *reinterpret_cast<int *>(raw(this, 0x5414)) = 0;
                    reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(11);
                    *reinterpret_cast<int *>(raw(this, 0x5410)) = 0;
                    *reinterpret_cast<int *>(raw(this, 0xc1d0)) = 0;
                } else if (row == 1) {
                    *reinterpret_cast<int *>(raw(this, 0x5410)) = 4;
                    *reinterpret_cast<int *>(raw(this, 0xc1d0)) = 0;
                    *raw(this, 0x4c) = 1;
                    reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(11);
                    *reinterpret_cast<int *>(raw(this, 0x5414)) = 0;
                    *reinterpret_cast<int *>(raw(this, 0x50)) = 3;
                } else {
                    *reinterpret_cast<int *>(raw(this, 0x5410)) = 1;
                    *raw(this, 0x4c) = 1;
                    reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(11);
                    *reinterpret_cast<int *>(raw(this, 0x5414)) = 0;
                    *reinterpret_cast<int *>(raw(this, 0x50)) = 3;
                }
            }
            if (*raw(this, 0x43) && !*raw(this, 0x4c))
                ofExit(0);  // Esc at the title quits
        } else if (menu == 1) {
            // mode2 screen: 3 items on this+0x5414, left/right cycle; OK has
            // no keyboard action here in the original (touch/C-key only).
            if (*reinterpret_cast<int *>(raw(this, 0xb4)) > 0) {
                (*reinterpret_cast<int *>(raw(this, 0xb4)))--;
            } else {
                if (*raw(this, 0x3f)) {
                    *reinterpret_cast<int *>(raw(this, 0xb4)) = 8;
                    *reinterpret_cast<int *>(raw(this, 0x5414)) =
                        (*reinterpret_cast<int *>(raw(this, 0x5414)) + 2) % 3;
                    reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(12);
                }
                if (*raw(this, 0x40)) {
                    *reinterpret_cast<int *>(raw(this, 0xb4)) = 8;
                    *reinterpret_cast<int *>(raw(this, 0x5414)) =
                        (*reinterpret_cast<int *>(raw(this, 0x5414)) + 1) % 3;
                    reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(12);
                }
            }
            if (*raw(this, 0x43) && !*raw(this, 0x4c)) {
                reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(5);
                *reinterpret_cast<int *>(raw(this, 0x5410)) = 0;
                *reinterpret_cast<int *>(raw(this, 0xc1d0)) = 2;
                *raw(this, 0x4c) = 1;
                *reinterpret_cast<int *>(raw(this, 0x50)) = 2;
            }
            /* SCOPE-CUT: credits — C/c here opens the credits screen
               (menu 2, setpal(101)). */
        } else if (menu == 4) {
            // Options: 6 rows on this+0xc1d0, left|up / right|down cycle.
            if (*reinterpret_cast<int *>(raw(this, 0xb4)) > 0) {
                (*reinterpret_cast<int *>(raw(this, 0xb4)))--;
            } else {
                if (*raw(this, 0x3f) || *raw(this, 0x3d)) {
                    *reinterpret_cast<int *>(raw(this, 0xb4)) = 8;
                    *reinterpret_cast<int *>(raw(this, 0xc1d0)) =
                        (*reinterpret_cast<int *>(raw(this, 0xc1d0)) + 5) % 6;
                    reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(12);
                }
                if (*raw(this, 0x40) || *raw(this, 0x3e)) {
                    *reinterpret_cast<int *>(raw(this, 0xb4)) = 8;
                    *reinterpret_cast<int *>(raw(this, 0xc1d0)) =
                        (*reinterpret_cast<int *>(raw(this, 0xc1d0)) + 1) % 6;
                    reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(12);
                }
            }
            /* SCOPE-CUT: settings — OK on row 0 toggles fullscreen
               (this+0x2c, graphicsclass::updategraphicsmode +
               gameclass::savesettings); other rows likewise write settings.
               All no-ops here: the options screen has no visible text yet
               and this port runs windowed. */
            if (*raw(this, 0x43) && !*raw(this, 0x4c)) {
                reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(5);
                *reinterpret_cast<int *>(raw(this, 0x5410)) = 0;
                *reinterpret_cast<int *>(raw(this, 0xc1d0)) = 1;
                *raw(this, 0x4c) = 1;
                *reinterpret_cast<int *>(raw(this, 0x50)) = 2;
            }
        }
        // menus 2,3,5..8,10 (credits/leaderboards/options submenu):
        // SCOPE-CUT actions; the Esc dispatch below still exits them.
    }

    // Esc dispatch outside the -1 menu (original 0x4595d4): pause-adjacent
    // states 4/-2 back out; an in-run Esc re-opens stage select.
    if (*raw(this, 0x43) && !*raw(this, 0x4c)) {
        int state = *reinterpret_cast<int *>(raw(this, 0x53d4));
        if (state == 4 || state < 0) {
            if (state == -2) {
                reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(5);  // orig 0x45a3f4
                *reinterpret_cast<int *>(raw(this, 0x53d4)) = -1;
                gfx->setpal(100, true);
                *reinterpret_cast<int *>(raw(this, 0x53a0)) = 0;
                *reinterpret_cast<int *>(raw(this, 0x5410)) = 0;
                *reinterpret_cast<int *>(raw(this, 0xc1d0)) = 0;
                *reinterpret_cast<int *>(raw(this, 0xfc)) = 0x3c;
                *reinterpret_cast<int *>(raw(this, 0x28b0)) = 1;
                *reinterpret_cast<int *>(raw(this, 0x108)) = 300;
                *raw(this, 0x4c) = 1;
                *reinterpret_cast<int *>(raw(this, 0x50)) = 2;
            }
        } else {
            reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(5);  // orig 0x45a54c
            *reinterpret_cast<int *>(raw(this, 0x5414)) =
                (6 - ((*raw(this, 0x5428) == 0 ? 0 : 3) + state)) % 6;
            gc->stageselect();
            *reinterpret_cast<int *>(raw(this, 0x5410)) = 0;
            *reinterpret_cast<int *>(raw(this, 0xc1d0)) = 0;
            *reinterpret_cast<int *>(raw(this, 0xe0)) = 5;
            *reinterpret_cast<int *>(raw(this, 0xdc)) = 10;
            *reinterpret_cast<int *>(raw(this, 0x114)) = 6;
            *raw(this, 0x3e11c) = 0;
            *raw(this, 0x4c) = 1;
            *reinterpret_cast<int *>(raw(this, 0x28a0)) =
                *reinterpret_cast<int *>(raw(this, 0x5414)) * 0x3c + 0x1e;
        }
    }

    if (*reinterpret_cast<int *>(raw(this, 0xc1cc)) == 0 && *raw(this, 0x44) &&
        *reinterpret_cast<int *>(raw(this, 0x108)) == 0x140 &&
        *reinterpret_cast<int *>(raw(this, 0x5410)) < 5 && !*raw(this, 0x5758)) {
        reinterpret_cast<musicclass *>(raw(this, 0x20a20))->playef(5);  // orig 0x45a3a8
        *reinterpret_cast<int *>(raw(this, 0x53d4)) = -1;
        gfx->setpal(100, true);
        *reinterpret_cast<int *>(raw(this, 0x53a0)) = 0;
        *reinterpret_cast<int *>(raw(this, 0x5410)) = 5;
        *reinterpret_cast<int *>(raw(this, 0xc1d0)) = 0;
        *reinterpret_cast<int *>(raw(this, 0xfc)) = 0x3c;
        *reinterpret_cast<int *>(raw(this, 0x28b0)) = 1;
        *reinterpret_cast<int *>(raw(this, 0x108)) = 300;
        *raw(this, 0x4c) = 1;
        *reinterpret_cast<int *>(raw(this, 0x50)) = 2;
        /* SCOPE-CUT: score — scoreclass::resetleaderboards() */
    }

    // The critical "confirm mode-select wheel -> start playing" trigger:
    // Up or Enter, camera settled, and a stage already latched. The original
    // (0x45964f: test/js) requires curstage >= 0 — the wheel's own OK handler
    // above sets curstage=0/1/2 first, then THIS fires on the same frame's
    // fall-through. (A previous >= -1 bound here made it fire at the title.)
    if ((*raw(this, 0x3d) || *raw(this, 0x41)) && !*raw(this, 0xc1) &&
        *reinterpret_cast<int *>(raw(this, 0x108)) == 0x140 &&
        *reinterpret_cast<int *>(raw(this, 0x53d4)) >= 0) {
        *reinterpret_cast<int *>(raw(this, 0x50)) = 0;
        *reinterpret_cast<int *>(raw(this, 0x28f0)) = 0;
        *reinterpret_cast<int *>(raw(this, 0x558c)) = -1;
        *reinterpret_cast<int *>(raw(this, 0x5594)) = -1;
        int best = gc->getbesttime_stage();
        gc->setrank(best);
        *reinterpret_cast<int *>(raw(this, 0x5460)) = 0;
        if (*reinterpret_cast<int *>(raw(this, 0x28ec)) < 5) {
            *reinterpret_cast<int *>(raw(this, 0x5464)) = *reinterpret_cast<int *>(
                raw(this, 0x5448 + 4 * *reinterpret_cast<int *>(raw(this, 0x28ec))));
        } else {
            *reinterpret_cast<int *>(raw(this, 0x5464)) = gc->getbesttime_stage();
        }

        int state = *reinterpret_cast<int *>(raw(this, 0x53d4));
        if (state < -1 || *reinterpret_cast<int *>(raw(this, 0x5530)) != 0) {
            if (!*raw(this, 0x5525)) {
                gfx->detach();
                state = *reinterpret_cast<int *>(raw(this, 0x53d4));
            }
        } else {
            *raw(this, 0x5525) = 1;
            *reinterpret_cast<int *>(raw(this, 0x5528)) = 0;
        }
        /* SCOPE-CUT: score — scoreclass::getleaderboard() */

        state = *reinterpret_cast<int *>(raw(this, 0x53d4));
        bool hyper = *raw(this, 0x5428) != 0;
        int curPal = *reinterpret_cast<int *>(raw(this, 0xebcc));
        int *seedField = reinterpret_cast<int *>(raw(this, 0x28b0));
        int prevSeed = *seedField;
        int seed;
        musicclass *mc = reinterpret_cast<musicclass *>(raw(this, 0x20a20));
        if (state == 0) {
            gc->restart();
            // orig 0x45a8bf: track 1 + start chimes
            mc->play(1); mc->playef(0); mc->playef(3);
            *reinterpret_cast<int *>(raw(this, 0x53c8)) = 0;
            *reinterpret_cast<int *>(raw(this, 0x28a8)) = 7;
            *reinterpret_cast<int *>(raw(this, 0x164)) = 0;
            if (!hyper) {
                if (curPal != 0) gfx->changepal(0);
                do { seed = (int)ofRandom(2.0f); } while (seed == prevSeed);
                *seedField = seed;
            } else {
                if (curPal != 3) gfx->setpal(3, false);
                do { seed = (int)ofRandom(2.0f); } while (seed + 4 == prevSeed);
                *seedField = seed + 4;
                gc->restarthyper();
                *reinterpret_cast<int *>(raw(this, 0x2884)) = 0x1f;
                *reinterpret_cast<int *>(raw(this, 0x5424)) = 1;
                *reinterpret_cast<int *>(raw(this, 0x2890)) = 0x21;
            }
        } else if (state == 1) {
            gc->restart();
            // orig 0x45ad99: track 2 + start chimes
            mc->play(2); mc->playef(0); mc->playef(3);
            *reinterpret_cast<int *>(raw(this, 0x53c8)) = 1;
            *reinterpret_cast<int *>(raw(this, 0x28a8)) = 7;
            if (!hyper) {
                do { seed = (int)ofRandom(2.0f); } while (seed == prevSeed);
                *seedField = seed;
                if (curPal != 5) gfx->changepal(5);
            } else {
                if (curPal != 6) gfx->setpal(6, false);
                do { seed = (int)ofRandom(2.0f); } while (seed + 4 == prevSeed);
                *seedField = seed + 4;
                gc->restarthyper();
                *reinterpret_cast<int *>(raw(this, 0x2884)) = 0x33;
                *reinterpret_cast<int *>(raw(this, 0x5424)) = 1;
                *reinterpret_cast<int *>(raw(this, 0x2890)) = 0x21;
            }
        } else if (state == 2) {
            gc->restart();
            // orig 0x45973c: track 3 + start chimes
            mc->play(3); mc->playef(0); mc->playef(3);
            *reinterpret_cast<int *>(raw(this, 0x53c8)) = 1;
            *reinterpret_cast<int *>(raw(this, 0x28a8)) = 9;
            if (!hyper) {
                do { seed = (int)ofRandom(2.0f); } while (seed + 2 == prevSeed);
                *seedField = seed + 2;
                if (curPal < 10) gfx->changepal(10);
            } else {
                if (curPal != 9) gfx->setpal(9, false);
                do { seed = (int)ofRandom(2.0f); } while (seed + 4 == prevSeed);
                *seedField = seed + 4;
                gc->restarthyper();
                *reinterpret_cast<int *>(raw(this, 0x2884)) = 0x33;
                *reinterpret_cast<int *>(raw(this, 0x5424)) = 1;
                *reinterpret_cast<int *>(raw(this, 0x2890)) = 0x28;
            }
        }
    }
}
void superhex::generickeypoll() {
    // Consolidated input flags (0x3d..0x44): up, down, left, right, confirm,
    // (unused here), clear/esc, tab -- each ORs together its arrow/WASD/alt
    // key bindings, keyed off the raw keystate array built by keyPressed().
    for (int off = 0x3d; off <= 0x44; off++)
        *raw(this, off) = 0;

    if (*raw(this, 0x3e388) || *raw(this, 0x3e265) || *raw(this, 0x3e285))  // LEFT/A/a
        *raw(this, 0x3f) = 1;
    if (*raw(this, 0x3e38a) || *raw(this, 0x3e268) || *raw(this, 0x3e288) ||
        *raw(this, 0x3e270) || *raw(this, 0x3e290))  // RIGHT/D/d/L/l
        *raw(this, 0x40) = 1;
    if (*raw(this, 0x3e389) || *raw(this, 0x3e27b) || *raw(this, 0x3e29b))  // UP/W/w
        *raw(this, 0x3d) = 1;
    if (*raw(this, 0x3e38b) || *raw(this, 0x3e277) || *raw(this, 0x3e298))  // DOWN/S/t
        *raw(this, 0x3e) = 1;
    if (*raw(this, 0x3e27e) || *raw(this, 0x3e244) || *raw(this, 0x3e27a) ||
        *raw(this, 0x3e231))  // Z/SPACE/V/RETURN
        *raw(this, 0x41) = 1;
    if (*raw(this, 0x3e23f))  // ESC
        *raw(this, 0x43) = 1;
    if (*raw(this, 0x3e22d))  // TAB
        *raw(this, 0x44) = 1;

    if (*raw(this, 0x3e60d)) {  // any mouse button down
        if (!*raw(this, 0x3e220)) {
            if (*raw(this, 0x3e222))
                *raw(this, 0x40) = 1;
            else if (*raw(this, 0x3e221))
                *raw(this, 0x43) = 1;
        } else if (!*raw(this, 0x3e222)) {
            *raw(this, 0x3f) = 1;
        } else {
            *raw(this, 0x41) = 1;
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

    if (*raw(this, 0x4c)) {
        if (!(*raw(this, 0x41) || *raw(this, 0x40) || *raw(this, 0x3f) || *raw(this, 0x42) ||
              *raw(this, 0x3e) || *raw(this, 0x3d) || *raw(this, 0x43))) {
            *raw(this, 0x4c) = 0;
        } else {
            *raw(this, 0x41) = 0;
            *raw(this, 0x42) = 0;
            *raw(this, 0x3d) = 0;
            *raw(this, 0x3e) = 0;
            *raw(this, 0x3f) = 0;
            *raw(this, 0x40) = 0;
            *raw(this, 0x43) = 0;
        }
    }
}
