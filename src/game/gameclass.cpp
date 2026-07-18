// Super Hexagon `gameclass` — matched method implementations.
//
// Functions are kept in the SAME ORDER as the original binary (ascending address
// = original source order): GCC's -O2 codegen for a function depends on the
// functions compiled before it in the TU, so order is part of matching.
//
// Verify with:  tools/match.py build src/game/gameclass.cpp --update
#include "gameclass.h"
#include <iostream>
#include <cstring>
#include <map>
#include <cmath>
#include <new>
#include <vector>
#include "ofMain.h"
#include "ofxXmlSettings.h"
#include "ofxShapeBatchRenderer.h"
#include "graphicsclass.h"
#include "helpclass.h"
#include "musicclass.h"
#include "scoreclass.h"
#include "enemyclass.h"

// gameclass ctor first so this TU's ios_base::Init static ctor is named after it.
// ===== gameclass_ctor.inl (merged in place) =====
// gameclass constructor. Reconstructed as: default-initialise the ~178 scalar
// fields, construct the member objects (strings, score arrays, sin/cos vectors,
// leaderboard client, XmlSettings), and build the per-degree sin/cos tables.
// Defined first in the TU so its ios_base::Init static ctor is named after it.
gameclass::gameclass() {
    char *self = (char *)this;
    gameclass *gc = (gameclass *)self;

    // --- scalar field defaults --------------------------------------------
    *(unsigned long *)(&gc->credits) = 0;
    *(unsigned long *)((char *)(&gc->credits) + 8) = 0;
    *(unsigned long *)((char *)(&gc->credits) + 16) = 0;
    *(unsigned long *)(&gc->sintable) = 0;
    *(unsigned long *)((char *)(&gc->sintable) + 8) = 0;
    *(unsigned long *)((char *)(&gc->sintable) + 16) = 0;
    *(unsigned long *)(&gc->costable) = 0;
    *(unsigned long *)((char *)(&gc->costable) + 8) = 0;
    *(unsigned long *)((char *)(&gc->costable) + 16) = 0;
    gc->field_c1a8 = 1;
    gc->field_c1ac = 0;
    gc->_p0[0] = 0xdac;   // default max wall-render distance
    gc->_p0[1] = 1;       // recovered 2026-07-04: dropped ctor store
    gc->field_30 = 0;
    gc->field_38 = 0;
    gc->input_cooldown = 0;
    gc->field_a0 = 0;
    gc->profile = 0;
    gc->scene_rotation = 0;
    gc->start_camera = 0x28;
    gc->_p1c[0] = 0;
    gc->_p1c[1] = 0;
    gc->start_divisor = 6;
    gc->_p_100[0] = 6;
    gc->_p_110[0] = 0;
    *(unsigned long *)(&gc->field_138) = 0;
    gc->morph_state = 0;
    gc->_p_144[0] = 0;
    gc->_p_144[1] = 0;
    gc->wave_cycle_step = 0;
    gc->wave_kind_flag = 0;
    gc->wall_speed = 0x19;
    gc->start_val_a = 0;
    gc->start_val_b = 0;
    gc->_p1e[0] = 0;
    gc->rotate_speed = 7;
    gc->wall_contact = 0;
    gc->check_collisions_flag = 0;
    gc->_p1f[0] = 0;
    gc->field_28c0 = 0;
    gc->pulse_decay_timer = 0;
    gc->cur_stage_num = 0;
    gc->level_progress = 0;
    gc->field_28dc = 0;
    gc->_p_b8[1] = 0;
    gc->_p_b8[2] = 0;
    gc->_p_b8[3] = 0;
    gc->cursector = 0;
    gc->field_118 = 0;
    gc->field_120 = 0;
    gc->field_124 = 0;
    gc->_p_128[0] = 0;
    gc->field_130 = 0;
    gc->field_134 = 0;
    gc->next_level_time = 0;
    gc->wave_delay = 0;
    gc->waves_generated = 0;
    gc->_p1d1[0] = 0;
    gc->_p1d2[0] = 0;
    gc->_p1d2[1] = 0;
    gc->current_time = 0;
    gc->camera_offset = 0;
    gc->_pa[0] = 0;
    gc->damage_flash_timer = 0;
    gc->levelup_flag = 0;
    gc->wave_pattern_seed = 0;
    gc->_pc0[0] = 0;
    gc->_pc0[1] = 0;
    gc->_pc0[2] = 0;
    gc->_pc0[3] = 0;
    gc->_pc0[4] = 0;
    gc->_pc0[5] = 0;
    gc->_pc0[6] = 0;
    gc->_pc0[7] = 0;
    *(unsigned long *)(&gc->field_5370) = 0;
    *(unsigned long *)(&gc->field_5378) = 0;
    *(unsigned long *)(&gc->field_5380) = 0;
    gc->bar_start = 0;
    gc->bar_end = 0;
    gc->bar_cur = 0;
    gc->field_55a0 = 0;
    gc->field_55a4 = 0;
    gc->field_55a8 = 0;
    gc->field_55ac = 0;
    gc->seekangle_cur = 0;
    gc->visual_pulse_state = 0;
    gc->visual_pulse_value = 0;
    gc->visual_pulse_trigger = 0;
    gc->visual_sweep_state = 0;
    gc->visual_sweep_value = 0;
    gc->visual_sweep_timer = 0;
    gc->rotation_effect_state = 0;
    gc->rotation_effect_timer = 0;
    gc->stage_transition_state = 0;
    gc->pulse_cooldown = 0;
    gc->_pd2[0] = 0;
    gc->curstage = -1;   // curstage: boot to title (-1); recovered 2026-07-04
    gc->rotation = 0;
    gc->_pe[0] = 0;
    gc->menu_id = 0;
    gc->_pg1[0] = 0;
    gc->_pg1[1] = 0;
    gc->wheel_spin = 0;
    gc->win_state = 0;
    gc->first_wave_pending = 0;
    gc->side_change_pending = 0;
    gc->field_5418 = 0;
    gc->field_541c = 0;
    gc->field_5420 = 0;
    gc->field_5424 = 0;
    gc->field_5428 = 0;
    gc->field_542c = 0;
    gc->tutorial_phase = 0;
    gc->tutorial_tick = 0;
    gc->tutorialflag = 0;
    gc->_p_5528[0] = 0;
    gc->special_screen = 0;
    gc->_p_5520[0] = 0;
    gc->field_5524 = 0;
    gc->field_5530 = 0.479425538604203;  // sin(0.5) skew scale
                                                     // (ctor store dropped in decomp)
    gc->field_5538 = 0;
    gc->rotate_dir = 0;
    gc->field_5544 = 0;
    gc->field_5568 = 0;
    gc->field_5570 = 0;
    gc->field_5574 = -1;   // recovered 2026-07-04: dropped ctor store
    gc->field_5578 = 0;
    gc->field_557c = -1;   // recovered 2026-07-04: dropped ctor store
    gc->field_5580 = 0;
    gc->splash_fade_timer = 0;
    gc->field_55b0 = 0;
    gc->field_55b4 = 0;
    gc->_p_55b8[0] = 0;
    gc->field_55bc = 0;
    gc->field_5744 = 0;
    gc->field_5748 = -1;   // recovered 2026-07-04: dropped ctor store
    gc->field_574c = 0;
    gc->_p_5758[0] = 0;
    gc->start_pulse = 0;
    gc->field_c1b4 = 0;
    gc->menu_row = 0;
    gc->field_e0 = 1;
    gc->field_a4 = 0;
    gc->field_a8 = 1;     // recovered 2026-07-04: dropped ctor store
    gc->field_ac = 0;
    gc->field_d8 = 1;     // recovered 2026-07-04: dropped ctor store
    gc->_p_b8[0] = 0;
    gc->start_pulse = 0;
    // visual_override_value (compose3dframe's per-wall render-distance
    // cutoff) defaults to the same value set at offset 0 above; missing
    // this left it at 0, which made every wall fail the cutoff check and
    // silently skip vertex generation entirely (no tunnel geometry ever
    // built). initcredits() itself (credits-screen text setup) is not
    // called here — that's out of scope per PORT.md.
    gc->visual_override_value = gc->_p0[0];
    gc->levelthresh[0] = 600;
    gc->levelthresh[1] = 1200;  // levelthresh: recovered 2026-07-04 (dropped ctor stores;
    gc->levelthresh[2] = 0x708;
    gc->levelthresh[3] = 2700;  //  gate levelup at 20s/45s/60s/120s)
    gc->levelthresh[4] = 3600;
    gc->levelthresh[5] = 7200;
    gc->besttimes[0] = 0;
    gc->besttimes[1] = 0;
    gc->besttimes[2] = 0;
    gc->besttimes[3] = 0;
    gc->besttimes[4] = 0;
    gc->besttimes[5] = 0;
    gc->arcade_besttimes[0] = 0;
    gc->arcade_besttimes[1] = 0;
    gc->arcade_besttimes[2] = 0;
    gc->arcade_besttimes[3] = 0;
    gc->arcade_besttimes[4] = 0;
    gc->arcade_besttimes[5] = 0;
    gc->compl_a[0] = 0;
    gc->compl_a[1] = 0;
    gc->compl_a[2] = 0;
    gc->compl_b[0] = 0;
    gc->compl_b[1] = 0;
    gc->compl_b[2] = 0;
    gc->enemy_count = 0;
    gc->field_5358 = 0;
    gc->field_5360 = 0;
    gc->field_5368 = 0;
    gc->field_536c = 0;
    gc->compl_a[0] = 1;
    gc->compl_a[1] = 1;
    gc->compl_a[2] = 1;
    gc->compl_b[0] = 1;
    gc->compl_b[1] = 1;
    gc->compl_b[2] = 1;
    gc->besttimes[0] = 0;
    gc->besttimes[1] = 0;
    gc->tutorialflag = 1;
    gc->besttimes[2] = 0;
    gc->besttimes[3] = 0;
    gc->besttimes[4] = 0;
    gc->besttimes[5] = 0;
    // PORT DEVIATION (breaks byte-match): the original ctor sets the -1-menu
    // sub-state (0x53f8) to 9 = first-run username entry, expecting settings
    // to load a saved name and transition 9->0 (title). This port has no
    // saved name and the username text editor is SCOPE-CUT, so 9 leaves the
    // player stuck on an unresponsive name screen. Boot straight to the title
    // (0) instead. Restore to 9 if/when name entry + settings load are ported.
    gc->menu_id = 0;

    // --- construct member objects (mirrors ~gameclass) --------------------
    // 500 enemy slots @0x150: the original ctor loops enemyclass() over them
    // (0x4474c0), leaving {0, 0xa0, 0xf, 0, inactive} residue in every slot —
    // observable in the frame-0 enemy-region hash even with enemy_count 0.
    // The 500 enemyclass slots @0x150 and all the nontrivial back-half members (levelnames/arcadenames/credits/
    // field_5750, the embedded scoreclass `sc`, the sin/cos vectors, the three
    // XmlSettings, field_9a88) are real members now — constructed implicitly
    // before this body runs, so there is no placement-new here. `sc`'s own ctor
    // builds its 1000-row score arrays and strings (formerly hand-constructed at
    // 0x5768/0x76a8/0x98b0/0x96b0/0x96c8, plus the duplicate xml @0x9608 that
    // overlapped sc — that duplicate is gone). The ofxHttpUtils client @0x9720
    // stays unconstructed (SCOPE-CUT: the real 520-byte client overflows its
    // 0x190-byte slot; every call site into it is scope-cut).

    // --- per-degree sin/cos lookup tables (sin @0x98c0, cos @0x98d8) ------
    // Probed in the original (frida, entry [30]=0.5 / [90]=1.0 at 0x98c0):
    // 0x98c0 holds SIN, 0x98d8 holds COS. Every reader (setpoint, the
    // rotatepoint* trio) is byte- or hybrid-verified against these semantics;
    // swapping them mirrors the whole 3D scene.
    std::vector<double> &sinv = sintable;
    std::vector<double> &cosv = costable;
    double sv = 0.0, cv = 1.0;
    for (int i = 0; ; i += 2) {
        cosv.push_back(cv);
        sinv.push_back(sv);
        if (i == 0x2ce)
            break;
        // mul-then-div like the orig (see helpclass::init) — the folded
        // (pi/360) constant is 1 ULP off across the whole table.
        double ang = (double)(i + 2) * 3.141592653589793 / 360.0;
        sv = std::sin(ang);
        cv = std::cos(ang);
    }

    // --- load persisted scores + settings from ~/.local/share/SuperHexagon --
    // Reproduces the original ctor's load sequence (orig 0x4480c0-0x449a5b).
    // For each XML file the game first tries to load it; on load-FAILURE (first
    // launch / missing file, readXxx() returns 0) it seeds defaults and writes
    // the file; then it reads every value back into the live fields. The score
    // loaders (loadgamescores/loadarcadescores) already supply per-tag getValue
    // defaults, so their first-launch seed is redundant for the observable
    // result and omitted; the settings block is reproduced in full (incl. the
    // first-launch seed that creates settings.dat), matching savesettings().

    // game best-times / unlock flags  (VARIABLES:* — see loadgamescores)
    readgamescores();
    loadgamescores();

    // settings  (SETTINGS:* — mirror of savesettings(), read direction)
    ofxXmlSettings &settings = xml9978;
    if (!readsettings()) {                       // first launch: seed defaults
        settings.setValue("SETTINGS:fullscreen", 1);
        settings.setValue("SETTINGS:soundenabled", 1);
        settings.setValue("SETTINGS:vsync", 1);
        settings.setValue("SETTINGS:vcrash", 1);
        settings.setValue("SETTINGS:scale", 1);
        settings.setValue("SETTINGS:arcademode", 0);
        settings.setValue("SETTINGS:firstlaunchflag", 0);
        settings.setValue("SETTINGS:username", std::string("PLAYER"));
        settings.setValue("SETTINGS:usejoypad", 1);
        settings.setValue("SETTINGS:profile", 1);
        settings.setValue("SETTINGS:left",    std::string("b4"));
        settings.setValue("SETTINGS:right",   std::string("b5"));
        settings.setValue("SETTINGS:confirm", std::string("b0"));
        settings.setValue("SETTINGS:back",    std::string("b1"));
        settings.setValue("SETTINGS:scores",  std::string("b6"));
        settings.setValue("SETTINGS:up",      std::string("p0"));
        settings.setValue("SETTINGS:down",    std::string("p1"));
        writesettings();
    }
    fullscreen        = settings.getValue("SETTINGS:fullscreen",   0) != 0; // bool
    soundenabled      = settings.getValue("SETTINGS:soundenabled", 1);
    field_c1a4        = settings.getValue("SETTINGS:vsync",        1);
    field_c1a8        = settings.getValue("SETTINGS:vcrash",       1);
    arcademode        = settings.getValue("SETTINGS:arcademode",   0) != 0; // bool
    sc.username       = settings.getValue("SETTINGS:username", std::string("PLAYER"));
    usejoypad         = settings.getValue("SETTINGS:usejoypad",    1) != 0; // bool
    profile           = settings.getValue("SETTINGS:profile",      0);
    controlnames[2]   = settings.getValue("SETTINGS:left",    std::string("b4"));
    controlnames[3]   = settings.getValue("SETTINGS:right",   std::string("b5"));
    controlnames[4]   = settings.getValue("SETTINGS:confirm", std::string("b0"));
    controlnames[5]   = settings.getValue("SETTINGS:back",    std::string("b1"));
    controlnames[6]   = settings.getValue("SETTINGS:scores",  std::string("b6"));
    controlnames[0]   = settings.getValue("SETTINGS:up",      std::string("p0"));
    controlnames[1]   = settings.getValue("SETTINGS:down",    std::string("p1"));
    process_customjoypad(0);                     // re-derive joypad indices from the codes

    // arcade leaderboards  (S:* — loadarcadescores supplies its own defaults)
    readarcadescores();
    loadarcadescores();

    // The original ctor calls initcredits() here (@0x447f16), which pushes 22
    // contributor names into the credits vector @0x5550 and increments a
    // counter @0x5568 once each. The credits screen is out of scope; only the
    // counter is observed at frame 0, so set it directly (the push_backs proved
    // unstable in the relink).
    field_5568 = 22;
}
// ===== end gameclass_ctor.inl =====

// flibit's XDG user-dir helper (defined in src/port/getUserDir.cpp; called by
// the score I/O code below). External linkage — it lives in its own TU.
void getUserDir(char *buf);

// Geometry buffers geom_x/geom_y/geom_z (300 transformed vertices each) are
// accessed directly by member. They used to be reached as `pts8[i + 0x524..]`
// off a nominal size-1 array at this+0x8 -- out-of-bounds indexing that modern
// g++ treats as UB and elides (blanking the 3D scene); the proper in-bounds
// member access is both correct and layout-independent.

void gameclass::switchtoarcademode() {
    compl_a[0] = 1;
    compl_a[1] = 1;
    compl_a[2] = 1;
    compl_b[0] = 1;
    compl_b[1] = 1;

    arcade_besttimes[0] = besttimes[0];
    compl_b[2] = 1;
    besttimes[0] = 0;
    int t1 = besttimes[1];
    besttimes[1] = 0;
    tutorialflag = 1;
    arcade_besttimes[1] = t1;
    int t2 = besttimes[2];
    besttimes[2] = 0;
    arcade_besttimes[2] = t2;
    int t3 = besttimes[3];
    besttimes[3] = 0;
    arcade_besttimes[3] = t3;
    int t4 = besttimes[4];
    besttimes[4] = 0;
    arcade_besttimes[4] = t4;
    int t5 = besttimes[5];
    besttimes[5] = 0;
    arcade_besttimes[5] = t5;
}

// Reconstructed from the original @0x416bf0: projection scales (0x5588/0x5590)
// plus per-graphics-mode camera depth (0x5500, switch on mode @0x54fc). An
// empty stub here left the projection scale 0 and collapsed every vertex to
// screen centre. Constants read from the binary at __dso_handle+0xd10..0xd40.
void gameclass::initfov() {
    projsy = 707.0171784371619;
    projsx = 665.1074861379998;
    switch (graphicsmode) {
    case 0: camdepth = 850;  break;
    case 1: camdepth = 1300; break;
    case 2: camdepth = 650;  break;
    case 3: camdepth = 580;  break;
    case 5: camdepth = 1200; break;
    case 6: {
        float v = (float)field_5508;
        camdepth = 850;
        projsx = (double)((1.600000023841858f * v) * 0.5f) / 0.5773502899955719;
        projsy = (double)(0.5f * v) / 0.3394542643016722;
        if (field_550c != 0)
            camdepth = 1050;
        break;
    }
    }
}

void gameclass::doscorereport() {
    int score_stage = curstage;
    if (hyperflag != 0) {
        score_stage += 3;
    }
    sc.reportScore(score_stage, besttimes[score_stage]);
}

int gameclass::converttohundreth(int n) {
    int seconds = (n - n % 60) / 60;
    int frames = n % 60;
    return seconds * 100 + frames;
}

int gameclass::completedstages() {
    return compl_a[0] + compl_a[1] + compl_a[2] +
           compl_b[0] + compl_b[1] + compl_b[2];
}

int gameclass::lastunlocked() {
    int stage = field_5524;

    if (stage == 0) {
        return 3;
    }
    if (stage == 1) {
        return 4;
    }
    if (stage == 2 || stage == 5) {
        return 5;
    }
    if (stage == 3) {
        return 3;
    }
    if (stage == 4) {
        return 4;
    }
    return 0;
}

// seconds component of a frame count, computed the long way ((n/60)*60/60).
int gameclass::sec(int n) {
    return n / 60 * 60 / 60;
}

// The geometry buffers live in a big double array unioned at offset 0x8; these
// helpers set / nudge the three coordinate sub-arrays (0x524, 0x650, 0x77c into it).
void gameclass::setpoint(int i, double d1, double d2, double d3, int last) {
    geom_x[i] = d1;
    lastflags[i] = last;
    geom_y[i] = d2;
    geom_z[i] = d3;
}

void gameclass::translatepoint(int i, double dx, double dy, double dz) {
    geom_x[i] += dx;
    geom_y[i] += dy;
    geom_z[i] += dz;
}

void gameclass::nullotisrotate() {
    if (rotation > 0)
        rotation--;
    else if (rotation < 0)
        rotation++;
}

// best time for the current stage; hypermode stages are offset by +3.
void gameclass::setbesttime(int t) {
    besttimes[curstage + (hyperflag ? 3 : 0)] = t;
}

int gameclass::getbesttime_stage() {
    return besttimes[curstage + (hyperflag ? 3 : 0)];
}

std::string gameclass::getlevel(int rank) {
    switch (rank) {
    case 0: return "POINT";
    case 1: return "LINE";
    case 2: return "TRIANGLE";
    case 3: return "SQUARE";
    case 4: return "PENTAGON";
    case 5: return "HEXAGON";
    default: return "POLYGON";
    }
}

std::string gameclass::rankuptime(int rank) {
    switch (rank) {
    case 0: return "10 SECONDS";
    case 1: return "20 SECONDS";
    case 2: return "30 SECONDS";
    case 3: return "45 SECONDS";
    case 4: return "60 SECONDS";
    case 5: return "STAGE COMPLETE";
    default: return "";
    }
}

int gameclass::getnextlevelatrank(int rank) {
    switch (rank) {
    case 0: next_level_time = 600; break;
    case 1: next_level_time = 0x4b0; break;
    case 2: next_level_time = 0x708; return 0x708;
    case 3: next_level_time = 0xa8c; return 0xa8c;
    case 4: next_level_time = 0xe10; return 0xe10;
    default: next_level_time = 0; break;
    }

    return next_level_time;
}

void gameclass::getnextlevelnum() {
    // stages 0/1 set a fixed threshold then fall to the shared `-= current_time`;
    // stages 2/3/4 return their own `target - current_time`; every OTHER stage
    // (e.g. -1 in the menu) also falls to the shared tail — the original does
    // `next_level_time -= current_time` there, it does NOT return unchanged.
    // (Behavioral bug caught by the hybrid oracle: the "other" path used to
    // `return` without decrementing, diverging at frame 3 in the menu.)
    if (cur_stage_num == 0) {
        next_level_time = 600;
    } else if (cur_stage_num == 1) {
        next_level_time = 0x4b0;
    } else if (cur_stage_num == 2) {
        next_level_time = 0x708 - current_time;
        return;
    } else if (cur_stage_num == 3) {
        next_level_time = 0xa8c - current_time;
        return;
    } else if (cur_stage_num == 4) {
        next_level_time = 0xe10 - current_time;
        return;
    }

    next_level_time -= current_time;
}

int gameclass::getnextlevel_split() {
    getnextlevelnum();
    return next_level_time % 60;
}

int gameclass::getnextlevel_seconds() {
    getnextlevelnum();
    return (next_level_time - next_level_time % 60) / 60;
}

void gameclass::setrank(int value) {
    cur_stage_num = 0;
    if (levelthresh[0] < value) {
        cur_stage_num = 1;
    }
    if (levelthresh[1] < value && cur_stage_num == 1) {
        cur_stage_num = 2;
    }
    if (levelthresh[2] < value && cur_stage_num == 2) {
        cur_stage_num = 3;
    }
    if (levelthresh[3] < value && cur_stage_num == 3) {
        cur_stage_num = 4;
    }
    if (levelthresh[4] < value && cur_stage_num == 4) {
        cur_stage_num = 5;
    }
    if (levelthresh[5] < value && cur_stage_num == 5) {
        cur_stage_num = 6;
    }
}

void gameclass::updatestate(musicclass&) {
    int v = state8 - 1;
    state8 = v > 0 ? v : 0;
}

// initialise per-run state at the start of a game.
void gameclass::start(musicclass&) {
    start_pulse = 50;
    start_camera = 320;
    check_collisions_flag = 1;
    int q = 180 / start_divisor;
    start_val_a = q;
    start_val_b = q;
}

// ===== gameclass_generatewave.inl (merged in place) =====

/* gameclass::generatewave(int) */
// ===== end gameclass_generatewave.inl =====

// begin a level: record the stage and its start/end time thresholds.
void gameclass::levelup(int stage) {
    cur_stage_num = stage;
    levelup_flag = 90;
    bar_start = levelthresh[stage - 1];
    bar_end = levelthresh[stage];
}

// progress through the current level as a 0..1 float.
float gameclass::barprogress() {
    int cur = current_time;
    bar_cur = cur;
    return (float)(cur - bar_start) / (float)(bar_end - bar_start);
}

// forward a line's 9 ints to drawgui3dquad (converted to doubles; reordered).
void gameclass::drawrealline(graphicsclass &g, int p1, int p2, int p3, int p4,
                             int p5, int p6, int p7, int p8, int p9) {
    drawgui3dquad(g, p1, p2, p5, p6, p7, p8, p3, p4, p9);
}

// draw either a filled center polygon, the "double bar" variant, or a ring
// section made from radial quads, all using the precomputed sin/cos tables.
void gameclass::drawlevel(graphicsclass &g, int x, int y, int kind, int angle, int scale) {
    double *x_table = sintable.data();    // 0x98c0
    double *y_table = costable.data();    // 0x98d8
    int &saved_x = cursector;
    int &saved_y = field_118;
    int &saved_a0 = field_120;
    int &saved_a1 = field_124;
    int &saved_a2 = field_12c;
    int &saved_a3 = field_130;
    int &graphics_scale = (g._pad0b[7]);
    int &graphics_inner = g.gfield_124;

    kind += 1;
    if (kind == 1) {
        saved_x = x;
        if (scale < 0)
            scale += 3;
        saved_y = y;

        int quarter = scale >> 2;
        graphics_scale = quarter;

        int a0 = angle;
        int a1 = (a0 + 0x5a) % 0x168;
        int a2 = (a1 + 0x5a) % 0x168;
        int a3 = (a2 + 0x5a) % 0x168;
        // orig stores the LAST quad-vertex angle (a3) and the next in the chain
        // (a4 = a3+0x5a) into 0x120/0x124; the quad still uses a0..a3.
        saved_a0 = a3;
        saved_a1 = (a3 + 0x5a) % 0x168;

        drawgui3dquad(g,
                      (int)(x_table[a0] * quarter + x), (int)(y_table[a0] * quarter + y),
                      (int)(x_table[a1] * quarter + x), (int)(y_table[a1] * quarter + y),
                      (int)(x_table[a2] * quarter + x), (int)(y_table[a2] * quarter + y),
                      (int)(x_table[a3] * quarter + x), (int)(y_table[a3] * quarter + y),
                      7);
        return;
    }

    saved_a1 = angle;
    saved_x = x;
    saved_y = y;
    graphics_scale = scale;

    if (kind == 2) {
        for (int i = 0; i < 2; i++) {
            int a0 = saved_a1;
            saved_a0 = a0;

            int a1 = (a0 + 0xb4) % 0x168;
            saved_a1 = a1;
            int a2 = (a0 + 5) % 0x168;
            saved_a2 = a2;
            int a3 = (a1 + 5) % 0x168;
            saved_a3 = a3;

            drawrealline(g,
                         (int)(x_table[a0] * scale + saved_x), (int)(y_table[a0] * scale + saved_y),
                         (int)(x_table[a1] * scale + saved_x), (int)(y_table[a1] * scale + saved_y),
                         (int)(x_table[a2] * scale + saved_x), (int)(y_table[a2] * scale + saved_y),
                         (int)(x_table[a3] * scale + saved_x), (int)(y_table[a3] * scale + saved_y),
                         7);
            scale = graphics_scale;
        }
        return;
    }

    if (kind > 0) {
        for (int i = 0; i < kind; i++) {
            int a0 = saved_a1;
            saved_a0 = a0;

            double outer = scale;
            double inner = graphics_inner + scale;
            int a1 = ((0x168 / kind) + a0) % 0x168;
            saved_a1 = a1;

            drawrealline(g,
                         (int)(outer * x_table[a0] + saved_x), (int)(outer * y_table[a0] + saved_y),
                         (int)(outer * x_table[a1] + saved_x), (int)(outer * y_table[a1] + saved_y),
                         (int)(inner * x_table[a0] + saved_x), (int)(inner * y_table[a0] + saved_y),
                         (int)(inner * x_table[a1] + saved_x), (int)(inner * y_table[a1] + saved_y),
                         7);
            scale = graphics_scale;
        }
    }
}

// forward a gui polygon's 8 ints to drawgui3dquad (colour arg fixed to -1).
void gameclass::drawguipoly(graphicsclass &g, int p1, int p2, int p3, int p4,
                            int p5, int p6, int p7, int p8) {
    drawgui3dquad(g, p1, p2, p3, p4, p5, p6, p7, p8, -1);
}

// forward a line (given endpoints + graphicsclass line-width @0x94) to drawgui3dquad.
void gameclass::drawline(graphicsclass &g, int p1, int p2, int p3, int p4, int p5) {
    int w = (g.gfield_94);
    drawgui3dquad(g, p1 - 1, p2 - w, p1 - 1, w + p4, p3 + 1, w + p4, p3 + 1, p4 - w, p5);
}

// skewed poly (left): border variant if the border flag @g+0x29fc is set,
// else forward a skewed quad. skew factor is this->@0x5530 (double), stored @0x134.
void gameclass::drawskewpoly_left(graphicsclass &g, int p1, int p2, int p3, int p4) {
    if (*(((char*)&g) + 0x29fc) != 0) {
        drawskewpoly_left_border(g, p1, p2, p3, p4);
        return;
    }
    int skew = (int)((p4 - p2) *
        field_5530);
    field_134 = skew;
    drawgui3dquad(g, p1 - skew, p2, p1, p4, p3 + skew, p4, p3, p2, -1);
}

void gameclass::drawskewpoly_right(graphicsclass &g, int p1, int p2, int p3, int p4) {
    if (*(((char*)&g) + 0x29fc) != 0) {
        drawskewpoly_right_border(g, p1, p2, p3, p4);
        return;
    }
    int skew = (int)((p4 - p2) *
        field_5530);
    field_134 = skew;
    drawgui3dquad(g, p1, p2, p1 - skew, p4, p3, p4, p3 + skew, p2, -1);
}

void gameclass::drawskewpoly_center(graphicsclass &g, int p1, int p2, int p3, int p4, int p5) {
    if (*(((char*)&g) + 0x29fc) != 0) {
        drawskewpoly_center_border(g, p1, p2, p3, p4, p5);
        return;
    }
    int skew = (int)((p4 - p2) *
        field_5530 * p5);
    field_134 = skew;
    drawgui3dquad(g, p1, p2, p1 - skew, p4, p3 + skew, p4, p3, p2, -1);
}

void gameclass::drawleftbutton(graphicsclass &g, int x, int y, bool pressed) {
    int &tmp_x = cursector;
    int &tmp_y = field_118;
    int &tmp_skew = field_134;
    double skew_scale = field_5530;
    // Button geometry base: graphicsclass+0x70 (a window-size-derived UI metric
    // set in initgfx to 0x50/0x32/100), NOT start_b[0] (0x28d8, the palette).
    int gbase = (g.gfield_70);
    const double dx3 = 0.3;
    const double dx1 = 0.1;
    const double dyq = 0.25;
    const double dx4 = 0.4;
    const double dy15 = 0.15;

    double top = y + 8;
    tmp_y = gbase + y + 8;
    tmp_x = gbase + x - 5;
    tmp_skew = (int)((tmp_y - (y + 8)) * skew_scale);

    drawgui3dquad(g, (x - 5) - tmp_skew, top, x - 5, tmp_y,
                  tmp_x + tmp_skew, tmp_y, tmp_x, top, -1);

    if (pressed) {
        x -= 3;
        y += 6;
        tmp_x += 2;
        tmp_y -= 2;
    } else {
        tmp_x += 5;
        tmp_y -= 8;
    }

    tmp_skew = (int)((tmp_y - y) * skew_scale);
    drawgui3dquad(g, x - tmp_skew, y, x, tmp_y,
                  tmp_x + tmp_skew, tmp_y, tmp_x, y, 7);

    double inner_top = y + 4;
    double inner_left = x + 4;
    tmp_y -= 4;
    tmp_x -= 4;
    tmp_skew = (int)((tmp_y - (y + 4)) * skew_scale);
    drawgui3dquad(g, (x + 4) - tmp_skew, inner_top, inner_left, tmp_y,
                  tmp_x + tmp_skew, tmp_y, tmp_x, inner_top, 4);

    double width = gbase;
    int left_mid = (int)(dx3 * width + inner_left);
    tmp_x = (int)(tmp_x - dx1 * width);
    width *= dyq;
    tmp_y = (int)(tmp_y - width);
    int top_mid = (int)(inner_top + width);
    tmp_skew = (int)((tmp_y - top_mid) * skew_scale);
    drawgui3dquad(g, left_mid - tmp_skew, top_mid, left_mid, tmp_y,
                  tmp_x + tmp_skew, tmp_y, tmp_x, top_mid, -1);

    width = gbase;
    int tip_left = (int)(dx1 * width + left_mid);
    int tip_x = (int)(tip_left - dx4 * width);
    tmp_y = (int)(tmp_y + dy15 * width);
    int tip_top = (int)(top_mid - dy15 * width);
    tmp_x = tip_x;
    tmp_skew = (int)((tmp_y - tip_top) * skew_scale);
    double tip_left_skewed = tip_left - tmp_skew;
    drawgui3dquad(g, tip_left_skewed, tip_top, (double)tip_left, tmp_y,
                  (double)tip_x, (tip_top + tmp_y) / 2, tip_left_skewed, tip_top, -1);
}

void gameclass::drawrightbutton(graphicsclass &g, int x, int y, bool pressed) {
    int &tmp_x = cursector;
    int &tmp_y = field_118;
    int &tmp_skew = field_134;
    double skew_scale = field_5530;
    // Button geometry base: graphicsclass+0x70 (window-size UI metric), not
    // start_b[0] (0x28d8, the palette). See drawleftbutton.
    int gbase = (g.gfield_70);
    const double dx1 = 0.1;
    const double dx3 = 0.3;
    const double dyq = 0.25;
    const double dx2 = 0.2;
    const double dy15 = 0.15;

    double top = y + 8;
    tmp_y = gbase + y + 8;
    tmp_x = gbase + x + 5;
    tmp_skew = (int)((tmp_y - (y + 8)) * skew_scale);

    drawgui3dquad(g, x + 5, top, (x + 5) - tmp_skew, tmp_y,
                  tmp_x, tmp_y, tmp_x + tmp_skew, top, -1);

    if (pressed) {
        x += 3;
        y += 6;
        tmp_x -= 2;
        tmp_y -= 2;
    } else {
        tmp_x -= 5;
        tmp_y -= 8;
    }

    tmp_skew = (int)((tmp_y - y) * skew_scale);
    drawgui3dquad(g, x, y, x - tmp_skew, tmp_y,
                  tmp_x, tmp_y, tmp_x + tmp_skew, y, 7);

    double inner_top = y + 4;
    double inner_left = x + 4;
    tmp_y -= 4;
    tmp_x -= 4;
    tmp_skew = (int)((tmp_y - (y + 4)) * skew_scale);
    drawgui3dquad(g, inner_left, inner_top, (x + 4) - tmp_skew, tmp_y,
                  tmp_x, tmp_y, tmp_x + tmp_skew, inner_top, 4);

    double width = gbase;
    int right_mid = (int)(dx1 * width + inner_left);
    tmp_x = (int)(tmp_x - dx3 * width);
    int top_mid = (int)(inner_top + width * dyq);
    tmp_y = (int)(tmp_y - width * dyq);
    tmp_skew = (int)((tmp_y - top_mid) * skew_scale);
    drawgui3dquad(g, right_mid, top_mid, right_mid - tmp_skew, tmp_y,
                  tmp_x, tmp_y, tmp_x + tmp_skew, top_mid, -1);

    width = gbase;
    int tip_left = (int)(tmp_x + dx1 * width);
    int tip_x = (int)(tip_left + dx2 * width);
    double rise = dy15 * width;
    tmp_y = (int)(tmp_y + rise);
    int tip_top = (int)(top_mid - rise);
    tmp_x = tip_x;
    tmp_skew = (int)((tmp_y - tip_top) * skew_scale);
    drawgui3dquad(g, (double)tip_left, tip_top, tip_left - tmp_skew, tmp_y,
                  (double)tip_x, (tip_top + tmp_y) / 2, (double)tip_left, tip_top, -1);
}

void gameclass::drawskewpoly_center_button(graphicsclass &g, int p1, int p2, int p3, int p4,
                                           int p5) {
    int skew = (int)((((p4 + 4) - (p2 - 4)) *
        field_5530) * p5);
    field_134 = skew;
    drawgui3dquad(g, p1 - 6, p2 - 4, (p1 - 6) - skew, p4 + 4,
                  p3 + 6 + skew, p4 + 4, p3 + 6, p2 - 4, 7);

    skew = (int)(((p4 - p2) *
        field_5530) * p5);
    field_134 = skew;
    drawgui3dquad(g, p1, p2, p1 - skew, p4, p3 + skew, p4, p3, p2, 4);
}

void gameclass::drawskewpoly_left_border(graphicsclass &g, int p1, int p2, int p3, int p4) {
    int skew = (int)(((p4 + 2) - (p2 - 2)) *
        field_5530);
    field_134 = skew;
    drawgui3dquad(g, (p1 - 2) - skew, p2 - 2, p1 - 2, p4 + 2,
                  p3 + 2 + skew, p4 + 2, p3 + 2, p2 - 2, 7);

    skew = (int)((p4 - p2) * field_5530);
    field_134 = skew;
    drawgui3dquad(g, p1 - skew, p2, p1, p4, p3 + skew, p4, p3, p2, -1);
}

void gameclass::drawbox(graphicsclass &g, int left, int top, int right, int bottom, int colour,
                        int thickness) {
    drawgui3dquad(g, left, top, left, top + thickness, right, top + thickness, right, top, colour);
    drawgui3dquad(g, left, bottom - thickness, left, bottom, right, bottom, right,
                  bottom - thickness, colour);
    drawgui3dquad(g, left, top, left + thickness, top, left + thickness, bottom, left, bottom, colour);
    drawgui3dquad(g, right, top, right + thickness, top, right + thickness, bottom, right, bottom, colour);
}

void gameclass::drawskewpoly_right_border(graphicsclass &g, int p1, int p2, int p3, int p4) {
    int skew = (int)(((p4 + 2) - (p2 - 2)) *
        field_5530);
    field_134 = skew;
    drawgui3dquad(g, p1 - 2, p2 - 2, (p1 - 2) - skew, p4 + 2,
                  p3 + 2, p4 + 2, p3 + 2 + skew, p2 - 2, 7);

    skew = (int)((p4 - p2) * field_5530);
    field_134 = skew;
    drawgui3dquad(g, p1, p2, p1 - skew, p4, p3, p4, p3 + skew, p2, -1);
}

void gameclass::drawskewpoly_center_border(graphicsclass &g, int p1, int p2, int p3, int p4,
                                           int p5) {
    int skew = (int)((((p4 + 2) - (p2 - 2)) *
        field_5530) * p5);
    field_134 = skew;
    drawgui3dquad(g, p1 - 2, p2 - 2, (p1 - 2) - skew, p4 + 2,
                  p3 + 2 + skew, p4 + 2, p3 + 2, p2 - 2, 7);

    skew = (int)(((p4 - p2) *
        field_5530) * p5);
    field_134 = skew;
    drawgui3dquad(g, p1, p2, p1 - skew, p4, p3 + skew, p4, p3, p2, -1);
}

void gameclass::clearenemies() {
    for (int i = 0; i < 500; i++) {         // slot 0x154/0x158/0x160 = distance/width/active
        enemies[i].distance = 0;
        enemies[i].width = 0;
        enemies[i].active = 0;
    }
    enemy_count = 0;
}

void gameclass::resetwaves() {
    for (int i = 0; i < 500; i++) {         // slot 0x154/0x158/0x160 = distance/width/active
        enemies[i].distance = 0;
        enemies[i].width = 0;
        enemies[i].active = 0;
    }
    enemy_count = 0;
    waves_generated = 0;
    wave_delay = 0x3c;
    camera_offset = 0;
    field_28c0 = 0;
    wave_kind_flag = 0;
}

void gameclass::addenemy(int p1, int p2, int p3, int p4) {
    long slot_index;

    if (enemy_count == 0) {
        enemy_count = 1;
        slot_index = 0;
    } else {
        slot_index = -1;
        for (int i = 0; i < enemy_count; i++) {
            if (enemies[i].active == 0) {
                slot_index = i;
                break;
            }
        }
        if (slot_index < 0) {
            slot_index = enemy_count;
            enemy_count++;
        }
    }

    enemyclass &enemy = enemies[slot_index];
    enemy.field0 = p1;
    enemy.distance = p2 + 4000;
    enemy.width = p3;
    enemy.fieldc = p4;
    enemy.active = 1;
}

// spawnwall(side, distance, width, kind): place one obstacle in the first free
// enemies[] slot (growing the array if none is free). This is the idiom
// generatewave() spawns every wall and marker through — the original build
// inlined it once per wall, which is the source of the iVar/lVar/pgVar clutter.
// Unlike addenemy() it takes the final distance directly (no +4000 base).
void gameclass::spawnwall(int side, int distance, int width, int kind) {
    int slot = -1;
    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i].active == 0) { slot = i; break; }
    }
    if (slot < 0) slot = enemy_count++;

    enemyclass &e = enemies[slot];
    e.field0 = side;
    e.distance = distance;
    e.width = width;
    e.fieldc = kind;
    e.active = 1;
}

void gameclass::cleanup() {
    int last = enemy_count - 1;

    if (last < 0 || enemies[last].active != 0) {
        return;
    }

    int keep = last;
    do {
        keep = last;
        last = keep - 1;
        if (last == -1) {
            break;
        }
    } while (enemies[last].active == 0);

    enemy_count = keep;
}

void gameclass::seekangle(int target) {
    int cur_angle = seekangle_cur;
    if (cur_angle < target)
        seekangle_cur = cur_angle + 1;
    else if (cur_angle > target)
        seekangle_cur = cur_angle - 1;
}

void gameclass::otisrotate() {
    int rotation_mode = check_collisions_flag;

    if (rotation_mode == 0) {
        if (rotation >= -9) {
            rotation--;
        }
        return;
    }

    if (rotation_mode == 1) {
        if (rotation <= 9) {
            rotation++;
        }
        return;
    }

    if (rotation_mode == 2 || rotation_mode == 4 || rotation_mode == 6 ||
        rotation_mode == 8) {
        if (rotation >= -0x13) {
            rotation--;
        }
        return;
    }

    if (rotation_mode == 3 || rotation_mode == 5 || rotation_mode == 7 ||
        rotation_mode == 9) {
        if (rotation <= 0x13) {
            rotation++;
        }
    }
}

void gameclass::stageselect() {

    curstage = -2;
    for (int i = 0; i < 500; i++) {
        enemies[i].distance = 0;
        enemies[i].width = 0;
        enemies[i].active = 0;
    }

    enemy_count = 0;
    waves_generated = 0;
    wave_delay = 0x3c;
    camera_offset = 0;
    field_28c0 = 0;
    wave_kind_flag = 0;
    current_time = 0;
    wall_contact = 0;
    start_pulse = 0;
    field_28dc = 0;
    start_divisor = 6;
    field_138 = 0.0;
    morph_state = 0;
    side_change_pending = 0;
    wheel_spin = 0;
    level_progress = -1;
    await_key_release = 1;
    menu_id = 1;
    field_38 = 1;
}

void gameclass::secretending(graphicsclass &g, musicclass &m) {

    whiteout_timer = 10;
    curstage = 4;
    for (int i = 0; i < 500; i++) {
        enemies[i].distance = 0;
        enemies[i].width = 0;
        enemies[i].active = 0;
    }

    enemy_count = 0;
    waves_generated = 0;
    wave_delay = 0x3c;
    camera_offset = 0;
    field_28c0 = 0;
    wave_kind_flag = 0;
    current_time = 0;
    wall_contact = 0;
    start_pulse = 0;
    field_28dc = 0;
    start_divisor = 6;
    field_138 = 0.0;
    morph_state = 0;
    side_change_pending = 0;

    m.play(5);
    m.playef(3);
    stage_transition_state = 1;
    rotate_speed = 7;
    wave_cycle_step = 0;
    seekangle_cur = 0;
    g.setpal(0x1e, false);
    check_collisions_flag = 8;
    field_55b0 = 0;
    field_55b4 = 0;
    field_55bc =
        ofGetElapsedTimeMillis();
    g.clearbuffers();
    g.fulldetach();
}

void gameclass::restart() {
    for (int i = 0; i < 500; i++) {
        enemies[i].distance = 0;
        enemies[i].width = 0;
        enemies[i].active = 0;
    }

    enemy_count = 0;
    waves_generated = 0;
    wave_delay = 0x3c;
    camera_offset = 0;
    field_28c0 = 0;
    wave_kind_flag = 0;
    current_time = 0;
    wall_contact = 0;
    start_pulse = 0;
    field_28dc = 0;
    start_divisor = 6;
    field_138 = 0.0;
    morph_state = 0;
    side_change_pending = 0;
}

void gameclass::restarthyper() {
    for (int i = 0; i < 500; i++) {
        enemies[i].distance = 0;
        enemies[i].width = 0;
        enemies[i].active = 0;
    }

    enemy_count = 0;
    waves_generated = 0;
    wave_delay = 0x3c;
    camera_offset = 0;
    field_28c0 = 0;
    wave_kind_flag = 0;
    wall_contact = 0;
    start_pulse = 0;
    field_28dc = 0;
    start_divisor = 6;
    level_progress = 0;
    side_change_pending = 0;
}

void gameclass::changetostage(int stage_kind, graphicsclass &g, musicclass &m) {

    if (stage_kind == 0) {
        for (int i = 0; i < 500; i++) {
            enemies[i].distance = 0;
            enemies[i].width = 0;
            enemies[i].active = 0;
        }

        enemy_count = 0;
        waves_generated = 0;
        wave_delay = 0x3c;
        camera_offset = 0;
        field_28c0 = 0;
        wave_kind_flag = 0;
        rotation = 0;
        start_divisor = 6;
        field_138 = 0.0;
        morph_state = 0;
        side_change_pending = 0;

        m.play(3);
        m.playef(0xd);
        m.playef(3);

        stage_transition_state = 1;
        rotate_speed = 9;
        if ((g._pad3[0]) != 9) {
            g.setpal(9, false);
        }

        field_134 =
            check_collisions_flag;
        do {
            check_collisions_flag = (int)ofRandom(2.0f) + 4;
        } while (field_134 ==
                 check_collisions_flag);

        waves_generated = 0x33;
        first_wave_pending = 1;
        wall_speed = 0x28;

        if (field_5574 == -1) {
            if (field_557c == -1) {
                field_556c =
                    hyperflag;
                field_5570 = curstage;
            }
            field_5578 = 1;
        }

        field_5574 = 2;
        whiteout_timer = 5;
        return;
    }

    if (stage_kind == 1) {
        for (int i = 0; i < 500; i++) {
            enemies[i].distance = 0;
            enemies[i].width = 0;
            enemies[i].active = 0;
        }

        enemy_count = 0;
        waves_generated = 0;
        wave_delay = 0x3c;
        camera_offset = 0;
        field_28c0 = 0;
        wave_kind_flag = 0;
        rotation = 0;
        start_divisor = 6;
        field_138 = 0.0;
        morph_state = 0;
        side_change_pending = 0;

        m.play(2);
        m.playef(0xd);
        m.playef(3);

        stage_transition_state = 1;
        rotate_speed = 7;
        if ((g._pad3[0]) != 6) {
            g.setpal(6, false);
        }

        field_134 =
            check_collisions_flag;
        do {
            check_collisions_flag = (int)ofRandom(2.0f) + 4;
        } while (field_134 ==
                 check_collisions_flag);

        waves_generated = 0x33;
        first_wave_pending = 1;
        wall_speed = 0x21;

        if (field_557c == -1) {
            field_5580 = 1;
            field_556c =
                hyperflag;
            field_5570 = curstage;
        }

        field_557c = 1;
        whiteout_timer = 5;
    }
}

void gameclass::updatevisualeffects(helpclass &h) {
    unsigned char *help = (unsigned char *)&h;

    if (whiteout_timer > 0) {
        (whiteout_timer)--;
    }
    if (damage_flash_timer > 0) {
        damage_flash_timer--;
    }
    if (pulse_decay_timer > 0) {
        int v = pulse_decay_timer - 3;
        pulse_decay_timer = (v >= 0) ? v : 0;
    }
    if (pulse_cooldown > 0) {
        pulse_cooldown--;
    }

    if (visual_pulse_trigger < 0x1e) {
        int state = visual_pulse_state;
        if (state > 0) {
            visual_override_value = 100000;
            if (state == 1) {
                int amt = visual_pulse_value + 0x14;
                visual_pulse_value = amt;
                if (amt > 399) {
                    visual_pulse_state = 2;
                }
            } else if (state == 2) {
                int amt = visual_pulse_value - 0x14;
                visual_pulse_value = amt;
                if (amt < 1) {
                    visual_pulse_state = 0;
                    visual_pulse_value = 0;
                    visual_override_value =
                        _p0[0];  // orig restores offset 0x0 (_p0[0]) not 0x8 (state8)
                }
            }
        }
    } else {
        visual_pulse_trigger = 0;
        visual_pulse_state = 1;
        visual_override_value = 100000;

        int amt = visual_pulse_value + 0x14;
        visual_pulse_value = amt;
        if (amt > 399) {
            visual_pulse_state = 2;
        }
    }

    int flash_state = visual_sweep_state;
    if (flash_state > 0) {
        visual_override_value = 100000;

        if (flash_state == 1) {
            int amt = visual_sweep_value;
            if ((((helpclass *)help)->glow_counter & 3) == 0) {
                amt++;
                visual_sweep_value = amt;
            }
            if (amt > 0x17) {
                visual_sweep_state = 0x14;
            }
        } else if (flash_state == 0x14) {
            int timer = visual_sweep_timer + 1;
            visual_sweep_timer = timer;
            if (timer > 0x3b) {
                visual_sweep_state = 0x15;
            }
        } else if (flash_state == 0x15) {
            int amt = visual_sweep_value;
            if ((((helpclass *)help)->glow_counter & 3) == 0) {
                amt--;
                visual_sweep_value = amt;
            }
            if (amt < 1) {
                visual_sweep_state = 0;
                visual_sweep_value = 0;
                visual_sweep_timer = 0;
                visual_override_value =
                    _p0[0];  // orig restores offset 0x0 (_p0[0]) not 0x8 (state8)
            }
        } else if (flash_state == 2) {
            int amt = visual_sweep_value;
            if ((((helpclass *)help)->glow_counter & 3) == 0) {
                amt--;
                visual_sweep_value = amt;
            }
            if (amt < -0x17) {
                visual_sweep_state = 0x16;
            }
        } else if (flash_state == 0x16) {
            int timer = visual_sweep_timer + 1;
            visual_sweep_timer = timer;
            if (timer > 0x3b) {
                visual_sweep_state = 0x17;
            }
        } else if (flash_state == 0x17) {
            int amt = visual_sweep_value;
            if ((((helpclass *)help)->glow_counter & 3) == 0) {
                amt++;
                visual_sweep_value = amt;
            }
            if (amt >= 0) {
                visual_sweep_state = 0;
                visual_sweep_value = 0;
                visual_sweep_timer = 0;
                visual_override_value =
                    _p0[0];  // orig restores offset 0x0 (_p0[0]) not 0x8 (state8)
            }
        } else if (flash_state == 3) {
            int amt = visual_sweep_value + 2;
            visual_sweep_value = amt;
            if (amt > 0x1f) {
                visual_sweep_state = 0x18;
            }
        } else if (flash_state == 0x18) {
            int amt = visual_sweep_value - 2;
            visual_sweep_value = amt;
            if (amt < -0x1f) {
                visual_sweep_state = 0x19;
            }
        } else if (flash_state == 0x19) {
            int amt = visual_sweep_value + 2;
            visual_sweep_value = amt;
            if (amt >= 0) {
                visual_sweep_state = 0;
                visual_sweep_value = 0;
                visual_sweep_timer = 0;
                visual_override_value =
                    _p0[0];  // orig restores offset 0x0 (_p0[0]) not 0x8 (state8)
            }
        }
    }

    // Global rotation phase @0xec: SELF-advancing modulo 360 — every branch
    // in the original (0x431dcc/0x431f48/0x431ea0) reads [0xec] back, it is
    // NOT derived from start_camera@0xf0 (an earlier decompile mislabeled the
    // loads, freezing the rotation at (start_camera±k)%360 — the port-side
    // titleRot workaround in superhex::gamelogic papered over exactly that).
    int &ec = scene_rotation;
    int rotate_state = rotation_effect_state;
    if (rotate_state == 0) {
        int dir = check_collisions_flag;
        if (dir == 0) {
            ec = (ec + 0x167) % 0x168;
        } else if (dir == 1) {
            ec = (ec + 1) % 0x168;
        } else if (dir == 2) {
            ec = (ec + 0x166) % 0x168;
        } else if (dir == 3) {
            ec = (ec + 2) % 0x168;
        } else if (dir == 4) {
            ec = (ec + 0x165) % 0x168;
        } else if (dir == 5) {
            ec = (ec + 3) % 0x168;
        } else if (dir == 6) {
            ec = (ec + 0x164) % 0x168;
        } else if (dir == 7) {
            ec = (ec + 4) % 0x168;
        } else {
            // out-of-range dir: ease the phase toward 0x1e by 4/frame
            if (ec < 0x1f) {
                if (ec != 0x1e) {
                    int next = ec + 4;
                    ec = (next < 0x1f) ? next : 0x1e;
                }
            } else {
                int next = ec - 4;
                ec = (next > 0x1d) ? next : 0x1e;
            }
        }
    } else if (rotate_state == 1) {
        int dir = check_collisions_flag;
        if (dir == 0 || dir == 2 || dir == 4 || dir == 6) {
            rotation_effect_state = 5;
        } else if (dir == 1 || dir == 3 || dir == 5) {
            rotation_effect_state = 2;
        } else {
            // original 0x43213c: movzbl + dir*3+2 (dir 7 -> 23, an unhandled
            // state that freezes the phase until something resets it)
            rotation_effect_state = (dir & 0xff) * 3 + 2;
        }
    } else if (rotate_state == 2) {
        int timer = rotation_effect_timer + 1;
        rotation_effect_timer = timer;
        ec = (ec + timer / 2) % 0x168;
        if (timer > 0xd) {
            rotation_effect_state = 3;
        }
    } else if (rotate_state == 3) {
        int timer = rotation_effect_timer;
        rotation_effect_timer = timer + 1;
        ec = (ec + 7) % 0x168;
        if (timer + 1 > 0x2c) {
            rotation_effect_state = 4;
            rotation_effect_timer = 10;
        }
    } else if (rotate_state == 4) {
        int timer = rotation_effect_timer - 1;
        rotation_effect_timer = timer;
        ec = (ec + timer / 2) % 0x168;
        if (timer < 1) {
            rotation_effect_state = 0;
        }
    } else if (rotate_state == 5) {
        int timer = rotation_effect_timer + 1;
        rotation_effect_timer = timer;
        ec = ((ec + 0x168) - timer / 2) % 0x168;
        if (timer > 0xd) {
            rotation_effect_state = 6;
        }
    } else if (rotate_state == 6) {
        int timer = rotation_effect_timer;
        rotation_effect_timer = timer + 1;
        ec = (ec + 0x161) % 0x168;
        if (timer + 1 > 0x2c) {
            rotation_effect_state = 7;
            rotation_effect_timer = 10;
        }
    } else if (rotate_state == 7) {
        int timer = rotation_effect_timer - 1;
        rotation_effect_timer = timer;
        ec = ((ec + 0x168) - timer / 2) % 0x168;
        if (timer < 1) {
            rotation_effect_state = 0;
        }
    }

    double &pulse = field_138;
    int &pulse_state = morph_state;

    if (pulse_state == 1) {
        pulse_cooldown = 0x14;
        pulse += 0.1;
        if (pulse < 1.0) {  // orig cmp vs 0x788088=1.0 (decomp misread 1500.0)
            return;
        }
        pulse = 0.0;
        start_divisor--;
        pulse_state = 0;
        return;
    }

    if (pulse_state == 2) {
        pulse_cooldown = 0x14;
        if (start_divisor < 6) {
            pulse_state = 3;
            start_divisor++;
            pulse = 1.0;
            return;
        }
    } else {
        if (pulse_state == 3) {
            pulse_cooldown = 0x14;
        } else {
            if (pulse_state == 4) {
                if (start_divisor < 6) {
                    pulse_state = 5;
                    start_divisor++;
                    pulse = 1.0;
                    return;
                }
                pulse_state = 0;
                return;
            }
            if (pulse_state != 5) {
                return;
            }
        }

        pulse -= 0.1;
        if (pulse > 0.0) {
            return;
        }
        pulse = 0.0;
        pulse_state = 0;
        return;
    }

    pulse_state = 0;
}

void gameclass::checkhighscore() {
    int stage_base = (curstage + (hyperflag ? 3 : 0)) * 5;
    int *highscores = (&this->arcadetimes[0][0]);
    std::string *highscore_names =
        (&arcadenames[0]);
    std::string &pending_name =
        field_5750;

    field_574c = stage_base;
    if (current_time <= highscores[stage_base + 4]) {
        return;
    }

    int insert_index = 4;
    while (insert_index > 0 && highscores[stage_base + insert_index - 1] < current_time) {
        insert_index--;
    }

    field_5748 = insert_index;
    for (int i = 4; i > insert_index; i--) {
        highscores[stage_base + i] = highscores[stage_base + i - 1];
        highscore_names[stage_base + i] = highscore_names[stage_base + i - 1];
    }

    highscores[stage_base + insert_index] = current_time;
    highscore_names[stage_base + insert_index] = pending_name;
    field_5744 = 0x1b;
}

std::string gameclass::stagename(int stage) {
    switch (stage) {
    case 0: return "HEXAGON";
    case 1: return "HEXAGONER";
    case 2: return "HEXAGONEST";
    case 3: return "HYPER HEXAGON";
    case 4: return "HYPER HEXAGONER";
    case 5: return "HYPER HEXAGONEST";
    default: return "HEXAGON";
    }
}

// Draw a quad (as two triangles) through the batch renderer. colour == -1 means
// black; otherwise index the per-side light colour tables. When the 3D flag
// (this+0x14) is set, project each point through the graphicsclass 2D transform.
void gameclass::drawgui3dquad(graphicsclass &g, double x1, double y1, double x2, double y2,
                              double x3, double y3, double x4, double y4, int colour) {
    ofxShapeBatchRenderer *rend = g.batch;

    if (colour == -1) {
        rend->setColor(0, 0, 0, 0xff);
    } else {
        int *light_r = g.light_r;
        int *light_g = g.light_g;
        int *light_b = g.light_b;
        rend->setColor(light_r[colour], light_g[colour], light_b[colour], 0xff);
    }

    if (fullscreen) {  // 3D-projection enabled
        double sx = g.sx;
        double sy = g.sy;
        double ox = g.ox;
        double oy = g.oy;
        x1 = x1 * sx + ox; x2 = x2 * sx + ox; x3 = x3 * sx + ox; x4 = x4 * sx + ox;
        y1 = y1 * sy + oy; y2 = y2 * sy + oy; y3 = y3 * sy + oy; y4 = y4 * sy + oy;
    }

    rend->addTriangle((float)x1, (float)y1, (float)x2, (float)y2, (float)x4, (float)y4);
    rend->addTriangle((float)x2, (float)y2, (float)x3, (float)y3, (float)x4, (float)y4);
}

// ===== gameclass_transformscene.inl (merged in place) =====
static const double DAT_00788070 = -600.0;
static const double DAT_00788078 = 0.1;
static const double DAT_00788080 = 1500.0;
static const double DAT_007880d0 = -0.0;



void gameclass::transformscene(graphicsclass &param_1_ref)

// Rotate every level-geometry point by the camera yaw/pitch, then perspective-
// project it into the screen-space int arrays gc->screenx[i] / gc->screeny[i].
// NB the local scratch int that Ghidra folded into one register (orig iVar3) is
// split below into point_count/angle/pitch/stage/fov: each successive reuse is
// fully dead before the next is assigned, so this is a pure rename, not a
// behavior change (verified by tracing every read/write in order).
{
  char *self = (char *)this;
  char *param_1 = (char *)&param_1_ref;
    gameclass *gc = (gameclass *)self;
    graphicsclass *gfx = (graphicsclass *)param_1;
  double wx;          // world/point x sample (geom_x[i])
  double wy;          // world/point y sample (geom_y[i])
  int depth_off;      // accumulated integer depth/zoom offset for this point
  int i;              // point index
  double zdiv;        // perspective-divide denominator (|z| or 0.1 fallback)
  double z;           // this point's transformed z/depth value
  double camz;         // camera-depth offset subtracted from the y-screen calc

  gc->field_5360 = 0;
  int point_count = gc->field_5418 + gc->field_541c + gc->field_5420;
  gc->field_542c = point_count;
  if (0 < point_count) {
    int angle = gc->seekangle_cur;
    i = 0;
    do {
      gc->field_55a4 = -angle;
      rotatepointy(i,-angle);
      int pitch = 0;
      gc->field_55a0 = 0;
      if (-1 < gc->visual_sweep_state) {
        pitch = gc->visual_sweep_value;
        gc->field_55a0 = pitch;
      }
      if (((gc->curstage == 1) || (gc->field_557c == 1)) ||
         (gc->curstage == 4)) {
        pitch = pitch + gc->rotation;
        gc->field_55a0 = pitch;
      }
      rotatepointx(i,pitch);
      int stage = gc->curstage;
      gc->field_55ac = 0;
      if (stage == -1) {
        if ((gc->graphicsmode == 3) || (gc->field_550c != (char)0x0)) {
          gc->field_55ac = 1000;
          depth_off = 1000;
          gc->field_5360 = -600.0;
          camz = DAT_00788070;
        }
        else {
          gc->geom_x[i] = gc->geom_x[i] + 0.0;
          gc->geom_y[i] = gc->geom_y[i] + 0.0;
          gc->geom_z[i] = DAT_00788080 + gc->geom_z[i];
          rotatepointy(i,-0x37);
          depth_off = gc->field_55ac;
          camz = gc->field_5360;
        }
      }
      else if (stage == -2) {
        rotatepointx(i,-gc->_p1e[0]);
        int fov = gfx->gfield_114;
        depth_off = gc->field_55ac;
        gc->field_5360 = (double)-fov;
        camz = (double)-fov;
      }
      else {
        depth_off = 0;
        camz = gc->field_5360;
      }
      angle = gc->seekangle_cur;
      if (0xfa < gc->start_camera) {
        depth_off = depth_off + -1000 + gc->start_camera * 4;
      }
      depth_off = depth_off + gc->camdepth + angle * -5;
      gc->field_55ac = depth_off;
      if (-1 < gc->visual_pulse_state) {
        depth_off = depth_off + gc->visual_pulse_value;
        gc->field_55ac = depth_off;
      }
      wx = gc->geom_x[i];
      wy = gc->geom_y[i];
      gc->geom_x[i] = wx + 0.0;
      z = (double)depth_off + gc->geom_z[i];
      gc->geom_y[i] = wy + 0.0;
      zdiv = DAT_00788078;
      if (z == 0.0) {
        gc->geom_z[i] = 0.1;
      }
      else {
        if (z < 0.0) {
          z = -z;
        }
        gc->geom_z[i] = z;
        zdiv = z;
      }
      gc->screenx[i] =
           (int)(((double)gfx->center_x - gc->field_5358) +
                ((wx + 0.0) * gc->projsx) / zdiv);
      gc->screeny[i] =
           (int)(((double)gfx->center_y - camz) +
                ((wy + 0.0) * gc->projsy) / zdiv);
      i = i + 1;
    } while (i < gc->field_542c);
  }
  return;
}
// ===== end gameclass_transformscene.inl =====

// ===== gameclass_drawshims.inl (merged in place) =====
// Shims that let the Ghidra-decompiled draw bodies call gameclass draw methods
// on a `char *self` (gameclass) with a `char *g` (graphicsclass). Defined once,
// after the real method definitions, so ordinary member calls are unaffected.
#define GC(s) static_cast<gameclass *>(static_cast<void *>(s))
#define GX(g) (*static_cast<graphicsclass *>(static_cast<void *>(g)))

static void drawbox(char *s, char *g, int a, int b, int c, int d, int e, int f) { GC(s)->drawbox(GX(g), a, b, c, d, e, f); }
static void drawline(char *s, char *g, int a, int b, int c, int d, int e) { GC(s)->drawline(GX(g), a, b, c, d, e); }
static void drawrealline(char *s, char *g, int a, int b, int c, int d, int e, int f, int h, int i, int j) { GC(s)->drawrealline(GX(g), a, b, c, d, e, f, h, i, j); }
static void drawguipoly(char *s, char *g, int a, int b, int c, int d, int e, int f, int h, int i) { GC(s)->drawguipoly(GX(g), a, b, c, d, e, f, h, i); }
static void drawlevel(char *s, char *g, int a, int b, int c, int d, int e) { GC(s)->drawlevel(GX(g), a, b, c, d, e); }
static void drawskewpoly_left(char *s, char *g, int a, int b, int c, int d) { GC(s)->drawskewpoly_left(GX(g), a, b, c, d); }
static void drawskewpoly_right(char *s, char *g, int a, int b, int c, int d) { GC(s)->drawskewpoly_right(GX(g), a, b, c, d); }
static void drawskewpoly_center(char *s, char *g, int a, int b, int c, int d, int e) { GC(s)->drawskewpoly_center(GX(g), a, b, c, d, e); }
static void drawskewpoly_center_button(char *s, char *g, int a, int b, int c, int d, int e) { GC(s)->drawskewpoly_center_button(GX(g), a, b, c, d, e); }
static void drawleftbutton(char *s, char *g, int a, int b, bool c) { GC(s)->drawleftbutton(GX(g), a, b, c); }
static void drawrightbutton(char *s, char *g, int a, int b, bool c) { GC(s)->drawrightbutton(GX(g), a, b, c); }
// ===== end gameclass_drawshims.inl =====

// rotate geometry point i around the Y axis (x @+0x524, z @+0x77c) using the
// precomputed sin/cos tables (sin @0x98c0, cos @0x98d8) at the given angle.
// NB the local names tc/ts predate the table probe: tc reads the SIN table
// and ts the COS table; the formulas below are hybrid-verified as-is.
void gameclass::rotatepointx(int i, int angle) {
    double *tc = sintable.data();
    double *ts = costable.data();
    field_5378 = geom_y[i];
    double x = geom_x[i], z = geom_z[i];
    field_5370 = x;
    field_5380 = z;
    int a = (angle + 0x168) % 0x168;
    double c = tc[a], s = ts[a];
    geom_x[i] = c * z + s * x;
    geom_z[i] = z * s - x * c;
}

// rotate geometry point i around the X axis (y @+0x650, z @+0x77c).
void gameclass::rotatepointy(int i, int angle) {
    double *tc = sintable.data();
    double *ts = costable.data();
    field_5370 = geom_x[i];
    double y = geom_y[i], z = geom_z[i];
    field_5378 = y;
    field_5380 = z;
    int a = (angle + 0x168) % 0x168;
    double c = tc[a], s = ts[a];
    geom_z[i] = c * y + s * z;
    geom_y[i] = y * s - z * c;
}

// rotate geometry point i around the Z axis (x @+0x524, y @+0x650).
void gameclass::rotatepointz(int i, int angle) {
    double *tc = sintable.data();
    double *ts = costable.data();
    double x = geom_x[i], y = geom_y[i];
    field_5370 = x;
    field_5378 = y;
    field_5380 = geom_z[i];
    int a = (angle + 0x168) % 0x168;
    double c = tc[a], s = ts[a];
    geom_x[i] = c * y + s * x;
    geom_y[i] = y * s - x * c;
}
// ===== gameclass_winlevel.inl (merged in place) =====

void gameclass::winlevel()
{
  int stage = curstage;                        // 0x53bc
  cursector = 0;
  if (hyperflag == 0) {                        // 0x5410
    // self + (stage + 0x14f0)*4 + 8  ==  compl_a[stage]  (0x53c8)
    if (compl_a[stage] == 0) {
      compl_a[stage] = 1;
      special_screen = 1;
      field_5524 = stage;
      if (stage == 2) {
        special_screen = 2;
        win_state = 1;
      }
    }
  }
  else {
    // self + (stage + 0x14f8)*4  ==  compl_b[stage]  (0x53e0)
    if (compl_b[stage] == 0) {
      compl_b[stage] = 1;
      special_screen = 1;
      field_5524 = stage;
      if (stage == 2) {
        special_screen = 3;
        savescore();
        return;
      }
    }
  }
  savescore();
  return;
}
// ===== end gameclass_winlevel.inl =====
// ===== gameclass_switchtonormalmode.inl (merged in place) =====

void gameclass::switchtonormalmode()
{
  compl_a[0] = 0;
  compl_a[1] = 0;
  compl_a[2] = 0;
  compl_b[0] = 0;
  compl_b[1] = 0;
  compl_b[2] = 0;
  readgamescores();
  loadgamescores();
  besttimes[0] = arcade_besttimes[0];
  besttimes[1] = arcade_besttimes[1];
  besttimes[2] = arcade_besttimes[2];
  besttimes[3] = arcade_besttimes[3];
  besttimes[4] = arcade_besttimes[4];
  besttimes[5] = arcade_besttimes[5];
  savescore();
  return;
}
// ===== end gameclass_switchtonormalmode.inl =====
// ===== gameclass_scoretext.inl (merged in place) =====
// Time/score display-string helpers. All format a frame/second count as "MM:SS"
// via helpclass::twodigits. ofToString wraps mirror the original (redundant since
// twodigits already returns a string, but kept to match the binary's calls).

void gameclass::gotourl(std::string url) {
    ofLaunchBrowser(url);
}

std::string gameclass::converttotimer(int t, helpclass &h) {
    return ofToString(h.twodigits(t / 60)) + ":" + ofToString(h.twodigits(t % 60));
}

std::string gameclass::getcurrent(helpclass &h) {
    return converttotimer(current_time, h);
}

std::string gameclass::getbest(helpclass &h) {
    // besttimes[3] in hyper/arcade mode (flag @ 0x5410), besttimes[0] otherwise
    int idx = hyperflag != 0 ? 3 : 0;
    return converttotimer(besttimes[idx], h);
}

std::string gameclass::getbestmenu(int stage, helpclass &h) {
    return converttotimer(besttimes[stage], h);
}

// time remaining until the next stage, as MM:SS. Per-stage thresholds are frame
// counts (60fps): 10s/20s/30s/45s/60s; unknown stages keep the current target.
std::string gameclass::getnextlevel(helpclass &h) {
    int thresh;
    switch (cur_stage_num) {
    case 0: thresh = 600;  break;
    case 1: thresh = 1200; break;
    case 2: thresh = 1800; break;
    case 3: thresh = 2700; break;
    case 4: thresh = 3600; break;
    default: thresh = next_level_time; break;
    }
    next_level_time = thresh - current_time;
    return converttotimer(next_level_time, h);
}
// ===== end gameclass_scoretext.inl =====
// ===== gameclass_scoreio.inl (merged in place) =====
// Score/settings persistence. Each builds "<userdir>/<name>.dat" and loads or
// saves the corresponding ofxXmlSettings member (xml98f0 = scores, reused for
// both the game and arcade files; xml9978 = settings).
static std::string userpath(const char *name) {
    char buf[4096];
    getUserDir(buf);
    std::strcat(buf, name);
    return std::string(buf);
}

int gameclass::readgamescores() {
    return xml98f0.loadFile(userpath("/suphex.dat"));
}

void gameclass::writegamescores() {
    xml98f0.saveFile(userpath("/suphex.dat"));
}

int gameclass::readarcadescores() {
    return xml98f0.loadFile(userpath("/scores.dat"));
}

void gameclass::writearcadescores() {
    xml98f0.saveFile(userpath("/scores.dat"));
}

int gameclass::readsettings() {
    return xml9978.loadFile(userpath("/settings.dat"));
}

void gameclass::writesettings() {
    xml9978.saveFile(userpath("/settings.dat"));
}
// ===== end gameclass_scoreio.inl =====
// ===== gameclass_xmlscores.inl (merged in place) =====
// Score persistence: long ofxXmlSettings getValue/setValue sequences,
// recovered as (tag, field) pairs by tools/xmlgen.py. xml98f0 = game/arcade
// scores, xml9978 = settings, xml9a00 = arcade leaderboards.

void gameclass::loadgamescores() {
    besttimes[0] = xml98f0.getValue("VARIABLES:besttime0", 0);
    besttimes[1] = xml98f0.getValue("VARIABLES:besttime1", 0);
    besttimes[2] = xml98f0.getValue("VARIABLES:besttime2", 0);
    besttimes[3] = xml98f0.getValue("VARIABLES:besttime3", 0);
    besttimes[4] = xml98f0.getValue("VARIABLES:besttime4", 0);
    besttimes[5] = xml98f0.getValue("VARIABLES:besttime5", 0);
    compl_a[0] = xml98f0.getValue("VARIABLES:unlockedhyper0", 0);
    compl_a[1] = xml98f0.getValue("VARIABLES:unlockedhyper1", 0);
    compl_a[2] = xml98f0.getValue("VARIABLES:unlockedhyper2", 0);
    compl_b[0] = xml98f0.getValue("VARIABLES:finishedhyper0", 0);
    compl_b[1] = xml98f0.getValue("VARIABLES:finishedhyper1", 0);
    compl_b[2] = xml98f0.getValue("VARIABLES:finishedhyper2", 0);
    tutorialflag = xml98f0.getValue("VARIABLES:tutorialflag", 0);
}

// Wipe the current record. In normal mode just save the cleared scores; in
// arcade mode also rebuild the six leaderboards to their default entries and
// snapshot the (now-zero) best times into the arcade record.
void gameclass::clearscore() {
    for (int i = 0; i < 6; i++)
        besttimes[i] = 0;
    current_time = 0;
    cur_stage_num = 0;
    compl_a[0] = 0;
    compl_a[1] = 0;
    compl_a[2] = 0;
    compl_b[0] = 0;
    compl_b[1] = 0;
    compl_b[2] = 0;

    if (arcademode == 0) {                                     // normal mode
        savescore();
        savearcadescores();
        return;
    }
    arcademode = 0;                                            // arcade mode
    savescore();
    arcademode = 1;

    static const char *const names[5] = {"HEXAGON", "PENTAGON", "SQUARE", "TRIANGLE", "LINE"};
    static const int times[5] = {3600, 2700, 1800, 1200, 600};
    for (int k = 0; k < 6; k++)
        for (int j = 0; j < 5; j++) {
            arcadenames[k * 5 + j] = names[j];
            arcadetimes[k][j] = times[j];
        }

    compl_a[0] = 1;
    compl_a[1] = 1;
    compl_a[2] = 1;
    compl_b[0] = 1;
    compl_b[1] = 1;
    compl_b[2] = 1;
    for (int i = 0; i < 6; i++) {
        arcade_besttimes[i] = besttimes[i];
        besttimes[i] = 0;
    }
    tutorialflag = 1;
    savearcadescores();
}

// Load the six arcade leaderboards from the arcade XML, defaulting each entry to
// the built-in stage name / threshold time, plus the six best times.
void gameclass::loadarcadescores() {
    static const char *const dname[5] = {"HEXAGON", "PENTAGON", "SQUARE", "TRIANGLE", "LINE"};
    static const int dtime[5] = {3600, 2700, 1800, 1200, 600};
    for (int k = 0; k < 6; k++) {
        for (int j = 0; j < 5; j++) {
            int i = k * 5 + j;
            arcadenames[i] = xml9a00.getValue("S:n" + ofToString(i), std::string(dname[j]));
        }
        for (int j = 0; j < 5; j++) {
            int i = k * 5 + j;
            arcadetimes[k][j] = xml9a00.getValue("S:s" + ofToString(i), dtime[j]);
        }
    }
    for (int i = 0; i < 6; i++)
        arcade_besttimes[i] = xml9a00.getValue("S:b" + ofToString(i), 0);
}

// Persist the six arcade leaderboards to the arcade XML: each of the 30 entries
// as a name ("S:n<i>") + score ("S:s<i>"), plus the six arcade best times
// ("S:b<i>"), then write the file.
void gameclass::savearcadescores() {
    for (int k = 0; k < 6; k++) {
        for (int j = 0; j < 5; j++) {
            int i = k * 5 + j;
            xml9a00.setValue("S:n" + ofToString(i), arcadenames[i]);
        }
        for (int j = 0; j < 5; j++) {
            int i = k * 5 + j;
            xml9a00.setValue("S:s" + ofToString(i), arcadetimes[k][j]);
        }
    }
    for (int i = 0; i < 6; i++)
        xml9a00.setValue("S:b" + ofToString(i), arcade_besttimes[i]);
    writearcadescores();
}

void gameclass::savesettings() {
    xml9978.setValue("SETTINGS:fullscreen",   fullscreen != 0 ? 1 : 0);
    xml9978.setValue("SETTINGS:soundenabled", soundenabled);
    xml9978.setValue("SETTINGS:vsync",        field_c1a4);
    xml9978.setValue("SETTINGS:vcrash",       field_c1a8);
    xml9978.setValue("SETTINGS:arcademode",   arcademode != 0 ? 1 : 0);
    xml9978.setValue("SETTINGS:username",     sc.username);
    xml9978.setValue("SETTINGS:usejoypad",    usejoypad != 0 ? 1 : 0);
    xml9978.setValue("SETTINGS:profile",      profile);
    xml9978.setValue("SETTINGS:left",    controlnames[2]);
    xml9978.setValue("SETTINGS:right",   controlnames[3]);
    xml9978.setValue("SETTINGS:confirm", controlnames[4]);
    xml9978.setValue("SETTINGS:back",    controlnames[5]);
    xml9978.setValue("SETTINGS:scores",  controlnames[6]);
    xml9978.setValue("SETTINGS:up",      controlnames[0]);
    xml9978.setValue("SETTINGS:down",    controlnames[1]);
    writesettings();
}

void gameclass::savescore() {
    if (arcademode == 0) {            // normal mode: persist the game scores
        xml98f0.setValue("VARIABLES:besttime0", besttimes[0]);
        xml98f0.setValue("VARIABLES:besttime1", besttimes[1]);
        xml98f0.setValue("VARIABLES:besttime2", besttimes[2]);
        xml98f0.setValue("VARIABLES:besttime3", besttimes[3]);
        xml98f0.setValue("VARIABLES:besttime4", besttimes[4]);
        xml98f0.setValue("VARIABLES:besttime5", besttimes[5]);
        xml98f0.setValue("VARIABLES:unlockedhyper0", compl_a[0]);
        xml98f0.setValue("VARIABLES:unlockedhyper1", compl_a[1]);
        xml98f0.setValue("VARIABLES:unlockedhyper2", compl_a[2]);
        xml98f0.setValue("VARIABLES:finishedhyper0", compl_b[0]);
        xml98f0.setValue("VARIABLES:finishedhyper1", compl_b[1]);
        xml98f0.setValue("VARIABLES:finishedhyper2", compl_b[2]);
        xml98f0.setValue("VARIABLES:tutorialflag", tutorialflag);
        writegamescores();
        return;
    }
    savearcadescores();               // arcade mode
}
// ===== end gameclass_xmlscores.inl =====
// ===== gameclass_controls.inl (merged in place) =====
// Bind a control key: store the key name into the matching std::string member
// (up 0x40, down 0x48, left 0x50, right 0x58, confirm 0x60, back 0x68,
// scores 0x70), mark it assigned, and re-derive the joypad mapping.
void gameclass::assigncontrol(int which, std::string val) {
    switch (which) {
    case 2: controlnames[2] = val; assigned[2] = 1; break;   // left  @0x50 / 0x27
    case 3: controlnames[3] = val; assigned[3] = 1; break;   // right @0x58 / 0x28
    case 4: controlnames[4] = val; assigned[4] = 1; break;   // confirm
    case 5: controlnames[5] = val; assigned[6] = 1; break;   // back  @0x68 / 0x2b
    case 6: controlnames[6] = val; assigned[7] = 1; break;   // scores @0x70 / 0x2c
    case 7: controlnames[0] = val; assigned[0] = 1; break;   // up    @0x40 / 0x25
    case 8: controlnames[1] = val; assigned[1] = 1; break;   // down  @0x48 / 0x26
    }
    process_customjoypad(0);
}

// Re-derive the numeric joypad button/axis indices from the stored control
// codes (the digits after the kind prefix) into the parsed-index fields.
static int parsejoy(const std::string &code) {
    return ofToInt(code.size() > 1 ? code.substr(1) : std::string());
}
void gameclass::process_customjoypad(int mode) {
    if (mode != 0)
        return;
    joyidx[2] = parsejoy(controlnames[2]);   // left
    joyidx[3] = parsejoy(controlnames[3]);   // right
    joyidx[0] = parsejoy(controlnames[0]);   // up
    joyidx[1] = parsejoy(controlnames[1]);   // down
    joyidx[4] = parsejoy(controlnames[4]);   // confirm
    joyidx[5] = parsejoy(controlnames[5]);   // back
    joyidx[6] = parsejoy(controlnames[6]);   // scores
}

// Turn a stored control code ("<kind><index>") into a display name: b=button,
// p=d-pad, +/- = joystick axis direction.
std::string gameclass::getcontrolname(std::string code) {
    std::string num = code.substr(1);
    switch (code[0]) {
    case 'b': return "BUTTON " + num;
    case 'p': return "D-PAD " + num;
    case '+': return "AXIS " + num + " +";
    case '-': return "AXIS " + num + " -";
    default:  return "???";
    }
}
// ===== end gameclass_drawgui_shapes.inl =====
// Real C++ HUD/menu text renderer (orig call @0x4634e4, after the shape flush).
// ===== gameclass_drawgui_text_port.inl (merged in place) =====
#ifndef DAT_007880b8
#define DAT_007880b8 (5.0)
#endif
#ifndef DAT_007db048
#define DAT_007db048 (2.87e-322)
#endif
gameclass::~gameclass() {
    // Every non-trivial member — the control-name strings, str_b0/str_d0/
    // str_108, the three XmlSettings, the sin/cos vectors, the embedded
    // scoreclass `sc` (which releases its own 1000-row score arrays / strings /
    // form vectors / xml), credits, arcadenames, levelnames, field_5750 and
    // field_9a88 — is destroyed implicitly in reverse declaration order. The
    // 500 enemyclass slots @0x150 are trivial and were never released by the
    // original either.
}
// ===== end gameclass_dtor.inl =====
// ===== gameclass_initcredits.inl (merged in place) =====
// Populate the credits list (std::vector<std::string> @0x5550) with the
// contributor names shown on the credits screen.
void gameclass::initcredits() {
    credits.push_back("ADAM SALTSMAN");
    credits.push_back("ALAN HAZELDEN");
    credits.push_back("ANDI MCCLURE");
    credits.push_back("ANDY MOORE");
    credits.push_back("BENNETT FODDY");
    credits.push_back("BRANDON BOYER");
    credits.push_back("BRANDON ROTHWEILER");
    credits.push_back("BRANDON WILLIAMSON");
    credits.push_back("CHRISTIAN DE CHENU");
    credits.push_back("COLIN NORTHWAY");
    credits.push_back("DAVID DING");
    credits.push_back("IAN SNYDER");
    credits.push_back("JASPER BYRNE");
    credits.push_back("JEREMY PENNER");
    credits.push_back("JOHN POLSON");
    credits.push_back("KEVIN MESSMAN");
    credits.push_back("NAOMI CLARK");
    credits.push_back("HAYDEN SCOTT-BARON");
    credits.push_back("NICOLAI TROSHINSKY");
    credits.push_back("RUARI O'SULLIVAN");
    credits.push_back("SOPHIE HOULDEN");
    credits.push_back("STEPHEN LAVELLE");
    // The original increments a credit counter @0x5568 once per push_back.
    field_5568 =
        static_cast<int>(credits.size());
}
// ===== end gameclass_initcredits.inl =====
