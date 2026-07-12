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
#include "gameclass_ctor.inl"

// flibit's XDG user-dir helper (defined in src/port/getUserDir.cpp; called by
// gameclass_scoreio.inl). External linkage — it lives in its own TU.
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

    int *arcade_besttimes = reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5728);
    arcade_besttimes[0] = besttimes[0];
    compl_b[2] = 1;
    besttimes[0] = 0;
    int t1 = besttimes[1];
    besttimes[1] = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5518) = 1;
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
    char *self = reinterpret_cast<char *>(this);
    *reinterpret_cast<double *>(self + 0x5590) = 707.0171784371619;
    *reinterpret_cast<double *>(self + 0x5588) = 665.1074861379998;
    switch (*reinterpret_cast<int *>(self + 0x54fc)) {
    case 0: *reinterpret_cast<int *>(self + 0x5500) = 850;  break;
    case 1: *reinterpret_cast<int *>(self + 0x5500) = 1300; break;
    case 2: *reinterpret_cast<int *>(self + 0x5500) = 650;  break;
    case 3: *reinterpret_cast<int *>(self + 0x5500) = 580;  break;
    case 5: *reinterpret_cast<int *>(self + 0x5500) = 1200; break;
    case 6: {
        float v = (float)*reinterpret_cast<int *>(self + 0x5508);
        *reinterpret_cast<int *>(self + 0x5500) = 850;
        *reinterpret_cast<double *>(self + 0x5588) =
            (double)((1.600000023841858f * v) * 0.5f) / 0.5773502899955719;
        *reinterpret_cast<double *>(self + 0x5590) =
            (double)(0.5f * v) / 0.3394542643016722;
        if (self[0x550c] != 0)
            *reinterpret_cast<int *>(self + 0x5500) = 1050;
        break;
    }
    }
}

void gameclass::doscorereport() {
    int score_stage = curstage;
    if (hyperflag != 0) {
        score_stage += 3;
    }
    reinterpret_cast<scoreclass *>(reinterpret_cast<char *>(this) + 0x5760)
        ->reportScore(score_stage, besttimes[score_stage]);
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
    int stage = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5524);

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
    int *ia = reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x4548);
    PTS8(i + 0x524L) = d1;
    ia[i] = last;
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

static void generatewave_addenemy(char *self, int p1, int p2, int p3, int p4) {
    reinterpret_cast<gameclass *>(self)->addenemy(p1, p2, p3, p4);
}

#define addenemy generatewave_addenemy
#include "gameclass_generatewave.inl"
#undef addenemy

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
    double *x_table = *reinterpret_cast<double **>(reinterpret_cast<char *>(this) + 0x98c0);
    double *y_table = *reinterpret_cast<double **>(reinterpret_cast<char *>(this) + 0x98d8);
    int &saved_x = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x114);
    int &saved_y = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x118);
    int &saved_a0 = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x120);
    int &saved_a1 = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x124);
    int &saved_a2 = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x12c);
    int &saved_a3 = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x130);
    int &graphics_scale = *reinterpret_cast<int *>(reinterpret_cast<char *>(&g) + 0x2168);
    int &graphics_inner = *reinterpret_cast<int *>(reinterpret_cast<char *>(&g) + 0x124);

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
    int w = *reinterpret_cast<int *>(reinterpret_cast<char *>(&g) + 0x94);
    drawgui3dquad(g, p1 - 1, p2 - w, p1 - 1, w + p4, p3 + 1, w + p4, p3 + 1, p4 - w, p5);
}

// skewed poly (left): border variant if the border flag @g+0x29fc is set,
// else forward a skewed quad. skew factor is this->@0x5530 (double), stored @0x134.
void gameclass::drawskewpoly_left(graphicsclass &g, int p1, int p2, int p3, int p4) {
    if (*(reinterpret_cast<char *>(&g) + 0x29fc) != 0) {
        drawskewpoly_left_border(g, p1, p2, p3, p4);
        return;
    }
    int skew = (int)((p4 - p2) *
        *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530));
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) = skew;
    drawgui3dquad(g, p1 - skew, p2, p1, p4, p3 + skew, p4, p3, p2, -1);
}

void gameclass::drawskewpoly_right(graphicsclass &g, int p1, int p2, int p3, int p4) {
    if (*(reinterpret_cast<char *>(&g) + 0x29fc) != 0) {
        drawskewpoly_right_border(g, p1, p2, p3, p4);
        return;
    }
    int skew = (int)((p4 - p2) *
        *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530));
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) = skew;
    drawgui3dquad(g, p1, p2, p1 - skew, p4, p3, p4, p3 + skew, p2, -1);
}

void gameclass::drawskewpoly_center(graphicsclass &g, int p1, int p2, int p3, int p4, int p5) {
    if (*(reinterpret_cast<char *>(&g) + 0x29fc) != 0) {
        drawskewpoly_center_border(g, p1, p2, p3, p4, p5);
        return;
    }
    int skew = (int)((p4 - p2) *
        *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530) * p5);
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) = skew;
    drawgui3dquad(g, p1, p2, p1 - skew, p4, p3 + skew, p4, p3, p2, -1);
}

void gameclass::drawleftbutton(graphicsclass &g, int x, int y, bool pressed) {
    int &tmp_x = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x114);
    int &tmp_y = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x118);
    int &tmp_skew = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134);
    double skew_scale = *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530);
    // Button geometry base: graphicsclass+0x70 (a window-size-derived UI metric
    // set in initgfx to 0x50/0x32/100), NOT start_b[0] (0x28d8, the palette).
    int gbase = *reinterpret_cast<int *>(reinterpret_cast<char *>(&g) + 0x70);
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
    int &tmp_x = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x114);
    int &tmp_y = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x118);
    int &tmp_skew = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134);
    double skew_scale = *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530);
    // Button geometry base: graphicsclass+0x70 (window-size UI metric), not
    // start_b[0] (0x28d8, the palette). See drawleftbutton.
    int gbase = *reinterpret_cast<int *>(reinterpret_cast<char *>(&g) + 0x70);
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
        *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530)) * p5);
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) = skew;
    drawgui3dquad(g, p1 - 6, p2 - 4, (p1 - 6) - skew, p4 + 4,
                  p3 + 6 + skew, p4 + 4, p3 + 6, p2 - 4, 7);

    skew = (int)(((p4 - p2) *
        *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530)) * p5);
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) = skew;
    drawgui3dquad(g, p1, p2, p1 - skew, p4, p3 + skew, p4, p3, p2, 4);
}

void gameclass::drawskewpoly_left_border(graphicsclass &g, int p1, int p2, int p3, int p4) {
    int skew = (int)(((p4 + 2) - (p2 - 2)) *
        *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530));
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) = skew;
    drawgui3dquad(g, (p1 - 2) - skew, p2 - 2, p1 - 2, p4 + 2,
                  p3 + 2 + skew, p4 + 2, p3 + 2, p2 - 2, 7);

    skew = (int)((p4 - p2) * *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530));
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) = skew;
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
        *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530));
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) = skew;
    drawgui3dquad(g, p1 - 2, p2 - 2, (p1 - 2) - skew, p4 + 2,
                  p3 + 2, p4 + 2, p3 + 2 + skew, p2 - 2, 7);

    skew = (int)((p4 - p2) * *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530));
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) = skew;
    drawgui3dquad(g, p1, p2, p1 - skew, p4, p3, p4, p3 + skew, p2, -1);
}

void gameclass::drawskewpoly_center_border(graphicsclass &g, int p1, int p2, int p3, int p4,
                                           int p5) {
    int skew = (int)((((p4 + 2) - (p2 - 2)) *
        *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530)) * p5);
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) = skew;
    drawgui3dquad(g, p1 - 2, p2 - 2, (p1 - 2) - skew, p4 + 2,
                  p3 + 2 + skew, p4 + 2, p3 + 2, p2 - 2, 7);

    skew = (int)(((p4 - p2) *
        *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x5530)) * p5);
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) = skew;
    drawgui3dquad(g, p1, p2, p1 - skew, p4, p3 + skew, p4, p3, p2, -1);
}

void gameclass::clearenemies() {
    char *slot = reinterpret_cast<char *>(this) + 0x154;
    for (int i = 0; i < 500; i++) {
        *reinterpret_cast<int *>(slot) = 0;
        *reinterpret_cast<int *>(slot + 4) = 0;
        slot[12] = 0;
        slot += 0x14;
    }
    enemy_count = 0;
}

void gameclass::resetwaves() {
    char *slot = reinterpret_cast<char *>(this) + 0x154;
    for (int i = 0; i < 500; i++) {
        *reinterpret_cast<int *>(slot) = 0;
        *reinterpret_cast<int *>(slot + 4) = 0;
        slot[12] = 0;
        slot += 0x14;
    }
    enemy_count = 0;
    waves_generated = 0;
    wave_delay = 0x3c;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28bc) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28c0) = 0;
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
            if (*(reinterpret_cast<char *>(this) + 0x160 + i * 0x14) == 0) {
                slot_index = i;
                break;
            }
        }
        if (slot_index < 0) {
            slot_index = enemy_count;
            enemy_count++;
        }
    }

    char *slot = reinterpret_cast<char *>(this) + 0x150 + slot_index * 0x14;
    *reinterpret_cast<int *>(slot) = p1;
    *reinterpret_cast<int *>(slot + 4) = p2 + 4000;
    *reinterpret_cast<int *>(slot + 8) = p3;
    *reinterpret_cast<int *>(slot + 12) = p4;
    slot[16] = 1;
}

void gameclass::cleanup() {
    int last = enemy_count - 1;
    char *base = reinterpret_cast<char *>(this);

    if (last < 0 || base[0x160 + last * 0x14] != 0) {
        return;
    }

    int keep = last;
    do {
        keep = last;
        last = keep - 1;
        if (last == -1) {
            break;
        }
    } while (base[0x160 + last * 0x14] == 0);

    enemy_count = keep;
}

void gameclass::seekangle(int target) {
    int a = seekangle_cur;
    if (a < target)
        seekangle_cur = a + 1;
    else if (a > target)
        seekangle_cur = a - 1;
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
    char *slot = reinterpret_cast<char *>(this) + 0x154;

    curstage = -2;
    for (int i = 0; i < 500; i++) {
        *reinterpret_cast<int *>(slot) = 0;
        *reinterpret_cast<int *>(slot + 4) = 0;
        slot[12] = 0;
        slot += 0x14;
    }

    enemy_count = 0;
    waves_generated = 0;
    wave_delay = 0x3c;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28bc) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28c0) = 0;
    wave_kind_flag = 0;
    current_time = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x2894) = 0;
    start_pulse = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28dc) = 0;
    start_divisor = 6;
    *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x138) = 0.0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x140) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5414) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5404) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28d8) = -1;
    *reinterpret_cast<unsigned char *>(reinterpret_cast<char *>(this) + 0x34) = 1;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x53f8) = 1;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x38) = 1;
}

void gameclass::secretending(graphicsclass &g, musicclass &m) {
    char *slot = reinterpret_cast<char *>(this) + 0x154;

    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 200) = 10;
    curstage = 4;
    for (int i = 0; i < 500; i++) {
        *reinterpret_cast<int *>(slot) = 0;
        *reinterpret_cast<int *>(slot + 4) = 0;
        slot[12] = 0;
        slot += 0x14;
    }

    enemy_count = 0;
    waves_generated = 0;
    wave_delay = 0x3c;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28bc) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28c0) = 0;
    wave_kind_flag = 0;
    current_time = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x2894) = 0;
    start_pulse = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28dc) = 0;
    start_divisor = 6;
    *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x138) = 0.0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x140) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5414) = 0;

    m.play(5);
    m.playef(3);
    stage_transition_state = 1;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x2890) = 7;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x14c) = 0;
    seekangle_cur = 0;
    g.setpal(0x1e, false);
    check_collisions_flag = 8;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x55b0) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x55b4) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x55bc) =
        ofGetElapsedTimeMillis();
    g.clearbuffers();
    g.fulldetach();
}

void gameclass::restart() {
    char *slot = reinterpret_cast<char *>(this) + 0x154;
    for (int i = 0; i < 500; i++) {
        *reinterpret_cast<int *>(slot) = 0;
        *reinterpret_cast<int *>(slot + 4) = 0;
        slot[12] = 0;
        slot += 0x14;
    }

    enemy_count = 0;
    waves_generated = 0;
    wave_delay = 0x3c;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28bc) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28c0) = 0;
    wave_kind_flag = 0;
    current_time = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x2894) = 0;
    start_pulse = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28dc) = 0;
    start_divisor = 6;
    *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x138) = 0.0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x140) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5414) = 0;
}

void gameclass::restarthyper() {
    char *slot = reinterpret_cast<char *>(this) + 0x154;
    for (int i = 0; i < 500; i++) {
        *reinterpret_cast<int *>(slot) = 0;
        *reinterpret_cast<int *>(slot + 4) = 0;
        slot[12] = 0;
        slot += 0x14;
    }

    enemy_count = 0;
    waves_generated = 0;
    wave_delay = 0x3c;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28bc) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28c0) = 0;
    wave_kind_flag = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x2894) = 0;
    start_pulse = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28dc) = 0;
    start_divisor = 6;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28d8) = 0;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5414) = 0;
}

void gameclass::changetostage(int stage_kind, graphicsclass &g, musicclass &m) {
    char *slot = reinterpret_cast<char *>(this) + 0x154;

    if (stage_kind == 0) {
        for (int i = 0; i < 500; i++) {
            *reinterpret_cast<int *>(slot) = 0;
            *reinterpret_cast<int *>(slot + 4) = 0;
            slot[12] = 0;
            slot += 0x14;
        }

        enemy_count = 0;
        waves_generated = 0;
        wave_delay = 0x3c;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28bc) = 0;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28c0) = 0;
        wave_kind_flag = 0;
        rotation = 0;
        start_divisor = 6;
        *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x138) = 0.0;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x140) = 0;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5414) = 0;

        m.play(3);
        m.playef(0xd);
        m.playef(3);

        stage_transition_state = 1;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x2890) = 9;
        if (*reinterpret_cast<int *>(reinterpret_cast<char *>(&g) + 0x29f4) != 9) {
            g.setpal(9, false);
        }

        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) =
            check_collisions_flag;
        do {
            check_collisions_flag = (int)ofRandom(2.0f) + 4;
        } while (*reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) ==
                 check_collisions_flag);

        waves_generated = 0x33;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x540c) = 1;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x2878) = 0x28;

        if (*reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5574) == -1) {
            if (*reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x557c) == -1) {
                *reinterpret_cast<unsigned char *>(reinterpret_cast<char *>(this) + 0x556c) =
                    hyperflag;
                *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5570) = curstage;
            }
            *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5578) = 1;
        }

        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5574) = 2;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 200) = 5;
        return;
    }

    if (stage_kind == 1) {
        for (int i = 0; i < 500; i++) {
            *reinterpret_cast<int *>(slot) = 0;
            *reinterpret_cast<int *>(slot + 4) = 0;
            slot[12] = 0;
            slot += 0x14;
        }

        enemy_count = 0;
        waves_generated = 0;
        wave_delay = 0x3c;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28bc) = 0;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x28c0) = 0;
        wave_kind_flag = 0;
        rotation = 0;
        start_divisor = 6;
        *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x138) = 0.0;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x140) = 0;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5414) = 0;

        m.play(2);
        m.playef(0xd);
        m.playef(3);

        stage_transition_state = 1;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x2890) = 7;
        if (*reinterpret_cast<int *>(reinterpret_cast<char *>(&g) + 0x29f4) != 6) {
            g.setpal(6, false);
        }

        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) =
            check_collisions_flag;
        do {
            check_collisions_flag = (int)ofRandom(2.0f) + 4;
        } while (*reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x134) ==
                 check_collisions_flag);

        waves_generated = 0x33;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x540c) = 1;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x2878) = 0x21;

        if (*reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x557c) == -1) {
            *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5580) = 1;
            *reinterpret_cast<unsigned char *>(reinterpret_cast<char *>(this) + 0x556c) =
                hyperflag;
            *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5570) = curstage;
        }

        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x557c) = 1;
        *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 200) = 5;
    }
}

void gameclass::updatevisualeffects(helpclass &h) {
    unsigned char *help = reinterpret_cast<unsigned char *>(&h);

    if (*reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 200) > 0) {
        (*reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 200))--;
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
                        *reinterpret_cast<int *>(reinterpret_cast<char *>(this));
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
                    *reinterpret_cast<int *>(reinterpret_cast<char *>(this));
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
                    *reinterpret_cast<int *>(reinterpret_cast<char *>(this));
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
                    *reinterpret_cast<int *>(reinterpret_cast<char *>(this));
            }
        }
    }

    // Global rotation phase @0xec: SELF-advancing modulo 360 — every branch
    // in the original (0x431dcc/0x431f48/0x431ea0) reads [0xec] back, it is
    // NOT derived from start_camera@0xf0 (an earlier decompile mislabeled the
    // loads, freezing the rotation at (start_camera±k)%360 — the port-side
    // titleRot workaround in superhex::gamelogic papered over exactly that).
    int &ec = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0xec);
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

    double &pulse = *reinterpret_cast<double *>(reinterpret_cast<char *>(this) + 0x138);
    int &pulse_state = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x140);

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
    int *highscores = reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x56b0);
    std::string *highscore_names =
        reinterpret_cast<std::string *>(reinterpret_cast<char *>(this) + 0x55c0);
    std::string &pending_name =
        *reinterpret_cast<std::string *>(reinterpret_cast<char *>(this) + 0x5750);

    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x574c) = stage_base;
    if (current_time <= highscores[stage_base + 4]) {
        return;
    }

    int insert_index = 4;
    while (insert_index > 0 && highscores[stage_base + insert_index - 1] < current_time) {
        insert_index--;
    }

    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5748) = insert_index;
    for (int i = 4; i > insert_index; i--) {
        highscores[stage_base + i] = highscores[stage_base + i - 1];
        highscore_names[stage_base + i] = highscore_names[stage_base + i - 1];
    }

    highscores[stage_base + insert_index] = current_time;
    highscore_names[stage_base + insert_index] = pending_name;
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5744) = 0x1b;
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
    char *gg = reinterpret_cast<char *>(&g);
    ofxShapeBatchRenderer *rend = *reinterpret_cast<ofxShapeBatchRenderer **>(gg + 0x12430);

    if (colour == -1) {
        rend->setColor(0, 0, 0, 0xff);
    } else {
        int *light_r = reinterpret_cast<int *>(gg + 0x2978);
        int *light_g = reinterpret_cast<int *>(gg + 0x29a0);
        int *light_b = reinterpret_cast<int *>(gg + 0x29c8);
        rend->setColor(light_r[colour], light_g[colour], light_b[colour], 0xff);
    }

    if (*(reinterpret_cast<char *>(this) + 0x14)) {  // 3D-projection enabled
        double sx = *reinterpret_cast<double *>(gg + 0x20);
        double sy = *reinterpret_cast<double *>(gg + 0x28);
        double ox = *reinterpret_cast<double *>(gg + 0x30);
        double oy = *reinterpret_cast<double *>(gg + 0x38);
        x1 = x1 * sx + ox; x2 = x2 * sx + ox; x3 = x3 * sx + ox; x4 = x4 * sx + ox;
        y1 = y1 * sy + oy; y2 = y2 * sy + oy; y3 = y3 * sy + oy; y4 = y4 * sy + oy;
    }

    rend->addTriangle((float)x1, (float)y1, (float)x2, (float)y2, (float)x4, (float)y4);
    rend->addTriangle((float)x2, (float)y2, (float)x3, (float)y3, (float)x4, (float)y4);
}

#include "gameclass_transformscene.inl"

#include "gameclass_drawshims.inl"

// rotate geometry point i around the Y axis (x @+0x524, z @+0x77c) using the
// precomputed sin/cos tables (sin @0x98c0, cos @0x98d8) at the given angle.
// NB the local names tc/ts predate the table probe: tc reads the SIN table
// and ts the COS table; the formulas below are hybrid-verified as-is.
void gameclass::rotatepointx(int i, int angle) {
    char *self = reinterpret_cast<char *>(this);
    double *tc = *reinterpret_cast<double **>(self + 0x98c0);
    double *ts = *reinterpret_cast<double **>(self + 0x98d8);
    *reinterpret_cast<double *>(self + 0x5378) = *reinterpret_cast<double *>(self + 0x3288 + (long)i * 8);
    double x = PTS8(i + 0x524L), z = PTS8(i + 0x77cL);
    *reinterpret_cast<double *>(self + 0x5370) = x;
    *reinterpret_cast<double *>(self + 0x5380) = z;
    int a = (angle + 0x168) % 0x168;
    double c = tc[a], s = ts[a];
    PTS8(i + 0x524L) = c * z + s * x;
    PTS8(i + 0x77cL) = z * s - x * c;
}

// rotate geometry point i around the X axis (y @+0x650, z @+0x77c).
void gameclass::rotatepointy(int i, int angle) {
    char *self = reinterpret_cast<char *>(this);
    double *tc = *reinterpret_cast<double **>(self + 0x98c0);
    double *ts = *reinterpret_cast<double **>(self + 0x98d8);
    *reinterpret_cast<double *>(self + 0x5370) = *reinterpret_cast<double *>(self + 0x2928 + (long)i * 8);
    double y = PTS8(i + 0x650L), z = PTS8(i + 0x77cL);
    *reinterpret_cast<double *>(self + 0x5378) = y;
    *reinterpret_cast<double *>(self + 0x5380) = z;
    int a = (angle + 0x168) % 0x168;
    double c = tc[a], s = ts[a];
    PTS8(i + 0x77cL) = c * y + s * z;
    PTS8(i + 0x650L) = y * s - z * c;
}

// rotate geometry point i around the Z axis (x @+0x524, y @+0x650).
void gameclass::rotatepointz(int i, int angle) {
    char *self = reinterpret_cast<char *>(this);
    double *tc = *reinterpret_cast<double **>(self + 0x98c0);
    double *ts = *reinterpret_cast<double **>(self + 0x98d8);
    double x = PTS8(i + 0x524L), y = PTS8(i + 0x650L);
    *reinterpret_cast<double *>(self + 0x5370) = x;
    *reinterpret_cast<double *>(self + 0x5378) = y;
    *reinterpret_cast<double *>(self + 0x5380) = *reinterpret_cast<double *>(self + 0x3be8 + (long)i * 8);
    int a = (angle + 0x168) % 0x168;
    double c = tc[a], s = ts[a];
    PTS8(i + 0x524L) = c * y + s * x;
    PTS8(i + 0x650L) = y * s - x * c;
}
#include "gameclass_winlevel.inl"
#include "gameclass_switchtonormalmode.inl"
#include "gameclass_scoretext.inl"
#include "gameclass_scoreio.inl"
#include "gameclass_xmlscores.inl"
#include "gameclass_controls.inl"
#include "gameclass_drawgui_shapes.inl"
// Real C++ HUD/menu text renderer (orig call @0x4634e4, after the shape flush).
#include "gameclass_drawgui_text_port.inl"
#include "gameclass_dtor.inl"
#include "gameclass_initcredits.inl"
