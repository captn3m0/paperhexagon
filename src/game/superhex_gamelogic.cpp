// superhex::gamelogic — main per-frame game state machine, split out of superhex.cpp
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

#include <cstdlib>
#include "secret_ending_schedule.inc"

// 50/50 pick between two wave patterns — a shared tail in the original's
// per-stage wave dispatch.
static void generate_either(gameclass *gc, int a, int b) {
    if (ofRandom(100.0f) < 51.0f) gc->generatewave(a);
    else gc->generatewave(b);
}

void superhex::gamelogic() {
    gameclass *gc = (&_gc);
    graphicsclass *gfx = (&_gfx);

    /* SCOPE-CUT: score — scoreclass::updatescoreapi() */

    // Splash-icon fade-out, armed by setup() (45 frames).
    if ((_gc.splash_fade_active)) {
        if ((_gc.splash_fade_timer) < 1) {
            (_gc.splash_fade_active) = 0;
            // orig 0x45cfc6: the title "begin" chime fires when the countdown
            // expires (frame 45); the call itself is traced game logic.
            (&_music)->playef(15);
        } else {
            ((_gc.splash_fade_timer))--;
        }
    }

    // Mode-select wheel: live palette preview for the currently-hovered wedge.
    if (_gc.curstage == -2) {
        int wedge = (_gc._pg1[0]);
        int wantPal = -1;
        if (wedge == 0) wantPal = 0;
        else if (wedge == 5) wantPal = 5;
        else if (wedge == 4) wantPal = 10;
        else if (wedge == 3) { if (_gc.compl_a[0] == 1) wantPal = 3; }
        else if (wedge == 2) { if (_gc.compl_a[1] == 1) wantPal = 6; }
        else if (wedge == 1) { if (_gc.compl_a[2] == 1) wantPal = 9; }
        if (wantPal < 0) wantPal = 100;
        if ((_gfx._pad3[0]) != wantPal)
            gfx->setpal(wantPal, false);
    }

    gc->updatevisualeffects(_help);

    if ((_gc._pg1[1]) > 0)
        ((_gc._pg1[1]))--;

    int pulse = _gc.start_pulse;
    if (pulse < 1) {
        // Level-up ramp: five thresholds (bar_start..bar_cur-ish fields at
        // 0x5448/0x544c/0x5450/0x5454/0x5458/0x545c) advance this+0x28f0
        // 0->6, each calling gc->levelup(n); the fifth calls gc->winlevel().
        if (!(_gc.tutorial_active) && _gc.curstage >= -1 &&
            _gc.win_state < 2 &&
            _gc.curstage < 4) {
            int best = gc->getbesttime_stage();
            int &dist = _gc.current_time;
            if (dist < best) {
                dist++;
                if (gc->getbesttime_stage() <= dist) {
                    // Record-cross frame (orig 0x45c98d): save it, start the
                    // 45-frame "NEW RECORD" flash, voice "excellent" + chime.
                    gc->setbesttime(dist);
                    _gc.damage_flash_timer = 45;
                    musicclass *m = (&_music);
                    m->playef(1);
                    m->playef(3);
                }
            } else {
                dist++;
                gc->setbesttime(dist);
            }
            int distNow = dist;
            int &prog = _gc.level_progress;
            if (_gc.levelthresh[0] < distNow && prog == 0) {
                prog = 1;
                _gc.pulse_decay_timer = 30;
                if (_gc.cur_stage_num < 1) gc->levelup(1);
                { musicclass *m = (&_music); m->playef(5); m->playef(6); }
            } else if (_gc.levelthresh[1] < distNow && prog == 1) {
                prog = 2;
                _gc.pulse_decay_timer = 30;
                if (_gc.cur_stage_num < 2) gc->levelup(2);
                { musicclass *m = (&_music); m->playef(5); m->playef(7); }  // triangle
            } else if (_gc.levelthresh[2] < distNow && prog == 2) {
                prog = 3;
                _gc.pulse_decay_timer = 30;
                if (_gc.cur_stage_num < 3) gc->levelup(3);
                { musicclass *m = (&_music); m->playef(5); m->playef(8); }  // square
            } else if (_gc.levelthresh[3] < distNow && prog == 3) {
                prog = 4;
                _gc.pulse_decay_timer = 30;
                if (_gc.cur_stage_num < 4) gc->levelup(4);
                { musicclass *m = (&_music); m->playef(5); m->playef(9); }  // pentagon
            } else if (_gc.levelthresh[4] < distNow && prog == 4) {
                prog = 5;
                _gc.pulse_decay_timer = 30;
                if (_gc.cur_stage_num < 5) gc->levelup(5);
                { musicclass *m = (&_music); m->playef(5); m->playef(10); }  // hexagon
                gc->winlevel();
            } else if (_gc.levelthresh[5] < distNow && prog == 5) {
                prog = 6;
                _gc.pulse_decay_timer = 30;
                if (_gc.cur_stage_num < 5) gc->levelup(5);
                { musicclass *m = (&_music); m->playef(5); m->playef(13); }  // awesome
            }
            pulse = _gc.start_pulse;   // winlevel()/levelup() may have moved it
        }
        // Camera zoom-out (0x108) relaxes back toward its resting value.
        if (_gc.start_camera > 40) {
            int z = _gc.start_camera - 20;
            _gc.start_camera = z;
            if (z < 40) {
                _gc.start_camera = 40;
                _gc.check_collisions_flag = 1;
                (_gc._p1d1[0]) = 100;
            }
        }
    } else {
        // Post-win countdown (started by winlevel() setting this+0x5420=1,
        // handled below): tick up to 100.
        if (pulse < 100) {
            pulse++;
            _gc.start_pulse = pulse;
            /* At pulse==10 the original reported the run's score/achievement
               online (Scoreoid) and called gameclass::savescore(); the online
               reporting was removed with the networking, and no state the rest
               of this function needs depends on it. */
            if (pulse == 10) {
                // orig 0x45c33c: run-end sting + arcade highscore check fire
                // at pulse tick 10 (the network reporting above stays cut).
                if (!(_gc.tutorial_active) &&
                    _gc.special_screen == 0) {
                    if (!_gc.arcademode) {
                        if ((_gc.pause_pending)) {
                            (_gc.pause_pending) = 0;
                        } else {
                            (&_music)->playef(2);
                        }
                    } else {
                        gc->checkhighscore();
                        if (_gc.field_5748 == -1)
                            (&_music)->playef(2);
                    }
                    // Restore the run-end LOCAL persist. The original called
                    // savescore() here alongside the (removed) online report;
                    // dropping the whole call meant a normal death — start_pulse=1
                    // -> this pulse==10 tick — never wrote besttimes to suphex.dat
                    // (arcade: the checkhighscore leaderboard to scores.dat).
                    // Idempotent: besttimes are already updated live in memory.
                    gc->savescore();
                }
            }
        }
        // (A former port-only "titleRot" override of gc+0xec lived here; it
        // papered over updatevisualeffects deriving the rotation phase from
        // start_camera@0xf0 instead of self-advancing [0xec]. That is fixed
        // at the source — gameclass::updatevisualeffects — so the phase now
        // spins faithfully with no per-frame overwrite.)
        if (pulse > 59) {
            if (!(_gc.tutorial_active)) {
                int z = _gc.start_camera + 20;
                (_gc._p1d1[0]) = -40;
                _gc.start_camera = z;
                if (z > 199) {
                    if (_gc.special_screen == 3) {
                        /* Secret ending (restored — was scope-cut): winning
                           Hyper Hexagonest for the first time (winlevel sets
                           special_screen=3) drops into the stage-4 no-obstacle,
                           no-death ending scene. */
                        gc->secretending(*gfx, _music);
                        g_ending_frame = -1;   // (re)start the ending director
                        z = _gc.start_camera;
                    } else {
                        // Run-end "wonderful" stinger (orig 0x45ce26), one-shot
                        // gated on gfx+0x2884 (this+0xea5c, set by attach()).
                        if (!_gfx.attached) {
                            int sp = _gc.special_screen;
                            if (sp > 0 ||
                                (_gc.arcademode &&
                                 _gc.field_5748 >= 0))
                                (&_music)->playef(14);
                        }
                        gfx->attach();
                        z = _gc.start_camera;
                    }
                    if (z > 320) {
                        // Camera settled at the post-win frame: stop the music
                        // and clear the unlock latches. (z > 320 also rules
                        // out the z < 300 re-arm below.)
                        _gc.field_5574 = -1;
                        _gc.field_557c = -1;
                        _gc.start_camera = 320;
                        _gc.check_collisions_flag = 1;
                        (&_music)->stop();  // orig 0x45cea7
                    }
                }
                if (z < 300) {
                    _gc.field_38 = 2;
                    _gc.menu_id = 0;
                    (_gc._pg1[1]) = 10;
                }
                pulse = _gc.start_pulse;
            } else {
                int z = _gc.start_camera + 20;
                (_gc._p1d1[0]) = -40;
                _gc.start_camera = z;
                if (z > 160) {
                    (_gc.tutorial_phase) = 2;
                    (_gc.tutorial_tick) = 0;
                    gc->restart();
                    pulse = _gc.start_pulse;
                }
            }
        }
    }
    // Per-lane wall proximity: recompute the player's current side from the
    // display angle, and for the nearest wall on that side either snap the
    // display angle back in sync (very wide "solid" segments) or mark that
    // a wall was just safely passed (this+0x28ac).
    if (_gc.wall_contact > 0)
        (_gc.wall_contact)--;

    {
        int angle = _gc.start_val_b;
        int sides = _gc.start_divisor;
        int degPerSide = 360 / sides;
        _gc.cursector = angle / degPerSide;

        int enemyCount = _gc.enemy_count;
        if (enemyCount > 0) {
            for (int i = 0; i < enemyCount; i++) {
                enemyclass *elem = &_gc.enemies[i];
                bool active = elem->active != 0;
                int side = elem->field0;
                int dist = elem->distance;
                int mySide = _gc.cursector;
                if (!active || side != mySide || dist > 150) continue;
                if (dist < 145 - _gc.wall_speed) {
                    int width = elem->width;
                    if (width > 199) {
                        // orig 0x45c6e4..0x45c702: the snap WRITES the live
                        // angle (0x28a0) back to prev (0x289c) — this is the
                        // lateral wall-block (rotation into a wide wall is
                        // rejected for the frame). Dropping the 0x28a0 store
                        // let the port rotate through walls (7°/frame drift
                        // from frame 349 of steer_and_die).
                        (_gc.rotate_dir) = 0;
                        angle = _gc.start_val_a;
                        _gc.start_val_b = angle;
                        _gc.cursector = angle / degPerSide;
                    }
                    continue;
                }
                _gc.wall_contact = 1;
            }
            angle = _gc.start_val_b;
        }
        _gc.start_val_a = angle;
    }

    // Per-frame wall tick + the winlevel()-triggered flash/clear sequence.
    // pulse still carries gc->start_pulse as of the countdown above.
    bool ending_active = _gc.curstage == 4 && _gc.special_screen == 3;
    if (ending_active) {
        _gc.wall_contact = 0;
        /* Secret-ending director. The original's stage-4 state machine (a ~2.5KB
           goto block) was scope-cut here; instead we replay the EXACT per-frame
           schedule captured from the original binary running headless — wave
           spawns, palette changes, and the GAME COMPLETE transition — all keyed
           to a private ending-frame counter. The ending is frame-driven (audio
           independent) in the original, so this reproduces it deterministically
           in the headless harnesses. current_time is deliberately NOT advanced:
           the normal wave sequencer below reads it and must see it pinned at 0
           (as the original keeps it during stage 4). See
           secret_ending_schedule.inc. Stage-4 only, so the desktop regression
           goldens (which never reach the ending) are unaffected. */
        {
            int ef = ++g_ending_frame;
            // Honesty hook (comparison only): ENDING_SEED reseeds the RNG at the
            // ending start so this build GENERATES the same ofRandom wall layouts
            // as the original binary seeded identically — no injection. The
            // shipped ending stays random (env unset).
            if (ef == 0) { const char *sd = getenv("ENDING_SEED"); if (sd) srand(atoi(sd)); }
            // wall_speed ramps through the ending (gc+0x2878); replaying it keeps
            // the wall field's density tracking the original across all phases.
            for (int i = 0; i < END_SPEED_N; i++)
                if (END_SPEED_EF[i] == ef) { _gc.wall_speed = END_SPEED_ID[i]; break; }
            for (int i = 0; i < END_PAL_N; i++)
                if (END_PAL_EF[i] == ef) { gfx->changepal(END_PAL_ID[i]); break; }
            for (int i = 0; i < END_WAVE_N; i++)
                if (END_WAVE_EF[i] == ef) { gc->generatewave(END_WAVE_ID[i]); break; }
            // Camera director: drive rotation + morph; updatevisualeffects generates them.
            for (int i = 0; i < END_ROT_N; i++)
                if (END_ROT_EF[i] == ef) { _gc.check_collisions_flag = END_ROT_CCF[i];
                    if (END_ROT_CCF[i] <= 7) _gc.rotation_effect_state = 1; break; }
            for (int i = 0; i < END_MORPH_N; i++)
                if (END_MORPH_EF[i] == ef) { _gc.morph_state = END_MORPH_F140[i]; break; }
            // Camera TILT — scope-cut restored. The ending pitches the whole tunnel
            // via gc->rotation (transformscene adds it to the rotatepointx pitch for
            // curstage==4), so a non-zero rotation tilts the hexagon/walls (near
            // sides bigger than far). otisrotate() ramps rotation toward +/-9 or
            // +/-19 per check_collisions_flag (driven by END_ROT above). The tilt runs
            // ONLY during the COLOURED level-dances — the pure-B/W start and end stay
            // head-on/symmetric. Derive the colour phase statelessly from END_PAL:
            // B/W (palette 30) before the first change and again at the closing 30.
            bool coloured = false;
            for (int i = 0; i < END_PAL_N; i++)
                if (ef >= END_PAL_EF[i]) coloured = (END_PAL_ID[i] != 30);
            if (coloured) gc->otisrotate();
            else if (_gc.rotation > 0) _gc.rotation--;   // ease the tilt back to head-on
            else if (_gc.rotation < 0) _gc.rotation++;    // over the B/W fade, no snap
            if (ef == END_GAMECOMPLETE_EF) {
                // GAME COMPLETE: enter the post-win results state. drawgui_text's
                // results screen (CONGRATULATIONS / GAME COMPLETE) only draws when
                // start_pulse>=2 && start_camera>=300 (the settled post-win HUD).
                _gc.special_screen = 2;
                _gc.start_pulse = 2;
                _gc.start_camera = 300;
            }
        }
    }

    // Wall contact while the run is live (start_pulse still 0): winlevel()'s
    // flash absorbs it; otherwise it is the death.
    bool died = false;
    if (!ending_active && _gc.wall_contact >= 1 && pulse == 0) {
        if (_gc.win_state == 1) {
            // winlevel() fired: flash + clear + begin the post-win countdown.
            gfx->changepal(30);
            float r = ofRandom(2.0f);
            _gc.visual_pulse_state = 1;
            _gc.pulse_cooldown = 180;
            (_gc.whiteout_timer) = 10;
            (_gc._p_b8[3]) = 20;
            _gc.check_collisions_flag = (int)r + 8;
            gc->clearenemies();
            (&_music)->play(4);  // orig 0x45d240
            _gc.win_state = 2;
            _gc.start_pulse = 0;
        } else {
            // Death: hand the frame count to the post-run machine.
            if (!(_gc.tutorial_active))
                (&_music)->fadeout();  // orig 0x45d075
            (&_music)->playef(4);
            (_gc._pb[2]) = 0;
            _gc.start_pulse = 1;
            (_gc._p1d1[0]) = 0;
            (_gc.whiteout_timer) = 5;
            _gc.win_state = 0;
            died = true;
        }
    }

    // The tick scale (_p1d1[0]) ramps 0..10 over a run's first frames and is
    // driven negative by the post-win/death camera. Walls only march once it
    // clears 2; below that they fly back outward.
    int tickscale = (_gc._p1d1[0]);   // the death above just zeroed it
    if (!died && pulse == 0) {
        if (_gc.wave_kind_flag < 1) {
            if (tickscale < 10) {
                tickscale++;
                (_gc._p1d1[0]) = tickscale;
            }
        } else {
            int v = _gc.wave_kind_flag - 1;
            _gc.wave_kind_flag = v;
            if (tickscale >= 8 && v < 400)
                (_gc._p1d1[0]) = tickscale - 1;   // takes effect next frame
        }
    }

    if (tickscale < 2) {
        // Pull-back: walls fly OUTWARD 5 units per point of negative scale.
        // (The death frame runs this at scale 0 — a freeze that just retires
        // walls already at the center.)
        int cnt = _gc.enemy_count;
        if (cnt > 0) {
            for (int i = 0; i < cnt; i++) {
                enemyclass *elem = &_gc.enemies[i];
                int t0 = elem->distance + tickscale * -5;
                elem->distance = t0;
                if (t0 < 1) {
                    elem->distance = 0;
                    if (elem->width > 0) {
                        int t1 = elem->width + tickscale * -5;
                        elem->width = t1;
                        if (t1 < 1) elem->active = 0;
                    }
                }
            }
        }
    } else if (_gc.pulse_cooldown < 1) {
        // March: every wall closes in by wall_speed. Walls reaching the
        // center shrink away; marker "walls" fire their effect instead
        // (field0 20/21 = polygon morph via morph_state, 22 = screen pulse).
        int cnt = _gc.enemy_count;
        if (cnt > 0) {
            int step = _gc.wall_speed;
            for (int i = 0; i < cnt; i++) {
                enemyclass *elem = &_gc.enemies[i];
                int t0 = elem->distance - step;
                elem->distance = t0;
                if (t0 < 1) {
                    int field0 = elem->field0;
                    elem->distance = 0;
                    if (field0 < 10) {
                        int width = elem->width;
                        if (width < 1) continue;
                        width -= step;
                        elem->width = width;
                        if (width > 0) continue;
                    } else if (elem->active != 0) {
                        if (field0 == 20) {
                            _gc.morph_state = 1;
                            _gc.side_change_pending = 0;
                        } else if (field0 == 21) {
                            _gc.morph_state = 2;
                            _gc.side_change_pending = 0;
                        } else if (field0 == 22) {
                            _gc.visual_pulse_state = 1;
                        }
                    }
                    elem->active = 0;
                }
            }
        }
    } else {
        (_gc.wave_delay)++;
    }

    gc->cleanup();

    // Damage/hit palette-flash decay (0x110 state machine drives 0x10c
    // toward 0/255; 0xebc8 layers a second "palette swap mid-flash" state).
    int flashPhase = (_gc._p1c[1]);
    if (flashPhase == 0) {
        (_gc._p1c[1]) = 1;
    } else if (flashPhase == 1) {
        int v = (_gc._p1c[0]) + 4;
        (_gc._p1c[0]) = v;
        if (v > 254) {
            (_gc._p1c[0]) = 255;
            (_gc._p1c[1]) = 2;
        }
    } else if (flashPhase == 2) {
        int v = (_gc._p1c[0]) - 4;
        (_gc._p1c[0]) = v;
        if (v < 1) {
            (_gc._p1c[0]) = 0;
            (_gc._p1c[1]) = 0;
        }
    }
    int palFlag = _gfx.changepal_flag;
    if (palFlag == 0) {
        gfx->updatepal((_gc._p1c[0]));
    } else if (palFlag == 1) {
        int v = (_gc._p1c[0]) - 25;
        (_gc._p1c[0]) = v;
        if (v < 1) {
            (_gc._p1c[0]) = 0;
            gfx->setpal(_gfx.changepal_val, false);
            gfx->setpal(1000, false);
            _gfx.changepal_flag = 2;
        }
    } else if (palFlag == 2) {
        gfx->updatepal((_gc._p1c[0]));
        int v = (_gc._p1c[0]) + 4;
        (_gc._p1c[0]) = v;
        if (v > 254) {
            (_gc._p1c[0]) = 255;
            (_gc._p1c[1]) = 2;
            _gfx.changepal_flag = 0;
            gfx->setpal(_gfx.changepal_val, false);
        }
    }

    if (_gc.hyperflag)
        _gc.current_time += 3600;

    // Hyper-mode unlock signals (set elsewhere on completing a run) swap the
    // active difficulty into its Hyper variant and rebase the distance
    // counter for the new stage.
    if (_gc.field_557c == 1) {
        _gc.curstage = 1;
        _gc.hyperflag = 1;
        _gc.current_time -= 7200;
    }
    if (_gc.field_5574 == 2) {
        _gc.curstage = 2;
        _gc.hyperflag = 1;
        _gc.current_time -= 7200;
    } else if (_gc.curstage == 1) {
        gc->otisrotate();
    }

    // Camera-zoom target driven by the current track's beat table (orig
    // 0x45c5a9): playing position (ms) * 60 / 1000 = the game jiffy, which
    // indexes musicclass's beat buffer (musicbuf @+24, this+0x20a38);
    // the value lands in the zoom target @+0x28dc. Track index -1 = silent.
    {
        int track = _music.curtrack;  // musicclass+0x1d6f0
        if (track >= 0) {
            ofSoundPlayer *p = (&_music.music[track]);          // musicclass+0x1d4e0
            int jiffy = (p->getPositionMS() * 60) / 1000;
            // Bounds-guard the beat-buffer index. getPositionMS() is untrusted
            // per backend: OF 0.12's OpenAL returns an in-range ms, but the
            // Playdate shim's getOffset() on a just-started player can return an
            // out-of-range value, and musicbuf[jiffy] has no implicit bound
            // (crashes on level start). 30000 = sizeof musicbuf.
            if ((unsigned)jiffy < 30000u)
                (_gc._pa[0]) = _music.musicbuf[jiffy];
        }
    }

    // Zoom-timer target (this+0x28dc, "how tight the tunnel funnel looks")
    // eases toward a per-stage target.
    int stage = _gc.curstage;
    int zoomTarget;
    if (stage == -2) {
        (_gc._pa[0]) = 120;
        zoomTarget = 60;
        /* The original nests a curstage==4 "secret ending" state machine
           here (LAB_0045cc2e in the raw disassembly), gated on stage==4
           inside this stage==-2 branch — unreachable given stage is not
           reassigned between the two checks (confirmed dead code in the
           decompiled control flow), so nothing to port. */
    } else if (stage != 2) {
        zoomTarget = (int)fabs((double)(_gc._pa[0]) * 0.5);
    } else if (_gc.pulse_cooldown < 1) {
        zoomTarget = (int)fabs((double)(_gc._pa[0]) / 3.0);
    } else {
        (_gc._pa[0]) = 60;
        zoomTarget = 20;
    }
    _gc.cursector = zoomTarget;
    if (_gc.camera_offset < zoomTarget) {
        _gc.camera_offset = zoomTarget;
        if (zoomTarget > 0)
            _gc.camera_offset = zoomTarget - 1;
    } else {
        int v = _gc.camera_offset - 1;
        if (v > 0)
            _gc.camera_offset = v - 1;
        else
            _gc.camera_offset = 0;
    }

    if (_gc.curstage == 4 && _gc.special_screen == 3) {
        // Secret ending: the stage-4 director (above) drives every wave spawn on
        // the captured fixed schedule. Skip the normal per-difficulty sequencer
        // entirely — otherwise it keeps spawning too, and enemy_count runs past
        // the array bound (compose3dframe_ending then walks off the end -> crash).
    } else if (_gc.win_state >= 2) {
        // Mid win-flash / on the title wheel: hold a placeholder wave
        // instead of the difficulty-specific generator below.
        _gc.wall_speed = 15;
        int c = _gc.wave_delay;
        if (_gc.side_change_pending == 0) {
            c--;
            _gc.wave_delay = c;
        }
        if (c < 1) gc->generatewave(1000);
    } else if (!(_gc.tutorial_active)) {
        // Per-difficulty wave-generation cadence + pattern selection.
        if (stage == 0) {
            if (_gc.start_pulse == 0) {
                gc->seekangle(30);
                int dist = _gc.current_time;
                if (dist < 10801) {
                    if (dist < 7201) {
                        if (dist > 3600 && (_gfx._pad3[0]) == 0) {
                            gfx->changepal(3);
                            _gc.visual_pulse_state = 1;
                        }
                    } else if ((_gfx._pad3[0]) == 3 &&
                               _gfx.changepal_flag == 0) {
                        gfx->changepal(1);
                        _gc.visual_pulse_state = 1;
                    }
                } else {
                    gc->changetostage(1, *gfx, _music);
                }

                int spawnTimer = _gc.wave_delay;
                if (_gc.side_change_pending == 0) {
                    spawnTimer--;
                    _gc.wave_delay = spawnTimer;
                }
                if (spawnTimer < 1) {
                    unsigned int tick = _gc.waves_generated;
                    if (tick < 12) {
                        _gc.wall_speed = 22;
                    } else {
                        int gap = _gc.wall_speed;
                        if (tick < 30) {
                            if (gap < 25) _gc.wall_speed = gap + 1;
                        } else if (gap < 28) {
                            _gc.wall_speed = gap + 1;
                        }
                    }
                    if (dist > 3600 && _gc.wall_speed < 33)
                        (_gc.wall_speed)++;

                    if (tick == 5) {
                        // Wave 5: roll a fresh camera axis (0/1, != previous).
                        int prev = _gc.check_collisions_flag;
                        int roll;
                        do { roll = (int)ofRandom(2.0f); } while (roll == prev);
                        _gc.check_collisions_flag = roll;
                        _gc.camera_offset = 12;
                        tick = _gc.waves_generated;
                    }
                    if (tick % 4 == 0 && (int)tick > 5) {
                        // Every 4th wave: re-roll the axis in the band for the
                        // current minute (2/3 before the 60s mark, 4/5 after).
                        int prev = _gc.check_collisions_flag;
                        int roll;
                        if (dist < 3601) {
                            do { roll = (int)ofRandom(2.0f); } while (prev == roll + 2);
                            _gc.check_collisions_flag = roll + 2;
                        } else {
                            do { roll = (int)ofRandom(2.0f); } while (prev == roll + 4);
                            _gc.check_collisions_flag = roll + 4;
                        }
                        tick = _gc.waves_generated;
                        _gc.camera_offset = 12;
                    }
                    if (tick == 0 || _gc.first_wave_pending > 0) {
                        // Run opener: wave 100 primes the field.
                        _gc.first_wave_pending = 0;
                        gc->generatewave(100);
                        tick = _gc.waves_generated;
                    }

                    // Pattern pick, keyed on the wave count. Branches that
                    // spawn re-read the wave count afterwards (generatewave is
                    // the counter's only other writer).
                    if (tick == 10 || (tick % 20 == 0 && (int)tick > 21)) {
                        // Breather wave: no spawn — start a screen sweep and
                        // shorten the delay to the next wave instead.
                        int roll = (int)ofRandom(2.0f);
                        _gc.wave_delay = 5;
                        tick = _gc.waves_generated;
                        _gc.visual_sweep_state = roll + 1;
                    } else if (tick % 4 == 0 && (int)tick <= 0) {
                        gc->generatewave(200);
                        tick = _gc.waves_generated;
                    } else if (tick % 4 == 0 && _gc.start_divisor == 6) {
                        // On-beat wave on a settled hexagon field: the plain
                        // set, held back entirely while a morph is pending.
                        if (_gc.morph_state == 0 && (_gc._p_144[1]) == 0) {
                            gc->generatewave(101);
                            tick = _gc.waves_generated;
                        }
                    } else if ((int)tick < 6) {
                        gc->generatewave(200);
                        tick = _gc.waves_generated;
                    } else if ((int)tick < 12) {
                        _gc.wave_cycle_step = 5;
                        if (ofRandom(100.0f) > 10.0f) {
                            gc->generatewave(200);
                        } else {
                            int r = (int)ofRandom(3.0f);
                            if      (r == 0) gc->generatewave(103);
                            else if (r == 1) gc->generatewave(107);
                            else if (r == 2) {
                                if (_gc.wall_speed < 26) gc->generatewave(105);
                                else gc->generatewave(108);
                            }
                        }
                        tick = _gc.waves_generated;
                    } else {
                        // Wave 12 on: a 4-wave pattern cycle per polygon count
                        // — three "shape" waves, then one "big set" wave.
                        int prog = _gc.wave_cycle_step;
                        _gc.cursector = 4;
                        _gc.wave_cycle_step = prog + 1;
                        int sides = _gc.start_divisor;
                        if (prog + 1 < 4) {
                            _gc.cursector = sides;
                            if (_gc.morph_state == 1) {
                                sides--;   // mid-morph: pick for the target shape
                                _gc.cursector = sides;
                            }
                            if (sides == 4) {
                                if (ofRandom(100.0f) < 81.0f) gc->generatewave(301);
                                else gc->generatewave(501);
                            } else if (sides == 3) {
                                if (ofRandom(100.0f) < 81.0f) gc->generatewave(302);
                                else gc->generatewave(502);
                            } else if (sides == 5) {
                                if (ofRandom(100.0f) < 81.0f) gc->generatewave(300);
                                else gc->generatewave(500);
                            } else if (sides == 6) {
                                if (ofRandom(100.0f) > 30.0f) {
                                    ofRandom(100.0f);  // faithful: rolled, discarded
                                    gc->generatewave(202);
                                } else {
                                    int r = (int)ofRandom(3.0f);
                                    if      (r == 0) gc->generatewave(103);
                                    else if (r == 1) gc->generatewave(107);
                                    else if (r == 2) {
                                        if (_gc.wall_speed < 26)
                                            gc->generatewave(105);
                                        else if (dist < 3601 || ofRandom(100.0f) > 50.0f)
                                            gc->generatewave(108);
                                        else
                                            generate_either(gc, 120, 121);
                                    }
                                }
                            }
                            tick = _gc.waves_generated;
                        } else {
                            // 4th wave of the cycle: the big set for the shape.
                            if (sides == 4) {
                                gc->generatewave(406);
                            } else if (sides == 3) {
                                gc->generatewave(405);
                            } else if (sides == 5) {
                                if (ofRandom(100.0f) < 51.0f) gc->generatewave(407);
                                else if (ofRandom(100.0f) < 51.0f) gc->generatewave(403);
                                else gc->generatewave(402);
                            } else if (sides == 6) {
                                if (ofRandom(100.0f) < 51.0f) gc->generatewave(401);
                                else gc->generatewave(400);
                            }
                            tick = _gc.waves_generated;
                            _gc.wave_cycle_step = 0;
                        }
                    }
                    _gc.waves_generated = tick + 1;
                }
            } else if (_gc.start_pulse > 39) {
                gc->seekangle(0);
            }
            if (_gc.start_camera > 319 &&
                _gc.start_divisor < 6 &&
                _gc.morph_state == 0) {
                _gc.morph_state = 4;
            }
        } else if (stage == 1) {
            gc->seekangle(20);
            if (_gc.start_pulse == 0) {
                int dist = _gc.current_time;
                if (dist < 10801) {
                    if (dist < 7201) {
                        if (dist > 3600 && (_gfx._pad3[0]) == 5 &&
                            _gfx.changepal_flag == 0) {
                            gfx->changepal(6);
                        }
                    } else if ((_gfx._pad3[0]) == 6 &&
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
                    if ((int)tick < 12) {
                        _gc.wall_speed = 24;
                    } else if ((int)tick < 30 && _gc.wall_speed < 28) {
                        (_gc.wall_speed)++;
                    }
                    if (dist > 3600 && _gc.wall_speed < 33)
                        (_gc.wall_speed)++;

                    if (tick == 5) {
                        // Wave 5: roll a fresh camera axis (0/1, != previous).
                        int prev = _gc.check_collisions_flag;
                        int roll;
                        do { roll = (int)ofRandom(2.0f); } while (roll == prev);
                        _gc.check_collisions_flag = roll;
                        _gc.camera_offset = 12;
                        tick = _gc.waves_generated;
                    }
                    if (tick % 4 == 0 && (int)tick > 5) {
                        // Every 4th wave: re-roll the axis in the band for the
                        // current minute (2/3 before the 60s mark, 4/5 after).
                        int prev = _gc.check_collisions_flag;
                        int roll;
                        if (dist < 3601) {
                            do { roll = (int)ofRandom(2.0f); } while (prev == roll + 2);
                            _gc.check_collisions_flag = roll + 2;
                        } else {
                            do { roll = (int)ofRandom(2.0f); } while (prev == roll + 4);
                            _gc.check_collisions_flag = roll + 4;
                        }
                        tick = _gc.waves_generated;
                        _gc.camera_offset = 12;
                    }
                    if (tick == 0 || _gc.first_wave_pending > 0) {
                        // Run opener: wave 100 primes the field.
                        _gc.first_wave_pending = 0;
                        gc->generatewave(100);
                        tick = _gc.waves_generated;
                    }

                    // Pattern pick, keyed on the wave count. A roll that lands
                    // outside its handled range spawns nothing this wave
                    // (faithful to the original dispatch).
                    if (tick % 20 == 0) {
                        if ((int)tick < 1) {
                            gc->generatewave(200);
                        } else {
                            // Every 20th wave: screen pulse + a marquee set.
                            _gc.visual_pulse_state = 1;
                            int r = (int)ofRandom(4.0f);
                            if      (r == 0) gc->generatewave(101);
                            else if (r == 1) gc->generatewave(103);
                            else if (r == 2) gc->generatewave(108);
                            else if (r == 3) generate_either(gc, 113, 112);
                        }
                    } else if (tick % 4 == 0) {
                        if ((int)tick < 1) gc->generatewave(200);
                        else gc->generatewave(101);
                    } else if ((int)tick < 6) {
                        if (tick == 1) {
                            int r = (int)ofRandom(5.0f);
                            if      (r == 0) gc->generatewave(101);
                            else if (r == 1) gc->generatewave(103);
                            else if (r == 2) gc->generatewave(104);
                            else if (r == 3) gc->generatewave(111);
                            else if (r == 4) generate_either(gc, 113, 112);
                        } else {
                            gc->generatewave(200);
                        }
                    } else if ((int)tick < 12) {
                        if (ofRandom(100.0f) > 20.0f) {
                            gc->generatewave(200);
                        } else {
                            int r = (int)ofRandom(5.0f);
                            if      (r == 0) gc->generatewave(101);
                            else if (r == 1) gc->generatewave(103);
                            else if (r == 2) gc->generatewave(104);
                            else if (r == 3) gc->generatewave(111);
                            else if (r == 4) generate_either(gc, 113, 112);
                        }
                    } else if ((int)tick < 25) {
                        if (ofRandom(100.0f) < 31.0f) {
                            int r = (int)ofRandom(6.0f);
                            if      (r == 0) gc->generatewave(101);
                            else if (r == 1) gc->generatewave(103);
                            else if (r == 2) gc->generatewave(104);
                            else if (r == 3) gc->generatewave(108);
                            else if (r == 4) generate_either(gc, 113, 112);
                        } else if (ofRandom(100.0f) < 51.0f) {
                            gc->generatewave(200);
                        } else {
                            gc->generatewave(201);
                        }
                    } else if ((int)tick > 49) {
                        if (ofRandom(100.0f) < 61.0f) {
                            int r = (dist < 3601) ? (int)ofRandom(5.0f)
                                                  : (int)ofRandom(6.0f);
                            if      (r == 0) gc->generatewave(101);
                            else if (r == 1) gc->generatewave(102);
                            else if (r == 2) gc->generatewave(107);
                            else if (r == 3) gc->generatewave(108);
                            else if (r == 4) generate_either(gc, 110, 109);
                            else if (r == 5) gc->generatewave(123);
                        } else if (ofRandom(100.0f) < 51.0f) {
                            gc->generatewave(201);
                        } else {
                            gc->generatewave(202);
                        }
                    } else {  // waves 25..49 off the mod-4 beat
                        if (ofRandom(100.0f) < 41.0f) {
                            int r = (int)ofRandom(4.0f);
                            if      (r == 0) gc->generatewave(101);
                            else if (r == 1) gc->generatewave(102);
                            else if (r == 2) gc->generatewave(104);
                            else if (r == 3) gc->generatewave(108);
                        } else {
                            gc->generatewave(201);
                        }
                    }
                    (_gc.waves_generated)++;
                }
            } else if (_gc.start_pulse > 39) {
                gc->seekangle(0);
            }
        } else if (stage == 2) {
            gc->seekangle(0);
            if (_gc.start_pulse == 0) {
                int dist = _gc.current_time;
                if (dist < 7201) {
                    if (dist < 3601) {
                        if (dist > 0 && dist == (dist / 120) * 120) {
                            gfx->changepal(((_gfx._pad3[0]) - 9) % 6 + 10);
                        }
                    } else if ((_gfx._pad3[0]) > 9 &&
                               _gfx.changepal_flag == 0) {
                        gfx->changepal(9);
                        _gc.visual_pulse_state = 1;
                    }
                } else if ((_gfx._pad3[0]) != 30 &&
                           _gfx.changepal_flag == 0) {
                    gfx->changepal(30);
                    int r8 = (int)ofRandom(2.0f);
                    _gc.visual_pulse_state = 1;
                    _gc.pulse_cooldown = 180;
                    (_gc.whiteout_timer) = 10;
                    (_gc._p_b8[3]) = 20;
                    _gc.check_collisions_flag = r8 + 8;
                    gc->clearenemies();
                    (&_music)->play(4);  // orig 0x45ed69
                }

                int spawnTimer = _gc.wave_delay - 1;
                _gc.wave_delay = spawnTimer;
                if (spawnTimer < 1) {
                    unsigned int tick = _gc.waves_generated;
                    if ((int)tick < 12) _gc.wall_speed = 35;
                    if (dist > 3600) _gc.wall_speed = 40;

                    if (tick == 5) {
                        // Wave 5: pivot the camera axis within band 2/3.
                        int prev = _gc.check_collisions_flag;
                        int roll;
                        do { roll = (int)ofRandom(2.0f); } while (prev == roll + 2);
                        _gc.check_collisions_flag = roll + 2;
                        _gc.camera_offset = 12;
                        tick = _gc.waves_generated;
                    }
                    if (tick % 4 == 0 && (int)tick > 5) {
                        // Every 4th wave: re-roll the axis in the band for the
                        // current minute (4/5, then 6/7, then 8/9 past 120s).
                        int prev = _gc.check_collisions_flag;
                        int roll;
                        if (dist < 3601) {
                            do { roll = (int)ofRandom(2.0f); } while (prev == roll + 4);
                            _gc.check_collisions_flag = roll + 4;
                        } else if (dist < 7201) {
                            do { roll = (int)ofRandom(2.0f); } while (prev == roll + 6);
                            _gc.check_collisions_flag = roll + 6;
                        } else {
                            do { roll = (int)ofRandom(2.0f); } while (prev == roll + 8);
                            _gc.check_collisions_flag = roll + 8;
                        }
                        tick = _gc.waves_generated;
                        _gc.camera_offset = 12;
                    }
                    if (tick == 0 || _gc.first_wave_pending > 0) {
                        // Run opener: wave 100 primes the field.
                        _gc.first_wave_pending = 0;
                        gc->generatewave(100);
                        tick = _gc.waves_generated;
                    }

                    if (tick == 12 || tick == 24 || tick == 48)
                        _gc.rotation_effect_state = 1;
                    if (dist > 8000 && (int)tick % 5 == 0)
                        _gc.rotation_effect_state = 1;

                    // Pattern pick, keyed on the wave count. A roll that lands
                    // outside its handled range spawns nothing this wave
                    // (faithful to the original dispatch).
                    if (tick % 20 == 0) {
                        if ((int)tick < 1) {
                            gc->generatewave(200);
                        } else {
                            // Every 20th wave: screen pulse + a marquee set.
                            _gc.visual_pulse_state = 1;
                            int r = (int)ofRandom(4.0f);
                            if      (r == 0) gc->generatewave(101);
                            else if (r == 1) gc->generatewave(102);
                            else if (r == 2) gc->generatewave(104);
                            else if (r == 3) gc->generatewave(108);
                        }
                    } else if (tick % 4 == 0) {
                        if ((int)tick < 1) gc->generatewave(200);
                        else gc->generatewave(101);
                    } else if ((int)tick < 6) {
                        gc->generatewave(200);
                    } else if ((int)tick < 12) {
                        if (ofRandom(100.0f) < 21.0f) {
                            int r = (int)ofRandom(4.0f);
                            if      (r == 0) gc->generatewave(101);
                            else if (r == 1) gc->generatewave(102);
                            else if (r == 2) gc->generatewave(104);
                            else if (r == 3) gc->generatewave(108);
                        } else {
                            gc->generatewave(200);
                        }
                    } else if ((int)tick <= 24) {
                        if (ofRandom(100.0f) > 30.0f) {
                            if (ofRandom(100.0f) < 51.0f) gc->generatewave(200);
                        } else {
                            int r = (int)ofRandom(5.0f);
                            if      (r == 0) gc->generatewave(101);
                            else if (r == 1) gc->generatewave(102);
                            else if (r == 2) gc->generatewave(104);
                            else if (r == 3) gc->generatewave(108);
                            else if (r == 4) generate_either(gc, 110, 109);
                        }
                    } else if ((int)tick < 50) {
                        if (ofRandom(100.0f) > 40.0f) {
                            gc->generatewave(201);
                        } else {
                            int r = (int)ofRandom(4.0f);
                            if      (r == 0) gc->generatewave(101);
                            else if (r == 1) gc->generatewave(102);
                            else if (r == 2) gc->generatewave(108);
                            else if (r == 3) generate_either(gc, 110, 109);
                        }
                    } else {  // wave 50 on
                        if (ofRandom(100.0f) > 60.0f) {
                            if (ofRandom(100.0f) < 51.0f) gc->generatewave(201);
                            else gc->generatewave(202);
                        } else {
                            // The pick pool widens with the minute band.
                            int r;
                            if (dist < 3601)      r = (int)ofRandom(3.0f);
                            else if (dist < 7201) r = (int)ofRandom(4.0f);
                            else                  r = (int)ofRandom(7.0f);
                            if      (r == 0) gc->generatewave(101);
                            else if (r == 1) gc->generatewave(102);
                            else if (r == 2) generate_either(gc, 110, 109);
                            else if (r == 3) gc->generatewave(125);
                            else if (r == 4) generate_either(gc, 113, 112);
                            else if (r == 5) generate_either(gc, 600, 120);
                            else if (r == 6) {
                                if (ofRandom(100.0f) > 50.0f) gc->generatewave(123);
                                else gc->generatewave(103);
                            }
                        }
                    }
                    (_gc.waves_generated)++;
                }
            }
        } else if (stage == -2) {
            // Stage-select-carousel re-entry camera pan: face the wheel and
            // ease the display angle around to the opposite side.
            _gc.rotate_speed = 4;
            _gc.check_collisions_flag = -1;
            _gc.scene_rotation =
                (540 - _gc.start_val_a) % 360;
            // orig really does step the seek TWICE per -2 frame (trace-proven:
            // two seekangle(45) events at wheel entry; a lone 0x45d2fd grep is
            // misleading — don't "deduplicate" this again).
            gc->seekangle(45);
            gc->seekangle(45);
        }
    } else {
        // Exiting stage-select back into the wheel: a short 5-state camera
        // pan/settle animation (this+0x5528), ending in savescore()+detach().
        _gc.current_time = 0;
        if (_gc.start_pulse == 0) {
            gc->seekangle(30);
            int st = (_gc.tutorial_phase);
            if (st == 0) {
                (_gc._pg1[1]) = 10;
                (_gc.tutorial_phase) = 1;
                (_gc.tutorial_tick) = 0;
            } else if (st == 1) {
                int &cnt = (_gc.tutorial_tick);
                if (cnt > 2) {
                    cnt++;
                    if (cnt > 59) {
                        int v = (_gc._pg1[1]) + 2;
                        (_gc._pg1[1]) = v;
                        if (v > 10) {
                            (_gc.tutorial_phase) = 2;
                            (_gc.tutorial_tick) = 0;
                        }
                    }
                }
            } else if (st == 2) {
                _gc.wall_speed = 18;
                int cnt = (_gc.tutorial_tick) + 1;
                (_gc.tutorial_tick) = cnt;
                int spawnTimer = _gc.wave_delay;
                if (_gc.side_change_pending == 0) {
                    spawnTimer--;
                    _gc.wave_delay = spawnTimer;
                }
                if (spawnTimer < 1) {
                    gc->generatewave(205);
                    cnt = (_gc.tutorial_tick);
                }
                if (cnt > 299) {
                    int v = (_gc._pg1[1]) + 2;
                    (_gc._pg1[1]) = v;
                    if (v > 10) {
                        (_gc.tutorial_phase) = 3;
                        (_gc.tutorial_tick) = 0;
                    }
                }
            } else if (st == 3) {
                int cnt = (_gc.tutorial_tick);
                _gc.wall_speed = 22;
                (_gc.tutorial_tick) = cnt + 1;
                if (cnt + 1 > 119) {
                    int v = (_gc._pg1[1]) + 2;
                    (_gc._pg1[1]) = v;
                    if (v > 10) {
                        (_gc.tutorial_phase) = 4;
                        (_gc.tutorial_tick) = 0;
                    }
                }
            } else if (st == 4) {
                (_gc.tutorial_active) = 0;
                (_gc.tutorial_tick) = 0;
                (_gc.tutorial_phase) = 0;
                _gc.tutorialflag = 1;
                gc->savescore();   // persist tutorialflag (savescore is implemented)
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
        if (_gc.field_5580 != 1)
            _gc.current_time += 7200;
        else
            _gc.field_5580 = 0;
    }
    if (_gc.field_5574 == 2) {
        _gc.curstage = _gc.field_5570;
        hyper = _gc.field_556c != 0;
        _gc.hyperflag = hyper;
        if (_gc.field_5578 == 1) {
            _gc.field_5578 = 0;
        } else {
            _gc.current_time += 7200;
        }
    } else {
        hyper = _gc.hyperflag != 0;
    }
    if (hyper)
        _gc.current_time -= 3600;
}
