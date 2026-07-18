// superhex::gameinput — per-frame input/menu handling, split out of superhex.cpp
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


void superhex::gameinput() {
    gameclass *gc = (&_gc);
    graphicsclass *gfx = (&_gfx);

    generickeypoll();
    (_gc._pb[0]) = 0;
    (_gc._pb[1]) = 0;

    // Debounce so holding Tab doesn't repeatedly re-trigger while its
    // one-shot action (below) is still pending.
    if ((_gc._p_3c[0])) {
        if (!(_gc.field_2d) && !_gc.assigned[7])
            (_gc._p_3c[0]) = 0;
        else {
            _gc.assigned[7] = 0;
            (_gc.field_2d) = 0;
        }
    }

    /* SCOPE-CUT: score — arcade-mode high-score-slot letter entry (gated on
       this+0x5758 "arcade mode" && slot this+0x5760 >= 0 && this+0x108 ==
       0x140, original 0x4593ec -> 0x459cc0). Only reachable after finishing
       an arcade run; the options-screen arcade toggle itself works below. */

    // Username-editor typed input (original 0x459411 -> 0x459828/0x459ec0):
    // letter keys (upper/lower keycodes), Backspace and Enter act directly
    // while the entry screen (menu 9) is up. gc+0x5758 is the typed-key
    // repeat cooldown: while it runs all typed keys are ignored, and it
    // rewinds to 0 early once every relevant key is released.
    if (_gc.menu_id == 9) {
        if ((_gc._p_5758[0]) > 0) {
            (_gc._p_5758[0])--;
            if (!_tail[0xc]) {                    // backspace released and...
                bool held = false;
                for (int i = 0; i < 0x1a; i++)
                    if (_tail[0x45 + i] || _tail[0x65 + i]) { held = true; break; }
                if (!held) (_gc._p_5758[0]) = 0;  // ...all letters released
            }
        } else {
            for (int i = 0; i < 0x1a; i++) {
                if (!_tail[0x45 + i] && !_tail[0x65 + i]) continue;
                if (_gc.sc.username.length() > 0xe) continue;
                _gc.field_5744 = i;               // typing also moves the cursor
                _gc.sc.username.push_back((char)('A' + i));
                (_gc._p_5758[0]) = 10;
                (&_music)->playef(11);
            }
            if (_tail[0xc]) {                     // Backspace
                (_gc._p_5758[0]) = 10;
                (&_music)->playef(12);
                if (!_gc.sc.username.empty()) {
                    if (_gc.sc.username.compare("PLAYER") == 0)
                        _gc.sc.username = "";
                    else
                        _gc.sc.username.erase(_gc.sc.username.size() - 1);
                }
            }
            if (_tail[0x11]) {                    // Enter = done
                gc->savesettings();
                (&_music)->playef(5);
                _gc.menu_id = 0;
                (_gc.menu_row) = 0;
                _gc.await_key_release = 1;
                _gc.assigned[4] = 0;
                _gc.field_38 = 2;
            }
        }
    }

    // Stage-select left/right debounce (mouse-drag vs single-press lock).
    if ((_gc.tutorial_active) && (_gc.tutorial_phase) == 1) {
        int st = (_gc.tutorial_tick);
        if (st == 0) {
            if (_gc.assigned[2]) (_gc.tutorial_tick) = 1;
            if (_gc.assigned[3]) (_gc.tutorial_tick) = 2;
        } else {
            bool hit = (st == 1) ? _gc.assigned[3] : (st == 2) ? _gc.assigned[2] : false;
            if (hit) (_gc.tutorial_tick) = 3;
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
                bool cooldown = (_gc.input_cooldown) > 0;
                if (cooldown)
                    ((_gc.input_cooldown))--;
                int spin = _gc.wheel_spin;
                int angle;
                if (spin == 0 && !cooldown) {
                    // No spin in flight: a fresh left/right starts one.
                    if (!_gc.assigned[2] && _gc.assigned[3]) {
                        _gc.wheel_spin = 10;
                        (_gc.input_cooldown) = 8;
                        (&_music)->playef(12);  // orig 0x45a8a6
                        spin = 10;
                    } else if (_gc.assigned[2]) {
                        _gc.wheel_spin = -10;
                        (_gc.input_cooldown) = 8;
                        (&_music)->playef(12);  // orig 0x45ae72
                        spin = -10;
                    }
                }
                if (spin == 0) {
                    // Idle wheel: bleed the nudge counter, hold the angle.
                    int wedge = (_gc._p1e[0]);
                    if (wedge < 0) (_gc._p1e[0]) = wedge + 1;
                    else if (wedge > 0) (_gc._p1e[0]) = wedge - 1;
                    angle = _gc.start_val_b;
                } else {
                    if (spin < 0) {
                        _gc.wheel_spin = spin + 1;
                        angle = _gc.start_val_a + 6;
                        if (spin + 1 == 0) {
                            int w = ((_gc._pg1[0]) + 1) % 6;
                            (_gc._pg1[0]) = w;
                            angle = w * 0x3c + 0x1e;
                        }
                        _gc.start_val_b = angle;
                        (_gc._p1e[0]) -= 1;
                    } else {
                        _gc.wheel_spin = spin - 1;
                        angle = _gc.start_val_a - 6;
                        if (spin - 1 == 0) {
                            int w = ((_gc._pg1[0]) + 5) % 6;
                            (_gc._pg1[0]) = w;
                            angle = w * 0x3c + 0x1e;
                        }
                        _gc.start_val_b = angle;
                        (_gc._p1e[0]) += 1;
                    }
                    int wnew = (_gc._p1e[0]);
                    if (wnew >= 0xb) (_gc._p1e[0]) = 10;
                    angle = _gc.start_val_b;
                }
                if (angle < 0) _gc.start_val_b = angle + 0x168;
                else if (angle > 0x167) _gc.start_val_b = angle - 0x168;
            }

            if (_gc.assigned[4]) {  // confirm wedge selection
                int wedge = (_gc._pg1[0]);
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
                    (_gc.input_cooldown) = 0;
                    (_gc.whiteout_timer) = 5;
                    (_gc._p_b8[3]) = 10;
                    _gc.start_camera = 0x140;
                    _gc.start_pulse = 0x3c;
                }
            }

            // Tab from the wheel -> leaderboard view (state 5); leaderboard
            // content itself is SCOPE-CUT (score), but the state transition
            // is kept so Esc can navigate back out cleanly.
            if ((_gc.field_c1b4) == 0 && _gc.assigned[7] &&
                !_gc.arcademode) {
                (&_music)->playef(5);  // orig 0x45a146
                _gc.curstage = -1;
                gfx->setpal(100, true);
                _gc.seekangle_cur = 0;
                _gc.menu_id = 5;
                (_gc.menu_row) = 0;
                _gc.start_pulse = 0x3c;
                _gc.check_collisions_flag = 1;
                _gc.start_camera = 300;
                _gc.await_key_release = 1;
                _gc.field_38 = 2;
                /* SCOPE-CUT: score — scoreclass::resetleaderboards() */
            }

            // A wheel confirm arms start_pulse (and set state to the picked
            // stage above); force state back to -2 so the rotation block is
            // skipped and flow falls to the splash/run-confirm tail — the
            // original jumps there directly. The run-start confirm on that
            // tail is what fires the same-frame wheel->run transition.
            if (_gc.start_pulse == 0)
                state = _gc.curstage;
            else
                state = -2;
        }

        if (state > -2) {
            // Background hexagon rotation effect, active during both menus
            // and actual play; also the Esc-to-pause trigger.
            int angle = 0, wedge = 0;
            if (!_gc.assigned[2] && _gc.assigned[3]) {
                angle = _gc.start_val_a - _gc.rotate_speed;
                (_gc.rotate_dir) = -1;
                wedge = (_gc._p1e[0]) + 1;
                (_gc._p1e[0]) = wedge;
                _gc.start_val_b = angle;
            } else if (_gc.assigned[2]) {
                angle = _gc.start_val_a + _gc.rotate_speed;
                (_gc.rotate_dir) = 1;
                wedge = (_gc._p1e[0]) - 1;
                (_gc._p1e[0]) = wedge;
                _gc.start_val_b = angle;
            } else {
                // Idle: gently ease this+0x28a0 back to the resting phase
                // (a period-6 slot pattern derived from the wall spacing).
                if ((_gc.field_553c)) {
                    int period = (int)(6.0 / (double)(_gc.start_divisor -
                                                       _gc.field_138));
                    int cur = _gc.start_val_a;
                    int phase = cur % period;
                    (_gc._p_144[0]) = period;
                    int half = period / 2;
                    if (phase != half) {
                        int lock = (_gc.rotate_dir);
                        if (lock <= 0) {
                            if (lock != 0) {
                                cur -= _gc.rotate_speed;
                                _gc.start_val_b = cur;
                                int ph2 = cur % period;
                                if (ph2 < half && half <= phase) {
                                    int snap = (cur - ph2) / period;
                                    *(char *)(&_gc.cursector) = (char)snap;
                                    _gc.start_val_b = half + snap * period;
                                }
                            }
                        } else {
                            cur += _gc.rotate_speed;
                            _gc.start_val_b = cur;
                            int ph2 = cur % period;
                            if (half < ph2 && phase <= half) {
                                int snap = (cur - ph2) / period;
                                _gc.start_val_b = half + snap * period;
                            }
                        }
                    }
                }
                wedge = (_gc._p1e[0]);
                if (wedge < 0) (_gc._p1e[0]) = wedge + 1;
                else if (wedge > 0) (_gc._p1e[0]) = wedge - 1;
                // While bleeding a positive nudge the original leaves angle
                // at 0 (the clamp/wrap below are no-ops on that path: the
                // standing clamp keeps wedge <= 10).
                if (wedge <= 0)
                    angle = _gc.start_val_b;
            }
            if (wedge > 10) (_gc._p1e[0]) = 10;
            else if (wedge < -10) (_gc._p1e[0]) = -10;
            if (angle < 0) _gc.start_val_b = angle + 0x168;
            else if (angle > 0x167) _gc.start_val_b = angle - 0x168;

            if (!_gc.assigned[6]) return;
            if (_gc.await_key_release) return;
            _gc.wall_contact = 2;
            _gc.await_key_release = 1;
            (_gc.pause_pending) = 1;  // pause-menu trigger
            return;
        }
    }

    // Initial splash: wait ~1s (this+0x108==camera settled), then Enter
    // opens the mode-select wheel (0x5534==1) for the very first time, or
    // (==2) returns to a plain title/arcade state.
    {
        int splash = _gc.special_screen;
        if (splash > 0 && _gc.start_camera == 0x140) {
            int &timer = (_gc._p_5520[0]);
            timer++;
            if (timer < 0x3c) return;
            if (splash == 1) {
                if (!_gc.assigned[4] || (_gc.field_a9)) return;
                _gc.special_screen = 0;
                (_gc._p_5520[0]) = 0;
                (&_music)->playef(5);  // orig 0x45a2cb
                int unlocked = gc->lastunlocked();
                _gc.curstage = 6 - unlocked;
                (_gc._pg1[0]) = 6 - unlocked;
                gc->stageselect();
                (_gc.whiteout_timer) = 5;
                (_gc._p_b8[3]) = 10;
                _gc.start_divisor = 6;
                _music.replaycount = 0;
                _gc.field_38 = 1;
                _gc.menu_id = 0;
                (_gc.menu_row) = 0;
                _gc.start_val_b =
                    (_gc._pg1[0]) * 0x3c + 0x1e;
                return;
            }
            if (splash != 2) return;
            if (!_gc.assigned[4] || (_gc.field_a9)) return;
            _gc.special_screen = 0;
            (_gc._p_5520[0]) = 0;
            (&_music)->playef(5);  // orig 0x459c0c
            gc->stageselect();
            (&_music)->playef(5);  // orig 0x459c22
            (_gc.whiteout_timer) = 5;
            (_gc._p_b8[3]) = 10;
            _gc.start_divisor = 6;
            _music.replaycount = 0;
            _gc.curstage = -1;
            gfx->setpal(100, true);
            _gc.seekangle_cur = 0;
            _gc.start_pulse = 0x3c;
            _gc.check_collisions_flag = 1;
            _gc.start_camera = 300;
            _gc.menu_id = 1;
            _gc.await_key_release = 1;
            (_gc._pg1[0]) = 0;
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
        int menu = _gc.menu_id;
        if (menu == 0) {
            // Title: 3 rows on this+0xc1d0 (0=start,1=options,2=mode2),
            // left/right cycle, this+0xb4 is the button-bounce cooldown.
            if ((_gc.input_cooldown) > 0) {
                ((_gc.input_cooldown))--;
            } else {
                if (_gc.assigned[2]) {
                    (_gc.input_cooldown) = 8;
                    (_gc.menu_row) =
                        ((_gc.menu_row) + 2) % 3;
                    (&_music)->playef(12);
                }
                if (_gc.assigned[3]) {
                    (_gc.input_cooldown) = 8;
                    (_gc.menu_row) =
                        ((_gc.menu_row) + 1) % 3;
                    (&_music)->playef(12);
                }
            }
            if (_gc.assigned[4]) {
                int row = (_gc.menu_row);
                if (row == 0) {
                    // START: open the mode-select wheel. stageselect() sets
                    // curstage=-2 AND resets this+0xfc to 0, re-arming the
                    // pulse-gated wheel machine above for the next frame.
                    gc->stageselect();
                    (_gc._pg1[0]) = 0;
                    (&_music)->playef(11);
                    _gc.menu_id = 0;
                    (_gc.menu_row) = 0;
                } else if (row == 1) {
                    _gc.menu_id = 4;
                    (_gc.menu_row) = 0;
                    _gc.await_key_release = 1;
                    (&_music)->playef(11);
                    (_gc._pg1[0]) = 0;
                    _gc.field_38 = 3;
                } else {
                    _gc.menu_id = 1;
                    _gc.await_key_release = 1;
                    (&_music)->playef(11);
                    (_gc._pg1[0]) = 0;
                    _gc.field_38 = 3;
                }
            }
            if (_gc.assigned[6] && !_gc.await_key_release)
                ofExit(0);  // Esc at the title quits
        } else if (menu == 1) {
            // mode2 screen: 3 items on this+0x5414, left/right cycle; OK has
            // no keyboard action here in the original (touch/C-key only).
            if ((_gc.input_cooldown) > 0) {
                ((_gc.input_cooldown))--;
            } else {
                if (_gc.assigned[2]) {
                    (_gc.input_cooldown) = 8;
                    (_gc._pg1[0]) =
                        ((_gc._pg1[0]) + 2) % 3;
                    (&_music)->playef(12);
                }
                if (_gc.assigned[3]) {
                    (_gc.input_cooldown) = 8;
                    (_gc._pg1[0]) =
                        ((_gc._pg1[0]) + 1) % 3;
                    (&_music)->playef(12);
                }
            }
            if (_gc.assigned[6] && !_gc.await_key_release) {
                (&_music)->playef(5);
                _gc.menu_id = 0;
                (_gc.menu_row) = 2;
                _gc.await_key_release = 1;
                _gc.field_38 = 2;
            }
            /* SCOPE-CUT: credits — C/c here opens the credits screen
               (menu 2, setpal(101)). */
        } else if (menu == 4) {
            // Options: 6 rows on this+0xc1d0, left|up / right|down cycle.
            if ((_gc.input_cooldown) > 0) {
                ((_gc.input_cooldown))--;
            } else {
                if (_gc.assigned[2] || _gc.assigned[0]) {
                    (_gc.input_cooldown) = 8;
                    (_gc.menu_row) =
                        ((_gc.menu_row) + 5) % 6;
                    (&_music)->playef(12);
                }
                if (_gc.assigned[3] || _gc.assigned[1]) {
                    (_gc.input_cooldown) = 8;
                    (_gc.menu_row) =
                        ((_gc.menu_row) + 1) % 6;
                    (&_music)->playef(12);
                }
            }
            // OK on the selected row (original 0x45ab6f -> 0x45b8ce).
            if (_gc.assigned[4] && !_gc.await_key_release) {
                int row = (_gc.menu_row);
                if (row == 0) {
                    // Fullscreen toggle (0x45ab89): flip this+0x2c, rebuild
                    // fonts/window via updategraphicsmode, persist.
                    _gc.fullscreen = (_gc.fullscreen == 0);
                    gfx->updategraphicsmode(_gc, true);
                    _gc.await_key_release = 1;
                    gc->savesettings();
                } else if (row == 1) {
                    // Sound toggle (0x45bdb8): disabling is silent, enabling
                    // plays the confirm blip.
                    if (_gc.soundenabled != 0) {
                        _gc.soundenabled = 0;
                        ofSoundSetVolume(0.0f);
                    } else {
                        _gc.soundenabled = 1;
                        ofSoundSetVolume(1.0f);
                        (&_music)->playef(11);
                    }
                    gc->savesettings();
                    _gc.await_key_release = 1;
                } else if (row == 2) {
                    // Vsync toggle (0x45bd74).
                    if (_gc.field_c1a4 == 1) {
                        _gc.field_c1a4 = 0;
                        ofSetVerticalSync(false);
                    } else {
                        _gc.field_c1a4 = 1;
                        ofSetVerticalSync(true);
                    }
                    (&_music)->playef(11);
                    gc->savesettings();
                    _gc.await_key_release = 1;
                } else if (row == 3) {
                    // Arcade-mode toggle (0x45c037).
                    if (_gc.arcademode != 0) {
                        _gc.arcademode = 0;
                        gc->savearcadescores();
                        gc->switchtonormalmode();
                    } else {
                        _gc.arcademode = 1;
                        gc->savescore();
                        gc->switchtoarcademode();
                    }
                    (&_music)->playef(11);
                    gc->savesettings();
                    _gc.await_key_release = 1;
                } else if (row == 4) {
                    // Delete records (0x45bff5): open the confirm screen
                    // (menu 2) on the warning palette.
                    (&_music)->playef(11);
                    _gc.menu_id = 2;
                    gfx->setpal(101, false);
                    (_gc.field_2d) = 0;
                    _gc.await_key_release = 1;
                    _gc.field_38 = 2;
                } else if (row == 5) {
                    // Change username (0x45b8f2): open the entry screen.
                    (&_music)->playef(11);
                    _gc.menu_id = 9;
                    _gc.await_key_release = 1;
                    _gc.field_38 = 2;
                }
            }
            if (_gc.assigned[6] && !_gc.await_key_release) {
                (&_music)->playef(5);
                _gc.menu_id = 0;
                (_gc.menu_row) = 1;
                _gc.await_key_release = 1;
                _gc.field_38 = 2;
            }
        } else if (menu == 2) {
            // Delete-records confirm (original 0x45a361): OK (0x45b52c)
            // wipes scores + achievements and persists; Esc backs out.
            // Both return to the title menu on the normal palette.
            if (_gc.assigned[4] && !_gc.await_key_release) {
                (&_music)->playef(4);
                gc->clearscore();
                (_gc.whiteout_timer) = 5;
                (_gc._p_b8[3]) = 10;
                gc->savesettings();
                _gc.sc.resetAchievements();
                _gc.menu_id = 0;
                (_gc.menu_row) = 0;
                gfx->setpal(100, false);
                _gc.await_key_release = 1;
            }
            if (_gc.assigned[6] && !_gc.await_key_release) {
                (&_music)->playef(5);
                _gc.menu_id = 0;
                (_gc.menu_row) = 0;
                gfx->setpal(100, false);
                _gc.await_key_release = 1;
                _gc.field_38 = 2;
            }
        } else if (menu == 9) {
            // Username entry (original 0x45b782): left/right slide the
            // on-screen keyboard cursor this+0x575c (0..25 = A-Z, 26 = space,
            // 27 = DEL, 28 = END) on its own repeat cooldown this+0xb8; while
            // the cooldown runs, held left/right are swallowed and OK is not
            // sampled. OK applies the selected key (no await_key_release gate in the
            // original — the 10-frame cooldown is the debounce).
            if (_gc.field_a0 > 0) {
                (_gc.field_a0)--;
                _gc.assigned[2] = 0;
                _gc.assigned[3] = 0;
            } else {
                if (_gc.assigned[2]) {
                    _gc.assigned[2] = 0;
                    (&_music)->playef(12);
                    (_gc.field_5744)--;
                    _gc.field_a0 = 4;
                } else if (_gc.assigned[3]) {
                    _gc.assigned[3] = 0;
                    (&_music)->playef(12);
                    (_gc.field_5744)++;
                    _gc.field_a0 = 4;
                }
                if (_gc.field_5744 < 0) _gc.field_5744 += 0x1d;
                if (_gc.field_5744 > 0x1c) _gc.field_5744 -= 0x1d;
                if (_gc.assigned[4]) {
                    (&_music)->playef(11);
                    _gc.field_a0 = 10;
                    int key = _gc.field_5744;
                    if (key <= 0x19) {
                        if (_gc.sc.username.length() <= 0xe)
                            _gc.sc.username.push_back((char)('A' + key));
                    } else if (key == 0x1a) {          // space bar
                        if (_gc.sc.username.length() <= 0xe)
                            _gc.sc.username += " ";
                    } else if (key == 0x1b) {          // DEL
                        if (!_gc.sc.username.empty()) {
                            if (_gc.sc.username.compare("PLAYER") == 0)
                                _gc.sc.username = "";
                            else
                                _gc.sc.username.erase(_gc.sc.username.size() - 1);
                        }
                    } else if (key == 0x1c) {          // END
                        gc->savesettings();
                        (&_music)->playef(5);
                        _gc.menu_id = 0;
                        (_gc.menu_row) = 0;
                        _gc.assigned[4] = 0;
                        _gc.await_key_release = 1;
                        _gc.field_38 = 2;
                    }
                }
            }
        }
        // menus 3,5..8,10 (credits/leaderboards/controls submenu):
        // SCOPE-CUT actions; the Esc dispatch below still exits them.
    }

    // Esc dispatch outside the -1 menu (original 0x4595d4): pause-adjacent
    // states 4/-2 back out; an in-run Esc re-opens stage select.
    if (_gc.assigned[6] && !_gc.await_key_release) {
        int state = _gc.curstage;
        if (state == 4 || state < 0) {
            if (state == -2) {
                (&_music)->playef(5);  // orig 0x45a3f4
                _gc.curstage = -1;
                gfx->setpal(100, true);
                _gc.seekangle_cur = 0;
                _gc.menu_id = 0;
                (_gc.menu_row) = 0;
                _gc.start_pulse = 0x3c;
                _gc.check_collisions_flag = 1;
                _gc.start_camera = 300;
                _gc.await_key_release = 1;
                _gc.field_38 = 2;
            }
        } else {
            (&_music)->playef(5);  // orig 0x45a54c
            (_gc._pg1[0]) =
                (6 - ((_gc.hyperflag == 0 ? 0 : 3) + state)) % 6;
            gc->stageselect();
            _gc.menu_id = 0;
            (_gc.menu_row) = 0;
            (_gc.whiteout_timer) = 5;
            (_gc._p_b8[3]) = 10;
            _gc.start_divisor = 6;
            _music.replaycount = 0;
            _gc.await_key_release = 1;
            _gc.start_val_b =
                (_gc._pg1[0]) * 0x3c + 0x1e;
        }
    }

    if ((_gc.field_c1b4) == 0 && _gc.assigned[7] &&
        _gc.start_camera == 0x140 &&
        _gc.menu_id < 5 && !_gc.arcademode) {
        (&_music)->playef(5);  // orig 0x45a3a8
        _gc.curstage = -1;
        gfx->setpal(100, true);
        _gc.seekangle_cur = 0;
        _gc.menu_id = 5;
        (_gc.menu_row) = 0;
        _gc.start_pulse = 0x3c;
        _gc.check_collisions_flag = 1;
        _gc.start_camera = 300;
        _gc.await_key_release = 1;
        _gc.field_38 = 2;
        /* SCOPE-CUT: score — scoreclass::resetleaderboards() */
    }

    // The critical "confirm mode-select wheel -> start playing" trigger:
    // Up or Enter, camera settled, and a stage already latched. The original
    // (0x45964f: test/js) requires curstage >= 0 — the wheel's own OK handler
    // above sets curstage=0/1/2 first, then THIS fires on the same frame's
    // fall-through. (A previous >= -1 bound here made it fire at the title.)
    if ((_gc.assigned[0] || _gc.assigned[4]) && !(_gc.field_a9) &&
        _gc.start_camera == 0x140 &&
        _gc.curstage >= 0) {
        _gc.field_38 = 0;
        _gc.level_progress = 0;
        _gc.field_5574 = -1;
        _gc.field_557c = -1;
        int best = gc->getbesttime_stage();
        gc->setrank(best);
        _gc.bar_start = 0;
        if (_gc.cur_stage_num < 5) {
            _gc.bar_end = _gc.levelthresh[_gc.cur_stage_num];
        } else {
            _gc.bar_end = gc->getbesttime_stage();
        }

        int state = _gc.curstage;
        if (state < -1 || _gc.tutorialflag != 0) {
            if (!(_gc.tutorial_active)) {
                gfx->detach();
                state = _gc.curstage;
            }
        } else {
            (_gc.tutorial_active) = 1;
            (_gc.tutorial_phase) = 0;
        }
        /* SCOPE-CUT: score — scoreclass::getleaderboard() */

        state = _gc.curstage;
        bool hyper = _gc.hyperflag != 0;
        int curPal = (_gfx._pad3[0]);
        int *seedField = (&_gc.check_collisions_flag);
        int prevSeed = *seedField;
        int seed;
        musicclass *mc = (&_music);
        if (state == 0) {
            gc->restart();
            // orig 0x45a8bf: track 1 + start chimes
            mc->play(1); mc->playef(0); mc->playef(3);
            _gc.stage_transition_state = 0;
            _gc.rotate_speed = 7;
            _gc.wave_cycle_step = 0;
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
                _gc.first_wave_pending = 1;
                _gc.wall_speed = 0x21;
            }
        } else if (state == 1) {
            gc->restart();
            // orig 0x45ad99: track 2 + start chimes
            mc->play(2); mc->playef(0); mc->playef(3);
            _gc.stage_transition_state = 1;
            _gc.rotate_speed = 7;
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
                _gc.first_wave_pending = 1;
                _gc.wall_speed = 0x21;
            }
        } else if (state == 2) {
            gc->restart();
            // orig 0x45973c: track 3 + start chimes
            mc->play(3); mc->playef(0); mc->playef(3);
            _gc.stage_transition_state = 1;
            _gc.rotate_speed = 9;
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
                _gc.first_wave_pending = 1;
                _gc.wall_speed = 0x28;
            }
        }
    }
}
