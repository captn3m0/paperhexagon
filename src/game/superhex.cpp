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

    (*(int *)((char*)&_gc + 0xa4)) = 0;
    gc->start(_music);
    _gc.field_38 = 2;
    (*((char*)&_gc + 0x5598)) = 1;
    (*(int *)((char*)&_gc + 0x559c)) = 0x2d;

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
    /* SCOPE-CUT: score/settings — gameclass::savesettings() writes to the
       real user config dir; not needed for rendering+input only. */
}

void superhex::windowResized(int w, int h) {
    ofLog(OF_LOG_NOTICE, "windowResized(%d, %d)", w, h);
    // gameclass+0x14: "3D-projection enabled" flag. When off, the game
    // doesn't support arbitrary window sizes, so force it back.
    if (_gc.fullscreen == 0) {
        ofSetWindowShape(768, 480);
        w = 768; h = 480;
    }
    // PORT: recompute the 3D projection for the actual window size (see the
    // prepareGame note) so the scene stays centred after any resize.
    (&_gfx)
        ->setwindowsize(_device, 1, w, h);
}

void superhex::keyPressed(int key) {
    if (key < 0 || 0x3e224 + key >= 0x3ecd8) return;  // guard OOB keycodes
    (*(_tail + 0x4 + (key))) = 1;
}
void superhex::keyReleased(int key) {
    if (key < 0 || 0x3e224 + key >= 0x3ecd8) return;
    (*(_tail + 0x4 + (key))) = 0;
}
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

    (*(int *)((char*)&_gc + 0x5538)) = _gfx.gfield_8;

    static int gfxResume = 0;
    if (gfxResume == 0) {
        gfx->setpal(100, true);
        gfxResume = 1;
    } else {
        gfx->setpal((*(int *)((char*)&_gfx + 0x29f4)), false);
    }

    int gfxW = _gfx.gfield_0;
    int gfxH = _gfx.gfield_4;
    _device.width = gfxW;
    (*(int *)((char*)&_gc + 0x5504)) = gfxW;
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
        ((std::string *)((char*)&_gc + 0x5458 + (8 * i)))
            ->assign((*(std::string *)((char*)&_device + 0x0 + (8 * i))));
    (*(int *)((char*)&_gc + 0x54f8)) = _device.devicemode;
    _gc.graphicsmode = _device.deviceparam;

    gc->initfov();

    (*(int *)((char*)&_gc + 0x1c)) = gfxW;
    (*(int *)((char*)&_gc + 0x20)) = gfxH;
    gfx->updategraphicsmode(*gc, false);

    if (_gc.fullscreen != 0)
        ofToggleFullscreen();

    (*((char*)&_gfx + 0x1245c)) = 1;
}
void superhex::gamerender() {
    helpclass     *hc  = (&_help);
    graphicsclass *gfx = (&_gfx);
    gameclass     *gc  = (&_gc);

    if ((*((char*)&_gfx + 0x1245c)) != 0) {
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
        (*(int *)((char*)&_gc + 0xf4)) = v;
        gfx->updatepal(v);
    }
    if ((*(int *)((char*)&_gc + 0xc8)) > 0)
        gfx->flashlight();

    if (_gc.curstage == 4)
        gfx->compose3dframe_ending(*gc, *hc);
    else
        gfx->compose3dframe(*gc, *hc);
    gc->transformscene(*gfx);

    int total = _gc.field_5418 +
                _gc.field_541c +
                _gc.field_5420;
    _gfx.vcount = 0;
    _gfx.index_count = 0;
    _gc.field_542c = total;
    for (int i = 0; i < total; i++) {
        int idx = (*(int *)((char*)&_gc + 0x4548 + (4 * i)));
        int x   = (*(int *)((char*)&_gc + 0x49f8 + (4 * i)));
        int y   = (*(int *)((char*)&_gc + 0x4ea8 + (4 * i)));
        if (idx == -1)
            gfx->addvertex(x, y, 0, 0, 0, 0);
        else
            gfx->addvertex(x, y, 0, gfx->light_r[idx], gfx->light_g[idx], gfx->light_b[idx]);
    }

    ofBackground(gfx->light_r[0], gfx->light_g[0], gfx->light_b[0], 0xff);
    ofxShapeBatchRenderer *sbr = (*(ofxShapeBatchRenderer * *)((char*)&_gfx + 0x12430));
    sbr->clear();

    if (_gc.curstage == 4) {
        gfx->draw3dscene_ending(*gc);
        sbr->draw();
    } else {
        gfx->draw3dscene(*gc);
        if ((*(int *)((char*)&_gc + 0xc8)) < 1) {
            gc->drawgui_shapes(*gfx, *hc);
            sbr->draw();
            // HUD/menu text: the real C++ hand-port (orig call @0x4634e4,
            // right after the shape batch flush).
            gc->drawgui_text(*gfx, *hc);
        }
    }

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
void superhex::gamelogic() {
    gameclass *gc = (&_gc);
    graphicsclass *gfx = (&_gfx);
    int iVar1, iVar6, iVar7;
    int rRoll, seedRoll, prevSeedRoll;  // scratch vars for goto-crossed dice rolls
    unsigned int uVar4;

    /* SCOPE-CUT: score — scoreclass::updatescoreapi() */

    // Splash-icon fade-out flag/timer set by setup() (0x55b0/0x55b4).
    if ((*((char*)&_gc + 0x5598))) {
        if ((*(int *)((char*)&_gc + 0x559c)) < 1) {
            (*((char*)&_gc + 0x5598)) = 0;
            // orig 0x45cfc6: the title "begin" chime fires when the countdown
            // expires (frame 45); the call itself is traced game logic.
            (&_music)->playef(15);
        } else {
            ((*(int *)((char*)&_gc + 0x559c)))--;
        }
    }

    // Mode-select wheel: live palette preview for the currently-hovered wedge.
    if (_gc.curstage == -2) {
        int wedge = (*(int *)((char*)&_gc + 0x53fc));
        int wantPal = -1;
        if (wedge == 0) wantPal = 0;
        else if (wedge == 5) wantPal = 5;
        else if (wedge == 4) wantPal = 10;
        else if (wedge == 3) { if (_gc.compl_a[0] == 1) wantPal = 3; }
        else if (wedge == 2) { if (_gc.compl_a[1] == 1) wantPal = 6; }
        else if (wedge == 1) { if (_gc.compl_a[2] == 1) wantPal = 9; }
        if (wantPal < 0) wantPal = 100;
        if ((*(int *)((char*)&_gfx + 0x29f4)) != wantPal)
            gfx->setpal(wantPal, false);
    }

    gc->updatevisualeffects(_help);

    if ((*(int *)((char*)&_gc + 0x5400)) > 0)
        ((*(int *)((char*)&_gc + 0x5400)))--;

    iVar1 = _gc.start_pulse;
    if (iVar1 < 1) {
        // Level-up ramp: five thresholds (bar_start..bar_cur-ish fields at
        // 0x5448/0x544c/0x5450/0x5454/0x5458/0x545c) advance this+0x28f0
        // 0->6, each calling gc->levelup(n); the fifth calls gc->winlevel().
        if (!(*((char*)&_gc + 0x550d)) && _gc.curstage >= -1 &&
            _gc.field_5408 < 2 &&
            _gc.curstage < 4) {
            int best = gc->getbesttime_stage();
            int &dist = _gc.current_time;
            if (dist < best) {
                dist++;
                if (gc->getbesttime_stage() <= dist) {
                    // Record-cross frame (orig 0x45c98d): save it, start the
                    // 45-frame "NEW RECORD" flash, voice "excellent" + chime.
                    gc->setbesttime(dist);
                    _gc.damage_flash_timer = 0x2d;
                    musicclass *m = (&_music);
                    m->playef(1);
                    m->playef(3);
                }
            } else {
                dist++;
                gc->setbesttime(dist);
            }
            iVar1 = dist;
            int &prog = _gc.field_28d8;
            if (_gc.levelthresh[0] < iVar1 && prog == 0) {
                prog = 1;
                _gc.pulse_decay_timer = 0x1e;
                if (_gc.cur_stage_num < 1) gc->levelup(1);
                { musicclass *m = (&_music); m->playef(5); m->playef(6); }
            } else if (_gc.levelthresh[1] < iVar1 && prog == 1) {
                prog = 2;
                _gc.pulse_decay_timer = 0x1e;
                if (_gc.cur_stage_num < 2) gc->levelup(2);
                { musicclass *m = (&_music); m->playef(5); m->playef(7); }  // triangle
            } else if (_gc.levelthresh[2] < iVar1 && prog == 2) {
                prog = 3;
                _gc.pulse_decay_timer = 0x1e;
                if (_gc.cur_stage_num < 3) gc->levelup(3);
                { musicclass *m = (&_music); m->playef(5); m->playef(8); }  // square
            } else if (_gc.levelthresh[3] < iVar1 && prog == 3) {
                prog = 4;
                _gc.pulse_decay_timer = 0x1e;
                if (_gc.cur_stage_num < 4) gc->levelup(4);
                { musicclass *m = (&_music); m->playef(5); m->playef(9); }  // pentagon
            } else if (_gc.levelthresh[4] < iVar1 && prog == 4) {
                prog = 5;
                _gc.pulse_decay_timer = 0x1e;
                if (_gc.cur_stage_num < 5) gc->levelup(5);
                { musicclass *m = (&_music); m->playef(5); m->playef(10); }  // hexagon
                gc->winlevel();
            } else if (_gc.levelthresh[5] < iVar1 && prog == 5) {
                prog = 6;
                _gc.pulse_decay_timer = 0x1e;
                if (_gc.cur_stage_num < 5) gc->levelup(5);
                { musicclass *m = (&_music); m->playef(5); m->playef(13); }  // awesome
            }
            iVar1 = _gc.start_pulse;
        }
        // Camera zoom-out (0x108) relaxes back toward its resting value.
        if (_gc.start_camera > 0x28) {
            int z = _gc.start_camera - 0x14;
            _gc.start_camera = z;
            if (z < 0x28) {
                _gc.start_camera = 0x28;
                _gc.check_collisions_flag = 1;
                (*(int *)((char*)&_gc + 0x2870)) = 100;
            }
        }
    } else {
        // Post-win countdown (started by winlevel() setting this+0x5420=1,
        // handled below): tick up to 100.
        if (iVar1 < 100) {
            iVar1++;
            _gc.start_pulse = iVar1;
            /* SCOPE-CUT: score — at iVar1==10 the original reports the run's
               score/achievement via scoreclass::reportScore()/
               reportAchievement() and gameclass::savescore() (disk IO and
               network); no state needed by the rest of this function
               depends on their result. */
            if (iVar1 == 10) {
                // orig 0x45c33c: run-end sting + arcade highscore check fire
                // at pulse tick 10 (the network reporting above stays cut).
                if (!(*((char*)&_gc + 0x550d)) &&
                    _gc.field_551c == 0) {
                    if (!_gc.arcademode) {
                        if ((*((char*)&_gc + 0xc1b0))) {
                            (*((char*)&_gc + 0xc1b0)) = 0;
                        } else {
                            (&_music)->playef(2);
                        }
                    } else {
                        gc->checkhighscore();
                        if (_gc.field_5748 == -1)
                            (&_music)->playef(2);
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
            if (!(*((char*)&_gc + 0x550d))) {
                int z = _gc.start_camera + 0x14;
                (*(int *)((char*)&_gc + 0x2870)) = -40;
                _gc.start_camera = z;
                if (z > 199) {
                    if (_gc.field_551c == 3) {
                        /* SCOPE-CUT: secret ending —
                           gameclass::secretending(gfx, music) */
                        z = _gc.start_camera;
                    } else {
                        // Run-end "wonderful" stinger (orig 0x45ce26), one-shot
                        // gated on gfx+0x2884 (this+0xea5c, set by attach()).
                        if (!_gfx.attached) {
                            int sp = _gc.field_551c;
                            if (sp > 0 ||
                                (_gc.arcademode &&
                                 _gc.field_5748 >= 0))
                                (&_music)->playef(14);
                        }
                        gfx->attach();
                        z = _gc.start_camera;
                    }
                    if (z > 0x140) {
                        _gc.field_5574 = -1;
                        _gc.field_557c = -1;
                        _gc.start_camera = 0x140;
                        _gc.check_collisions_flag = 1;
                        (&_music)->stop();  // orig 0x45cea7
                        iVar1 = _gc.start_pulse;
                        goto post_snap_loop;
                    }
                }
                if (z < 300) {
                    _gc.field_38 = 2;
                    _gc.field_53f8 = 0;
                    (*(int *)((char*)&_gc + 0x5400)) = 10;
                }
                iVar1 = _gc.start_pulse;
            } else {
                int z = _gc.start_camera + 0x14;
                (*(int *)((char*)&_gc + 0x2870)) = -40;
                _gc.start_camera = z;
                if (z > 0xa0) {
                    (*(int *)((char*)&_gc + 0x5510)) = 2;
                    (*(int *)((char*)&_gc + 0x5514)) = 0;
                    gc->restart();
                    iVar1 = _gc.start_pulse;
                }
            }
        }
    }
  post_snap_loop:
    // Per-lane wall proximity: recompute the player's current side from the
    // display angle, and for the nearest wall on that side either snap the
    // display angle back in sync (very wide "solid" segments) or mark that
    // a wall was just safely passed (this+0x28ac).
    if (_gc.field_2894 > 0)
        (_gc.field_2894)--;

    {
        int angle = _gc.start_val_b;
        int sides = _gc.start_divisor;
        int degPerSide = 0x168 / sides;
        *reinterpret_cast<int *>(raw(this, 300)) = angle / degPerSide;

        int enemyCount = _gc.enemy_count;
        if (enemyCount > 0) {
            for (int i = 0; i < enemyCount; i++) {
                char *elem = ((char*)&_gc + 0x150 + (i * 0x14));
                bool active = elem[0x10] != 0;
                int side = *reinterpret_cast<int *>(elem + 0);
                int dist = *reinterpret_cast<int *>(elem + 4);
                int mySide = *reinterpret_cast<int *>(raw(this, 300));
                if (!active || side != mySide || dist > 0x96) continue;
                if (dist < 0x91 - _gc.field_2878) {
                    int width = *reinterpret_cast<int *>(elem + 8);
                    if (width > 199) {
                        // orig 0x45c6e4..0x45c702: the snap WRITES the live
                        // angle (0x28a0) back to prev (0x289c) — this is the
                        // lateral wall-block (rotation into a wide wall is
                        // rejected for the frame). Dropping the 0x28a0 store
                        // let the port rotate through walls (7°/frame drift
                        // from frame 349 of steer_and_die).
                        (*(int *)((char*)&_gc + 0x5540)) = 0;
                        angle = _gc.start_val_a;
                        _gc.start_val_b = angle;
                        *reinterpret_cast<int *>(raw(this, 300)) = angle / degPerSide;
                    }
                    continue;
                }
                _gc.field_2894 = 1;
            }
            angle = _gc.start_val_b;
        }
        _gc.start_val_a = angle;
    }

    // Per-frame obstacle-timer tick + the winlevel()-triggered flash/clear
    // sequence. iVar1 here still carries gc->start_pulse from above.
    if (_gc.curstage == 4 &&
        _gc.field_551c == 3) {
        _gc.field_2894 = 0;
        iVar7 = (*(int *)((char*)&_gc + 0x2870));
      tick_dispatch:
        if (iVar1 == 0) {
            if (_gc.wave_kind_flag < 1) {
                if (iVar7 < 10) {
                    iVar7++;
                    (*(int *)((char*)&_gc + 0x2870)) = iVar7;
                    goto tick_check2;
                }
            } else {
                int v = _gc.wave_kind_flag - 1;
                _gc.wave_kind_flag = v;
                if (iVar7 < 8) goto tick_check2;
                if (v < 400) (*(int *)((char*)&_gc + 0x2870)) = iVar7 - 1;
            }
        } else {
          tick_check2:
            if (iVar7 < 2) goto tick_decay;
        }
        if (_gc.pulse_cooldown < 1) {
            int cnt = _gc.enemy_count;
            if (cnt > 0) {
                int step = _gc.field_2878;
                // elem layout matches enemyclass: field0@0, distance@4,
                // width@8, fieldc@0xc, active@0x10.
                for (int i = 0; i < cnt; i++) {
                    char *elem = ((char*)&_gc + 0x150 + (i * 0x14));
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
                                _gc.field_140 = 1;
                                _gc.field_5414 = 0;
                            } else if (field0 == 0x15) {
                                _gc.field_140 = 2;
                                _gc.field_5414 = 0;
                            } else if (field0 == 0x16) {
                                _gc.visual_pulse_state = 1;
                            }
                        }
                        elem[0x10] = 0;
                    }
                }
            }
        } else {
            (_gc.wave_delay)++;
        }
    } else {
        if (_gc.field_2894 < 1) {
            iVar7 = (*(int *)((char*)&_gc + 0x2870));
            goto tick_dispatch;
        }
        if (iVar1 != 0) {
            iVar7 = (*(int *)((char*)&_gc + 0x2870));
            goto tick_check2;
        }
        if (_gc.field_5408 == 1) {
            // winlevel() fired: flash + clear + begin the post-win countdown.
            gfx->changepal(0x1e);
            float r = ofRandom(2.0f);
            _gc.visual_pulse_state = 1;
            _gc.pulse_cooldown = 0xb4;
            (*(int *)((char*)&_gc + 0xc8)) = 10;
            (*(int *)((char*)&_gc + 0xc4)) = 0x14;
            _gc.check_collisions_flag = (int)r + 8;
            gc->clearenemies();
            (&_music)->play(4);  // orig 0x45d240
            _gc.field_5408 = 2;
            _gc.start_pulse = 0;
            iVar7 = (*(int *)((char*)&_gc + 0x2870));
            goto tick_dispatch;
        }
        if (!(*((char*)&_gc + 0x550d)))
            (&_music)->fadeout();  // orig 0x45d075
        (&_music)->playef(4);
        (*((char*)&_gc + 0x28e2)) = 0;
        _gc.start_pulse = 1;
        (*(int *)((char*)&_gc + 0x2870)) = 0;
        (*(int *)((char*)&_gc + 0xc8)) = 5;
        _gc.field_5408 = 0;
        iVar7 = 0;
      tick_decay:
        int cnt = _gc.enemy_count;
        if (cnt > 0) {
            for (int i = 0; i < cnt; i++) {
                char *elem = ((char*)&_gc + 0x150 + (i * 0x14));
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
    iVar1 = (*(int *)((char*)&_gc + 0xf8));
    if (iVar1 == 0) {
        (*(int *)((char*)&_gc + 0xf8)) = 1;
    } else if (iVar1 == 1) {
        int v = (*(int *)((char*)&_gc + 0xf4)) + 4;
        (*(int *)((char*)&_gc + 0xf4)) = v;
        if (v > 0xfe) {
            (*(int *)((char*)&_gc + 0xf4)) = 0xff;
            (*(int *)((char*)&_gc + 0xf8)) = 2;
        }
    } else if (iVar1 == 2) {
        int v = (*(int *)((char*)&_gc + 0xf4)) - 4;
        (*(int *)((char*)&_gc + 0xf4)) = v;
        if (v < 1) {
            (*(int *)((char*)&_gc + 0xf4)) = 0;
            (*(int *)((char*)&_gc + 0xf8)) = 0;
        }
    }
    iVar1 = _gfx.changepal_flag;
    if (iVar1 == 0) {
        gfx->updatepal((*(int *)((char*)&_gc + 0xf4)));
    } else if (iVar1 == 1) {
        int v = (*(int *)((char*)&_gc + 0xf4)) - 0x19;
        (*(int *)((char*)&_gc + 0xf4)) = v;
        if (v < 1) {
            (*(int *)((char*)&_gc + 0xf4)) = 0;
            gfx->setpal(_gfx.changepal_val, false);
            gfx->setpal(1000, false);
            _gfx.changepal_flag = 2;
        }
    } else if (iVar1 == 2) {
        gfx->updatepal((*(int *)((char*)&_gc + 0xf4)));
        int v = (*(int *)((char*)&_gc + 0xf4)) + 4;
        (*(int *)((char*)&_gc + 0xf4)) = v;
        if (v > 0xfe) {
            (*(int *)((char*)&_gc + 0xf4)) = 0xff;
            (*(int *)((char*)&_gc + 0xf8)) = 2;
            _gfx.changepal_flag = 0;
            gfx->setpal(_gfx.changepal_val, false);
        }
    }

    if (_gc.hyperflag)
        _gc.current_time += 0xe10;

    // Hyper-mode unlock signals (set elsewhere on completing a run) swap the
    // active difficulty into its Hyper variant and rebase the distance
    // counter for the new stage.
    if (_gc.field_557c == 1) {
        _gc.curstage = 1;
        _gc.hyperflag = 1;
        _gc.current_time -= 0x1c20;
    }
    if (_gc.field_5574 == 2) {
        _gc.curstage = 2;
        _gc.hyperflag = 1;
        _gc.current_time -= 0x1c20;
    } else if (_gc.curstage == 1) {
        gc->otisrotate();
    }

    // Camera-zoom target driven by the current track's beat table (orig
    // 0x45c5a9): playing position (ms) * 60 / 1000 = the game jiffy, which
    // indexes musicclass's beat buffer (musicbuf @+0x18, this+0x20a38);
    // the value lands in the zoom target @+0x28dc. Track index -1 = silent.
    {
        int track = _music.curtrack;  // musicclass+0x1d6f0
        if (track >= 0) {
            ofSoundPlayer *p = ((ofSoundPlayer *)((char*)&_music + 0x1d4e0 + ((long)track * 0x18)));          // musicclass+0x1d4e0
            int jiffy = (p->getPositionMS() * 60) / 1000;
            (*(int *)((char*)&_gc + 0x28c4)) =
                (*(int *)((char*)&_music + 0x18 + ((long)jiffy * 4)));
        }
    }

    // Zoom-timer target (this+0x28dc, "how tight the tunnel funnel looks")
    // eases toward a per-state target; the same clamp/dispatch tail is
    // shared by all three entry shapes below (the original reaches it via
    // several gotos into one physical block).
    iVar1 = _gc.curstage;
    if (iVar1 == -2) {
        (*(int *)((char*)&_gc + 0x28c4)) = 0x78;
        iVar7 = 0x3c;
        /* The original nests a curstage==4 "secret ending" state machine
           here (LAB_0045cc2e in the raw disassembly), gated on iVar1==4
           inside this iVar1==-2 branch — unreachable given iVar1 is not
           reassigned between the two checks (confirmed dead code in the
           decompiled control flow), so nothing to port. */
    } else if (iVar1 != 2) {
        iVar7 = (int)fabs((double)(*(int *)((char*)&_gc + 0x28c4)) * 0.5);
    } else if (_gc.pulse_cooldown < 1) {
        iVar7 = (int)fabs((double)(*(int *)((char*)&_gc + 0x28c4)) / 3.0);
    } else {
        (*(int *)((char*)&_gc + 0x28c4)) = 0x3c;
        iVar7 = 0x14;
    }
    *reinterpret_cast<int *>(raw(this, 300)) = iVar7;
    if (_gc.field_28bc < iVar7) {
        _gc.field_28bc = iVar7;
        if (iVar7 > 0)
            _gc.field_28bc = iVar7 - 1;
    } else {
        int v = _gc.field_28bc - 1;
        if (v > 0)
            _gc.field_28bc = v - 1;
        else
            _gc.field_28bc = 0;
    }

    if (_gc.field_5408 >= 2) {
        // Mid win-flash / on the title wheel: hold a placeholder wave
        // instead of the difficulty-specific generator below.
        _gc.field_2878 = 0xf;
        int c = _gc.wave_delay;
        if (_gc.field_5414 == 0) {
            c--;
            _gc.wave_delay = c;
        }
        if (c < 1) gc->generatewave(1000);
    } else if (!(*((char*)&_gc + 0x550d))) {
        // Per-difficulty wave-generation cadence + pattern selection.
        if (iVar1 == 0) {
            if (_gc.start_pulse == 0) {
                gc->seekangle(0x1e);
                int dist = _gc.current_time;
                if (dist < 0x2a31) {
                    if (dist < 0x1c21) {
                        if (dist > 0xe10 && (*(int *)((char*)&_gfx + 0x29f4)) == 0) {
                            gfx->changepal(3);
                            _gc.visual_pulse_state = 1;
                        }
                    } else if ((*(int *)((char*)&_gfx + 0x29f4)) == 3 &&
                               _gfx.changepal_flag == 0) {
                        gfx->changepal(1);
                        _gc.visual_pulse_state = 1;
                    }
                } else {
                    gc->changetostage(1, *gfx, _music);
                }

                int spawnTimer = _gc.wave_delay;
                if (_gc.field_5414 == 0) {
                    spawnTimer--;
                    _gc.wave_delay = spawnTimer;
                }
                if (spawnTimer < 1) {
                    unsigned int tick = _gc.waves_generated;
                    if (tick < 0xc) {
                        _gc.field_2878 = 0x16;
                    } else {
                        int gap = _gc.field_2878;
                        if (tick < 0x1e) {
                            if (gap < 0x19) _gc.field_2878 = gap + 1;
                        } else if (gap < 0x1c) {
                            _gc.field_2878 = gap + 1;
                        }
                    }
                    if (dist > 0xe10 && _gc.field_2878 < 0x21)
                        (_gc.field_2878)++;

                    int seed;
                    if (tick == 5) {
                        int prev = _gc.check_collisions_flag;
                        do { seed = (int)ofRandom(2.0f); } while (seed == prev);
                        _gc.check_collisions_flag = seed;
                        _gc.field_28bc = 0xc;
                        tick = _gc.waves_generated;
                    }
                    if ((tick & 3) == 0) {
                        if ((int)tick > 5) {
                            int prev = _gc.check_collisions_flag;
                            if (dist < 0xe11) {
                                do { seed = (int)ofRandom(2.0f); } while (prev == seed + 2);
                                _gc.check_collisions_flag = seed + 2;
                            } else {
                                do { seed = (int)ofRandom(2.0f); } while (prev == seed + 4);
                                _gc.check_collisions_flag = seed + 4;
                            }
                            tick = _gc.waves_generated;
                            _gc.field_28bc = 0xc;
                        }
                        if (tick != 0) goto s0_generic_check;
                      s0_gen100:
                        _gc.field_540c = 0;
                        gc->generatewave(100);
                        tick = _gc.waves_generated;
                    } else {
                      s0_generic_check:
                        if (_gc.field_540c > 0) goto s0_gen100;
                    }
                    if (tick == 10 || (tick == (tick / 20) * 20 && (int)tick > 21)) {
                        seed = (int)ofRandom(2.0f);
                        _gc.wave_delay = 5;
                        tick = _gc.waves_generated;
                        _gc.visual_sweep_state = seed + 1;
                        goto s0_tail;
                    }
                    if ((tick & 3) == 0) {
                        if ((int)tick > 0) {
                            if (_gc.start_divisor == 6) {
                                if (_gc.field_140 == 0 &&
                                    (*(int *)((char*)&_gc + 0x148)) == 0) {
                                    gc->generatewave(0x65);
                                    tick = _gc.waves_generated;
                                }
                                goto s0_tail;
                            }
                            goto s0_sub_d73c;
                        }
                      s0_gen200:
                        gc->generatewave(200);
                        tick = _gc.waves_generated;
                    } else {
                      s0_sub_d73c:
                        if ((int)tick < 6) goto s0_gen200;
                        if ((int)tick < 0xc) {
                            _gc.field_14c = 5;
                            if (ofRandom(100.0f) > 10.0f) goto s0_gen200;
                            int r = (int)ofRandom(3.0f);
                            if (r == 0) {
                                gc->generatewave(0x67); tick = _gc.waves_generated;
                            } else if (r == 1) {
                                gc->generatewave(0x6b); tick = _gc.waves_generated;
                            } else if (r == 2) {
                                if (_gc.field_2878 < 0x1a) {
                                    gc->generatewave(0x69);
                                } else {
                                    gc->generatewave(0x6c);
                                }
                                tick = _gc.waves_generated;
                            } else {
                                tick = _gc.waves_generated;
                            }
                        } else {
                            int prog = _gc.field_14c;
                            *reinterpret_cast<int *>(raw(this, 300)) = 4;
                            _gc.field_14c = prog + 1;
                            int sides = _gc.start_divisor;
                            if (prog + 1 < 4) {
                                *reinterpret_cast<int *>(raw(this, 300)) = sides;
                                if (_gc.field_140 == 1) {
                                    sides--;
                                    *reinterpret_cast<int *>(raw(this, 300)) = sides;
                                }
                                if (sides == 4) {
                                    if (ofRandom(100.0f) < 81.0f) gc->generatewave(0x12d);
                                    else gc->generatewave(0x1f5);
                                    tick = _gc.waves_generated;
                                } else if (sides < 5) {
                                    if (sides == 3) {
                                        if (ofRandom(100.0f) < 81.0f) {
                                            gc->generatewave(0x12e);
                                            goto s0_generic_check2;
                                        }
                                        gc->generatewave(0x1f6);
                                        tick = _gc.waves_generated;
                                    }
                                } else if (sides == 5) {
                                    if (ofRandom(100.0f) < 81.0f) gc->generatewave(300);
                                    else gc->generatewave(500);
                                    tick = _gc.waves_generated;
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
                                    if (_gc.field_2878 < 0x1a) {
                                        gc->generatewave(0x69);
                                        goto s0_generic_check2;
                                    }
                                    if (dist < 0xe11 || ofRandom(100.0f) > 50.0f) {
                                        gc->generatewave(0x6c);
                                        goto s0_generic_check2;
                                    }
                                    if (ofRandom(100.0f) < 51.0f) gc->generatewave(0x78);
                                    else gc->generatewave(0x79);
                                    tick = _gc.waves_generated;
                                }
                            } else {
                                if (sides == 4) {
                                    gc->generatewave(0x196);
                                    tick = _gc.waves_generated;
                                } else if (sides < 5) {
                                    if (sides == 3) {
                                        gc->generatewave(0x195);
                                        tick = _gc.waves_generated;
                                    }
                                } else if (sides == 5) {
                                    if (ofRandom(100.0f) < 51.0f) {
                                        gc->generatewave(0x197);
                                    } else if (ofRandom(100.0f) < 51.0f) {
                                        gc->generatewave(0x193);
                                    } else {
                                        gc->generatewave(0x192);
                                    }
                                    tick = _gc.waves_generated;
                                } else if (sides == 6) {
                                    if (ofRandom(100.0f) < 51.0f) gc->generatewave(0x191);
                                    else gc->generatewave(400);
                                    tick = _gc.waves_generated;
                                }
                                _gc.field_14c = 0;
                            }
                        }
                    }
                  s0_generic_check2:
                    tick = _gc.waves_generated;
                  s0_tail:
                    _gc.waves_generated = tick + 1;
                }
            } else if (_gc.start_pulse > 0x27) {
                gc->seekangle(0);
            }
            if (_gc.start_camera > 0x13f &&
                _gc.start_divisor < 6 &&
                _gc.field_140 == 0) {
                _gc.field_140 = 4;
            }
        } else if (iVar1 == 1) {
            gc->seekangle(0x14);
            if (_gc.start_pulse == 0) {
                int dist = _gc.current_time;
                if (dist < 0x2a31) {
                    if (dist < 0x1c21) {
                        if (dist > 0xe10 && (*(int *)((char*)&_gfx + 0x29f4)) == 5 &&
                            _gfx.changepal_flag == 0) {
                            gfx->changepal(6);
                        }
                    } else if ((*(int *)((char*)&_gfx + 0x29f4)) == 6 &&
                               _gfx.changepal_flag == 0) {
                        gfx->changepal(7);
                    }
                } else {
                    gc->changetostage(0, *gfx, _music);
                }

                int spawnTimer = _gc.wave_delay - 1;
                _gc.wave_delay = spawnTimer;
                if (spawnTimer < 1) {
                    unsigned int tick = _gc.waves_generated;
                    if ((int)tick < 0xc) {
                        _gc.field_2878 = 0x18;
                    } else if ((int)tick < 0x1e && _gc.field_2878 < 0x1c) {
                        (_gc.field_2878)++;
                    }
                    if (dist > 0xe10 && _gc.field_2878 < 0x21)
                        (_gc.field_2878)++;

                                        if (tick == 5) {
                        prevSeedRoll = _gc.check_collisions_flag;
                        do { seedRoll = (int)ofRandom(2.0f); } while (seedRoll == prevSeedRoll);
                        _gc.check_collisions_flag = seedRoll;
                        _gc.field_28bc = 0xc;
                        tick = _gc.waves_generated;
                    }
                    if ((tick & 3) == 0) {
                        if ((int)tick > 5) {
                            prevSeedRoll = _gc.check_collisions_flag;
                            if (dist < 0xe11) {
                                do { seedRoll = (int)ofRandom(2.0f); } while (prevSeedRoll == seedRoll + 2);
                                _gc.check_collisions_flag = seedRoll + 2;
                            } else {
                                do { seedRoll = (int)ofRandom(2.0f); } while (prevSeedRoll == seedRoll + 4);
                                _gc.check_collisions_flag = seedRoll + 4;
                            }
                            tick = _gc.waves_generated;
                            _gc.field_28bc = 0xc;
                        }
                        if (tick != 0) goto s1_check_generic;
                      s1_gen100:
                        _gc.field_540c = 0;
                        gc->generatewave(100);
                        tick = _gc.waves_generated;
                    } else {
                      s1_check_generic:
                        if (_gc.field_540c > 0) goto s1_gen100;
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
                            _gc.visual_pulse_state = 1;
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
                    (_gc.waves_generated)++;
                }
            } else if (_gc.start_pulse > 0x27) {
                gc->seekangle(0);
            }
        } else if (iVar1 == 2) {
            gc->seekangle(0);
            if (_gc.start_pulse == 0) {
                int dist = _gc.current_time;
                if (dist < 0x1c21) {
                    if (dist < 0xe11) {
                        if (dist > 0 && dist == (dist / 0x78) * 0x78) {
                            gfx->changepal(((*(int *)((char*)&_gfx + 0x29f4)) - 9) % 6 + 10);
                        }
                    } else if ((*(int *)((char*)&_gfx + 0x29f4)) > 9 &&
                               _gfx.changepal_flag == 0) {
                        gfx->changepal(9);
                        _gc.visual_pulse_state = 1;
                    }
                } else if ((*(int *)((char*)&_gfx + 0x29f4)) != 0x1e &&
                           _gfx.changepal_flag == 0) {
                    gfx->changepal(0x1e);
                    int r8 = (int)ofRandom(2.0f);
                    _gc.visual_pulse_state = 1;
                    _gc.pulse_cooldown = 0xb4;
                    (*(int *)((char*)&_gc + 0xc8)) = 10;
                    (*(int *)((char*)&_gc + 0xc4)) = 0x14;
                    _gc.check_collisions_flag = r8 + 8;
                    gc->clearenemies();
                    (&_music)->play(4);  // orig 0x45ed69
                }

                int spawnTimer = _gc.wave_delay - 1;
                _gc.wave_delay = spawnTimer;
                if (spawnTimer < 1) {
                    unsigned int tick = _gc.waves_generated;
                    if ((int)tick < 0xc) _gc.field_2878 = 0x23;
                    if (dist > 0xe10) _gc.field_2878 = 0x28;

                    if (tick == 5) {
                        prevSeedRoll = _gc.check_collisions_flag;
                        do { seedRoll = (int)ofRandom(2.0f); } while (prevSeedRoll == seedRoll + 2);
                        _gc.check_collisions_flag = seedRoll + 2;
                        _gc.field_28bc = 0xc;
                        tick = _gc.waves_generated;
                    }
                    if ((tick & 3) == 0) {
                        if ((int)tick > 5) {
                            prevSeedRoll = _gc.check_collisions_flag;
                            if (dist < 0x1c21) {
                                if (dist < 0xe11) {
                                    do { seedRoll = (int)ofRandom(2.0f); } while (prevSeedRoll == seedRoll + 4);
                                    _gc.check_collisions_flag = seedRoll + 4;
                                } else {
                                    do { seedRoll = (int)ofRandom(2.0f); } while (prevSeedRoll == seedRoll + 6);
                                    _gc.check_collisions_flag = seedRoll + 6;
                                }
                            } else {
                                do { seedRoll = (int)ofRandom(2.0f); } while (prevSeedRoll == seedRoll + 8);
                                _gc.check_collisions_flag = seedRoll + 8;
                            }
                            tick = _gc.waves_generated;
                            _gc.field_28bc = 0xc;
                        }
                        if (tick != 0) goto s2_check_generic;
                      s2_gen100:
                        _gc.field_540c = 0;
                        gc->generatewave(100);
                        tick = _gc.waves_generated;
                    } else {
                      s2_check_generic:
                        if (_gc.field_540c > 0) goto s2_gen100;
                    }
                    if (tick == 0xc || tick == 0x18 || tick == 0x30)
                        _gc.rotation_effect_state = 1;
                    if (dist > 8000 && tick == ((int)tick / 5) * 5U)
                        _gc.rotation_effect_state = 1;

                    if (tick == (tick / 20) * 20) {
                        if ((int)tick < 1) goto s2_ec6c;
                        _gc.visual_pulse_state = 1;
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
                    (_gc.waves_generated)++;
                }
            }
        } else if (iVar1 == -2) {
            // Stage-select-carousel re-entry camera pan: face the wheel and
            // ease the display angle around to the opposite side.
            _gc.field_2890 = 4;
            _gc.check_collisions_flag = -1;
            _gc.field_ec =
                (0x21c - _gc.start_val_a) % 0x168;
            // orig really does step the seek TWICE per -2 frame (trace-proven:
            // two seekangle(45) events at wheel entry; a lone 0x45d2fd grep is
            // misleading — don't "deduplicate" this again).
            gc->seekangle(0x2d);
            gc->seekangle(0x2d);
        }
    } else {
        // Exiting stage-select back into the wheel: a short 5-state camera
        // pan/settle animation (this+0x5528), ending in savescore()+detach().
        _gc.current_time = 0;
        if (_gc.start_pulse == 0) {
            gc->seekangle(0x1e);
            int st = (*(int *)((char*)&_gc + 0x5510));
            if (st == 0) {
                (*(int *)((char*)&_gc + 0x5400)) = 10;
                (*(int *)((char*)&_gc + 0x5510)) = 1;
                (*(int *)((char*)&_gc + 0x5514)) = 0;
            } else if (st == 1) {
                int &cnt = (*(int *)((char*)&_gc + 0x5514));
                if (cnt > 2) {
                    cnt++;
                    if (cnt > 0x3b) {
                        int v = (*(int *)((char*)&_gc + 0x5400)) + 2;
                        (*(int *)((char*)&_gc + 0x5400)) = v;
                        if (v > 10) {
                            (*(int *)((char*)&_gc + 0x5510)) = 2;
                            (*(int *)((char*)&_gc + 0x5514)) = 0;
                        }
                    }
                }
            } else if (st == 2) {
                _gc.field_2878 = 0x12;
                int cnt = (*(int *)((char*)&_gc + 0x5514)) + 1;
                (*(int *)((char*)&_gc + 0x5514)) = cnt;
                int spawnTimer = _gc.wave_delay;
                if (_gc.field_5414 == 0) {
                    spawnTimer--;
                    _gc.wave_delay = spawnTimer;
                }
                if (spawnTimer < 1) {
                    gc->generatewave(0xcd);
                    cnt = (*(int *)((char*)&_gc + 0x5514));
                }
                if (cnt > 299) {
                    int v = (*(int *)((char*)&_gc + 0x5400)) + 2;
                    (*(int *)((char*)&_gc + 0x5400)) = v;
                    if (v > 10) {
                        (*(int *)((char*)&_gc + 0x5510)) = 3;
                        (*(int *)((char*)&_gc + 0x5514)) = 0;
                    }
                }
            } else if (st == 3) {
                int cnt = (*(int *)((char*)&_gc + 0x5514));
                _gc.field_2878 = 0x16;
                (*(int *)((char*)&_gc + 0x5514)) = cnt + 1;
                if (cnt + 1 > 0x77) {
                    int v = (*(int *)((char*)&_gc + 0x5400)) + 2;
                    (*(int *)((char*)&_gc + 0x5400)) = v;
                    if (v > 10) {
                        (*(int *)((char*)&_gc + 0x5510)) = 4;
                        (*(int *)((char*)&_gc + 0x5514)) = 0;
                    }
                }
            } else if (st == 4) {
                (*((char*)&_gc + 0x550d)) = 0;
                (*(int *)((char*)&_gc + 0x5514)) = 0;
                (*(int *)((char*)&_gc + 0x5510)) = 0;
                _gc.tutorialflag = 1;
                /* SCOPE-CUT: score — gameclass::savescore() */
                gfx->detach();
            }
        }
    }

    // HexagonER/HexagonEST unlock finalize: on completing a run at the
    // matching difficulty, latch the new curstage/hyperflag and rebase the
    // distance counter (mirrors the mid-run swap above).
    bool hyper;
    if (_gc.field_557c == 1) {
        _gc.curstage = _gc.field_5570;
        _gc.hyperflag = _gc.field_556c;
        if (_gc.field_5580 != 1) {
            _gc.current_time += 0x1c20;
            iVar1 = _gc.field_5574;
            goto finalize_558c;
        }
        _gc.field_5580 = 0;
    }
    iVar1 = _gc.field_5574;
  finalize_558c:
    if (iVar1 == 2) {
        _gc.curstage = _gc.field_5570;
        hyper = _gc.field_556c != 0;
        _gc.hyperflag = hyper;
        if (_gc.field_5578 == 1) {
            _gc.field_5578 = 0;
        } else {
            _gc.current_time += 0x1c20;
        }
    } else {
        hyper = _gc.hyperflag != 0;
    }
    if (hyper)
        _gc.current_time -= 0xe10;
}

void superhex::gameinput() {
    gameclass *gc = (&_gc);
    graphicsclass *gfx = (&_gfx);

    generickeypoll();
    (*((char*)&_gc + 0x28e0)) = 0;
    (*((char*)&_gc + 0x28e1)) = 0;

    // Debounce so holding Tab doesn't repeatedly re-trigger while its
    // one-shot action (below) is still pending.
    if ((*((char*)&_gc + 0x3c))) {
        if (!(*((char*)&_gc + 0x2d)) && !_gc.assigned[7])
            (*((char*)&_gc + 0x3c)) = 0;
        else {
            _gc.assigned[7] = 0;
            (*((char*)&_gc + 0x2d)) = 0;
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
    if ((*((char*)&_gc + 0x550d)) && (*(int *)((char*)&_gc + 0x5510)) == 1) {
        int st = (*(int *)((char*)&_gc + 0x5514));
        if (st == 0) {
            if (_gc.assigned[2]) (*(int *)((char*)&_gc + 0x5514)) = 1;
            if (_gc.assigned[3]) (*(int *)((char*)&_gc + 0x5514)) = 2;
        } else {
            bool hit = (st == 1) ? _gc.assigned[3] : (st == 2) ? _gc.assigned[2] : false;
            if (hit) (*(int *)((char*)&_gc + 0x5514)) = 3;
        }
    }

    if (_gc.start_pulse == 0) {  // gc->start_pulse settled
        int state = _gc.curstage;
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
                bool cooldown = (*(int *)((char*)&_gc + 0x9c)) > 0;
                if (cooldown)
                    ((*(int *)((char*)&_gc + 0x9c)))--;
                int spin = _gc.field_5404;
                int angle;
                if (spin == 0) {
                    if (!cooldown) {
                        if (!_gc.assigned[2] && _gc.assigned[3]) {
                            _gc.field_5404 = 10;
                            (*(int *)((char*)&_gc + 0x9c)) = 8;
                            (&_music)->playef(12);  // orig 0x45a8a6
                            spin = 10;
                        } else if (_gc.assigned[2]) {
                            _gc.field_5404 = -10;
                            (*(int *)((char*)&_gc + 0x9c)) = 8;
                            (&_music)->playef(12);  // orig 0x45ae72
                            spin = -10;
                        }
                    }
                    if (spin != 0) goto spin_step;
                    int wedge = (*(int *)((char*)&_gc + 0x288c));
                    if (wedge < 0) (*(int *)((char*)&_gc + 0x288c)) = wedge + 1;
                    else if (wedge > 0) (*(int *)((char*)&_gc + 0x288c)) = wedge - 1;
                    angle = _gc.start_val_b;
                } else {
                  spin_step:
                    if (spin < 0) {
                        _gc.field_5404 = spin + 1;
                        angle = _gc.start_val_a + 6;
                        if (spin + 1 == 0) {
                            int w = ((*(int *)((char*)&_gc + 0x53fc)) + 1) % 6;
                            (*(int *)((char*)&_gc + 0x53fc)) = w;
                            angle = w * 0x3c + 0x1e;
                        }
                        _gc.start_val_b = angle;
                        (*(int *)((char*)&_gc + 0x288c)) -= 1;
                    } else {
                        _gc.field_5404 = spin - 1;
                        angle = _gc.start_val_a - 6;
                        if (spin - 1 == 0) {
                            int w = ((*(int *)((char*)&_gc + 0x53fc)) + 5) % 6;
                            (*(int *)((char*)&_gc + 0x53fc)) = w;
                            angle = w * 0x3c + 0x1e;
                        }
                        _gc.start_val_b = angle;
                        (*(int *)((char*)&_gc + 0x288c)) += 1;
                    }
                    int wnew = (*(int *)((char*)&_gc + 0x288c));
                    if (wnew >= 0xb) (*(int *)((char*)&_gc + 0x288c)) = 10;
                    angle = _gc.start_val_b;
                }
                if (angle < 0) _gc.start_val_b = angle + 0x168;
                else if (angle > 0x167) _gc.start_val_b = angle - 0x168;
            }

            if (_gc.assigned[4]) {  // confirm wedge selection
                int wedge = (*(int *)((char*)&_gc + 0x53fc));
                bool enteredPlay = true;
                _gc.field_118 = 0;
                if (wedge == 0) { _gc.hyperflag = 0; state = 0; }
                else if (wedge == 5) { _gc.hyperflag = 0; state = 1; }
                else if (wedge == 4) { _gc.hyperflag = 0; state = 2; }
                else if (wedge == 3 && _gc.compl_a[0] == 1) {
                    _gc.hyperflag = 1; state = 0;
                } else if (wedge == 2 && _gc.compl_a[1] == 1) {
                    _gc.hyperflag = 1; state = 1;
                } else if (wedge == 1 && _gc.compl_a[2] == 1) {
                    _gc.hyperflag = 1; state = 2;
                } else {
                    _gc.field_118 = 1;
                    enteredPlay = false;
                }
                if (enteredPlay) {
                    _gc.curstage = state;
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
                if (_gc.field_118 == 0) {
                    (*(int *)((char*)&_gc + 0x9c)) = 0;
                    (*(int *)((char*)&_gc + 0xc8)) = 5;
                    (*(int *)((char*)&_gc + 0xc4)) = 10;
                    _gc.start_camera = 0x140;
                    _gc.start_pulse = 0x3c;
                }
            }

            // Tab from the wheel -> leaderboard view (state 5); leaderboard
            // content itself is SCOPE-CUT (score), but the state transition
            // is kept so Esc can navigate back out cleanly.
            if ((*(int *)((char*)&_gc + 0xc1b4)) == 0 && _gc.assigned[7] &&
                !_gc.arcademode) {
                (&_music)->playef(5);  // orig 0x45a146
                _gc.curstage = -1;
                gfx->setpal(100, true);
                _gc.seekangle_cur = 0;
                _gc.field_53f8 = 5;
                (*(int *)((char*)&_gc + 0xc1b8)) = 0;
                _gc.start_pulse = 0x3c;
                _gc.check_collisions_flag = 1;
                _gc.start_camera = 300;
                _gc.field_34 = 1;
                _gc.field_38 = 2;
                /* SCOPE-CUT: score — scoreclass::resetleaderboards() */
            }

            if (_gc.start_pulse != 0)
                goto after_menu;
            state = _gc.curstage;
        }

        if (state > -2) {
            // Background hexagon rotation effect, active during both menus
            // and actual play; also the Esc-to-pause trigger.
            int angle = 0, wedge = 0;
            if (!_gc.assigned[2] && _gc.assigned[3]) {
                angle = _gc.start_val_a - _gc.field_2890;
                (*(int *)((char*)&_gc + 0x5540)) = -1;
                wedge = (*(int *)((char*)&_gc + 0x288c)) + 1;
                (*(int *)((char*)&_gc + 0x288c)) = wedge;
                _gc.start_val_b = angle;
                goto rot_clamp;
            } else if (_gc.assigned[2]) {
                angle = _gc.start_val_a + _gc.field_2890;
                (*(int *)((char*)&_gc + 0x5540)) = 1;
                wedge = (*(int *)((char*)&_gc + 0x288c)) - 1;
                (*(int *)((char*)&_gc + 0x288c)) = wedge;
                _gc.start_val_b = angle;
                if (wedge > 10) {
                    (*(int *)((char*)&_gc + 0x288c)) = 10;
                    goto rot_clamp2;
                }
            } else {
                // Idle: gently ease this+0x28a0 back to the resting phase
                // (a period-6 slot pattern derived from the wall spacing).
                if ((*((char*)&_gc + 0x553c))) {
                    int period = (int)(6.0 / (double)(_gc.start_divisor -
                                                       _gc.field_138));
                    int cur = _gc.start_val_a;
                    int phase = cur % period;
                    (*(int *)((char*)&_gc + 0x144)) = period;
                    int half = period / 2;
                    if (phase != half) {
                        int lock = (*(int *)((char*)&_gc + 0x5540));
                        if (lock <= 0) {
                            if (lock != 0) {
                                cur -= _gc.field_2890;
                                _gc.start_val_b = cur;
                                int ph2 = cur % period;
                                if (ph2 < half && half <= phase) {
                                    int snap = (cur - ph2) / period;
                                    *raw(this, 300) = (char)snap;
                                    _gc.start_val_b = half + snap * period;
                                }
                            }
                        } else {
                            cur += _gc.field_2890;
                            _gc.start_val_b = cur;
                            int ph2 = cur % period;
                            if (half < ph2 && phase <= half) {
                                int snap = (cur - ph2) / period;
                                _gc.start_val_b = half + snap * period;
                            }
                        }
                    }
                }
                wedge = (*(int *)((char*)&_gc + 0x288c));
                if (wedge < 0) (*(int *)((char*)&_gc + 0x288c)) = wedge + 1;
                else if (wedge > 0) { (*(int *)((char*)&_gc + 0x288c)) = wedge - 1; goto rot_clamp; }
                angle = _gc.start_val_b;
            }
          rot_clamp:
            if (wedge > 10) { (*(int *)((char*)&_gc + 0x288c)) = 10; goto rot_clamp2; }
            if (wedge < -10) (*(int *)((char*)&_gc + 0x288c)) = -10;
          rot_clamp2:
            if (angle < 0) _gc.start_val_b = angle + 0x168;
            else if (angle > 0x167) _gc.start_val_b = angle - 0x168;

            if (!_gc.assigned[6]) return;
            if (_gc.field_34) return;
            _gc.field_2894 = 2;
            _gc.field_34 = 1;
            (*((char*)&_gc + 0xc1b0)) = 1;  // pause-menu trigger
            return;
        }
    }

  after_menu:
    // Initial splash: wait ~1s (this+0x108==camera settled), then Enter
    // opens the mode-select wheel (0x5534==1) for the very first time, or
    // (==2) returns to a plain title/arcade state.
    {
        int splash = _gc.field_551c;
        if (splash > 0 && _gc.start_camera == 0x140) {
            int &timer = (*(int *)((char*)&_gc + 0x5520));
            timer++;
            if (timer < 0x3c) return;
            if (splash == 1) {
                if (!_gc.assigned[4] || (*((char*)&_gc + 0xa9))) return;
                _gc.field_551c = 0;
                (*(int *)((char*)&_gc + 0x5520)) = 0;
                (&_music)->playef(5);  // orig 0x45a2cb
                int unlocked = gc->lastunlocked();
                _gc.curstage = 6 - unlocked;
                (*(int *)((char*)&_gc + 0x53fc)) = 6 - unlocked;
                gc->stageselect();
                (*(int *)((char*)&_gc + 0xc8)) = 5;
                (*(int *)((char*)&_gc + 0xc4)) = 10;
                _gc.start_divisor = 6;
                _music.replaycount = 0;
                _gc.field_38 = 1;
                _gc.field_53f8 = 0;
                (*(int *)((char*)&_gc + 0xc1b8)) = 0;
                _gc.start_val_b =
                    (*(int *)((char*)&_gc + 0x53fc)) * 0x3c + 0x1e;
                return;
            }
            if (splash != 2) return;
            if (!_gc.assigned[4] || (*((char*)&_gc + 0xa9))) return;
            _gc.field_551c = 0;
            (*(int *)((char*)&_gc + 0x5520)) = 0;
            (&_music)->playef(5);  // orig 0x459c0c
            gc->stageselect();
            (&_music)->playef(5);  // orig 0x459c22
            (*(int *)((char*)&_gc + 0xc8)) = 5;
            (*(int *)((char*)&_gc + 0xc4)) = 10;
            _gc.start_divisor = 6;
            _music.replaycount = 0;
            _gc.curstage = -1;
            gfx->setpal(100, true);
            _gc.seekangle_cur = 0;
            _gc.start_pulse = 0x3c;
            _gc.check_collisions_flag = 1;
            _gc.start_camera = 300;
            _gc.field_53f8 = 1;
            _gc.field_34 = 1;
            (*(int *)((char*)&_gc + 0x53fc)) = 0;
            _gc.field_38 = 3;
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
    if (_gc.curstage == -1) {
        int menu = _gc.field_53f8;
        if (menu == 0) {
            // Title: 3 rows on this+0xc1d0 (0=start,1=options,2=mode2),
            // left/right cycle, this+0xb4 is the button-bounce cooldown.
            if ((*(int *)((char*)&_gc + 0x9c)) > 0) {
                ((*(int *)((char*)&_gc + 0x9c)))--;
            } else {
                if (_gc.assigned[2]) {
                    (*(int *)((char*)&_gc + 0x9c)) = 8;
                    (*(int *)((char*)&_gc + 0xc1b8)) =
                        ((*(int *)((char*)&_gc + 0xc1b8)) + 2) % 3;
                    (&_music)->playef(12);
                }
                if (_gc.assigned[3]) {
                    (*(int *)((char*)&_gc + 0x9c)) = 8;
                    (*(int *)((char*)&_gc + 0xc1b8)) =
                        ((*(int *)((char*)&_gc + 0xc1b8)) + 1) % 3;
                    (&_music)->playef(12);
                }
            }
            if (_gc.assigned[4]) {
                int row = (*(int *)((char*)&_gc + 0xc1b8));
                if (row == 0) {
                    // START: open the mode-select wheel. stageselect() sets
                    // curstage=-2 AND resets this+0xfc to 0, re-arming the
                    // pulse-gated wheel machine above for the next frame.
                    gc->stageselect();
                    (*(int *)((char*)&_gc + 0x53fc)) = 0;
                    (&_music)->playef(11);
                    _gc.field_53f8 = 0;
                    (*(int *)((char*)&_gc + 0xc1b8)) = 0;
                } else if (row == 1) {
                    _gc.field_53f8 = 4;
                    (*(int *)((char*)&_gc + 0xc1b8)) = 0;
                    _gc.field_34 = 1;
                    (&_music)->playef(11);
                    (*(int *)((char*)&_gc + 0x53fc)) = 0;
                    _gc.field_38 = 3;
                } else {
                    _gc.field_53f8 = 1;
                    _gc.field_34 = 1;
                    (&_music)->playef(11);
                    (*(int *)((char*)&_gc + 0x53fc)) = 0;
                    _gc.field_38 = 3;
                }
            }
            if (_gc.assigned[6] && !_gc.field_34)
                ofExit(0);  // Esc at the title quits
        } else if (menu == 1) {
            // mode2 screen: 3 items on this+0x5414, left/right cycle; OK has
            // no keyboard action here in the original (touch/C-key only).
            if ((*(int *)((char*)&_gc + 0x9c)) > 0) {
                ((*(int *)((char*)&_gc + 0x9c)))--;
            } else {
                if (_gc.assigned[2]) {
                    (*(int *)((char*)&_gc + 0x9c)) = 8;
                    (*(int *)((char*)&_gc + 0x53fc)) =
                        ((*(int *)((char*)&_gc + 0x53fc)) + 2) % 3;
                    (&_music)->playef(12);
                }
                if (_gc.assigned[3]) {
                    (*(int *)((char*)&_gc + 0x9c)) = 8;
                    (*(int *)((char*)&_gc + 0x53fc)) =
                        ((*(int *)((char*)&_gc + 0x53fc)) + 1) % 3;
                    (&_music)->playef(12);
                }
            }
            if (_gc.assigned[6] && !_gc.field_34) {
                (&_music)->playef(5);
                _gc.field_53f8 = 0;
                (*(int *)((char*)&_gc + 0xc1b8)) = 2;
                _gc.field_34 = 1;
                _gc.field_38 = 2;
            }
            /* SCOPE-CUT: credits — C/c here opens the credits screen
               (menu 2, setpal(101)). */
        } else if (menu == 4) {
            // Options: 6 rows on this+0xc1d0, left|up / right|down cycle.
            if ((*(int *)((char*)&_gc + 0x9c)) > 0) {
                ((*(int *)((char*)&_gc + 0x9c)))--;
            } else {
                if (_gc.assigned[2] || _gc.assigned[0]) {
                    (*(int *)((char*)&_gc + 0x9c)) = 8;
                    (*(int *)((char*)&_gc + 0xc1b8)) =
                        ((*(int *)((char*)&_gc + 0xc1b8)) + 5) % 6;
                    (&_music)->playef(12);
                }
                if (_gc.assigned[3] || _gc.assigned[1]) {
                    (*(int *)((char*)&_gc + 0x9c)) = 8;
                    (*(int *)((char*)&_gc + 0xc1b8)) =
                        ((*(int *)((char*)&_gc + 0xc1b8)) + 1) % 6;
                    (&_music)->playef(12);
                }
            }
            /* SCOPE-CUT: settings — OK on row 0 toggles fullscreen
               (this+0x2c, graphicsclass::updategraphicsmode +
               gameclass::savesettings); other rows likewise write settings.
               All no-ops here: the options screen has no visible text yet
               and this port runs windowed. */
            if (_gc.assigned[6] && !_gc.field_34) {
                (&_music)->playef(5);
                _gc.field_53f8 = 0;
                (*(int *)((char*)&_gc + 0xc1b8)) = 1;
                _gc.field_34 = 1;
                _gc.field_38 = 2;
            }
        }
        // menus 2,3,5..8,10 (credits/leaderboards/options submenu):
        // SCOPE-CUT actions; the Esc dispatch below still exits them.
    }

    // Esc dispatch outside the -1 menu (original 0x4595d4): pause-adjacent
    // states 4/-2 back out; an in-run Esc re-opens stage select.
    if (_gc.assigned[6] && !_gc.field_34) {
        int state = _gc.curstage;
        if (state == 4 || state < 0) {
            if (state == -2) {
                (&_music)->playef(5);  // orig 0x45a3f4
                _gc.curstage = -1;
                gfx->setpal(100, true);
                _gc.seekangle_cur = 0;
                _gc.field_53f8 = 0;
                (*(int *)((char*)&_gc + 0xc1b8)) = 0;
                _gc.start_pulse = 0x3c;
                _gc.check_collisions_flag = 1;
                _gc.start_camera = 300;
                _gc.field_34 = 1;
                _gc.field_38 = 2;
            }
        } else {
            (&_music)->playef(5);  // orig 0x45a54c
            (*(int *)((char*)&_gc + 0x53fc)) =
                (6 - ((_gc.hyperflag == 0 ? 0 : 3) + state)) % 6;
            gc->stageselect();
            _gc.field_53f8 = 0;
            (*(int *)((char*)&_gc + 0xc1b8)) = 0;
            (*(int *)((char*)&_gc + 0xc8)) = 5;
            (*(int *)((char*)&_gc + 0xc4)) = 10;
            _gc.start_divisor = 6;
            _music.replaycount = 0;
            _gc.field_34 = 1;
            _gc.start_val_b =
                (*(int *)((char*)&_gc + 0x53fc)) * 0x3c + 0x1e;
        }
    }

    if ((*(int *)((char*)&_gc + 0xc1b4)) == 0 && _gc.assigned[7] &&
        _gc.start_camera == 0x140 &&
        _gc.field_53f8 < 5 && !_gc.arcademode) {
        (&_music)->playef(5);  // orig 0x45a3a8
        _gc.curstage = -1;
        gfx->setpal(100, true);
        _gc.seekangle_cur = 0;
        _gc.field_53f8 = 5;
        (*(int *)((char*)&_gc + 0xc1b8)) = 0;
        _gc.start_pulse = 0x3c;
        _gc.check_collisions_flag = 1;
        _gc.start_camera = 300;
        _gc.field_34 = 1;
        _gc.field_38 = 2;
        /* SCOPE-CUT: score — scoreclass::resetleaderboards() */
    }

    // The critical "confirm mode-select wheel -> start playing" trigger:
    // Up or Enter, camera settled, and a stage already latched. The original
    // (0x45964f: test/js) requires curstage >= 0 — the wheel's own OK handler
    // above sets curstage=0/1/2 first, then THIS fires on the same frame's
    // fall-through. (A previous >= -1 bound here made it fire at the title.)
    if ((_gc.assigned[0] || _gc.assigned[4]) && !(*((char*)&_gc + 0xa9)) &&
        _gc.start_camera == 0x140 &&
        _gc.curstage >= 0) {
        _gc.field_38 = 0;
        _gc.field_28d8 = 0;
        _gc.field_5574 = -1;
        _gc.field_557c = -1;
        int best = gc->getbesttime_stage();
        gc->setrank(best);
        _gc.bar_start = 0;
        if (_gc.cur_stage_num < 5) {
            _gc.bar_end = (*(int *)((char*)&_gc + 0x5430 + (4 * _gc.cur_stage_num)));
        } else {
            _gc.bar_end = gc->getbesttime_stage();
        }

        int state = _gc.curstage;
        if (state < -1 || _gc.tutorialflag != 0) {
            if (!(*((char*)&_gc + 0x550d))) {
                gfx->detach();
                state = _gc.curstage;
            }
        } else {
            (*((char*)&_gc + 0x550d)) = 1;
            (*(int *)((char*)&_gc + 0x5510)) = 0;
        }
        /* SCOPE-CUT: score — scoreclass::getleaderboard() */

        state = _gc.curstage;
        bool hyper = _gc.hyperflag != 0;
        int curPal = (*(int *)((char*)&_gfx + 0x29f4));
        int *seedField = (&_gc.check_collisions_flag);
        int prevSeed = *seedField;
        int seed;
        musicclass *mc = (&_music);
        if (state == 0) {
            gc->restart();
            // orig 0x45a8bf: track 1 + start chimes
            mc->play(1); mc->playef(0); mc->playef(3);
            _gc.stage_transition_state = 0;
            _gc.field_2890 = 7;
            _gc.field_14c = 0;
            if (!hyper) {
                if (curPal != 0) gfx->changepal(0);
                do { seed = (int)ofRandom(2.0f); } while (seed == prevSeed);
                *seedField = seed;
            } else {
                if (curPal != 3) gfx->setpal(3, false);
                do { seed = (int)ofRandom(2.0f); } while (seed + 4 == prevSeed);
                *seedField = seed + 4;
                gc->restarthyper();
                _gc.waves_generated = 0x1f;
                _gc.field_540c = 1;
                _gc.field_2878 = 0x21;
            }
        } else if (state == 1) {
            gc->restart();
            // orig 0x45ad99: track 2 + start chimes
            mc->play(2); mc->playef(0); mc->playef(3);
            _gc.stage_transition_state = 1;
            _gc.field_2890 = 7;
            if (!hyper) {
                do { seed = (int)ofRandom(2.0f); } while (seed == prevSeed);
                *seedField = seed;
                if (curPal != 5) gfx->changepal(5);
            } else {
                if (curPal != 6) gfx->setpal(6, false);
                do { seed = (int)ofRandom(2.0f); } while (seed + 4 == prevSeed);
                *seedField = seed + 4;
                gc->restarthyper();
                _gc.waves_generated = 0x33;
                _gc.field_540c = 1;
                _gc.field_2878 = 0x21;
            }
        } else if (state == 2) {
            gc->restart();
            // orig 0x45973c: track 3 + start chimes
            mc->play(3); mc->playef(0); mc->playef(3);
            _gc.stage_transition_state = 1;
            _gc.field_2890 = 9;
            if (!hyper) {
                do { seed = (int)ofRandom(2.0f); } while (seed + 2 == prevSeed);
                *seedField = seed + 2;
                if (curPal < 10) gfx->changepal(10);
            } else {
                if (curPal != 9) gfx->setpal(9, false);
                do { seed = (int)ofRandom(2.0f); } while (seed + 4 == prevSeed);
                *seedField = seed + 4;
                gc->restarthyper();
                _gc.waves_generated = 0x33;
                _gc.field_540c = 1;
                _gc.field_2878 = 0x28;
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

    if (_gc.field_34) {
        if (!(_gc.assigned[4] || _gc.assigned[3] || _gc.assigned[2] || _gc.assigned[5] ||
              _gc.assigned[1] || _gc.assigned[0] || _gc.assigned[6])) {
            _gc.field_34 = 0;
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
