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

    // --- scalar field defaults --------------------------------------------
    *(unsigned long *)(self + 0x5550) = 0;
    *(unsigned long *)(self + 0x5558) = 0;
    *(unsigned long *)(self + 0x5560) = 0;
    *(unsigned long *)(self + 0x98c0) = 0;
    *(unsigned long *)(self + 0x98c8) = 0;
    *(unsigned long *)(self + 0x98d0) = 0;
    *(unsigned long *)(self + 0x98d8) = 0;
    *(unsigned long *)(self + 0x98e0) = 0;
    *(unsigned long *)(self + 0x98e8) = 0;
    *(int *)(self + 0xc1a8) = 1;
    *(int *)(self + 0xc1ac) = 0;
    *(int *)(self + 0x0) = 0xdac;   // default max wall-render distance
    *(int *)(self + 0x4) = 1;       // recovered 2026-07-04: dropped ctor store
    *(int *)(self + 0x30) = 0;
    *(int *)(self + 0x38) = 0;
    *(int *)(self + 0x9c) = 0;
    *(int *)(self + 0xa0) = 0;
    *(int *)(self + 0x94) = 0;
    *(int *)(self + 0xec) = 0;
    *(int *)(self + 0xf0) = 0x28;
    *(int *)(self + 0xf4) = 0;
    *(int *)(self + 0xf8) = 0;
    *(int *)(self + 0xfc) = 6;
    *(int *)(self + 0x100) = 6;
    *(int *)(self + 0x110) = 0;
    *(unsigned long *)(self + 0x138) = 0;
    *(int *)(self + 0x140) = 0;
    *(int *)(self + 0x144) = 0;
    *(int *)(self + 0x148) = 0;
    *(int *)(self + 0x14c) = 0;
    *(int *)(self + 0x2874) = 0;
    *(int *)(self + 0x2878) = 0x19;
    *(int *)(self + 0x2884) = 0;
    *(int *)(self + 0x2888) = 0;
    *(int *)(self + 0x288c) = 0;
    *(int *)(self + 0x2890) = 7;
    *(int *)(self + 0x2894) = 0;
    *(int *)(self + 0x2898) = 0;
    *(int *)(self + 0x289c) = 0;
    *(int *)(self + 0x28c0) = 0;
    *(int *)(self + 0x28d0) = 0;
    *(int *)(self + 0x28d4) = 0;
    *(int *)(self + 0x28d8) = 0;
    *(int *)(self + 0x28dc) = 0;
    *(int *)(self + 0xbc) = 0;
    *(int *)(self + 0xc0) = 0;
    *(int *)(self + 0xc4) = 0;
    *(int *)(self + 0x114) = 0;
    *(int *)(self + 0x118) = 0;
    *(int *)(self + 0x120) = 0;
    *(int *)(self + 0x124) = 0;
    *(int *)(self + 0x128) = 0;
    *(int *)(self + 0x130) = 0;
    *(int *)(self + 0x134) = 0;
    *(int *)(self + 0x2864) = 0;
    *(int *)(self + 0x2868) = 0;
    *(int *)(self + 0x286c) = 0;
    *(int *)(self + 0x2870) = 0;
    *(int *)(self + 0x287c) = 0;
    *(int *)(self + 0x2880) = 0;
    *(int *)(self + 0x28b8) = 0;
    *(int *)(self + 0x28bc) = 0;
    *(int *)(self + 0x28c4) = 0;
    *(int *)(self + 0x28c8) = 0;
    *(int *)(self + 0x28cc) = 0;
    *(int *)(self + 0x28e4) = 0;
    *(unsigned long *)(self + 0x28e8) = 0;
    *(unsigned long *)(self + 0x28f0) = 0;
    *(unsigned long *)(self + 0x28f8) = 0;
    *(unsigned long *)(self + 0x2900) = 0;
    *(unsigned long *)(self + 0x2908) = 0;
    *(unsigned long *)(self + 0x2910) = 0;
    *(unsigned long *)(self + 0x2918) = 0;
    *(unsigned long *)(self + 0x2920) = 0;
    *(unsigned long *)(self + 0x5370) = 0;
    *(unsigned long *)(self + 0x5378) = 0;
    *(unsigned long *)(self + 0x5380) = 0;
    *(int *)(self + 0x5448) = 0;
    *(int *)(self + 0x544c) = 0;
    *(int *)(self + 0x5450) = 0;
    *(int *)(self + 0x55a0) = 0;
    *(int *)(self + 0x55a4) = 0;
    *(int *)(self + 0x55a8) = 0;
    *(int *)(self + 0x55ac) = 0;
    *(int *)(self + 0x5388) = 0;
    *(int *)(self + 0x5390) = 0;
    *(int *)(self + 0x5394) = 0;
    *(int *)(self + 0x5398) = 0;
    *(int *)(self + 0x539c) = 0;
    *(int *)(self + 0x53a0) = 0;
    *(int *)(self + 0x53a4) = 0;
    *(int *)(self + 0x53a8) = 0;
    *(int *)(self + 0x53ac) = 0;
    *(int *)(self + 0x53b0) = 0;
    *(int *)(self + 0x53b4) = 0;
    *(int *)(self + 0x53b8) = 0;
    *(int *)(self + 0x53bc) = -1;   // curstage: boot to title (-1); recovered 2026-07-04
    *(int *)(self + 0x53c0) = 0;
    *(int *)(self + 0x53c4) = 0;
    *(int *)(self + 0x53f8) = 0;
    *(int *)(self + 0x53fc) = 0;
    *(int *)(self + 0x5400) = 0;
    *(int *)(self + 0x5404) = 0;
    *(int *)(self + 0x5408) = 0;
    *(int *)(self + 0x540c) = 0;
    *(int *)(self + 0x5414) = 0;
    *(int *)(self + 0x5418) = 0;
    *(int *)(self + 0x541c) = 0;
    *(int *)(self + 0x5420) = 0;
    *(int *)(self + 0x5424) = 0;
    *(int *)(self + 0x5428) = 0;
    *(int *)(self + 0x542c) = 0;
    *(int *)(self + 0x5510) = 0;
    *(int *)(self + 0x5514) = 0;
    *(int *)(self + 0x5518) = 0;
    *(int *)(self + 0x5528) = 0;
    *(int *)(self + 0x551c) = 0;
    *(int *)(self + 0x5520) = 0;
    *(int *)(self + 0x5524) = 0;
    *(double *)(self + 0x5530) = 0.479425538604203;  // sin(0.5) skew scale
                                                     // (ctor store dropped in decomp)
    *(int *)(self + 0x5538) = 0;
    *(int *)(self + 0x5540) = 0;
    *(int *)(self + 0x5544) = 0;
    *(int *)(self + 0x5568) = 0;
    *(int *)(self + 0x5570) = 0;
    *(int *)(self + 0x5574) = -1;   // recovered 2026-07-04: dropped ctor store
    *(int *)(self + 0x5578) = 0;
    *(int *)(self + 0x557c) = -1;   // recovered 2026-07-04: dropped ctor store
    *(int *)(self + 0x5580) = 0;
    *(int *)(self + 0x559c) = 0;
    *(int *)(self + 0x55b0) = 0;
    *(int *)(self + 0x55b4) = 0;
    *(int *)(self + 0x55b8) = 0;
    *(int *)(self + 0x55bc) = 0;
    *(int *)(self + 0x5744) = 0;
    *(int *)(self + 0x5748) = -1;   // recovered 2026-07-04: dropped ctor store
    *(int *)(self + 0x574c) = 0;
    *(int *)(self + 0x5758) = 0;
    *(int *)(self + 0xe4) = 0;
    *(int *)(self + 0xc1b4) = 0;
    *(int *)(self + 0xc1b8) = 0;
    *(int *)(self + 0xe0) = 1;
    *(int *)(self + 0xa4) = 0;
    *(char *)(self + 0xa8) = 1;     // recovered 2026-07-04: dropped ctor store
    *(int *)(self + 0xac) = 0;
    *(char *)(self + 0xd8) = 1;     // recovered 2026-07-04: dropped ctor store
    *(int *)(self + 0xb8) = 0;
    *(int *)(self + 0xe4) = 0;
    // visual_override_value (compose3dframe's per-wall render-distance
    // cutoff) defaults to the same value set at offset 0 above; missing
    // this left it at 0, which made every wall fail the cutoff check and
    // silently skip vertex generation entirely (no tunnel geometry ever
    // built). initcredits() itself (credits-screen text setup) is not
    // called here — that's out of scope per PORT.md.
    *(int *)(self + 0x538c) = *(int *)(self + 0x0);
    *(int *)(self + 0x5430) = 600;
    *(int *)(self + 0x5434) = 1200;  // levelthresh: recovered 2026-07-04 (dropped ctor stores;
    *(int *)(self + 0x5438) = 0x708;
    *(int *)(self + 0x543c) = 2700;  //  gate levelup at 20s/45s/60s/120s)
    *(int *)(self + 0x5440) = 3600;
    *(int *)(self + 0x5444) = 7200;
    *(int *)(self + 0x28a0) = 0;
    *(int *)(self + 0x28a4) = 0;
    *(int *)(self + 0x28a8) = 0;
    *(int *)(self + 0x28ac) = 0;
    *(int *)(self + 0x28b0) = 0;
    *(int *)(self + 0x28b4) = 0;
    *(int *)(self + 0x5728) = 0;
    *(int *)(self + 0x572c) = 0;
    *(int *)(self + 0x5730) = 0;
    *(int *)(self + 0x5734) = 0;
    *(int *)(self + 0x5738) = 0;
    *(int *)(self + 0x573c) = 0;
    *(int *)(self + 0x53c8) = 0;
    *(int *)(self + 0x53cc) = 0;
    *(int *)(self + 0x53d0) = 0;
    *(int *)(self + 0x53e0) = 0;
    *(int *)(self + 0x53e4) = 0;
    *(int *)(self + 0x53e8) = 0;
    *(int *)(self + 0x2860) = 0;
    *(unsigned long *)(self + 0x5358) = 0;
    *(unsigned long *)(self + 0x5360) = 0;
    *(int *)(self + 0x5368) = 0;
    *(int *)(self + 0x536c) = 0;
    *(int *)(self + 0x53c8) = 1;
    *(int *)(self + 0x53cc) = 1;
    *(int *)(self + 0x53d0) = 1;
    *(int *)(self + 0x53e0) = 1;
    *(int *)(self + 0x53e4) = 1;
    *(int *)(self + 0x53e8) = 1;
    *(int *)(self + 0x28a0) = 0;
    *(int *)(self + 0x28a4) = 0;
    *(int *)(self + 0x5518) = 1;
    *(int *)(self + 0x28a8) = 0;
    *(int *)(self + 0x28ac) = 0;
    *(int *)(self + 0x28b0) = 0;
    *(int *)(self + 0x28b4) = 0;
    // PORT DEVIATION (breaks byte-match): the original ctor sets the -1-menu
    // sub-state (0x53f8) to 9 = first-run username entry, expecting settings
    // to load a saved name and transition 9->0 (title). This port has no
    // saved name and the username text editor is SCOPE-CUT, so 9 leaves the
    // player stuck on an unresponsive name screen. Boot straight to the title
    // (0) instead. Restore to 9 if/when name entry + settings load are ported.
    *(int *)(self + 0x53f8) = 0;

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

// Geometry-buffer access (the double array unioned at this+0x8, indexed
// dynamically: x @+0x524, y @+0x650, z @+0x77c in elements). Indexing the
// nominal size-1 `pts8[k]` array this far out of bounds is UB a modern host
// g++ acts on — it deletes/merges the x/y stores (setpoint lost both,
// translatepoint folded all three writes into z), which renders the 3D scene
// empty. Explicit offset arithmetic off `this` sidesteps the array bound.
#define PTS8(k) (*(double *)((char *)this + 0x8 + (long)(k) * 8))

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
    PTS8(i + 0x524L) = d1;
    lastflags[i] = last;
    PTS8(i + 0x650L) = d2;
    PTS8(i + 0x77cL) = d3;
}

void gameclass::translatepoint(int i, double dx, double dy, double dz) {
    PTS8(i + 0x524L) += dx;
    PTS8(i + 0x650L) += dy;
    PTS8(i + 0x77cL) += dz;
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

void gameclass::generatewave(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  enemyclass *pgVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  long lVar9;
  int iVar10;
  float fVar11;
  
  if (param_1 != 200) {
    if (200 < param_1) {
      if (param_1 == 0x193) {
        iVar2 = enemy_count;
        if (iVar2 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              if (enemies[(long)iVar1].active == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar2;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!((int)lVar9 != -1)) {
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            enemy_count = iVar1;
          }
        }
        enemies[lVar9].field0 = 0x14;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 1;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              if (enemies[(long)iVar2].active == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar1;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
          }
          if (!((int)lVar9 != -1)) {
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            enemy_count = iVar2;
          }
        }
        enemies[lVar9].field0 = 0;
        enemies[lVar9].distance = 0x12c0;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar2 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              if (enemies[(long)iVar1].active == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar2;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!((int)lVar9 != -1)) {
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            enemy_count = iVar1;
          }
        }
        enemies[lVar9].field0 = 1;
        enemies[lVar9].distance = 0x12c0;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              if (enemies[(long)iVar2].active == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar1;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
          }
          if (!((int)lVar9 != -1)) {
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            enemy_count = iVar2;
          }
        }
        enemies[lVar9].field0 = 2;
        enemies[lVar9].distance = 0x12c0;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar1 = iVar2;
        if (iVar2 == 0) {
          enemy_count = 1;
        }
        else {
          iVar1 = -1;
          iVar3 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar3;
              if (enemies[(long)iVar3].active == 0) {
                iVar4 = iVar2;
                iVar1 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar2);
          }
if (!(iVar1 != -1)) {
            iVar1 = iVar2;
            enemy_count = iVar1 + 1;
}
        }
        pgVar5 = &enemies[(long)iVar1];
        pgVar5->field0 = 4;
        pgVar5->distance = 0x12c0;
      }
      else {
        if (param_1 < 0x194) {
          if (param_1 == 0x12d) {
            fVar11 = (float)ofRandom(5.0f);
            iVar2 = (int)fVar11;
            wave_pattern_seed = iVar2;
            if (iVar2 == 0) {
              fVar11 = (float)ofRandom(4.0f);
              iVar1 = (int)fVar11;
              iVar2 = enemy_count;
              wave_pattern_seed = iVar1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar2].active == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar2 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar2;
                }
              }
              enemies[lVar9].field0 = iVar1;
              enemies[lVar9].distance = 0x1130;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar1 = (iVar1 + 2) % 4;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                iVar2 = iVar3;
              }
              else {
                iVar2 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar4;
                    if (enemies[(long)iVar4].active == 0) {
                      iVar7 = iVar3;
                      iVar2 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar3);
                }
                if (!(iVar2 != -1)) {
                  enemy_count = iVar3 + 1;
                  iVar2 = iVar3;
                }
              }
              pgVar5 = &enemies[(long)iVar2];
              pgVar5->field0 = iVar1;
              pgVar5->distance = 0x1130;
              pgVar5->width = 200;
              pgVar5->fieldc = 0;
              pgVar5->active = 1;
              wave_delay = 0x46;
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            if (iVar2 == 1) {
              fVar11 = (float)ofRandom(4.0f);
              iVar1 = (int)fVar11;
              iVar2 = enemy_count;
              wave_pattern_seed = iVar1;
              if (iVar2 == 0) {
                enemy_count = 1;
                iVar3 = 1;
                iVar4 = iVar2;
              }
              else {
                iVar4 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    iVar7 = iVar3;
                    if (enemies[(long)iVar3].active == 0) {
                      iVar7 = iVar2;
                      iVar4 = iVar3;
                    }
                    iVar3 = iVar7 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!(iVar4 != -1)) {
                  enemy_count = iVar2 + 1;
                  iVar3 = iVar2 + 1;
                  iVar4 = iVar2;
                }
              }
              enemies[(long)iVar4].field0 = iVar1 % 4;
              enemies[(long)iVar4].distance = 4000;
              enemies[(long)iVar4].width = 200;
              enemies[(long)iVar4].fieldc = 0;
              enemies[(long)iVar4].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                iVar2 = 1;
                iVar4 = iVar3;
              }
              else {
                iVar4 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar2;
                    if (enemies[(long)iVar2].active == 0) {
                      iVar7 = iVar3;
                      iVar4 = iVar2;
                    }
                    iVar2 = iVar7 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                }
                if (!(iVar4 != -1)) {
                  enemy_count = iVar3 + 1;
                  iVar2 = iVar3 + 1;
                  iVar4 = iVar3;
                }
              }
              enemies[(long)iVar4].field0 = (iVar1 + 2) % 4;
              enemies[(long)iVar4].distance = 0x11f8;
              enemies[(long)iVar4].width = 200;
              enemies[(long)iVar4].fieldc = 0;
              enemies[(long)iVar4].active = 1;
              if (iVar2 == 0) {
                enemy_count = 1;
                iVar3 = 1;
                iVar4 = iVar2;
              }
              else {
                iVar4 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    iVar7 = iVar3;
                    if (enemies[(long)iVar3].active == 0) {
                      iVar7 = iVar2;
                      iVar4 = iVar3;
                    }
                    iVar3 = iVar7 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!(iVar4 != -1)) {
                  enemy_count = iVar2 + 1;
                  iVar3 = iVar2 + 1;
                  iVar4 = iVar2;
                }
              }
              enemies[(long)iVar4].field0 = (iVar1 + 1) % 4;
              enemies[(long)iVar4].distance = 4000;
              enemies[(long)iVar4].width = 200;
              enemies[(long)iVar4].fieldc = 0;
              enemies[(long)iVar4].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                iVar2 = iVar3;
              }
              else {
                iVar2 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar4;
                    if (enemies[(long)iVar4].active == 0) {
                      iVar7 = iVar3;
                      iVar2 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar3);
                }
                if (!(iVar2 != -1)) {
                  enemy_count = iVar3 + 1;
                  iVar2 = iVar3;
                }
              }
              pgVar5 = &enemies[(long)iVar2];
              pgVar5->field0 = (iVar1 + 3) % 4;
              pgVar5->distance = 4000;
              pgVar5->width = 200;
              pgVar5->fieldc = 0;
              pgVar5->active = 1;
              wave_delay = 0x55;
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            if (iVar2 == 2) {
              fVar11 = (float)ofRandom(4.0f);
              iVar1 = (int)fVar11;
              iVar2 = enemy_count;
              wave_pattern_seed = iVar1;
              if (iVar2 == 0) {
                enemy_count = 1;
                iVar3 = 1;
                iVar4 = iVar2;
              }
              else {
                iVar4 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    iVar7 = iVar3;
                    if (enemies[(long)iVar3].active == 0) {
                      iVar7 = iVar2;
                      iVar4 = iVar3;
                    }
                    iVar3 = iVar7 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!(iVar4 != -1)) {
                  enemy_count = iVar2 + 1;
                  iVar3 = iVar2 + 1;
                  iVar4 = iVar2;
                }
              }
              enemies[(long)iVar4].field0 = iVar1 % 4;
              enemies[(long)iVar4].distance = 4000;
              enemies[(long)iVar4].width = 200;
              enemies[(long)iVar4].fieldc = 0;
              enemies[(long)iVar4].active = 1;
              iVar2 = (iVar1 + 1) % 4;
              if (iVar3 == 0) {
                enemy_count = 1;
                iVar4 = 1;
                iVar7 = iVar3;
              }
              else {
                iVar7 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar8 = iVar4;
                    if (enemies[(long)iVar4].active == 0) {
                      iVar8 = iVar3;
                      iVar7 = iVar4;
                    }
                    iVar4 = iVar8 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                }
                if (!(iVar7 != -1)) {
                  enemy_count = iVar3 + 1;
                  iVar4 = iVar3 + 1;
                  iVar7 = iVar3;
                }
              }
              enemies[(long)iVar7].field0 = iVar2;
              enemies[(long)iVar7].distance = 4000;
              enemies[(long)iVar7].width = 200;
              enemies[(long)iVar7].fieldc = 0;
              enemies[(long)iVar7].active = 1;
              iVar3 = (iVar1 + 2) % 4;
              if (iVar4 == 0) {
                enemy_count = 1;
                iVar7 = 1;
                iVar8 = iVar4;
              }
              else {
                iVar8 = -1;
                iVar7 = 0;
                if (0 < iVar4) {
                  do {
                    iVar10 = iVar7;
                    if (enemies[(long)iVar7].active == 0) {
                      iVar10 = iVar4;
                      iVar8 = iVar7;
                    }
                    iVar7 = iVar10 + 1;
                  } while (iVar7 < iVar4);
                  iVar7 = iVar4;
                }
                if (!(iVar8 != -1)) {
                  enemy_count = iVar4 + 1;
                  iVar7 = iVar4 + 1;
                  iVar8 = iVar4;
                }
              }
              enemies[(long)iVar8].field0 = iVar3;
              enemies[(long)iVar8].distance = 4000;
              enemies[(long)iVar8].width = 200;
              enemies[(long)iVar8].fieldc = 0;
              enemies[(long)iVar8].active = 1;
              if (iVar7 == 0) {
                enemy_count = 1;
                iVar4 = 1;
                iVar8 = iVar7;
              }
              else {
                iVar8 = -1;
                iVar4 = 0;
                if (0 < iVar7) {
                  do {
                    iVar10 = iVar4;
                    if (enemies[(long)iVar4].active == 0) {
                      iVar10 = iVar7;
                      iVar8 = iVar4;
                    }
                    iVar4 = iVar10 + 1;
                  } while (iVar4 < iVar7);
                  iVar4 = iVar7;
                }
                if (!(iVar8 != -1)) {
                  enemy_count = iVar7 + 1;
                  iVar4 = iVar7 + 1;
                  iVar8 = iVar7;
                }
              }
              enemies[(long)iVar8].field0 = iVar2;
              enemies[(long)iVar8].distance = 0x11f8;
              enemies[(long)iVar8].width = 200;
              enemies[(long)iVar8].fieldc = 0;
              enemies[(long)iVar8].active = 1;
              if (iVar4 == 0) {
                enemy_count = 1;
                iVar2 = 1;
                iVar7 = iVar4;
              }
              else {
                iVar7 = -1;
                iVar2 = 0;
                if (0 < iVar4) {
                  do {
                    iVar8 = iVar2;
                    if (enemies[(long)iVar2].active == 0) {
                      iVar8 = iVar4;
                      iVar7 = iVar2;
                    }
                    iVar2 = iVar8 + 1;
                  } while (iVar2 < iVar4);
                  iVar2 = iVar4;
                }
                if (!(iVar7 != -1)) {
                  enemy_count = iVar4 + 1;
                  iVar2 = iVar4 + 1;
                  iVar7 = iVar4;
                }
              }
              enemies[(long)iVar7].field0 = iVar3;
              enemies[(long)iVar7].distance = 0x11f8;
              enemies[(long)iVar7].width = 200;
              enemies[(long)iVar7].fieldc = 0;
              enemies[(long)iVar7].active = 1;
              if (iVar2 == 0) {
                enemy_count = 1;
                iVar3 = iVar2;
              }
              else {
                iVar3 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    iVar7 = iVar4;
                    if (enemies[(long)iVar4].active == 0) {
                      iVar7 = iVar2;
                      iVar3 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar2);
                }
                if (!(iVar3 != -1)) {
                  enemy_count = iVar2 + 1;
                  iVar3 = iVar2;
                }
              }
              pgVar5 = &enemies[(long)iVar3];
              pgVar5->field0 = (iVar1 + 3) % 4;
              pgVar5->distance = 0x11f8;
              pgVar5->width = 200;
              pgVar5->fieldc = 0;
              pgVar5->active = 1;
              wave_delay = 0x55;
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            if (iVar2 != 3) {
              if (iVar2 != 4) {
                wave_delay = (wave_delay * 0x14) / field_2878;
                return;
              }
              fVar11 = (float)ofRandom(4.0f);
              iVar3 = (int)fVar11;
              iVar2 = enemy_count;
              wave_pattern_seed = iVar3;
              iVar1 = iVar3 % 4;
              if (iVar2 == 0) {
                enemy_count = 1;
                iVar4 = 1;
                iVar7 = iVar2;
              }
              else {
                iVar7 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    iVar8 = iVar4;
                    if (enemies[(long)iVar4].active == 0) {
                      iVar8 = iVar2;
                      iVar7 = iVar4;
                    }
                    iVar4 = iVar8 + 1;
                  } while (iVar4 < iVar2);
                  iVar4 = iVar2;
                }
                if (!(iVar7 != -1)) {
                  enemy_count = iVar2 + 1;
                  iVar4 = iVar2 + 1;
                  iVar7 = iVar2;
                }
              }
              enemies[(long)iVar7].field0 = iVar1;
              enemies[(long)iVar7].distance = 4000;
              enemies[(long)iVar7].width = 200;
              enemies[(long)iVar7].fieldc = 0;
              enemies[(long)iVar7].active = 1;
              iVar2 = (iVar3 + 1) % 4;
              if (iVar4 == 0) {
                enemy_count = 1;
                iVar7 = 1;
                iVar8 = iVar4;
              }
              else {
                iVar8 = -1;
                iVar7 = 0;
                if (0 < iVar4) {
                  do {
                    iVar10 = iVar7;
                    if (enemies[(long)iVar7].active == 0) {
                      iVar10 = iVar4;
                      iVar8 = iVar7;
                    }
                    iVar7 = iVar10 + 1;
                  } while (iVar7 < iVar4);
                  iVar7 = iVar4;
                }
                if (!(iVar8 != -1)) {
                  enemy_count = iVar4 + 1;
                  iVar7 = iVar4 + 1;
                  iVar8 = iVar4;
                }
              }
              enemies[(long)iVar8].field0 = iVar2;
              enemies[(long)iVar8].distance = 4000;
              enemies[(long)iVar8].width = 200;
              enemies[(long)iVar8].fieldc = 0;
              enemies[(long)iVar8].active = 1;
              iVar4 = (iVar3 + 2) % 4;
              if (iVar7 == 0) {
                enemy_count = 1;
                iVar8 = 1;
                iVar10 = iVar7;
              }
              else {
                iVar10 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    iVar6 = iVar8;
                    if (enemies[(long)iVar8].active == 0) {
                      iVar6 = iVar7;
                      iVar10 = iVar8;
                    }
                    iVar8 = iVar6 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                }
                if (!(iVar10 != -1)) {
                  enemy_count = iVar7 + 1;
                  iVar8 = iVar7 + 1;
                  iVar10 = iVar7;
                }
              }
              enemies[(long)iVar10].field0 = iVar4;
              enemies[(long)iVar10].distance = 4000;
              enemies[(long)iVar10].width = 200;
              enemies[(long)iVar10].fieldc = 0;
              enemies[(long)iVar10].active = 1;
              if (iVar8 == 0) {
                enemy_count = 1;
                iVar7 = 1;
                iVar10 = iVar8;
              }
              else {
                iVar10 = -1;
                iVar7 = 0;
                if (0 < iVar8) {
                  do {
                    iVar6 = iVar7;
                    if (enemies[(long)iVar7].active == 0) {
                      iVar6 = iVar8;
                      iVar10 = iVar7;
                    }
                    iVar7 = iVar6 + 1;
                  } while (iVar7 < iVar8);
                  iVar7 = iVar8;
                }
                if (!(iVar10 != -1)) {
                  enemy_count = iVar8 + 1;
                  iVar7 = iVar8 + 1;
                  iVar10 = iVar8;
                }
              }
              enemies[(long)iVar10].field0 = iVar1;
              enemies[(long)iVar10].distance = 5000;
              enemies[(long)iVar10].width = 200;
              enemies[(long)iVar10].fieldc = 0;
              enemies[(long)iVar10].active = 1;
              if (iVar7 == 0) {
                enemy_count = 1;
                iVar8 = 1;
                iVar10 = iVar7;
              }
              else {
                iVar10 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    iVar6 = iVar8;
                    if (enemies[(long)iVar8].active == 0) {
                      iVar6 = iVar7;
                      iVar10 = iVar8;
                    }
                    iVar8 = iVar6 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                }
                if (!(iVar10 != -1)) {
                  enemy_count = iVar7 + 1;
                  iVar8 = iVar7 + 1;
                  iVar10 = iVar7;
                }
              }
              enemies[(long)iVar10].field0 = iVar4;
              enemies[(long)iVar10].distance = 5000;
              enemies[(long)iVar10].width = 200;
              enemies[(long)iVar10].fieldc = 0;
              enemies[(long)iVar10].active = 1;
              iVar3 = (iVar3 + 3) % 4;
              if (iVar8 == 0) {
                enemy_count = 1;
                iVar7 = 1;
                iVar10 = iVar8;
              }
              else {
                iVar10 = -1;
                iVar7 = 0;
                if (0 < iVar8) {
                  do {
                    iVar6 = iVar7;
                    if (enemies[(long)iVar7].active == 0) {
                      iVar6 = iVar8;
                      iVar10 = iVar7;
                    }
                    iVar7 = iVar6 + 1;
                  } while (iVar7 < iVar8);
                  iVar7 = iVar8;
                }
                if (!(iVar10 != -1)) {
                  enemy_count = iVar8 + 1;
                  iVar7 = iVar8 + 1;
                  iVar10 = iVar8;
                }
              }
              enemies[(long)iVar10].field0 = iVar3;
              enemies[(long)iVar10].distance = 5000;
              enemies[(long)iVar10].width = 200;
              enemies[(long)iVar10].fieldc = 0;
              enemies[(long)iVar10].active = 1;
              if (iVar7 == 0) {
                enemy_count = 1;
                iVar8 = 1;
                iVar10 = iVar7;
              }
              else {
                iVar10 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    iVar6 = iVar8;
                    if (enemies[(long)iVar8].active == 0) {
                      iVar6 = iVar7;
                      iVar10 = iVar8;
                    }
                    iVar8 = iVar6 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                }
                if (!(iVar10 != -1)) {
                  enemy_count = iVar7 + 1;
                  iVar8 = iVar7 + 1;
                  iVar10 = iVar7;
                }
              }
              enemies[(long)iVar10].field0 = iVar1;
              enemies[(long)iVar10].distance = 6000;
              enemies[(long)iVar10].width = 200;
              enemies[(long)iVar10].fieldc = 0;
              enemies[(long)iVar10].active = 1;
              if (iVar8 == 0) {
                enemy_count = 1;
                iVar7 = 1;
                iVar10 = iVar8;
              }
              else {
                iVar10 = -1;
                iVar7 = 0;
                if (0 < iVar8) {
                  do {
                    iVar6 = iVar7;
                    if (enemies[(long)iVar7].active == 0) {
                      iVar6 = iVar8;
                      iVar10 = iVar7;
                    }
                    iVar7 = iVar6 + 1;
                  } while (iVar7 < iVar8);
                  iVar7 = iVar8;
                }
                if (!(iVar10 != -1)) {
                  enemy_count = iVar8 + 1;
                  iVar7 = iVar8 + 1;
                  iVar10 = iVar8;
                }
              }
              enemies[(long)iVar10].field0 = iVar2;
              enemies[(long)iVar10].distance = 6000;
              enemies[(long)iVar10].width = 200;
              enemies[(long)iVar10].fieldc = 0;
              enemies[(long)iVar10].active = 1;
              if (iVar7 == 0) {
                enemy_count = 1;
                iVar8 = 1;
                iVar10 = iVar7;
              }
              else {
                iVar10 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    iVar6 = iVar8;
                    if (enemies[(long)iVar8].active == 0) {
                      iVar6 = iVar7;
                      iVar10 = iVar8;
                    }
                    iVar8 = iVar6 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                }
                if (!(iVar10 != -1)) {
                  enemy_count = iVar7 + 1;
                  iVar8 = iVar7 + 1;
                  iVar10 = iVar7;
                }
              }
              enemies[(long)iVar10].field0 = iVar4;
              enemies[(long)iVar10].distance = 6000;
              enemies[(long)iVar10].width = 200;
              enemies[(long)iVar10].fieldc = 0;
              enemies[(long)iVar10].active = 1;
              if (iVar8 == 0) {
                enemy_count = 1;
                iVar7 = 1;
                iVar10 = iVar8;
              }
              else {
                iVar10 = -1;
                iVar7 = 0;
                if (0 < iVar8) {
                  do {
                    iVar6 = iVar7;
                    if (enemies[(long)iVar7].active == 0) {
                      iVar6 = iVar8;
                      iVar10 = iVar7;
                    }
                    iVar7 = iVar6 + 1;
                  } while (iVar7 < iVar8);
                  iVar7 = iVar8;
                }
                if (!(iVar10 != -1)) {
                  enemy_count = iVar8 + 1;
                  iVar7 = iVar8 + 1;
                  iVar10 = iVar8;
                }
              }
              enemies[(long)iVar10].field0 = iVar1;
              enemies[(long)iVar10].distance = 7000;
              enemies[(long)iVar10].width = 200;
              enemies[(long)iVar10].fieldc = 0;
              enemies[(long)iVar10].active = 1;
              if (iVar7 == 0) {
                enemy_count = 1;
                iVar8 = 1;
                iVar10 = iVar7;
              }
              else {
                iVar10 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    iVar6 = iVar8;
                    if (enemies[(long)iVar8].active == 0) {
                      iVar6 = iVar7;
                      iVar10 = iVar8;
                    }
                    iVar8 = iVar6 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                }
                if (!(iVar10 != -1)) {
                  enemy_count = iVar7 + 1;
                  iVar8 = iVar7 + 1;
                  iVar10 = iVar7;
                }
              }
              enemies[(long)iVar10].field0 = iVar4;
              enemies[(long)iVar10].distance = 7000;
              enemies[(long)iVar10].width = 200;
              enemies[(long)iVar10].fieldc = 0;
              enemies[(long)iVar10].active = 1;
              if (iVar8 == 0) {
                enemy_count = 1;
                iVar7 = 1;
                iVar10 = iVar8;
              }
              else {
                iVar10 = -1;
                iVar7 = 0;
                if (0 < iVar8) {
                  do {
                    iVar6 = iVar7;
                    if (enemies[(long)iVar7].active == 0) {
                      iVar6 = iVar8;
                      iVar10 = iVar7;
                    }
                    iVar7 = iVar6 + 1;
                  } while (iVar7 < iVar8);
                  iVar7 = iVar8;
                }
                if (!(iVar10 != -1)) {
                  enemy_count = iVar8 + 1;
                  iVar7 = iVar8 + 1;
                  iVar10 = iVar8;
                }
              }
              enemies[(long)iVar10].field0 = iVar3;
              enemies[(long)iVar10].distance = 7000;
              enemies[(long)iVar10].width = 200;
              enemies[(long)iVar10].fieldc = 0;
              enemies[(long)iVar10].active = 1;
              if (iVar7 == 0) {
                enemy_count = 1;
                iVar3 = 1;
                iVar8 = iVar7;
              }
              else {
                iVar8 = -1;
                iVar3 = 0;
                if (0 < iVar7) {
                  do {
                    iVar10 = iVar3;
                    if (enemies[(long)iVar3].active == 0) {
                      iVar10 = iVar7;
                      iVar8 = iVar3;
                    }
                    iVar3 = iVar10 + 1;
                  } while (iVar3 < iVar7);
                  iVar3 = iVar7;
                }
                if (!(iVar8 != -1)) {
                  enemy_count = iVar7 + 1;
                  iVar3 = iVar7 + 1;
                  iVar8 = iVar7;
                }
              }
              enemies[(long)iVar8].field0 = iVar1;
              enemies[(long)iVar8].distance = 8000;
              enemies[(long)iVar8].width = 200;
              enemies[(long)iVar8].fieldc = 0;
              enemies[(long)iVar8].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                iVar1 = 1;
                iVar7 = iVar3;
              }
              else {
                iVar7 = -1;
                iVar1 = 0;
                if (0 < iVar3) {
                  do {
                    iVar8 = iVar1;
                    if (enemies[(long)iVar1].active == 0) {
                      iVar8 = iVar3;
                      iVar7 = iVar1;
                    }
                    iVar1 = iVar8 + 1;
                  } while (iVar1 < iVar3);
                  iVar1 = iVar3;
                }
                if (!(iVar7 != -1)) {
                  enemy_count = iVar3 + 1;
                  iVar1 = iVar3 + 1;
                  iVar7 = iVar3;
                }
              }
              enemies[(long)iVar7].field0 = iVar2;
              enemies[(long)iVar7].distance = 8000;
              enemies[(long)iVar7].width = 200;
              enemies[(long)iVar7].fieldc = 0;
              enemies[(long)iVar7].active = 1;
              if (iVar1 == 0) {
                enemy_count = 1;
                iVar2 = iVar1;
              }
              else {
                iVar2 = -1;
                iVar3 = 0;
                if (0 < iVar1) {
                  do {
                    iVar7 = iVar3;
                    if (enemies[(long)iVar3].active == 0) {
                      iVar7 = iVar1;
                      iVar2 = iVar3;
                    }
                    iVar3 = iVar7 + 1;
                  } while (iVar3 < iVar1);
                }
                if (!(iVar2 != -1)) {
                  enemy_count = iVar1 + 1;
                  iVar2 = iVar1;
                }
              }
              enemies[(long)iVar2].field0 = iVar4;
              enemies[(long)iVar2].distance = 8000;
              enemies[(long)iVar2].width = 200;
              enemies[(long)iVar2].fieldc = 0;
              enemies[(long)iVar2].active = 1;
              wave_delay = 0xfa;
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            fVar11 = (float)ofRandom(4.0f);
            iVar1 = (int)fVar11;
            iVar2 = enemy_count;
            wave_pattern_seed = iVar1;
            if (iVar2 == 0) {
              enemy_count = 1;
              iVar3 = 1;
              iVar4 = iVar2;
            }
            else {
              iVar4 = -1;
              iVar3 = 0;
              if (0 < iVar2) {
                do {
                  iVar7 = iVar3;
                  if (enemies[(long)iVar3].active == 0) {
                    iVar7 = iVar2;
                    iVar4 = iVar3;
                  }
                  iVar3 = iVar7 + 1;
                } while (iVar3 < iVar2);
                iVar3 = iVar2;
              }
              if (!(iVar4 != -1)) {
                enemy_count = iVar2 + 1;
                iVar3 = iVar2 + 1;
                iVar4 = iVar2;
              }
            }
            enemies[(long)iVar4].field0 = iVar1 % 4;
            enemies[(long)iVar4].distance = 4000;
            enemies[(long)iVar4].width = 200;
            enemies[(long)iVar4].fieldc = 0;
            enemies[(long)iVar4].active = 1;
            if (iVar3 == 0) {
              enemy_count = 1;
              iVar2 = 1;
              iVar4 = iVar3;
            }
            else {
              iVar4 = -1;
              iVar2 = 0;
              if (0 < iVar3) {
                do {
                  iVar7 = iVar2;
                  if (enemies[(long)iVar2].active == 0) {
                    iVar7 = iVar3;
                    iVar4 = iVar2;
                  }
                  iVar2 = iVar7 + 1;
                } while (iVar2 < iVar3);
                iVar2 = iVar3;
              }
              if (!(iVar4 != -1)) {
                enemy_count = iVar3 + 1;
                iVar2 = iVar3 + 1;
                iVar4 = iVar3;
              }
            }
            enemies[(long)iVar4].field0 = (iVar1 + 1) % 4;
            enemies[(long)iVar4].distance = 4000;
            enemies[(long)iVar4].width = 200;
            enemies[(long)iVar4].fieldc = 0;
            enemies[(long)iVar4].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              iVar3 = iVar2;
            }
            else {
              iVar3 = -1;
              iVar4 = 0;
              if (0 < iVar2) {
                do {
                  iVar7 = iVar4;
                  if (enemies[(long)iVar4].active == 0) {
                    iVar7 = iVar2;
                    iVar3 = iVar4;
                  }
                  iVar4 = iVar7 + 1;
                } while (iVar4 < iVar2);
              }
              if (!(iVar3 != -1)) {
                enemy_count = iVar2 + 1;
                iVar3 = iVar2;
              }
            }
            pgVar5 = &enemies[(long)iVar3];
            pgVar5->field0 = (iVar1 + 2) % 4;
          }
          else {
            if (0x12d < param_1) {
              if (param_1 == 400) {
                iVar2 = enemy_count;
                if (iVar2 == 0) {
                  enemy_count = 1;
                  lVar9 = 0;
                  iVar1 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar1 = 0;
                  if (0 < iVar2) {
                    do {
                      if (enemies[(long)iVar1].active == 0) {
                        lVar9 = (long)iVar1;
                        iVar1 = iVar2;
                      }
                      iVar1 = iVar1 + 1;
                    } while (iVar1 < iVar2);
                    iVar1 = iVar2;
                  }
                  if (!((int)lVar9 != -1)) {
                    iVar1 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    enemy_count = iVar1;
                  }
                }
                enemies[lVar9].field0 = 0x14;
                enemies[lVar9].distance = 4000;
                enemies[lVar9].width = 1;
                enemies[lVar9].fieldc = 0;
                enemies[lVar9].active = 1;
                if (iVar1 == 0) {
                  enemy_count = 1;
                  lVar9 = 0;
                  iVar2 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar2 = 0;
                  if (0 < iVar1) {
                    do {
                      if (enemies[(long)iVar2].active == 0) {
                        lVar9 = (long)iVar2;
                        iVar2 = iVar1;
                      }
                      iVar2 = iVar2 + 1;
                    } while (iVar2 < iVar1);
                    iVar2 = iVar1;
                  }
                  if (!((int)lVar9 != -1)) {
                    iVar2 = iVar1 + 1;
                    lVar9 = (long)iVar1;
                    enemy_count = iVar2;
                  }
                }
                enemies[lVar9].field0 = 0;
                enemies[lVar9].distance = 0x12c0;
                enemies[lVar9].width = 200;
                enemies[lVar9].fieldc = 0;
                enemies[lVar9].active = 1;
                if (iVar2 == 0) {
                  enemy_count = 1;
                  lVar9 = 0;
                  iVar1 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar1 = 0;
                  if (0 < iVar2) {
                    do {
                      if (enemies[(long)iVar1].active == 0) {
                        lVar9 = (long)iVar1;
                        iVar1 = iVar2;
                      }
                      iVar1 = iVar1 + 1;
                    } while (iVar1 < iVar2);
                    iVar1 = iVar2;
                  }
                  if (!((int)lVar9 != -1)) {
                    iVar1 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    enemy_count = iVar1;
                  }
                }
                enemies[lVar9].field0 = 1;
                enemies[lVar9].distance = 0x12c0;
                enemies[lVar9].width = 200;
                enemies[lVar9].fieldc = 0;
                enemies[lVar9].active = 1;
                if (iVar1 == 0) {
                  enemy_count = 1;
                  lVar9 = 0;
                  iVar2 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar2 = 0;
                  if (0 < iVar1) {
                    do {
                      if (enemies[(long)iVar2].active == 0) {
                        lVar9 = (long)iVar2;
                        iVar2 = iVar1;
                      }
                      iVar2 = iVar2 + 1;
                    } while (iVar2 < iVar1);
                    iVar2 = iVar1;
                  }
                  if (!((int)lVar9 != -1)) {
                    iVar2 = iVar1 + 1;
                    lVar9 = (long)iVar1;
                    enemy_count = iVar2;
                  }
                }
                enemies[lVar9].field0 = 2;
                enemies[lVar9].distance = 0x12c0;
                enemies[lVar9].width = 200;
                enemies[lVar9].fieldc = 0;
                enemies[lVar9].active = 1;
                iVar1 = iVar2;
                if (iVar2 != 0) {
                  iVar1 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      iVar4 = iVar3;
                      if (enemies[(long)iVar3].active == 0) {
                        iVar4 = iVar2;
                        iVar1 = iVar3;
                      }
                      iVar3 = iVar4 + 1;
                    } while (iVar3 < iVar2);
                    if (iVar1 == -1) {
                      iVar1 = iVar2;
                      enemy_count = iVar1 + 1;
                    }
                  }
                  else {
                    iVar1 = iVar2;
                    enemy_count = iVar1 + 1;
                  }
                  pgVar5 = &enemies[(long)iVar1];
                  pgVar5->field0 = 4;
                  pgVar5->distance = 0x12c0;
                }
              }
              else {
                if (param_1 < 0x191) {
                  if (param_1 != 0x12e) {
                    wave_delay = (wave_delay * 0x14) / field_2878;
                    return;
                  }
                  fVar11 = (float)ofRandom(4.0f);
                  iVar2 = (int)fVar11;
                  wave_pattern_seed = iVar2;
                  if (iVar2 == 0) {
                    fVar11 = (float)ofRandom(3.0f);
                    iVar1 = (int)fVar11;
                    iVar2 = enemy_count;
                    wave_pattern_seed = iVar1;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      lVar9 = 0;
                      iVar3 = 1;
                    }
                    else {
                      lVar9 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          if (enemies[(long)iVar3].active == 0) {
                            lVar9 = (long)iVar3;
                            iVar3 = iVar2;
                          }
                          iVar3 = iVar3 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                      }
                      if (!((int)lVar9 != -1)) {
                        iVar3 = iVar2 + 1;
                        lVar9 = (long)iVar2;
                        enemy_count = iVar3;
                      }
                    }
                    enemies[lVar9].field0 = iVar1;
                    enemies[lVar9].distance = 4000;
                    enemies[lVar9].width = 200;
                    enemies[lVar9].fieldc = 0;
                    enemies[lVar9].active = 1;
                    if (iVar3 == 0) {
                      enemy_count = 1;
                      lVar9 = 0;
                      iVar2 = 1;
                    }
                    else {
                      lVar9 = -1;
                      iVar2 = 0;
                      if (0 < iVar3) {
                        do {
                          if (enemies[(long)iVar2].active == 0) {
                            lVar9 = (long)iVar2;
                            iVar2 = iVar3;
                          }
                          iVar2 = iVar2 + 1;
                        } while (iVar2 < iVar3);
                        iVar2 = iVar3;
                      }
                      if (!((int)lVar9 != -1)) {
                        iVar2 = iVar3 + 1;
                        lVar9 = (long)iVar3;
                        enemy_count = iVar2;
                      }
                    }
                    enemies[lVar9].field0 = iVar1;
                    enemies[lVar9].distance = 0x1130;
                    enemies[lVar9].width = 200;
                    enemies[lVar9].fieldc = 0;
                    enemies[lVar9].active = 1;
                    iVar1 = (iVar1 + 2) % 3;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      lVar9 = 0;
                      iVar3 = 1;
                    }
                    else {
                      lVar9 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          if (enemies[(long)iVar3].active == 0) {
                            lVar9 = (long)iVar3;
                            iVar3 = iVar2;
                          }
                          iVar3 = iVar3 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                      }
                      if (!((int)lVar9 != -1)) {
                        iVar3 = iVar2 + 1;
                        lVar9 = (long)iVar2;
                        enemy_count = iVar3;
                      }
                    }
                    enemies[lVar9].field0 = iVar1;
                    enemies[lVar9].distance = 4000;
                    enemies[lVar9].width = 200;
                    enemies[lVar9].fieldc = 0;
                    enemies[lVar9].active = 1;
                    iVar2 = iVar3;
                    if (iVar3 != 0) {
                      iVar2 = -1;
                      iVar4 = 0;
                      if (iVar3 < 1) goto LAB_0042bc1a;
                      do {
                        iVar7 = iVar4;
                        if (enemies[(long)iVar4].active == 0) {
                          iVar7 = iVar3;
                          iVar2 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar3);
                      goto LAB_0042b284;
                    }
                    goto LAB_0042b2b0;
                  }
                  if (iVar2 != 1) {
                    if (iVar2 != 2) {
                      if (iVar2 != 3) {
                        wave_delay = (wave_delay * 0x14) / field_2878;
                        return;
                      }
                      fVar11 = (float)ofRandom(3.0f);
                      iVar1 = (int)fVar11;
                      iVar2 = enemy_count;
                      wave_pattern_seed = iVar1;
                      if (iVar2 == 0) {
                        enemy_count = 1;
                        iVar3 = 1;
                        iVar4 = iVar2;
                      }
                      else {
                        iVar4 = -1;
                        iVar3 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar7 = iVar3;
                            if (enemies[(long)iVar3].active == 0) {
                              iVar7 = iVar2;
                              iVar4 = iVar3;
                            }
                            iVar3 = iVar7 + 1;
                          } while (iVar3 < iVar2);
                          iVar3 = iVar2;
                        }
                        if (!(iVar4 != -1)) {
                          enemy_count = iVar2 + 1;
                          iVar3 = iVar2 + 1;
                          iVar4 = iVar2;
                        }
                      }
                      enemies[(long)iVar4].field0 = iVar1 % 3;
                      enemies[(long)iVar4].distance = 4000;
                      enemies[(long)iVar4].width = 200;
                      enemies[(long)iVar4].fieldc = 0;
                      enemies[(long)iVar4].active = 1;
                      iVar1 = (iVar1 + 1) % 3;
                      iVar2 = iVar3;
                      if (iVar3 == 0) {
                        enemy_count = 1;
                        goto LAB_0041b378;
                      }
                      iVar2 = -1;
                      iVar4 = 0;
                      if (iVar3 < 1) goto LAB_0042bc28;
                      do {
                        iVar7 = iVar4;
                        if (enemies[(long)iVar4].active == 0) {
                          iVar7 = iVar3;
                          iVar2 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar3);
                      goto LAB_0041b36c;
                    }
                    fVar11 = (float)ofRandom(3.0f);
                    iVar1 = (int)fVar11;
                    iVar2 = enemy_count;
                    wave_pattern_seed = iVar1;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      iVar3 = 1;
                      iVar4 = iVar2;
                    }
                    else {
                      iVar4 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar7 = iVar3;
                          if (enemies[(long)iVar3].active == 0) {
                            iVar7 = iVar2;
                            iVar4 = iVar3;
                          }
                          iVar3 = iVar7 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                      }
                      if (!(iVar4 != -1)) {
                        enemy_count = iVar2 + 1;
                        iVar3 = iVar2 + 1;
                        iVar4 = iVar2;
                      }
                    }
                    enemies[(long)iVar4].field0 = iVar1 % 3;
                    enemies[(long)iVar4].distance = 4000;
                    enemies[(long)iVar4].width = 200;
                    enemies[(long)iVar4].fieldc = 0;
                    enemies[(long)iVar4].active = 1;
                    iVar2 = (iVar1 + 1) % 3;
                    if (iVar3 == 0) {
                      enemy_count = 1;
                      iVar4 = 1;
                      iVar7 = iVar3;
                    }
                    else {
                      iVar7 = -1;
                      iVar4 = 0;
                      if (0 < iVar3) {
                        do {
                          iVar8 = iVar4;
                          if (enemies[(long)iVar4].active == 0) {
                            iVar8 = iVar3;
                            iVar7 = iVar4;
                          }
                          iVar4 = iVar8 + 1;
                        } while (iVar4 < iVar3);
                        iVar4 = iVar3;
                      }
                      if (!(iVar7 != -1)) {
                        enemy_count = iVar3 + 1;
                        iVar4 = iVar3 + 1;
                        iVar7 = iVar3;
                      }
                    }
                    enemies[(long)iVar7].field0 = iVar2;
                    enemies[(long)iVar7].distance = 4000;
                    enemies[(long)iVar7].width = 200;
                    enemies[(long)iVar7].fieldc = 0;
                    enemies[(long)iVar7].active = 1;
                    if (iVar4 == 0) {
                      enemy_count = 1;
                      iVar3 = 1;
                      iVar7 = iVar4;
                    }
                    else {
                      iVar7 = -1;
                      iVar3 = 0;
                      if (0 < iVar4) {
                        do {
                          iVar8 = iVar3;
                          if (enemies[(long)iVar3].active == 0) {
                            iVar8 = iVar4;
                            iVar7 = iVar3;
                          }
                          iVar3 = iVar8 + 1;
                        } while (iVar3 < iVar4);
                        iVar3 = iVar4;
                      }
                      if (!(iVar7 != -1)) {
                        enemy_count = iVar4 + 1;
                        iVar3 = iVar4 + 1;
                        iVar7 = iVar4;
                      }
                    }
                    enemies[(long)iVar7].field0 = iVar2;
                    enemies[(long)iVar7].distance = 0x11f8;
                    enemies[(long)iVar7].width = 200;
                    enemies[(long)iVar7].fieldc = 0;
                    enemies[(long)iVar7].active = 1;
                    if (iVar3 == 0) {
                      enemy_count = 1;
                      iVar2 = iVar3;
                    }
                    else {
                      iVar2 = -1;
                      iVar4 = 0;
                      if (0 < iVar3) {
                        do {
                          iVar7 = iVar4;
                          if (enemies[(long)iVar4].active == 0) {
                            iVar7 = iVar3;
                            iVar2 = iVar4;
                          }
                          iVar4 = iVar7 + 1;
                        } while (iVar4 < iVar3);
                      }
                      if (!(iVar2 != -1)) {
                        enemy_count = iVar3 + 1;
                        iVar2 = iVar3;
                      }
                    }
                    pgVar5 = &enemies[(long)iVar2];
                    pgVar5->field0 = (iVar1 + 2) % 3;
                    pgVar5->distance = 0x11f8;
                    pgVar5->width = 200;
                    pgVar5->fieldc = 0;
                    pgVar5->active = 1;
                    wave_delay = 0x55;
                    wave_delay = (wave_delay * 0x14) / field_2878;
                    return;
                  }
                  fVar11 = (float)ofRandom(3.0f);
                  iVar1 = (int)fVar11;
                  iVar2 = enemy_count;
                  wave_pattern_seed = iVar1;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    iVar3 = 1;
                    iVar4 = iVar2;
                  }
                  else {
                    iVar4 = -1;
                    iVar3 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar7 = iVar3;
                        if (enemies[(long)iVar3].active == 0) {
                          iVar7 = iVar2;
                          iVar4 = iVar3;
                        }
                        iVar3 = iVar7 + 1;
                      } while (iVar3 < iVar2);
                      iVar3 = iVar2;
                    }
                    if (!(iVar4 != -1)) {
                      enemy_count = iVar2 + 1;
                      iVar3 = iVar2 + 1;
                      iVar4 = iVar2;
                    }
                  }
                  enemies[(long)iVar4].field0 = iVar1 % 3;
                  enemies[(long)iVar4].distance = 4000;
                  enemies[(long)iVar4].width = 200;
                  enemies[(long)iVar4].fieldc = 0;
                  enemies[(long)iVar4].active = 1;
                  if (iVar3 == 0) {
                    enemy_count = 1;
                    iVar2 = 1;
                    iVar4 = iVar3;
                  }
                  else {
                    iVar4 = -1;
                    iVar2 = 0;
                    if (0 < iVar3) {
                      do {
                        iVar7 = iVar2;
                        if (enemies[(long)iVar2].active == 0) {
                          iVar7 = iVar3;
                          iVar4 = iVar2;
                        }
                        iVar2 = iVar7 + 1;
                      } while (iVar2 < iVar3);
                      iVar2 = iVar3;
                    }
                    if (!(iVar4 != -1)) {
                      enemy_count = iVar3 + 1;
                      iVar2 = iVar3 + 1;
                      iVar4 = iVar3;
                    }
                  }
                  enemies[(long)iVar4].field0 = (iVar1 + 2) % 3;
                  enemies[(long)iVar4].distance = 0x11f8;
                  enemies[(long)iVar4].width = 200;
                  enemies[(long)iVar4].fieldc = 0;
                  enemies[(long)iVar4].active = 1;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    iVar3 = iVar2;
                  }
                  else {
                    iVar3 = -1;
                    iVar4 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar7 = iVar4;
                        if (enemies[(long)iVar4].active == 0) {
                          iVar7 = iVar2;
                          iVar3 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar2);
                    }
                    if (!(iVar3 != -1)) {
                      enemy_count = iVar2 + 1;
                      iVar3 = iVar2;
                    }
                  }
                  pgVar5 = &enemies[(long)iVar3];
                  pgVar5->field0 = (iVar1 + 1) % 3;
                  pgVar5->distance = 4000;
                  pgVar5->width = 200;
                  pgVar5->fieldc = 0;
                  pgVar5->active = 1;
                  wave_delay = 0x55;
                  wave_delay = (wave_delay * 0x14) / field_2878;
                  return;
                }
                if (param_1 == 0x191) {
                  iVar2 = enemy_count;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (enemies[(long)iVar1].active == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar1 = iVar2 + 1;
                      lVar9 = (long)iVar2;
                      enemy_count = iVar1;
                    }
                  }
                  enemies[lVar9].field0 = 0x14;
                  enemies[lVar9].distance = 4000;
                  enemies[lVar9].width = 1;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar1 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (enemies[(long)iVar2].active == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar2 = iVar1 + 1;
                      lVar9 = (long)iVar1;
                      enemy_count = iVar2;
                    }
                  }
                  enemies[lVar9].field0 = 0;
                  enemies[lVar9].distance = 0x12c0;
                  enemies[lVar9].width = 200;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (enemies[(long)iVar1].active == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar1 = iVar2 + 1;
                      lVar9 = (long)iVar2;
                      enemy_count = iVar1;
                    }
                  }
                  enemies[lVar9].field0 = 2;
                  enemies[lVar9].distance = 0x12c0;
                  enemies[lVar9].width = 200;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar1 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (enemies[(long)iVar2].active == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar2 = iVar1 + 1;
                      lVar9 = (long)iVar1;
                      enemy_count = iVar2;
                    }
                  }
                  enemies[lVar9].field0 = 3;
                  enemies[lVar9].distance = 0x12c0;
                  enemies[lVar9].width = 200;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  iVar1 = iVar2;
                  if (iVar2 != 0) {
                    iVar1 = -1;
                    iVar3 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar4 = iVar3;
                        if (enemies[(long)iVar3].active == 0) {
                          iVar4 = iVar2;
                          iVar1 = iVar3;
                        }
                        iVar3 = iVar4 + 1;
                      } while (iVar3 < iVar2);
                      if (iVar1 == -1) {
                        iVar1 = iVar2;
                        enemy_count = iVar1 + 1;
                      }
                    }
                    else {
                      iVar1 = iVar2;
                      enemy_count = iVar1 + 1;
                    }
                    pgVar5 = &enemies[(long)iVar1];
                    pgVar5->field0 = 4;
                    pgVar5->distance = 0x12c0;
                  }
                }
                else {
                  if (param_1 != 0x192) {
                    wave_delay = (wave_delay * 0x14) / field_2878;
                    return;
                  }
                  iVar2 = enemy_count;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (enemies[(long)iVar1].active == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar1 = iVar2 + 1;
                      lVar9 = (long)iVar2;
                      enemy_count = iVar1;
                    }
                  }
                  enemies[lVar9].field0 = 0x14;
                  enemies[lVar9].distance = 4000;
                  enemies[lVar9].width = 1;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar1 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (enemies[(long)iVar2].active == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar2 = iVar1 + 1;
                      lVar9 = (long)iVar1;
                      enemy_count = iVar2;
                    }
                  }
                  enemies[lVar9].field0 = 0;
                  enemies[lVar9].distance = 0x12c0;
                  enemies[lVar9].width = 200;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (enemies[(long)iVar1].active == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar1 = iVar2 + 1;
                      lVar9 = (long)iVar2;
                      enemy_count = iVar1;
                    }
                  }
                  enemies[lVar9].field0 = 1;
                  enemies[lVar9].distance = 0x12c0;
                  enemies[lVar9].width = 200;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar1 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (enemies[(long)iVar2].active == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar2 = iVar1 + 1;
                      lVar9 = (long)iVar1;
                      enemy_count = iVar2;
                    }
                  }
                  enemies[lVar9].field0 = 2;
                  enemies[lVar9].distance = 0x12c0;
                  enemies[lVar9].width = 200;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  iVar1 = iVar2;
                  if (iVar2 != 0) {
                    iVar1 = -1;
                    iVar3 = 0;
                    if (iVar2 < 1) {
                      iVar1 = iVar2;
                      enemy_count = iVar1 + 1;
                    }
                    else {
                      do {
                        iVar4 = iVar3;
                        if (enemies[(long)iVar3].active == 0) {
                          iVar4 = iVar2;
                          iVar1 = iVar3;
                        }
                        iVar3 = iVar4 + 1;
                      } while (iVar3 < iVar2);
                      if (iVar1 == -1) {
                        iVar1 = iVar2;
                        enemy_count = iVar1 + 1;
                      }
                    }
                  }
                  else {
                    enemy_count = 1;
                  }
                  pgVar5 = &enemies[(long)iVar1];
                  pgVar5->field0 = 4;
                  pgVar5->distance = 0x12c0;
                }
              }
            }
            if (param_1 == 0xca) {
              fVar11 = (float)ofRandom(4.0f);
              iVar2 = (int)fVar11;
              wave_pattern_seed = iVar2;
              if (iVar2 == 0) {
                fVar11 = (float)ofRandom(6.0f);
                iVar1 = (int)fVar11;
                iVar2 = enemy_count;
                wave_pattern_seed = iVar1;
                if (iVar2 == 0) {
                  enemy_count = 1;
                  lVar9 = 0;
                  iVar3 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      if (enemies[(long)iVar3].active == 0) {
                        lVar9 = (long)iVar3;
                        iVar3 = iVar2;
                      }
                      iVar3 = iVar3 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                  }
                  if (!((int)lVar9 != -1)) {
                    iVar3 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    enemy_count = iVar3;
                  }
                }
                enemies[lVar9].field0 = iVar1;
                enemies[lVar9].distance = 4000;
                enemies[lVar9].width = 200;
                enemies[lVar9].fieldc = 0;
                enemies[lVar9].active = 1;
                if (iVar3 == 0) {
                  enemy_count = 1;
                  lVar9 = 0;
                  iVar2 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar2 = 0;
                  if (0 < iVar3) {
                    do {
                      if (enemies[(long)iVar2].active == 0) {
                        lVar9 = (long)iVar2;
                        iVar2 = iVar3;
                      }
                      iVar2 = iVar2 + 1;
                    } while (iVar2 < iVar3);
                    iVar2 = iVar3;
                  }
                  if (!((int)lVar9 != -1)) {
                    iVar2 = iVar3 + 1;
                    lVar9 = (long)iVar3;
                    enemy_count = iVar2;
                  }
                }
                enemies[lVar9].field0 = iVar1;
                enemies[lVar9].distance = 0x1130;
                enemies[lVar9].width = 200;
                enemies[lVar9].fieldc = 0;
                enemies[lVar9].active = 1;
                iVar1 = (iVar1 + 3) % 6;
                if (iVar2 == 0) {
                  enemy_count = 1;
                  lVar9 = 0;
                  iVar3 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      if (enemies[(long)iVar3].active == 0) {
                        lVar9 = (long)iVar3;
                        iVar3 = iVar2;
                      }
                      iVar3 = iVar3 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                  }
                  if (!((int)lVar9 != -1)) {
                    iVar3 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    enemy_count = iVar3;
                  }
                }
                enemies[lVar9].field0 = iVar1;
                enemies[lVar9].distance = 4000;
                enemies[lVar9].width = 200;
                enemies[lVar9].fieldc = 0;
                enemies[lVar9].active = 1;
                iVar2 = iVar3;
                if (iVar3 == 0) {
LAB_0042b2b0:
                  enemy_count = 1;
                }
                else {
                  iVar2 = -1;
                  iVar4 = 0;
                  if (0 < iVar3) {
                    do {
                      iVar7 = iVar4;
                      if (enemies[(long)iVar4].active == 0) {
                        iVar7 = iVar3;
                        iVar2 = iVar4;
                      }
                      iVar4 = iVar7 + 1;
                    } while (iVar4 < iVar3);
LAB_0042b284:
                  }
if (!(iVar2 != -1)) {
  LAB_0042bc1a:
                    iVar2 = iVar3;
                    enemy_count = iVar2 + 1;
}
                }
                pgVar5 = &enemies[(long)iVar2];
                pgVar5->field0 = iVar1;
                pgVar5->distance = 0x1130;
                pgVar5->width = 200;
                pgVar5->fieldc = 0;
                pgVar5->active = 1;
                wave_delay = 0x46;
                wave_delay = (wave_delay * 0x14) / field_2878;
                return;
              }
              if (iVar2 == 1) {
                fVar11 = (float)ofRandom(6.0f);
                iVar1 = (int)fVar11;
                wave_pattern_seed = iVar1;
                iVar2 = enemy_count;
                if (iVar2 == 0) {
                  enemy_count = 1;
                  iVar3 = 1;
                  iVar4 = iVar2;
                }
                else {
                  iVar4 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      iVar7 = iVar3;
                      if (enemies[(long)iVar3].active == 0) {
                        iVar7 = iVar2;
                        iVar4 = iVar3;
                      }
                      iVar3 = iVar7 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                  }
                  if (!(iVar4 != -1)) {
                    enemy_count = iVar2 + 1;
                    iVar3 = iVar2 + 1;
                    iVar4 = iVar2;
                  }
                }
                enemies[(long)iVar4].field0 = (iVar1 + 1) % 6;
                enemies[(long)iVar4].distance = 4000;
                enemies[(long)iVar4].width = 200;
                enemies[(long)iVar4].fieldc = 0;
                enemies[(long)iVar4].active = 1;
                if (iVar3 == 0) {
                  enemy_count = 1;
                  iVar2 = 1;
                  iVar4 = iVar3;
                }
                else {
                  iVar4 = -1;
                  iVar2 = 0;
                  if (0 < iVar3) {
                    do {
                      iVar7 = iVar2;
                      if (enemies[(long)iVar2].active == 0) {
                        iVar7 = iVar3;
                        iVar4 = iVar2;
                      }
                      iVar2 = iVar7 + 1;
                    } while (iVar2 < iVar3);
                    iVar2 = iVar3;
                  }
                  if (!(iVar4 != -1)) {
                    enemy_count = iVar3 + 1;
                    iVar2 = iVar3 + 1;
                    iVar4 = iVar3;
                  }
                }
                enemies[(long)iVar4].field0 = (iVar1 + 2) % 6;
                enemies[(long)iVar4].distance = 4000;
                enemies[(long)iVar4].width = 200;
                enemies[(long)iVar4].fieldc = 0;
                enemies[(long)iVar4].active = 1;
                if (iVar2 == 0) {
                  enemy_count = 1;
                  iVar4 = 1;
                  iVar3 = iVar2;
                }
                else {
                  iVar3 = -1;
                  iVar4 = 0;
                  if (0 < iVar2) {
                    do {
                      iVar7 = iVar4;
                      if (enemies[(long)iVar4].active == 0) {
                        iVar7 = iVar2;
                        iVar3 = iVar4;
                      }
                      iVar4 = iVar7 + 1;
                    } while (iVar4 < iVar2);
                    iVar4 = iVar2;
                  }
                  if (!(iVar3 != -1)) {
                    enemy_count = iVar2 + 1;
                    iVar4 = iVar2 + 1;
                    iVar3 = iVar2;
                  }
                }
                enemies[(long)iVar3].field0 = (iVar1 + 3) % 6;
                enemies[(long)iVar3].distance = 4000;
                enemies[(long)iVar3].width = 200;
                enemies[(long)iVar3].fieldc = 0;
                enemies[(long)iVar3].active = 1;
                if (iVar4 == 0) {
                  enemy_count = 1;
                  iVar3 = 1;
                  iVar2 = iVar4;
                }
                else {
                  iVar2 = -1;
                  iVar3 = 0;
                  if (0 < iVar4) {
                    do {
                      iVar7 = iVar3;
                      if (enemies[(long)iVar3].active == 0) {
                        iVar7 = iVar4;
                        iVar2 = iVar3;
                      }
                      iVar3 = iVar7 + 1;
                    } while (iVar3 < iVar4);
                    iVar3 = iVar4;
                  }
                  if (!(iVar2 != -1)) {
                    enemy_count = iVar4 + 1;
                    iVar3 = iVar4 + 1;
                    iVar2 = iVar4;
                  }
                }
                enemies[(long)iVar2].field0 = (iVar1 + 4) % 6;
                enemies[(long)iVar2].distance = 4000;
                enemies[(long)iVar2].width = 200;
                enemies[(long)iVar2].fieldc = 0;
                enemies[(long)iVar2].active = 1;
                iVar1 = (iVar1 + 5) % 6;
                iVar2 = iVar3;
                if (iVar3 == 0) {
                  enemy_count = 1;
                  goto LAB_0041b378;
                }
                iVar2 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar4;
                    if (enemies[(long)iVar4].active == 0) {
                      iVar7 = iVar3;
                      iVar2 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar3);
                  goto LAB_0041b36c;
                }
              }
              else {
                if (iVar2 == 2) {
                  fVar11 = (float)ofRandom(6.0f);
                  iVar1 = (int)fVar11;
                  iVar2 = enemy_count;
                  wave_pattern_seed = iVar1;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    iVar3 = 1;
                    iVar4 = iVar2;
                  }
                  else {
                    iVar4 = -1;
                    iVar3 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar7 = iVar3;
                        if (enemies[(long)iVar3].active == 0) {
                          iVar7 = iVar2;
                          iVar4 = iVar3;
                        }
                        iVar3 = iVar7 + 1;
                      } while (iVar3 < iVar2);
                      iVar3 = iVar2;
                    }
                    if (!(iVar4 != -1)) {
                      enemy_count = iVar2 + 1;
                      iVar3 = iVar2 + 1;
                      iVar4 = iVar2;
                    }
                  }
                  enemies[(long)iVar4].field0 = iVar1 % 6;
                  enemies[(long)iVar4].distance = 4000;
                  enemies[(long)iVar4].width = 200;
                  enemies[(long)iVar4].fieldc = 0;
                  enemies[(long)iVar4].active = 1;
                  iVar2 = (iVar1 + 2) % 6;
                  if (iVar3 == 0) {
                    enemy_count = 1;
                    iVar4 = 1;
                    iVar7 = iVar3;
                  }
                  else {
                    iVar7 = -1;
                    iVar4 = 0;
                    if (0 < iVar3) {
                      do {
                        iVar8 = iVar4;
                        if (enemies[(long)iVar4].active == 0) {
                          iVar8 = iVar3;
                          iVar7 = iVar4;
                        }
                        iVar4 = iVar8 + 1;
                      } while (iVar4 < iVar3);
                      iVar4 = iVar3;
                    }
                    if (!(iVar7 != -1)) {
                      enemy_count = iVar3 + 1;
                      iVar4 = iVar3 + 1;
                      iVar7 = iVar3;
                    }
                  }
                  enemies[(long)iVar7].field0 = iVar2;
                  enemies[(long)iVar7].distance = 4000;
                  enemies[(long)iVar7].width = 200;
                  enemies[(long)iVar7].fieldc = 0;
                  enemies[(long)iVar7].active = 1;
                  iVar3 = (iVar1 + 4) % 6;
                  if (iVar4 == 0) {
                    enemy_count = 1;
                    iVar7 = 1;
                    iVar8 = iVar4;
                  }
                  else {
                    iVar8 = -1;
                    iVar7 = 0;
                    if (0 < iVar4) {
                      do {
                        iVar10 = iVar7;
                        if (enemies[(long)iVar7].active == 0) {
                          iVar10 = iVar4;
                          iVar8 = iVar7;
                        }
                        iVar7 = iVar10 + 1;
                      } while (iVar7 < iVar4);
                      iVar7 = iVar4;
                    }
                    if (!(iVar8 != -1)) {
                      enemy_count = iVar4 + 1;
                      iVar7 = iVar4 + 1;
                      iVar8 = iVar4;
                    }
                  }
                  enemies[(long)iVar8].field0 = iVar3;
                  enemies[(long)iVar8].distance = 4000;
                  enemies[(long)iVar8].width = 200;
                  enemies[(long)iVar8].fieldc = 0;
                  enemies[(long)iVar8].active = 1;
                  if (iVar7 == 0) {
                    enemy_count = 1;
                    iVar4 = 1;
                    iVar8 = iVar7;
                  }
                  else {
                    iVar8 = -1;
                    iVar4 = 0;
                    if (0 < iVar7) {
                      do {
                        iVar10 = iVar4;
                        if (enemies[(long)iVar4].active == 0) {
                          iVar10 = iVar7;
                          iVar8 = iVar4;
                        }
                        iVar4 = iVar10 + 1;
                      } while (iVar4 < iVar7);
                      iVar4 = iVar7;
                    }
                    if (!(iVar8 != -1)) {
                      enemy_count = iVar7 + 1;
                      iVar4 = iVar7 + 1;
                      iVar8 = iVar7;
                    }
                  }
                  enemies[(long)iVar8].field0 = iVar1 % 6;
                  enemies[(long)iVar8].distance = 0x1130;
                  enemies[(long)iVar8].width = 200;
                  enemies[(long)iVar8].fieldc = 0;
                  enemies[(long)iVar8].active = 1;
                  if (iVar4 == 0) {
                    enemy_count = 1;
                    iVar1 = 1;
                    iVar7 = iVar4;
                  }
                  else {
                    iVar7 = -1;
                    iVar1 = 0;
                    if (0 < iVar4) {
                      do {
                        iVar8 = iVar1;
                        if (enemies[(long)iVar1].active == 0) {
                          iVar8 = iVar4;
                          iVar7 = iVar1;
                        }
                        iVar1 = iVar8 + 1;
                      } while (iVar1 < iVar4);
                      iVar1 = iVar4;
                    }
                    if (!(iVar7 != -1)) {
                      enemy_count = iVar4 + 1;
                      iVar1 = iVar4 + 1;
                      iVar7 = iVar4;
                    }
                  }
                  enemies[(long)iVar7].field0 = iVar2;
                  enemies[(long)iVar7].distance = 0x1130;
                  enemies[(long)iVar7].width = 200;
                  enemies[(long)iVar7].fieldc = 0;
                  enemies[(long)iVar7].active = 1;
                  if (iVar1 == 0) {
                    enemy_count = 1;
                    iVar2 = iVar1;
                  }
                  else {
                    iVar2 = -1;
                    iVar4 = 0;
                    if (0 < iVar1) {
                      do {
                        iVar7 = iVar4;
                        if (enemies[(long)iVar4].active == 0) {
                          iVar7 = iVar1;
                          iVar2 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar1);
                    }
                    if (!(iVar2 != -1)) {
                      enemy_count = iVar1 + 1;
                      iVar2 = iVar1;
                    }
                  }
                  pgVar5 = &enemies[(long)iVar2];
                  pgVar5->field0 = iVar3;
                  pgVar5->distance = 0x1130;
                  pgVar5->width = 200;
                  pgVar5->fieldc = 0;
                  pgVar5->active = 1;
                  wave_delay = 0x3c;
                  wave_delay = (wave_delay * 0x14) / field_2878;
                  return;
                }
                if (iVar2 != 3) {
                  wave_delay = (wave_delay * 0x14) / field_2878;
                  return;
                }
                fVar11 = (float)ofRandom(6.0f);
                iVar1 = (int)fVar11;
                iVar2 = enemy_count;
                wave_pattern_seed = iVar1;
                if (iVar2 == 0) {
                  enemy_count = 1;
                  iVar3 = 1;
                  iVar4 = iVar2;
                }
                else {
                  iVar4 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      iVar7 = iVar3;
                      if (enemies[(long)iVar3].active == 0) {
                        iVar7 = iVar2;
                        iVar4 = iVar3;
                      }
                      iVar3 = iVar7 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                  }
                  if (!(iVar4 != -1)) {
                    enemy_count = iVar2 + 1;
                    iVar3 = iVar2 + 1;
                    iVar4 = iVar2;
                  }
                }
                enemies[(long)iVar4].field0 = iVar1 % 6;
                enemies[(long)iVar4].distance = 4000;
                enemies[(long)iVar4].width = 200;
                enemies[(long)iVar4].fieldc = 0;
                enemies[(long)iVar4].active = 1;
                if (iVar3 == 0) {
                  enemy_count = 1;
                  iVar2 = 1;
                  iVar4 = iVar3;
                }
                else {
                  iVar4 = -1;
                  iVar2 = 0;
                  if (0 < iVar3) {
                    do {
                      iVar7 = iVar2;
                      if (enemies[(long)iVar2].active == 0) {
                        iVar7 = iVar3;
                        iVar4 = iVar2;
                      }
                      iVar2 = iVar7 + 1;
                    } while (iVar2 < iVar3);
                    iVar2 = iVar3;
                  }
                  if (!(iVar4 != -1)) {
                    enemy_count = iVar3 + 1;
                    iVar2 = iVar3 + 1;
                    iVar4 = iVar3;
                  }
                }
                enemies[(long)iVar4].field0 = (iVar1 + 1) % 6;
                enemies[(long)iVar4].distance = 4000;
                enemies[(long)iVar4].width = 200;
                enemies[(long)iVar4].fieldc = 0;
                enemies[(long)iVar4].active = 1;
                if (iVar2 == 0) {
                  enemy_count = 1;
                  iVar3 = 1;
                  iVar4 = iVar2;
                }
                else {
                  iVar4 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      iVar7 = iVar3;
                      if (enemies[(long)iVar3].active == 0) {
                        iVar7 = iVar2;
                        iVar4 = iVar3;
                      }
                      iVar3 = iVar7 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                  }
                  if (!(iVar4 != -1)) {
                    enemy_count = iVar2 + 1;
                    iVar3 = iVar2 + 1;
                    iVar4 = iVar2;
                  }
                }
                enemies[(long)iVar4].field0 = (iVar1 + 2) % 6;
                enemies[(long)iVar4].distance = 4000;
                enemies[(long)iVar4].width = 200;
                enemies[(long)iVar4].fieldc = 0;
                enemies[(long)iVar4].active = 1;
                iVar1 = (iVar1 + 4) % 6;
                iVar2 = iVar3;
                if (iVar3 == 0) {
                  enemy_count = 1;
                  goto LAB_0041b378;
                }
                iVar2 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar4;
                    if (enemies[(long)iVar4].active == 0) {
                      iVar7 = iVar3;
                      iVar2 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar3);
                  goto LAB_0041b36c;
                }
              }
LAB_0042bc28:
              iVar2 = iVar3;
              enemy_count = iVar2 + 1;
LAB_0041b378:
              lVar9 = (long)iVar2;
            }
            else {
              if (param_1 < 0xca) {
                fVar11 = (float)ofRandom(6.0f);
                iVar2 = (int)fVar11;
                wave_pattern_seed = iVar2;
                if (iVar2 == 0) {
                  iVar2 = enemy_count;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    if (0 < iVar2) {
                      iVar1 = 0;
                      do {
                        if (enemies[(long)iVar1].active == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar1 = iVar2 + 1;
                      lVar9 = (long)iVar2;
                      enemy_count = iVar1;
                    }
                  }
                  enemies[lVar9].field0 = 0;
                  enemies[lVar9].distance = 4000;
                  enemies[lVar9].width = 400;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar1 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (enemies[(long)iVar2].active == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar2 = iVar1 + 1;
                      lVar9 = (long)iVar1;
                      enemy_count = iVar2;
                    }
                  }
                  enemies[lVar9].field0 = 2;
                  enemies[lVar9].distance = 4000;
                  enemies[lVar9].width = 400;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    iVar1 = iVar2;
                  }
                  else {
                    iVar1 = -1;
                    iVar3 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar4 = iVar3;
                        if (enemies[(long)iVar3].active == 0) {
                          iVar4 = iVar2;
                          iVar1 = iVar3;
                        }
                        iVar3 = iVar4 + 1;
                      } while (iVar3 < iVar2);
                    }
                    if (!(iVar1 != -1)) {
                      enemy_count = iVar2 + 1;
                      iVar1 = iVar2;
                    }
                  }
                  pgVar5 = &enemies[(long)iVar1];
                  pgVar5->field0 = 4;
                }
                else {
                  if (iVar2 != 1) {
                    if (iVar2 != 2) {
                      if (iVar2 != 3) {
                        if (iVar2 == 4) {
                          iVar2 = enemy_count;
                          if (iVar2 == 0) {
                            enemy_count = 1;
                            iVar1 = 1;
                            iVar3 = iVar2;
                          }
                          else {
                            iVar3 = -1;
                            iVar1 = 0;
                            if (0 < iVar2) {
                              do {
                                iVar4 = iVar1;
                                if (enemies[(long)iVar1].active == 0) {
                                  iVar4 = iVar2;
                                  iVar3 = iVar1;
                                }
                                iVar1 = iVar4 + 1;
                              } while (iVar1 < iVar2);
                              iVar1 = iVar2;
                            }
                            if (!(iVar3 != -1)) {
                              enemy_count = iVar2 + 1;
                              iVar1 = iVar2 + 1;
                              iVar3 = iVar2;
                            }
                          }
                          enemies[(long)iVar3].field0 = 1;
                          enemies[(long)iVar3].distance = 4000;
                          enemies[(long)iVar3].width = 200;
                          enemies[(long)iVar3].fieldc = 0;
                          enemies[(long)iVar3].active = 1;
                          if (iVar1 == 0) {
                            enemy_count = 1;
                            iVar2 = 1;
                            iVar3 = iVar1;
                          }
                          else {
                            iVar3 = -1;
                            iVar2 = 0;
                            if (0 < iVar1) {
                              do {
                                iVar4 = iVar2;
                                if (enemies[(long)iVar2].active == 0) {
                                  iVar4 = iVar1;
                                  iVar3 = iVar2;
                                }
                                iVar2 = iVar4 + 1;
                              } while (iVar2 < iVar1);
                              iVar2 = iVar1;
                            }
                            if (!(iVar3 != -1)) {
                              enemy_count = iVar1 + 1;
                              iVar2 = iVar1 + 1;
                              iVar3 = iVar1;
                            }
                          }
                          enemies[(long)iVar3].field0 = 2;
                          enemies[(long)iVar3].distance = 4000;
                          enemies[(long)iVar3].width = 200;
                          enemies[(long)iVar3].fieldc = 0;
                          enemies[(long)iVar3].active = 1;
                          if (iVar2 == 0) {
                            enemy_count = 1;
                            iVar1 = 1;
                            iVar3 = iVar2;
                          }
                          else {
                            iVar3 = -1;
                            iVar1 = 0;
                            if (0 < iVar2) {
                              do {
                                iVar4 = iVar1;
                                if (enemies[(long)iVar1].active == 0) {
                                  iVar4 = iVar2;
                                  iVar3 = iVar1;
                                }
                                iVar1 = iVar4 + 1;
                              } while (iVar1 < iVar2);
                              iVar1 = iVar2;
                            }
                            if (!(iVar3 != -1)) {
                              enemy_count = iVar2 + 1;
                              iVar1 = iVar2 + 1;
                              iVar3 = iVar2;
                            }
                          }
                          enemies[(long)iVar3].field0 = 3;
                          enemies[(long)iVar3].distance = 4000;
                          enemies[(long)iVar3].width = 200;
                          enemies[(long)iVar3].fieldc = 0;
                          enemies[(long)iVar3].active = 1;
                          if (iVar1 == 0) {
                            enemy_count = 1;
                            iVar2 = 1;
                            iVar3 = iVar1;
                          }
                          else {
                            iVar3 = -1;
                            iVar2 = 0;
                            if (0 < iVar1) {
                              do {
                                iVar4 = iVar2;
                                if (enemies[(long)iVar2].active == 0) {
                                  iVar4 = iVar1;
                                  iVar3 = iVar2;
                                }
                                iVar2 = iVar4 + 1;
                              } while (iVar2 < iVar1);
                              iVar2 = iVar1;
                            }
                            if (!(iVar3 != -1)) {
                              enemy_count = iVar1 + 1;
                              iVar2 = iVar1 + 1;
                              iVar3 = iVar1;
                            }
                          }
                          enemies[(long)iVar3].field0 = 4;
                          enemies[(long)iVar3].distance = 4000;
                          enemies[(long)iVar3].width = 200;
                          enemies[(long)iVar3].fieldc = 0;
                          enemies[(long)iVar3].active = 1;
                          iVar1 = iVar2;
                          if (iVar2 == 0) goto LAB_0042ae6c;
                          iVar1 = -1;
                          iVar3 = 0;
                          if (0 < iVar2) {
                            do {
                              iVar4 = iVar3;
                              if (enemies[(long)iVar3].active == 0) {
                                iVar4 = iVar2;
                                iVar1 = iVar3;
                              }
                              iVar3 = iVar4 + 1;
                            } while (iVar3 < iVar2);
                            goto LAB_0042a98c;
                          }
                          goto LAB_0042d8cb;
                        }
                        if (iVar2 != 5) {
                          wave_delay = (wave_delay * 0x14) / field_2878;
                          return;
                        }
                        fVar11 = (float)ofRandom(6.0f);
                        iVar1 = (int)fVar11;
                        wave_pattern_seed = iVar1;
                        iVar2 = enemy_count;
                        if (iVar2 == 0) {
                          enemy_count = 1;
                          iVar3 = 1;
                          iVar4 = iVar2;
                        }
                        else {
                          iVar4 = -1;
                          iVar3 = 0;
                          if (0 < iVar2) {
                            do {
                              iVar7 = iVar3;
                              if (enemies[(long)iVar3].active == 0) {
                                iVar7 = iVar2;
                                iVar4 = iVar3;
                              }
                              iVar3 = iVar7 + 1;
                            } while (iVar3 < iVar2);
                            iVar3 = iVar2;
                          }
                          if (!(iVar4 != -1)) {
                            enemy_count = iVar2 + 1;
                            iVar3 = iVar2 + 1;
                            iVar4 = iVar2;
                          }
                        }
                        enemies[(long)iVar4].field0 = iVar1 % 6;
                        enemies[(long)iVar4].distance = 4000;
                        enemies[(long)iVar4].width = 200;
                        enemies[(long)iVar4].fieldc = 0;
                        enemies[(long)iVar4].active = 1;
                        if (iVar3 == 0) {
                          enemy_count = 1;
                          iVar2 = 1;
                          iVar4 = iVar3;
                        }
                        else {
                          iVar4 = -1;
                          iVar2 = 0;
                          if (0 < iVar3) {
                            do {
                              iVar7 = iVar2;
                              if (enemies[(long)iVar2].active == 0) {
                                iVar7 = iVar3;
                                iVar4 = iVar2;
                              }
                              iVar2 = iVar7 + 1;
                            } while (iVar2 < iVar3);
                            iVar2 = iVar3;
                          }
                          if (!(iVar4 != -1)) {
                            enemy_count = iVar3 + 1;
                            iVar2 = iVar3 + 1;
                            iVar4 = iVar3;
                          }
                        }
                        enemies[(long)iVar4].field0 = (iVar1 + 1) % 6;
                        enemies[(long)iVar4].distance = 4000;
                        enemies[(long)iVar4].width = 200;
                        enemies[(long)iVar4].fieldc = 0;
                        enemies[(long)iVar4].active = 1;
                        if (iVar2 == 0) {
                          enemy_count = 1;
                          iVar3 = 1;
                          iVar4 = iVar2;
                        }
                        else {
                          iVar4 = -1;
                          iVar3 = 0;
                          if (0 < iVar2) {
                            do {
                              iVar7 = iVar3;
                              if (enemies[(long)iVar3].active == 0) {
                                iVar7 = iVar2;
                                iVar4 = iVar3;
                              }
                              iVar3 = iVar7 + 1;
                            } while (iVar3 < iVar2);
                            iVar3 = iVar2;
                          }
                          if (!(iVar4 != -1)) {
                            enemy_count = iVar2 + 1;
                            iVar3 = iVar2 + 1;
                            iVar4 = iVar2;
                          }
                        }
                        enemies[(long)iVar4].field0 = (iVar1 + 2) % 6;
                        enemies[(long)iVar4].distance = 4000;
                        enemies[(long)iVar4].width = 200;
                        enemies[(long)iVar4].fieldc = 0;
                        enemies[(long)iVar4].active = 1;
                        if (iVar3 == 0) {
                          enemy_count = 1;
                          iVar2 = 1;
                          iVar4 = iVar3;
                        }
                        else {
                          iVar4 = -1;
                          iVar2 = 0;
                          if (0 < iVar3) {
                            do {
                              iVar7 = iVar2;
                              if (enemies[(long)iVar2].active == 0) {
                                iVar7 = iVar3;
                                iVar4 = iVar2;
                              }
                              iVar2 = iVar7 + 1;
                            } while (iVar2 < iVar3);
                            iVar2 = iVar3;
                          }
                          if (!(iVar4 != -1)) {
                            enemy_count = iVar3 + 1;
                            iVar2 = iVar3 + 1;
                            iVar4 = iVar3;
                          }
                        }
                        enemies[(long)iVar4].field0 = (iVar1 + 4) % 6;
                        enemies[(long)iVar4].distance = 4000;
                        enemies[(long)iVar4].width = 200;
                        enemies[(long)iVar4].fieldc = 0;
                        enemies[(long)iVar4].active = 1;
                        iVar1 = (iVar1 + 5) % 6;
                        if (iVar2 == 0) {
                          enemy_count = 1;
                          iVar3 = iVar2;
                        }
                        else {
                          iVar3 = -1;
                          iVar4 = 0;
                          if (0 < iVar2) {
                            do {
                              iVar7 = iVar4;
                              if (enemies[(long)iVar4].active == 0) {
                                iVar7 = iVar2;
                                iVar3 = iVar4;
                              }
                              iVar4 = iVar7 + 1;
                            } while (iVar4 < iVar2);
                          }
                          if (!(iVar3 != -1)) {
                            enemy_count = iVar2 + 1;
                            iVar3 = iVar2;
                          }
                        }
                        lVar9 = (long)iVar3;
                        goto LAB_0041b383;
                      }
                      iVar2 = enemy_count;
                      if (iVar2 == 0) {
                        enemy_count = 1;
                        iVar1 = 1;
                        iVar3 = iVar2;
                      }
                      else {
                        iVar3 = -1;
                        iVar1 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar4 = iVar1;
                            if (enemies[(long)iVar1].active == 0) {
                              iVar4 = iVar2;
                              iVar3 = iVar1;
                            }
                            iVar1 = iVar4 + 1;
                          } while (iVar1 < iVar2);
                          iVar1 = iVar2;
                        }
                        if (!(iVar3 != -1)) {
                          enemy_count = iVar2 + 1;
                          iVar1 = iVar2 + 1;
                          iVar3 = iVar2;
                        }
                      }
                      enemies[(long)iVar3].field0 = 0;
                      enemies[(long)iVar3].distance = 4000;
                      enemies[(long)iVar3].width = 200;
                      enemies[(long)iVar3].fieldc = 0;
                      enemies[(long)iVar3].active = 1;
                      if (iVar1 == 0) {
                        enemy_count = 1;
                        iVar2 = 1;
                        iVar3 = iVar1;
                      }
                      else {
                        iVar3 = -1;
                        iVar2 = 0;
                        if (0 < iVar1) {
                          do {
                            iVar4 = iVar2;
                            if (enemies[(long)iVar2].active == 0) {
                              iVar4 = iVar1;
                              iVar3 = iVar2;
                            }
                            iVar2 = iVar4 + 1;
                          } while (iVar2 < iVar1);
                          iVar2 = iVar1;
                        }
                        if (!(iVar3 != -1)) {
                          enemy_count = iVar1 + 1;
                          iVar2 = iVar1 + 1;
                          iVar3 = iVar1;
                        }
                      }
                      enemies[(long)iVar3].field0 = 1;
                      enemies[(long)iVar3].distance = 4000;
                      enemies[(long)iVar3].width = 200;
                      enemies[(long)iVar3].fieldc = 0;
                      enemies[(long)iVar3].active = 1;
                      if (iVar2 == 0) {
                        enemy_count = 1;
                        iVar1 = 1;
                        iVar3 = iVar2;
                      }
                      else {
                        iVar3 = -1;
                        iVar1 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar4 = iVar1;
                            if (enemies[(long)iVar1].active == 0) {
                              iVar4 = iVar2;
                              iVar3 = iVar1;
                            }
                            iVar1 = iVar4 + 1;
                          } while (iVar1 < iVar2);
                          iVar1 = iVar2;
                        }
                        if (!(iVar3 != -1)) {
                          enemy_count = iVar2 + 1;
                          iVar1 = iVar2 + 1;
                          iVar3 = iVar2;
                        }
                      }
                      enemies[(long)iVar3].field0 = 2;
                      enemies[(long)iVar3].distance = 4000;
                      enemies[(long)iVar3].width = 200;
                      enemies[(long)iVar3].fieldc = 0;
                      enemies[(long)iVar3].active = 1;
                      if (iVar1 == 0) {
                        enemy_count = 1;
                        iVar2 = 1;
                        iVar3 = iVar1;
                      }
                      else {
                        iVar3 = -1;
                        iVar2 = 0;
                        if (0 < iVar1) {
                          do {
                            iVar4 = iVar2;
                            if (enemies[(long)iVar2].active == 0) {
                              iVar4 = iVar1;
                              iVar3 = iVar2;
                            }
                            iVar2 = iVar4 + 1;
                          } while (iVar2 < iVar1);
                          iVar2 = iVar1;
                        }
                        if (!(iVar3 != -1)) {
                          enemy_count = iVar1 + 1;
                          iVar2 = iVar1 + 1;
                          iVar3 = iVar1;
                        }
                      }
                      enemies[(long)iVar3].field0 = 4;
                      enemies[(long)iVar3].distance = 4000;
                      enemies[(long)iVar3].width = 200;
                      enemies[(long)iVar3].fieldc = 0;
                      enemies[(long)iVar3].active = 1;
                      iVar1 = iVar2;
                      if (iVar2 == 0) goto LAB_0042ae6c;
                      iVar1 = -1;
                      iVar3 = 0;
                      if (iVar2 < 1) goto LAB_0042d8cb;
                      do {
                        iVar4 = iVar3;
                        if (enemies[(long)iVar3].active == 0) {
                          iVar4 = iVar2;
                          iVar1 = iVar3;
                        }
                        iVar3 = iVar4 + 1;
                      } while (iVar3 < iVar2);
                      goto LAB_0042a98c;
                    }
                    iVar2 = enemy_count;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      iVar1 = 1;
                      iVar3 = iVar2;
                    }
                    else {
                      iVar3 = -1;
                      iVar1 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar4 = iVar1;
                          if (enemies[(long)iVar1].active == 0) {
                            iVar4 = iVar2;
                            iVar3 = iVar1;
                          }
                          iVar1 = iVar4 + 1;
                        } while (iVar1 < iVar2);
                        iVar1 = iVar2;
                      }
                      if (!(iVar3 != -1)) {
                        enemy_count = iVar2 + 1;
                        iVar1 = iVar2 + 1;
                        iVar3 = iVar2;
                      }
                    }
                    enemies[(long)iVar3].field0 = 1;
                    enemies[(long)iVar3].distance = 4000;
                    enemies[(long)iVar3].width = 200;
                    enemies[(long)iVar3].fieldc = 0;
                    enemies[(long)iVar3].active = 1;
                    if (iVar1 == 0) {
                      enemy_count = 1;
                      iVar2 = 1;
                      iVar3 = iVar1;
                    }
                    else {
                      iVar3 = -1;
                      iVar2 = 0;
                      if (0 < iVar1) {
                        do {
                          iVar4 = iVar2;
                          if (enemies[(long)iVar2].active == 0) {
                            iVar4 = iVar1;
                            iVar3 = iVar2;
                          }
                          iVar2 = iVar4 + 1;
                        } while (iVar2 < iVar1);
                        iVar2 = iVar1;
                      }
                      if (!(iVar3 != -1)) {
                        enemy_count = iVar1 + 1;
                        iVar2 = iVar1 + 1;
                        iVar3 = iVar1;
                      }
                    }
                    enemies[(long)iVar3].field0 = 2;
                    enemies[(long)iVar3].distance = 4000;
                    enemies[(long)iVar3].width = 200;
                    enemies[(long)iVar3].fieldc = 0;
                    enemies[(long)iVar3].active = 1;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      iVar1 = 1;
                      iVar3 = iVar2;
                    }
                    else {
                      iVar3 = -1;
                      iVar1 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar4 = iVar1;
                          if (enemies[(long)iVar1].active == 0) {
                            iVar4 = iVar2;
                            iVar3 = iVar1;
                          }
                          iVar1 = iVar4 + 1;
                        } while (iVar1 < iVar2);
                        iVar1 = iVar2;
                      }
                      if (!(iVar3 != -1)) {
                        enemy_count = iVar2 + 1;
                        iVar1 = iVar2 + 1;
                        iVar3 = iVar2;
                      }
                    }
                    enemies[(long)iVar3].field0 = 3;
                    enemies[(long)iVar3].distance = 4000;
                    enemies[(long)iVar3].width = 200;
                    enemies[(long)iVar3].fieldc = 0;
                    enemies[(long)iVar3].active = 1;
                    if (iVar1 == 0) {
                      enemy_count = 1;
                      iVar2 = 1;
                      iVar3 = iVar1;
                    }
                    else {
                      iVar3 = -1;
                      iVar2 = 0;
                      if (0 < iVar1) {
                        do {
                          iVar4 = iVar2;
                          if (enemies[(long)iVar2].active == 0) {
                            iVar4 = iVar1;
                            iVar3 = iVar2;
                          }
                          iVar2 = iVar4 + 1;
                        } while (iVar2 < iVar1);
                        iVar2 = iVar1;
                      }
                      if (!(iVar3 != -1)) {
                        enemy_count = iVar1 + 1;
                        iVar2 = iVar1 + 1;
                        iVar3 = iVar1;
                      }
                    }
                    enemies[(long)iVar3].field0 = 4;
                    enemies[(long)iVar3].distance = 4000;
                    enemies[(long)iVar3].width = 200;
                    enemies[(long)iVar3].fieldc = 0;
                    enemies[(long)iVar3].active = 1;
                    iVar1 = iVar2;
                    if (iVar2 != 0) {
                      iVar1 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar4 = iVar3;
                          if (enemies[(long)iVar3].active == 0) {
                            iVar4 = iVar2;
                            iVar1 = iVar3;
                          }
                          iVar3 = iVar4 + 1;
                        } while (iVar3 < iVar2);
                        goto LAB_0042a98c;
                      }
                      goto LAB_0042d8cb;
                    }
                    goto LAB_0042ae6c;
                  }
                  iVar2 = enemy_count;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (enemies[(long)iVar1].active == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar1 = iVar2 + 1;
                      lVar9 = (long)iVar2;
                      enemy_count = iVar1;
                    }
                  }
                  enemies[lVar9].field0 = 1;
                  enemies[lVar9].distance = 4000;
                  enemies[lVar9].width = 400;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar1 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (enemies[(long)iVar2].active == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar2 = iVar1 + 1;
                      lVar9 = (long)iVar1;
                      enemy_count = iVar2;
                    }
                  }
                  enemies[lVar9].field0 = 3;
                  enemies[lVar9].distance = 4000;
                  enemies[lVar9].width = 400;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (enemies[(long)iVar1].active == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                    }
                    if (!((int)lVar9 != -1)) {
                      lVar9 = (long)iVar2;
                      enemy_count = iVar2 + 1;
                    }
                  }
                  pgVar5 = &enemies[lVar9];
                  pgVar5->field0 = 5;
                }
                pgVar5->distance = 4000;
                pgVar5->width = 400;
                pgVar5->fieldc = 0;
                pgVar5->active = 1;
                wave_delay = 0x3c;
                wave_delay = (wave_delay * 0x14) / field_2878;
                return;
              }
              if (param_1 != 0xcd) {
                if (param_1 != 300) {
                  wave_delay = (wave_delay * 0x14) / field_2878;
                  return;
                }
                fVar11 = (float)ofRandom(5.0f);
                iVar2 = (int)fVar11;
                wave_pattern_seed = iVar2;
                if (iVar2 != 0) {
                  if (iVar2 == 1) {
                    fVar11 = (float)ofRandom(5.0f);
                    iVar1 = (int)fVar11;
                    wave_pattern_seed = iVar1;
                    iVar2 = enemy_count;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      iVar3 = 1;
                      iVar4 = iVar2;
                    }
                    else {
                      iVar4 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar7 = iVar3;
                          if (enemies[(long)iVar3].active == 0) {
                            iVar7 = iVar2;
                            iVar4 = iVar3;
                          }
                          iVar3 = iVar7 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                      }
                      if (!(iVar4 != -1)) {
                        enemy_count = iVar2 + 1;
                        iVar3 = iVar2 + 1;
                        iVar4 = iVar2;
                      }
                    }
                    enemies[(long)iVar4].field0 = (iVar1 + 1) % 5;
                    enemies[(long)iVar4].distance = 4000;
                    enemies[(long)iVar4].width = 200;
                    enemies[(long)iVar4].fieldc = 0;
                    enemies[(long)iVar4].active = 1;
                    if (iVar3 == 0) {
                      enemy_count = 1;
                      iVar2 = 1;
                      iVar4 = iVar3;
                    }
                    else {
                      iVar4 = -1;
                      iVar2 = 0;
                      if (0 < iVar3) {
                        do {
                          iVar7 = iVar2;
                          if (enemies[(long)iVar2].active == 0) {
                            iVar7 = iVar3;
                            iVar4 = iVar2;
                          }
                          iVar2 = iVar7 + 1;
                        } while (iVar2 < iVar3);
                        iVar2 = iVar3;
                      }
                      if (!(iVar4 != -1)) {
                        enemy_count = iVar3 + 1;
                        iVar2 = iVar3 + 1;
                        iVar4 = iVar3;
                      }
                    }
                    enemies[(long)iVar4].field0 = (iVar1 + 2) % 5;
                    enemies[(long)iVar4].distance = 4000;
                    enemies[(long)iVar4].width = 200;
                    enemies[(long)iVar4].fieldc = 0;
                    enemies[(long)iVar4].active = 1;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      iVar3 = 1;
                      iVar4 = iVar2;
                    }
                    else {
                      iVar4 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar7 = iVar3;
                          if (enemies[(long)iVar3].active == 0) {
                            iVar7 = iVar2;
                            iVar4 = iVar3;
                          }
                          iVar3 = iVar7 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                      }
                      if (!(iVar4 != -1)) {
                        enemy_count = iVar2 + 1;
                        iVar3 = iVar2 + 1;
                        iVar4 = iVar2;
                      }
                    }
                    enemies[(long)iVar4].field0 = (iVar1 + 3) % 5;
                    enemies[(long)iVar4].distance = 4000;
                    enemies[(long)iVar4].width = 200;
                    enemies[(long)iVar4].fieldc = 0;
                    enemies[(long)iVar4].active = 1;
                    iVar1 = (iVar1 + 4) % 5;
                    iVar2 = iVar3;
                    if (iVar3 == 0) {
                      enemy_count = 1;
                      goto LAB_0041b378;
                    }
                    iVar2 = -1;
                    iVar4 = 0;
                    if (0 < iVar3) {
                      do {
                        iVar7 = iVar4;
                        if (enemies[(long)iVar4].active == 0) {
                          iVar7 = iVar3;
                          iVar2 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar3);
                      goto LAB_0041b36c;
                    }
                  }
                  else {
                    if (iVar2 == 2) {
                      fVar11 = (float)ofRandom(5.0f);
                      iVar1 = (int)fVar11;
                      iVar2 = enemy_count;
                      wave_pattern_seed = iVar1;
                      if (iVar2 == 0) {
                        enemy_count = 1;
                        iVar3 = 1;
                        iVar4 = iVar2;
                      }
                      else {
                        iVar4 = -1;
                        iVar3 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar7 = iVar3;
                            if (enemies[(long)iVar3].active == 0) {
                              iVar7 = iVar2;
                              iVar4 = iVar3;
                            }
                            iVar3 = iVar7 + 1;
                          } while (iVar3 < iVar2);
                          iVar3 = iVar2;
                        }
                        if (!(iVar4 != -1)) {
                          enemy_count = iVar2 + 1;
                          iVar3 = iVar2 + 1;
                          iVar4 = iVar2;
                        }
                      }
                      enemies[(long)iVar4].field0 = iVar1 % 5;
                      enemies[(long)iVar4].distance = 4000;
                      enemies[(long)iVar4].width = 200;
                      enemies[(long)iVar4].fieldc = 0;
                      enemies[(long)iVar4].active = 1;
                      iVar2 = (iVar1 + 2) % 5;
                      if (iVar3 == 0) {
                        enemy_count = 1;
                        iVar4 = 1;
                        iVar7 = iVar3;
                      }
                      else {
                        iVar7 = -1;
                        iVar4 = 0;
                        if (0 < iVar3) {
                          do {
                            iVar8 = iVar4;
                            if (enemies[(long)iVar4].active == 0) {
                              iVar8 = iVar3;
                              iVar7 = iVar4;
                            }
                            iVar4 = iVar8 + 1;
                          } while (iVar4 < iVar3);
                          iVar4 = iVar3;
                        }
                        if (!(iVar7 != -1)) {
                          enemy_count = iVar3 + 1;
                          iVar4 = iVar3 + 1;
                          iVar7 = iVar3;
                        }
                      }
                      enemies[(long)iVar7].field0 = iVar2;
                      enemies[(long)iVar7].distance = 4000;
                      enemies[(long)iVar7].width = 200;
                      enemies[(long)iVar7].fieldc = 0;
                      enemies[(long)iVar7].active = 1;
                      iVar3 = (iVar1 + 4) % 5;
                      if (iVar4 == 0) {
                        enemy_count = 1;
                        iVar7 = 1;
                        iVar8 = iVar4;
                      }
                      else {
                        iVar8 = -1;
                        iVar7 = 0;
                        if (0 < iVar4) {
                          do {
                            iVar10 = iVar7;
                            if (enemies[(long)iVar7].active == 0) {
                              iVar10 = iVar4;
                              iVar8 = iVar7;
                            }
                            iVar7 = iVar10 + 1;
                          } while (iVar7 < iVar4);
                          iVar7 = iVar4;
                        }
                        if (!(iVar8 != -1)) {
                          enemy_count = iVar4 + 1;
                          iVar7 = iVar4 + 1;
                          iVar8 = iVar4;
                        }
                      }
                      enemies[(long)iVar8].field0 = iVar3;
                      enemies[(long)iVar8].distance = 4000;
                      enemies[(long)iVar8].width = 200;
                      enemies[(long)iVar8].fieldc = 0;
                      enemies[(long)iVar8].active = 1;
                      if (iVar7 == 0) {
                        enemy_count = 1;
                        iVar4 = 1;
                        iVar8 = iVar7;
                      }
                      else {
                        iVar8 = -1;
                        iVar4 = 0;
                        if (0 < iVar7) {
                          do {
                            iVar10 = iVar4;
                            if (enemies[(long)iVar4].active == 0) {
                              iVar10 = iVar7;
                              iVar8 = iVar4;
                            }
                            iVar4 = iVar10 + 1;
                          } while (iVar4 < iVar7);
                          iVar4 = iVar7;
                        }
                        if (!(iVar8 != -1)) {
                          enemy_count = iVar7 + 1;
                          iVar4 = iVar7 + 1;
                          iVar8 = iVar7;
                        }
                      }
                      enemies[(long)iVar8].field0 = iVar1 % 5;
                      enemies[(long)iVar8].distance = 0x1130;
                      enemies[(long)iVar8].width = 200;
                      enemies[(long)iVar8].fieldc = 0;
                      enemies[(long)iVar8].active = 1;
                      if (iVar4 == 0) {
                        enemy_count = 1;
                        iVar1 = 1;
                        iVar7 = iVar4;
                      }
                      else {
                        iVar7 = -1;
                        iVar1 = 0;
                        if (0 < iVar4) {
                          do {
                            iVar8 = iVar1;
                            if (enemies[(long)iVar1].active == 0) {
                              iVar8 = iVar4;
                              iVar7 = iVar1;
                            }
                            iVar1 = iVar8 + 1;
                          } while (iVar1 < iVar4);
                          iVar1 = iVar4;
                        }
                        if (!(iVar7 != -1)) {
                          enemy_count = iVar4 + 1;
                          iVar1 = iVar4 + 1;
                          iVar7 = iVar4;
                        }
                      }
                      enemies[(long)iVar7].field0 = iVar2;
                      enemies[(long)iVar7].distance = 0x1130;
                      enemies[(long)iVar7].width = 200;
                      enemies[(long)iVar7].fieldc = 0;
                      enemies[(long)iVar7].active = 1;
                      if (iVar1 == 0) {
                        enemy_count = 1;
                        iVar2 = iVar1;
                      }
                      else {
                        iVar2 = -1;
                        iVar4 = 0;
                        if (0 < iVar1) {
                          do {
                            iVar7 = iVar4;
                            if (enemies[(long)iVar4].active == 0) {
                              iVar7 = iVar1;
                              iVar2 = iVar4;
                            }
                            iVar4 = iVar7 + 1;
                          } while (iVar4 < iVar1);
                        }
                        if (!(iVar2 != -1)) {
                          enemy_count = iVar1 + 1;
                          iVar2 = iVar1;
                        }
                      }
                      pgVar5 = &enemies[(long)iVar2];
                      pgVar5->field0 = iVar3;
                      pgVar5->distance = 0x1130;
                      pgVar5->width = 200;
                      pgVar5->fieldc = 0;
                      pgVar5->active = 1;
                      wave_delay = 0x3c;
                      wave_delay = (wave_delay * 0x14) / field_2878;
                      return;
                    }
                    if (iVar2 != 3) {
                      if (iVar2 != 4) {
                        wave_delay = (wave_delay * 0x14) / field_2878;
                        return;
                      }
                      fVar11 = (float)ofRandom(5.0f);
                      iVar1 = (int)fVar11;
                      iVar2 = enemy_count;
                      wave_pattern_seed = iVar1;
                      if (iVar2 == 0) {
                        enemy_count = 1;
                        iVar3 = 1;
                        iVar4 = iVar2;
                      }
                      else {
                        iVar4 = -1;
                        iVar3 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar7 = iVar3;
                            if (enemies[(long)iVar3].active == 0) {
                              iVar7 = iVar2;
                              iVar4 = iVar3;
                            }
                            iVar3 = iVar7 + 1;
                          } while (iVar3 < iVar2);
                          iVar3 = iVar2;
                        }
                        if (!(iVar4 != -1)) {
                          enemy_count = iVar2 + 1;
                          iVar3 = iVar2 + 1;
                          iVar4 = iVar2;
                        }
                      }
                      enemies[(long)iVar4].field0 = iVar1 % 5;
                      enemies[(long)iVar4].distance = 4000;
                      enemies[(long)iVar4].width = 200;
                      enemies[(long)iVar4].fieldc = 0;
                      enemies[(long)iVar4].active = 1;
                      iVar2 = (iVar1 + 1) % 5;
                      if (iVar3 == 0) {
                        enemy_count = 1;
                        iVar4 = 1;
                        iVar7 = iVar3;
                      }
                      else {
                        iVar7 = -1;
                        iVar4 = 0;
                        if (0 < iVar3) {
                          do {
                            iVar8 = iVar4;
                            if (enemies[(long)iVar4].active == 0) {
                              iVar8 = iVar3;
                              iVar7 = iVar4;
                            }
                            iVar4 = iVar8 + 1;
                          } while (iVar4 < iVar3);
                          iVar4 = iVar3;
                        }
                        if (!(iVar7 != -1)) {
                          enemy_count = iVar3 + 1;
                          iVar4 = iVar3 + 1;
                          iVar7 = iVar3;
                        }
                      }
                      enemies[(long)iVar7].field0 = iVar2;
                      enemies[(long)iVar7].distance = 4000;
                      enemies[(long)iVar7].width = 200;
                      enemies[(long)iVar7].fieldc = 0;
                      enemies[(long)iVar7].active = 1;
                      iVar3 = (iVar1 + 2) % 5;
                      if (iVar4 == 0) {
                        enemy_count = 1;
                        iVar7 = 1;
                        iVar8 = iVar4;
                      }
                      else {
                        iVar8 = -1;
                        iVar7 = 0;
                        if (0 < iVar4) {
                          do {
                            iVar10 = iVar7;
                            if (enemies[(long)iVar7].active == 0) {
                              iVar10 = iVar4;
                              iVar8 = iVar7;
                            }
                            iVar7 = iVar10 + 1;
                          } while (iVar7 < iVar4);
                          iVar7 = iVar4;
                        }
                        if (!(iVar8 != -1)) {
                          enemy_count = iVar4 + 1;
                          iVar7 = iVar4 + 1;
                          iVar8 = iVar4;
                        }
                      }
                      enemies[(long)iVar8].field0 = iVar3;
                      enemies[(long)iVar8].distance = 4000;
                      enemies[(long)iVar8].width = 200;
                      enemies[(long)iVar8].fieldc = 0;
                      enemies[(long)iVar8].active = 1;
                      iVar4 = (iVar1 + 4) % 5;
                      if (iVar7 == 0) {
                        enemy_count = 1;
                        iVar8 = 1;
                        iVar10 = iVar7;
                      }
                      else {
                        iVar10 = -1;
                        iVar8 = 0;
                        if (0 < iVar7) {
                          do {
                            iVar6 = iVar8;
                            if (enemies[(long)iVar8].active == 0) {
                              iVar6 = iVar7;
                              iVar10 = iVar8;
                            }
                            iVar8 = iVar6 + 1;
                          } while (iVar8 < iVar7);
                          iVar8 = iVar7;
                        }
                        if (!(iVar10 != -1)) {
                          enemy_count = iVar7 + 1;
                          iVar8 = iVar7 + 1;
                          iVar10 = iVar7;
                        }
                      }
                      enemies[(long)iVar10].field0 = iVar4;
                      enemies[(long)iVar10].distance = 4000;
                      enemies[(long)iVar10].width = 200;
                      enemies[(long)iVar10].fieldc = 0;
                      enemies[(long)iVar10].active = 1;
                      if (iVar8 == 0) {
                        enemy_count = 1;
                        iVar7 = 1;
                        iVar10 = iVar8;
                      }
                      else {
                        iVar10 = -1;
                        iVar7 = 0;
                        if (0 < iVar8) {
                          do {
                            iVar6 = iVar7;
                            if (enemies[(long)iVar7].active == 0) {
                              iVar6 = iVar8;
                              iVar10 = iVar7;
                            }
                            iVar7 = iVar6 + 1;
                          } while (iVar7 < iVar8);
                          iVar7 = iVar8;
                        }
                        if (!(iVar10 != -1)) {
                          enemy_count = iVar8 + 1;
                          iVar7 = iVar8 + 1;
                          iVar10 = iVar8;
                        }
                      }
                      enemies[(long)iVar10].field0 = iVar2;
                      enemies[(long)iVar10].distance = 5000;
                      enemies[(long)iVar10].width = 200;
                      enemies[(long)iVar10].fieldc = 0;
                      enemies[(long)iVar10].active = 1;
                      if (iVar7 == 0) {
                        enemy_count = 1;
                        iVar8 = 1;
                        iVar10 = iVar7;
                      }
                      else {
                        iVar10 = -1;
                        iVar8 = 0;
                        if (0 < iVar7) {
                          do {
                            iVar6 = iVar8;
                            if (enemies[(long)iVar8].active == 0) {
                              iVar6 = iVar7;
                              iVar10 = iVar8;
                            }
                            iVar8 = iVar6 + 1;
                          } while (iVar8 < iVar7);
                          iVar8 = iVar7;
                        }
                        if (!(iVar10 != -1)) {
                          enemy_count = iVar7 + 1;
                          iVar8 = iVar7 + 1;
                          iVar10 = iVar7;
                        }
                      }
                      enemies[(long)iVar10].field0 = iVar3;
                      enemies[(long)iVar10].distance = 5000;
                      enemies[(long)iVar10].width = 200;
                      enemies[(long)iVar10].fieldc = 0;
                      enemies[(long)iVar10].active = 1;
                      if (iVar8 == 0) {
                        enemy_count = 1;
                        iVar7 = 1;
                        iVar10 = iVar8;
                      }
                      else {
                        iVar10 = -1;
                        iVar7 = 0;
                        if (0 < iVar8) {
                          do {
                            iVar6 = iVar7;
                            if (enemies[(long)iVar7].active == 0) {
                              iVar6 = iVar8;
                              iVar10 = iVar7;
                            }
                            iVar7 = iVar6 + 1;
                          } while (iVar7 < iVar8);
                          iVar7 = iVar8;
                        }
                        if (!(iVar10 != -1)) {
                          enemy_count = iVar8 + 1;
                          iVar7 = iVar8 + 1;
                          iVar10 = iVar8;
                        }
                      }
                      enemies[(long)iVar10].field0 = (iVar1 + 3) % 5;
                      enemies[(long)iVar10].distance = 5000;
                      enemies[(long)iVar10].width = 200;
                      enemies[(long)iVar10].fieldc = 0;
                      enemies[(long)iVar10].active = 1;
                      if (iVar7 == 0) {
                        enemy_count = 1;
                        iVar8 = 1;
                        iVar10 = iVar7;
                      }
                      else {
                        iVar10 = -1;
                        iVar8 = 0;
                        if (0 < iVar7) {
                          do {
                            iVar6 = iVar8;
                            if (enemies[(long)iVar8].active == 0) {
                              iVar6 = iVar7;
                              iVar10 = iVar8;
                            }
                            iVar8 = iVar6 + 1;
                          } while (iVar8 < iVar7);
                          iVar8 = iVar7;
                        }
                        if (!(iVar10 != -1)) {
                          enemy_count = iVar7 + 1;
                          iVar8 = iVar7 + 1;
                          iVar10 = iVar7;
                        }
                      }
                      enemies[(long)iVar10].field0 = iVar4;
                      enemies[(long)iVar10].distance = 5000;
                      enemies[(long)iVar10].width = 200;
                      enemies[(long)iVar10].fieldc = 0;
                      enemies[(long)iVar10].active = 1;
                      if (iVar8 == 0) {
                        enemy_count = 1;
                        iVar7 = 1;
                        iVar10 = iVar8;
                      }
                      else {
                        iVar10 = -1;
                        iVar7 = 0;
                        if (0 < iVar8) {
                          do {
                            iVar6 = iVar7;
                            if (enemies[(long)iVar7].active == 0) {
                              iVar6 = iVar8;
                              iVar10 = iVar7;
                            }
                            iVar7 = iVar6 + 1;
                          } while (iVar7 < iVar8);
                          iVar7 = iVar8;
                        }
                        if (!(iVar10 != -1)) {
                          enemy_count = iVar8 + 1;
                          iVar7 = iVar8 + 1;
                          iVar10 = iVar8;
                        }
                      }
                      enemies[(long)iVar10].field0 = iVar1 % 5;
                      enemies[(long)iVar10].distance = 6000;
                      enemies[(long)iVar10].width = 200;
                      enemies[(long)iVar10].fieldc = 0;
                      enemies[(long)iVar10].active = 1;
                      if (iVar7 == 0) {
                        enemy_count = 1;
                        iVar1 = 1;
                        iVar8 = iVar7;
                      }
                      else {
                        iVar8 = -1;
                        iVar1 = 0;
                        if (0 < iVar7) {
                          do {
                            iVar10 = iVar1;
                            if (enemies[(long)iVar1].active == 0) {
                              iVar10 = iVar7;
                              iVar8 = iVar1;
                            }
                            iVar1 = iVar10 + 1;
                          } while (iVar1 < iVar7);
                          iVar1 = iVar7;
                        }
                        if (!(iVar8 != -1)) {
                          enemy_count = iVar7 + 1;
                          iVar1 = iVar7 + 1;
                          iVar8 = iVar7;
                        }
                      }
                      enemies[(long)iVar8].field0 = iVar2;
                      enemies[(long)iVar8].distance = 6000;
                      enemies[(long)iVar8].width = 200;
                      enemies[(long)iVar8].fieldc = 0;
                      enemies[(long)iVar8].active = 1;
                      if (iVar1 == 0) {
                        enemy_count = 1;
                        iVar2 = 1;
                        iVar7 = iVar1;
                      }
                      else {
                        iVar7 = -1;
                        iVar2 = 0;
                        if (0 < iVar1) {
                          do {
                            iVar8 = iVar2;
                            if (enemies[(long)iVar2].active == 0) {
                              iVar8 = iVar1;
                              iVar7 = iVar2;
                            }
                            iVar2 = iVar8 + 1;
                          } while (iVar2 < iVar1);
                          iVar2 = iVar1;
                        }
                        if (!(iVar7 != -1)) {
                          enemy_count = iVar1 + 1;
                          iVar2 = iVar1 + 1;
                          iVar7 = iVar1;
                        }
                      }
                      enemies[(long)iVar7].field0 = iVar3;
                      enemies[(long)iVar7].distance = 6000;
                      enemies[(long)iVar7].width = 200;
                      enemies[(long)iVar7].fieldc = 0;
                      enemies[(long)iVar7].active = 1;
                      if (iVar2 == 0) {
                        enemy_count = 1;
                        iVar1 = iVar2;
                      }
                      else {
                        iVar1 = -1;
                        iVar3 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar7 = iVar3;
                            if (enemies[(long)iVar3].active == 0) {
                              iVar7 = iVar2;
                              iVar1 = iVar3;
                            }
                            iVar3 = iVar7 + 1;
                          } while (iVar3 < iVar2);
                        }
                        if (!(iVar1 != -1)) {
                          enemy_count = iVar2 + 1;
                          iVar1 = iVar2;
                        }
                      }
                      enemies[(long)iVar1].field0 = iVar4;
                      enemies[(long)iVar1].distance = 6000;
                      enemies[(long)iVar1].width = 200;
                      enemies[(long)iVar1].fieldc = 0;
                      enemies[(long)iVar1].active = 1;
                      wave_delay = 0xa0;
                      wave_delay = (wave_delay * 0x14) / field_2878;
                      return;
                    }
                    fVar11 = (float)ofRandom(5.0f);
                    iVar1 = (int)fVar11;
                    iVar2 = enemy_count;
                    wave_pattern_seed = iVar1;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      iVar3 = 1;
                      iVar4 = iVar2;
                    }
                    else {
                      iVar4 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar7 = iVar3;
                          if (enemies[(long)iVar3].active == 0) {
                            iVar7 = iVar2;
                            iVar4 = iVar3;
                          }
                          iVar3 = iVar7 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                      }
                      if (!(iVar4 != -1)) {
                        enemy_count = iVar2 + 1;
                        iVar3 = iVar2 + 1;
                        iVar4 = iVar2;
                      }
                    }
                    enemies[(long)iVar4].field0 = iVar1 % 5;
                    enemies[(long)iVar4].distance = 4000;
                    enemies[(long)iVar4].width = 200;
                    enemies[(long)iVar4].fieldc = 0;
                    enemies[(long)iVar4].active = 1;
                    if (iVar3 == 0) {
                      enemy_count = 1;
                      iVar2 = 1;
                      iVar4 = iVar3;
                    }
                    else {
                      iVar4 = -1;
                      iVar2 = 0;
                      if (0 < iVar3) {
                        do {
                          iVar7 = iVar2;
                          if (enemies[(long)iVar2].active == 0) {
                            iVar7 = iVar3;
                            iVar4 = iVar2;
                          }
                          iVar2 = iVar7 + 1;
                        } while (iVar2 < iVar3);
                        iVar2 = iVar3;
                      }
                      if (!(iVar4 != -1)) {
                        enemy_count = iVar3 + 1;
                        iVar2 = iVar3 + 1;
                        iVar4 = iVar3;
                      }
                    }
                    enemies[(long)iVar4].field0 = (iVar1 + 1) % 5;
                    enemies[(long)iVar4].distance = 4000;
                    enemies[(long)iVar4].width = 200;
                    enemies[(long)iVar4].fieldc = 0;
                    enemies[(long)iVar4].active = 1;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      iVar3 = 1;
                      iVar4 = iVar2;
                    }
                    else {
                      iVar4 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar7 = iVar3;
                          if (enemies[(long)iVar3].active == 0) {
                            iVar7 = iVar2;
                            iVar4 = iVar3;
                          }
                          iVar3 = iVar7 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                      }
                      if (!(iVar4 != -1)) {
                        enemy_count = iVar2 + 1;
                        iVar3 = iVar2 + 1;
                        iVar4 = iVar2;
                      }
                    }
                    enemies[(long)iVar4].field0 = (iVar1 + 2) % 5;
                    enemies[(long)iVar4].distance = 4000;
                    enemies[(long)iVar4].width = 200;
                    enemies[(long)iVar4].fieldc = 0;
                    enemies[(long)iVar4].active = 1;
                    iVar1 = (iVar1 + 4) % 5;
                    iVar2 = iVar3;
                    if (iVar3 == 0) {
                      enemy_count = 1;
                      goto LAB_0041b378;
                    }
                    iVar2 = -1;
                    iVar4 = 0;
                    if (0 < iVar3) {
                      do {
                        iVar7 = iVar4;
                        if (enemies[(long)iVar4].active == 0) {
                          iVar7 = iVar3;
                          iVar2 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar3);
                      goto LAB_0041b36c;
                    }
                  }
                  goto LAB_0042bc28;
                }
                fVar11 = (float)ofRandom(5.0f);
                iVar1 = (int)fVar11;
                iVar2 = enemy_count;
                wave_pattern_seed = iVar1;
                if (iVar2 == 0) {
                  enemy_count = 1;
                  lVar9 = 0;
                  iVar3 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      if (enemies[(long)iVar3].active == 0) {
                        lVar9 = (long)iVar3;
                        iVar3 = iVar2;
                      }
                      iVar3 = iVar3 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                  }
                  if (!((int)lVar9 != -1)) {
                    iVar3 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    enemy_count = iVar3;
                  }
                }
                enemies[lVar9].field0 = iVar1;
                enemies[lVar9].distance = 4000;
                enemies[lVar9].width = 200;
                enemies[lVar9].fieldc = 0;
                enemies[lVar9].active = 1;
                if (iVar3 == 0) {
                  enemy_count = 1;
                  lVar9 = 0;
                  iVar2 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar2 = 0;
                  if (0 < iVar3) {
                    do {
                      if (enemies[(long)iVar2].active == 0) {
                        lVar9 = (long)iVar2;
                        iVar2 = iVar3;
                      }
                      iVar2 = iVar2 + 1;
                    } while (iVar2 < iVar3);
                    iVar2 = iVar3;
                  }
                  if (!((int)lVar9 != -1)) {
                    iVar2 = iVar3 + 1;
                    lVar9 = (long)iVar3;
                    enemy_count = iVar2;
                  }
                }
                enemies[lVar9].field0 = iVar1;
                enemies[lVar9].distance = 0x1130;
                enemies[lVar9].width = 200;
                enemies[lVar9].fieldc = 0;
                enemies[lVar9].active = 1;
                iVar1 = (iVar1 + 3) % 5;
                if (iVar2 == 0) {
                  enemy_count = 1;
                  lVar9 = 0;
                  iVar3 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      if (enemies[(long)iVar3].active == 0) {
                        lVar9 = (long)iVar3;
                        iVar3 = iVar2;
                      }
                      iVar3 = iVar3 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                  }
                  if (!((int)lVar9 != -1)) {
                    iVar3 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    enemy_count = iVar3;
                  }
                }
                enemies[lVar9].field0 = iVar1;
                enemies[lVar9].distance = 4000;
                enemies[lVar9].width = 200;
                enemies[lVar9].fieldc = 0;
                enemies[lVar9].active = 1;
                iVar2 = iVar3;
                if (iVar3 == 0) goto LAB_0042b2b0;
                iVar2 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar4;
                    if (enemies[(long)iVar4].active == 0) {
                      iVar7 = iVar3;
                      iVar2 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar3);
                  goto LAB_0042b284;
                }
                goto LAB_0042bc1a;
              }
              fVar11 = (float)ofRandom(2.0f);
              iVar2 = (int)fVar11;
              wave_pattern_seed = iVar2;
              if (iVar2 == 0) {
                fVar11 = (float)ofRandom(6.0f);
                iVar1 = (int)fVar11;
                iVar2 = enemy_count;
                wave_pattern_seed = iVar1;
                if (iVar2 == 0) {
                  enemy_count = 1;
                  lVar9 = 0;
                  iVar3 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      if (enemies[(long)iVar3].active == 0) {
                        lVar9 = (long)iVar3;
                        iVar3 = iVar2;
                      }
                      iVar3 = iVar3 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                  }
                  if (!((int)lVar9 != -1)) {
                    iVar3 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    enemy_count = iVar3;
                  }
                }
                enemies[lVar9].field0 = iVar1 % 6;
                enemies[lVar9].distance = 4000;
                enemies[lVar9].width = 200;
                enemies[lVar9].fieldc = 0;
                enemies[lVar9].active = 1;
                iVar1 = (iVar1 + 3) % 6;
                iVar2 = iVar3;
                if (iVar3 == 0) {
                  enemy_count = 1;
                  goto LAB_0041b378;
                }
                iVar2 = -1;
                iVar4 = 0;
                if (iVar3 < 1) goto LAB_0042bc28;
                do {
                  iVar7 = iVar4;
                  if (enemies[(long)iVar4].active == 0) {
                    iVar7 = iVar3;
                    iVar2 = iVar4;
                  }
                  iVar4 = iVar7 + 1;
                } while (iVar4 < iVar3);
LAB_0041b36c:
                if (iVar2 == -1) goto LAB_0042bc28;
                goto LAB_0041b378;
              }
              if (iVar2 != 1) {
                wave_delay = (wave_delay * 0x14) / field_2878;
                return;
              }
              fVar11 = (float)ofRandom(6.0f);
              iVar1 = (int)fVar11;
              iVar2 = enemy_count;
              wave_pattern_seed = iVar1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1 % 6;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar2].active == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar2 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar2;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 1) % 6;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar1 = (iVar1 + 2) % 6;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  if ((int)lVar9 != -1) goto LAB_0041b383;
                }
                lVar9 = (long)iVar2;
                enemy_count = iVar2 + 1;
              }
            }
LAB_0041b383:
            pgVar5 = &enemies[lVar9];
            pgVar5->field0 = iVar1;
          }
          pgVar5->distance = 4000;
          pgVar5->width = 200;
          pgVar5->fieldc = 0;
          pgVar5->active = 1;
          wave_delay = 0x3c;
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        if (param_1 == 0x1f6) {
          fVar11 = (float)ofRandom(3.0f);
          iVar1 = (int)fVar11;
          iVar2 = enemy_count;
          wave_pattern_seed = iVar1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar3].active == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar2;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar2);
              iVar3 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar3 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar3;
            }
          }
          enemies[lVar9].field0 = iVar1 % 3;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 0xc80;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar2 = (iVar1 + 1) % 3;
          if (iVar3 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar3 + 1;
              lVar9 = (long)iVar3;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar1 = (iVar1 + 2) % 3;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar3].active == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar4;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar4);
              iVar3 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar3 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar3;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar3 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar3 + 1;
              lVar9 = (long)iVar3;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar3].active == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar4;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar4);
              iVar3 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar3 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar3;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar3 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar3 + 1;
              lVar9 = (long)iVar3;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 0x1900;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar4 == 0) {
            enemy_count = 1;
            iVar2 = iVar4;
          }
          else {
            iVar2 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                iVar7 = iVar3;
                if (enemies[(long)iVar3].active == 0) {
                  iVar7 = iVar4;
                  iVar2 = iVar3;
                }
                iVar3 = iVar7 + 1;
              } while (iVar3 < iVar4);
            }
            if (!(iVar2 != -1)) {
              enemy_count = iVar4 + 1;
              iVar2 = iVar4;
            }
          }
          enemies[(long)iVar2].field0 = iVar1;
          enemies[(long)iVar2].distance = 7000;
          enemies[(long)iVar2].width = 200;
          enemies[(long)iVar2].fieldc = 0;
          enemies[(long)iVar2].active = 1;
          wave_delay = 300;
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        if (0x1f6 < param_1) {
          if (param_1 == 0x259) {
            iVar2 = enemy_count;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 0;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 0;
            enemies[lVar9].distance = 0x1036;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 0;
            enemies[lVar9].distance = 0x10cc;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 0;
            enemies[lVar9].distance = 0x1162;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 0;
            enemies[lVar9].distance = 0x11f8;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 0;
            enemies[lVar9].distance = 0x128e;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 0;
            enemies[lVar9].distance = 0x1324;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 0;
            enemies[lVar9].distance = 0x13ba;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 0;
            enemies[lVar9].distance = 0x1450;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 0;
            enemies[lVar9].distance = 0x14e6;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 3;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 3;
            enemies[lVar9].distance = 0x1036;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 3;
            enemies[lVar9].distance = 0x10cc;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 3;
            enemies[lVar9].distance = 0x1162;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 3;
            enemies[lVar9].distance = 0x11f8;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 3;
            enemies[lVar9].distance = 0x128e;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 3;
            enemies[lVar9].distance = 0x1324;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 3;
            enemies[lVar9].distance = 0x13ba;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 3;
            enemies[lVar9].distance = 0x1450;
            enemies[lVar9].width = 100;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              iVar2 = iVar1;
            }
            else {
              iVar2 = -1;
              iVar3 = 0;
              if (0 < iVar1) {
                do {
                  iVar4 = iVar3;
                  if (enemies[(long)iVar3].active == 0) {
                    iVar4 = iVar1;
                    iVar2 = iVar3;
                  }
                  iVar3 = iVar4 + 1;
                } while (iVar3 < iVar1);
              }
              if (!(iVar2 != -1)) {
                enemy_count = iVar1 + 1;
                iVar2 = iVar1;
              }
            }
            enemies[(long)iVar2].field0 = 3;
            enemies[(long)iVar2].distance = 0x14e6;
            enemies[(long)iVar2].width = 100;
            enemies[(long)iVar2].fieldc = 0;
            enemies[(long)iVar2].active = 1;
            wave_delay = 0x78;
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          if (0x259 < param_1) {
            if (param_1 == 1000) {
              iVar2 = enemy_count;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar1 = 1;
              }
              else {
                lVar9 = -1;
                iVar1 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar1].active == 0) {
                      lVar9 = (long)iVar1;
                      iVar1 = iVar2;
                    }
                    iVar1 = iVar1 + 1;
                  } while (iVar1 < iVar2);
                  iVar1 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar1 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar1;
                }
              }
              enemies[lVar9].field0 = 0;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 5000;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar1 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar1) {
                  do {
                    if (enemies[(long)iVar2].active == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar1;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar1);
                  iVar2 = iVar1;
                }
                if (!((int)lVar9 != -1)) {
                  iVar2 = iVar1 + 1;
                  lVar9 = (long)iVar1;
                  enemy_count = iVar2;
                }
              }
              enemies[lVar9].field0 = 1;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 5000;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar1 = 1;
              }
              else {
                lVar9 = -1;
                iVar1 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar1].active == 0) {
                      lVar9 = (long)iVar1;
                      iVar1 = iVar2;
                    }
                    iVar1 = iVar1 + 1;
                  } while (iVar1 < iVar2);
                  iVar1 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar1 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar1;
                }
              }
              enemies[lVar9].field0 = 2;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 5000;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar1 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar1) {
                  do {
                    if (enemies[(long)iVar2].active == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar1;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar1);
                  iVar2 = iVar1;
                }
                if (!((int)lVar9 != -1)) {
                  iVar2 = iVar1 + 1;
                  lVar9 = (long)iVar1;
                  enemy_count = iVar2;
                }
              }
              enemies[lVar9].field0 = 3;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 5000;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar1 = 1;
              }
              else {
                lVar9 = -1;
                iVar1 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar1].active == 0) {
                      lVar9 = (long)iVar1;
                      iVar1 = iVar2;
                    }
                    iVar1 = iVar1 + 1;
                  } while (iVar1 < iVar2);
                  iVar1 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar1 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar1;
                }
              }
              enemies[lVar9].field0 = 4;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 5000;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar1 == 0) {
                enemy_count = 1;
                iVar2 = iVar1;
              }
              else {
                iVar2 = -1;
                iVar3 = 0;
                if (0 < iVar1) {
                  do {
                    iVar4 = iVar3;
                    if (enemies[(long)iVar3].active == 0) {
                      iVar4 = iVar1;
                      iVar2 = iVar3;
                    }
                    iVar3 = iVar4 + 1;
                  } while (iVar3 < iVar1);
                }
                if (!(iVar2 != -1)) {
                  enemy_count = iVar1 + 1;
                  iVar2 = iVar1;
                }
              }
              enemies[(long)iVar2].field0 = 5;
              enemies[(long)iVar2].distance = 4000;
              enemies[(long)iVar2].width = 5000;
              enemies[(long)iVar2].fieldc = 0;
              enemies[(long)iVar2].active = 1;
              wave_delay = 0x4b0;
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            if (param_1 != 0x3e9) {
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            iVar2 = enemy_count;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 0;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 1;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 2;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 3;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 4;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
              }
              if (!((int)lVar9 != -1)) {
                lVar9 = (long)iVar1;
                enemy_count = iVar1 + 1;
              }
            }
            enemies[lVar9].field0 = 5;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            wave_delay = 0x32;
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          if (param_1 != 600) {
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          iVar2 = enemy_count;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 400;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 400;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 4;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 400;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 400;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 400;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            iVar2 = iVar1;
          }
          else {
            iVar2 = -1;
            iVar3 = 0;
            if (0 < iVar1) {
              do {
                iVar4 = iVar3;
                if (enemies[(long)iVar3].active == 0) {
                  iVar4 = iVar1;
                  iVar2 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar1);
            }
            if (!(iVar2 != -1)) {
              enemy_count = iVar1 + 1;
              iVar2 = iVar1;
            }
          }
          pgVar5 = &enemies[(long)iVar2];
          pgVar5->field0 = 4;
          pgVar5->distance = 0x1450;
          pgVar5->width = 400;
          pgVar5->fieldc = 0;
          pgVar5->active = 1;
          wave_delay = 0x78;
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        if (param_1 == 0x197) {
          iVar2 = enemy_count;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 0x15;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 1;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 1;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 3;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 4;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 1;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 3;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 4;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 0x15e0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 1;
          enemies[lVar9].distance = 0x15e0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 0x15e0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 3;
          enemies[lVar9].distance = 0x15e0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            iVar2 = iVar1;
          }
          else {
            iVar2 = -1;
            iVar3 = 0;
            if (0 < iVar1) {
              do {
                iVar4 = iVar3;
                if (enemies[(long)iVar3].active == 0) {
                  iVar4 = iVar1;
                  iVar2 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar1);
            }
            if (!(iVar2 != -1)) {
              enemy_count = iVar1 + 1;
              iVar2 = iVar1;
            }
          }
          pgVar5 = &enemies[(long)iVar2];
          pgVar5->field0 = 4;
        }
        else {
          if (0x197 < param_1) {
            if (param_1 == 500) {
              fVar11 = (float)ofRandom(5.0f);
              iVar1 = (int)fVar11;
              iVar2 = enemy_count;
              wave_pattern_seed = iVar1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1 % 5;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 400;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar2].active == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar2 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar2;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 1) % 5;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar3 = (iVar1 + 2) % 5;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar4].active == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar2;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar2);
                  iVar4 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar4 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar4;
                }
              }
              enemies[lVar9].field0 = iVar3;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 400;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar4 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar4) {
                  do {
                    if (enemies[(long)iVar2].active == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar4;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar4);
                  iVar2 = iVar4;
                }
                if (!((int)lVar9 != -1)) {
                  iVar2 = iVar4 + 1;
                  lVar9 = (long)iVar4;
                  enemy_count = iVar2;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 3) % 5;
              enemies[lVar9].distance = 5000;
              enemies[lVar9].width = 400;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar4].active == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar2;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar2);
                  iVar4 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar4 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar4;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 4) % 5;
              enemies[lVar9].distance = 5000;
              enemies[lVar9].width = 400;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar4 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar4) {
                  do {
                    if (enemies[(long)iVar2].active == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar4;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar4);
                  iVar2 = iVar4;
                }
                if (!((int)lVar9 != -1)) {
                  iVar2 = iVar4 + 1;
                  lVar9 = (long)iVar4;
                  enemy_count = iVar2;
                }
              }
              enemies[lVar9].field0 = iVar3;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 400;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar2 == 0) {
                enemy_count = 1;
                iVar3 = iVar2;
              }
              else {
                iVar3 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    iVar7 = iVar4;
                    if (enemies[(long)iVar4].active == 0) {
                      iVar7 = iVar2;
                      iVar3 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar2);
                }
                if (!(iVar3 != -1)) {
                  enemy_count = iVar2 + 1;
                  iVar3 = iVar2;
                }
              }
              pgVar5 = &enemies[(long)iVar3];
              pgVar5->field0 = iVar1 % 5;
              pgVar5->distance = 0x1450;
              pgVar5->width = 400;
              pgVar5->fieldc = 0;
              pgVar5->active = 1;
              wave_delay = 0x78;
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            if (param_1 != 0x1f5) {
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            fVar11 = (float)ofRandom(100.0f);
            if ((int)fVar11 < 0x33) {
              fVar11 = (float)ofRandom(4.0f);
              iVar1 = (int)fVar11;
              iVar2 = enemy_count;
              wave_pattern_seed = iVar1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1 % 4;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar2 = (iVar1 + 3) % 4;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar4].active == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar3;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar4 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar4;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar4 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar4) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar4;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar4);
                  iVar3 = iVar4;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar4 + 1;
                  lVar9 = (long)iVar4;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 2) % 4;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar4].active == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar3;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar4 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar4;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 1) % 4;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 0x578;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar4 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar4) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar4;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar4);
                  iVar3 = iVar4;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar4 + 1;
                  lVar9 = (long)iVar4;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1 % 4;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 != 0) {
                lVar9 = -1;
                iVar1 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar1].active == 0) {
                      lVar9 = (long)iVar1;
                      iVar1 = iVar3;
                    }
                    iVar1 = iVar1 + 1;
                  } while (iVar1 < iVar3);
                  goto LAB_00427655;
                }
                goto LAB_0042d88e;
              }
LAB_0042ae30:
              enemy_count = 1;
              lVar9 = 0;
            }
            else {
              fVar11 = (float)ofRandom(4.0f);
              iVar1 = (int)fVar11;
              iVar2 = enemy_count;
              wave_pattern_seed = iVar1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1 % 4;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar2 = (iVar1 + 1) % 4;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar4].active == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar3;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar4 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar4;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar4 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar4) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar4;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar4);
                  iVar3 = iVar4;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar4 + 1;
                  lVar9 = (long)iVar4;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 2) % 4;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar4].active == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar3;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar4 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar4;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 3) % 4;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 0x578;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar4 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar4) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar4;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar4);
                  iVar3 = iVar4;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar4 + 1;
                  lVar9 = (long)iVar4;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1 % 4;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) goto LAB_0042ae30;
              lVar9 = -1;
              iVar1 = 0;
              if (iVar3 < 1) {
LAB_0042d88e:
                lVar9 = (long)iVar3;
                enemy_count = iVar3 + 1;
              }
              else {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar3;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar3);
LAB_00427655:
                if ((int)lVar9 == -1) goto LAB_0042d88e;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 0x16a8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            wave_delay = 0xa0;
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          if (param_1 != 0x196) {
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          iVar2 = enemy_count;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 0x15;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 1;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 1;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 3;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 1;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 3;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 0x15e0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 1;
          enemies[lVar9].distance = 0x15e0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 0x15e0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            iVar1 = iVar2;
          }
          else {
            iVar1 = -1;
            iVar3 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar3;
                if (enemies[(long)iVar3].active == 0) {
                  iVar4 = iVar2;
                  iVar1 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar2);
            }
            if (!(iVar1 != -1)) {
              enemy_count = iVar2 + 1;
              iVar1 = iVar2;
            }
          }
          pgVar5 = &enemies[(long)iVar1];
          pgVar5->field0 = 3;
        }
        pgVar5->distance = 0x15e0;
      }
      pgVar5->width = 200;
      pgVar5->fieldc = 0;
      pgVar5->active = 1;
      wave_delay = 5;
      field_5414 = 1;
      wave_delay = (wave_delay * 0x14) / field_2878;
      return;
    }
    if (param_1 == 0x6c) {
      fVar11 = (float)ofRandom(6.0f);
      iVar3 = (int)fVar11;
      wave_pattern_seed = iVar3;
      iVar2 = enemy_count;
      iVar1 = (iVar3 + 1) % 6;
      if (iVar2 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar4 = 1;
      }
      else {
        lVar9 = -1;
        iVar4 = 0;
        if (0 < iVar2) {
          do {
            if (enemies[(long)iVar4].active == 0) {
              lVar9 = (long)iVar4;
              iVar4 = iVar2;
            }
            iVar4 = iVar4 + 1;
          } while (iVar4 < iVar2);
          iVar4 = iVar2;
        }
        if (!((int)lVar9 != -1)) {
          iVar4 = iVar2 + 1;
          lVar9 = (long)iVar2;
          enemy_count = iVar4;
        }
      }
      enemies[lVar9].field0 = iVar1;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar2 = (iVar3 + 2) % 6;
      if (iVar4 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar7 = 1;
      }
      else {
        lVar9 = -1;
        iVar7 = 0;
        if (0 < iVar4) {
          do {
            if (enemies[(long)iVar7].active == 0) {
              lVar9 = (long)iVar7;
              iVar7 = iVar4;
            }
            iVar7 = iVar7 + 1;
          } while (iVar7 < iVar4);
          iVar7 = iVar4;
        }
        if (!((int)lVar9 != -1)) {
          iVar7 = iVar4 + 1;
          lVar9 = (long)iVar4;
          enemy_count = iVar7;
        }
      }
      enemies[lVar9].field0 = iVar2;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar4 = (iVar3 + 3) % 6;
      if (iVar7 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar8 = 1;
      }
      else {
        lVar9 = -1;
        iVar8 = 0;
        if (0 < iVar7) {
          do {
            if (enemies[(long)iVar8].active == 0) {
              lVar9 = (long)iVar8;
              iVar8 = iVar7;
            }
            iVar8 = iVar8 + 1;
          } while (iVar8 < iVar7);
          iVar8 = iVar7;
        }
        if (!((int)lVar9 != -1)) {
          iVar8 = iVar7 + 1;
          lVar9 = (long)iVar7;
          enemy_count = iVar8;
        }
      }
      enemies[lVar9].field0 = iVar4;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar7 = (iVar3 + 4) % 6;
      if (iVar8 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar8) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar8;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar8);
          iVar10 = iVar8;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar8 + 1;
          lVar9 = (long)iVar8;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar7;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar8 = (iVar3 + 5) % 6;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar6].active == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar6;
        }
      }
      enemies[lVar9].field0 = iVar8;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar6 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar3 % 6;
      enemies[lVar9].distance = 0x12c0;
      enemies[lVar9].width = 0x960;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar3].active == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar10;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar10);
          iVar3 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar3 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar3;
        }
      }
      enemies[lVar9].field0 = iVar1;
      enemies[lVar9].distance = 0x12c0;
      enemies[lVar9].width = 600;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar3 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar3) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar3;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar3);
          iVar10 = iVar3;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar3 + 1;
          lVar9 = (long)iVar3;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar2;
      enemies[lVar9].distance = 5000;
      enemies[lVar9].width = 400;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar3].active == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar10;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar10);
          iVar3 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar3 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar3;
        }
      }
      enemies[lVar9].field0 = iVar7;
      enemies[lVar9].distance = 5000;
      enemies[lVar9].width = 400;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar3 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar3) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar3;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar3);
          iVar10 = iVar3;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar3 + 1;
          lVar9 = (long)iVar3;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar8;
      enemies[lVar9].distance = 0x12c0;
      enemies[lVar9].width = 600;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar3].active == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar10;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar10);
          iVar3 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar3 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar3;
        }
      }
      enemies[lVar9].field0 = iVar2;
      enemies[lVar9].distance = 6000;
      enemies[lVar9].width = 400;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar3 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar2 = 1;
      }
      else {
        lVar9 = -1;
        iVar2 = 0;
        if (0 < iVar3) {
          do {
            if (enemies[(long)iVar2].active == 0) {
              lVar9 = (long)iVar2;
              iVar2 = iVar3;
            }
            iVar2 = iVar2 + 1;
          } while (iVar2 < iVar3);
          iVar2 = iVar3;
        }
        if (!((int)lVar9 != -1)) {
          iVar2 = iVar3 + 1;
          lVar9 = (long)iVar3;
          enemy_count = iVar2;
        }
      }
      enemies[lVar9].field0 = iVar4;
      enemies[lVar9].distance = 0x16a8;
      enemies[lVar9].width = 1000;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar2 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar2) {
          do {
            if (enemies[(long)iVar3].active == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar2;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar2);
          iVar3 = iVar2;
        }
        if (!((int)lVar9 != -1)) {
          iVar3 = iVar2 + 1;
          lVar9 = (long)iVar2;
          enemy_count = iVar3;
        }
      }
      enemies[lVar9].field0 = iVar7;
      enemies[lVar9].distance = 6000;
      enemies[lVar9].width = 400;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar3 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar2 = 1;
      }
      else {
        lVar9 = -1;
        iVar2 = 0;
        if (0 < iVar3) {
          do {
            if (enemies[(long)iVar2].active == 0) {
              lVar9 = (long)iVar2;
              iVar2 = iVar3;
            }
            iVar2 = iVar2 + 1;
          } while (iVar2 < iVar3);
          iVar2 = iVar3;
        }
        if (!((int)lVar9 != -1)) {
          iVar2 = iVar3 + 1;
          lVar9 = (long)iVar3;
          enemy_count = iVar2;
        }
      }
      enemies[lVar9].field0 = iVar1;
      enemies[lVar9].distance = 0x1a90;
      enemies[lVar9].width = 400;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar2 == 0) {
        enemy_count = 1;
        iVar1 = iVar2;
      }
      else {
        iVar1 = -1;
        iVar3 = 0;
        if (0 < iVar2) {
          do {
            iVar4 = iVar3;
            if (enemies[(long)iVar3].active == 0) {
              iVar4 = iVar2;
              iVar1 = iVar3;
            }
            iVar3 = iVar4 + 1;
          } while (iVar3 < iVar2);
        }
        if (!(iVar1 != -1)) {
          enemy_count = iVar2 + 1;
          iVar1 = iVar2;
        }
      }
      enemies[(long)iVar1].field0 = iVar8;
      enemies[(long)iVar1].distance = 0x1a90;
      enemies[(long)iVar1].width = 400;
      enemies[(long)iVar1].fieldc = 0;
      enemies[(long)iVar1].active = 1;
      wave_delay = 200;
      wave_delay = (wave_delay * 0x14) / field_2878;
      return;
    }
    if (param_1 < 0x6d) {
      if (param_1 == 0x67) {
        visual_pulse_trigger = 1;
        addenemy(0x16,-1000,1,0);
        fVar11 = (float)ofRandom(6.0f);
        wave_pattern_seed = (int)fVar11;
        addenemy((int)fVar11 % 6,0,0xdc0,0);
        addenemy((wave_pattern_seed + 3) % 6,0,0xdc0,0);
        addenemy((wave_pattern_seed + 1) % 6,0,300,0);
        addenemy((wave_pattern_seed + 2) % 6,800,300,0);
        addenemy((wave_pattern_seed + 1) % 6,0x640,300,0);
        addenemy((wave_pattern_seed + 2) % 6,0x960,300,0);
        addenemy((wave_pattern_seed + 1) % 6,0xc80,300,0);
        addenemy((wave_pattern_seed + 4) % 6,0,300,0);
        addenemy((wave_pattern_seed + 5) % 6,800,300,0);
        addenemy((wave_pattern_seed + 4) % 6,0x640,300,0);
        addenemy((wave_pattern_seed + 5) % 6,0x960,300,0);
        addenemy((wave_pattern_seed + 4) % 6,0xc80,300,0);
        wave_delay = 0xf0;
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      if (param_1 < 0x68) {
        if (param_1 == 100) {
          fVar11 = (float)ofRandom(6.0f);
          wave_pattern_seed = (int)fVar11;
          addenemy((int)fVar11 % 6,-1000,200,0);
          addenemy((wave_pattern_seed + 2) % 6,-1000,200,0);
          addenemy((wave_pattern_seed + 4) % 6,-1000,200,0);
          fVar11 = (float)ofRandom(6.0f);
          wave_pattern_seed = (int)fVar11;
          addenemy((int)fVar11 % 6,-2000,200,0);
          addenemy((wave_pattern_seed + 3) % 6,-2000,200,0);
          wave_delay = 0x32;
        }
        else if (param_1 < 0x65) {
          if (param_1 == 0) {
            fVar11 = (float)ofRandom(6.0f);
            wave_pattern_seed = (int)fVar11;
            addenemy(((int)fVar11 + 5) % 6,0,200,0);
            addenemy((wave_pattern_seed + 4) % 6,0,200,0);
            addenemy((wave_pattern_seed + 3) % 6,0,200,0);
            addenemy((wave_pattern_seed + 2) % 6,0,200,0);
            addenemy((wave_pattern_seed + 1) % 6,0,200,0);
            addenemy(wave_pattern_seed % 6,600,200,0);
            addenemy((wave_pattern_seed + 5) % 6,600,200,0);
            addenemy((wave_pattern_seed + 4) % 6,600,200,0);
            addenemy((wave_pattern_seed + 3) % 6,600,200,0);
            addenemy((wave_pattern_seed + 2) % 6,600,200,0);
            addenemy((wave_pattern_seed + 1) % 6,0x4b0,200,0);
            addenemy(wave_pattern_seed % 6,0x4b0,200,0);
            addenemy((wave_pattern_seed + 5) % 6,0x4b0,200,0);
            addenemy((wave_pattern_seed + 4) % 6,0x4b0,200,0);
            addenemy((wave_pattern_seed + 3) % 6,0x4b0,200,0);
            addenemy((wave_pattern_seed + 2) % 6,0x708,200,0);
            addenemy((wave_pattern_seed + 1) % 6,0x708,200,0);
            addenemy(wave_pattern_seed % 6,0x708,200,0);
            addenemy((wave_pattern_seed + 5) % 6,0x708,200,0);
            addenemy((wave_pattern_seed + 4) % 6,0x708,200,0);
            addenemy((wave_pattern_seed + 3) % 6,0x960,200,0);
            addenemy((wave_pattern_seed + 2) % 6,0x960,200,0);
            addenemy((wave_pattern_seed + 1) % 6,0x960,200,0);
            addenemy(wave_pattern_seed % 6,0x960,200,0);
            addenemy((wave_pattern_seed + 5) % 6,0x960,200,0);
            addenemy((wave_pattern_seed + 4) % 6,3000,200,0);
            addenemy((wave_pattern_seed + 3) % 6,3000,200,0);
            addenemy((wave_pattern_seed + 2) % 6,3000,200,0);
            addenemy((wave_pattern_seed + 1) % 6,3000,200,0);
            addenemy(wave_pattern_seed % 6,3000,200,0);
            wave_delay = 200;
          }
        }
        else if (param_1 == 0x65) {
          fVar11 = (float)ofRandom(6.0f);
          wave_pattern_seed = (int)fVar11;
          addenemy((int)fVar11 % 6,0,200,0);
          addenemy((wave_pattern_seed + 1) % 6,0,200,0);
          addenemy((wave_pattern_seed + 2) % 6,0,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0,200,0);
          addenemy((wave_pattern_seed + 5) % 6,0,200,0);
          addenemy((wave_pattern_seed + 3) % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 5) % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 7) % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 8) % 6,0x4b0,200,0);
          addenemy(wave_pattern_seed % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 1) % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 2) % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 5) % 6,0x960,200,0);
          wave_delay = 200;
        }
        else if (param_1 == 0x66) {
          fVar11 = (float)ofRandom(6.0f);
          wave_pattern_seed = (int)fVar11;
          addenemy((int)fVar11 % 6,0,200,0);
          addenemy((wave_pattern_seed + 2) % 6,0,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0,200,0);
          addenemy((wave_pattern_seed + 1) % 6,600,200,0);
          addenemy((wave_pattern_seed + 3) % 6,600,200,0);
          addenemy((wave_pattern_seed + 5) % 6,600,200,0);
          addenemy(wave_pattern_seed % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 2) % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 1) % 6,0x708,200,0);
          addenemy((wave_pattern_seed + 3) % 6,0x708,200,0);
          addenemy((wave_pattern_seed + 5) % 6,0x708,200,0);
          addenemy(wave_pattern_seed % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 2) % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 1) % 6,0xc80,400,0);
          addenemy((wave_pattern_seed + 4) % 6,0xc80,400,0);
          wave_delay = 0xdc;
        }
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      if (param_1 == 0x69) {
        fVar11 = (float)ofRandom(6.0f);
        iVar3 = (int)fVar11;
        wave_pattern_seed = iVar3;
        iVar2 = enemy_count;
        iVar1 = (iVar3 + 1) % 6;
        if (iVar2 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar2) {
            do {
              if (enemies[(long)iVar4].active == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar2;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar2);
            iVar4 = iVar2;
          }
          if (!((int)lVar9 != -1)) {
            iVar4 = iVar2 + 1;
            lVar9 = (long)iVar2;
            enemy_count = iVar4;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar2 = (iVar3 + 2) % 6;
        if (iVar4 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar4 + 1;
            lVar9 = (long)iVar4;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 400;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar4 = (iVar3 + 3) % 6;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar8 = 1;
        }
        else {
          lVar9 = -1;
          iVar8 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar8].active == 0) {
                lVar9 = (long)iVar8;
                iVar8 = iVar7;
              }
              iVar8 = iVar8 + 1;
            } while (iVar8 < iVar7);
            iVar8 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar8 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar8;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 600;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar7 = (iVar3 + 4) % 6;
        if (iVar8 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar8) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar8;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar8);
            iVar10 = iVar8;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar8 + 1;
            lVar9 = (long)iVar8;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar7;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 800;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar8 = (iVar3 + 5) % 6;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 1000;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar3 % 6;
        enemies[lVar9].distance = 0x12c0;
        enemies[lVar9].width = 300;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 5000;
        enemies[lVar9].width = 300;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 300;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 0x1518;
        enemies[lVar9].width = 300;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar7;
        enemies[lVar9].distance = 0x15e0;
        enemies[lVar9].width = 300;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 300;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar3 % 6;
        enemies[lVar9].distance = 6000;
        enemies[lVar9].width = 300;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar3 = 1;
        }
        else {
          lVar9 = -1;
          iVar3 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar3].active == 0) {
                lVar9 = (long)iVar3;
                iVar3 = iVar10;
              }
              iVar3 = iVar3 + 1;
            } while (iVar3 < iVar10);
            iVar3 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar3 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar3;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x1838;
        enemies[lVar9].width = 0x44c;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar3 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar3) {
            do {
              if (enemies[(long)iVar1].active == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar3;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar3);
            iVar1 = iVar3;
          }
          if (!((int)lVar9 != -1)) {
            iVar1 = iVar3 + 1;
            lVar9 = (long)iVar3;
            enemy_count = iVar1;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 900;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              if (enemies[(long)iVar2].active == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar1;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
          }
          if (!((int)lVar9 != -1)) {
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            enemy_count = iVar2;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 0x19c8;
        enemies[lVar9].width = 700;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar2 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              if (enemies[(long)iVar1].active == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar2;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!((int)lVar9 != -1)) {
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            enemy_count = iVar1;
          }
        }
        enemies[lVar9].field0 = iVar7;
        enemies[lVar9].distance = 0x1a90;
        enemies[lVar9].width = 500;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          iVar2 = iVar1;
        }
        else {
          iVar2 = -1;
          iVar3 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar3;
              if (enemies[(long)iVar3].active == 0) {
                iVar4 = iVar1;
                iVar2 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar1);
          }
          if (!(iVar2 != -1)) {
            enemy_count = iVar1 + 1;
            iVar2 = iVar1;
          }
        }
        enemies[(long)iVar2].field0 = iVar8;
        enemies[(long)iVar2].distance = 7000;
        enemies[(long)iVar2].width = 300;
        enemies[(long)iVar2].fieldc = 0;
        enemies[(long)iVar2].active = 1;
        wave_delay = 300;
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      if (param_1 < 0x69) {
        visual_pulse_trigger = 1;
        addenemy(0x16,-1000,1,0);
        fVar11 = (float)ofRandom(6.0f);
        wave_pattern_seed = (int)fVar11;
        addenemy(((int)fVar11 + 1) % 6,0,200,0);
        addenemy((wave_pattern_seed + 2) % 6,0,200,0);
        addenemy((wave_pattern_seed + 3) % 6,0,200,0);
        addenemy((wave_pattern_seed + 4) % 6,0,200,0);
        addenemy((wave_pattern_seed + 5) % 6,0,0xbc2,0);
        addenemy(wave_pattern_seed % 6,0x578,200,0);
        addenemy((wave_pattern_seed + 1) % 6,0x578,200,0);
        iVar2 = wave_pattern_seed;
        iVar1 = enemy_count;
        iVar3 = (iVar2 + 2) % 6;
        if (iVar1 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar1) {
            do {
              if (enemies[(long)iVar4].active == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar1;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar1);
            iVar4 = iVar1;
          }
          if (!((int)lVar9 != -1)) {
            iVar4 = iVar1 + 1;
            lVar9 = (long)iVar1;
            enemy_count = iVar4;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x1518;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar1 = (iVar2 + 3) % 6;
        if (iVar4 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar4 + 1;
            lVar9 = (long)iVar4;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x1518;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar4].active == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar7;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar7);
            iVar4 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar4 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar4;
          }
        }
        enemies[lVar9].field0 = (iVar2 + 4) % 6;
        enemies[lVar9].distance = 0x1a90;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar4 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar4 + 1;
            lVar9 = (long)iVar4;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x1a90;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar1].active == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar7;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar7);
            iVar1 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar1 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar1;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x1a90;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          iVar3 = iVar1;
        }
        else {
          iVar3 = -1;
          iVar4 = 0;
          if (0 < iVar1) {
            do {
              iVar7 = iVar4;
              if (enemies[(long)iVar4].active == 0) {
                iVar7 = iVar1;
                iVar3 = iVar4;
              }
              iVar4 = iVar7 + 1;
            } while (iVar4 < iVar1);
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar1 + 1;
            iVar3 = iVar1;
          }
        }
        enemies[(long)iVar3].field0 = (iVar2 + 1) % 6;
        enemies[(long)iVar3].distance = 0x1a90;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        wave_delay = 0xf0;
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      if (param_1 == 0x6a) {
        fVar11 = (float)ofRandom(6.0f);
        iVar3 = (int)fVar11;
        wave_pattern_seed = iVar3;
        iVar2 = enemy_count;
        iVar1 = (iVar3 + 5) % 6;
        if (iVar2 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar2) {
            do {
              if (enemies[(long)iVar4].active == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar2;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar2);
            iVar4 = iVar2;
          }
          if (!((int)lVar9 != -1)) {
            iVar4 = iVar2 + 1;
            lVar9 = (long)iVar2;
            enemy_count = iVar4;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar2 = (iVar3 + 4) % 6;
        if (iVar4 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar4 + 1;
            lVar9 = (long)iVar4;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 0x15e;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar4 = (iVar3 + 3) % 6;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar8 = 1;
        }
        else {
          lVar9 = -1;
          iVar8 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar8].active == 0) {
                lVar9 = (long)iVar8;
                iVar8 = iVar7;
              }
              iVar8 = iVar8 + 1;
            } while (iVar8 < iVar7);
            iVar8 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar8 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar8;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 600;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar7 = (iVar3 + 2) % 6;
        if (iVar8 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar8) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar8;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar8);
            iVar10 = iVar8;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar8 + 1;
            lVar9 = (long)iVar8;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar7;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 0x2ee;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar8 = (iVar3 + 1) % 6;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 900;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar3 % 6;
        enemies[lVar9].distance = 0x128e;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x1324;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 0x13ba;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar7;
        enemies[lVar9].distance = 0x14e6;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 0x157c;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar3 % 6;
        enemies[lVar9].distance = 0x1612;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar3 = 1;
        }
        else {
          lVar9 = -1;
          iVar3 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar3].active == 0) {
                lVar9 = (long)iVar3;
                iVar3 = iVar10;
              }
              iVar3 = iVar3 + 1;
            } while (iVar3 < iVar10);
            iVar3 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar3 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar3;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 0x38e;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar3 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar3) {
            do {
              if (enemies[(long)iVar1].active == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar3;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar3);
            iVar1 = iVar3;
          }
          if (!((int)lVar9 != -1)) {
            iVar1 = iVar3 + 1;
            lVar9 = (long)iVar3;
            enemy_count = iVar1;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 0x173e;
        enemies[lVar9].width = 0x2f8;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              if (enemies[(long)iVar2].active == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar1;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
          }
          if (!((int)lVar9 != -1)) {
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            enemy_count = iVar2;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 0x17d4;
        enemies[lVar9].width = 0x262;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar2 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              if (enemies[(long)iVar1].active == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar2;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!((int)lVar9 != -1)) {
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            enemy_count = iVar1;
          }
        }
        enemies[lVar9].field0 = iVar7;
        enemies[lVar9].distance = 0x186a;
        enemies[lVar9].width = 0x1c2;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          iVar2 = iVar1;
        }
        else {
          iVar2 = -1;
          iVar3 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar3;
              if (enemies[(long)iVar3].active == 0) {
                iVar4 = iVar1;
                iVar2 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar1);
          }
          if (!(iVar2 != -1)) {
            enemy_count = iVar1 + 1;
            iVar2 = iVar1;
          }
        }
        enemies[(long)iVar2].field0 = iVar8;
        enemies[(long)iVar2].distance = 0x1900;
        enemies[(long)iVar2].width = 300;
        enemies[(long)iVar2].fieldc = 0;
        enemies[(long)iVar2].active = 1;
        wave_delay = 200;
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      if (param_1 != 0x6b) {
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      fVar11 = (float)ofRandom(6.0f);
      iVar3 = (int)fVar11;
      wave_pattern_seed = iVar3;
      iVar2 = enemy_count;
      iVar1 = (iVar3 + 1) % 6;
      if (iVar2 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar4 = 1;
      }
      else {
        lVar9 = -1;
        iVar4 = 0;
        if (0 < iVar2) {
          do {
            if (enemies[(long)iVar4].active == 0) {
              lVar9 = (long)iVar4;
              iVar4 = iVar2;
            }
            iVar4 = iVar4 + 1;
          } while (iVar4 < iVar2);
          iVar4 = iVar2;
        }
        if (!((int)lVar9 != -1)) {
          iVar4 = iVar2 + 1;
          lVar9 = (long)iVar2;
          enemy_count = iVar4;
        }
      }
      enemies[lVar9].field0 = iVar1;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar2 = (iVar3 + 2) % 6;
      if (iVar4 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar7 = 1;
      }
      else {
        lVar9 = -1;
        iVar7 = 0;
        if (0 < iVar4) {
          do {
            if (enemies[(long)iVar7].active == 0) {
              lVar9 = (long)iVar7;
              iVar7 = iVar4;
            }
            iVar7 = iVar7 + 1;
          } while (iVar7 < iVar4);
          iVar7 = iVar4;
        }
        if (!((int)lVar9 != -1)) {
          iVar7 = iVar4 + 1;
          lVar9 = (long)iVar4;
          enemy_count = iVar7;
        }
      }
      enemies[lVar9].field0 = iVar2;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 800;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar7 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar4 = 1;
      }
      else {
        lVar9 = -1;
        iVar4 = 0;
        if (0 < iVar7) {
          do {
            if (enemies[(long)iVar4].active == 0) {
              lVar9 = (long)iVar4;
              iVar4 = iVar7;
            }
            iVar4 = iVar4 + 1;
          } while (iVar4 < iVar7);
          iVar4 = iVar7;
        }
        if (!((int)lVar9 != -1)) {
          iVar4 = iVar7 + 1;
          lVar9 = (long)iVar7;
          enemy_count = iVar4;
        }
      }
      enemies[lVar9].field0 = (iVar3 + 3) % 6;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 0x578;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar7 = (iVar3 + 4) % 6;
      if (iVar4 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar8 = 1;
      }
      else {
        lVar9 = -1;
        iVar8 = 0;
        if (0 < iVar4) {
          do {
            if (enemies[(long)iVar8].active == 0) {
              lVar9 = (long)iVar8;
              iVar8 = iVar4;
            }
            iVar8 = iVar8 + 1;
          } while (iVar8 < iVar4);
          iVar8 = iVar4;
        }
        if (!((int)lVar9 != -1)) {
          iVar8 = iVar4 + 1;
          lVar9 = (long)iVar4;
          enemy_count = iVar8;
        }
      }
      enemies[lVar9].field0 = iVar7;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 800;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar4 = (iVar3 + 5) % 6;
      if (iVar8 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar8) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar8;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar8);
          iVar10 = iVar8;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar8 + 1;
          lVar9 = (long)iVar8;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar4;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar8 = 1;
      }
      else {
        lVar9 = -1;
        iVar8 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar8].active == 0) {
              lVar9 = (long)iVar8;
              iVar8 = iVar10;
            }
            iVar8 = iVar8 + 1;
          } while (iVar8 < iVar10);
          iVar8 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar8 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar8;
        }
      }
      enemies[lVar9].field0 = iVar3 % 6;
      enemies[lVar9].distance = 5000;
      enemies[lVar9].width = 0x708;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar8 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar8) {
          do {
            if (enemies[(long)iVar3].active == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar8;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar8);
          iVar3 = iVar8;
        }
        if (!((int)lVar9 != -1)) {
          iVar3 = iVar8 + 1;
          lVar9 = (long)iVar8;
          enemy_count = iVar3;
        }
      }
      enemies[lVar9].field0 = iVar1;
      enemies[lVar9].distance = 0x1518;
      enemies[lVar9].width = 0x640;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar3 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar1 = 1;
      }
      else {
        lVar9 = -1;
        iVar1 = 0;
        if (0 < iVar3) {
          do {
            if (enemies[(long)iVar1].active == 0) {
              lVar9 = (long)iVar1;
              iVar1 = iVar3;
            }
            iVar1 = iVar1 + 1;
          } while (iVar1 < iVar3);
          iVar1 = iVar3;
        }
        if (!((int)lVar9 != -1)) {
          iVar1 = iVar3 + 1;
          lVar9 = (long)iVar3;
          enemy_count = iVar1;
        }
      }
      enemies[lVar9].field0 = iVar4;
      enemies[lVar9].distance = 0x1518;
      enemies[lVar9].width = 0x640;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar1 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar1) {
          do {
            if (enemies[(long)iVar3].active == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar1;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar1);
          iVar3 = iVar1;
        }
        if (!((int)lVar9 != -1)) {
          iVar3 = iVar1 + 1;
          lVar9 = (long)iVar1;
          enemy_count = iVar3;
        }
      }
      enemies[lVar9].field0 = iVar2;
      enemies[lVar9].distance = 6000;
      enemies[lVar9].width = 800;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar3 == 0) {
        enemy_count = 1;
        iVar2 = iVar3;
      }
      else {
        iVar2 = -1;
        iVar1 = 0;
        if (0 < iVar3) {
          do {
            iVar4 = iVar1;
            if (enemies[(long)iVar1].active == 0) {
              iVar4 = iVar3;
              iVar2 = iVar1;
            }
            iVar1 = iVar4 + 1;
          } while (iVar1 < iVar3);
        }
        if (!(iVar2 != -1)) {
          enemy_count = iVar3 + 1;
          iVar2 = iVar3;
        }
      }
      enemies[(long)iVar2].field0 = iVar7;
      enemies[(long)iVar2].distance = 6000;
      enemies[(long)iVar2].width = 800;
      enemies[(long)iVar2].fieldc = 0;
      enemies[(long)iVar2].active = 1;
      wave_delay = 200;
      wave_delay = (wave_delay * 0x14) / field_2878;
      return;
    }
    if (param_1 == 0x71) {
      iVar2 = enemy_count;
      visual_pulse_trigger = 1;
      if (iVar2 == 0) {
        enemy_count = 1;
        lVar9 = 0;
      }
      else {
        lVar9 = -1;
        iVar1 = 0;
        if (0 < iVar2) {
          do {
            if (enemies[(long)iVar1].active == 0) {
              lVar9 = (long)iVar1;
              iVar1 = iVar2;
            }
            iVar1 = iVar1 + 1;
          } while (iVar1 < iVar2);
        }
        if (!((int)lVar9 != -1)) {
          lVar9 = (long)iVar2;
          enemy_count = iVar2 + 1;
        }
      }
      fVar11 = 6.0f;
      enemies[lVar9].field0 = 0x16;
      enemies[lVar9].distance = 3000;
      enemies[lVar9].width = 1;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      fVar11 = (float)ofRandom(fVar11);
      iVar1 = (int)fVar11;
      wave_pattern_seed = iVar1;
      iVar2 = enemy_count;
      iVar3 = (iVar1 + 5) % 6;
      if (iVar2 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar4 = 1;
      }
      else {
        lVar9 = -1;
        iVar4 = 0;
        if (0 < iVar2) {
          do {
            if (enemies[(long)iVar4].active == 0) {
              lVar9 = (long)iVar4;
              iVar4 = iVar2;
            }
            iVar4 = iVar4 + 1;
          } while (iVar4 < iVar2);
          iVar4 = iVar2;
        }
        if (!((int)lVar9 != -1)) {
          iVar4 = iVar2 + 1;
          lVar9 = (long)iVar2;
          enemy_count = iVar4;
        }
      }
      enemies[lVar9].field0 = iVar3;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar2 = (iVar1 + 4) % 6;
      if (iVar4 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar7 = 1;
      }
      else {
        lVar9 = -1;
        iVar7 = 0;
        if (0 < iVar4) {
          do {
            if (enemies[(long)iVar7].active == 0) {
              lVar9 = (long)iVar7;
              iVar7 = iVar4;
            }
            iVar7 = iVar7 + 1;
          } while (iVar7 < iVar4);
          iVar7 = iVar4;
        }
        if (!((int)lVar9 != -1)) {
          iVar7 = iVar4 + 1;
          lVar9 = (long)iVar4;
          enemy_count = iVar7;
        }
      }
      enemies[lVar9].field0 = iVar2;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar4 = (iVar1 + 3) % 6;
      if (iVar7 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar8 = 1;
      }
      else {
        lVar9 = -1;
        iVar8 = 0;
        if (0 < iVar7) {
          do {
            if (enemies[(long)iVar8].active == 0) {
              lVar9 = (long)iVar8;
              iVar8 = iVar7;
            }
            iVar8 = iVar8 + 1;
          } while (iVar8 < iVar7);
          iVar8 = iVar7;
        }
        if (!((int)lVar9 != -1)) {
          iVar8 = iVar7 + 1;
          lVar9 = (long)iVar7;
          enemy_count = iVar8;
        }
      }
      enemies[lVar9].field0 = iVar4;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar7 = (iVar1 + 2) % 6;
      if (iVar8 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar8) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar8;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar8);
          iVar10 = iVar8;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar8 + 1;
          lVar9 = (long)iVar8;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar7;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar8 = (iVar1 + 1) % 6;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar6].active == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar6;
        }
      }
      enemies[lVar9].field0 = iVar8;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar1 = iVar1 % 6;
      if (iVar6 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar1;
      enemies[lVar9].distance = 0x11f8;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar6].active == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar6;
        }
      }
      enemies[lVar9].field0 = iVar3;
      enemies[lVar9].distance = 0x11f8;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar6 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar2;
      enemies[lVar9].distance = 0x11f8;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar6].active == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar6;
        }
      }
      enemies[lVar9].field0 = iVar4;
      enemies[lVar9].distance = 0x11f8;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar6 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar7;
      enemies[lVar9].distance = 0x11f8;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar6].active == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar6;
        }
      }
      enemies[lVar9].field0 = iVar8;
      enemies[lVar9].distance = 0x1450;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar6 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar1;
      enemies[lVar9].distance = 0x1450;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar6].active == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar6;
        }
      }
      enemies[lVar9].field0 = iVar3;
      enemies[lVar9].distance = 0x1450;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar6 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar2;
      enemies[lVar9].distance = 0x1450;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar6].active == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar6;
        }
      }
      enemies[lVar9].field0 = iVar4;
      enemies[lVar9].distance = 0x1450;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar6 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar7;
      enemies[lVar9].distance = 0x16a8;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar6].active == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar6;
        }
      }
      enemies[lVar9].field0 = iVar8;
      enemies[lVar9].distance = 0x16a8;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar6 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar1;
      enemies[lVar9].distance = 0x16a8;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar6].active == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar6;
        }
      }
      enemies[lVar9].field0 = iVar3;
      enemies[lVar9].distance = 0x16a8;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar6 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar2;
      enemies[lVar9].distance = 0x16a8;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar6].active == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar6;
        }
      }
      enemies[lVar9].field0 = iVar4;
      enemies[lVar9].distance = 0x1900;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar6 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar7;
      enemies[lVar9].distance = 0x1900;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar6].active == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar6;
        }
      }
      enemies[lVar9].field0 = iVar8;
      enemies[lVar9].distance = 0x1900;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar6 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar1;
      enemies[lVar9].distance = 0x1900;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar6].active == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar6;
        }
      }
      enemies[lVar9].field0 = iVar3;
      enemies[lVar9].distance = 0x1900;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar6 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar6) {
          do {
            if (enemies[(long)iVar3].active == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar6;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar6);
          iVar3 = iVar6;
        }
        if (!((int)lVar9 != -1)) {
          iVar3 = iVar6 + 1;
          lVar9 = (long)iVar6;
          enemy_count = iVar3;
        }
      }
      enemies[lVar9].field0 = iVar2;
      enemies[lVar9].distance = 7000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar3 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar2 = 1;
      }
      else {
        lVar9 = -1;
        iVar2 = 0;
        if (0 < iVar3) {
          do {
            if (enemies[(long)iVar2].active == 0) {
              lVar9 = (long)iVar2;
              iVar2 = iVar3;
            }
            iVar2 = iVar2 + 1;
          } while (iVar2 < iVar3);
          iVar2 = iVar3;
        }
        if (!((int)lVar9 != -1)) {
          iVar2 = iVar3 + 1;
          lVar9 = (long)iVar3;
          enemy_count = iVar2;
        }
      }
      enemies[lVar9].field0 = iVar4;
      enemies[lVar9].distance = 7000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar2 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar2) {
          do {
            if (enemies[(long)iVar3].active == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar2;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar2);
          iVar3 = iVar2;
        }
        if (!((int)lVar9 != -1)) {
          iVar3 = iVar2 + 1;
          lVar9 = (long)iVar2;
          enemy_count = iVar3;
        }
      }
      enemies[lVar9].field0 = iVar7;
      enemies[lVar9].distance = 7000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar3 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar2 = 1;
      }
      else {
        lVar9 = -1;
        iVar2 = 0;
        if (0 < iVar3) {
          do {
            if (enemies[(long)iVar2].active == 0) {
              lVar9 = (long)iVar2;
              iVar2 = iVar3;
            }
            iVar2 = iVar2 + 1;
          } while (iVar2 < iVar3);
          iVar2 = iVar3;
        }
        if (!((int)lVar9 != -1)) {
          iVar2 = iVar3 + 1;
          lVar9 = (long)iVar3;
          enemy_count = iVar2;
        }
      }
      enemies[lVar9].field0 = iVar8;
      enemies[lVar9].distance = 7000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar3 = iVar2;
      if (iVar2 == 0) {
LAB_0041c650:
        enemy_count = 1;
      }
      else {
        iVar3 = -1;
        iVar4 = 0;
        if (0 < iVar2) {
          do {
            iVar7 = iVar4;
            if (enemies[(long)iVar4].active == 0) {
              iVar7 = iVar2;
              iVar3 = iVar4;
            }
            iVar4 = iVar7 + 1;
          } while (iVar4 < iVar2);
LAB_0041c624:
        }
if (!(iVar3 != -1)) {
  LAB_00427aa0:
          iVar3 = iVar2;
          enemy_count = iVar3 + 1;
}
      }
      pgVar5 = &enemies[(long)iVar3];
      pgVar5->field0 = iVar1;
    }
    else {
      if (param_1 < 0x72) {
        if (param_1 == 0x6e) {
          fVar11 = (float)ofRandom(6.0f);
          iVar1 = (int)fVar11;
          wave_pattern_seed = iVar1;
          iVar2 = enemy_count;
          iVar3 = (iVar1 + 5) % 6;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar2;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar2);
              iVar4 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar2 = (iVar1 + 4) % 6;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar7 = 1;
          }
          else {
            lVar9 = -1;
            iVar7 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar7].active == 0) {
                  lVar9 = (long)iVar7;
                  iVar7 = iVar4;
                }
                iVar7 = iVar7 + 1;
              } while (iVar7 < iVar4);
              iVar7 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar7 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar7;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 600;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar4 = (iVar1 + 2) % 6;
          if (iVar7 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar8 = 1;
          }
          else {
            lVar9 = -1;
            iVar8 = 0;
            if (0 < iVar7) {
              do {
                if (enemies[(long)iVar8].active == 0) {
                  lVar9 = (long)iVar8;
                  iVar8 = iVar7;
                }
                iVar8 = iVar8 + 1;
              } while (iVar8 < iVar7);
              iVar8 = iVar7;
            }
            if (!((int)lVar9 != -1)) {
              iVar8 = iVar7 + 1;
              lVar9 = (long)iVar7;
              enemy_count = iVar8;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar7 = (iVar1 + 1) % 6;
          if (iVar8 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar8) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar8;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar8);
              iVar10 = iVar8;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar8 + 1;
              lVar9 = (long)iVar8;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 600;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar8 = iVar1 % 6;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar1 = (iVar1 + 3) % 6;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 0x1324;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 0x1324;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x157c;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x157c;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar6;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar6);
              iVar4 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar3].active == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar4;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar4);
              iVar3 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar3 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar3;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 0x17d4;
          enemies[lVar9].width = 600;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar3 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar3 + 1;
              lVar9 = (long)iVar3;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 0x17d4;
          enemies[lVar9].width = 600;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar4;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar4);
              iVar2 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x1900;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar3 = iVar2;
          if (iVar2 == 0) goto LAB_0041daa0;
          iVar3 = -1;
          iVar4 = 0;
          if (iVar2 < 1) {
LAB_0042ae5e:
            iVar3 = iVar2;
            enemy_count = iVar3 + 1;
          }
          else {
            do {
              iVar7 = iVar4;
              if (enemies[(long)iVar4].active == 0) {
                iVar7 = iVar2;
                iVar3 = iVar4;
              }
              iVar4 = iVar7 + 1;
            } while (iVar4 < iVar2);
LAB_0041da4c:
            if (iVar3 == -1) goto LAB_0042ae5e;
          }
        }
        else {
          if (0x6d < param_1) {
            if (param_1 != 0x6f) {
              if (param_1 != 0x70) {
                wave_delay = (wave_delay * 0x14) / field_2878;
                return;
              }
              iVar2 = enemy_count;
              visual_pulse_trigger = 1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
              }
              else {
                lVar9 = -1;
                iVar1 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar1].active == 0) {
                      lVar9 = (long)iVar1;
                      iVar1 = iVar2;
                    }
                    iVar1 = iVar1 + 1;
                  } while (iVar1 < iVar2);
                }
                if (!((int)lVar9 != -1)) {
                  lVar9 = (long)iVar2;
                  enemy_count = iVar2 + 1;
                }
              }
              fVar11 = 6.0f;
              enemies[lVar9].field0 = 0x16;
              enemies[lVar9].distance = 3000;
              enemies[lVar9].width = 1;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              fVar11 = (float)ofRandom(fVar11);
              iVar1 = (int)fVar11;
              wave_pattern_seed = iVar1;
              iVar2 = enemy_count;
              iVar3 = (iVar1 + 1) % 6;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar4].active == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar2;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar2);
                  iVar4 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar4 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar4;
                }
              }
              enemies[lVar9].field0 = iVar3;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar2 = (iVar1 + 2) % 6;
              if (iVar4 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar7 = 1;
              }
              else {
                lVar9 = -1;
                iVar7 = 0;
                if (0 < iVar4) {
                  do {
                    if (enemies[(long)iVar7].active == 0) {
                      lVar9 = (long)iVar7;
                      iVar7 = iVar4;
                    }
                    iVar7 = iVar7 + 1;
                  } while (iVar7 < iVar4);
                  iVar7 = iVar4;
                }
                if (!((int)lVar9 != -1)) {
                  iVar7 = iVar4 + 1;
                  lVar9 = (long)iVar4;
                  enemy_count = iVar7;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar4 = (iVar1 + 3) % 6;
              if (iVar7 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar8 = 1;
              }
              else {
                lVar9 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    if (enemies[(long)iVar8].active == 0) {
                      lVar9 = (long)iVar8;
                      iVar8 = iVar7;
                    }
                    iVar8 = iVar8 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                }
                if (!((int)lVar9 != -1)) {
                  iVar8 = iVar7 + 1;
                  lVar9 = (long)iVar7;
                  enemy_count = iVar8;
                }
              }
              enemies[lVar9].field0 = iVar4;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar7 = (iVar1 + 4) % 6;
              if (iVar8 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar8) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar8;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar8);
                  iVar10 = iVar8;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar8 + 1;
                  lVar9 = (long)iVar8;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar7;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar8 = (iVar1 + 5) % 6;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar8;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar1 = iVar1 % 6;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar1;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar3;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar4;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar7;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar8;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar1;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar3;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar4;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar7;
              enemies[lVar9].distance = 0x16a8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar8;
              enemies[lVar9].distance = 0x16a8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar1;
              enemies[lVar9].distance = 0x16a8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar3;
              enemies[lVar9].distance = 0x16a8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 0x16a8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar4;
              enemies[lVar9].distance = 0x1900;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar7;
              enemies[lVar9].distance = 0x1900;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar8;
              enemies[lVar9].distance = 0x1900;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar1;
              enemies[lVar9].distance = 0x1900;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar3;
              enemies[lVar9].distance = 0x1900;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar6;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar6);
                  iVar3 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 7000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar2].active == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar2 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar2;
                }
              }
              enemies[lVar9].field0 = iVar4;
              enemies[lVar9].distance = 7000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar7;
              enemies[lVar9].distance = 7000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar2].active == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar2 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar2;
                }
              }
              enemies[lVar9].field0 = iVar8;
              enemies[lVar9].distance = 7000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar3 = iVar2;
              if (iVar2 == 0) goto LAB_0041c650;
              iVar3 = -1;
              iVar4 = 0;
              if (0 < iVar2) {
                do {
                  iVar7 = iVar4;
                  if (enemies[(long)iVar4].active == 0) {
                    iVar7 = iVar2;
                    iVar3 = iVar4;
                  }
                  iVar4 = iVar7 + 1;
                } while (iVar4 < iVar2);
                goto LAB_0041c624;
              }
              goto LAB_00427aa0;
            }
            iVar2 = enemy_count;
            visual_pulse_trigger = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
              }
              if (!((int)lVar9 != -1)) {
                lVar9 = (long)iVar2;
                enemy_count = iVar2 + 1;
              }
            }
            fVar11 = 6.0f;
            enemies[lVar9].field0 = 0x16;
            enemies[lVar9].distance = 3000;
            enemies[lVar9].width = 1;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            fVar11 = (float)ofRandom(fVar11);
            iVar1 = (int)fVar11;
            wave_pattern_seed = iVar1;
            iVar2 = enemy_count;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar3 = 1;
            }
            else {
              lVar9 = -1;
              iVar3 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar3].active == 0) {
                    lVar9 = (long)iVar3;
                    iVar3 = iVar2;
                  }
                  iVar3 = iVar3 + 1;
                } while (iVar3 < iVar2);
                iVar3 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar3 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar3;
              }
            }
            enemies[lVar9].field0 = (iVar1 + 4) % 6;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 0xc80;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar2 = (iVar1 + 5) % 6;
            if (iVar3 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar4 = 1;
            }
            else {
              lVar9 = -1;
              iVar4 = 0;
              if (0 < iVar3) {
                do {
                  if (enemies[(long)iVar4].active == 0) {
                    lVar9 = (long)iVar4;
                    iVar4 = iVar3;
                  }
                  iVar4 = iVar4 + 1;
                } while (iVar4 < iVar3);
                iVar4 = iVar3;
              }
              if (!((int)lVar9 != -1)) {
                iVar4 = iVar3 + 1;
                lVar9 = (long)iVar3;
                enemy_count = iVar4;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar3 = iVar1 % 6;
            if (iVar4 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar4) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar4;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar4);
                iVar7 = iVar4;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar4 + 1;
                lVar9 = (long)iVar4;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar3;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar4 = (iVar1 + 1) % 6;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar8].active == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar8 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar8;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar8 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar8 + 1;
                lVar9 = (long)iVar8;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 0x11f8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar8 = (iVar1 + 2) % 6;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar10].active == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar10 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar10;
              }
            }
            enemies[lVar9].field0 = iVar8;
            enemies[lVar9].distance = 0x11f8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar1 = (iVar1 + 3) % 6;
            if (iVar10 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar10) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar10;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar10);
                iVar7 = iVar10;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar10 + 1;
                lVar9 = (long)iVar10;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar1;
            enemies[lVar9].distance = 0x11f8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar10].active == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar10 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar10;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 0x1450;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar10 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar10) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar10;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar10);
                iVar7 = iVar10;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar10 + 1;
                lVar9 = (long)iVar10;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar3;
            enemies[lVar9].distance = 0x1450;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar10].active == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar10 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar10;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 0x1450;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar10 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar10) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar10;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar10);
                iVar7 = iVar10;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar10 + 1;
                lVar9 = (long)iVar10;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 0x16a8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar10].active == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar10 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar10;
              }
            }
            enemies[lVar9].field0 = iVar8;
            enemies[lVar9].distance = 0x16a8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar10 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar10) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar10;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar10);
                iVar7 = iVar10;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar10 + 1;
                lVar9 = (long)iVar10;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar1;
            enemies[lVar9].distance = 0x16a8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar10].active == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar10 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar10;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 0x1900;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar10 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar10) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar10;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar10);
                iVar2 = iVar10;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar10 + 1;
                lVar9 = (long)iVar10;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = iVar3;
            enemies[lVar9].distance = 0x1900;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar3 = 1;
            }
            else {
              lVar9 = -1;
              iVar3 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar3].active == 0) {
                    lVar9 = (long)iVar3;
                    iVar3 = iVar2;
                  }
                  iVar3 = iVar3 + 1;
                } while (iVar3 < iVar2);
                iVar3 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar3 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar3;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 0x1900;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar3 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar3) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar3;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar3);
                iVar7 = iVar3;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar3 + 1;
                lVar9 = (long)iVar3;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 7000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar7;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar7);
                iVar2 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = iVar8;
            enemies[lVar9].distance = 7000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar3 = iVar2;
            if (iVar2 != 0) {
              iVar3 = -1;
              iVar4 = 0;
              if (iVar2 < 1) goto LAB_00427aa0;
              do {
                iVar7 = iVar4;
                if (enemies[(long)iVar4].active == 0) {
                  iVar7 = iVar2;
                  iVar3 = iVar4;
                }
                iVar4 = iVar7 + 1;
              } while (iVar4 < iVar2);
              goto LAB_0041c624;
            }
            goto LAB_0041c650;
          }
          fVar11 = (float)ofRandom(6.0f);
          iVar1 = (int)fVar11;
          wave_pattern_seed = iVar1;
          iVar2 = enemy_count;
          iVar3 = (iVar1 + 1) % 6;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar2;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar2);
              iVar4 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar2 = (iVar1 + 2) % 6;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar7 = 1;
          }
          else {
            lVar9 = -1;
            iVar7 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar7].active == 0) {
                  lVar9 = (long)iVar7;
                  iVar7 = iVar4;
                }
                iVar7 = iVar7 + 1;
              } while (iVar7 < iVar4);
              iVar7 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar7 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar7;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 600;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar4 = (iVar1 + 4) % 6;
          if (iVar7 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar8 = 1;
          }
          else {
            lVar9 = -1;
            iVar8 = 0;
            if (0 < iVar7) {
              do {
                if (enemies[(long)iVar8].active == 0) {
                  lVar9 = (long)iVar8;
                  iVar8 = iVar7;
                }
                iVar8 = iVar8 + 1;
              } while (iVar8 < iVar7);
              iVar8 = iVar7;
            }
            if (!((int)lVar9 != -1)) {
              iVar8 = iVar7 + 1;
              lVar9 = (long)iVar7;
              enemy_count = iVar8;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar7 = (iVar1 + 5) % 6;
          if (iVar8 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar8) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar8;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar8);
              iVar10 = iVar8;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar8 + 1;
              lVar9 = (long)iVar8;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 600;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar8 = iVar1 % 6;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar1 = (iVar1 + 3) % 6;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 0x1324;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 0x1324;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x157c;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x157c;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar6;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar6);
              iVar4 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar3].active == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar4;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar4);
              iVar3 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar3 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar3;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 0x17d4;
          enemies[lVar9].width = 600;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar3 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar3 + 1;
              lVar9 = (long)iVar3;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 0x17d4;
          enemies[lVar9].width = 600;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar4;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar4);
              iVar2 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x1900;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar3 = iVar2;
          if (iVar2 != 0) {
            iVar3 = -1;
            iVar4 = 0;
            if (0 < iVar2) {
              do {
                iVar7 = iVar4;
                if (enemies[(long)iVar4].active == 0) {
                  iVar7 = iVar2;
                  iVar3 = iVar4;
                }
                iVar4 = iVar7 + 1;
              } while (iVar4 < iVar2);
              goto LAB_0041da4c;
            }
            goto LAB_0042ae5e;
          }
LAB_0041daa0:
          enemy_count = 1;
        }
        enemies[(long)iVar3].field0 = iVar1;
        enemies[(long)iVar3].distance = 0x1900;
        enemies[(long)iVar3].width = 300;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        wave_delay = 0xb4;
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      if (param_1 == 0x79) {
        fVar11 = (float)ofRandom(6.0f);
        iVar3 = (int)fVar11;
        wave_pattern_seed = iVar3;
        iVar2 = enemy_count;
        iVar1 = (iVar3 + 1) % 6;
        if (iVar2 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar2) {
            do {
              if (enemies[(long)iVar4].active == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar2;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar2);
            iVar4 = iVar2;
          }
          if (!((int)lVar9 != -1)) {
            iVar4 = iVar2 + 1;
            lVar9 = (long)iVar2;
            enemy_count = iVar4;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar2 = (iVar3 + 2) % 6;
        if (iVar4 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar4 + 1;
            lVar9 = (long)iVar4;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar4 = (iVar3 + 4) % 6;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar8 = 1;
        }
        else {
          lVar9 = -1;
          iVar8 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar8].active == 0) {
                lVar9 = (long)iVar8;
                iVar8 = iVar7;
              }
              iVar8 = iVar8 + 1;
            } while (iVar8 < iVar7);
            iVar8 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar8 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar8;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar7 = (iVar3 + 5) % 6;
        if (iVar8 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar8) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar8;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar8);
            iVar10 = iVar8;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar8 + 1;
            lVar9 = (long)iVar8;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar7;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar8 = iVar3 % 6;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 0x11f8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 0x11f8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar3 = (iVar3 + 3) % 6;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x11f8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar7;
        enemies[lVar9].distance = 0x11f8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar7;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar2].active == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar10;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar10);
            iVar2 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar2 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar2;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar2 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar2) {
            do {
              if (enemies[(long)iVar10].active == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar2;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar2);
            iVar10 = iVar2;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar2 + 1;
            lVar9 = (long)iVar2;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar7;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar2].active == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar10;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar10);
            iVar2 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar2 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar2;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 7000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar2 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar2) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar2;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar2);
            iVar7 = iVar2;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar2 + 1;
            lVar9 = (long)iVar2;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 7000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar2].active == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar7;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar7);
            iVar2 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar2 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar2;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 7000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar1 = iVar2;
        if (iVar2 != 0) {
          iVar1 = -1;
          iVar3 = 0;
          if (0 < iVar2) {
            do {
              iVar7 = iVar3;
              if (enemies[(long)iVar3].active == 0) {
                iVar7 = iVar2;
                iVar1 = iVar3;
              }
              iVar3 = iVar7 + 1;
            } while (iVar3 < iVar2);
            goto LAB_0041976c;
          }
          goto LAB_0042ae50;
        }
LAB_0041b640:
        enemy_count = 1;
      }
      else {
        if (0x79 < param_1) {
          if (param_1 == 0x7b) {
            fVar11 = (float)ofRandom(6.0f);
            iVar1 = (int)fVar11;
            iVar2 = enemy_count;
            wave_pattern_seed = iVar1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar3 = 1;
            }
            else {
              lVar9 = -1;
              iVar3 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar3].active == 0) {
                    lVar9 = (long)iVar3;
                    iVar3 = iVar2;
                  }
                  iVar3 = iVar3 + 1;
                } while (iVar3 < iVar2);
                iVar3 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar3 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar3;
              }
            }
            enemies[lVar9].field0 = iVar1 % 6;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 0x1518;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar3 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar3) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar3;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar3);
                iVar2 = iVar3;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar3 + 1;
                lVar9 = (long)iVar3;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = (iVar1 + 5) % 6;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 0x1518;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar3 = (iVar1 + 1) % 6;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar4 = 1;
            }
            else {
              lVar9 = -1;
              iVar4 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar4].active == 0) {
                    lVar9 = (long)iVar4;
                    iVar4 = iVar2;
                  }
                  iVar4 = iVar4 + 1;
                } while (iVar4 < iVar2);
                iVar4 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar4 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar4;
              }
            }
            enemies[lVar9].field0 = iVar3;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar2 = (iVar1 + 2) % 6;
            if (iVar4 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar4) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar4;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar4);
                iVar7 = iVar4;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar4 + 1;
                lVar9 = (long)iVar4;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar4 = (iVar1 + 3) % 6;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar8].active == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar8 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar8;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar8 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar8 + 1;
                lVar9 = (long)iVar8;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 0x1450;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar8].active == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar8 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar8;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 0x1450;
            enemies[lVar9].width = 400;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar1 = (iVar1 + 4) % 6;
            if (iVar8 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar8 + 1;
                lVar9 = (long)iVar8;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar1;
            enemies[lVar9].distance = 0x1450;
            enemies[lVar9].width = 600;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar8].active == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar8 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar8;
              }
            }
            enemies[lVar9].field0 = iVar3;
            enemies[lVar9].distance = 0x1900;
            enemies[lVar9].width = 600;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar8 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar8 + 1;
                lVar9 = (long)iVar8;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 0x1900;
            enemies[lVar9].width = 400;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar8].active == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar8 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar8;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 0x1900;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar8 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar8 + 1;
                lVar9 = (long)iVar8;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 0x1db0;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar8].active == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar8 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar8;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 0x1db0;
            enemies[lVar9].width = 400;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar8 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar8 + 1;
                lVar9 = (long)iVar8;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar1;
            enemies[lVar9].distance = 0x1db0;
            enemies[lVar9].width = 600;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar7;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar7);
                iVar1 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = iVar3;
            enemies[lVar9].distance = 0x2260;
            enemies[lVar9].width = 600;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar3 = 1;
            }
            else {
              lVar9 = -1;
              iVar3 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar3].active == 0) {
                    lVar9 = (long)iVar3;
                    iVar3 = iVar1;
                  }
                  iVar3 = iVar3 + 1;
                } while (iVar3 < iVar1);
                iVar3 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar3 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar3;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 0x2260;
            enemies[lVar9].width = 400;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar3 == 0) {
              enemy_count = 1;
              iVar2 = iVar3;
            }
            else {
              iVar2 = -1;
              iVar1 = 0;
              if (0 < iVar3) {
                do {
                  iVar7 = iVar1;
                  if (enemies[(long)iVar1].active == 0) {
                    iVar7 = iVar3;
                    iVar2 = iVar1;
                  }
                  iVar1 = iVar7 + 1;
                } while (iVar1 < iVar3);
              }
              if (!(iVar2 != -1)) {
                enemy_count = iVar3 + 1;
                iVar2 = iVar3;
              }
            }
            enemies[(long)iVar2].field0 = iVar4;
            enemies[(long)iVar2].distance = 0x2260;
            enemies[(long)iVar2].width = 200;
            enemies[(long)iVar2].fieldc = 0;
            enemies[(long)iVar2].active = 1;
            wave_delay = 0x15e;
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          if (param_1 != 0x7d) {
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          fVar11 = (float)ofRandom(6.0f);
          iVar1 = (int)fVar11;
          wave_pattern_seed = iVar1;
          iVar2 = enemy_count;
          iVar3 = (iVar1 + 1) % 6;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar2;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar2);
              iVar4 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar2 = (iVar1 + 2) % 6;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar7 = 1;
          }
          else {
            lVar9 = -1;
            iVar7 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar7].active == 0) {
                  lVar9 = (long)iVar7;
                  iVar7 = iVar4;
                }
                iVar7 = iVar7 + 1;
              } while (iVar7 < iVar4);
              iVar7 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar7 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar7;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar4 = (iVar1 + 4) % 6;
          if (iVar7 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar8 = 1;
          }
          else {
            lVar9 = -1;
            iVar8 = 0;
            if (0 < iVar7) {
              do {
                if (enemies[(long)iVar8].active == 0) {
                  lVar9 = (long)iVar8;
                  iVar8 = iVar7;
                }
                iVar8 = iVar8 + 1;
              } while (iVar8 < iVar7);
              iVar8 = iVar7;
            }
            if (!((int)lVar9 != -1)) {
              iVar8 = iVar7 + 1;
              lVar9 = (long)iVar7;
              enemy_count = iVar8;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar7 = (iVar1 + 5) % 6;
          if (iVar8 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar8) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar8;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar8);
              iVar10 = iVar8;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar8 + 1;
              lVar9 = (long)iVar8;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar8 = iVar1 % 6;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar1 = (iVar1 + 3) % 6;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 0x1900;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar3].active == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar6;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar6);
              iVar3 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar3 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar3;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 0x1900;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar3 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar3) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar3;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar3);
              iVar10 = iVar3;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar3 + 1;
              lVar9 = (long)iVar3;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 0x1900;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar3].active == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar10;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar10);
              iVar3 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar3 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar3;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 0x1900;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar3 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar3 + 1;
              lVar9 = (long)iVar3;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 7000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar3].active == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar4;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar4);
              iVar3 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar3 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar3;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 7000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar3 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar3) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar3;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar3);
              iVar2 = iVar3;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar3 + 1;
              lVar9 = (long)iVar3;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 7000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            iVar1 = iVar2;
          }
          else {
            iVar1 = -1;
            iVar3 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar3;
                if (enemies[(long)iVar3].active == 0) {
                  iVar4 = iVar2;
                  iVar1 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar2);
            }
            if (!(iVar1 != -1)) {
              enemy_count = iVar2 + 1;
              iVar1 = iVar2;
            }
          }
          enemies[(long)iVar1].field0 = iVar7;
          enemies[(long)iVar1].distance = 7000;
          enemies[(long)iVar1].width = 200;
          enemies[(long)iVar1].fieldc = 0;
          enemies[(long)iVar1].active = 1;
          wave_delay = 0xdc;
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        if (param_1 != 0x78) {
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        fVar11 = (float)ofRandom(6.0f);
        iVar1 = (int)fVar11;
        wave_pattern_seed = iVar1;
        iVar2 = enemy_count;
        iVar3 = (iVar1 + 1) % 6;
        if (iVar2 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar2) {
            do {
              if (enemies[(long)iVar4].active == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar2;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar2);
            iVar4 = iVar2;
          }
          if (!((int)lVar9 != -1)) {
            iVar4 = iVar2 + 1;
            lVar9 = (long)iVar2;
            enemy_count = iVar4;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar2 = (iVar1 + 2) % 6;
        if (iVar4 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar4 + 1;
            lVar9 = (long)iVar4;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar8 = (iVar1 + 4) % 6;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar4].active == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar7;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar7);
            iVar10 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar4 = (iVar1 + 5) % 6;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar10;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar10);
            iVar7 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar10 = iVar1 % 6;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar10;
        enemies[lVar9].distance = 0x11f8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x11f8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar1 = (iVar1 + 3) % 6;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x11f8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 0x11f8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar10;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar10;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar3 = 1;
        }
        else {
          lVar9 = -1;
          iVar3 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar3].active == 0) {
                lVar9 = (long)iVar3;
                iVar3 = iVar7;
              }
              iVar3 = iVar3 + 1;
            } while (iVar3 < iVar7);
            iVar3 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar3 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar3;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar3 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar3) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar3;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar3);
            iVar7 = iVar3;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar3 + 1;
            lVar9 = (long)iVar3;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar3 = 1;
        }
        else {
          lVar9 = -1;
          iVar3 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar3].active == 0) {
                lVar9 = (long)iVar3;
                iVar3 = iVar7;
              }
              iVar3 = iVar3 + 1;
            } while (iVar3 < iVar7);
            iVar3 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar3 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar3;
          }
        }
        enemies[lVar9].field0 = iVar10;
        enemies[lVar9].distance = 7000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar3 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar3) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar3;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar3);
            iVar7 = iVar3;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar3 + 1;
            lVar9 = (long)iVar3;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 7000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar2].active == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar7;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar7);
            iVar2 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar2 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar2;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 7000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar1 = iVar2;
        if (iVar2 == 0) goto LAB_0041b640;
        iVar1 = -1;
        iVar3 = 0;
        if (iVar2 < 1) {
LAB_0042ae50:
          iVar1 = iVar2;
          enemy_count = iVar1 + 1;
        }
        else {
          do {
            iVar7 = iVar3;
            if (enemies[(long)iVar3].active == 0) {
              iVar7 = iVar2;
              iVar1 = iVar3;
            }
            iVar3 = iVar7 + 1;
          } while (iVar3 < iVar2);
LAB_0041976c:
          if (iVar1 == -1) goto LAB_0042ae50;
        }
      }
      pgVar5 = &enemies[(long)iVar1];
      pgVar5->field0 = iVar4;
    }
    pgVar5->distance = 7000;
    pgVar5->width = 200;
    pgVar5->fieldc = 0;
    pgVar5->active = 1;
    wave_delay = 200;
    wave_delay = (wave_delay * 0x14) / field_2878;
    return;
  }
  fVar11 = (float)ofRandom(11.0f);
  iVar1 = (int)fVar11;
  iVar2 = enemy_count;
  wave_pattern_seed = iVar1;
  if (iVar1 < 4) {
    if (iVar2 == 0) {
      enemy_count = 1;
      lVar9 = 0;
      iVar3 = 1;
    }
    else {
      lVar9 = -1;
      iVar1 = 0;
      if (0 < iVar2) {
        do {
          if (enemies[(long)iVar1].active == 0) {
            lVar9 = (long)iVar1;
            iVar1 = iVar2;
          }
          iVar1 = iVar1 + 1;
        } while (iVar1 < iVar2);
        iVar3 = iVar2;
      }
      if (!((int)lVar9 != -1)) {
        iVar3 = iVar2 + 1;
        lVar9 = (long)iVar2;
        enemy_count = iVar3;
      }
    }
    enemies[lVar9].field0 = 0;
    enemies[lVar9].distance = 4000;
    enemies[lVar9].width = 200;
    enemies[lVar9].fieldc = 0;
    enemies[lVar9].active = 1;
    if (iVar3 == 0) {
      enemy_count = 1;
      lVar9 = 0;
      iVar1 = 1;
    }
    else {
      lVar9 = -1;
      iVar2 = 0;
      if (0 < iVar3) {
        do {
          if (enemies[(long)iVar2].active == 0) {
            lVar9 = (long)iVar2;
            iVar2 = iVar3;
          }
          iVar2 = iVar2 + 1;
        } while (iVar2 < iVar3);
        iVar1 = iVar3;
      }
      if (!((int)lVar9 != -1)) {
        iVar1 = iVar3 + 1;
        lVar9 = (long)iVar3;
        enemy_count = iVar1;
      }
    }
    enemies[lVar9].field0 = 2;
    enemies[lVar9].distance = 4000;
    enemies[lVar9].width = 200;
    enemies[lVar9].fieldc = 0;
    enemies[lVar9].active = 1;
    iVar2 = iVar1;
    if (iVar1 == 0) {
LAB_0042b799:
      enemy_count = 1;
    }
    else {
      iVar2 = -1;
      iVar3 = 0;
      if (0 < iVar1) {
        do {
          iVar4 = iVar3;
          if (enemies[(long)iVar3].active == 0) {
            iVar4 = iVar1;
            iVar2 = iVar3;
          }
          iVar3 = iVar4 + 1;
        } while (iVar3 < iVar1);
LAB_0041edcc:
      }
if (!(iVar2 != -1)) {
  LAB_0042d8d9:
        iVar2 = iVar1;
        enemy_count = iVar2 + 1;
}
    }
    pgVar5 = &enemies[(long)iVar2];
    pgVar5->field0 = 4;
  }
  else {
    if (iVar1 < 7) {
      if (iVar2 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar1 = 1;
      }
      else {
        lVar9 = -1;
        iVar1 = 0;
        if (0 < iVar2) {
          do {
            if (enemies[(long)iVar1].active == 0) {
              lVar9 = (long)iVar1;
              iVar1 = iVar2;
            }
            iVar1 = iVar1 + 1;
          } while (iVar1 < iVar2);
          iVar1 = iVar2;
        }
        if (!((int)lVar9 != -1)) {
          iVar1 = iVar2 + 1;
          lVar9 = (long)iVar2;
          enemy_count = iVar1;
        }
      }
      enemies[lVar9].field0 = 1;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar1 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar2 = 1;
      }
      else {
        lVar9 = -1;
        iVar2 = 0;
        if (0 < iVar1) {
          do {
            if (enemies[(long)iVar2].active == 0) {
              lVar9 = (long)iVar2;
              iVar2 = iVar1;
            }
            iVar2 = iVar2 + 1;
          } while (iVar2 < iVar1);
          iVar2 = iVar1;
        }
        if (!((int)lVar9 != -1)) {
          iVar2 = iVar1 + 1;
          lVar9 = (long)iVar1;
          enemy_count = iVar2;
        }
      }
      enemies[lVar9].field0 = 3;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar1 = iVar2;
      if (iVar2 == 0) goto LAB_0042ae6c;
      iVar1 = -1;
      iVar3 = 0;
      if (iVar2 < 1) {
LAB_0042d8cb:
        iVar1 = iVar2;
        enemy_count = iVar1 + 1;
      }
      else {
        do {
          iVar4 = iVar3;
          if (enemies[(long)iVar3].active == 0) {
            iVar4 = iVar2;
            iVar1 = iVar3;
          }
          iVar3 = iVar4 + 1;
        } while (iVar3 < iVar2);
LAB_0042a98c:
        if (iVar1 == -1) goto LAB_0042d8cb;
      }
    }
    else {
      if (iVar1 == 7) {
        if (iVar2 == 0) {
          enemy_count = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (enemies[(long)iVar1].active == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar2 + 1;
            iVar1 = iVar2 + 1;
            iVar3 = iVar2;
          }
        }
        enemies[(long)iVar3].field0 = 0;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          iVar2 = 1;
          iVar3 = iVar1;
        }
        else {
          iVar3 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar2;
              if (enemies[(long)iVar2].active == 0) {
                iVar4 = iVar1;
                iVar3 = iVar2;
              }
              iVar2 = iVar4 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar1 + 1;
            iVar2 = iVar1 + 1;
            iVar3 = iVar1;
          }
        }
        enemies[(long)iVar3].field0 = 1;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        if (iVar2 == 0) {
          enemy_count = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (enemies[(long)iVar1].active == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar2 + 1;
            iVar1 = iVar2 + 1;
            iVar3 = iVar2;
          }
        }
        enemies[(long)iVar3].field0 = 2;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        iVar2 = iVar1;
        if (iVar1 != 0) {
          iVar2 = -1;
          iVar3 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar3;
              if (enemies[(long)iVar3].active == 0) {
                iVar4 = iVar1;
                iVar2 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar1);
            goto LAB_0041edcc;
          }
          goto LAB_0042d8d9;
        }
        goto LAB_0042b799;
      }
      if (iVar1 == 8) {
        if (iVar2 == 0) {
          enemy_count = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (enemies[(long)iVar1].active == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar2 + 1;
            iVar1 = iVar2 + 1;
            iVar3 = iVar2;
          }
        }
        enemies[(long)iVar3].field0 = 1;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          iVar3 = 1;
          iVar2 = iVar1;
        }
        else {
          iVar2 = -1;
          iVar3 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar3;
              if (enemies[(long)iVar3].active == 0) {
                iVar4 = iVar1;
                iVar2 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar1);
            iVar3 = iVar1;
          }
          if (!(iVar2 != -1)) {
            enemy_count = iVar1 + 1;
            iVar3 = iVar1 + 1;
            iVar2 = iVar1;
          }
        }
        enemies[(long)iVar2].field0 = 3;
        enemies[(long)iVar2].distance = 4000;
        enemies[(long)iVar2].width = 200;
        enemies[(long)iVar2].fieldc = 0;
        enemies[(long)iVar2].active = 1;
        if (iVar3 == 0) {
          enemy_count = 1;
          iVar2 = 1;
          iVar1 = iVar3;
        }
        else {
          iVar1 = -1;
          iVar2 = 0;
          if (0 < iVar3) {
            do {
              iVar4 = iVar2;
              if (enemies[(long)iVar2].active == 0) {
                iVar4 = iVar3;
                iVar1 = iVar2;
              }
              iVar2 = iVar4 + 1;
            } while (iVar2 < iVar3);
            iVar2 = iVar3;
          }
          if (!(iVar1 != -1)) {
            enemy_count = iVar3 + 1;
            iVar2 = iVar3 + 1;
            iVar1 = iVar3;
          }
        }
        enemies[(long)iVar1].field0 = 4;
        enemies[(long)iVar1].distance = 4000;
        enemies[(long)iVar1].width = 200;
        enemies[(long)iVar1].fieldc = 0;
        enemies[(long)iVar1].active = 1;
        iVar1 = iVar2;
        if (iVar2 != 0) {
          iVar1 = -1;
          iVar3 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar3;
              if (enemies[(long)iVar3].active == 0) {
                iVar4 = iVar2;
                iVar1 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar2);
            goto LAB_0042a98c;
          }
          goto LAB_0042d8cb;
        }
      }
      else {
        if (iVar1 == 9) {
          if (iVar2 == 0) {
            enemy_count = 1;
            iVar1 = 1;
            iVar3 = iVar2;
          }
          else {
            iVar3 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar1;
                if (enemies[(long)iVar1].active == 0) {
                  iVar4 = iVar2;
                  iVar3 = iVar1;
                }
                iVar1 = iVar4 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!(iVar3 != -1)) {
              enemy_count = iVar2 + 1;
              iVar1 = iVar2 + 1;
              iVar3 = iVar2;
            }
          }
          enemies[(long)iVar3].field0 = 1;
          enemies[(long)iVar3].distance = 4000;
          enemies[(long)iVar3].width = 200;
          enemies[(long)iVar3].fieldc = 0;
          enemies[(long)iVar3].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            iVar2 = 1;
            iVar3 = iVar1;
          }
          else {
            iVar3 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                iVar4 = iVar2;
                if (enemies[(long)iVar2].active == 0) {
                  iVar4 = iVar1;
                  iVar3 = iVar2;
                }
                iVar2 = iVar4 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!(iVar3 != -1)) {
              enemy_count = iVar1 + 1;
              iVar2 = iVar1 + 1;
              iVar3 = iVar1;
            }
          }
          enemies[(long)iVar3].field0 = 2;
          enemies[(long)iVar3].distance = 4000;
          enemies[(long)iVar3].width = 200;
          enemies[(long)iVar3].fieldc = 0;
          enemies[(long)iVar3].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            iVar1 = 1;
            iVar3 = iVar2;
          }
          else {
            iVar3 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar1;
                if (enemies[(long)iVar1].active == 0) {
                  iVar4 = iVar2;
                  iVar3 = iVar1;
                }
                iVar1 = iVar4 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!(iVar3 != -1)) {
              enemy_count = iVar2 + 1;
              iVar1 = iVar2 + 1;
              iVar3 = iVar2;
            }
          }
          enemies[(long)iVar3].field0 = 3;
          enemies[(long)iVar3].distance = 4000;
          enemies[(long)iVar3].width = 200;
          enemies[(long)iVar3].fieldc = 0;
          enemies[(long)iVar3].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            iVar2 = 1;
            iVar3 = iVar1;
          }
          else {
            iVar3 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                iVar4 = iVar2;
                if (enemies[(long)iVar2].active == 0) {
                  iVar4 = iVar1;
                  iVar3 = iVar2;
                }
                iVar2 = iVar4 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!(iVar3 != -1)) {
              enemy_count = iVar1 + 1;
              iVar2 = iVar1 + 1;
              iVar3 = iVar1;
            }
          }
          enemies[(long)iVar3].field0 = 4;
          enemies[(long)iVar3].distance = 4000;
          enemies[(long)iVar3].width = 200;
          enemies[(long)iVar3].fieldc = 0;
          enemies[(long)iVar3].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            iVar1 = iVar2;
          }
          else {
            iVar1 = -1;
            iVar3 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar3;
                if (enemies[(long)iVar3].active == 0) {
                  iVar4 = iVar2;
                  iVar1 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar2);
            }
            if (!(iVar1 != -1)) {
              enemy_count = iVar2 + 1;
              iVar1 = iVar2;
            }
          }
          pgVar5 = &enemies[(long)iVar1];
          pgVar5->field0 = 5;
          pgVar5->distance = 4000;
          pgVar5->width = 200;
          pgVar5->fieldc = 0;
          pgVar5->active = 1;
          wave_delay = 0x3c;
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        if (iVar2 == 0) {
          enemy_count = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (enemies[(long)iVar1].active == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar2 + 1;
            iVar1 = iVar2 + 1;
            iVar3 = iVar2;
          }
        }
        enemies[(long)iVar3].field0 = 0;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          iVar2 = 1;
          iVar3 = iVar1;
        }
        else {
          iVar3 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar2;
              if (enemies[(long)iVar2].active == 0) {
                iVar4 = iVar1;
                iVar3 = iVar2;
              }
              iVar2 = iVar4 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar1 + 1;
            iVar2 = iVar1 + 1;
            iVar3 = iVar1;
          }
        }
        enemies[(long)iVar3].field0 = 1;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        if (iVar2 == 0) {
          enemy_count = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (enemies[(long)iVar1].active == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar2 + 1;
            iVar1 = iVar2 + 1;
            iVar3 = iVar2;
          }
        }
        enemies[(long)iVar3].field0 = 2;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          iVar2 = 1;
          iVar3 = iVar1;
        }
        else {
          iVar3 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar2;
              if (enemies[(long)iVar2].active == 0) {
                iVar4 = iVar1;
                iVar3 = iVar2;
              }
              iVar2 = iVar4 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar1 + 1;
            iVar2 = iVar1 + 1;
            iVar3 = iVar1;
          }
        }
        enemies[(long)iVar3].field0 = 4;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        iVar1 = iVar2;
        if (iVar2 != 0) {
          iVar1 = -1;
          iVar3 = 0;
          if (iVar2 < 1) goto LAB_0042d8cb;
          do {
            iVar4 = iVar3;
            if (enemies[(long)iVar3].active == 0) {
              iVar4 = iVar2;
              iVar1 = iVar3;
            }
            iVar3 = iVar4 + 1;
          } while (iVar3 < iVar2);
          goto LAB_0042a98c;
        }
      }
LAB_0042ae6c:
      enemy_count = 1;
    }
    pgVar5 = &enemies[(long)iVar1];
    pgVar5->field0 = 5;
  }
  pgVar5->distance = 4000;
  pgVar5->width = 200;
  pgVar5->fieldc = 0;
  pgVar5->active = 1;
  wave_delay = 0x3c;
  wave_delay = (wave_delay * 0x14) / field_2878;
  return;
}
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
    int &saved_x = field_114;
    int &saved_y = field_118;
    int &saved_a0 = field_120;
    int &saved_a1 = field_124;
    int &saved_a2 = field_12c;
    int &saved_a3 = field_130;
    int &graphics_scale = (*(int *)((char*)&g + 0x2168));
    int &graphics_inner = (*(int *)((char*)&g + 0x124));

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
    int w = (*(int *)((char*)&g + 0x94));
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
    int &tmp_x = field_114;
    int &tmp_y = field_118;
    int &tmp_skew = field_134;
    double skew_scale = field_5530;
    // Button geometry base: graphicsclass+0x70 (a window-size-derived UI metric
    // set in initgfx to 0x50/0x32/100), NOT start_b[0] (0x28d8, the palette).
    int gbase = (*(int *)((char*)&g + 0x70));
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
    int &tmp_x = field_114;
    int &tmp_y = field_118;
    int &tmp_skew = field_134;
    double skew_scale = field_5530;
    // Button geometry base: graphicsclass+0x70 (window-size UI metric), not
    // start_b[0] (0x28d8, the palette). See drawleftbutton.
    int gbase = (*(int *)((char*)&g + 0x70));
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
    field_28bc = 0;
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
    field_28bc = 0;
    field_28c0 = 0;
    wave_kind_flag = 0;
    current_time = 0;
    field_2894 = 0;
    start_pulse = 0;
    field_28dc = 0;
    start_divisor = 6;
    field_138 = 0.0;
    field_140 = 0;
    field_5414 = 0;
    field_5404 = 0;
    field_28d8 = -1;
    field_34 = 1;
    field_53f8 = 1;
    field_38 = 1;
}

void gameclass::secretending(graphicsclass &g, musicclass &m) {

    field_c8 = 10;
    curstage = 4;
    for (int i = 0; i < 500; i++) {
        enemies[i].distance = 0;
        enemies[i].width = 0;
        enemies[i].active = 0;
    }

    enemy_count = 0;
    waves_generated = 0;
    wave_delay = 0x3c;
    field_28bc = 0;
    field_28c0 = 0;
    wave_kind_flag = 0;
    current_time = 0;
    field_2894 = 0;
    start_pulse = 0;
    field_28dc = 0;
    start_divisor = 6;
    field_138 = 0.0;
    field_140 = 0;
    field_5414 = 0;

    m.play(5);
    m.playef(3);
    stage_transition_state = 1;
    field_2890 = 7;
    field_14c = 0;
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
    field_28bc = 0;
    field_28c0 = 0;
    wave_kind_flag = 0;
    current_time = 0;
    field_2894 = 0;
    start_pulse = 0;
    field_28dc = 0;
    start_divisor = 6;
    field_138 = 0.0;
    field_140 = 0;
    field_5414 = 0;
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
    field_28bc = 0;
    field_28c0 = 0;
    wave_kind_flag = 0;
    field_2894 = 0;
    start_pulse = 0;
    field_28dc = 0;
    start_divisor = 6;
    field_28d8 = 0;
    field_5414 = 0;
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
        field_28bc = 0;
        field_28c0 = 0;
        wave_kind_flag = 0;
        rotation = 0;
        start_divisor = 6;
        field_138 = 0.0;
        field_140 = 0;
        field_5414 = 0;

        m.play(3);
        m.playef(0xd);
        m.playef(3);

        stage_transition_state = 1;
        field_2890 = 9;
        if ((*(int *)((char*)&g + 0x29f4)) != 9) {
            g.setpal(9, false);
        }

        field_134 =
            check_collisions_flag;
        do {
            check_collisions_flag = (int)ofRandom(2.0f) + 4;
        } while (field_134 ==
                 check_collisions_flag);

        waves_generated = 0x33;
        field_540c = 1;
        field_2878 = 0x28;

        if (field_5574 == -1) {
            if (field_557c == -1) {
                field_556c =
                    hyperflag;
                field_5570 = curstage;
            }
            field_5578 = 1;
        }

        field_5574 = 2;
        field_c8 = 5;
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
        field_28bc = 0;
        field_28c0 = 0;
        wave_kind_flag = 0;
        rotation = 0;
        start_divisor = 6;
        field_138 = 0.0;
        field_140 = 0;
        field_5414 = 0;

        m.play(2);
        m.playef(0xd);
        m.playef(3);

        stage_transition_state = 1;
        field_2890 = 7;
        if ((*(int *)((char*)&g + 0x29f4)) != 6) {
            g.setpal(6, false);
        }

        field_134 =
            check_collisions_flag;
        do {
            check_collisions_flag = (int)ofRandom(2.0f) + 4;
        } while (field_134 ==
                 check_collisions_flag);

        waves_generated = 0x33;
        field_540c = 1;
        field_2878 = 0x21;

        if (field_557c == -1) {
            field_5580 = 1;
            field_556c =
                hyperflag;
            field_5570 = curstage;
        }

        field_557c = 1;
        field_c8 = 5;
    }
}

void gameclass::updatevisualeffects(helpclass &h) {
    unsigned char *help = (unsigned char *)&h;

    if (field_c8 > 0) {
        (field_c8)--;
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
                        state8;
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
            if ((help[0x34] & 3) == 0) {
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
            if ((help[0x34] & 3) == 0) {
                amt--;
                visual_sweep_value = amt;
            }
            if (amt < 1) {
                visual_sweep_state = 0;
                visual_sweep_value = 0;
                visual_sweep_timer = 0;
                visual_override_value =
                    state8;
            }
        } else if (flash_state == 2) {
            int amt = visual_sweep_value;
            if ((help[0x34] & 3) == 0) {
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
            if ((help[0x34] & 3) == 0) {
                amt++;
                visual_sweep_value = amt;
            }
            if (amt >= 0) {
                visual_sweep_state = 0;
                visual_sweep_value = 0;
                visual_sweep_timer = 0;
                visual_override_value =
                    state8;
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
                    state8;
            }
        }
    }

    // Global rotation phase @0xec: SELF-advancing modulo 360 — every branch
    // in the original (0x431dcc/0x431f48/0x431ea0) reads [0xec] back, it is
    // NOT derived from start_camera@0xf0 (an earlier decompile mislabeled the
    // loads, freezing the rotation at (start_camera±k)%360 — the port-side
    // titleRot workaround in superhex::gamelogic papered over exactly that).
    int &ec = field_ec;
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
    int &pulse_state = field_140;

    if (pulse_state == 1) {
        pulse_cooldown = 0x14;
        pulse += 0.1;
        if (pulse < 1500.0) {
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

        pulse_cooldown = 0x14;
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
    int *highscores = ((int *)((char*)this + 0x56b0));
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
// project it into the screen-space int arrays at self+0x49f8 (x) / +0x4b4b0 (y).
// NB the local scratch int that Ghidra folded into one register (orig iVar3) is
// split below into point_count/angle/pitch/stage/fov: each successive reuse is
// fully dead before the next is assigned, so this is a pure rename, not a
// behavior change (verified by tracing every read/write in order).
{
  char *self = (char *)this;
  char *param_1 = (char *)&param_1_ref;
  double wx;          // world/point x sample (from zptr - 0x12c0)
  double wy;          // world/point y sample (from zptr - 0x960)
  int depth_off;      // accumulated integer depth/zoom offset for this point
  char *zptr;         // walking pointer into the per-point z/depth array (self+0x3be8)
  int i;              // point index
  char *screenptr;    // walking pointer into the per-point screen-int arrays (self+0x49f8 / +0x4b0)
  double zdiv;        // perspective-divide denominator (|z| or 0.1 fallback)
  double z;           // this point's transformed z/depth value
  double camz;         // camera-depth offset subtracted from the y-screen calc

  *(unsigned long *)(self + 0x5360) = 0;
  int point_count = *(int *)(self + 0x5418) + *(int *)(self + 0x541c) + *(int *)(self + 0x5420);
  *(int *)(self + 0x542c) = point_count;
  if (0 < point_count) {
    int angle = *(int *)(self + 0x5388);
    screenptr = self + 0x49f8;
    zptr = self + 0x3be8;
    i = 0;
    do {
      *(int *)(self + 0x55a4) = -angle;
      rotatepointy(i,-angle);
      int pitch = 0;
      *(int *)(self + 0x55a0) = 0;
      if (-1 < *(int *)(self + 0x539c)) {
        pitch = *(int *)(self + 0x53a0);
        *(int *)(self + 0x55a0) = pitch;
      }
      if (((*(int *)(self + 0x53bc) == 1) || (*(int *)(self + 0x557c) == 1)) ||
         (*(int *)(self + 0x53bc) == 4)) {
        pitch = pitch + *(int *)(self + 0x53c0);
        *(int *)(self + 0x55a0) = pitch;
      }
      rotatepointx(i,pitch);
      int stage = *(int *)(self + 0x53bc);
      *(int *)(self + 0x55ac) = 0;
      if (stage == -1) {
        if ((*(int *)(self + 0x54fc) == 3) || (self[0x550c] != (char)0x0)) {
          *(int *)(self + 0x55ac) = 1000;
          depth_off = 1000;
          *(unsigned long *)(self + 0x5360) = 0xc082c00000000000;
          camz = DAT_00788070;
        }
        else {
          *(double *)(zptr + -0x12c0) = *(double *)(zptr + -0x12c0) + 0.0;
          *(double *)(zptr + -0x960) = *(double *)(zptr + -0x960) + 0.0;
          *(double *)zptr = DAT_00788080 + *(double *)zptr;
          rotatepointy(i,-0x37);
          depth_off = *(int *)(self + 0x55ac);
          camz = *(double *)(self + 0x5360);
        }
      }
      else if (stage == -2) {
        rotatepointx(i,-*(int *)(self + 0x288c));
        int fov = *(int *)(param_1 + 0x114);
        depth_off = *(int *)(self + 0x55ac);
        *(double *)(self + 0x5360) = (double)-fov;
        camz = (double)-fov;
      }
      else {
        depth_off = 0;
        camz = *(double *)(self + 0x5360);
      }
      angle = *(int *)(self + 0x5388);
      if (0xfa < *(int *)(self + 0xf0)) {
        depth_off = depth_off + -1000 + *(int *)(self + 0xf0) * 4;
      }
      depth_off = depth_off + *(int *)(self + 0x5500) + angle * -5;
      *(int *)(self + 0x55ac) = depth_off;
      if (-1 < *(int *)(self + 0x5390)) {
        depth_off = depth_off + *(int *)(self + 0x5394);
        *(int *)(self + 0x55ac) = depth_off;
      }
      wx = *(double *)(zptr + -0x12c0);
      wy = *(double *)(zptr + -0x960);
      *(double *)(zptr + -0x12c0) = wx + 0.0;
      z = (double)depth_off + *(double *)zptr;
      *(double *)(zptr + -0x960) = wy + 0.0;
      zdiv = DAT_00788078;
      if (z == 0.0) {
        *(double *)zptr = 0.1;
      }
      else {
        if (z < 0.0) {
          z = -z;
        }
        *(double *)zptr = z;
        zdiv = z;
      }
      i = i + 1;
      zptr = zptr + 8;
      *(int *)screenptr =
           (int)(((double)*(int *)(param_1 + 8) - *(double *)(self + 0x5358)) +
                ((wx + 0.0) * *(double *)(self + 0x5588)) / zdiv);
      *(int *)(screenptr + 0x4b0) =
           (int)(((double)*(int *)(param_1 + 0xc) - camz) +
                ((wy + 0.0) * *(double *)(self + 0x5590)) / zdiv);
      screenptr = screenptr + 4;
    } while (i < *(int *)(self + 0x542c));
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
    double x = PTS8(i + 0x524L), z = PTS8(i + 0x77cL);
    field_5370 = x;
    field_5380 = z;
    int a = (angle + 0x168) % 0x168;
    double c = tc[a], s = ts[a];
    PTS8(i + 0x524L) = c * z + s * x;
    PTS8(i + 0x77cL) = z * s - x * c;
}

// rotate geometry point i around the X axis (y @+0x650, z @+0x77c).
void gameclass::rotatepointy(int i, int angle) {
    double *tc = sintable.data();
    double *ts = costable.data();
    field_5370 = geom_x[i];
    double y = PTS8(i + 0x650L), z = PTS8(i + 0x77cL);
    field_5378 = y;
    field_5380 = z;
    int a = (angle + 0x168) % 0x168;
    double c = tc[a], s = ts[a];
    PTS8(i + 0x77cL) = c * y + s * z;
    PTS8(i + 0x650L) = y * s - z * c;
}

// rotate geometry point i around the Z axis (x @+0x524, y @+0x650).
void gameclass::rotatepointz(int i, int angle) {
    double *tc = sintable.data();
    double *ts = costable.data();
    double x = PTS8(i + 0x524L), y = PTS8(i + 0x650L);
    field_5370 = x;
    field_5378 = y;
    field_5380 = geom_z[i];
    int a = (angle + 0x168) % 0x168;
    double c = tc[a], s = ts[a];
    PTS8(i + 0x524L) = c * y + s * x;
    PTS8(i + 0x650L) = y * s - x * c;
}
// ===== gameclass_winlevel.inl (merged in place) =====

void gameclass::winlevel()
{
  int stage = curstage;                        // 0x53bc
  field_114 = 0;
  if (hyperflag == 0) {                        // 0x5410
    // self + (stage + 0x14f0)*4 + 8  ==  compl_a[stage]  (0x53c8)
    if (compl_a[stage] == 0) {
      compl_a[stage] = 1;
      field_551c = 1;
      field_5524 = stage;
      if (stage == 2) {
        field_551c = 2;
        field_5408 = 1;
      }
    }
  }
  else {
    // self + (stage + 0x14f8)*4  ==  compl_b[stage]  (0x53e0)
    if (compl_b[stage] == 0) {
      compl_b[stage] = 1;
      field_551c = 1;
      field_5524 = stage;
      if (stage == 2) {
        field_551c = 3;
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
// ===== end gameclass_controls.inl =====
// ===== gameclass_drawgui_shapes.inl (merged in place) =====

static void gameclass_drawgui_shapes_impl(char *self, char *param_1, char *param_2)

// NB this is a dense cascade of per-menu-state button/HUD layout branches; most
// of the scalar temporaries below (iVar2/iVar3/iVar5/iVar6/iVar12, pgVar8) are
// reused by Ghidra for unrelated quantities (screen width, string lengths, x/y
// coordinates, mode selectors, ...) in different branches, so they are left as
// Ghidra named them rather than given one misleading name; text_w and highlight
// have a single stable role throughout and are renamed accordingly. __n,
// pvVar1, pvVar11, bVar14, local_58, and ppvVar7 are Ghidra decompilation
// artifacts that are written (if at all) but never read anywhere in this
// function; local_5c is likewise write-only. All are left untouched.
{
  size_t __n;
  void *pvVar1;
  int iVar2;
  int iVar3;
  int text_w;      // label width from ->len(), stored to self+0x118
  int iVar5;
  int iVar6;
  void **ppvVar7;
  char *pgVar8;
  void *pvVar11;
  int iVar12;
  bool bVar14;
  int highlight;   // drawskewpoly_center_button color/highlight flag (-1 or 0)
  int local_5c;
  long local_58 [2];
  void *local_48 [3];

  iVar2 = *(int *)(self + 0x5418) + *(int *)(self + 0x5420) + *(int *)(self + 0x541c);
  *(int *)(self + 0x5424) = 0;
  *(int *)(self + 0x5428) = iVar2;
  if ((*(int *)(self + 0xe4) < 2) || (*(int *)(self + 0xf0) < 300)) {
    iVar12 = *(int *)(self + 0x53bc);
    if (iVar12 < 0) {
      if (iVar12 != -2) {
        *(int *)(self + 0x5424) = iVar2;
        return;
      }
      if (self[0x5740] == (char)0x0) {
        iVar2 = *(int *)(param_1 + 0x6c);
        iVar12 = *(int *)(self + 0x5544);
        iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x54b0)),1);
        pgVar8 = param_1;
        drawskewpoly_center_button
                  (self,param_1,-0x1e,-5 - *(int *)(self + 0x5544),
                   iVar3 + *(int *)(param_1 + 0x130) + 0x14 + *(int *)(param_1 + 0x144),
                   iVar2 - iVar12,-1);
      }
      drawleftbutton(self,param_1,0x50,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),
                     (bool)self[0x27]);
      drawrightbutton(self,param_1,(*(int *)param_1 + -0x50) - *(int *)(param_1 + 0x70),
                      *(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),(bool)self[0x28]);
      iVar2 = *(int *)param_1;
      iVar12 = *(int *)(param_1 + 0x6c);
      iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5458)),1);
      pgVar8 = param_1;
      drawskewpoly_center_button
                (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,iVar2 + 0x1e,
                 iVar12,-1);
      iVar2 = *(int *)(self + 0x53fc);
      *(int *)(self + 0x118) = 0;
      if (iVar2 == 0) {
        drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
                            *(int *)(param_1 + 0x78),1);
      }
      else if (iVar2 == 5) {
        param_1[0x29fc] = (char)0x1;
        drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
                            *(int *)(param_1 + 0x78),1);
        param_1[0x29fc] = (char)0x0;
      }
      else {
        if (iVar2 != 4) {
          if ((iVar2 == 3) && (*(int *)(self + 0x53c8) == 1)) {
            drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
            *(int *)(param_1 + 0x78),1);
            iVar2 = *(int *)(param_1 + 0x6c);
            iVar12 = *(int *)(param_1 + 0x74);
            iVar3 = *(int *)param_1;
            iVar5 = ((graphicsclass *)(param_1))->len(std::string("HYPER MODE"),1);
            drawskewpoly_left(self,param_1,(iVar3 - iVar5) + -0x23,iVar12 + -0xf,iVar3,
            iVar2 + 0x4b);
          }
          else if ((iVar2 == 2) && (*(int *)(self + 0x53cc) == 1)) {
            param_1[0x29fc] = (char)0x1;
            drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
            *(int *)(param_1 + 0x78),1);
            iVar2 = *(int *)(param_1 + 0x6c);
            iVar12 = *(int *)(param_1 + 0x74);
            param_1[0x29fc] = (char)0x0;
            iVar3 = *(int *)param_1;
            iVar5 = ((graphicsclass *)(param_1))->len(std::string("HYPER MODE"),1);
            drawskewpoly_left(self,param_1,(iVar3 - iVar5) + -0x23,iVar12 + -0xf,iVar3,
            iVar2 + 0x4b);
          }
          else if ((iVar2 == 1) && (*(int *)(self + 0x53d0) == 1)) {
            drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
            *(int *)(param_1 + 0x78),1);
            iVar2 = *(int *)(param_1 + 0x6c);
            iVar12 = *(int *)(param_1 + 0x74);
            iVar3 = *(int *)param_1;
            iVar5 = ((graphicsclass *)(param_1))->len(std::string("HYPER MODE"),1);
            pgVar8 = param_1;
            drawskewpoly_left(self,param_1,(iVar3 - iVar5) + -0x23,iVar12 + -0xf,iVar3,iVar2 + 0x4b)
            ;
          }
          else {
            drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
            *(int *)(param_1 + 0x78),1);
            *(int *)(self + 0x118) = 1;
            iVar2 = *(int *)(self + 0x5428);
            *(int *)(self + 0x5424) = iVar2;
            return;
          }
        }
        else {
          drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
          *(int *)(param_1 + 0x78),1);
          iVar2 = *(int *)(param_2 + 0x34) - *(int *)(param_2 + 0x34) % 0x10;
          if (iVar2 < 0) {
          iVar2 = iVar2 + 0xf;
          }
          *(int *)(self + 0x114) = iVar2 >> 4;
        }
      }
      if (*(int *)(self + 0x118) == 0) {
        iVar2 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5460)),1);
        *(int *)(self + 0x114) = iVar2 / 2 + 0x28;
        iVar3 = *(int *)(param_1 + 8);
        iVar5 = *(int *)(self + 0x114);
        highlight = -1;
        iVar2 = *(int *)(param_1 + 0x78) + 0xf;
        iVar12 = *(int *)(param_1 + 0x78) + 0x14 + *(int *)(param_1 + 0x6c);
        iVar6 = iVar3 - iVar5;
        drawskewpoly_center_button(self,param_1,iVar6,iVar2,iVar3 + iVar5,iVar12,highlight);
        iVar2 = *(int *)(self + 0x5428);
        *(int *)(self + 0x5424) = iVar2;
        return;
      }
      iVar2 = *(int *)(self + 0x5428);
      *(int *)(self + 0x5424) = iVar2;
      return;
    }
    if (self[0x550d] != (char)0x0) {
      if (*(int *)(self + 0x5510) == 1) {
        iVar2 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5478)),1);
        *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
        drawskewpoly_center(self,param_1,*(int *)(param_1 + 8) - *(int *)(self + 0x114),
                            *(int *)(self + 0x5400) * -8 + 0x19,
                            *(int *)(param_1 + 8) + *(int *)(self + 0x114),
                            *(int *)(self + 0x5400) * -8 + 0x10 + *(int *)(param_1 + 0x138),1);
      }
      drawleftbutton(self,param_1,0x50,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),
                     (bool)self[0x27]);
      drawrightbutton(self,param_1,(*(int *)param_1 + -0x50) - *(int *)(param_1 + 0x70),
                      *(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),(bool)self[0x28]);
      iVar2 = *(int *)(self + 0x5428);
      *(int *)(self + 0x5424) = iVar2;
      return;
    }
    if (*(int *)(self + 0x28cc) < 1) {
      if (*(int *)(self + 0x28c8) < 1) {
        if (*(int *)(self + 0x28d4) < 5) {
          iVar2 = *(int *)(self + 0x28d8) + 6;
          *(int *)(self + 0x110) = iVar2;
        }
        else if (*(int *)(self + 0x28b8) ==
                 *(int *)(self + (long)(int)((~-(unsigned int)(self[0x5410] == (char)0x0) & 3) + iVar12
                                            ) * 4 + 0x28a0)) {
          *(int *)(self + 0x110) = 2;
          *(int *)(self + 0x5448) = 0;
          iVar2 = 2;
          *(int *)(self + 0x544c) = *(int *)(self + 0x28b8);
        }
        else {
          iVar2 = *(int *)(param_1 + 0x147e8);
          *(int *)(self + 0x110) = 3;
          if (iVar2 == 3) {
            iVar2 = 3;
          }
          else {
            // "BEST: <time>" — re-render the cached texture only when it changes
            std::string best = std::string("BEST: ") +
                ((gameclass *)(self))->getbest(*(helpclass *)(param_2));
            std::string &cached = *(std::string *)(param_1 + 0x143b8);
            if (best != cached) {
              param_1[0x14844] = (char)0x0;
              cached = best;
            }
            iVar2 = *(int *)(self + 0x110);
          }
        }
        text_w = ((graphicsclass *)(param_1))->len((*(std::string *)(param_1 + (long)iVar2 * 8 + 0x143a0)),1);
        *(int *)(self + 0x118) = text_w;
        drawguipoly(self,param_1,
                    *(int *)(param_1 + 0x274) + *(int *)(self + 0x118) + *(int *)(param_1 + 600) +
                    *(int *)(self + 0x28d0),0,
                    *(int *)(self + 0x118) + *(int *)(param_1 + 0x274) + *(int *)(self + 0x28d0),
                    *(int *)(param_1 + 0x204) + *(int *)(param_1 + 0x6c),0,
                    *(int *)(param_1 + 0x204) + *(int *)(param_1 + 0x6c),0,0);
        iVar2 = (*(int *)(param_1 + 0x6c) - *(int *)(param_1 + 0x208)) + *(int *)(param_1 + 0x118);
        drawline(self,param_1,*(int *)(param_1 + 0x244),iVar2,
                 (*(int *)(self + 0x118) + *(int *)(param_1 + 0x244)) - *(int *)(param_1 + 0x204),
                 iVar2,1);
        iVar2 = *(int *)(param_1 + 0x204);
        iVar12 = *(int *)(param_1 + 0x244);
        iVar3 = *(int *)(param_1 + 0x6c);
        iVar5 = *(int *)(param_1 + 0x208);
        *(int *)(self + 0x5450) = *(int *)(self + 0x28b8);
        iVar3 = (iVar3 - iVar5) + *(int *)(param_1 + 0x118);
        drawline(self,param_1,iVar12,iVar3,
                 (int)((float)iVar12 +
                      (float)(*(int *)(self + 0x118) - iVar2) *
                      ((float)(*(int *)(self + 0x28b8) - *(int *)(self + 0x5448)) /
                      (float)(*(int *)(self + 0x544c) - *(int *)(self + 0x5448)))),iVar3,7);
      }
      else {
        iVar2 = ((graphicsclass *)(param_1))->len((*(std::string *)(param_1 + 0x143b0)),2);
        *(int *)(self + 0x118) = iVar2 + *(int *)(param_1 + 0x274);
        drawguipoly(self,param_1,*(int *)(param_1 + 600) + *(int *)(self + 0x118),0,
                    *(int *)(self + 0x118),*(int *)(param_1 + 0xb4),0,*(int *)(param_1 + 0xb4),0,0);
      }
    }
    else {
      iVar2 = *(int *)(self + 0x28d4);
      *(int *)(self + 0x114) = 0;
      if (iVar2 == 1) {
        iVar2 = ((graphicsclass *)(param_1))->len(std::string("LINE"),2);
        *(int *)(self + 0x114) = iVar2 + *(int *)(param_1 + 0x274);
        iVar2 = *(int *)(self + 0x28d4);
      }
      if (iVar2 == 2) {
        iVar2 = ((graphicsclass *)(param_1))->len(std::string("TRIANGLE"),2);
        *(int *)(self + 0x114) = iVar2 + *(int *)(param_1 + 0x274);
        iVar2 = *(int *)(self + 0x28d4);
      }
      if (iVar2 == 3) {
        iVar2 = ((graphicsclass *)(param_1))->len(std::string("SQUARE"),2);
        *(int *)(self + 0x114) = iVar2 + *(int *)(param_1 + 0x274);
        iVar2 = *(int *)(self + 0x28d4);
      }
      if (iVar2 == 4) {
        iVar2 = ((graphicsclass *)(param_1))->len(std::string("PENTAGON"),2);
        *(int *)(self + 0x114) = iVar2 + *(int *)(param_1 + 0x274);
        iVar2 = *(int *)(self + 0x28d4);
      }
      if (iVar2 == 5) {
        iVar2 = ((graphicsclass *)(param_1))->len(std::string("HEXAGON"),2);
        iVar2 = *(int *)(param_1 + 0x274) + iVar2;
        *(int *)(self + 0x114) = iVar2;
      }
      else {
        iVar2 = *(int *)(self + 0x114);
      }
      drawguipoly(self,param_1,*(int *)(param_1 + 600) + iVar2,0,iVar2,*(int *)(param_1 + 0xcc),0,
                  *(int *)(param_1 + 0xcc),0,0);
      *(int *)(self + 0x28cc) = *(int *)(self + 0x28cc) + -1;
    }
    ppvVar7 = local_48;
    local_5c = ((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c;
    (*(std::string *)(self + 0x108)) = ofToString(((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c);
    iVar2 = (int)(long)(*(std::string *)(self + 0x108)).length();
    if ((long)*(int *)(param_1 + 0x2148) != (long)(*(std::string *)(self + 0x108)).length()) {
      *(int *)(param_1 + 0x2148) = iVar2;
      *(int *)(param_1 + 0x147ec) = 0xffffffff;
    }
    iVar12 = *(int *)(param_1 + 0x6c);
    iVar2 = (iVar2 + -1) * *(int *)(param_1 + 0xc0);
    *(int *)(self + 0x114) = iVar2;
    if (self[0x5410] == (char)0x0) {
      iVar3 = *(int *)param_1;
      iVar6 = iVar3 - *(int *)(param_1 + 0xa8);
      iVar5 = iVar3 - *(int *)(param_1 + 0x9c);
    }
    else {
      iVar3 = *(int *)param_1;
      iVar6 = iVar3 - *(int *)(param_1 + 0xac);
      iVar5 = iVar3 - *(int *)(param_1 + 0xa0);
    }
    drawguipoly(self,param_1,iVar5 - iVar2,0,iVar6 - iVar2,iVar12 + 2,iVar3,iVar12 + 2,iVar3,0);
    iVar2 = *(int *)param_1;
    drawguipoly(self,param_1,(iVar2 - *(int *)(param_1 + 0x98)) - *(int *)(self + 0x114),0,
                (iVar2 - *(int *)(param_1 + 0xa4)) - *(int *)(self + 0x114),
                *(int *)(param_1 + 0xb4) + 2,iVar2,*(int *)(param_1 + 0xb4) + 2,iVar2,0);
    iVar2 = *(int *)(self + 0x5428);
    *(int *)(self + 0x5424) = iVar2;
    return;
  }
  iVar12 = *(int *)(self + 0x53bc);
  if (iVar12 == -1) {
    iVar12 = *(int *)(self + 0x53f8);
    if (iVar12 == 0) {
      if (*(int *)(self + 0xc1b4) == 1) {
        iVar2 = *(int *)(param_1 + 0x6c);
        iVar12 = *(int *)(self + 0x5544);
        iVar3 = ((graphicsclass *)(param_1))->len(std::string("ACHIEVEMENTS"),1);
        pgVar8 = param_1;
        drawskewpoly_center_button
                  (self,param_1,-0x1e,-5 - *(int *)(self + 0x5544),
                   iVar3 + *(int *)(param_1 + 0x130) + 0x14 + *(int *)(param_1 + 0x144),
                   iVar2 - iVar12,-1);
      }
      iVar2 = *(int *)(param_1 + 0x6c);
      std::string uname = "USERNAME: " + *(std::string *)(self + 0x98b0);
      iVar12 = ((graphicsclass *)(param_1))->len(uname,1);
      pgVar8 = param_1;
      drawskewpoly_center_button
                (self,param_1,-0x1e,-5 - *(int *)(self + 0x5544),
                 iVar12 + *(int *)(param_1 + 0x130) + 0x14,iVar2,-1);
      if (*(int *)(self + 0xc1b4) == 1) {
        iVar2 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5460)),1);
        *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
        drawskewpoly_center_button
                  (self,param_1,*(int *)(param_1 + 8) - *(int *)(self + 0x114),
                   *(int *)(param_1 + 0x110) + -5,*(int *)(param_1 + 8) + *(int *)(self + 0x114),
                   *(int *)(param_1 + 0x6c) + *(int *)(param_1 + 0x110),-1);
      }
      else if (*(int *)(self + 0xc1b4) == 0) {
        iVar2 = ((graphicsclass *)(param_1))->len(std::string("STAGE SELECT XX"),1);
        *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
        drawskewpoly_center_button
                  (self,param_1,*(int *)(param_1 + 8) - *(int *)(self + 0x114),
                   *(int *)(param_1 + 0x110) + 0x1e,*(int *)(param_1 + 8) + *(int *)(self + 0x114),
                   *(int *)(param_1 + 0x6c) + *(int *)(param_1 + 0x110) + 0x28,-1);
        drawleftbutton(self,param_1,0x50,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),
                       (bool)self[0x27]);
        drawrightbutton(self,param_1,(*(int *)param_1 + -0x50) - *(int *)(param_1 + 0x70),
                        *(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),(bool)self[0x28]);
      }
      iVar2 = *(int *)param_1;
      iVar12 = *(int *)(param_1 + 0x6c);
      iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5490)),1);
      drawskewpoly_center_button
                (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,iVar2 + 0x1e,
                 iVar12,-1);
    }
    else if (iVar12 == 1) {
      if (*(int *)(self + 0xc1b4) == 1) {
        iVar2 = *(int *)(param_1 + 0x6c);
        iVar12 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x54a8)),1);
        pgVar8 = param_1;
        drawskewpoly_center_button
                  (self,param_1,-0x1e,-5,iVar12 + 0x19 + *(int *)(param_1 + 0x144),iVar2,-1);
      }
      drawleftbutton(self,param_1,0x50,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),
                     (bool)self[0x27]);
      drawrightbutton(self,param_1,(*(int *)param_1 + -0x50) - *(int *)(param_1 + 0x70),
                      *(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),(bool)self[0x28]);
      iVar2 = *(int *)param_1;
      iVar12 = *(int *)(param_1 + 0x6c);
      iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5458)),1);
      drawskewpoly_center_button
                (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,iVar2 + 0x1e,
                 iVar12,-1);
    }
    else {
      if (iVar12 == 2) {
        iVar2 = *(int *)param_1;
        iVar12 = *(int *)(param_1 + 0x6c);
        iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5498)),1);
        pgVar8 = param_1;
        drawskewpoly_center_button
                  (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,iVar2 + 0x1e
                   ,iVar12,-1);
        iVar2 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x54a0)),1);
        *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
        iVar3 = *(int *)(param_1 + 8);
        iVar5 = *(int *)(self + 0x114);
        highlight = -1;
        iVar2 = *(int *)(param_1 + 0xdc) + -5;
        iVar12 = *(int *)(param_1 + 0x6c) + *(int *)(param_1 + 0xdc);
        iVar6 = iVar3 - iVar5;
        drawskewpoly_center_button(self,param_1,iVar6,iVar2,iVar3 + iVar5,iVar12,highlight);
        iVar2 = *(int *)(self + 0x5428);
        *(int *)(self + 0x5424) = iVar2;
        return;
      }
      if (iVar12 == 3) {
        if ((self[0x9a90] != (char)0x0) && (*(int *)(self + 0xc1b4) == 1)) {
          iVar2 = *(int *)(param_1 + 0x6c);
          iVar12 = ((graphicsclass *)(param_1))->len(std::string("FAVOURITE"),1);
          drawskewpoly_center_button
                    (self,param_1,-0x1e,-5,iVar12 + 0x19 + *(int *)(param_1 + 0x144),iVar2,-1);
        }
        iVar2 = *(int *)param_1;
        iVar12 = *(int *)(param_1 + 0x6c);
        iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5498)),1);
        drawskewpoly_center_button
                  (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,iVar2 + 0x1e
                   ,iVar12,-1);
      }
      else {
        if (iVar12 == 4) {
          iVar2 = *(int *)param_1;
          iVar12 = *(int *)(param_1 + 0x6c);
          iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5458)),1);
          pgVar8 = param_1;
          drawskewpoly_center_button
                    (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,
                     iVar2 + 0x1e,iVar12,-1);
          iVar2 = ((graphicsclass *)(param_1))->len(std::string("CHANGE TO FULLSCREEN"),1);
          *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
          iVar3 = *(int *)(param_1 + 8);
          iVar5 = *(int *)(self + 0x114);
          highlight = 0;
          iVar2 = *(int *)(self + 0xc1b8) * 0x28 + 0xb1;
          iVar6 = iVar3 - iVar5;
          iVar12 = *(int *)(self + 0xc1b8) * 0x28 + 0xb1 + *(int *)(param_1 + 0x6c);
          drawskewpoly_center_button(self,param_1,iVar6,iVar2,iVar3 + iVar5,iVar12,highlight);
          iVar2 = *(int *)(self + 0x5428);
          *(int *)(self + 0x5424) = iVar2;
          return;
        }
        if (iVar12 == 5) {
          iVar2 = *(int *)param_1;
          iVar12 = *(int *)(param_1 + 0x6c);
          iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5458)),1);
          pgVar8 = param_1;
          drawskewpoly_center_button
                    (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,
                     iVar2 + 0x1e,iVar12,-1);
          iVar2 = 0;
          if (self[0x550c] != (char)0x0) {
            iVar2 = *(int *)(param_1 + 0x454);
          }
          drawlevel(self,param_1,*(int *)(param_1 + 0x1ae8),iVar2 + *(int *)(param_1 + 0x61c),5,
                    (*(int *)(self + 0xec) * 2) % 0x168,*(int *)(param_1 + 0x238));
          iVar2 = *(int *)(self + 0x5428);
          *(int *)(self + 0x5424) = iVar2;
          return;
        }
        if (iVar12 == 6) {
          iVar2 = *(int *)param_1;
          iVar12 = *(int *)(param_1 + 0x6c);
          iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5458)),1);
          drawskewpoly_center_button
                    (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,
                     iVar2 + 0x1e,iVar12,-1);
        }
        else {
          if (iVar12 != 7) {
            if (iVar12 != 8) {
              if (iVar12 != 9) {
                *(int *)(self + 0x5424) = iVar2;
                return;
              }
              drawskewpoly_left(self,param_1,-0x1e,0x145,*(int *)param_1 + 0x1e,
                                *(int *)(param_1 + 0x6c) + 0x14a);
              iVar2 = *(int *)(param_1 + 0x6c);
              iVar12 = *(int *)param_1;
              iVar3 = ((graphicsclass *)(param_1))->len(std::string("DEL  END"),1);
              pgVar8 = param_1;
              drawskewpoly_left(self,param_1,(iVar12 + -0x23) - iVar3,iVar2 + 0x14a,iVar12 + 0x1e,
                                iVar2 * 2 + 0x14a);
              iVar2 = *(int *)(self + 0x5744);
              if (iVar2 < 0x1b) {
                iVar2 = iVar2 * 0x1a;
                if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
                  drawbox(self,param_1,iVar2 + 0x1e,0x14a,iVar2 + 0x34,0x163,6,2);
                  iVar2 = *(int *)(self + 0x5428);
                }
                else {
                  drawbox(self,param_1,iVar2 + 0x1c,0x148,iVar2 + 0x36,0x165,6,2);
                  iVar2 = *(int *)(self + 0x5428);
                }
                *(int *)(self + 0x5424) = iVar2;
                return;
              }
              if (iVar2 == 0x1b) {
                if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
                  drawbox(self,param_1,0x271,0x168,0x2ad,0x181,6,2);
                  iVar2 = *(int *)(self + 0x5428);
                }
                else {
                  drawbox(self,param_1,0x26f,0x166,0x2af,0x183,6,2);
                  iVar2 = *(int *)(self + 0x5428);
                }
                *(int *)(self + 0x5424) = iVar2;
                return;
              }
              if (iVar2 == 0x1c) {
                if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
                  drawbox(self,param_1,0x2b5,0x168,0x2f1,0x181,6,2);
                  iVar2 = *(int *)(self + 0x5428);
                }
                else {
                  drawbox(self,param_1,0x2b3,0x166,0x2f3,0x183,6,2);
                  iVar2 = *(int *)(self + 0x5428);
                }
                *(int *)(self + 0x5424) = iVar2;
                return;
              }
              iVar2 = *(int *)(self + 0x5428);
              *(int *)(self + 0x5424) = iVar2;
              return;
            }
            iVar2 = *(int *)param_1;
            iVar12 = *(int *)(param_1 + 0x6c);
            iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5458)),1);
            drawskewpoly_center_button
                      (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,
                       iVar2 + 0x1e,iVar12,-1);
            iVar2 = ((graphicsclass *)(param_1))->len(std::string("CHANGE TO FULLSCREEN"),1);
            *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
            iVar3 = *(int *)(param_1 + 8);
            iVar5 = *(int *)(self + 0x114);
            highlight = 0;
            iVar2 = *(int *)(self + 0xc1b8) * 0x28 + 0x6b;
            iVar6 = iVar3 - iVar5;
            iVar12 = *(int *)(self + 0xc1b8) * 0x28 + 0x6b + *(int *)(param_1 + 0x6c);
            drawskewpoly_center_button(self,param_1,iVar6,iVar2,iVar3 + iVar5,iVar12,highlight);
            iVar2 = *(int *)(self + 0x5428);
            *(int *)(self + 0x5424) = iVar2;
            return;
          }
          iVar2 = *(int *)param_1;
          iVar12 = *(int *)(param_1 + 0x6c);
          iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5458)),1);
          drawskewpoly_center_button
                    (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,
                     iVar2 + 0x1e,iVar12,-1);
        }
      }
    }
    iVar2 = *(int *)(self + 0x5428);
    *(int *)(self + 0x5424) = iVar2;
    return;
  }
  if (iVar12 < 0) {
    *(int *)(self + 0x5424) = iVar2;
    return;
  }
  if (0 < *(int *)(self + 0x551c)) {
    drawskewpoly_left(self,param_1,0,*(int *)(param_1 + 0xd0) + -5,*(int *)param_1,
                      *(int *)(param_1 + 0xd4) + *(int *)(param_1 + 0x6c));
    if (0x3b < *(int *)(self + 0x5520)) {
      iVar2 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5480)),1);
      *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
      iVar3 = *(int *)(param_1 + 8);
      iVar5 = *(int *)(self + 0x114);
      highlight = -1;
      iVar12 = *(int *)(param_1 + 0x6c) + *(int *)(param_1 + 0xdc);
      iVar6 = iVar3 - iVar5;
      iVar2 = *(int *)(param_1 + 0xdc) + -5;
      drawskewpoly_center_button(self,param_1,iVar6,iVar2,iVar3 + iVar5,iVar12,highlight);
      iVar2 = *(int *)(self + 0x5428);
      *(int *)(self + 0x5424) = iVar2;
      return;
    }
    iVar2 = *(int *)(self + 0x5428);
    *(int *)(self + 0x5424) = iVar2;
    return;
  }
  if (self[0x5740] == (char)0x0) {
    iVar2 = *(int *)(self + 0x5400);
    iVar12 = *(int *)(param_1 + 0x6c);
    iVar3 = *(int *)(self + 0x5544);
    iVar5 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x54b0)),1);
    pgVar8 = param_1;
    drawskewpoly_center_button
              (self,param_1,-*(int *)(param_1 + 0x274),
               *(int *)(self + 0x5400) * -0xf + (-5 - *(int *)(self + 0x5544)),
               iVar5 + *(int *)(param_1 + 0x130) + 0x14 + *(int *)(param_1 + 0x144),
               iVar2 * -0xf + (iVar12 - iVar3),-1);
    iVar12 = *(int *)(self + 0x53bc);
  }
  if (iVar12 == 1) {
    param_1[0x29fc] = (char)0x1;
  }
  drawskewpoly_left(self,param_1,
                    *(int *)(self + 0x5400) * *(int *)(param_1 + 0x2ec) +
                    (((*(int *)param_1 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x72c)) -
                    *(int *)(param_1 + 0x210)),*(int *)(param_1 + 0xe0) - *(int *)(param_1 + 0x210),
                    *(int *)param_1,*(int *)(param_1 + 0xe0) + *(int *)(param_1 + 0x6c));
  local_5c = ((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c;
  (*(std::string *)(self + 0x108)) = ofToString(((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c);
  drawskewpoly_left(self,param_1,
                    *(int *)(self + 0x5400) * *(int *)(param_1 + 0x2ec) +
                    ((((*(int *)param_1 - *(int *)(param_1 + 0x104)) - *(int *)(param_1 + 0x360)) -
                     *(int *)(param_1 + 0x210)) -
                    (int)(long)(*(std::string *)(self + 0x108)).length() * *(int *)(param_1 + 0xc0)
                    ),*(int *)(param_1 + 0xe0) - *(int *)(param_1 + 0x210),*(int *)param_1,
                    *(int *)(param_1 + 0xe0) + *(int *)(param_1 + 0xd8));
  if ((self[0x5740] == (char)0x0) || (*(int *)(self + 0x5748) < 0)) {
    iVar2 = *(int *)(param_1 + 0xe8);
    iVar12 = *(int *)param_1;
    iVar3 = *(int *)(param_1 + 0x210);
    if (*(int *)(self + 0x28b8) ==
        *(int *)(self + (long)(int)((~-(unsigned int)(self[0x5410] == (char)0x0) & 3) +
                                   *(int *)(self + 0x53bc)) * 4 + 0x28a0)) {
      drawskewpoly_left(self,param_1,
                        *(int *)(self + 0x5400) * 0x3c +
                        (((iVar12 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x6ac)) - iVar3),
                        iVar2 - iVar3,iVar12,iVar2 + *(int *)(param_1 + 0x6c));
    }
    else {
      drawskewpoly_left(self,param_1,
                        *(int *)(self + 0x5400) * 0x3c +
                        (((iVar12 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x6ac)) - iVar3),
                        iVar2 - iVar3,iVar12,iVar2 + *(int *)(param_1 + 0x6c));
      local_5c = ((*(int *)(self + (long)(int)((~-(unsigned int)(self[0x5410] == (char)0x0) & 3) +
                                              *(int *)(self + 0x53bc)) * 4 + 0x28a0) / 0x3c) * 0x3c)
                 / 0x3c;
      (*(std::string *)(self + 0x108)) = ofToString(((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c);
      drawskewpoly_left(self,param_1,
                        *(int *)(self + 0x5400) * *(int *)(param_1 + 0x2ec) +
                        ((((*(int *)param_1 - *(int *)(param_1 + 0x104)) - *(int *)(param_1 + 0x2e8)
                          ) - *(int *)(param_1 + 0x210)) -
                        (int)(long)(*(std::string *)(self + 0x108)).length() *
                        *(int *)(param_1 + 0xc0)),
                        *(int *)(param_1 + 0xe8) - *(int *)(param_1 + 0x210),*(int *)param_1,
                        *(int *)(param_1 + 0xe8) + *(int *)(param_1 + 0xd8));
    }
  }
  else {
    drawskewpoly_left(self,param_1,
                      (*(int *)param_1 - *(int *)(param_1 + 0xf8)) + -0x131 +
                      *(int *)(self + 0x5400) * 0x3c,
                      *(int *)(param_1 + 0xe8) - *(int *)(param_1 + 0x210),*(int *)param_1,
                      *(int *)(param_1 + 0xe8) + *(int *)(param_1 + 0x6c));
  }
  drawskewpoly_left(self,param_1,*(int *)(self + 0x5400) * -0x3c,
                    *(int *)(param_1 + 0xe0) - *(int *)(param_1 + 0x210),
                    (*(int *)(param_1 + 0x74c) + *(int *)(param_1 + 0xf8)) -
                    *(int *)(param_1 + 0x2ec) * *(int *)(self + 0x5400),*(int *)(param_1 + 0xe4));
  if (self[0x5740] == (char)0x0) {
    iVar2 = *(int *)(self + 0x28d4);
    if (5 < iVar2) {
      iVar2 = *(int *)(param_1 + 0x210);
    }
    drawlevel(self,param_1,
              ((*(int *)(self + 0x114) + *(int *)(self + 0x118) + *(int *)(param_1 + 800)) -
              *(int *)(self + 0x5400) * *(int *)(param_1 + 0x2ec)) + *(int *)(param_1 + 0xfc) +
              *(int *)(param_1 + 0x11c) + *(int *)(param_1 + 0x120),*(int *)(param_1 + 0xf0),iVar2,
              *(int *)(self + 0xec),*(int *)(param_1 + 0xf4));
    iVar2 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5488)),1);
    *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
    drawskewpoly_center(self,param_1,*(int *)(param_1 + 8) - *(int *)(self + 0x114),
                        ((*(int *)(param_1 + 4) - *(int *)(param_1 + 0x6c)) -
                        *(int *)(param_1 + 0x100)) + *(int *)(self + 0x5400) * 0xf,
                        *(int *)(param_1 + 8) + *(int *)(self + 0x114),
                        *(int *)(param_1 + 4) + *(int *)(self + 0x5400) * 0xf,1);
  }
  else {
    drawskewpoly_left(self,param_1,*(int *)(self + 0x5400) * -0x3c,*(int *)(param_1 + 0xe0) + -0x4b,
                      *(int *)(self + 0x5400) * -0x3c + 0x1b8 + *(int *)(param_1 + 0xf8),
                      *(int *)(param_1 + 0xe0) + -0x14);
    if (-1 < *(int *)(self + 0x5748)) {
      drawskewpoly_left(self,param_1,-0x1e,0x145,*(int *)param_1 + 0x1e,
                        *(int *)(param_1 + 0x6c) + 0x14a);
      iVar2 = *(int *)(param_1 + 0x6c);
      iVar12 = *(int *)param_1;
      iVar3 = ((graphicsclass *)(param_1))->len(std::string("DEL  END"),1);
      pgVar8 = param_1;
      drawskewpoly_left(self,param_1,(iVar12 + -0x23) - iVar3,iVar2 + 0x14a,iVar12 + 0x1e,
                        iVar2 * 2 + 0x14a);
      iVar2 = *(int *)(self + 0x5744);
      if (iVar2 < 0x1b) {
        iVar2 = iVar2 * 0x1a;
        if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
          drawbox(self,param_1,iVar2 + 0x1e,0x14a,iVar2 + 0x34,0x163,6,2);
        }
        else {
          drawbox(self,param_1,iVar2 + 0x1c,0x148,iVar2 + 0x36,0x165,6,2);
        }
      }
      else if (iVar2 == 0x1b) {
        if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
          drawbox(self,param_1,0x271,0x168,0x2ad,0x181,6,2);
        }
        else {
          drawbox(self,param_1,0x26f,0x166,0x2af,0x183,6,2);
        }
      }
      else if (iVar2 == 0x1c) {
        if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
          drawbox(self,param_1,0x2b5,0x168,0x2f1,0x181,6,2);
        }
        else {
          drawbox(self,param_1,0x2b3,0x166,0x2f3,0x183,6,2);
        }
      }
    }
    if ((self[0x5740] == (char)0x0) || (*(int *)(self + 0x5748) < 0)) {
      iVar2 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5488)),1);
      *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
      drawskewpoly_center(self,param_1,*(int *)(param_1 + 8) - *(int *)(self + 0x114),
      ((*(int *)(param_1 + 4) - *(int *)(param_1 + 0x6c)) -
      *(int *)(param_1 + 0x100)) + *(int *)(self + 0x5400) * 0xf,
      *(int *)(param_1 + 8) + *(int *)(self + 0x114),
      *(int *)(param_1 + 4) + *(int *)(self + 0x5400) * 0xf,1);
    }
    else {
      drawskewpoly_center(self,param_1,*(int *)(param_1 + 8) + -0x96,
      *(int *)(param_1 + 4) + -0x5f + *(int *)(self + 0x5400) * 0xf,
      *(int *)(param_1 + 8) + 0x96,
      *(int *)(param_1 + 4) + -0x23 + *(int *)(self + 0x5400) * 0xf,1);
    }
  }
  param_1[0x29fc] = (char)0x0;
  iVar2 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5468)),1);
  *(int *)(self + 0x114) = iVar2 + *(int *)(param_1 + 0x224);
  drawskewpoly_center_button
            (self,param_1,
             ((*(int *)param_1 - *(int *)(self + 0x114)) - *(int *)(param_1 + 0x144)) -
             *(int *)(param_1 + 0x178),*(int *)(self + 0x5400) * -0xf,*(int *)param_1 + 0x28,
             *(int *)(param_1 + 0x6c) + *(int *)(self + 0x5400) * -0xf,-1);
  iVar2 = *(int *)(self + 0x5428);
  *(int *)(self + 0x5424) = iVar2;
  return;
}

void gameclass::drawgui_shapes(graphicsclass &param_1, helpclass &param_2) {
    gameclass_drawgui_shapes_impl((char *)(this), (char *)(&param_1), (char *)(&param_2));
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


static void gameclass_drawgui_text_impl(char *self, char *param_1, char *param_2)

{
  // NOTE: this function is one giant reused-scratch-register decompile. A
  // handful of locals below have one consistent role throughout and were
  // renamed; iVar3/iVar5/iVar6/iVar7/iVar8/iVar9/uVar15/uVar16/dVar21/
  // local_98/local_7c are each reused for several *unrelated* things
  // (x/y positions, string lengths, stage/row indices, fade values...) in
  // different branches, so they're left under their Ghidra names rather
  // than given a name that would be wrong in some of their uses.
  int color2;
  int color3;
  int iVar3;
  // color1/color2/color3: scratch ints that hold an r/g/b (or greyscale)
  // channel byte just before a print()/bigprint() call; which of the three
  // maps to r/g/b varies per call site. color1 is also reused twice, very
  // briefly, to hold a text width (see the two call sites below flagged
  // "reused as a width here").
  int color1;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  // rowy: computed y-coordinate for a leaderboard/rank row, fed straight
  // into the following print()/rprint() call.
  int rowy;
  // unused_cowptr/unused_strbuf_*: dead stack temps left over from the
  // decompiled std::string COW refcount juggling. They're written but
  // never read back (RAII handles the real string lifetime in the port);
  // kept as inert no-ops rather than deleted since this pass is rename-only.
  long *unused_cowptr;
  // keych: 'A'..'Z' iterator for the on-screen keyboard picker (two
  // identical loops render the same picker row twice).
  char keych;
  unsigned int uVar15;
  unsigned int uVar16;
  // blinklevel: 0xff or 200 depending on the blink/pulse phase bit, used as
  // the r=g channel (b=0) for the flashing "WARNING" text.
  unsigned long blinklevel;
  // idx: generic loop index / byte offset. Dominant role is the credits
  // list loop counter (0..N over the self+0x5550 vector); reused once,
  // briefly, for an unrelated texture-frame byte offset (flagged below).
  long idx;
  // keyxptr: walks the array of on-screen-keyboard key x-positions
  // (self+param_1 + 0x121c, stride 0x68) while keych advances 'A'->'Z'.
  char *keyxptr;
  double dVar21;
  // drawy: y draw-position for the countdown/record texture, paired with
  // the (unrenamed, similarly tangled) dVar21 x-position.
  double drawy;
  int local_98;
  int local_7c;
  long unused_strbuf_a [2];
  long unused_strbuf_b [2];
  long unused_strbuf_c [2];
  long unused_strbuf_src [3];

  if ((*(int *)(self + 0xe4) < 2) || (*(int *)(self + 0xf0) < 300)) {
    if (-1 < *(int *)(self + 0x53bc)) {
      if (self[0x550d] != (char)0x0) {
        if (*(int *)(self + 0x5510) == 1) {
          iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5478)),1);
          *(int *)(self + 0x114) = iVar3 / 2 + *(int *)(param_1 + 0x24c);
          drawskewpoly_center(self,param_1,*(int *)(param_1 + 8) - *(int *)(self + 0x114),
                              *(int *)(self + 0x5400) * -8 + 0x19,
                              *(int *)(param_1 + 8) + *(int *)(self + 0x114),
                              *(int *)(param_1 + 0x138) + *(int *)(self + 0x5400) * -8,1);
          iVar3 = 0;
          ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x274) + *(int *)(self + 0x5400) * -8, (*(std::string *)(self + 0x5470)),0xff,0xff,0xff,1);
          iVar3 = 0;
          ((graphicsclass *)(param_1))->print(0,
                     *(int *)(param_1 + 0x274) + *(int *)(param_1 + 0x84) +
                     *(int *)(self + 0x5400) * -8,(*(std::string *)(self + 0x5478)),0xff,0xff,0xff,1);
        }
        drawleftbutton(self,param_1,0x50,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c), (bool)self[0x27]);
        drawrightbutton(self,param_1,(*(int *)param_1 + -0x50) - *(int *)(param_1 + 0x70),
                        *(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),(bool)self[0x28]);
        return;
      }
      if (param_1[0x14845] != (char)0x0) {
        ofSetColor(0xff,0xff,0xff);
        if (*(int *)(self + 0x28cc) < 1) {
          if ((int)*(unsigned int *)(self + 0x28c8) < 1) {
            if (*(int *)(self + 0x28d4) < 5) {
              iVar3 = *(int *)(self + 0x28d8) + 6;
              *(int *)(self + 0x110) = iVar3;
            }
            else if (*(int *)(self + 0x28b8) ==
                     *(int *)(self + (long)(int)((~-(unsigned int)(self[0x5410] == (char)0x0) & 3) +
                                                *(int *)(self + 0x53bc)) * 4 + 0x28a0)) {
              *(int *)(self + 0x110) = 2;
              *(int *)(self + 0x5448) = 0;
              iVar3 = 2;
              *(int *)(self + 0x544c) = *(int *)(self + 0x28b8);
            }
            else {
              iVar3 = *(int *)(param_1 + 0x147e8);
              *(int *)(self + 0x110) = 3;
              if (iVar3 == 3) {
                iVar3 = 3;
              }
              else {
                ((graphicsclass *)(param_1))->setgametext(3,(std::string("BEST: ") + (*(std::string *)(self + 0x5478))));
                iVar3 = *(int *)(self + 0x110);
              }
            }
            // color1 reused as a text width here, not a color.
            color1 = ((graphicsclass *)(param_1))->len((*(std::string *)(param_1 + (long)iVar3 * 8 + 0x143a0)),1);
            *(int *)(self + 0x118) = color1;
            ((graphicsclass *)(param_1))->updatetopleft(*(int *)(self + 0x110),*(int *)(self + 0x28d0));
          }
          else if ((*(unsigned int *)(self + 0x28c8) & 8) == 0) {
            ((graphicsclass *)(param_1))->updatebigtopleft(0xd,2);
          }
          else {
            ((graphicsclass *)(param_1))->updatebigtopleft(0x14,2);
          }
        }
        else {
          iVar3 = *(int *)(self + 0x28d4);
          *(int *)(self + 0x114) = 0;
          if (iVar3 == 1) {
            iVar3 = ((graphicsclass *)(param_1))->len(std::string("LINE"),2);
            *(int *)(self + 0x114) = iVar3 + 0x1e;
            iVar3 = *(int *)(self + 0x28d4);
          }
          if (iVar3 == 2) {
            iVar3 = ((graphicsclass *)(param_1))->len(std::string("TRIANGLE"),2);
            *(int *)(self + 0x114) = iVar3 + 0x1e;
            iVar3 = *(int *)(self + 0x28d4);
          }
          if (iVar3 == 3) {
            iVar3 = ((graphicsclass *)(param_1))->len(std::string("SQUARE"),2);
            *(int *)(self + 0x114) = iVar3 + 0x1e;
            iVar3 = *(int *)(self + 0x28d4);
          }
          if (iVar3 == 4) {
            iVar3 = ((graphicsclass *)(param_1))->len(std::string("PENTAGON"),2);
            *(int *)(self + 0x114) = iVar3 + 0x1e;
            iVar3 = *(int *)(self + 0x28d4);
          }
          if (iVar3 == 5) {
            iVar3 = ((graphicsclass *)(param_1))->len(std::string("HEXAGON"),2);
            *(int *)(self + 0x114) = iVar3 + 0x1e;
          }
          uVar16 = *(unsigned int *)(self + 0x28cc);
          if ((int)uVar16 < 0) {
            uVar16 = uVar16 + 7;
          }
          if ((uVar16 & 8) == 0) {
            ((graphicsclass *)(param_1))->updatetopleft(4,0);
            ((graphicsclass *)(param_1))->updatebigtopleft(*(int *)(self + 0x28d4) + 0xe,*(int *)(param_1 + 0x84) + -1);
          }
          else {
            ((graphicsclass *)(param_1))->updatetopleft(5,0);
            ((graphicsclass *)(param_1))->updatebigtopleft(*(int *)(self + 0x28d4) + 0x15,*(int *)(param_1 + 0x84) + -1);
          }
        }
        unused_cowptr = unused_strbuf_src;
        local_7c = ((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c;
        (*(std::string *)(self + 0x108)) = ofToString(0);
        iVar3 = (int)(long)(*(std::string *)(self + 0x108)).length();
        if ((long)*(int *)(param_1 + 0x2148) != (long)(*(std::string *)(self + 0x108)).length()) {
          *(int *)(param_1 + 0x2148) = iVar3;
          *(int *)(param_1 + 0x147ec) = 0xffffffff;
        }
        iVar3 = (iVar3 + -1) * *(int *)(param_1 + 0xc0);
        *(int *)(self + 0x114) = iVar3;
        if (self[0x5410] == (char)0x0) {
          ((graphicsclass *)(param_1))->updatetopright(0,iVar3);
        }
        else {
          ((graphicsclass *)(param_1))->updatetopright(1,iVar3);
        }
        ((graphicsclass *)(param_1))->updatetimer(((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c);
        if (self[0x14] != (char)0x0) {
          drawy = (double)*(float *)(param_1 + 0x14824) * *(double *)(param_1 + 0x28) +
                   *(double *)(param_1 + 0x38);
          dVar21 = (double)*(float *)(param_1 + 84000) * *(double *)(param_1 + 0x20) +
                   *(double *)(param_1 + 0x30);
          // idx reused as a texture-frame byte offset here, unrelated to the
          // credits-loop counter role documented at its declaration.
          idx = (long)(*(int *)(self + 0x28b8) % 0x3c) * 0x50;
          ((ofTexture *)(param_1 + idx + 0x12dc0))->draw((float)dVar21, (float)drawy);
          return;
        }
        // idx reused as a texture-frame byte offset here too (see above).
        idx = (long)(*(int *)(self + 0x28b8) % 0x3c) * 0x50;
        ((ofTexture *)(param_1 + idx + 0x12dc0))->draw((float)(*(int *)(param_1 + 84000)), (float)(*(int *)(param_1 + 0x14824)));
        return;
      }
      ofSetColor(0xff,0xff,0xff);
      if (*(int *)(self + 0x28cc) < 1) {
        if (0 < (int)*(unsigned int *)(self + 0x28c8)) {
          if ((*(unsigned int *)(self + 0x28c8) & 8) == 0) {
            iVar3 = *(int *)(param_1 + 0x238);
            ((graphicsclass *)(param_1))->bigprint(iVar3,*(int *)(param_1 + 0x204),std::string("NEW RECORD"),0xff,0xff, 0xff,0,2);
          }
          else {
            iVar3 = *(int *)(param_1 + 0x238);
            ((graphicsclass *)(param_1))->bigprint(iVar3,*(int *)(param_1 + 0x204),std::string("NEW RECORD"),0xa4,0xa4, 0xa4,0,2);
          }
        }
        else if (*(int *)(self + 0x28d4) < 5) {
          // PORT (from disasm @+0x747e): string@0x108 = getlevel(self+0x28d8),
          // the level name. Ghidra dropped the getlevel arg + the sret slot.
          *(std::string *)(self + 0x108) =
              ((gameclass *)(self))->getlevel(*(int *)(self + 0x28d8));
        }
        else {
          if (*(int *)(self + 0x28b8) !=
              *(int *)(self + (long)(int)((~-(unsigned int)(self[0x5410] == (char)0x0) & 3) +
                                         *(int *)(self + 0x53bc)) * 4 + 0x28a0)) {
            // PORT (from disasm @+0x22.. getbest + operator+): "BEST: " + best time
            *(std::string *)(self + 0x108) = std::string("BEST: ") +
                ((gameclass *)(self))->getbest(*(helpclass *)(param_2));
          }
          else {
            *(std::string *)(self + 0x108) = "NEW RECORD";
            *(int *)(self + 0x5448) = 0;
            *(int *)(self + 0x544c) = *(int *)(self + 0x28b8);
          }
        }
        // color1 reused as a text width here, not a color.
        color1 = ((graphicsclass *)(param_1))->len((*(std::string *)(param_1 + (long)*(int *)(self + 0x110) * 8 + 0x143a0)),1);
        *(int *)(self + 0x118) = color1;
        iVar3 = *(int *)(param_1 + 0x238) + *(int *)(self + 0x28d0);
        ((graphicsclass *)(param_1))->print(iVar3,*(int *)(param_1 + 0x204),(*(std::string *)(self + 0x108)),0xff,0xff,0xff, 0);
      }
      else {
        iVar3 = *(int *)(self + 0x28d4);
        *(int *)(self + 0x114) = 0;
        if (iVar3 == 1) {
          iVar3 = ((graphicsclass *)(param_1))->len(std::string("LINE"),2);
          *(int *)(self + 0x114) = iVar3 + *(int *)(param_1 + 0x274);
          iVar3 = *(int *)(self + 0x28d4);
        }
        if (iVar3 == 2) {
          iVar3 = ((graphicsclass *)(param_1))->len(std::string("TRIANGLE"),2);
          *(int *)(self + 0x114) = iVar3 + *(int *)(param_1 + 0x274);
          iVar3 = *(int *)(self + 0x28d4);
        }
        if (iVar3 == 3) {
          iVar3 = ((graphicsclass *)(param_1))->len(std::string("SQUARE"),2);
          *(int *)(self + 0x114) = iVar3 + *(int *)(param_1 + 0x274);
          iVar3 = *(int *)(self + 0x28d4);
        }
        if (iVar3 == 4) {
          iVar3 = ((graphicsclass *)(param_1))->len(std::string("PENTAGON"),2);
          *(int *)(self + 0x114) = iVar3 + *(int *)(param_1 + 0x274);
          iVar3 = *(int *)(self + 0x28d4);
        }
        if (iVar3 == 5) {
          iVar3 = ((graphicsclass *)(param_1))->len(std::string("HEXAGON"),2);
          *(int *)(self + 0x114) = iVar3 + *(int *)(param_1 + 0x274);
        }
        uVar16 = *(unsigned int *)(self + 0x28cc);
        if ((int)uVar16 < 0) {
          uVar16 = uVar16 + 7;
        }
        // PORT (from disasm): "LEVEL UP" small header, then the level NAME
        // (getlevel(self+0x28d4)) big below. Ghidra collapsed both the getlevel
        // arg and its returned string into a bogus std::string("LEVEL UP").
        if ((uVar16 & 8) == 0) {
          iVar7 = *(int *)(param_1 + 0x238);
          ((graphicsclass *)(param_1))->print(iVar7,*(int *)(param_1 + 0x204),std::string("LEVEL UP"),0xff,0xff, 0xff,0);
          iVar3 = *(int *)(param_1 + 0x238);
          ((graphicsclass *)(param_1))->bigprint(iVar3,*(int *)(param_1 + 0x25c),((gameclass *)(self))->getlevel(*(int *)(self + 0x28d4)),0xff,0xff, 0xff,0,2);
        }
        else {
          iVar7 = *(int *)(param_1 + 0x238);
          ((graphicsclass *)(param_1))->print(iVar7,*(int *)(param_1 + 0x204),std::string("LEVEL UP"),0xa4,0xa4, 0xa4,0);
          iVar3 = *(int *)(param_1 + 0x238);
          ((graphicsclass *)(param_1))->bigprint(iVar3,*(int *)(param_1 + 0x25c),((gameclass *)(self))->getlevel(*(int *)(self + 0x28d4)),0xa4,0xa4, 0xa4,0,2);
        }
      }
      local_7c = ((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c;
      // PORT: string@0x108 = whole seconds as text (Ghidra lost the ofToString arg).
      *(std::string *)(self + 0x108) = ofToString(local_7c);
      iVar3 = (int)(long)(*(std::string *)(self + 0x108)).length();
      if ((long)*(int *)(param_1 + 0x2148) != (long)(*(std::string *)(self + 0x108)).length()) {
        *(int *)(param_1 + 0x2148) = iVar3;
        *(int *)(param_1 + 0x147ec) = 0xffffffff;
      }
      *(int *)(self + 0x114) = (iVar3 + -1) * *(int *)(param_1 + 0xc0);
      if (self[0x5410] == (char)0x0) {
        iVar3 = ((*(int *)param_1 - *(int *)(param_1 + 0x4b0)) + *(int *)(param_1 + 0x29c)) -
                *(int *)(self + 0x114);
        ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x204),std::string("TIME"),0xff,0xff,0xff) ;
      }
      else {
        iVar3 = ((*(int *)param_1 - *(int *)(param_1 + 0x4b0)) + *(int *)(param_1 + 0x29c)) -
                *(int *)(self + 0x114);
        ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x204),std::string("HYPER MODE"),0xff,0xff,0xff) ;
      }
      iVar3 = (*(int *)param_1 - *(int *)(param_1 + 0x4b0)) + *(int *)(param_1 + 0x33c) +
              *(int *)(param_1 + 0x284);
      ((graphicsclass *)(param_1))->rbigprint(iVar3,*(int *)(param_1 + 0x204),(*(std::string *)(self + 0x108)),0xd7,0xd7,0xd7,0, 2);
      // PORT: ":CC" sub-second part = ":" + twodigits(frames % 60), drawn small
      // right of the big seconds. (Ghidra tangled the stack-temp reuse here; the
      // disasm shows twodigits + operator+(const char* ":", string), no getbest.)
      {
        std::string frac = std::string(":") +
            ((helpclass *)(param_2))->twodigits(*(int *)(self + 0x28b8) % 0x3c);
        iVar3 = (*(int *)param_1 - *(int *)(param_1 + 0x4b0)) + *(int *)(param_1 + 0x294) +
                *(int *)(param_1 + 0x33c);
        ((graphicsclass *)(param_1))->print(iVar3,*(int *)(param_1 + 0x204) + *(int *)(param_1 + 0x244), frac,0xd7,0xd7,0xd7,0);
      }
      return;
    }
    if (*(int *)(self + 0x53bc) != -2) {
      return;
    }
    if (self[0x5740] == (char)0x0) {
      // PORT: drawimage(int,int,int,bool) is a no-op stub; Ghidra dropped its
      // 3rd int arg (*(param_1+0x12c), recovered from disasm @0x439943).
      ((graphicsclass *)(param_1))->drawimage((*(int *)(self + 0x54fc) == 3),*(int *)(param_1 + 0x128),*(int *)(param_1 + 0x12c), (bool)((char)*(int *)(param_1 + 0x12c) - (char)*(int *)(self + 0x5544)) );
      iVar3 = *(int *)(param_1 + 0x130);
      ((graphicsclass *)(param_1))->print(iVar3,*(int *)(param_1 + 0x134) - *(int *)(self + 0x5544), (*(std::string *)(self + 0x54b0)),0xff,0xff,0xff,0);
    }
    iVar3 = *(int *)(self + 0x53fc);
    *(int *)(self + 0x118) = 0;
    // PORT-approx: iVar7 feeds getbestmenu(stage). The original uses a per-branch
    // constant stage (0..5); Ghidra collapsed them into this garbage read. Best
    // times are empty until a run is recorded, so the selected-stage index is a
    // faithful-enough proxy for the on-screen best-time readouts.
    iVar7 = *(int *)(self + 0x53fc);
    if (iVar3 == 0) {
      iVar3 = *(int *)(param_2 + 0x30);
      iVar9 = *(int *)(param_1 + 0x88);
      ((graphicsclass *)(param_1))->bigprint(iVar9,*(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224), std::string("HEXAGON"),0xff - iVar3,0xc4 - iVar3,0x40,0,2);
      iVar3 = *(int *)(param_1 + 0x8c);
      ((graphicsclass *)(param_1))->print(iVar3,
                 *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                 std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
      iVar3 = *(int *)(param_1 + 0x90);
      ((graphicsclass *)(param_1))->print(iVar3,
                 *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                 std::string("HARD"),0xff,0xff,0xff,0);
      if (self[0x5740] == (char)0x0) {
        iVar3 = *(int *)(param_1 + 0x8c);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
        iVar3 = *(int *)(param_1 + 0x90);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),((gameclass *)(self))->getbestmenu(iVar7, *(helpclass *)(param_2)),0xff,0xff,0xff,0);
        unused_strbuf_b[0] = unused_strbuf_src[0];
      }
      else {
        iVar3 = *(int *)(param_1 + 0x8c);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
        // PORT-simplified (hypermode-only, unreachable until unlocked): the
        // original appends " (" + per-stage hyper-best (self+0x55c0) + ")" to the
        // best time. Ghidra tangled the COW temp reuse; the port shows the plain
        // best time below (the parenthesised hyper-best suffix is dropped).
        iVar3 = *(int *)(param_1 + 0x90);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),((gameclass *)(self))->getbest(*(helpclass *)(param_2)),0xff,0xff,0xff,0);
LAB_0043aef7:
      }
joined_r0x0043da3a:
    }
    else {
      if (iVar3 == 5) {
        iVar3 = *(int *)(param_2 + 0x30);
        iVar9 = *(int *)(param_1 + 0x88);
        ((graphicsclass *)(param_1))->bigprint(iVar9,*(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224), std::string("HEXAGONER"),0xc4 - iVar3,0xff - iVar3,0x40,0,2);
        iVar3 = *(int *)(param_1 + 0x8c);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        iVar3 = *(int *)(param_1 + 0x90);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("HARDER"),0xff,0xff,0xff,0);
        if (self[0x5740] != (char)0x0) {
          iVar3 = *(int *)(param_1 + 0x8c);
          ((graphicsclass *)(param_1))->print(iVar3,
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // PORT-simplified (hypermode-only): plain best time; parenthesised
          // hyper-best suffix (self+0x55e8) dropped — see the 0x55c0 note above.
          iVar3 = *(int *)(param_1 + 0x90);
          ((graphicsclass *)(param_1))->print(iVar3,
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),((gameclass *)(self))->getbest(*(helpclass *)(param_2)),0xff,0xff,0xff,0);
          goto LAB_0043aef7;
        }
        iVar3 = *(int *)(param_1 + 0x8c);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
        iVar3 = *(int *)(param_1 + 0x90);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),((gameclass *)(self))->getbestmenu(iVar7, *(helpclass *)(param_2)),0xff,0xff,0xff,0);
        unused_strbuf_b[0] = unused_strbuf_src[0];
        goto joined_r0x0043da3a;
      }
      if (iVar3 == 4) {
        iVar3 = *(int *)(param_2 + 0x34) - *(int *)(param_2 + 0x34) % 0x10;
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0xf;
        }
        iVar3 = iVar3 >> 4;
        *(int *)(self + 0x114) = iVar3;
        if (iVar3 == 0) {
          iVar3 = *(int *)(param_2 + 0x30);
          iVar9 = *(int *)(param_1 + 0x88);
          ((graphicsclass *)(param_1))->bigprint(iVar9,*(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224), std::string("HEXAGONEST"),0xff - iVar3,0xff - iVar3,0x40,0,2);
          iVar3 = *(int *)(self + 0x114);
        }
        if (iVar3 == 1) {
          iVar3 = *(int *)(param_2 + 0x30);
          ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x88),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224),std::string("HEXAGONEST"),0x40,
                     0xff - iVar3,0xff - iVar3,0,2);
          iVar3 = *(int *)(self + 0x114);
        }
        if (iVar3 == 2) {
          iVar3 = *(int *)(param_2 + 0x30);
          ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x88),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224),std::string("HEXAGONEST"),
                     0xff - iVar3,0x40,0xff - iVar3,0,2);
          iVar3 = *(int *)(self + 0x114);
        }
        if (iVar3 == 3) {
          iVar3 = *(int *)(param_2 + 0x30);
          iVar9 = *(int *)(param_1 + 0x88);
          ((graphicsclass *)(param_1))->bigprint(iVar9,*(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224), std::string("HEXAGONEST"),0x40,0xff - iVar3,0x40,0,2);
        }
        iVar3 = *(int *)(param_1 + 0x8c);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        iVar3 = *(int *)(param_1 + 0x90);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("HARDEST"),0xff,0xff,0xff,0);
        if (self[0x5740] != (char)0x0) {
          iVar3 = *(int *)(param_1 + 0x8c);
          ((graphicsclass *)(param_1))->print(iVar3,
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // PORT-simplified (hypermode-only): plain best time; parenthesised
          // hyper-best suffix (self+0x5610) dropped — see the 0x55c0 note above.
          iVar3 = *(int *)(param_1 + 0x90);
          ((graphicsclass *)(param_1))->print(iVar3,
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),((gameclass *)(self))->getbest(*(helpclass *)(param_2)),0xff,0xff,0xff,0);
          goto LAB_0043aef7;
        }
        iVar3 = *(int *)(param_1 + 0x8c);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
        iVar3 = *(int *)(param_1 + 0x90);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),((gameclass *)(self))->getbestmenu(iVar7, *(helpclass *)(param_2)),0xff,0xff,0xff,0);
        unused_strbuf_b[0] = unused_strbuf_src[0];
        goto joined_r0x0043da3a;
      }
      if (iVar3 == 3) {
        if (*(int *)(self + 0x53c8) != 1) goto LAB_00439a18;
        iVar3 = *(int *)(param_2 + 0x30);
        ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x88),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224),std::string("HEXAGON"),0x40,
                   0x80 - iVar3,0xff - iVar3 / 2,0,2);
        ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x8c),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x90),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("HARDESTER"),0xff,0xff,0xff,0);
        if (self[0x5740] == (char)0x0) {
          ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x8c),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
          ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x90),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),((gameclass *)(self))->getbestmenu(iVar7, *(helpclass *)(param_2)),0xff,0xff,0xff,0);
        }
        else {
          ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x8c),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // PORT-simplified (hypermode-only, unreachable until unlocked): the
          // original value line is best + converttotimer(self+0x5638 record).
          // Ghidra tangled the temp reuse; the port shows the plain best time.
          ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x90),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),((gameclass *)(self))->getbest(*(helpclass *)(param_2)),0xff,0xff,0xff,0);
        }
        iVar3 = *(int *)(param_2 + 0x30);
        ((graphicsclass *)(param_1))->rprint(*(int *)param_1 - *(int *)(param_1 + 0x224),
                   *(int *)(param_1 + 0x74) - *(int *)(param_1 + 0x224),std::string("HYPER MODE"),0x40,
                   0x80 - iVar3,0xff - iVar3 / 2);
      }
      else if (iVar3 == 2) {
        if (*(int *)(self + 0x53cc) != 1) goto LAB_00439a18;
        color1 = *(int *)(param_1 + 0x29e4);
        color2 = *(int *)(param_1 + 0x29bc);
        color3 = *(int *)(param_1 + 0x2994);
        ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x88),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224),std::string("HEXAGONER"),color3,
                   color2,color1,0,2);
        ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x8c),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x90),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("HARDESTEST"),0xff,0xff,0xff,0);
        if (self[0x5740] == (char)0x0) {
          ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x8c),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
          ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x90),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),((gameclass *)(self))->getbestmenu(iVar7, *(helpclass *)(param_2)),0xff,0xff,0xff,0);
        }
        else {
          ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x8c),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // PORT-simplified (hypermode-only): plain best time (see 0x5638 note).
          ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x90),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),((gameclass *)(self))->getbest(*(helpclass *)(param_2)),0xff,0xff,0xff,0);
        }
        color1 = *(int *)(param_1 + 0x29e4);
        color2 = *(int *)(param_1 + 0x29bc);
        color3 = *(int *)(param_1 + 0x2994);
        ((graphicsclass *)(param_1))->rprint(*(int *)param_1 - *(int *)(param_1 + 0x224),
                   *(int *)(param_1 + 0x74) - *(int *)(param_1 + 0x224),std::string("HYPER MODE"),color3,
                   color2,color1);
      }
      else {
        if ((iVar3 != 1) || (*(int *)(self + 0x53d0) != 1)) {
LAB_00439a18:
          color1 = *(int *)(param_1 + 0x2994);
          color2 = *(int *)(param_1 + 0x29e4);
          color3 = *(int *)(param_1 + 0x29bc);
          iVar3 = 0;
          ((graphicsclass *)(param_1))->bigprint(0,*(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224), std::string("LOCKED"),color1,color3,color2,1,2);
          iVar3 = *(int *)(self + 0x53fc);
          if (iVar3 == 3) {
            iVar3 = 0;
            ((graphicsclass *)(param_1))->print(0,
                       *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) +
                       *(int *)(param_1 + 0x84),std::string("COMPLETE HEXAGON TO UNLOCK"),0xff,0xff,0xff,1);
            iVar3 = *(int *)(self + 0x53fc);
          }
          if (iVar3 == 2) {
            iVar3 = 0;
            ((graphicsclass *)(param_1))->print(0,
                       *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) +
                       *(int *)(param_1 + 0x84),std::string("COMPLETE HEXAGONER TO UNLOCK"),0xff,0xff,0xff,1);
            iVar3 = *(int *)(self + 0x53fc);
          }
          if (iVar3 == 1) {
            iVar3 = 0;
            ((graphicsclass *)(param_1))->print(0,
                       *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) +
                       *(int *)(param_1 + 0x84),std::string("COMPLETE HEXAGONEST TO UNLOCK"),0xff,0xff,0xff,1);
          }
          iVar3 = *(int *)param_1 - *(int *)(param_1 + 0x224);
          ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x5458)),0xff,0xff, 0xff);
          *(int *)(self + 0x118) = 1;
          return;
        }
        color1 = *(int *)(param_1 + 0x29e4);
        color2 = *(int *)(param_1 + 0x29bc);
        color3 = *(int *)(param_1 + 0x2994);
        ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x88),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224),std::string("HEXAGONEST"),color3,
                   color2,color1,0,2);
        ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x8c),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x90),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("HARDESTESTEST"),0xff,0xff,0xff,0);
        if (self[0x5740] == (char)0x0) {
          ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x8c),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
          ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x90),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),((gameclass *)(self))->getbestmenu(iVar7, *(helpclass *)(param_2)),0xff,0xff,0xff,0);
        }
        else {
          ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x8c),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // disasm 0x440e35..0x440eb7: holder name + " (" + top-score time + ")"
          ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x90),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),
                     (*(std::string *)(self + 0x5688)) + " (" +
                     ((gameclass *)(self))->converttotimer(*(int *)(self + 0x5714), *(helpclass *)(param_2)) + ")",
                     0xff,0xff,0xff,0);
        }
        color1 = *(int *)(param_1 + 0x29e4);
        color2 = *(int *)(param_1 + 0x29bc);
        color3 = *(int *)(param_1 + 0x2994);
        ((graphicsclass *)(param_1))->rprint(*(int *)param_1 - *(int *)(param_1 + 0x224),
                   *(int *)(param_1 + 0x74) - *(int *)(param_1 + 0x224),std::string("HYPER MODE"),color3,
                   color2,color1);
      }
    }
    if (*(int *)(self + 0x118) != 0) {
      return;
    }
    // ---- in-game banner: level-name @0x5460 centered + username @0x5458 right
    //      (disasm 0x43af6b..0x43b0xx; paused/black variant 0x440f6d) ----
    iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5460)),1);
    *(int *)(self + 0x114) = iVar3 / 2 + 0x28;
    if ((*(int *)(self + 0x53fc) == 1) && (*(int *)(self + 0x53d0) == 1)) {
      ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x78) + 0x14,(*(std::string *)(self + 0x5460)),0,0,0,1);
      ((graphicsclass *)(param_1))->rprint(*(int *)param_1 + -10,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x5458)),0 ,0,0);
      if (self[0x5740] != (char)0x0) {
        return;
      }
      ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x130),
                 *(int *)(param_1 + 0x134) - *(int *)(self + 0x5544),(*(std::string *)(self + 0x54b0)),0,0,0,0);
      return;
    }
    ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x78) + 0x14,(*(std::string *)(self + 0x5460)),0xff,0xff,0xff,1);
    iVar3 = *(int *)param_1 + -10;
    ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x5458)),0xff,0xff,0xff);
  }
  else if (*(int *)(self + 0x53bc) == -1) {
    iVar3 = *(int *)(self + 0x53f8);
    if (iVar3 == 0) {
      iVar3 = 5;
      // disasm 0x43b438: the username lives @0x98b0 (not the hint string @0x5458)
      ((graphicsclass *)(param_1))->print(5,2,(std::string("USERNAME: ") + (*(std::string *)(self + 0x98b0))),0xff,0xff,0xff,0);
      iVar3 = 0;
      ((graphicsclass *)(param_1))->bigprint(0,*(int *)(param_1 + 0x108),std::string("SUPER "),0xff,0xff,0xff,1,5);
      iVar3 = -10;
      ((graphicsclass *)(param_1))->bigprint(0xfffffff6,*(int *)(param_1 + 0x10c),std::string("   HEXAGON"),0xff,0xff, 0xff,1,3);
      if (self[0x5740] != (char)0x0) {
        iVar3 = 600;
        ((graphicsclass *)(param_1))->rprint(600,*(int *)(param_1 + 0x10c) + 0x3c,std::string("ARCADE MODE"),0xff,0xff,0xff);
      }
      if (*(int *)(self + 0xc1b4) == 1) {
        iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5460)),1);
        *(int *)(self + 0x114) = iVar3 / 2 + 0x14;
        iVar7 = 0xe1 - *(int *)(param_2 + 0x30);
        iVar3 = 0;
        ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x110),(*(std::string *)(self + 0x5460)),iVar7,iVar7,iVar7,1 );
      }
      else if (*(int *)(self + 0xc1b4) == 0) {
        iVar3 = *(int *)(self + 0xc1b8);
        if (iVar3 == 0) {
          iVar7 = 0xe1 - *(int *)(param_2 + 0x30);
          iVar3 = 0;
          ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x110) + 0x23,std::string("START GAME"),iVar7,iVar7,iVar7 ,1);
        }
        else {
          if (iVar3 == 1) {
            iVar3 = 0xe1 - *(int *)(param_2 + 0x30);
            ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x110) + 0x23,std::string("OPTIONS"),iVar3,iVar3, iVar3,1);
          }
          else {
            if (iVar3 == 2) {
              iVar3 = 0xe1 - *(int *)(param_2 + 0x30);
              ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x110) + 0x23,std::string("CREDITS"),iVar3,iVar3, iVar3,1);
            }
          }
        }
        iVar3 = ((graphicsclass *)(param_1))->len(std::string("PRESS SPACE TO SELECT"),1);
        *(int *)(self + 0x114) = iVar3 / 2 + 0x14;
        iVar3 = 0;
        ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x6c)) +
                   *(int *)(self + 0x5400) * 0xf,std::string("PRESS SPACE TO SELECT"),0xff,0xff,0xff,1);
      }
      iVar3 = *(int *)param_1 + -10;
      ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x5490)),0xff,0xff,0xff);
    }
    else if (iVar3 == 1) {
      if (*(int *)(self + 0xc1b4) == 1) {
        iVar3 = 5;
        ((graphicsclass *)(param_1))->print(5,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x54a8)),0xff,0xff,0xff,0);
      }
      iVar3 = 0;
      ((graphicsclass *)(param_1))->bigprint(0,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),std::string("CREDITS"),0xff, 0xff,0xff,1,2);
      iVar3 = *(int *)param_1 + -10;
      ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x5458)),0xff,0xff,0xff);
      iVar3 = 0;
      ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x6c),std::string("THANK YOU FOR PLAYING"),0xff, 0xff,0xff,1);
      if ((*(int *)(self + 0x54f8) != 0) && (iVar3 = *(int *)(self + 0x54fc), iVar3 != 6)) {
        if (iVar3 == 3) {
          if (*(int *)(self + 0x53fc) == 0) {
            ((graphicsclass *)(param_1))->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x154) + *(int *)(param_1 + 0x160),std::string("GAME BY"),0xc4
                       ,0xc4,0xc4);
            ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x154), std::string("TERRY CAVANAGH"),0xff,0xff,0xff,0,2);
            ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x154) + *(int *)(param_1 + 0x164),std::string("WWW.DISTRACTIONWARE.COM"),0x80
                       ,0x80,0x80,0);
            ((graphicsclass *)(param_1))->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x158) + *(int *)(param_1 + 0x160),std::string("MUSIC BY"),0xc4
                       ,0xc4,0xc4);
            ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x158), std::string("CHIPZEL"),0xff,0xff,0xff,0,2);
            ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x158) + *(int *)(param_1 + 0x164),std::string("CHIPZELMUSIC.BANDCAMP.COM"),0x80
                       ,0x80,0x80,0);
            ((graphicsclass *)(param_1))->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x15c) + *(int *)(param_1 + 0x160),std::string("VOICE BY"),0xc4
                       ,0xc4,0xc4);
            ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x15c), std::string("JENN FRANK"),0xff,0xff,0xff,0,2);
            ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x15c) + *(int *)(param_1 + 0x164),std::string("WWW.INFINITELIVES.NET"),0x80
                       ,0x80,0x80,0);
            ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 1/2"),0xa4,0xa4,0xa4,1);
          }
          else {
            if (*(int *)(self + 0x53fc) != 1) {
              return;
            }
            ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            idx = 0;
            do {
              iVar3 = *(int *)(param_1 + 8) - *(int *)(param_1 + 0x168);
              ((graphicsclass *)(param_1))->rprint(iVar3,
                         *(int *)(param_1 + 0x174) * (int)idx + *(int *)(param_1 + 0x16c),
                         (*(std::string *)(*(long *)(self + 0x5550) + idx * 8)),0xff,0xff,0xff);
              iVar3 = *(int *)(param_1 + 8) + *(int *)(param_1 + 0x168);
              ((graphicsclass *)(param_1))->print(iVar3,
                         *(int *)(param_1 + 0x174) * (int)idx + *(int *)(param_1 + 0x16c),
                         (*(std::string *)(*(long *)(self + 0x5550) + 0x58 + idx * 8)),0xff,0xff,0xff,0);
              idx = idx + 1;
            } while (idx != 0xb);
            ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 2/2"),0xa4,0xa4,0xa4,1);
          }
        }
        else if (iVar3 == 1) {
          iVar3 = *(int *)(self + 0x53fc);
          if (iVar3 == 0) {
            ((graphicsclass *)(param_1))->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x154) + *(int *)(param_1 + 0x160),std::string("GAME BY"),0xc4
                       ,0xc4,0xc4);
            ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x154), std::string("TERRY CAVANAGH"),0xff,0xff,0xff,0,2);
            ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x154) + *(int *)(param_1 + 0x164),std::string("WWW.DISTRACTIONWARE.COM"),0x80
                       ,0x80,0x80,0);
            ((graphicsclass *)(param_1))->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x158) + *(int *)(param_1 + 0x160),std::string("MUSIC BY"),0xc4
                       ,0xc4,0xc4);
            ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x158), std::string("CHIPZEL"),0xff,0xff,0xff,0,2);
            ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x158) + *(int *)(param_1 + 0x164),std::string("CHIPZELMUSIC.BANDCAMP.COM"),0x80
                       ,0x80,0x80,0);
            ((graphicsclass *)(param_1))->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x15c) + *(int *)(param_1 + 0x160),std::string("VOICE BY"),0xc4
                       ,0xc4,0xc4);
            ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x15c), std::string("JENN FRANK"),0xff,0xff,0xff,0,2);
            ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x15c) + *(int *)(param_1 + 0x164),std::string("WWW.INFINITELIVES.NET"),0x80
                       ,0x80,0x80,0);
            ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 1/3"),0xa4,0xa4,0xa4,1);
          }
          else if (iVar3 == 1) {
            ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            idx = 0;
            do {
              ((graphicsclass *)(param_1))->rprint((*(int *)(param_1 + 8) - *(int *)(param_1 + 0x168)) + -0x1e,
                         *(int *)(param_1 + 0x174) * (int)idx + *(int *)(param_1 + 0x16c),
                         (*(std::string *)(*(long *)(self + 0x5550) + idx * 8)),0xff,0xff,0xff);
              ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 8) + *(int *)(param_1 + 0x168) + -0x1e,
                         *(int *)(param_1 + 0x174) * (int)idx + *(int *)(param_1 + 0x16c),
                         (*(std::string *)(*(long *)(self + 0x5550) + 0x30 + idx * 8)),0xff,0xff,0xff,0);
              idx = idx + 1;
            } while (idx != 6);
            ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 2/3"),0xa4,0xa4,0xa4,1);
          }
          else {
            if (iVar3 != 2) {
              return;
            }
            ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            idx = 0;
            do {
              ((graphicsclass *)(param_1))->rprint((*(int *)(param_1 + 8) - *(int *)(param_1 + 0x168)) + -0x1e, (int)idx * *(int *)(param_1 + 0x174) +
                         *(int *)(param_1 + 0x174) / 2 + *(int *)(param_1 + 0x16c),
                         (*(std::string *)(*(long *)(self + 0x5550) + 0x60 + idx * 8)),0xff,0xff,0xff);
              ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 8) + *(int *)(param_1 + 0x168) + -0x1e, (int)idx * *(int *)(param_1 + 0x174) +
                         *(int *)(param_1 + 0x174) / 2 + *(int *)(param_1 + 0x16c),
                         (*(std::string *)(*(long *)(self + 0x5550) + 0x88 + idx * 8)),0xff,0xff,0xff,0);
              idx = idx + 1;
            } while (idx != 5);
            ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 3/3"),0xa4,0xa4,0xa4,1);
          }
        }
        else {
          if (iVar3 != 5) {
            return;
          }
          iVar3 = *(int *)(self + 0x53fc);
          if (iVar3 == 0) {
            ((graphicsclass *)(param_1))->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x154) + *(int *)(param_1 + 0x160),std::string("GAME BY"),0xc4
                       ,0xc4,0xc4);
            ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x154), std::string("TERRY CAVANAGH"),0xff,0xff,0xff,0,2);
            ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x154) + *(int *)(param_1 + 0x164),std::string("WWW.DISTRACTIONWARE.COM"),0x80
                       ,0x80,0x80,0);
            ((graphicsclass *)(param_1))->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x158) + *(int *)(param_1 + 0x160),std::string("MUSIC BY"),0xc4
                       ,0xc4,0xc4);
            ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x158), std::string("CHIPZEL"),0xff,0xff,0xff,0,2);
            ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x158) + *(int *)(param_1 + 0x164),std::string("CHIPZELMUSIC.BANDCAMP.COM"),0x80
                       ,0x80,0x80,0);
            ((graphicsclass *)(param_1))->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x15c) + *(int *)(param_1 + 0x160),std::string("VOICE BY"),0xc4
                       ,0xc4,0xc4);
            ((graphicsclass *)(param_1))->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x15c), std::string("JENN FRANK"),0xff,0xff,0xff,0,2);
            ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x15c) + *(int *)(param_1 + 0x164),std::string("WWW.INFINITELIVES.NET"),0x80
                       ,0x80,0x80,0);
            ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 1/3"),0xa4,0xa4,0xa4,1);
          }
          else if (iVar3 == 1) {
            ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            idx = 0;
            do {
              ((graphicsclass *)(param_1))->rprint((*(int *)(param_1 + 8) - *(int *)(param_1 + 0x168)) + -0x1e,
                         *(int *)(param_1 + 0x174) * (int)idx + *(int *)(param_1 + 0x16c),
                         (*(std::string *)(*(long *)(self + 0x5550) + idx * 8)),0xff,0xff,0xff);
              ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 8) + *(int *)(param_1 + 0x168) + -0x1e,
                         *(int *)(param_1 + 0x174) * (int)idx + *(int *)(param_1 + 0x16c),
                         (*(std::string *)(*(long *)(self + 0x5550) + 0x30 + idx * 8)),0xff,0xff,0xff,0);
              idx = idx + 1;
            } while (idx != 6);
            ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 2/3"),0xa4,0xa4,0xa4,1);
          }
          else {
            if (iVar3 != 2) {
              return;
            }
            ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            idx = 0;
            do {
              ((graphicsclass *)(param_1))->rprint((*(int *)(param_1 + 8) - *(int *)(param_1 + 0x168)) + -0x1e, (int)idx * *(int *)(param_1 + 0x174) +
                         *(int *)(param_1 + 0x174) / 2 + *(int *)(param_1 + 0x16c),
                         (*(std::string *)(*(long *)(self + 0x5550) + 0x60 + idx * 8)),0xff,0xff,0xff);
              ((graphicsclass *)(param_1))->print(*(int *)(param_1 + 8) + *(int *)(param_1 + 0x168) + -0x1e, (int)idx * *(int *)(param_1 + 0x174) +
                         *(int *)(param_1 + 0x174) / 2 + *(int *)(param_1 + 0x16c),
                         (*(std::string *)(*(long *)(self + 0x5550) + 0x88 + idx * 8)),0xff,0xff,0xff,0);
              idx = idx + 1;
            } while (idx != 5);
            ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 3/3"),0xa4,0xa4,0xa4,1);
          }
        }
        return;
      }
      iVar3 = *(int *)(self + 0x53fc);
      if (iVar3 != 0) {
        if (iVar3 == 1) {
          ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4,1) ;
          idx = 0;
          do {
            iVar3 = (*(int *)(param_1 + 8) - *(int *)(param_1 + 0x168)) + -0x1e;
            ((graphicsclass *)(param_1))->rprint(iVar3,
                       *(int *)(param_1 + 0x174) * (int)idx + *(int *)(param_1 + 0x16c),
                       (*(std::string *)(*(long *)(self + 0x5550) + idx * 8)),0xff,0xff,0xff);
            iVar3 = *(int *)(param_1 + 8) + *(int *)(param_1 + 0x168) + -0x1e;
            ((graphicsclass *)(param_1))->print(iVar3,
                       *(int *)(param_1 + 0x174) * (int)idx + *(int *)(param_1 + 0x16c),
                       (*(std::string *)(*(long *)(self + 0x5550) + 0x30 + idx * 8)),0xff,0xff,0xff,0);
            idx = idx + 1;
          } while (idx != 6);
          ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4), std::string("PAGE 2/3"),0xa4,0xa4,0xa4,1);
        }
        else {
          if (iVar3 != 2) {
            return;
          }
          ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4,1) ;
          idx = 0x60;
          iVar3 = 0;
          do {
            iVar7 = (*(int *)(param_1 + 8) - *(int *)(param_1 + 0x168)) + -0x1e;
            ((graphicsclass *)(param_1))->rprint(iVar7,
                       *(int *)(param_1 + 0x174) * iVar3 +
                       *(int *)(param_1 + 0x174) / 2 + *(int *)(param_1 + 0x16c),(*(std::string *)(*(long *)(self + 0x5550) + idx)),
                       0xff,0xff,0xff);
            iVar7 = *(int *)(param_1 + 8) + *(int *)(param_1 + 0x168) + -0x1e;
            ((graphicsclass *)(param_1))->print(iVar7,
                       *(int *)(param_1 + 0x174) * iVar3 +
                       *(int *)(param_1 + 0x174) / 2 + *(int *)(param_1 + 0x16c),(*(std::string *)(*(long *)(self + 0x5550) + 0x28 + idx)),
                       0xff,0xff,0xff,0);
            iVar3 = iVar3 + 1;
            idx = idx + 8;
          } while (iVar3 != 5);
          ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4), std::string("PAGE 3/3"),0xa4,0xa4,0xa4,1);
        }
        return;
      }
      if (self[0x550c] == (char)0x0) {
        iVar7 = 0;
        iVar3 = 0;
      }
      else {
        iVar3 = *(int *)(param_1 + 0x24c);
        iVar7 = iVar3 * 3;
      }
      iVar9 = *(int *)(param_1 + 0x148);
      ((graphicsclass *)(param_1))->rprint(iVar9,*(int *)(param_1 + 0x29c) + iVar7 + *(int *)(param_1 + 0x160), std::string("GAME BY"),0xc4,0xc4,0xc4);
      iVar9 = *(int *)(param_1 + 0x14c);
      ((graphicsclass *)(param_1))->bigprint(iVar9,*(int *)(param_1 + 0x29c) + iVar7,std::string("TERRY CAVANAGH"),0xff,0xff,0xff,0 ,2);
      iVar9 = *(int *)(param_1 + 0x150);
      ((graphicsclass *)(param_1))->print(iVar9,*(int *)(param_1 + 0x29c) + iVar7 + *(int *)(param_1 + 0x164), std::string("WWW.DISTRACTIONWARE.COM"),0x80,0x80,0x80,0);
      iVar7 = iVar3 * 4;
      iVar9 = *(int *)(param_1 + 0x148);
      ((graphicsclass *)(param_1))->rprint(iVar9,*(int *)(param_1 + 0x3b4) + iVar7 + *(int *)(param_1 + 0x160), std::string("MUSIC BY"),0xc4,0xc4,0xc4);
      iVar9 = *(int *)(param_1 + 0x14c);
      ((graphicsclass *)(param_1))->bigprint(iVar9,*(int *)(param_1 + 0x3b4) + iVar7,std::string("CHIPZEL"),0xff,0xff,0xff,0 ,2);
      iVar9 = *(int *)(param_1 + 0x150);
      ((graphicsclass *)(param_1))->print(iVar9,*(int *)(param_1 + 0x3b4) + iVar7 + *(int *)(param_1 + 0x164), std::string("CHIPZELMUSIC.BANDCAMP.COM"),0x80,0x80,0x80,0);
      iVar9 = iVar3 * 5;
      iVar7 = *(int *)(param_1 + 0x148);
      ((graphicsclass *)(param_1))->rprint(iVar7,*(int *)(param_1 + 0x4cc) + iVar9 + *(int *)(param_1 + 0x160), std::string("VOICE BY"),0xc4,0xc4,0xc4);
      iVar7 = *(int *)(param_1 + 0x14c);
      ((graphicsclass *)(param_1))->bigprint(iVar7,*(int *)(param_1 + 0x4cc) + iVar9,std::string("JENN FRANK"),0xff,0xff,0xff,0 ,2);
      iVar7 = *(int *)(param_1 + 0x150);
      ((graphicsclass *)(param_1))->print(iVar7,*(int *)(param_1 + 0x4cc) + iVar9 + *(int *)(param_1 + 0x164), std::string("WWW.INFINITELIVES.NET"),0x80,0x80,0x80,0);
      iVar7 = *(int *)(param_1 + 0x148);
      iVar3 = iVar3 * 6;
      ((graphicsclass *)(param_1))->rprint(iVar7,*(int *)(param_1 + 0x5e4) + iVar3 + *(int *)(param_1 + 0x160), std::string("PORT BY"),0xc4,0xc4,0xc4);
      iVar7 = *(int *)(param_1 + 0x14c);
      ((graphicsclass *)(param_1))->bigprint(iVar7,*(int *)(param_1 + 0x5e4) + iVar3,std::string("ETHAN LEE"),0xff,0xff,0xff,0 ,2);
      iVar7 = *(int *)(param_1 + 0x150);
      ((graphicsclass *)(param_1))->print(iVar7,*(int *)(param_1 + 0x5e4) + iVar3 + *(int *)(param_1 + 0x164), std::string("FLIBITIJIBIBO.COM"),0x80,0x80,0x80,0);
      iVar3 = 0;
      ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4), std::string("PAGE 1/3"),0xa4,0xa4,0xa4,1);
    }
    else if (iVar3 == 2) {
      iVar3 = *(int *)param_1 + -10;
      ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x5498)),0xff,0xff,0xff);
      uVar16 = *(unsigned int *)(param_2 + 0x30);
      if ((int)uVar16 < 0) {
        uVar16 = uVar16 + 0xf;
      }
      if ((uVar16 & 0x10) == 0) {
        *(int *)(self + 0x114) = 0xff;
        blinklevel = 0xff;
      }
      else {
        *(int *)(self + 0x114) = 200;
        blinklevel = 200;
      }
      iVar3 = 0;
      ((graphicsclass *)(param_1))->bigprint(0,*(int *)(param_1 + 0xd0) - *(int *)(param_1 + 0xd8),std::string("WARNING"), blinklevel,blinklevel,0,1,3);
      color1 = *(int *)(self + 0x114);
      iVar3 = 0;
      ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8),std::string("THIS WILL DELETE YOUR PROGRESS"), color1,color1,0,1);
      color1 = *(int *)(self + 0x114);
      iVar3 = 0;
      ((graphicsclass *)(param_1))->print(0,
                 *(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8) + *(int *)(param_1 + 0xb4),
                 std::string("ARE YOU SURE?"),color1,color1,0,1);
      iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x54a0)),1);
      *(int *)(self + 0x114) = iVar3 / 2 + 0x14;
      iVar3 = 0;
      ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0xdc),(*(std::string *)(self + 0x54a0)),0xff,0xff,0xff,1);
    }
    else if (iVar3 == 3) {
      if (self[0x9a90] != (char)0x0) {
        iVar3 = 5;
        ((graphicsclass *)(param_1))->print(5,*(int *)(param_1 + 0x134),std::string("FAVOURITE"),0xff,0xff,0xff,0);
      }
      iVar3 = *(int *)param_1 + -10;
      ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x5498)),0xff,0xff,0xff);
      if (*(int *)(self + 0x53c8) == 0) {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) / 2,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        ((graphicsclass *)(param_1))->rprint(iVar3,
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) / 2,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) / 2,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        ((graphicsclass *)(param_1))->rprint(iVar3,
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) / 2,std::string("POINT"),0xff,0xff,0xff);
      }
      if (*(int *)(self + 0x53cc) == 0) {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) + *(int *)(param_1 + 0x174)
                   ,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        ((graphicsclass *)(param_1))->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) + *(int *)(param_1 + 0x174)
                   ,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) + *(int *)(param_1 + 0x174)
                   ,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        ((graphicsclass *)(param_1))->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) + *(int *)(param_1 + 0x174)
                   ,std::string("LINE"),0xff,0xff,0xff);
      }
      if (*(int *)(self + 0x53d0) == 0) {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 2,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        ((graphicsclass *)(param_1))->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 2,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 2,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        ((graphicsclass *)(param_1))->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 2,std::string("TRIANGLE"),0xff,0xff,0xff);
      }
      if (*(int *)(self + 0x53e0) == 0) {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 3,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        ((graphicsclass *)(param_1))->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 3,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 3,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        ((graphicsclass *)(param_1))->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 3,std::string("SQUARE"),0xff,0xff,0xff);
      }
      if (*(int *)(self + 0x53e4) == 0) {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 4,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        ((graphicsclass *)(param_1))->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 4,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 4,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        ((graphicsclass *)(param_1))->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 4,std::string("PENTAGON"),0xff,0xff,0xff);
      }
      if (*(int *)(self + 0x53e8) == 0) {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 5,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        ((graphicsclass *)(param_1))->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 5,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 5,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        ((graphicsclass *)(param_1))->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 5,std::string("HEXAGON"),0xff,0xff,0xff);
      }
      iVar3 = 0;
      ((graphicsclass *)(param_1))->bigprint(0,*(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x29c),std::string("ACHIEVEMENTS"), 0xff,0xff,0xff,1,2);
    }
    else {
      if (iVar3 == 4) {
        iVar3 = *(int *)param_1 + -10;
        ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x5458)),0xff,0xff,0xff) ;
        iVar3 = 0;
        ((graphicsclass *)(param_1))->bigprint(0,0x5a,std::string("OPTIONS"),0xff,0xff,0xff,1,3);
        if (self[0x14] == (char)0x0) {
          iVar3 = 0;
          ((graphicsclass *)(param_1))->print(0,0xb4,std::string("CHANGE TO FULLSCREEN"),0xff,0xff,0xff,1);
        }
        else {
          iVar3 = 0;
          ((graphicsclass *)(param_1))->print(0,0xb4,std::string("CHANGE TO WINDOW"),0xff,0xff,0xff,1);
        }
        if (*(int *)(self + 0xc) == 1) {
          ((graphicsclass *)(param_1))->print(0,0xdc,std::string("DISABLE SOUND"),0xff,0xff,0xff,1);
        }
        else {
          iVar3 = 0;
          ((graphicsclass *)(param_1))->print(0,0xdc,std::string("ENABLE SOUND"),0xff,0xff,0xff,1);
        }
        if (*(int *)(self + 0xc1a4) == 1) {
          ((graphicsclass *)(param_1))->print(0,0x104,std::string("DISABLE VSYNC"),0xff,0xff,0xff,1);
        }
        else {
          iVar3 = 0;
          ((graphicsclass *)(param_1))->print(0,0x104,std::string("ENABLE VSYNC"),0xff,0xff,0xff,1);
        }
        if (self[0x5740] == (char)0x0) {
          iVar3 = 0;
          ((graphicsclass *)(param_1))->print(0,300,std::string("ENABLE ARCADE MODE"),0xff,0xff,0xff,1);
        }
        else {
          iVar3 = 0;
          ((graphicsclass *)(param_1))->print(0,300,std::string("DISABLE ARCADE MODE"),0xff,0xff,0xff,1);
        }
        iVar3 = 0;
        ((graphicsclass *)(param_1))->print(0,0x154,std::string("DELETE RECORDS"),0xff,0xff,0xff,1);
        iVar3 = 0;
        ((graphicsclass *)(param_1))->print(0,0x17c,std::string("CHANGE USERNAME"),0xff,0xff,0xff,1);
        if (*(int *)(self + 0xc1b8) != 3) {
          return;
        }
        iVar3 = *(int *)(param_2 + 0x30);
        iVar3 = iVar3 + 0x80;
        ((graphicsclass *)(param_1))->print(0,0x1b8,std::string("FOR ARCADES, TOURNAMENTS, PARTIES AND EVENTS!"),iVar3,iVar3,iVar3,1);
        return;
      }
      if (iVar3 == 5) {
        iVar3 = *(int *)param_1 + -10;
        ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x5458)),0xff,0xff,0xff) ;
        iVar7 = 0;
        if (self[0x550c] != (char)0x0) {
          iVar7 = *(int *)(param_1 + 0x454);
        }
        iVar3 = 0;
        ((graphicsclass *)(param_1))->bigprint(0,*(int *)(param_1 + 0x29c) + iVar7,std::string("LEADERBOARDS"),0xff,0xff,0xff,1,2 );
        // disasm 0x43f3bb..0x43f43b: stagename((6 - menu@0x53fc) % 6) + " GLOBAL HIGHSCORES"
        ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x350) + iVar7,
                   ((gameclass *)(self))->stagename((6 - *(int *)(self + 0x53fc)) % 6) + " GLOBAL HIGHSCORES",
                   0xff,0xff,0xff,1);
        iVar3 = *(int *)(param_1 + 0x1a34);
        ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x5bc) + iVar7,std::string("FETCHING DATA FROM SCOREOID"),0xff,0xff,0xff );
        iVar3 = *(int *)(param_1 + 0x1a34) - *(int *)(param_2 + 0x30) / 10;
        ((graphicsclass *)(param_1))->rprint(iVar3,iVar7 + *(int *)(param_1 + 0x620),std::string("PLEASE WAIT"),0xc0,0xc0,0xc0 );
      }
      else {
        if (iVar3 == 6) {
          iVar3 = *(int *)param_1 + -10;
          ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x5458)),0xff,0xff, 0xff);
          iVar3 = 0;
          if (self[0x550c] != (char)0x0) {
            iVar3 = *(int *)(param_1 + 0x454);
          }
          iVar7 = 0;
          ((graphicsclass *)(param_1))->bigprint(0,iVar3 + *(int *)(param_1 + 0x29c),std::string("LEADERBOARDS"),0xff,0xff,0xff,1 ,2);
          // disasm 0x43f77f..: stagename((6 - menu@0x53fc) % 6) + " TOP 500 - VERSUS FRIENDS"
          ((graphicsclass *)(param_1))->print(0,iVar3 + *(int *)(param_1 + 0x350),
                     ((gameclass *)(self))->stagename((6 - *(int *)(self + 0x53fc)) % 6) + " TOP 500 - VERSUS FRIENDS",
                     0xff,0xff,0xff,1 );
          iVar7 = 0;
          ((graphicsclass *)(param_1))->print(0,iVar3 + *(int *)(param_1 + 0x8b4),std::string("PRESS UP AND DOWN TO SCROLL"),0xff,0xff,0xff,1 );
          iVar7 = 0;
          ((graphicsclass *)(param_1))->print(0,iVar3 + *(int *)(param_1 + 0x918),std::string("PRESS LEFT AND RIGHT TO CHANGE PAGE"),0xff,0xff,0xff,1 );
          iVar7 = *(int *)(self + 0x95e8);
          if (iVar7 == 0) {
            if (*(int *)(self + 0x95ec) == 0) {
              iVar7 = *(int *)(param_2 + 0x30) + 0x80;
              ((graphicsclass *)(param_1))->print(0,iVar3 + *(int *)(param_1 + 0x5bc),std::string("ERROR: SCORES UNAVAILABLE"),iVar7,iVar7, iVar7,1);
            }
            else {
              iVar7 = *(int *)(param_2 + 0x30) + 0x80;
              ((graphicsclass *)(param_1))->print(0,iVar3 + *(int *)(param_1 + 0x594),std::string("ADD FRIENDS ON STEAM TO"),iVar7,iVar7, iVar7,1);
              iVar7 = *(int *)(param_2 + 0x30) + 0x80;
              ((graphicsclass *)(param_1))->print(0,iVar3 + *(int *)(param_1 + 0x5f8),std::string("FILL THIS LEADERBOARD"),iVar7,iVar7, iVar7,1);
            }
            iVar7 = *(int *)(self + 0x95e8);
          }
          if (iVar7 == 1) {
            iVar7 = *(int *)(param_2 + 0x30);
            iVar7 = iVar7 + 0x80;
            ((graphicsclass *)(param_1))->print(0,iVar3 + *(int *)(param_1 + 0x594),std::string("ADD FRIENDS ON STEAM TO"),iVar7,iVar7, iVar7,1);
            iVar7 = *(int *)(param_2 + 0x30) + 0x80;
            ((graphicsclass *)(param_1))->print(0,iVar3 + *(int *)(param_1 + 0x5f8),std::string("FILL THIS LEADERBOARD"),iVar7,iVar7, iVar7,1);
          }
          uVar16 = *(unsigned int *)(self + 0xc1b8);
          uVar15 = uVar16;
          do {
            if ((uVar15 < 500) && ((int)uVar15 < *(int *)(self + 0x95e8))) {
              // row entry (disasm 0x43f978..0x43faa0): rank int @ (row+0x576)*0x10+0x14,
              // name string @ +8, score int @ +0x10
              uVar16 = *(unsigned int *)(self + 0x95f0);
              if (uVar16 == uVar15) {
                iVar9 = *(int *)(param_2 + 0x30);
                rowy = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1444);
                ((graphicsclass *)(param_1))->rprint(rowy, iVar3 + *(int *)(param_1 + (long)(int)((uVar15 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),ofToString<int>(*(int *)(self + ((long)(int)uVar16 + 0x576) * 0x10 + 0x14)), 0xff - iVar9,0x80,0x80);
                iVar9 = *(int *)(param_2 + 0x30);
                rowy = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1480);
                ((graphicsclass *)(param_1))->print(rowy, iVar3 + *(int *)(param_1 + (long)(int)((uVar16 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),(*(std::string *)(self + ((long)(int)uVar16 + 0x576) * 0x10 + 8)), 0xff - iVar9,0x80,0x80,0);
                iVar9 = *(int *)(param_2 + 0x30);
                iVar7 = *(int *)(self + 0x5400) * 0x32 + *(int *)(param_1 + 0x1af4);
                ((graphicsclass *)(param_1))->rprint(iVar7, iVar3 + *(int *)(param_1 + (long)(int)((uVar16 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),((gameclass *)(self))->converttotimer(*(int *)(self + ((long)(int)uVar16 + 0x576) * 0x10 + 0x10), *(helpclass *)(param_2)), 0xff - iVar9,0x80,0x80);
              }
              else {
                iVar9 = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1444);
                ((graphicsclass *)(param_1))->rprint(iVar9, iVar3 + *(int *)(param_1 + (long)(int)((uVar15 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),ofToString<int>(*(int *)(self + ((long)(int)uVar15 + 0x576) * 0x10 + 0x14)),0xc0, 0xc0,0xc0);
                iVar9 = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1480);
                ((graphicsclass *)(param_1))->print(iVar9, iVar3 + *(int *)(param_1 + (long)(int)((uVar15 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),(*(std::string *)(self + ((long)(int)uVar15 + 0x576) * 0x10 + 8)),0xc0, 0xc0,0xc0,0);
                iVar7 = *(int *)(self + 0x5400) * 0x32 + *(int *)(param_1 + 0x1af4);
                ((graphicsclass *)(param_1))->rprint(iVar7, iVar3 + *(int *)(param_1 + (long)(int)((uVar15 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),((gameclass *)(self))->converttotimer(*(int *)(self + ((long)(int)uVar15 + 0x576) * 0x10 + 0x10), *(helpclass *)(param_2)),0xc0, 0xc0,0xc0);
              }
              uVar16 = *(unsigned int *)(self + 0xc1b8);
            }
            uVar15 = uVar15 + 1;
          } while ((int)uVar15 <= (int)(uVar16 + 0xb));
          return;
        }
        if (iVar3 == 7) {
          iVar3 = *(int *)param_1 + -10;
          ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x5458)),0xff,0xff, 0xff);
          iVar3 = 0;
          if (self[0x550c] != (char)0x0) {
            iVar3 = *(int *)(param_1 + 0x454);
          }
          iVar7 = 0;
          ((graphicsclass *)(param_1))->bigprint(0,iVar3 + *(int *)(param_1 + 0x29c),std::string("LEADERBOARDS"),0xff,0xff,0xff,1 ,2);
          // disasm 0x4400cc..0x440116: stagename((6 - menu@0x53fc) % 6) + " GLOBAL HIGHSCORES"
          ((graphicsclass *)(param_1))->print(0,iVar3 + *(int *)(param_1 + 0x350),
                     ((gameclass *)(self))->stagename((6 - *(int *)(self + 0x53fc)) % 6) + " GLOBAL HIGHSCORES",
                     0xff,0xff,0xff,1 );
          iVar7 = 0;
          ((graphicsclass *)(param_1))->print(0,iVar3 + *(int *)(param_1 + 0x8b4),std::string("PRESS UP AND DOWN TO SCROLL"),0xff,0xff,0xff,1 );
          if (*(int *)(self + 0x95ec) == 0) {
            iVar7 = *(int *)(param_2 + 0x30) + 0x80;
            ((graphicsclass *)(param_1))->print(0,iVar3 + *(int *)(param_1 + 0x5bc),std::string("ERROR: SCORES UNAVAILABLE"),iVar7,iVar7, iVar7,1);
          }
          uVar16 = *(unsigned int *)(self + 0xc1b8);
          if ((int)uVar16 < 0) {
            *(int *)(self + 0xc1b8) = 0;
            uVar16 = 0;
          }
          do {
            if ((uVar16 < 500) && ((int)uVar16 < *(int *)(self + 0x95ec))) {
              // row entry (base 0x76a, same layout as menu 6): rank @ +0x14,
              // name @ +8, score @ +0x10
              uVar15 = *(unsigned int *)(self + 0x95f4);
              if (uVar15 == uVar16) {
                iVar9 = *(int *)(param_2 + 0x30);
                rowy = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1444);
                ((graphicsclass *)(param_1))->rprint(rowy, iVar3 + *(int *)(param_1 + (long)(int)((uVar16 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),ofToString<int>(*(int *)(self + ((long)(int)uVar15 + 0x76a) * 0x10 + 0x14)), 0xff - iVar9,0x80,0x80);
                iVar9 = *(int *)(param_2 + 0x30);
                rowy = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1480);
                ((graphicsclass *)(param_1))->print(rowy, iVar3 + *(int *)(param_1 + (long)(int)((uVar15 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),(*(std::string *)(self + ((long)(int)uVar15 + 0x76a) * 0x10 + 8)), 0xff - iVar9,0x80,0x80,0);
                iVar9 = *(int *)(param_2 + 0x30);
                iVar7 = *(int *)(self + 0x5400) * 0x32 + *(int *)(param_1 + 0x1af4);
                ((graphicsclass *)(param_1))->rprint(iVar7, iVar3 + *(int *)(param_1 + (long)(int)((uVar15 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),((gameclass *)(self))->converttotimer(*(int *)(self + ((long)(int)uVar15 + 0x76a) * 0x10 + 0x10), *(helpclass *)(param_2)), 0xff - iVar9,0x80,0x80);
              }
              else {
                iVar9 = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1444);
                ((graphicsclass *)(param_1))->rprint(iVar9, iVar3 + *(int *)(param_1 + (long)(int)((uVar16 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),ofToString<int>(*(int *)(self + ((long)(int)uVar16 + 0x76a) * 0x10 + 0x14)),0xc0, 0xc0,0xc0);
                iVar9 = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1480);
                ((graphicsclass *)(param_1))->print(iVar9, iVar3 + *(int *)(param_1 + (long)(int)((uVar16 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),(*(std::string *)(self + ((long)(int)uVar16 + 0x76a) * 0x10 + 8)),0xc0, 0xc0,0xc0,0);
                iVar7 = *(int *)(self + 0x5400) * 0x32 + *(int *)(param_1 + 0x1af4);
                ((graphicsclass *)(param_1))->rprint(iVar7, iVar3 + *(int *)(param_1 + (long)(int)((uVar16 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),((gameclass *)(self))->converttotimer(*(int *)(self + ((long)(int)uVar16 + 0x76a) * 0x10 + 0x10), *(helpclass *)(param_2)),0xc0, 0xc0,0xc0);
              }
            }
            uVar16 = uVar16 + 1;
          } while ((int)uVar16 <= *(int *)(self + 0xc1b8) + 0xb);
          return;
        }
        if (iVar3 == 8) {
          iVar3 = *(int *)param_1 + -10;
          ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x134),(*(std::string *)(self + 0x5458)),0xff,0xff, 0xff);
          iVar3 = 0;
          ((graphicsclass *)(param_1))->bigprint(0,0x2d,std::string("JOYPAD SETTINGS"),0xff,0xff,0xff,1,2);
          // PORT (SCOPE-CUT joypad config, faithfully reconstructed): the original
          // built each label into a reused stack temp then printed it; Ghidra
          // rendered every temp as std::string("JOYPAD SETTINGS"). Restored to the
          // real labels and gc->getcontrolname(code) results (getcontrolname is
          // const — no game-state side effects).
          if (self[0x98] == (char)0x0) {
            ((graphicsclass *)(param_1))->print(0,0x6e,std::string("ENABLE JOYPAD"),0xff,0xff,0xff,1);
          }
          else {
            ((graphicsclass *)(param_1))->print(0,0x6e,std::string("DISABLE JOYPAD"),0xff,0xff,0xff,1);
            if (*(int *)(self + 0x94) != 0) {
              ((graphicsclass *)(param_1))->print(0,0x96,std::string("SWITCH TO XBOX MODE"),0xff,0xff,0xff,1);
              if (self[0x99] != (char)0x0) {
                iVar3 = *(int *)(param_2 + 0x30) + 0x80;
                ((graphicsclass *)(param_1))->rprint(0x224,*(int *)(self + 0xc1b8) * 0x28 + 0x6e,std::string("???"), iVar3,iVar3,iVar3);
              }
              ((graphicsclass *)(param_1))->print(0xdc,0xbe,std::string("LEFT: "),0xff,0xff,0xff,0);
              if ((self[0x99] == (char)0x0) || (*(int *)(self + 0xc1b8) != 2)) {
                ((graphicsclass *)(param_1))->rprint(0x224,0xbe,((gameclass *)(self))->getcontrolname(*(std::string *)(self + 0x50)),0xc4,0xc4,0xc4);
              }
              ((graphicsclass *)(param_1))->print(0xdc,0xe6,std::string("RIGHT: "),0xff,0xff,0xff,0);
              if ((self[0x99] == (char)0x0) || (*(int *)(self + 0xc1b8) != 3)) {
                ((graphicsclass *)(param_1))->rprint(0x224,0xe6,((gameclass *)(self))->getcontrolname(*(std::string *)(self + 0x58)),0xc4,0xc4,0xc4);
              }
              ((graphicsclass *)(param_1))->print(0xdc,0x10e,std::string("ACTION: "),0xff,0xff,0xff,0);
              if ((self[0x99] == (char)0x0) || (*(int *)(self + 0xc1b8) != 4)) {
                ((graphicsclass *)(param_1))->rprint(0x224,0x10e,((gameclass *)(self))->getcontrolname(*(std::string *)(self + 0x60)),0xc4,0xc4,0xc4);
              }
              ((graphicsclass *)(param_1))->print(0xdc,0x136,std::string("BACK: "),0xff,0xff,0xff,0);
              if ((self[0x99] == (char)0x0) || (*(int *)(self + 0xc1b8) != 5)) {
                ((graphicsclass *)(param_1))->rprint(0x224,0x136,((gameclass *)(self))->getcontrolname(*(std::string *)(self + 0x68)),0xc4,0xc4,0xc4);
              }
              ((graphicsclass *)(param_1))->print(0xdc,0x15e,std::string("SCORES: "),0xff,0xff,0xff,0);
              if ((self[0x99] == (char)0x0) || (*(int *)(self + 0xc1b8) != 6)) {
                ((graphicsclass *)(param_1))->rprint(0x224,0x15e,((gameclass *)(self))->getcontrolname(*(std::string *)(self + 0x70)),0xc4,0xc4,0xc4);
              }
              ((graphicsclass *)(param_1))->print(0xdc,0x186,std::string("UP: "),0xff,0xff,0xff,0);
              if ((self[0x99] == (char)0x0) || (*(int *)(self + 0xc1b8) != 7)) {
                ((graphicsclass *)(param_1))->rprint(0x224,0x186,((gameclass *)(self))->getcontrolname(*(std::string *)(self + 0x40)),0xc4,0xc4,0xc4);
              }
              ((graphicsclass *)(param_1))->print(0xdc,0x1ae,std::string("DOWN: "),0xff,0xff,0xff,0);
              if ((self[0x99] != (char)0x0) && (*(int *)(self + 0xc1b8) == 8)) {
                return;
              }
              ((graphicsclass *)(param_1))->rprint(0x224,0x1ae,((gameclass *)(self))->getcontrolname(*(std::string *)(self + 0x48)),0xc4,0xc4,0xc4);
              return;
            }
            ((graphicsclass *)(param_1))->print(0,0x96,std::string("CUSTOMIZE CONTROLS"),0xff,0xff,0xff,1);
            iVar3 = *(int *)(param_2 + 0x30) + 0x80;
            ((graphicsclass *)(param_1))->print(0,0x104,std::string("JOYPAD IS AUTO CONFIGURED"),iVar3,iVar3,iVar3,1);
            iVar3 = *(int *)(param_2 + 0x30) + 0x80;
            ((graphicsclass *)(param_1))->print(0,0x11d,std::string("FOR XBOX 360 PADS"),iVar3,iVar3,iVar3,1);
          }
          return;
        }
        if (iVar3 == 9) {
          // PORT (SCOPE-CUT username entry — typed-text input is out of scope):
          // reconstructed so it compiles/renders. The A..Z on-screen keyboard is
          // ofToString(char) per key; Ghidra rendered every letter temp as "_".
          ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0x3b4),std::string("ENTER YOUR NAME FOR ONLINE LEADERBOARDS"),0xc4,0xc4,0xc4,1) ;
          if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
            ((graphicsclass *)(param_1))->bigprint(0,*(int *)(param_1 + 0x544),(*(std::string *)(self + 0x98b0)),0xff,0xff,0xff, 1,2);
          }
          else {
            ((graphicsclass *)(param_1))->bigprint(0,*(int *)(param_1 + 0x544),(*(std::string *)(self + 0x98b0)),0xff,0xff,0xff, 1,2);
            color1 = *(int *)(param_1 + 0x5b4);
            iVar3 = *(int *)(param_1 + 0x17c4);
            iVar7 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x98b0)),2);
            ((graphicsclass *)(param_1))->bigprint(iVar3 + iVar7 / 2,color1,std::string("_"),0xff,0xff,0xff,0,2);
          }
          keyxptr = param_1 + 0x121c;
          keych = 'A';
          do {
            std::string letter(1, keych);
            iVar3 = *(int *)keyxptr;
            ((graphicsclass *)(param_1))->print(iVar3,*(int *)(param_1 + 0x724),letter,0xd7,0xd7, 0xd7,0);
            keych = keych + '\x01';
            keyxptr = keyxptr + 0x68;
          } while (keych != '[');
          iVar3 = *(int *)(param_1 + 0x1cac);
          ((graphicsclass *)(param_1))->print(iVar3,*(int *)(param_1 + 0x724),std::string(" "),0xd7,0xd7, 0xd7,0);  // PORT: space-bar key
          iVar3 = *(int *)(param_1 + (long)(*(int *)param_1 + -0x14) * 4 + 0x119c);
          ((graphicsclass *)(param_1))->rprint(iVar3,*(int *)(param_1 + 0x79c),std::string("DEL  END"),0xd7,0xd7, 0xd7);
        }
        else {
          if (iVar3 != 10) {
            return;
          }
          iVar3 = 0;
          ((graphicsclass *)(param_1))->bigprint(0,*(int *)(param_1 + 0xd0),std::string("OVERSCAN SETTINGS"),0xff,0xff,0xff,1,2 );
          iVar3 = 0;
          ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8), std::string("USE OUYA D-PAD TO ADJUST TV OVERSCAN"),0xc4,0xc4,0xc4,1);
          iVar3 = 0;
          ((graphicsclass *)(param_1))->print(0, ((*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8) +
                      *(int *)(param_1 + 0xb4)) - *(int *)(param_1 + 0x17c)) -
                     *(int *)(param_1 + 0x20c),std::string("PRESS O BUTTON TO START GAME"),0xc4,0xc4,0xc4,1);
        }
      }
    }
  }
  else {
    if (*(int *)(self + 0x53bc) < 0) {
      return;
    }
    if (*(int *)(self + 0x551c) < 1) {
      if (self[0x5740] == (char)0x0) {
        // disasm 0x439ed5..0x439f12: drawimage(sel = (mode@0x54fc==3), x = gfx+0x128,
        // y = gfx+0x12c - fade@0x5544 - 15*offset@0x5400, flip=false)
        ((graphicsclass *)(param_1))->drawimage(
                   (*(int *)(self + 0x54fc) == 3) ? 1 : 0,
                   *(int *)(param_1 + 0x128),
                   (*(int *)(param_1 + 0x12c) - *(int *)(self + 0x5544)) +
                   *(int *)(self + 0x5400) * -0xf, false);
        iVar3 = *(int *)(param_1 + 0x130);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(self + 0x5400) * -0xf +
                   (*(int *)(param_1 + 0x134) - *(int *)(self + 0x5544)),(*(std::string *)(self + 0x54b0)),0xff, 0xff,0xff,0);
      }
      // ---- game-over "LAST m:ss" readout (disasm 0x439fa0..0x43a1d7) ----
      {
        int t = *(int *)(self + 0x28b8);
        *(std::string *)(self + 0x108) = ofToString<int>(t / 0x3c);
        iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x72c));
        ((graphicsclass *)(param_1))->print(iVar3,*(int *)(param_1 + 0xe0),std::string("LAST"),0xff,0xff,0xff,0);
        iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0x104)) - *(int *)(param_1 + 0x360));
        ((graphicsclass *)(param_1))->rbigprint(iVar3,*(int *)(param_1 + 0xe0) - *(int *)(param_1 + 0x13c), (*(std::string *)(self + 0x108)),0xd7,0xd7,0xd7,0,2);
        iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0x104)) - *(int *)(param_1 + 0x350));
        ((graphicsclass *)(param_1))->print(iVar3, (*(int *)(param_1 + 0xe0) + *(int *)(param_1 + 0xbc)) - *(int *)(param_1 + 0x13c), std::string(":") + ofToString<std::string>(((helpclass *)(param_2))->twodigits(t % 0x3c)),0xd7,0xd7,0xd7,0);
      }
      // ---- "BEST m:ss" / "NEW RECORD" / "NEW HIGH SCORE" (0x43a1e0..0x43a4cd) ----
      if ((self[0x5740] == (char)0x0) || (*(int *)(self + 0x5748) < 0)) {
        iVar3 = *(int *)(self + 0x53bc);
        iVar7 = (self[0x5410] == (char)0x0) ? 0 : 3;
        int tb = *(int *)(self + (long)(iVar3 + iVar7) * 4 + 0x28a0);
        if (*(int *)(self + 0x28b8) != tb) {
          *(std::string *)(self + 0x108) = ofToString<int>(tb / 0x3c);
          iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x6ac));
          ((graphicsclass *)(param_1))->print(iVar3,*(int *)(param_1 + 0xe8),std::string("BEST"),0xff,0xff,0xff ,0);
          iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0x104)) - *(int *)(param_1 + 0x2e8));
          ((graphicsclass *)(param_1))->rbigprint(iVar3,*(int *)(param_1 + 0xe8) - *(int *)(param_1 + 0x13c), (*(std::string *)(self + 0x108)),0xd7,0xd7,0xd7,0,2);
          iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0x104)) - *(int *)(param_1 + 0x2d8));
          ((graphicsclass *)(param_1))->print(iVar3, (*(int *)(param_1 + 0xe8) + *(int *)(param_1 + 0xbc)) -
                     *(int *)(param_1 + 0x13c),std::string(":") + ofToString<std::string>(((helpclass *)(param_2))->twodigits(tb % 0x3c)),0xd7,0xd7,0xd7,0);
        }
        else {
          iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x65c));
          ((graphicsclass *)(param_1))->print(iVar3,*(int *)(param_1 + 0xe8),std::string("NEW RECORD"),0xff,0xff,0xff,0 );
        }
      }
      else {
        iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x65c));
        ((graphicsclass *)(param_1))->print(iVar3,*(int *)(param_1 + 0xe8),std::string("NEW HIGH SCORE"),0xff,0xff,0xff,0 );
      }
      // ---- left panel: "LEVEL n" + level name / NEXT LEVEL AT (0x43a4e0..0x43a760,
      //      rank>5 branch 0x43b870, rank<5 branch 0x43ba61) ----
      if (self[0x5740] == (char)0x0) {
        int rank = *(int *)(self + 0x28d4);
        if (rank < 6) {
          *(int *)(self + 0x118) = ((graphicsclass *)(param_1))->len(std::string("LEVEL ") + ofToString<int>(rank + 1),2);
          *(int *)(self + 0x114) = *(int *)(param_1 + 0x404) - *(int *)(self + 0x118) / 2;
          iVar7 = *(int *)(self + 0x5400) * -0x3c + *(int *)(self + 0x114) +
                  *(int *)(param_1 + 0xfc) + *(int *)(param_1 + 0x11c);
          ((graphicsclass *)(param_1))->bigprint(iVar7,*(int *)(param_1 + 0xe0),std::string("LEVEL ") + ofToString<int>(rank + 1),0xff,0xff,0xff ,0,2);
          iVar7 = *(int *)(self + 0x5400) * -0x3c + *(int *)(self + 0x114) + *(int *)(self + 0x118) + *(int *)(param_1 + 0xfc) + *(int *)(param_1 + 0x11c);
          ((graphicsclass *)(param_1))->rprint(iVar7,*(int *)(param_1 + 0xe0) + *(int *)(param_1 + 0xd8), ((gameclass *)(self))->getlevel(rank),0xff,0xff,0xff);
        }
        else {
          *(int *)(self + 0x118) = ((graphicsclass *)(param_1))->len(std::string("LEVEL ") + ofToString<int>(6),2);
          *(int *)(self + 0x114) = *(int *)(param_1 + 0x404) - *(int *)(self + 0x118) / 2;
          iVar7 = *(int *)(self + 0x5400) * -0x3c + *(int *)(self + 0x114) +
                  *(int *)(param_1 + 0xfc) + *(int *)(param_1 + 0x11c);
          ((graphicsclass *)(param_1))->bigprint(iVar7,*(int *)(param_1 + 0xe0),std::string("LEVEL ") + ofToString<int>(6),0xff,0xff,0xff ,0,2);
          iVar7 = *(int *)(self + 0x5400) * -0x3c + *(int *)(self + 0x114) + *(int *)(self + 0x118) + *(int *)(param_1 + 0xfc) + *(int *)(param_1 + 0x11c);
          ((graphicsclass *)(param_1))->rprint(iVar7,*(int *)(param_1 + 0xe0) + *(int *)(param_1 + 0xd8), std::string("HEXAGON"),0xff,0xff,0xff);
        }
        if (*(int *)(self + 0x28d4) < 5) {
          iVar7 = *(int *)(self + 0x5400) * -0x3c + *(int *)(param_1 + 0x42c) +
                  *(int *)(param_1 + 0xfc);
          ((graphicsclass *)(param_1))->print(iVar7,*(int *)(param_1 + 0xec),std::string("NEXT LEVEL AT"),0xff,0xff,0xff ,0);
          iVar3 = *(int *)(self + 0x5400) * -0x3c + *(int *)(param_1 + 0x51c) +
                  *(int *)(param_1 + 0xfc);
          ((graphicsclass *)(param_1))->print(iVar3,*(int *)(param_1 + 0xec) + *(int *)(param_1 + 0x84), ((gameclass *)(self))->rankuptime(*(int *)(self + 0x28d4)),0xff,0xff,0xff,0);
        }
        else {
          iVar3 = *(int *)(self + 0x5400) * -0x3c + *(int *)(param_1 + 0x42c) +
                  *(int *)(param_1 + 0xfc) + *(int *)(param_1 + 0x140) + -5;
          ((graphicsclass *)(param_1))->print(iVar3,*(int *)(param_1 + 0x84) / 2 + *(int *)(param_1 + 0xec), std::string("STAGE COMPLETE"),0xff,0xff,0xff,0);
        }
      }
      else {
        iVar7 = *(int *)(self + 0x5400) * -0x3c + 0x1e;
        ((graphicsclass *)(param_1))->bigprint(iVar7,*(int *)(param_1 + 0xe0) + -0x46,std::string("HIGH SCORES"),0xff,0xff,0xff, 0,2);
        iVar9 = 0;
        iVar7 = 0;
        do {
          local_98 = *(int *)(self + 0x5748);
          if (local_98 == iVar7) {
            color1 = *(int *)(param_1 + 0x29e0);
            if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
              color2 = *(int *)(param_1 + 0x29b8);
              color3 = *(int *)(param_1 + 0x2990);
              // disasm 0x43bfd7..0x43c0c9: entered name + two-space pad, right-aligned
              // by len("W") on the skewed column
              iVar8 = *(int *)(param_1 + 0xe0);
              rowy = *(int *)(self + 0x5400);
              dVar21 = *(double *)(self + 0x5530);
              iVar6 = ((graphicsclass *)(param_1))->len(std::string("W"),1);
              rowy = (int)((((double)(local_98 * 0x1b) * dVar21 + (double)(rowy * -0x3c + 0xc6)) - (double)iVar6) - DAT_007880b8);
              ((graphicsclass *)(param_1))->rprint(rowy,local_98 * 0x1b + iVar8,(*(std::string *)(self + (long)(iVar7 + *(int *)(self + 0x574c)) * 8 + 0x55c0)) + "  ",color3,color2,color1 );
            }
            else {
              color2 = *(int *)(param_1 + 0x2990);
              color3 = *(int *)(param_1 + 0x29b8);
              iVar8 = *(int *)(param_1 + 0xe0);
              iVar6 = local_98 * 0x1b;
              rowy = *(int *)(self + 0x5400);
              dVar21 = *(double *)(self + 0x5530);
              iVar5 = ((graphicsclass *)(param_1))->len(std::string("W"),1);
              rowy = (int)((((double)iVar6 * dVar21 + (double)(rowy * -0x3c + 0xc6)) - (double)iVar5) - DAT_007880b8);
              ((graphicsclass *)(param_1))->rprint(rowy,iVar8 + iVar6,(*(std::string *)(self + (long)(iVar7 + *(int *)(self + 0x574c)) * 8 + 0x55c0)) + "  ",color2,color3,color1);
              color1 = *(int *)(param_1 + 0x29b8);
              color2 = *(int *)(param_1 + 0x2990);
              color3 = *(int *)(param_1 + 0x29e0);
              rowy = (int)((double)(*(int *)(self + 0x5400) * -0x3c + 0xc6) + (double)iVar6 * *(double *)(self + 0x5530));
              ((graphicsclass *)(param_1))->rprint(rowy,iVar6 + *(int *)(param_1 + 0xe0),std::string("_"),color2, color1,color3);
            }
            local_98 = local_98 * 0x1b;
            color1 = *(int *)(param_1 + 0x29b8);
            color2 = *(int *)(param_1 + 0x2990);
            color3 = *(int *)(param_1 + 0x29e0);
            rowy = (int)((double)(*(int *)(self + 0x5400) * -0x3c + 0x148) + (double)local_98 * *(double *)(self + 0x5530));
            ((graphicsclass *)(param_1))->rprint(rowy,local_98 + *(int *)(param_1 + 0xe0),((gameclass *)(self))->converttotimer(*(int *)(self + (long)(iVar7 + *(int *)(self + 0x574c)) * 4 + 0x56b0), *(helpclass *)(param_2)),color2, color1,color3);
          }
          else {
            // disasm 0x43c290..0x43c39c: name @ 0x55c0[idx] (white), time from
            // score array @ 0x56b0[idx] (gray)
            rowy = (int)((double)(*(int *)(self + 0x5400) * -0x3c + 0xc6) + (double)iVar9 * *(double *)(self + 0x5530));
            ((graphicsclass *)(param_1))->rprint(rowy,iVar9 + *(int *)(param_1 + 0xe0),(*(std::string *)(self + (long)(iVar7 + *(int *)(self + 0x574c)) * 8 + 0x55c0)),0xff,0xff, 0xff);
            rowy = (int)((double)(*(int *)(self + 0x5400) * -0x3c + 0x148) + (double)iVar9 * *(double *)(self + 0x5530));
            ((graphicsclass *)(param_1))->rprint(rowy,iVar9 + *(int *)(param_1 + 0xe0),((gameclass *)(self))->converttotimer(*(int *)(self + (long)(iVar7 + *(int *)(self + 0x574c)) * 4 + 0x56b0), *(helpclass *)(param_2)),0xd7,0xd7, 0xd7);
          }
          iVar7 = iVar7 + 1;
          iVar9 = iVar9 + 0x1b;
        } while (iVar7 != 5);
        if (-1 < *(int *)(self + 0x5748)) {
          iVar3 = 0x20;
          keych = 'A';
          do {
            // disasm 0x43c508..0x43c580: A..Z picker row at y=0x14a, 26px apart
            ((graphicsclass *)(param_1))->print(iVar3,0x14a,ofToString<char>(keych),0xd7,0xd7,0xd7,0);
            keych = keych + '\x01';
            iVar3 = iVar3 + 0x1a;
          } while (keych != '[');
          iVar3 = 0x2c4;
          ((graphicsclass *)(param_1))->print(0x2c4,0x14a,std::string("_"),0xd7,0xd7,0xd7,0);
          iVar3 = *(int *)param_1 + -0x14;
          ((graphicsclass *)(param_1))->rprint(iVar3,0x168,std::string("DEL  END"),0xd7,0xd7,0xd7);
          // orig: goto 0x43bb2c — joins the same fall-through point below
        }
      }
      if ((self[0x5740] == (char)0x0) || (*(int *)(self + 0x5748) < 0)) {
        iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5488)),1);
        *(int *)(self + 0x114) = iVar3 / 2 + *(int *)(param_1 + 0x24c);
        iVar3 = 0;
        ((graphicsclass *)(param_1))->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x6c)) +
                   *(int *)(self + 0x5400) * 0xf,(*(std::string *)(self + 0x5488)),0xff,0xff,0xff,1);
      }
      else if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
        iVar3 = 0;
        ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 4) + -0x5a + *(int *)(self + 0x5400) * 0xf, std::string("CONGRATULATIONS"),0xa4,0xa4,0xa4,1);
        iVar3 = 0;
        ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 4) + -0x41 + *(int *)(self + 0x5400) * 0xf, std::string("ENTER YOUR NAME"),0xa4,0xa4,0xa4,1);
      }
      else {
        iVar3 = 0;
        ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 4) + -0x5a + *(int *)(self + 0x5400) * 0xf, std::string("CONGRATULATIONS"),0xff,0xff,0xff,1);
        iVar3 = 0;
        ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 4) + -0x41 + *(int *)(self + 0x5400) * 0xf, std::string("ENTER YOUR NAME"),0xff,0xff,0xff,1);
      }
      // disasm 0x43a856..0x43a903 (+black variant 0x43dd65): bottom-right prompt
      // string @0x5468
      param_1[0x29fc] = (char)0x0;
      iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5468)),1);
      *(int *)(self + 0x114) = iVar3 + *(int *)(param_1 + 0x224);
      if ((*(int *)(self + 0x53bc) == 2) && (self[0x5410] != (char)0x0)) {
        iVar3 = *(int *)param_1 - *(int *)(self + 0x114);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x134) - *(int *)(self + 0x5400) * *(int *)(param_1 + 0x238),
                   (*(std::string *)(self + 0x5468)),0,0,0,0);
        if (self[0x5740] != (char)0x0) {
          return;
        }
        iVar3 = *(int *)(param_1 + 0x130);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(self + 0x5400) * -0xf +
                   (*(int *)(param_1 + 0x134) - *(int *)(self + 0x5544)),(*(std::string *)(self + 0x54b0)),0,0,0,0) ;
      }
      else {
        iVar3 = *(int *)param_1 - *(int *)(self + 0x114);
        ((graphicsclass *)(param_1))->print(iVar3,
                   *(int *)(param_1 + 0x134) - *(int *)(self + 0x5400) * *(int *)(param_1 + 0x238),
                   (*(std::string *)(self + 0x5468)),0xff,0xff,0xff,0);
      }
    }
    else {
      uVar16 = *(unsigned int *)(param_2 + 0x30);
      if ((int)uVar16 < 0) {
        uVar16 = uVar16 + 0xf;
      }
      if ((uVar16 & 0x10) == 0) {
        *(int *)(self + 0x114) = 0xff;
        color1 = 0xff;
      }
      else {
        *(int *)(self + 0x114) = 200;
        color1 = 200;
      }
      iVar3 = 0;
      ((graphicsclass *)(param_1))->bigprint(0,*(int *)(param_1 + 0xd0),std::string("CONGRATULATIONS"),color1,color1,color1,1,2) ;
      if (*(int *)(self + 0x551c) == 1) {
        color1 = *(int *)(self + 0x114);
        iVar3 = 0;
        ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8),std::string("LEVEL COMPLETE"), color1,color1,color1,1);
        *(int *)(self + 0x118) =
             ((*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8) + *(int *)(param_1 + 0xb4)) -
             *(int *)(param_1 + 0x17c)) - *(int *)(param_1 + 0x20c);
        iVar3 = *(int *)(self + 0x53bc);
        if (self[0x5410] == (char)0x0) {
          if (iVar3 == 0) {
            color1 = *(int *)(self + 0x114);
            iVar3 = 0;
            ((graphicsclass *)(param_1))->print(0,*(int *)(self + 0x118),std::string("A NEW HYPER MODE IS AVAILABLE"),color1,color1,color1, 1);
          }
          if (iVar3 == 1) {
            color1 = *(int *)(self + 0x114);
            ((graphicsclass *)(param_1))->print(0,*(int *)(self + 0x118),std::string("A NEW HYPER MODE IS AVAILABLE"),color1,color1,color1, 1);
          }
          else {
            if (iVar3 == 2) {
              color1 = *(int *)(self + 0x114);
              ((graphicsclass *)(param_1))->print(0,*(int *)(self + 0x118),std::string("A NEW HYPER MODE IS AVAILABLE"),color1,color1,color1, 1);
            }
          }
        }
        else if (iVar3 == 0) {
          color1 = *(int *)(self + 0x114);
          local_7c = *(int *)(self + 0x53c8) + *(int *)(self + 0x53cc) + *(int *)(self + 0x53d0) +
                     *(int *)(self + 0x53e0) + *(int *)(self + 0x53e4) + *(int *)(self + 0x53e8);
          ((graphicsclass *)(param_1))->print(0,*(int *)(self + 0x118),ofToString<int>(local_7c) + "/6 SIDES COMPLETE",color1,color1,color1,1) ;
          if (iVar3 == 1) {
            color1 = *(int *)(self + 0x114);
            local_7c = *(int *)(self + 0x53c8) + *(int *)(self + 0x53cc) + *(int *)(self + 0x53d0) +
                       *(int *)(self + 0x53e0) + *(int *)(self + 0x53e4) + *(int *)(self + 0x53e8);
            ((graphicsclass *)(param_1))->print(0,*(int *)(self + 0x118),ofToString<int>(local_7c) + "/6 SIDES COMPLETE",color1,color1,color1, 1);
          }
          else {
            if (iVar3 == 2) {
              color1 = *(int *)(self + 0x114);
              local_7c = *(int *)(self + 0x53c8) + *(int *)(self + 0x53cc) + *(int *)(self + 0x53d0) +
                         *(int *)(self + 0x53e0) + *(int *)(self + 0x53e4) + *(int *)(self + 0x53e8);
              ((graphicsclass *)(param_1))->print(0,*(int *)(self + 0x118),ofToString<int>(local_7c) + "/6 SIDES COMPLETE",color1,color1,color1, 1);
            }
          }
        }
      }
      else if (*(int *)(self + 0x551c) == 2) {
        color1 = *(int *)(self + 0x114);
        *(int *)(self + 0x118) =
             (*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8) + *(int *)(param_1 + 0xb4)) -
             *(int *)(param_1 + 0x84);
        iVar3 = 0;
        ((graphicsclass *)(param_1))->bigprint(0,*(int *)(self + 0x118),std::string("GAME COMPLETE"),color1,color1,color1,1,2) ;
      }
      if (*(int *)(self + 0x5520) < 0x3c) {
        return;
      }
      // bottom prompt string @0x5480 (black on stage 2, else white)
      iVar3 = ((graphicsclass *)(param_1))->len((*(std::string *)(self + 0x5480)),1);
      *(int *)(self + 0x114) = iVar3 / 2 + *(int *)(param_1 + 0x24c);
      if (*(int *)(self + 0x53bc) == 2) {
        ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0xdc),(*(std::string *)(self + 0x5480)),0,0,0,1);
      }
      else {
        ((graphicsclass *)(param_1))->print(0,*(int *)(param_1 + 0xdc),(*(std::string *)(self + 0x5480)),0xff,0xff,0xff,1);
      }
    }
  }
  // PORT: the original's manual COW-string refcount decrement + _Rep::_M_destroy
  // of the last temporary is handled automatically by C++ RAII here.
  return;
}

// PORT-only member wrapper. The match build uses the byte-exact asm stub in
// stubs_auto.cpp (gated out here); the port calls this real C++ body instead.
void gameclass::drawgui_text(graphicsclass &param_1, helpclass &param_2) {
    gameclass_drawgui_text_impl((char *)(this),
                                (char *)(&param_1),
                                (char *)(&param_2));
}
// ===== end gameclass_drawgui_text_port.inl =====
// ===== gameclass_dtor.inl (merged in place) =====
// gameclass destructor: release every non-trivial member. gameclass embeds a lot
// of state — two 500-row score arrays, the arcade leaderboard name/time arrays,
// the sin/cos lookup vectors, an online-leaderboard client (vectors/map/http),
// four XmlSettings, and the control/username/misc strings.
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
