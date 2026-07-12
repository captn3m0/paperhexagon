// Super Hexagon `graphicsclass` — matched method implementations.
//
// Verify with:  tools/match.py build src/game/graphicsclass.cpp --update
#include "graphicsclass.h"
#include "ofMain.h"
#include "ofxShapeBatchRenderer.h"
#include "gameclass.h"
#include "helpclass.h"
#include <iostream>   // emits this TU's ios_base::Init static ctor
#include <new>
#include <string>
#include <cmath>

// setwindowsize is defined first so GCC names that static ctor after it, matching
// _GLOBAL__sub_I__ZN13graphicsclass13setwindowsizeER11deviceclassiii.
// ===== graphicsclass_setwindowsize.inl (merged in place) =====
#ifndef DAT_007880b8
#define DAT_007880b8 (5.0)
#endif
#ifndef DAT_00788128
#define DAT_00788128 (1.6)
#endif
#ifndef DAT_00788130
#define DAT_00788130 (0.5)
#endif


void graphicsclass::setwindowsize(deviceclass &dev, int param_2, int param_3, int param_4)

{
  char *self = (char *)this;
  char *param_1 = (char *)&dev;
  if (param_2 == 0) {
    int screen_w = ofGetScreenWidth();
    *(int *)(self + 0x18) = screen_w;
    param_4 = ofGetScreenHeight();
    param_3 = *(int *)(self + 0x18);
    *(int *)(self + 0x1c) = param_4;
  }
  else {
    *(int *)(self + 0x18) = param_3;
    *(int *)(self + 0x1c) = param_4;
  }
  int ref_w = *(int *)(param_1 + 0xa8);
  int ref_h = *(int *)(param_1 + 0xac);
  double scale_x = (double)((float)param_3 / (float)ref_w);
  *(double *)(self + 0x20) = scale_x;
  double scale_y = (double)((float)param_4 / (float)ref_h);
  *(double *)(self + 0x28) = scale_y;
  if (DAT_00788128 < (double)((float)param_3 / (float)param_4)) {
    *(double *)(self + 0x38) = 0.0;
    *(double *)(self + 0x20) = scale_y;
    double v = ((double)param_3 - (double)ref_w * scale_y) * DAT_00788130;
    double r = v;
    if (v < DAT_007880b8) r = 0.0;
    *(double *)(self + 0x30) = r;
    return;
  }
  *(double *)(self + 0x30) = 0.0;
  *(double *)(self + 0x28) = scale_x;
  double v = ((double)param_4 - (double)ref_h * scale_x) * DAT_00788130;
  double r = v;
  if (v < DAT_007880b8) r = 0.0;
  *(double *)(self + 0x38) = r;
}
// ===== end graphicsclass_setwindowsize.inl =====

// Plain int->double conversions (the coordinate math proper lives elsewhere).
double graphicsclass::getcoorx(int x) { return x; }
double graphicsclass::getcoory(int y) { return y; }

// toN: integer divide by 255, then widen to double (magic 0x80808081, sar 7).
double graphicsclass::toN(int n) { return n / 255; }

// nth decimal digit of `value` (powers[] holds 1,10,100,...).
int graphicsclass::nthdigit(int value, int n) { return value / powers[n] % 10; }

void graphicsclass::detach()     { attached = 0; }
void graphicsclass::fullattach() { attached = 1; }
void graphicsclass::fulldetach() { fully_detached = 1; }

void graphicsclass::changepal(int p) {
    changepal_val = p;
    changepal_flag = 1;
}

void graphicsclass::setstartpal(int i, int r, int g, int b) {
    start_r[i] = r;
    start_g[i] = g;
    start_b[i] = b;
}

void graphicsclass::setendpal(int i, int r, int g, int b) {
    end_r[i] = r;
    end_g[i] = g;
    end_b[i] = b;
}

// same as setendpal but clamps each channel to [0, 255]
void graphicsclass::setendpal_checklimit(int i, int r, int g, int b) {
    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (b > 255) b = 255;
    if (r < 0) r = 0;
    if (g < 0) g = 0;
    if (b < 0) b = 0;
    end_r[i] = r;
    end_g[i] = g;
    end_b[i] = b;
}

// write a triple into the vertex buffer at the slot named by index_map[i]
void graphicsclass::setindex(int i, int a, int b, int c) {
    int idx = index_map[i];
    verts[idx] = a;
    verts[idx + 1] = b;
    verts[idx + 2] = c;
}

void graphicsclass::attach() {
    if (fully_detached) {
        fully_detached = 0;
        attached = 1;
    } else {
        attached = 1;
    }
}

void graphicsclass::addindex(int a, int b, int c) {
    int idx = index_map[index_count];
    verts[idx] = a;
    verts[idx + 1] = b;
    verts[idx + 2] = c;
    index_count++;
}

// a quad = two triangles sharing the (d,e) edge
void graphicsclass::draw3dquad(gameclass& g, int a, int b, int c, int d, int e, int) {
    draw3dtriangle(g, a, b, d, e);
    draw3dtriangle(g, b, c, d, e);
}

// write a 6-int vertex attribute record at slot i
void graphicsclass::setvertex(int i, int a, int b, int c, int d, int e, int f) {
    int base = vindex[i];
    vdata[base] = a;
    vdata[base + 1] = b;
    vdata[base + 2] = c;
    vdata[base + 3] = d;
    vdata[base + 4] = e;
    vdata[base + 5] = f;
}

void graphicsclass::addvertex(int a, int b, int c, int d, int e, int f) {
    int base = vindex[vcount];
    (void)c;
    vdata[base] = a;
    vdata[base + 1] = b;
    vdata[base + 2] = 0;
    vdata[base + 3] = d;
    vdata[base + 4] = e;
    vdata[base + 5] = f;
    vcount++;
}

void graphicsclass::init(deviceclass& d) {
    (void)d;
    int idx = 0;
    int map = 0;
    do {
        vindex[idx] = map * 2;
        index_map[idx] = map;
        idx++;
        map += 3;
    } while (map != 15000);

    initgfx(d);
    initfont();
}

// no-ops on this build
void graphicsclass::addimage() {}
void graphicsclass::drawimage(int, int, int, bool) {}
void graphicsclass::compose3dframe_descend(gameclass&) {}

// set all 9 light channels to full brightness
void graphicsclass::flashlight() {
    for (int i = 0; i < 9; i++) {
        light_r[i] = 255;
        light_g[i] = 255;
        light_b[i] = 255;
    }
}

// draw a triangle from three vertex indices: each index -> vindex[]@0x87f0 -> a
// base into the vertex coordinate array vdata[]@0x2a28 (x, y). colour indexes the
// per-side light tables. When the gameclass 3D flag (g+0x14) is set, project.
void graphicsclass::draw3dtriangle(gameclass &g, int i1, int i2, int i3, int colour) {
    if (g.fullscreen != 0) {  // project through sx/sy + ox/oy (gameclass flag @0x14)
        batch->setColor(light_r[colour], light_g[colour], light_b[colour], 0xff);
        int j = vindex[i1];
        tri[0].set((float)((double)vdata[j] * sx + ox),
                   (float)((double)vdata[(int)((unsigned int)j + 1)] * sy + oy));
        j = vindex[i2];
        tri[1].set((float)((double)vdata[j] * sx + ox),
                   (float)((double)vdata[(int)((unsigned int)j + 1)] * sy + oy));
        j = vindex[i3];
        tri[2].set((float)((double)vdata[j] * sx + ox),
                   (float)((double)vdata[(int)((unsigned int)j + 1)] * sy + oy));
    } else {
        batch->setColor(light_r[colour], light_g[colour], light_b[colour], 0xff);
        int j = vindex[i1];
        tri[0].set((float)vdata[j], (float)vdata[(int)((unsigned int)j + 1)]);
        j = vindex[i2];
        tri[1].set((float)vdata[j], (float)vdata[(int)((unsigned int)j + 1)]);
        j = vindex[i3];
        tri[2].set((float)vdata[j], (float)vdata[(int)((unsigned int)j + 1)]);
    }
    batch->addTriangle(tri[0], tri[1], tri[2], 0);
}

// brighten the current palette into the "end" palette (each channel doubled, clamped 0..255)
void graphicsclass::brightendpal() {
    for (int i = 0; i < 8; i++) {
        int r = start_r[i] * 2;
        int b = start_b[i] * 2;
        int g = start_g[i] * 2;
        r = r > 255 ? 255 : r;
        g = g > 255 ? 255 : g;
        b = b > 255 ? 255 : b;
        r = r < 0 ? 0 : r;
        g = g < 0 ? 0 : g;
        b = b < 0 ? 0 : b;
        end_r[i] = r;
        end_g[i] = g;
        end_b[i] = b;
    }
}

// advance all 9 palette slots one step toward their targets (written out
// slot by slot in the original — a loop is never unrolled across calls at -O2)
void graphicsclass::updatepal(int light) {
    setcurrentpal(0, light);
    setcurrentpal(1, light);
    setcurrentpal(2, light);
    setcurrentpal(3, light);
    setcurrentpal(4, light);
    setcurrentpal(5, light);
    setcurrentpal(6, light);
    setcurrentpal(7, light);
    setcurrentpal(8, light);
}

// interpolate slot i of the current (light) palette between start and end by light/255.
void graphicsclass::setcurrentpal(int i, int light) {
    light_r[i] = (end_r[i] - start_r[i]) * light / 255 + start_r[i];
    light_g[i] = (end_g[i] - start_g[i]) * light / 255 + start_g[i];
    light_b[i] = (end_b[i] - start_b[i]) * light / 255 + start_b[i];
}

// set the "start" palette (slots 0/2/6 from args, slot 7 = 0.88 of slot 6), then autopal.
void graphicsclass::setcompletepal_start(int r0, int g0, int b0, int r2, int g2, int b2,
                                         int r6, int g6, int b6) {
    start_r[0] = r0; start_g[0] = g0; start_b[0] = b0;
    start_r[2] = r2; start_g[2] = g2; start_b[2] = b2;
    start_r[6] = r6; start_g[6] = g6; start_b[6] = b6;
    start_r[7] = (int)(r6 * 0.88);
    start_g[7] = (int)(g6 * 0.88);
    start_b[7] = (int)(b6 * 0.88);
    autopal(false);
}

// set the "end" palette (slots 0/2/6 from args, slot 7 = 0.88 of slot 6), then autopal.
void graphicsclass::setcompletepal_end(int r0, int g0, int b0, int r2, int g2, int b2,
                                       int r6, int g6, int b6) {
    end_r[0] = r0; end_g[0] = g0; end_b[0] = b0;
    end_r[2] = r2; end_g[2] = g2; end_b[2] = b2;
    end_r[6] = r6; end_g[6] = g6; end_b[6] = b6;
    end_r[7] = (int)(r6 * 0.88);
    end_g[7] = (int)(g6 * 0.88);
    end_b[7] = (int)(b6 * 0.88);
    autopal(false);
}

// grayscale/background palette: slot0=(r0,g0,b0), slot1=(r1,g1,b1), slot4=(r4,g4,b4),
// all other slots = (r,g,b); then copy the start palette to the end palette.
void graphicsclass::setgbpal(int r0, int g0, int b0, int r1, int g1, int b1,
                             int r, int g, int b, int r4, int g4, int b4) {
    start_r[0] = r0; start_g[0] = g0; start_b[0] = b0;
    start_r[1] = r1; start_g[1] = g1; start_b[1] = b1;
    start_r[2] = r;  start_g[2] = g;  start_b[2] = b;
    start_r[3] = r;  start_g[3] = g;  start_b[3] = b;
    start_r[4] = r4; start_g[4] = g4; start_b[4] = b4;
    start_r[5] = r;  start_g[5] = g;  start_b[5] = b;
    start_r[6] = r;  start_g[6] = g;  start_b[6] = b;
    start_r[7] = r;  start_g[7] = g;  start_b[7] = b;
    start_r[8] = r;  start_g[8] = g;  start_b[8] = b;
    for (int i = 0; i < 8; i++) {
        setendpal(i, start_r[i], start_g[i], start_b[i]);
    }
}

// same layout as setgbpal but writes the "end" palette directly.
void graphicsclass::setgbendpal(int r0, int g0, int b0, int r1, int g1, int b1,
                                int r, int g, int b, int r4, int g4, int b4) {
    end_r[0] = r0; end_g[0] = g0; end_b[0] = b0;
    end_r[1] = r1; end_g[1] = g1; end_b[1] = b1;
    end_r[2] = r;  end_g[2] = g;  end_b[2] = b;
    end_r[3] = r;  end_g[3] = g;  end_b[3] = b;
    end_r[4] = r4; end_g[4] = g4; end_b[4] = b4;
    end_r[5] = r;  end_g[5] = g;  end_b[5] = b;
    end_r[6] = r;  end_g[6] = g;  end_b[6] = b;
    end_r[7] = r;  end_g[7] = g;  end_b[7] = b;
    end_r[8] = r;  end_g[8] = g;  end_b[8] = b;
}

// Draw the 3D playfield: the background rings (shape depends on stage geometry),
// then each visible wall/obstacle quad, the player cursor, and the centre hexagon.
void graphicsclass::draw3dscene(gameclass &gc) {
    int state = gc.start_divisor;

    if (state == 4) {
        draw3dquad(gc, 1, 2, 8, 7, 1);
        draw3dquad(gc, 3, 0, 6, 9, 1);
        draw3dquad(gc, 0x12, 0x13, 0xd, 0xc, 2);
        draw3dquad(gc, 0x13, 0x14, 0xe, 0xd, 2);
        draw3dquad(gc, 0x14, 0x15, 0xf, 0xe, 2);
        draw3dquad(gc, 0x15, 0x12, 0xc, 0xf, 2);
        state = gc.start_divisor;
    } else if (state == 5) {
        draw3dquad(gc, 1, 2, 8, 7, 1);
        draw3dquad(gc, 3, 4, 10, 9, 1);
        draw3dquad(gc, 0x18, 0x19, 0x1a, 0x1b, 8);
        draw3dquad(gc, 0x12, 0x13, 0xd, 0xc, 2);
        draw3dquad(gc, 0x13, 0x14, 0xe, 0xd, 2);
        draw3dquad(gc, 0x14, 0x15, 0xf, 0xe, 2);
        draw3dquad(gc, 0x15, 0x16, 0x10, 0xf, 2);
        draw3dquad(gc, 0x16, 0x12, 0xc, 0x10, 2);
        state = gc.start_divisor;
    } else if (state == 6) {
        draw3dquad(gc, 1, 2, 8, 7, 1);
        draw3dquad(gc, 3, 4, 10, 9, 1);
        draw3dquad(gc, 5, 0, 6, 0xb, 1);
        draw3dquad(gc, 0x12, 0x13, 0xd, 0xc, 2);
        draw3dquad(gc, 0x13, 0x14, 0xe, 0xd, 2);
        draw3dquad(gc, 0x14, 0x15, 0xf, 0xe, 2);
        draw3dquad(gc, 0x15, 0x16, 0x10, 0xf, 2);
        draw3dquad(gc, 0x16, 0x17, 0x11, 0x10, 2);
        draw3dquad(gc, 0x17, 0x12, 0xc, 0x11, 2);
        state = gc.start_divisor;
    }

    int wave_base = gc.field_5418;
    gc.field_542c = gc.field_541c + wave_base;
    gc.field_114 = gc.start_val_a / (0x168 / state);

    int enemy_count = gc.enemy_count;
    if (enemy_count > 0) {
        for (int i = 0; i < enemy_count; i++) {
            enemyclass &e = gc.enemies[i];
            if (e.distance < gc.visual_override_value &&
                e.field0 < gc.start_divisor &&
                e.active != 0) {
                int base = gc.field_542c + i * 4;
                int colour = (e.field0 == gc.field_114)
                                 ? (i & 1) + 6
                                 : (i & 1) + 2;
                draw3dquad(gc, base, base + 1, base + 2, base + 3, colour);
            }
        }
        wave_base = gc.field_5418;
    }
    gc.field_542c = wave_base;

    if (gc.start_pulse != 0) {
        int b = gc.field_542c;
        draw3dquad(gc, b + 6, b + 7, b + 10, b + 9, 7);
        b = gc.field_542c;
        draw3dquad(gc, b + 7, b + 8, b + 0xb, b + 10, 7);
        b = gc.field_542c;
        draw3dquad(gc, b + 8, b + 6, b + 9, b + 0xb, 7);
        wave_base = gc.field_542c;
    }

    draw3dtriangle(gc, wave_base, wave_base + 1, wave_base + 2, 5);
    int b = gc.field_542c;
    draw3dtriangle(gc, b + 3, b + 4, b + 5, 7);
}

// ===== graphicsclass_autopal.inl (merged in place) =====
// Auto-generate the derived palette entries from the base colours of the
// start and end palettes. Slot [1] is a brightened base (x1.5, clamped),
// [3]/[4]/[5] are shades of slot [2] (x0.88 / x0.64 / x0.37), the optional
// "strong" slots [6]/[7] brighten [2] and [3] (x1.84 / x1.4, clamped), and
// [8] is the average of [0] and the clamped [1].
static const double DAT_00788160=1.5,  DAT_00788168=0.88, DAT_00788170=0.64,
                    DAT_00788178=0.37, DAT_00788180=1.84, DAT_00788188=1.4;

void graphicsclass::autopal(bool param_1)
{
    start_r[1] = (int)((double)start_r[0] * DAT_00788160);
    start_g[1] = (int)((double)start_g[0] * DAT_00788160);
    start_b[1] = (int)((double)start_b[0] * DAT_00788160);
    if (255 < start_r[1]) start_r[1] = 255;
    if (255 < start_g[1]) start_g[1] = 255;
    if (255 < start_b[1]) start_b[1] = 255;
    end_r[1] = (int)((double)end_r[0] * DAT_00788160);
    end_g[1] = (int)((double)end_g[0] * DAT_00788160);
    end_b[1] = (int)((double)end_b[0] * DAT_00788160);
    if (255 < end_r[1]) end_r[1] = 255;
    if (255 < end_g[1]) end_g[1] = 255;
    if (255 < end_b[1]) end_b[1] = 255;

    double sr2 = (double)start_r[2];
    double sg2 = (double)start_g[2];
    double sb2 = (double)start_b[2];
    double er2 = (double)end_r[2];
    double eg2 = (double)end_g[2];

    start_r[3] = (int)(sr2 * DAT_00788168);
    start_g[3] = (int)(sg2 * DAT_00788168);
    start_b[3] = (int)(sb2 * DAT_00788168);
    double eb2 = (double)end_b[2];
    end_r[3] = (int)(er2 * DAT_00788168);
    end_g[3] = (int)(eg2 * DAT_00788168);
    end_b[3] = (int)(DAT_00788168 * eb2);

    start_r[4] = (int)(sr2 * DAT_00788170);
    start_g[4] = (int)(sg2 * DAT_00788170);
    start_b[4] = (int)(sb2 * DAT_00788170);
    end_r[4] = (int)(er2 * DAT_00788170);
    end_g[4] = (int)(eg2 * DAT_00788170);
    end_b[4] = (int)(DAT_00788170 * eb2);

    start_r[5] = (int)(sr2 * DAT_00788178);
    start_g[5] = (int)(sg2 * DAT_00788178);
    start_b[5] = (int)(sb2 * DAT_00788178);
    end_r[5] = (int)(er2 * DAT_00788178);
    end_g[5] = (int)(eg2 * DAT_00788178);
    end_b[5] = (int)(DAT_00788178 * eb2);

    if (param_1) {
        start_r[6] = (int)(sr2 * DAT_00788180);
        start_g[6] = (int)(sg2 * DAT_00788180);
        start_b[6] = (int)(sb2 * DAT_00788180);
        if (255 < start_r[6]) start_r[6] = 255;
        if (255 < start_g[6]) start_g[6] = 255;
        if (255 < start_b[6]) start_b[6] = 255;
        end_r[6] = (int)(er2 * DAT_00788180);
        end_g[6] = (int)(eg2 * DAT_00788180);
        end_b[6] = (int)(eb2 * DAT_00788180);
        if (255 < end_r[6]) end_r[6] = 255;
        if (255 < end_g[6]) end_g[6] = 255;
        if (255 < end_b[6]) end_b[6] = 255;

        start_r[7] = (int)((double)start_r[3] * DAT_00788188);
        start_g[7] = (int)((double)start_g[3] * DAT_00788188);
        start_b[7] = (int)((double)start_b[3] * DAT_00788188);
        if (255 < start_r[7]) start_r[7] = 255;
        if (255 < start_g[7]) start_g[7] = 255;
        if (255 < start_b[7]) start_b[7] = 255;
        end_r[7] = (int)((double)end_r[3] * DAT_00788188);
        end_g[7] = (int)((double)end_g[3] * DAT_00788188);
        end_b[7] = (int)((double)end_b[3] * DAT_00788188);
        if (255 < end_r[7]) end_r[7] = 255;
        if (255 < end_g[7]) end_g[7] = 255;
        if (255 < end_b[7]) end_b[7] = 255;
    }

    start_r[8] = (start_r[1] + start_r[0]) / 2;
    start_g[8] = (start_g[1] + start_g[0]) / 2;
    start_b[8] = (start_b[1] + start_b[0]) / 2;
    if (255 < start_r[8]) start_r[8] = 255;
    if (255 < start_g[8]) start_g[8] = 255;
    if (255 < start_b[8]) start_b[8] = 255;
    end_r[8] = (end_r[1] + end_r[0]) / 2;
    end_g[8] = (end_g[1] + end_g[0]) / 2;
    end_b[8] = (end_b[1] + end_b[0]) / 2;
    if (255 < end_r[8]) end_r[8] = 255;
    if (255 < end_g[8]) end_g[8] = 255;
    if (255 < end_b[8]) end_b[8] = 255;
}
// ===== end graphicsclass_autopal.inl =====
// ===== graphicsclass_setpal.inl (merged in place) =====

// shims: unqualified graphicsclass methods called on char* self
static void autopal(char *self, bool b) { ((graphicsclass *)(self))->autopal(b); }
static void brightendpal(char *self) { ((graphicsclass *)(self))->brightendpal(); }
static void updatepal(char *self, int l) { ((graphicsclass *)(self))->updatepal(l); }

static void graphicsclass_setpal_impl(char *self, int param_1, bool param_2)

{
  char *slot;      // walks self+i*4, i.e. &start_r[i]/&start_g[i]/&start_b[i]/&end_*[i] in lockstep
  int trip_count;  // invert-loop trip counter (param_1==6/7 blocks)
  int remaining;   // usually a plain "copy 8 entries" countdown; in the param_1==6/7
                   // invert blocks it doubles as a prefetched start_g[i+1] scratch value
  int next_start_b;  // prefetched start_b[i+1], used one iteration later (param_1==6/7)
  int next_start_r;  // prefetched start_r[i+1], used one iteration later (param_1==6/7)

  if (param_1 == 10) {
    *(int *)(self + 0x2888) = 0xb;
    *(int *)(self + 0x28b0) = 0x52;
    *(int *)(self + 0x28d8) = 0;
    *(int *)(self + 0x288c) = 0x11;
    remaining = 8;
    *(int *)(self + 0x28b4) = 99;
    *(int *)(self + 0x28dc) = 0;
    *(int *)(self + 0x2890) = 0x46;
    *(int *)(self + 0x28b8) = 0xf9;
    *(int *)(self + 0x28e0) = 0x10;
    *(int *)(self + 0x2894) = 0x46;
    *(int *)(self + 0x28bc) = 0xf9;
    *(int *)(self + 0x28e4) = 0x10;
    *(int *)(self + 0x2898) = 0x1f;
    *(int *)(self + 0x28c0) = 0xa6;
    *(int *)(self + 0x28e8) = 0;
    *(int *)(self + 0x289c) = 0x46;
    *(int *)(self + 0x28c4) = 0xf9;
    *(int *)(self + 0x28ec) = 0x10;
    *(int *)(self + 0x28a0) = 0x46;
    *(int *)(self + 0x28c8) = 0xf9;
    *(int *)(self + 0x28f0) = 0x10;
    *(int *)(self + 0x28a4) = 0x46;
    *(int *)(self + 0x28cc) = 0xf9;
    *(int *)(self + 0x28f4) = 0x10;
    *(int *)(self + 0x28a8) = 0x46;
    *(int *)(self + 0x28d0) = 0xf9;
    *(int *)(self + 0x28f8) = 0x10;
    slot = self;
    do {
      *(int *)(slot + 0x2928) = *(int *)(slot + 0x28b0);
      *(int *)(slot + 0x2950) = *(int *)(slot + 0x28d8);
      *(int *)(slot + 0x2900) = *(int *)(slot + 0x2888);
      slot = slot + 4;
      remaining = remaining + -1;
    } while (remaining != 0);
    goto LAB_004502d0;
  }
  if (param_1 < 0xb) {
    if (param_1 == 4) {
      *(int *)(self + 0x2888) = 0x3e;
      *(int *)(self + 0x28b0) = 0;
      *(int *)(self + 0x28d8) = 0;
      *(int *)(self + 0x2890) = 0xe2;
      *(int *)(self + 0x28b8) = 0x19;
      *(int *)(self + 0x28e0) = 0x11;
      *(int *)(self + 0x28a0) = 0xff;
      *(int *)(self + 0x28c8) = 0x2e;
      *(int *)(self + 0x28f0) = 0x1f;
      *(int *)(self + 0x28a4) = 0xe0;
      *(int *)(self + 0x28cc) = 0x28;
      *(int *)(self + 0x28f4) = 0x1b;
      autopal(self,false);
      *(int *)(self + 0x2900) = 0x3d;
      *(int *)(self + 0x2928) = 0x33;
      *(int *)(self + 0x2950) = 6;
      *(int *)(self + 0x2908) = 0xe2;
      *(int *)(self + 0x2930) = 0xe2;
LAB_00451411:
      *(int *)(self + 0x2958) = 0x11;
      *(int *)(self + 0x2918) = 0xff;
      *(int *)(self + 0x2940) = 0xff;
      *(int *)(self + 0x2968) = 0x1f;
      *(int *)(self + 0x291c) = 0xe0;
      *(int *)(self + 0x2944) = 0xe0;
      *(int *)(self + 0x296c) = 0x1b;
      autopal(self,false);
      goto LAB_004502d0;
    }
    if (param_1 < 5) {
      if (param_1 == 1) {
        *(int *)(self + 0x2888) = 0x44;
        *(int *)(self + 0x28b0) = 0;
        *(int *)(self + 0x28d8) = 0x43;
        *(int *)(self + 0x2890) = 0xba;
        *(int *)(self + 0x28b8) = 0xf;
        *(int *)(self + 0x28e0) = 0xb5;
        *(int *)(self + 0x28a0) = 0xd3;
        *(int *)(self + 0x28c8) = 0x12;
        *(int *)(self + 0x28f0) = 0xcb;
        *(int *)(self + 0x28a4) = 0xb9;
        *(int *)(self + 0x28cc) = 0xf;
        *(int *)(self + 0x28f4) = 0xb2;
        autopal(self,false);
        *(int *)(self + 0x2900) = 0x47;
        *(int *)(self + 0x2928) = 9;
        *(int *)(self + 0x2950) = 5;
        *(int *)(self + 0x2908) = 0xc9;
        *(int *)(self + 0x2930) = 0x47;
        *(int *)(self + 0x2958) = 0x39;
        *(int *)(self + 0x2918) = 0xff;
        *(int *)(self + 0x2940) = 0x53;
        *(int *)(self + 0x2968) = 0x5e;
        *(int *)(self + 0x291c) = 0xe0;
        *(int *)(self + 0x2944) = 0x49;
        *(int *)(self + 0x296c) = 0x52;
        autopal(self,false);
        goto LAB_004502d0;
      }
      if (param_1 < 2) {
        if (param_1 == 0) {
          *(int *)(self + 0x2888) = 0x47;
          *(int *)(self + 0x28b0) = 0x11;
          *(int *)(self + 0x28d8) = 5;
          *(int *)(self + 0x2890) = 0xc1;
          *(int *)(self + 0x28b8) = 0x11;
          *(int *)(self + 0x28e0) = 0x1e;
          *(int *)(self + 0x28a0) = 0xff;
          *(int *)(self + 0x28c8) = 0x1f;
          *(int *)(self + 0x28f0) = 0x37;
          *(int *)(self + 0x28a4) = 0xe0;
          *(int *)(self + 0x28cc) = 0x1b;
          *(int *)(self + 0x28f4) = 0x30;
          autopal(self,false);
          *(int *)(self + 0x2900) = 0x3d;
          *(int *)(self + 0x2928) = 0x33;
          *(int *)(self + 0x2950) = 6;
          *(int *)(self + 0x2908) = 0xd7;
          *(int *)(self + 0x2930) = 0xbd;
          goto LAB_00451411;
        }
      }
      else {
        if (param_1 == 2) {
          *(int *)(self + 0x2888) = 0x10;
          *(int *)(self + 0x28b0) = 0x10;
          *(int *)(self + 0x28d8) = 0x10;
          *(int *)(self + 0x2900) = 0x10;
          *(int *)(self + 0x2928) = 0x10;
          *(int *)(self + 0x2950) = 0x10;
          *(int *)(self + 0x2890) = 0x80;
          *(int *)(self + 0x28b8) = 0x80;
          *(int *)(self + 0x28e0) = 0x80;
          *(int *)(self + 0x2908) = 0x80;
          *(int *)(self + 0x2930) = 0x80;
          *(int *)(self + 0x2958) = 0x80;
          autopal(self,true);
          goto LAB_004502d0;
        }
        if (param_1 == 3) {
          *(int *)(self + 0x2888) = 0;
          *(int *)(self + 0x28b0) = 0x45;
          *(int *)(self + 0x28d8) = 0x44;
          *(int *)(self + 0x2890) = 0xf;
          *(int *)(self + 0x28b8) = 0xba;
          *(int *)(self + 0x28e0) = 0xba;
          *(int *)(self + 0x28a0) = 0x12;
          *(int *)(self + 0x28c8) = 0xd1;
          *(int *)(self + 0x28f0) = 0xd3;
          *(int *)(self + 0x28a4) = 0xf;
          *(int *)(self + 0x28cc) = 0xb7;
          *(int *)(self + 0x28f4) = 0xb9;
          autopal(self,false);
          *(int *)(self + 0x2900) = 7;
          *(int *)(self + 0x2928) = 5;
          *(int *)(self + 0x2950) = 0x47;
          *(int *)(self + 0x2908) = 0x43;
          *(int *)(self + 0x2930) = 0x39;
          *(int *)(self + 0x2958) = 0xc9;
          *(int *)(self + 0x2918) = 0x53;
          *(int *)(self + 0x2940) = 100;
          *(int *)(self + 0x2968) = 0xff;
          *(int *)(self + 0x291c) = 0x49;
          *(int *)(self + 0x2944) = 0x58;
          *(int *)(self + 0x296c) = 0xe0;
          autopal(self,false);
          goto LAB_004502d0;
        }
      }
    }
    else {
      if (param_1 == 6) {
        *(int *)(self + 0x2888) = 0;
        *(int *)(self + 0x28b0) = 0;
        *(int *)(self + 0x28d8) = 0;
        *(int *)(self + 0x288c) = 0x28;
        next_start_b = 0;
        *(int *)(self + 0x28b4) = 0x14;
        *(int *)(self + 0x28dc) = 0;
        next_start_r = 0;
        *(int *)(self + 0x2890) = 0xff;
        *(int *)(self + 0x28b8) = 0x80;
        trip_count = 0;
        *(int *)(self + 0x28e0) = 0;
        *(int *)(self + 0x2894) = 0xff;
        *(int *)(self + 0x28bc) = 0x80;
        *(int *)(self + 0x28e4) = 0;
        *(int *)(self + 0x2898) = 0xff;
        *(int *)(self + 0x28c0) = 0x80;
        *(int *)(self + 0x28e8) = 0;
        *(int *)(self + 0x289c) = 0x40;
        *(int *)(self + 0x28c4) = 0x20;
        *(int *)(self + 0x28ec) = 0;
        *(int *)(self + 0x28a0) = 0xff;
        *(int *)(self + 0x28c8) = 0x80;
        *(int *)(self + 0x28f0) = 0;
        *(int *)(self + 0x28a4) = 0xff;
        *(int *)(self + 0x28cc) = 0x80;
        *(int *)(self + 0x28f4) = 0;
        *(int *)(self + 0x28a8) = 0;
        *(int *)(self + 0x28d0) = 0;
        *(int *)(self + 0x28f8) = 0;
        remaining = 0;  // here: prefetched start_g[i+1], not a countdown (see decl comment)
        slot = self;
        while( true ) {
          trip_count = trip_count + 1;
          *(int *)(slot + 0x2900) = 0xff - next_start_b;
          *(int *)(slot + 0x28d8) = 0xff - next_start_b;
          *(int *)(slot + 0x2950) = 0xff - remaining;
          *(int *)(slot + 0x2928) = 0xff - next_start_r;
          *(int *)(slot + 0x28b0) = 0xff - *(int *)(slot + 0x28b0);
          *(int *)(slot + 0x2888) = 0xff - *(int *)(slot + 0x2888);
          if (trip_count == 8) break;
          remaining = *(int *)(slot + 0x28b4);
          next_start_r = *(int *)(slot + 0x288c);
          next_start_b = *(int *)(slot + 0x28dc);
          slot = slot + 4;
        }
        goto LAB_004502d0;
      }
      if (param_1 < 6) {
        *(int *)(self + 0x2888) = 0;
        *(int *)(self + 0x28b0) = 0;
        *(int *)(self + 0x28d8) = 0;
        *(int *)(self + 0x288c) = 0x28;
        remaining = 8;
        *(int *)(self + 0x28b4) = 0x14;
        *(int *)(self + 0x28dc) = 0;
        *(int *)(self + 0x2890) = 0xff;
        *(int *)(self + 0x28b8) = 0x80;
        *(int *)(self + 0x28e0) = 0;
        *(int *)(self + 0x2894) = 0xff;
        *(int *)(self + 0x28bc) = 0x80;
        *(int *)(self + 0x28e4) = 0;
        *(int *)(self + 0x2898) = 0xff;
        *(int *)(self + 0x28c0) = 0x80;
        *(int *)(self + 0x28e8) = 0;
        *(int *)(self + 0x289c) = 0x40;
        *(int *)(self + 0x28c4) = 0x20;
        *(int *)(self + 0x28ec) = 0;
        *(int *)(self + 0x28a0) = 0xff;
        *(int *)(self + 0x28c8) = 0x80;
        *(int *)(self + 0x28f0) = 0;
        *(int *)(self + 0x28a4) = 0xff;
        *(int *)(self + 0x28cc) = 0x80;
        *(int *)(self + 0x28f4) = 0;
        *(int *)(self + 0x28a8) = 0;
        *(int *)(self + 0x28d0) = 0;
        *(int *)(self + 0x28f8) = 0;
        slot = self;
        do {
          *(int *)(slot + 0x2928) = *(int *)(slot + 0x2888);
          *(int *)(slot + 0x2950) = *(int *)(slot + 0x28b0);
          *(int *)(slot + 0x2900) = *(int *)(slot + 0x28d8);
          slot = slot + 4;
          remaining = remaining + -1;
        } while (remaining != 0);
        goto LAB_004502d0;
      }
      if (param_1 == 7) {
        *(int *)(self + 0x2888) = 0xff;
        *(int *)(self + 0x28b0) = 0x80;
        *(int *)(self + 0x28d8) = 0;
        *(int *)(self + 0x288c) = 0xbf;
        trip_count = 8;
        *(int *)(self + 0x28b4) = 0x90;
        *(int *)(self + 0x28dc) = 0;
        next_start_b = 0;
        *(int *)(self + 0x2890) = 0x28;
        *(int *)(self + 0x28b8) = 0x14;
        next_start_r = 0xff;
        *(int *)(self + 0x28e0) = 0;
        *(int *)(self + 0x2894) = 0x28;
        *(int *)(self + 0x28bc) = 0x14;
        *(int *)(self + 0x28e4) = 0;
        *(int *)(self + 0x2898) = 0x28;
        *(int *)(self + 0x28c0) = 0x14;
        *(int *)(self + 0x28e8) = 0;
        *(int *)(self + 0x289c) = 0xff;
        *(int *)(self + 0x28c4) = 0x80;
        *(int *)(self + 0x28ec) = 0;
        *(int *)(self + 0x28a0) = 0x40;
        *(int *)(self + 0x28c8) = 0x20;
        *(int *)(self + 0x28f0) = 0;
        *(int *)(self + 0x28a4) = 0x40;
        *(int *)(self + 0x28cc) = 0x20;
        *(int *)(self + 0x28f4) = 0;
        *(int *)(self + 0x28a8) = 0xff;
        *(int *)(self + 0x28d0) = 0x80;
        *(int *)(self + 0x28f8) = 0;
        remaining = 0x80;  // here too: prefetched start_g[i+1] scratch, not a countdown
        slot = self;
        while( true ) {
          *(int *)(slot + 0x2900) = 0xff - next_start_b;
          *(int *)(slot + 0x28d8) = 0xff - next_start_b;
          *(int *)(slot + 0x2950) = 0xff - remaining;
          *(int *)(slot + 0x2928) = 0xff - next_start_r;
          *(int *)(slot + 0x28b0) = 0xff - *(int *)(slot + 0x28b0);
          *(int *)(slot + 0x2888) = 0xff - *(int *)(slot + 0x2888);
          trip_count = trip_count + -1;
          if (trip_count == 0) break;
          remaining = *(int *)(slot + 0x28b4);
          next_start_r = *(int *)(slot + 0x288c);
          next_start_b = *(int *)(slot + 0x28dc);
          slot = slot + 4;
        }
        goto LAB_004502d0;
      }
      if (param_1 == 9) {
        *(int *)(self + 0x2888) = 0x4c;
        *(int *)(self + 0x28b0) = 0x4c;
        *(int *)(self + 0x28d8) = 0x4c;
        *(int *)(self + 0x288c) = 0x60;
        remaining = 8;
        *(int *)(self + 0x28b4) = 0x60;
        *(int *)(self + 0x28dc) = 0x60;
        *(int *)(self + 0x2890) = 0xf2;
        *(int *)(self + 0x28b8) = 0xf2;
        *(int *)(self + 0x28e0) = 0xf2;
        *(int *)(self + 0x2894) = 0xf2;
        *(int *)(self + 0x28bc) = 0xf2;
        *(int *)(self + 0x28e4) = 0xf2;
        *(int *)(self + 0x2898) = 0xa4;
        *(int *)(self + 0x28c0) = 0xa4;
        *(int *)(self + 0x28e8) = 0xa4;
        *(int *)(self + 0x289c) = 0xf2;
        *(int *)(self + 0x28c4) = 0xf2;
        *(int *)(self + 0x28ec) = 0xf2;
        *(int *)(self + 0x28a0) = 0xf2;
        *(int *)(self + 0x28c8) = 0xf2;
        *(int *)(self + 0x28f0) = 0xf2;
        *(int *)(self + 0x28a4) = 0xf2;
        *(int *)(self + 0x28cc) = 0xf2;
        *(int *)(self + 0x28f4) = 0xf2;
        *(int *)(self + 0x28a8) = 0xf2;
        *(int *)(self + 0x28d0) = 0xf2;
        *(int *)(self + 0x28f8) = 0xf2;
        slot = self;
        do {
          *(int *)(slot + 0x2928) = *(int *)(slot + 0x28b0);
          *(int *)(slot + 0x2950) = *(int *)(slot + 0x28d8);
          *(int *)(slot + 0x2900) = *(int *)(slot + 0x2888);
          slot = slot + 4;
          remaining = remaining + -1;
        } while (remaining != 0);
        brightendpal(self);
        goto LAB_004502d0;
      }
    }
  }
  else {
    if (param_1 == 0xf) {
      *(int *)(self + 0x2888) = 0x52;
      *(int *)(self + 0x28b0) = 0x4c;
      *(int *)(self + 0x28d8) = 0;
      *(int *)(self + 0x288c) = 0x62;
      remaining = 8;
      *(int *)(self + 0x28b4) = 0x60;
      *(int *)(self + 0x28dc) = 0;
      *(int *)(self + 0x2890) = 0xf2;
      *(int *)(self + 0x28b8) = 0xf9;
      *(int *)(self + 0x28e0) = 0x10;
      *(int *)(self + 0x2894) = 0xf2;
      *(int *)(self + 0x28bc) = 0xf9;
      *(int *)(self + 0x28e4) = 0x10;
      *(int *)(self + 0x2898) = 0xa5;
      *(int *)(self + 0x28c0) = 0xa3;
      *(int *)(self + 0x28e8) = 0;
      *(int *)(self + 0x289c) = 0xf2;
      *(int *)(self + 0x28c4) = 0xf9;
      *(int *)(self + 0x28ec) = 0x10;
      *(int *)(self + 0x28a0) = 0xf2;
      *(int *)(self + 0x28c8) = 0xf9;
      *(int *)(self + 0x28f0) = 0x10;
      *(int *)(self + 0x28a4) = 0xf2;
      *(int *)(self + 0x28cc) = 0xf9;
      *(int *)(self + 0x28f4) = 0x10;
      *(int *)(self + 0x28a8) = 0xf2;
      *(int *)(self + 0x28d0) = 0xf9;
      *(int *)(self + 0x28f8) = 0x10;
      slot = self;
      do {
        *(int *)(slot + 0x2928) = *(int *)(slot + 0x28b0);
        *(int *)(slot + 0x2950) = *(int *)(slot + 0x28d8);
        *(int *)(slot + 0x2900) = *(int *)(slot + 0x2888);
        slot = slot + 4;
        remaining = remaining + -1;
      } while (remaining != 0);
      goto LAB_004502d0;
    }
    if (param_1 < 0x10) {
      if (param_1 == 0xc) {
        *(int *)(self + 0x2888) = 0x52;
        *(int *)(self + 0x28b0) = 0xb;
        *(int *)(self + 0x28d8) = 0;
        *(int *)(self + 0x288c) = 99;
        remaining = 8;
        *(int *)(self + 0x28b4) = 0x11;
        *(int *)(self + 0x28dc) = 0;
        *(int *)(self + 0x2890) = 0xf9;
        *(int *)(self + 0x28b8) = 0x46;
        *(int *)(self + 0x28e0) = 0x10;
        *(int *)(self + 0x2894) = 0xf9;
        *(int *)(self + 0x28bc) = 0x46;
        *(int *)(self + 0x28e4) = 0x10;
        *(int *)(self + 0x2898) = 0xa6;
        *(int *)(self + 0x28c0) = 0x1f;
        *(int *)(self + 0x28e8) = 0;
        *(int *)(self + 0x289c) = 0xf9;
        *(int *)(self + 0x28c4) = 0x46;
        *(int *)(self + 0x28ec) = 0x10;
        *(int *)(self + 0x28a0) = 0xf9;
        *(int *)(self + 0x28c8) = 0x46;
        *(int *)(self + 0x28f0) = 0x10;
        *(int *)(self + 0x28a4) = 0xf9;
        *(int *)(self + 0x28cc) = 0x46;
        *(int *)(self + 0x28f4) = 0x10;
        *(int *)(self + 0x28a8) = 0xf9;
        *(int *)(self + 0x28d0) = 0x46;
        *(int *)(self + 0x28f8) = 0x10;
        slot = self;
        do {
          *(int *)(slot + 0x2928) = *(int *)(slot + 0x28b0);
          *(int *)(slot + 0x2950) = *(int *)(slot + 0x28d8);
          *(int *)(slot + 0x2900) = *(int *)(slot + 0x2888);
          slot = slot + 4;
          remaining = remaining + -1;
        } while (remaining != 0);
        goto LAB_004502d0;
      }
      if (param_1 < 0xc) {
        *(int *)(self + 0x2888) = 0x18;
        *(int *)(self + 0x28b0) = 0;
        *(int *)(self + 0x28d8) = 0x52;
        *(int *)(self + 0x288c) = 0x22;
        remaining = 8;
        *(int *)(self + 0x28b4) = 0;
        *(int *)(self + 0x28dc) = 99;
        *(int *)(self + 0x2890) = 0x6d;
        *(int *)(self + 0x28b8) = 0x10;
        *(int *)(self + 0x28e0) = 0xf9;
        *(int *)(self + 0x2894) = 0x6d;
        *(int *)(self + 0x28bc) = 0x10;
        *(int *)(self + 0x28e4) = 0xf9;
        *(int *)(self + 0x2898) = 0x3b;
        *(int *)(self + 0x28c0) = 0;
        *(int *)(self + 0x28e8) = 0xa6;
        *(int *)(self + 0x289c) = 0x6d;
        *(int *)(self + 0x28c4) = 0x10;
        *(int *)(self + 0x28ec) = 0xf9;
        *(int *)(self + 0x28a0) = 0x6d;
        *(int *)(self + 0x28c8) = 0x10;
        *(int *)(self + 0x28f0) = 0xf9;
        *(int *)(self + 0x28a4) = 0x6d;
        *(int *)(self + 0x28cc) = 0x10;
        *(int *)(self + 0x28f4) = 0xf9;
        *(int *)(self + 0x28a8) = 0x6d;
        *(int *)(self + 0x28d0) = 0x10;
        *(int *)(self + 0x28f8) = 0xf9;
        slot = self;
        do {
          *(int *)(slot + 0x2928) = *(int *)(slot + 0x28b0);
          *(int *)(slot + 0x2950) = *(int *)(slot + 0x28d8);
          *(int *)(slot + 0x2900) = *(int *)(slot + 0x2888);
          slot = slot + 4;
          remaining = remaining + -1;
        } while (remaining != 0);
        goto LAB_004502d0;
      }
      if (param_1 == 0xd) {
        *(int *)(self + 0x2888) = 0;
        *(int *)(self + 0x28b0) = 0x4e;
        *(int *)(self + 0x28d8) = 0x52;
        *(int *)(self + 0x288c) = 0;
        remaining = 8;
        *(int *)(self + 0x28b4) = 0x59;
        *(int *)(self + 0x28dc) = 99;
        *(int *)(self + 0x2890) = 0x10;
        *(int *)(self + 0x28b8) = 0xd7;
        *(int *)(self + 0x28e0) = 0xf9;
        *(int *)(self + 0x2894) = 0x10;
        *(int *)(self + 0x28bc) = 0xd7;
        *(int *)(self + 0x28e4) = 0xf9;
        *(int *)(self + 0x2898) = 0;
        *(int *)(self + 0x28c0) = 0x94;
        *(int *)(self + 0x28e8) = 0xa6;
        *(int *)(self + 0x289c) = 0x10;
        *(int *)(self + 0x28c4) = 0xd7;
        *(int *)(self + 0x28ec) = 0xf9;
        *(int *)(self + 0x28a0) = 0x10;
        *(int *)(self + 0x28c8) = 0xd7;
        *(int *)(self + 0x28f0) = 0xf9;
        *(int *)(self + 0x28a4) = 0x10;
        *(int *)(self + 0x28cc) = 0xd7;
        *(int *)(self + 0x28f4) = 0xf9;
        *(int *)(self + 0x28a8) = 0x10;
        *(int *)(self + 0x28d0) = 0xd7;
        *(int *)(self + 0x28f8) = 0xf9;
        slot = self;
        do {
          *(int *)(slot + 0x2928) = *(int *)(slot + 0x28b0);
          *(int *)(slot + 0x2950) = *(int *)(slot + 0x28d8);
          *(int *)(slot + 0x2900) = *(int *)(slot + 0x2888);
          slot = slot + 4;
          remaining = remaining + -1;
        } while (remaining != 0);
        goto LAB_004502d0;
      }
      if (param_1 == 0xe) {
        *(int *)(self + 0x2888) = 0x52;
        *(int *)(self + 0x28b0) = 0;
        *(int *)(self + 0x28d8) = 0x4e;
        *(int *)(self + 0x288c) = 99;
        remaining = 8;
        *(int *)(self + 0x28b4) = 0;
        *(int *)(self + 0x28dc) = 0x59;
        *(int *)(self + 0x2890) = 0xf9;
        *(int *)(self + 0x28b8) = 0x10;
        *(int *)(self + 0x28e0) = 0xd7;
        *(int *)(self + 0x2894) = 0xf9;
        *(int *)(self + 0x28bc) = 0x10;
        *(int *)(self + 0x28e4) = 0xd7;
        *(int *)(self + 0x2898) = 0xa6;
        *(int *)(self + 0x28c0) = 0;
        *(int *)(self + 0x28e8) = 0x94;
        *(int *)(self + 0x289c) = 0xf9;
        *(int *)(self + 0x28c4) = 0x10;
        *(int *)(self + 0x28ec) = 0xd7;
        *(int *)(self + 0x28a0) = 0xf9;
        *(int *)(self + 0x28c8) = 0x10;
        *(int *)(self + 0x28f0) = 0xd7;
        *(int *)(self + 0x28a4) = 0xf9;
        *(int *)(self + 0x28cc) = 0x10;
        *(int *)(self + 0x28f4) = 0xd7;
        *(int *)(self + 0x28a8) = 0xf9;
        *(int *)(self + 0x28d0) = 0x10;
        *(int *)(self + 0x28f8) = 0xd7;
        slot = self;
        do {
          *(int *)(slot + 0x2928) = *(int *)(slot + 0x28b0);
          *(int *)(slot + 0x2950) = *(int *)(slot + 0x28d8);
          *(int *)(slot + 0x2900) = *(int *)(slot + 0x2888);
          slot = slot + 4;
          remaining = remaining + -1;
        } while (remaining != 0);
        goto LAB_004502d0;
      }
    }
    else {
      if (param_1 == 100) {
        *(int *)(self + 0x2888) = 0x26;
        *(int *)(self + 0x28b0) = 0x26;
        *(int *)(self + 0x28d8) = 0x26;
        *(int *)(self + 0x288c) = 0x30;
        remaining = 8;
        *(int *)(self + 0x28b4) = 0x30;
        *(int *)(self + 0x28dc) = 0x30;
        *(int *)(self + 0x2890) = 0x79;
        *(int *)(self + 0x28b8) = 0x79;
        *(int *)(self + 0x28e0) = 0x79;
        *(int *)(self + 0x2894) = 0x79;
        *(int *)(self + 0x28bc) = 0x79;
        *(int *)(self + 0x28e4) = 0x79;
        *(int *)(self + 0x2898) = 0x52;
        *(int *)(self + 0x28c0) = 0x52;
        *(int *)(self + 0x28e8) = 0x52;
        *(int *)(self + 0x289c) = 0x79;
        *(int *)(self + 0x28c4) = 0x79;
        *(int *)(self + 0x28ec) = 0x79;
        *(int *)(self + 0x28a0) = 0x79;
        *(int *)(self + 0x28c8) = 0x79;
        *(int *)(self + 0x28f0) = 0x79;
        *(int *)(self + 0x28a4) = 0x79;
        *(int *)(self + 0x28cc) = 0x79;
        *(int *)(self + 0x28f4) = 0x79;
        *(int *)(self + 0x28a8) = 0x79;
        *(int *)(self + 0x28d0) = 0x79;
        *(int *)(self + 0x28f8) = 0x79;
        slot = self;
        do {
          *(int *)(slot + 0x2928) = *(int *)(slot + 0x28b0);
          *(int *)(slot + 0x2950) = *(int *)(slot + 0x28d8);
          *(int *)(slot + 0x2900) = *(int *)(slot + 0x2888);
          slot = slot + 4;
          remaining = remaining + -1;
        } while (remaining != 0);
        *(int *)(self + 0x289c) = 0x40;
        *(int *)(self + 0x28c4) = 0x40;
        *(int *)(self + 0x28ec) = 0x40;
        *(int *)(self + 0x2914) = 0x40;
        *(int *)(self + 0x293c) = 0x40;
        *(int *)(self + 0x2964) = 0x40;
        goto LAB_004502d0;
      }
      if (param_1 < 0x65) {
        if (param_1 == 0x1e) {
          *(int *)(self + 0x2888) = 0;
          *(int *)(self + 0x28b0) = 0;
          *(int *)(self + 0x28d8) = 0;
          *(int *)(self + 0x288c) = 0;
          remaining = 8;
          *(int *)(self + 0x28b4) = 0;
          *(int *)(self + 0x28dc) = 0;
          *(int *)(self + 0x2890) = 0xff;
          *(int *)(self + 0x28b8) = 0xff;
          *(int *)(self + 0x28e0) = 0xff;
          *(int *)(self + 0x2894) = 0xff;
          *(int *)(self + 0x28bc) = 0xff;
          *(int *)(self + 0x28e4) = 0xff;
          *(int *)(self + 0x2898) = 0xff;
          *(int *)(self + 0x28c0) = 0xff;
          *(int *)(self + 0x28e8) = 0xff;
          *(int *)(self + 0x289c) = 0xff;
          *(int *)(self + 0x28c4) = 0xff;
          *(int *)(self + 0x28ec) = 0xff;
          *(int *)(self + 0x28a0) = 0xff;
          *(int *)(self + 0x28c8) = 0xff;
          *(int *)(self + 0x28f0) = 0xff;
          *(int *)(self + 0x28a4) = 0xff;
          *(int *)(self + 0x28cc) = 0xff;
          *(int *)(self + 0x28f4) = 0xff;
          *(int *)(self + 0x28a8) = 0xff;
          *(int *)(self + 0x28d0) = 0xff;
          *(int *)(self + 0x28f8) = 0xff;
          slot = self;
          do {
            *(int *)(slot + 0x2928) = *(int *)(slot + 0x28b0);
            *(int *)(slot + 0x2950) = *(int *)(slot + 0x28d8);
            *(int *)(slot + 0x2900) = *(int *)(slot + 0x2888);
            slot = slot + 4;
            remaining = remaining + -1;
          } while (remaining != 0);
          *(int *)(self + 0x2900) = 0;
          *(int *)(self + 0x2928) = 0;
          *(int *)(self + 0x2950) = 0;
          *(int *)(self + 0x2904) = 0;
          *(int *)(self + 0x292c) = 0;
          *(int *)(self + 0x2954) = 0;
          *(int *)(self + 0x2908) = 0xff;
          *(int *)(self + 0x2930) = 0xff;
          *(int *)(self + 0x2958) = 0xff;
          *(int *)(self + 0x290c) = 0xff;
          *(int *)(self + 0x2934) = 0xff;
          *(int *)(self + 0x295c) = 0xff;
          *(int *)(self + 0x2910) = 0xff;
          *(int *)(self + 0x2938) = 0xff;
          *(int *)(self + 0x2960) = 0xff;
          *(int *)(self + 0x2914) = 0xff;
          *(int *)(self + 0x293c) = 0xff;
          *(int *)(self + 0x2964) = 0xff;
          *(int *)(self + 0x2918) = 0xff;
          *(int *)(self + 0x2940) = 0xff;
          *(int *)(self + 0x2968) = 0xff;
          *(int *)(self + 0x291c) = 0xff;
          *(int *)(self + 0x2944) = 0xff;
          *(int *)(self + 0x296c) = 0xff;
          *(int *)(self + 0x2920) = 0xff;
          *(int *)(self + 0x2948) = 0xff;
          *(int *)(self + 0x2970) = 0xff;
          goto LAB_004502d0;
        }
      }
      else {
        if (param_1 == 0x65) {
          *(int *)(self + 0x2888) = 0x26;
          *(int *)(self + 0x28b0) = 7;
          *(int *)(self + 0x28d8) = 7;
          *(int *)(self + 0x288c) = 0x30;
          remaining = 8;
          *(int *)(self + 0x28b4) = 9;
          *(int *)(self + 0x28dc) = 9;
          *(int *)(self + 0x2890) = 0x79;
          *(int *)(self + 0x28b8) = 0x18;
          *(int *)(self + 0x28e0) = 0x18;
          *(int *)(self + 0x2894) = 0x79;
          *(int *)(self + 0x28bc) = 0x18;
          *(int *)(self + 0x28e4) = 0x18;
          *(int *)(self + 0x2898) = 0x52;
          *(int *)(self + 0x28c0) = 0x10;
          *(int *)(self + 0x28e8) = 0x10;
          *(int *)(self + 0x289c) = 0x79;
          *(int *)(self + 0x28c4) = 0x18;
          *(int *)(self + 0x28ec) = 0x18;
          *(int *)(self + 0x28a0) = 0x79;
          *(int *)(self + 0x28c8) = 0x18;
          *(int *)(self + 0x28f0) = 0x18;
          *(int *)(self + 0x28a4) = 0x79;
          *(int *)(self + 0x28cc) = 0x18;
          *(int *)(self + 0x28f4) = 0x18;
          *(int *)(self + 0x28a8) = 0x79;
          *(int *)(self + 0x28d0) = 0x18;
          *(int *)(self + 0x28f8) = 0x18;
          slot = self;
          do {
            *(int *)(slot + 0x2928) = *(int *)(slot + 0x28b0);
            *(int *)(slot + 0x2950) = *(int *)(slot + 0x28d8);
            *(int *)(slot + 0x2900) = *(int *)(slot + 0x2888);
            slot = slot + 4;
            remaining = remaining + -1;
          } while (remaining != 0);
          *(int *)(self + 0x289c) = 0x40;
          *(int *)(self + 0x28c4) = 6;
          *(int *)(self + 0x28ec) = 6;
          *(int *)(self + 0x2914) = 0x40;
          *(int *)(self + 0x293c) = 6;
          *(int *)(self + 0x2964) = 6;
          goto LAB_004502d0;
        }
        if (param_1 == 1000) {
          remaining = 8;
          slot = self;
          do {
            *(int *)(slot + 0x28b0) = *(int *)(slot + 0x29a0);
            *(int *)(slot + 0x28d8) = *(int *)(slot + 0x29c8);
            *(int *)(slot + 0x2888) = *(int *)(slot + 0x2978);
            slot = slot + 4;
            remaining = remaining + -1;
          } while (remaining != 0);
          goto LAB_004502d0;
        }
      }
    }
  }
  *(int *)(self + 0x2888) = 0x20;
  *(int *)(self + 0x28b0) = 0x20;
  *(int *)(self + 0x28d8) = 0;
  *(int *)(self + 0x2900) = 0x20;
  *(int *)(self + 0x2928) = 0;
  *(int *)(self + 0x2950) = 0;
  *(int *)(self + 0x288c) = 0x30;
  *(int *)(self + 0x28b4) = 0x30;
  *(int *)(self + 0x28dc) = 0;
  *(int *)(self + 0x2904) = 0x30;
  *(int *)(self + 0x292c) = 0;
  *(int *)(self + 0x2954) = 0;
  *(int *)(self + 0x2890) = 0xff;
  *(int *)(self + 0x28b8) = 0xff;
  *(int *)(self + 0x28e0) = 0;
  *(int *)(self + 0x2908) = 0xff;
  *(int *)(self + 0x2930) = 0;
  *(int *)(self + 0x2958) = 0;
  *(int *)(self + 0x2894) = 0xe1;
  *(int *)(self + 0x28bc) = 0xe1;
  *(int *)(self + 0x28e4) = 0;
  *(int *)(self + 0x290c) = 0xe1;
  *(int *)(self + 0x2934) = 0;
  *(int *)(self + 0x295c) = 0;
  *(int *)(self + 0x2898) = 0xa4;
  *(int *)(self + 0x28c0) = 0xa4;
  *(int *)(self + 0x28e8) = 0;
  *(int *)(self + 0x2910) = 0xa4;
  *(int *)(self + 0x2938) = 0;
  *(int *)(self + 0x2960) = 0;
  *(int *)(self + 0x289c) = 0x60;
  *(int *)(self + 0x28c4) = 0x60;
  *(int *)(self + 0x28ec) = 0;
  *(int *)(self + 0x2914) = 0x60;
  *(int *)(self + 0x293c) = 0;
  *(int *)(self + 0x2964) = 0;
  *(int *)(self + 0x28a0) = 0xff;
  *(int *)(self + 0x28c8) = 0xff;
  *(int *)(self + 0x28f0) = 0;
  *(int *)(self + 0x2918) = 0xff;
  *(int *)(self + 0x2940) = 0;
  *(int *)(self + 0x2968) = 0;
  *(int *)(self + 0x28a4) = 0xff;
  *(int *)(self + 0x28cc) = 0xff;
  *(int *)(self + 0x28f4) = 0;
  *(int *)(self + 0x291c) = 0xff;
  *(int *)(self + 0x2944) = 0;
  *(int *)(self + 0x296c) = 0;
  *(int *)(self + 0x28a8) = 0x28;
  *(int *)(self + 0x28d0) = 0x28;
  *(int *)(self + 0x28f8) = 0;
  *(int *)(self + 0x2920) = 0x28;
  *(int *)(self + 0x2948) = 0;
  *(int *)(self + 0x2970) = 0;
LAB_004502d0:
  if (param_2) {
    updatepal(self,0);
  }
  *(int *)(self + 0x29f4) = param_1;
  return;
}

void graphicsclass::setpal(int param_1, bool param_2) {
    graphicsclass_setpal_impl((char *)(this), param_1, param_2);
}
// ===== end graphicsclass_setpal.inl =====
// ===== graphicsclass_draw3dscene_ending.inl (merged in place) =====
// shim: draw3dquad is a graphicsclass method; call it through the char* self/g.
static void d3se_draw3dquad(char *self, char *g, int a, int b, int c, int d, int e) {
    ((graphicsclass *)(self))->draw3dquad(*(gameclass *)(g), a, b, c, d, e);
}


static void graphicsclass_draw3dscene_ending_impl(char *self, char *param_1)

{
  int num_sides;   // shape side count (param_1+0xfc); reused below as an
                   // (enemy_idx * 4) quad-vertex offset once the shape dispatch is done
  int wave_base;
  char *enemy_ptr;    // walks param_1's enemies[] array, stride 0x14
  unsigned int enemy_idx;
  int unused_iVar5;   // declared but never used (dead Ghidra artifact)

  num_sides = *(int *)(param_1 + 0xfc);
  if (num_sides == 4) {
    d3se_draw3dquad(self, param_1, 1,2,8,7,1);
    d3se_draw3dquad(self, param_1, 3,0,6,9,1);
    d3se_draw3dquad(self, param_1, 0x12,0x13,0xd,0xc,2);
    d3se_draw3dquad(self, param_1, 0x13,0x14,0xe,0xd,2);
    d3se_draw3dquad(self, param_1, 0x14,0x15,0xf,0xe,2);
    d3se_draw3dquad(self, param_1, 0x15,0x12,0xc,0xf,2);
  }
  else if (num_sides == 5) {
    d3se_draw3dquad(self, param_1, 1,2,8,7,1);
    d3se_draw3dquad(self, param_1, 3,4,10,9,1);
    d3se_draw3dquad(self, param_1, 0x18,0x19,0x1a,0x1b,8);
    d3se_draw3dquad(self, param_1, 0x12,0x13,0xd,0xc,2);
    d3se_draw3dquad(self, param_1, 0x13,0x14,0xe,0xd,2);
    d3se_draw3dquad(self, param_1, 0x14,0x15,0xf,0xe,2);
    d3se_draw3dquad(self, param_1, 0x15,0x16,0x10,0xf,2);
    d3se_draw3dquad(self, param_1, 0x16,0x12,0xc,0x10,2);
  }
  else if (num_sides == 6) {
    d3se_draw3dquad(self, param_1, 1,2,8,7,1);
    d3se_draw3dquad(self, param_1, 3,4,10,9,1);
    d3se_draw3dquad(self, param_1, 5,0,6,0xb,1);
    d3se_draw3dquad(self, param_1, 0x12,0x13,0xd,0xc,2);
    d3se_draw3dquad(self, param_1, 0x13,0x14,0xe,0xd,2);
    d3se_draw3dquad(self, param_1, 0x14,0x15,0xf,0xe,2);
    d3se_draw3dquad(self, param_1, 0x15,0x16,0x10,0xf,2);
    d3se_draw3dquad(self, param_1, 0x16,0x17,0x11,0x10,2);
    d3se_draw3dquad(self, param_1, 0x17,0x12,0xc,0x11,2);
  }
  *(int *)(param_1 + 0x542c) = *(int *)(param_1 + 0x5418) + *(int *)(param_1 + 0x541c);
  if (0 < *(int *)(param_1 + 0x2860)) {
    enemy_ptr = param_1 + 0x154;
    enemy_idx = 0;
    do {
      if (((*(int *)enemy_ptr < *(int *)(param_1 + 0x538c)) &&
          (*(int *)(enemy_ptr + -4) < *(int *)(param_1 + 0xfc))) && (enemy_ptr[0xc] != (char)0x0)) {
        wave_base = *(int *)(param_1 + 0x542c);
        num_sides = enemy_idx * 4;  // reused as quad_offset here, see decl comment
        d3se_draw3dquad(self, param_1, wave_base + num_sides,wave_base + 1 + num_sides,wave_base + 2 + num_sides,
                   wave_base + 3 + num_sides,(enemy_idx & 1) + 2);
      }
      enemy_idx = enemy_idx + 1;
      enemy_ptr = enemy_ptr + 0x14;
    } while ((int)enemy_idx < *(int *)(param_1 + 0x2860));
  }
  return;
}

void graphicsclass::draw3dscene_ending(gameclass &param_1) {
    graphicsclass_draw3dscene_ending_impl((char *)(this), (char *)(&param_1));
}
// ===== end graphicsclass_draw3dscene_ending.inl =====
// ===== graphicsclass_compose3dframe.inl (merged in place) =====
#ifndef DAT_007880c8
#define DAT_007880c8 (360.0)
#endif
#ifndef DAT_00788148
#define DAT_00788148 (20000.0)
#endif
#ifndef DAT_00788150
#define DAT_00788150 (8.0)
#endif
#ifndef DAT_00788158
#define DAT_00788158 (-6.0)
#endif


static void graphicsclass_compose3dframe_impl(char *self, char *param_1, char *param_2)

{
  // Note: this is a straight decompile, so several locals below are reused as
  // scratch storage for more than one quantity across the function (the
  // compiler recycled the same register for unrelated values in different
  // spans). Names reflect each local's dominant role; comments flag the
  // spots where the meaning shifts.
  unsigned int level;       // current game difficulty level (gameclass+0xe4)
  int wallSide;             // side index a wall entry belongs to
  long cosTable;            // helpclass cos lookup table pointer
  long sinTable;            // helpclass sin lookup table pointer
  double markerScale;       // small radial scale for the cursor/pointer marker
  int numSides;             // side count of the polygon tunnel (gameclass+0xfc)
  char *wallPtr;            // cursor into the wall/obstacle array
  int curAngle;             // current rotation angle (gameclass+0xec)
  int stepsLeft;            // countdown counter for the angle-chase loop
  int vertIdx;              // next output vertex slot index
  int prevAngleSlot;        // angle slot one step behind vertIdx in the chase loop
  int parityFlag;           // even/odd side toggle (gameclass+0x114)
  int wallAngle;            // start angle slot for the wall currently being drawn
  double depth;             // radial distance applied to cos/sin samples
  double ySample;           // scratch coordinate sample (sin/cos lookup or cached y)
  
  depth = DAT_007880c8;
  numSides = *(int *)(param_1 + 0xfc);
  *(int *)(param_1 + 0x53c4) = 0;
  vertIdx = (int)(depth / ((double)numSides - *(double *)(param_1 + 0x138)));
  *(int *)(param_1 + 0x144) = vertIdx;
  if (*(int *)(param_1 + 0x53b0) == 1) {
    curAngle = *(int *)(param_1 + 0xec);
    parityFlag = (((*(int *)(param_1 + 0x28b8) / 0x2d) * 0x2d) / 0x2d) % 2;
    *(int *)(param_1 + 0x114) = parityFlag;
    if (parityFlag == 1) {
      *(int *)(param_1 + 0x124) = (vertIdx + curAngle) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = curAngle;
    }
    if (0 < numSides) {
      curAngle = 0;  // reused here as the 0-based output vertex index for this ring
      while( true ) {
        numSides = *(int *)(param_1 + 0x124);
        *(int *)(param_1 + 0x120) = numSides;
        cosTable = *(long *)param_2;
        sinTable = *(long *)(param_2 + 0x18);
        *(int *)(param_1 + 0x124) = (vertIdx + numSides) % 0x168;
        ((gameclass *)(param_1))->setpoint(curAngle,
                            *(double *)(cosTable + (long)numSides * 8) *
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                            *(double *)(sinTable + (long)numSides * 8),0.0,1);
        numSides = *(int *)(param_1 + 0xfc);
        if (numSides <= curAngle + 1) break;
        vertIdx = *(int *)(param_1 + 0x144);
        curAngle = curAngle + 1;
      }
      parityFlag = *(int *)(param_1 + 0x114);
      curAngle = *(int *)(param_1 + 0xec);
    }
    if (parityFlag == 1) {
      *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + curAngle) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = curAngle;
    }
    depth = DAT_00788148;
    if (0 < numSides) {
      vertIdx = 6;
      do {
        numSides = *(int *)(param_1 + 0x124);
        *(int *)(param_1 + 0x120) = numSides;
        ySample = *(double *)(*(long *)(param_2 + 0x18) + (long)numSides * 8);
        cosTable = *(long *)param_2;
        *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + numSides) % 0x168;
        curAngle = vertIdx + 1;
        ((gameclass *)(param_1))->setpoint(vertIdx,*(double *)(cosTable + (long)numSides * 8) * depth,
                            ySample * depth,0.0,1);
        numSides = *(int *)(param_1 + 0xfc);
        vertIdx = curAngle;
      } while (curAngle <= numSides + 5);
      parityFlag = *(int *)(param_1 + 0x114);
      curAngle = *(int *)(param_1 + 0xec);
    }
    if (parityFlag == 1) {
      *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + curAngle) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = curAngle;
    }
    if (0 < numSides) {
      vertIdx = 0xc;
      do {
        numSides = *(int *)(param_1 + 0x124);
        *(int *)(param_1 + 0x120) = numSides;
        depth = (double)((*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) -
                         *(int *)(param_1 + 0x100));
        cosTable = *(long *)param_2;
        sinTable = *(long *)(param_2 + 0x18);
        *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + numSides) % 0x168;
        curAngle = vertIdx + 1;
        ((gameclass *)(param_1))->setpoint(vertIdx,*(double *)(cosTable + (long)numSides * 8) * depth,
                            depth * *(double *)(sinTable + (long)numSides * 8),0.0,2);
        numSides = *(int *)(param_1 + 0xfc);
        vertIdx = curAngle;
      } while (curAngle <= numSides + 0xb);
      parityFlag = *(int *)(param_1 + 0x114);
      curAngle = *(int *)(param_1 + 0xec);
    }
    if (parityFlag == 1) {
      *(int *)(param_1 + 0x124) = (curAngle + *(int *)(param_1 + 0x144)) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = curAngle;
    }
    if (numSides < 1) goto LAB_0044e9f8;
    vertIdx = 0x12;
    do {
      numSides = *(int *)(param_1 + 0x124);
      *(int *)(param_1 + 0x120) = numSides;
      cosTable = *(long *)param_2;
      sinTable = *(long *)(param_2 + 0x18);
      *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + numSides) % 0x168;
      curAngle = vertIdx + 1;
      ((gameclass *)(param_1))->setpoint(vertIdx,
                          *(double *)(cosTable + (long)numSides * 8) *
                          (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                          (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                          *(double *)(sinTable + (long)numSides * 8),0.0,2);
      numSides = *(int *)(param_1 + 0xfc);
      vertIdx = curAngle;
    } while (curAngle <= numSides + 0x11);
    *(int *)(param_1 + 0x5418) = 0x18;
    if (numSides != 5) goto LAB_0044d9bc;
LAB_0044e894:
    ((gameclass *)(param_1))->setpoint(0x18,*(double *)(param_1 + 0x2948),*(double *)(param_1 + 0x32a8),0.0
                        ,8);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 1,*(double *)(param_1 + 0x2928),
                        *(double *)(param_1 + 0x3288),0.0,8);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 2,*(double *)(param_1 + 0x2958),
                        *(double *)(param_1 + 0x32b8),0.0,8);
    vertIdx = *(int *)(param_1 + 0x5418);
    depth = *(double *)(param_1 + 0x2978);
    ySample = *(double *)(param_1 + 0x32d8);
  }
  else {
    curAngle = *(int *)(param_1 + 0xec);
    *(int *)(param_1 + 0x124) = curAngle;
    if (0 < numSides) {
      parityFlag = 0;
      while( true ) {
        *(int *)(param_1 + 0x120) = curAngle;
        cosTable = *(long *)param_2;
        sinTable = *(long *)(param_2 + 0x18);
        *(int *)(param_1 + 0x124) = (vertIdx + curAngle) % 0x168;
        ((gameclass *)(param_1))->setpoint(parityFlag,
                            *(double *)(cosTable + (long)curAngle * 8) *
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                            *(double *)(sinTable + (long)curAngle * 8),0.0,1);
        numSides = *(int *)(param_1 + 0xfc);
        if (numSides <= parityFlag + 1) break;
        curAngle = *(int *)(param_1 + 0x124);
        vertIdx = *(int *)(param_1 + 0x144);
        parityFlag = parityFlag + 1;
      }
      curAngle = *(int *)(param_1 + 0xec);
      *(int *)(param_1 + 0x124) = curAngle;
      depth = DAT_00788148;
      if (0 < numSides) {
        vertIdx = 6;
        while( true ) {
          *(int *)(param_1 + 0x120) = curAngle;
          ySample = *(double *)(*(long *)(param_2 + 0x18) + (long)curAngle * 8);
          cosTable = *(long *)param_2;
          *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + curAngle) % 0x168;
          ((gameclass *)(param_1))->setpoint(vertIdx,*(double *)(cosTable + (long)curAngle * 8) * depth,
                              ySample * depth,0.0,1);
          numSides = *(int *)(param_1 + 0xfc);
          if (numSides + 5 < vertIdx + 1) break;
          curAngle = *(int *)(param_1 + 0x124);
          vertIdx = vertIdx + 1;
        }
        curAngle = *(int *)(param_1 + 0xec);
        *(int *)(param_1 + 0x124) = curAngle;
        if (0 < numSides) {
          vertIdx = 0xc;
          while( true ) {
            *(int *)(param_1 + 0x120) = curAngle;
            depth = (double)((*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) -
                             *(int *)(param_1 + 0x100));
            cosTable = *(long *)param_2;
            sinTable = *(long *)(param_2 + 0x18);
            *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + curAngle) % 0x168;
            ((gameclass *)(param_1))->setpoint(vertIdx,*(double *)(cosTable + (long)curAngle * 8) * depth,
                                depth * *(double *)(sinTable + (long)curAngle * 8),0.0,2);
            numSides = *(int *)(param_1 + 0xfc);
            if (numSides + 0xb < vertIdx + 1) break;
            curAngle = *(int *)(param_1 + 0x124);
            vertIdx = vertIdx + 1;
          }
          vertIdx = *(int *)(param_1 + 0xec);
          *(int *)(param_1 + 0x124) = vertIdx;
          if (0 < numSides) {
            curAngle = 0x12;
            while( true ) {
              *(int *)(param_1 + 0x120) = vertIdx;
              cosTable = *(long *)param_2;
              sinTable = *(long *)(param_2 + 0x18);
              *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + vertIdx) % 0x168;
              ((gameclass *)(param_1))->setpoint(curAngle,
                                  *(double *)(cosTable + (long)vertIdx * 8) *
                                  (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                                  (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                                  *(double *)(sinTable + (long)vertIdx * 8),0.0,2);
              numSides = *(int *)(param_1 + 0xfc);
              if (numSides + 0x11 < curAngle + 1) break;
              vertIdx = *(int *)(param_1 + 0x124);
              curAngle = curAngle + 1;
            }
            *(int *)(param_1 + 0x5418) = 0x18;
            if (numSides == 5) goto LAB_0044e894;
            goto LAB_0044d9bc;
          }
          goto LAB_0044e9f8;
        }
      }
    }
    *(int *)(param_1 + 0x124) = curAngle;
LAB_0044e9f8:
    *(int *)(param_1 + 0x5418) = 0x18;
LAB_0044d9bc:
    vertIdx = 0x18;
    if (numSides != 3) goto LAB_0044d9cb;
    *(int *)(param_1 + 0x53c4) = 4;
    ((gameclass *)(param_1))->setpoint(0x18,*(double *)(param_1 + 0x2938),*(double *)(param_1 + 0x3298),0.0
                        ,8);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 1,*(double *)(param_1 + 0x2928),
                        *(double *)(param_1 + 0x3288),0.0,8);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 2,*(double *)(param_1 + 0x2958),
                        *(double *)(param_1 + 0x32b8),0.0,8);
    vertIdx = *(int *)(param_1 + 0x5418);
    depth = *(double *)(param_1 + 0x2968);
    ySample = *(double *)(param_1 + 13000);
  }
  ((gameclass *)(param_1))->setpoint(vertIdx + 3,depth,ySample,0.0,8);
  vertIdx = *(int *)(param_1 + 0x5418) + 4;
  *(int *)(param_1 + 0x5418) = vertIdx;
LAB_0044d9cb:
  markerScale = DAT_00788150;
  curAngle = (*(int *)(param_1 + 0xec) + *(int *)(param_1 + 0x2884)) % 0x168;
  depth = (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) + 0xe);
  parityFlag = (int)(*(double *)(*(long *)param_2 + (long)curAngle * 8) * depth);
  numSides = (int)(depth * *(double *)(*(long *)(param_2 + 0x18) + (long)curAngle * 8));
  curAngle = (curAngle + 0x168 + *(int *)(param_1 + 0x288c) * -4) % 0x168;
  depth = *(double *)(*(long *)(param_2 + 0x18) + (long)curAngle * 8);
  ySample = *(double *)(*(long *)param_2 + (long)curAngle * 8);
  *(int *)(param_1 + 0x120) = curAngle;
  *(int *)(param_1 + 0x287c) = parityFlag;
  *(int *)(param_1 + 0x2880) = numSides;
  curAngle = (curAngle + 0x78) % 0x168;
  *(int *)(param_1 + 0x124) = curAngle;
  *(int *)(param_1 + 0x128) = (curAngle + 0x78) % 0x168;
  ((gameclass *)(param_1))->setpoint(vertIdx,(double)parityFlag + ySample * markerScale,depth * markerScale + (double)numSides,
                      0.0,5);
  ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 1,
                      (double)*(int *)(param_1 + 0x287c) +
                      *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8) * markerScale,
                      *(double *)(*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x124) * 8) *
                      markerScale + (double)*(int *)(param_1 + 0x2880),0.0,5);
  ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 2,
                      (double)*(int *)(param_1 + 0x287c) +
                      *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x128) * 8) * markerScale,
                      *(double *)(*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x128) * 8) *
                      markerScale + (double)*(int *)(param_1 + 0x2880),0.0,5);
  ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 3,
                      (double)*(int *)(param_1 + 0x287c) +
                      *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8) * markerScale,
                      *(double *)(*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x120) * 8) *
                      markerScale + (double)*(int *)(param_1 + 0x2880),DAT_00788158,7);
  ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 4,
                      (double)*(int *)(param_1 + 0x287c) +
                      *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8) * markerScale,
                      *(double *)(*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x124) * 8) *
                      markerScale + (double)*(int *)(param_1 + 0x2880),DAT_00788158,7);
  ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 5,
                      (double)*(int *)(param_1 + 0x287c) +
                      markerScale * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x128) * 8),
                      *(double *)(*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x128) * 8) *
                      markerScale + (double)*(int *)(param_1 + 0x2880),DAT_00788158,7);
  level = *(unsigned int *)(param_1 + 0xe4);
  *(int *)(param_1 + 0x541c) = 6;
  vertIdx = 6;
  if (0 < (int)level) {
    depth = (double)((int)level % 0xf + 10);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 6,
                        (double)*(int *)(param_1 + 0x287c) +
                        depth * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8)
                        ,*(double *)
                          (*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x120) * 8) * depth
                         + (double)*(int *)(param_1 + 0x2880),0.0,(level & 1) + 6);
    depth = (double)(*(int *)(param_1 + 0xe4) % 0xf + 10);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 7,
                        (double)*(int *)(param_1 + 0x287c) +
                        depth * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8)
                        ,*(double *)
                          (*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x124) * 8) * depth
                         + (double)*(int *)(param_1 + 0x2880),0.0,*(int *)(param_1 + 0xe4) % 2 + 6);
    depth = (double)(*(int *)(param_1 + 0xe4) % 0xf + 10);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 8,
                        (double)*(int *)(param_1 + 0x287c) +
                        depth * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x128) * 8)
                        ,*(double *)
                          (*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x128) * 8) * depth
                         + (double)*(int *)(param_1 + 0x2880),0.0,*(int *)(param_1 + 0xe4) % 2 + 6);
    depth = (double)(*(int *)(param_1 + 0xe4) % 0xf + 2);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 9,
                        (double)*(int *)(param_1 + 0x287c) +
                        depth * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8)
                        ,*(double *)
                          (*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x120) * 8) * depth
                         + (double)*(int *)(param_1 + 0x2880),0.0,*(int *)(param_1 + 0xe4) % 2 + 6);
    depth = (double)(*(int *)(param_1 + 0xe4) % 0xf + 2);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 10,
                        (double)*(int *)(param_1 + 0x287c) +
                        depth * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8)
                        ,*(double *)
                          (*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x124) * 8) * depth
                         + (double)*(int *)(param_1 + 0x2880),0.0,*(int *)(param_1 + 0xe4) % 2 + 6);
    depth = (double)(*(int *)(param_1 + 0xe4) % 0xf + 2);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 0xb,
                        (double)*(int *)(param_1 + 0x287c) +
                        depth * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x128) * 8)
                        ,*(double *)
                          (*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x128) * 8) * depth
                         + (double)*(int *)(param_1 + 0x2880),0.0,*(int *)(param_1 + 0xe4) % 2 + 6);
    *(int *)(param_1 + 0x541c) = 0xc;
    vertIdx = 0xc;
  }
  *(int *)(param_1 + 0x542c) = vertIdx + *(int *)(param_1 + 0x5418);
  *(int *)(param_1 + 0x114) =
       *(int *)(param_1 + 0x2884) / (0x168 / *(int *)(param_1 + 0xfc));
  vertIdx = *(int *)(param_1 + 0x2860);
  if (0 < vertIdx) {
    wallPtr = param_1 + 0x154;
    numSides = 0;  // reused here as the wall-array loop counter
    do {
      curAngle = *(int *)wallPtr;  // reused here as this wall's raw distance value
      if ((curAngle < *(int *)(param_1 + 0x538c)) && (wallPtr[0xc] != (char)0x0)) {
        wallAngle = *(int *)(param_1 + 0xec);
        parityFlag = *(int *)(param_1 + 0xfc);  // reused here as side count for the wallSide compare below
        *(int *)(param_1 + 0x124) = wallAngle;
        wallSide = *(int *)(wallPtr + -4);
        *(int *)(self + 0x2878) = wallSide;
        if (wallSide < parityFlag) {
          if (-1 < wallSide) {
            vertIdx = wallAngle;
            stepsLeft = wallSide;
            do {
              prevAngleSlot = vertIdx;
              stepsLeft = stepsLeft + -1;
              vertIdx = (*(int *)(param_1 + 0x144) + prevAngleSlot) % 0x168;
            } while (stepsLeft != -1);
            *(int *)(param_1 + 0x124) = vertIdx;
            *(int *)(param_1 + 0x120) = prevAngleSlot;
            *(int *)(self + 0x2878) = 0xffffffff;
          }
          if (wallSide == parityFlag + -1) {
            *(int *)(param_1 + 0x124) = wallAngle;
          }
          else {
            wallAngle = *(int *)(param_1 + 0x124);
          }
          vertIdx = 0;
          if (wallAngle + 1 != 0x168) {
            vertIdx = wallAngle + 1;
          }
          *(int *)(param_1 + 0x124) = vertIdx;
          if (wallSide == *(int *)(param_1 + 0x114)) {
            vertIdx = numSides * 4;
            parityFlag = wallSide % 2 + 6;  // reused here as the color/edge index for setpoint()
            depth = (double)(curAngle / 5 + *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc));
            ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x542c) + vertIdx,
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x120) * 8),0.0,parityFlag);
            depth = (double)(*(int *)wallPtr / 5 +
                             *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc));
            ((gameclass *)(param_1))->setpoint(vertIdx + 1 + *(int *)(param_1 + 0x542c),
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x124) * 8),0.0,parityFlag);
            depth = (double)(*(int *)(wallPtr + 4) / 5 +
                             *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                             *(int *)wallPtr / 5);
            ((gameclass *)(param_1))->setpoint(vertIdx + 2 + *(int *)(param_1 + 0x542c),
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x124) * 8),0.0,parityFlag);
            depth = (double)(*(int *)(wallPtr + 4) / 5 +
                             *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                             *(int *)wallPtr / 5);
            ((gameclass *)(param_1))->setpoint(vertIdx + 3 + *(int *)(param_1 + 0x542c),
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x120) * 8),0.0,parityFlag);
          }
          else {
            vertIdx = numSides * 4;
            parityFlag = wallSide % 2 + 2;  // reused here as the color/edge index for setpoint()
            depth = (double)(curAngle / 5 + *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc));
            ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x542c) + vertIdx,
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x120) * 8),0.0,parityFlag);
            depth = (double)(*(int *)wallPtr / 5 +
                             *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc));
            ((gameclass *)(param_1))->setpoint(vertIdx + 1 + *(int *)(param_1 + 0x542c),
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x124) * 8),0.0,parityFlag);
            depth = (double)(*(int *)(wallPtr + 4) / 5 +
                             *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                             *(int *)wallPtr / 5);
            ((gameclass *)(param_1))->setpoint(vertIdx + 2 + *(int *)(param_1 + 0x542c),
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x124) * 8),0.0,parityFlag);
            depth = (double)(*(int *)(wallPtr + 4) / 5 +
                             *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                             *(int *)wallPtr / 5);
            ((gameclass *)(param_1))->setpoint(vertIdx + 3 + *(int *)(param_1 + 0x542c),
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x120) * 8),0.0,parityFlag);
          }
          vertIdx = *(int *)(param_1 + 0x124);
          *(int *)(param_1 + 0x124) = vertIdx + -1;
          if (vertIdx + -1 == -1) {
            *(int *)(param_1 + 0x124) = 0x167;
          }
          vertIdx = *(int *)(param_1 + 0x2860);
        }
      }
      numSides = numSides + 1;
      wallPtr = wallPtr + 0x14;
    } while (numSides < vertIdx);
  }
  *(int *)(param_1 + 0x5424) = 0;
  *(int *)(param_1 + 0x5420) = vertIdx << 2;
  return;
}

void graphicsclass::compose3dframe(gameclass &param_1, helpclass &param_2) {
    graphicsclass_compose3dframe_impl((char *)(this), (char *)(&param_1), (char *)(&param_2));
}
// ===== end graphicsclass_compose3dframe.inl =====
// ===== graphicsclass_compose3dframe_ending.inl (merged in place) =====
#ifndef DAT_007880c8
#define DAT_007880c8 (360.0)
#endif
#ifndef DAT_00788148
#define DAT_00788148 (20000.0)
#endif


static void graphicsclass_compose3dframe_ending_impl(char *self, char *param_1, char *param_2)

{
  // Note: this is a straight decompile, so several locals below are reused as
  // scratch storage for more than one quantity across the function (the
  // compiler recycled the same register for unrelated values in different
  // spans). Names reflect each local's dominant role; comments flag the
  // spots where the meaning shifts. Mirrors graphicsclass_compose3dframe_impl
  // above but without the pointer-marker decoration and with an extra
  // near/far depth blend for each drawn wall.
  int sideCount;            // side count, used only for the wall-loop's wallSide compare
  int wallSide;             // side index a wall entry belongs to
  long cosTable;            // helpclass cos lookup table pointer
  long sinTable;            // helpclass sin lookup table pointer
  int curAngle;             // current rotation angle (gameclass+0xec)
  char *wallPtr;            // cursor into the wall/obstacle array
  int stepsLeft;            // countdown counter for the angle-chase loop
  int prevAngleSlot;        // angle slot one step behind the chase value
  int vertIdx;              // next output vertex slot index
  int parityFlag;           // even/odd side toggle (gameclass+0x114)
  int numSides;             // side count of the polygon tunnel (gameclass+0xfc)
  double depth;             // radial distance applied to cos/sin samples
  double ySample;           // scratch coordinate sample (sin/cos lookup or cached y)
  
  depth = DAT_007880c8;
  numSides = *(int *)(param_1 + 0xfc);
  *(int *)(param_1 + 0x53c4) = 0;
  vertIdx = (int)(depth / ((double)numSides - *(double *)(param_1 + 0x138)));
  *(int *)(param_1 + 0x144) = vertIdx;
  if (*(int *)(param_1 + 0x53b0) == 1) {
    curAngle = *(int *)(param_1 + 0xec);
    parityFlag = (((*(int *)(param_1 + 0x55b8) / 0x2ee) * 0x2ee) / 0x2ee) % 2;
    *(int *)(param_1 + 0x114) = parityFlag;
    if (parityFlag == 1) {
      *(int *)(param_1 + 0x124) = (vertIdx + curAngle) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = curAngle;
    }
    if (0 < numSides) {
      curAngle = 0;  // reused here as the 0-based output vertex index for this ring
      while( true ) {
        numSides = *(int *)(param_1 + 0x124);
        *(int *)(param_1 + 0x120) = numSides;
        cosTable = *(long *)param_2;
        sinTable = *(long *)(param_2 + 0x18);
        *(int *)(param_1 + 0x124) = (vertIdx + numSides) % 0x168;
        ((gameclass *)(param_1))->setpoint(curAngle,
                            *(double *)(cosTable + (long)numSides * 8) *
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                            *(double *)(sinTable + (long)numSides * 8),0.0,1);
        numSides = *(int *)(param_1 + 0xfc);
        if (numSides <= curAngle + 1) break;
        vertIdx = *(int *)(param_1 + 0x144);
        curAngle = curAngle + 1;
      }
      parityFlag = *(int *)(param_1 + 0x114);
      curAngle = *(int *)(param_1 + 0xec);
    }
    if (parityFlag == 1) {
      *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + curAngle) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = curAngle;
    }
    depth = DAT_00788148;
    if (0 < numSides) {
      vertIdx = 6;
      do {
        numSides = *(int *)(param_1 + 0x124);
        *(int *)(param_1 + 0x120) = numSides;
        ySample = *(double *)(*(long *)(param_2 + 0x18) + (long)numSides * 8);
        cosTable = *(long *)param_2;
        *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + numSides) % 0x168;
        curAngle = vertIdx + 1;
        ((gameclass *)(param_1))->setpoint(vertIdx,*(double *)(cosTable + (long)numSides * 8) * depth,
                            ySample * depth,0.0,1);
        numSides = *(int *)(param_1 + 0xfc);
        vertIdx = curAngle;
      } while (curAngle <= numSides + 5);
      parityFlag = *(int *)(param_1 + 0x114);
      curAngle = *(int *)(param_1 + 0xec);
    }
    if (parityFlag == 1) {
      *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + curAngle) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = curAngle;
    }
    if (0 < numSides) {
      vertIdx = 0xc;
      do {
        numSides = *(int *)(param_1 + 0x124);
        *(int *)(param_1 + 0x120) = numSides;
        depth = (double)((*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) -
                         *(int *)(param_1 + 0x100));
        cosTable = *(long *)param_2;
        sinTable = *(long *)(param_2 + 0x18);
        *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + numSides) % 0x168;
        curAngle = vertIdx + 1;
        ((gameclass *)(param_1))->setpoint(vertIdx,*(double *)(cosTable + (long)numSides * 8) * depth,
                            depth * *(double *)(sinTable + (long)numSides * 8),0.0,2);
        numSides = *(int *)(param_1 + 0xfc);
        vertIdx = curAngle;
      } while (curAngle <= numSides + 0xb);
      parityFlag = *(int *)(param_1 + 0x114);
      curAngle = *(int *)(param_1 + 0xec);
    }
    if (parityFlag == 1) {
      *(int *)(param_1 + 0x124) = (curAngle + *(int *)(param_1 + 0x144)) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = curAngle;
    }
    if (numSides < 1) goto LAB_0044f621;
    vertIdx = 0x12;
    do {
      numSides = *(int *)(param_1 + 0x124);
      *(int *)(param_1 + 0x120) = numSides;
      cosTable = *(long *)param_2;
      sinTable = *(long *)(param_2 + 0x18);
      *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + numSides) % 0x168;
      curAngle = vertIdx + 1;
      ((gameclass *)(param_1))->setpoint(vertIdx,
                          *(double *)(cosTable + (long)numSides * 8) *
                          (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                          (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                          *(double *)(sinTable + (long)numSides * 8),0.0,2);
      numSides = *(int *)(param_1 + 0xfc);
      vertIdx = curAngle;
    } while (curAngle <= numSides + 0x11);
    *(int *)(param_1 + 0x5418) = 0x18;
    if (numSides != 5) goto LAB_0044ede2;
LAB_0044f4b2:
    ((gameclass *)(param_1))->setpoint(0x18,*(double *)(param_1 + 0x2948),*(double *)(param_1 + 0x32a8),0.0
                        ,8);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 1,*(double *)(param_1 + 0x2928),
                        *(double *)(param_1 + 0x3288),0.0,8);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 2,*(double *)(param_1 + 0x2958),
                        *(double *)(param_1 + 0x32b8),0.0,8);
    vertIdx = *(int *)(param_1 + 0x5418);
    depth = *(double *)(param_1 + 0x2978);
    ySample = *(double *)(param_1 + 0x32d8);
  }
  else {
    curAngle = *(int *)(param_1 + 0xec);
    *(int *)(param_1 + 0x124) = curAngle;
    if (0 < numSides) {
      parityFlag = 0;
      while( true ) {
        *(int *)(param_1 + 0x120) = curAngle;
        cosTable = *(long *)param_2;
        sinTable = *(long *)(param_2 + 0x18);
        *(int *)(param_1 + 0x124) = (vertIdx + curAngle) % 0x168;
        ((gameclass *)(param_1))->setpoint(parityFlag,
                            *(double *)(cosTable + (long)curAngle * 8) *
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                            *(double *)(sinTable + (long)curAngle * 8),0.0,1);
        numSides = *(int *)(param_1 + 0xfc);
        if (numSides <= parityFlag + 1) break;
        curAngle = *(int *)(param_1 + 0x124);
        vertIdx = *(int *)(param_1 + 0x144);
        parityFlag = parityFlag + 1;
      }
      curAngle = *(int *)(param_1 + 0xec);
      *(int *)(param_1 + 0x124) = curAngle;
      depth = DAT_00788148;
      if (0 < numSides) {
        vertIdx = 6;
        while( true ) {
          *(int *)(param_1 + 0x120) = curAngle;
          ySample = *(double *)(*(long *)(param_2 + 0x18) + (long)curAngle * 8);
          cosTable = *(long *)param_2;
          *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + curAngle) % 0x168;
          ((gameclass *)(param_1))->setpoint(vertIdx,*(double *)(cosTable + (long)curAngle * 8) * depth,
                              ySample * depth,0.0,1);
          numSides = *(int *)(param_1 + 0xfc);
          if (numSides + 5 < vertIdx + 1) break;
          curAngle = *(int *)(param_1 + 0x124);
          vertIdx = vertIdx + 1;
        }
        curAngle = *(int *)(param_1 + 0xec);
        *(int *)(param_1 + 0x124) = curAngle;
        if (0 < numSides) {
          vertIdx = 0xc;
          while( true ) {
            *(int *)(param_1 + 0x120) = curAngle;
            depth = (double)((*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) -
                             *(int *)(param_1 + 0x100));
            cosTable = *(long *)param_2;
            sinTable = *(long *)(param_2 + 0x18);
            *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + curAngle) % 0x168;
            ((gameclass *)(param_1))->setpoint(vertIdx,*(double *)(cosTable + (long)curAngle * 8) * depth,
                                depth * *(double *)(sinTable + (long)curAngle * 8),0.0,2);
            numSides = *(int *)(param_1 + 0xfc);
            if (numSides + 0xb < vertIdx + 1) break;
            curAngle = *(int *)(param_1 + 0x124);
            vertIdx = vertIdx + 1;
          }
          vertIdx = *(int *)(param_1 + 0xec);
          *(int *)(param_1 + 0x124) = vertIdx;
          if (0 < numSides) {
            curAngle = 0x12;
            while( true ) {
              *(int *)(param_1 + 0x120) = vertIdx;
              cosTable = *(long *)param_2;
              sinTable = *(long *)(param_2 + 0x18);
              *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + vertIdx) % 0x168;
              ((gameclass *)(param_1))->setpoint(curAngle,
                                  *(double *)(cosTable + (long)vertIdx * 8) *
                                  (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                                  (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                                  *(double *)(sinTable + (long)vertIdx * 8),0.0,2);
              numSides = *(int *)(param_1 + 0xfc);
              if (numSides + 0x11 < curAngle + 1) break;
              vertIdx = *(int *)(param_1 + 0x124);
              curAngle = curAngle + 1;
            }
            *(int *)(param_1 + 0x5418) = 0x18;
            if (numSides == 5) goto LAB_0044f4b2;
            goto LAB_0044ede2;
          }
          goto LAB_0044f621;
        }
      }
    }
    *(int *)(param_1 + 0x124) = curAngle;
LAB_0044f621:
    *(int *)(param_1 + 0x5418) = 0x18;
LAB_0044ede2:
    vertIdx = 0x18;
    if (numSides != 3) goto LAB_0044edf0;
    *(int *)(param_1 + 0x53c4) = 4;
    ((gameclass *)(param_1))->setpoint(0x18,*(double *)(param_1 + 0x2938),*(double *)(param_1 + 0x3298),0.0
                        ,8);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 1,*(double *)(param_1 + 0x2928),
                        *(double *)(param_1 + 0x3288),0.0,8);
    ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x5418) + 2,*(double *)(param_1 + 0x2958),
                        *(double *)(param_1 + 0x32b8),0.0,8);
    vertIdx = *(int *)(param_1 + 0x5418);
    depth = *(double *)(param_1 + 0x2968);
    ySample = *(double *)(param_1 + 13000);
  }
  ((gameclass *)(param_1))->setpoint(vertIdx + 3,depth,ySample,0.0,8);
  numSides = *(int *)(param_1 + 0xfc);
  vertIdx = *(int *)(param_1 + 0x5418) + 4;
  *(int *)(param_1 + 0x5418) = vertIdx;
LAB_0044edf0:
  *(int *)(param_1 + 0x542c) = vertIdx;
  *(int *)(param_1 + 0x541c) = 0;
  *(int *)(param_1 + 0x114) = *(int *)(param_1 + 0x2884) / (0x168 / numSides);
  vertIdx = *(int *)(param_1 + 0x2860);
  if (0 < vertIdx) {
    wallPtr = param_1 + 0x154;
    numSides = 0;  // reused here as the wall-array loop counter
    do {
      curAngle = *(int *)wallPtr;  // reused here as this wall's raw distance value
      if ((curAngle < *(int *)(param_1 + 0x538c)) && (wallPtr[0xc] != (char)0x0)) {
        parityFlag = *(int *)(param_1 + 0xec);  // reused here as curAngle for this wall
        sideCount = *(int *)(param_1 + 0xfc);
        *(int *)(param_1 + 0x124) = parityFlag;
        wallSide = *(int *)(wallPtr + -4);
        *(int *)(self + 0x2878) = wallSide;
        if (wallSide < sideCount) {
          if (-1 < wallSide) {
            vertIdx = parityFlag;
            stepsLeft = wallSide;
            do {
              prevAngleSlot = vertIdx;
              stepsLeft = stepsLeft + -1;
              vertIdx = (*(int *)(param_1 + 0x144) + prevAngleSlot) % 0x168;
            } while (stepsLeft != -1);
            *(int *)(param_1 + 0x124) = vertIdx;
            *(int *)(param_1 + 0x120) = prevAngleSlot;
            *(int *)(self + 0x2878) = 0xffffffff;
          }
          if (wallSide == sideCount + -1) {
            *(int *)(param_1 + 0x124) = parityFlag;
          }
          parityFlag = curAngle >> 0x1f;  // reused here as sign bit for the near/far depth blend below
          curAngle = curAngle / 5 + parityFlag;
          vertIdx = curAngle - parityFlag;
          *(int *)(param_1 + 0x118) = vertIdx;
          if (vertIdx < 0x2bd) {
            curAngle = (parityFlag - curAngle) + 700;
            *(int *)(param_1 + 0x118) = curAngle;
            vertIdx = *(int *)(wallPtr + 4) / 5;
            *(int *)(param_1 + 0x11c) = vertIdx;
            if (curAngle < vertIdx) {
              *(int *)(param_1 + 0x11c) = curAngle;
              *(int *)(param_1 + 0x118) = 0;
            }
            else {
              *(int *)(param_1 + 0x118) = curAngle - vertIdx;
            }
          }
          else {
            *(int *)(param_1 + 0x118) = 0;
            *(int *)(param_1 + 0x11c) = 0;
          }
          vertIdx = 0;
          if (*(int *)(param_1 + 0x124) + 1 != 0x168) {
            vertIdx = *(int *)(param_1 + 0x124) + 1;
          }
          *(int *)(param_1 + 0x124) = vertIdx;
          if (wallSide == *(int *)(param_1 + 0x114)) {
            vertIdx = wallSide % 2 + 6;  // reused here as the color/edge index for setpoint()
          }
          else {
            vertIdx = wallSide % 2 + 2;  // reused here as the color/edge index for setpoint()
          }
          curAngle = numSides * 4;  // reused here as this wall's vertex-slot base index
          depth = (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                           *(int *)(param_1 + 0x118));
          ((gameclass *)(param_1))->setpoint(*(int *)(param_1 + 0x542c) + curAngle,
                              *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8) *
                              depth,depth * *(double *)
                                               (*(long *)(param_2 + 0x18) +
                                               (long)*(int *)(param_1 + 0x120) * 8),0.0,vertIdx);
          depth = (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                           *(int *)(param_1 + 0x118));
          ((gameclass *)(param_1))->setpoint(curAngle + 1 + *(int *)(param_1 + 0x542c),
                              *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8) *
                              depth,depth * *(double *)
                                               (*(long *)(param_2 + 0x18) +
                                               (long)*(int *)(param_1 + 0x124) * 8),0.0,vertIdx);
          depth = (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                            *(int *)(param_1 + 0x118) + *(int *)(param_1 + 0x11c));
          ((gameclass *)(param_1))->setpoint(curAngle + 2 + *(int *)(param_1 + 0x542c),
                              *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8) *
                              depth,depth * *(double *)
                                               (*(long *)(param_2 + 0x18) +
                                               (long)*(int *)(param_1 + 0x124) * 8),0.0,vertIdx);
          depth = (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                            *(int *)(param_1 + 0x118) + *(int *)(param_1 + 0x11c));
          ((gameclass *)(param_1))->setpoint(curAngle + 3 + *(int *)(param_1 + 0x542c),
                              *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8) *
                              depth,depth * *(double *)
                                               (*(long *)(param_2 + 0x18) +
                                               (long)*(int *)(param_1 + 0x120) * 8),0.0,vertIdx);
          vertIdx = *(int *)(param_1 + 0x124);
          *(int *)(param_1 + 0x124) = vertIdx + -1;
          if (vertIdx + -1 == -1) {
            *(int *)(param_1 + 0x124) = 0x167;
          }
          vertIdx = *(int *)(param_1 + 0x2860);
        }
      }
      numSides = numSides + 1;
      wallPtr = wallPtr + 0x14;
    } while (numSides < vertIdx);
  }
  *(int *)(param_1 + 0x5424) = 0;
  *(int *)(param_1 + 0x5420) = vertIdx << 2;
  return;
}

void graphicsclass::compose3dframe_ending(gameclass &param_1, helpclass &param_2) {
    graphicsclass_compose3dframe_ending_impl((char *)(this), (char *)(&param_1), (char *)(&param_2));
}
// ===== end graphicsclass_compose3dframe_ending.inl =====
// ===== graphicsclass_updategraphicsmode.inl (merged in place) =====
#ifndef DAT_00788190
#define DAT_00788190 (16.0)
#endif
#ifndef DAT_00788198
#define DAT_00788198 (0.81)
#endif
#ifndef DAT_007881a0
#define DAT_007881a0 (32.0)
#endif
#ifndef DAT_007881a8
#define DAT_007881a8 (48.0)
#endif
#ifndef DAT_007881b0
#define DAT_007881b0 (64.0)
#endif
#ifndef DAT_007881b8
#define DAT_007881b8 (72.0)
#endif

// Rebuild the font-size table for the current window mode, then reload the
// fonts and sync the cursor to fullscreen state. In fullscreen (game+0x14)
// the five sizes scale with the vertical stretch (sy), windowed they are the
// fixed 12/25/38/51/58.
void graphicsclass::updategraphicsmode(gameclass &game, bool toggle) {
    char fullscreen;
    double scale;
    double scaledSize;
    double size48;

    ((char*)this)[0x1245c] = (char)0x1;
    clearcache();
    if (game.fullscreen != (char)0x0) {
        if (toggle) {
            ofToggleFullscreen();
        }
        scale = DAT_00788198 * sy;
        scaledSize = DAT_007881a0 * scale;
        fontsizes[0] = (int)(DAT_00788190 * scale);
        size48 = DAT_007881a8 * scale;
        fontsizes[1] = (int)scaledSize;
        scaledSize = DAT_007881b0 * scale;
        scale = scale * DAT_007881b8;
        fontsizes[2] = (int)size48;
        fontsizes[3] = (int)scaledSize;
        fontsizes[4] = (int)scale;
    } else {
        if (toggle) {
            ofToggleFullscreen();
        }
        fontsizes[0] = 0xc;
        fontsizes[1] = 0x19;
        fontsizes[2] = 0x26;
        fontsizes[3] = 0x33;
        fontsizes[4] = 0x3a;
    }
    initfont();
    fullscreen = game.fullscreen;
    transformflag = fullscreen;
    if (fullscreen == (char)0x0) {
        ofShowCursor();
        return;
    }
    ofHideCursor();
    return;
}
// ===== end graphicsclass_updategraphicsmode.inl =====
// ===== graphicsclass_topleft.inl (merged in place) =====
// HUD text-position setters. Each positions cached-text element `idx` of the
// texts member array. When the 3D/screen-transform flag (+0x40) is set the
// coordinate is mapped through the scale/offset transform (sx,sy / ox,oy);
// otherwise it is used raw. ofTexture::draw is virtual and the calls go
// through the array element (GCC 4.7 keeps the vtable dispatch).

void graphicsclass::updatetopleft(int idx, int a) {
    if (transformflag != 0) {
        texts[idx].draw((float)((double)(a + 15) * sx + ox), (float)(6.0 * sy + oy));
    } else {
        texts[idx].draw((float)(a + 15), 6.0f);
    }
}

void graphicsclass::updatebigtopleft(int idx, int a) {
    if (transformflag != 0) {
        texts[idx].draw((float)(15.0 * sx + ox), (float)((double)(a + 4) * sy + oy));
    } else {
        texts[idx].draw(15.0f, (float)(a + 4));
    }
}

void graphicsclass::updatetopright(int idx, int a) {
    if (transformflag != 0) {
        texts[idx].draw((float)((double)((gfield_0 - gfield_b0) - a) * sx -
                       (double)texts[idx].getWidth() + ox),
               (float)(6.0 * sy + oy));
    } else {
        texts[idx].draw((float)((gfield_0 - gfield_b0) - a) - texts[idx].getWidth(),
               6.0f);
    }
}
// ===== end graphicsclass_topleft.inl =====
// ===== graphicsclass_clearcache.inl (merged in place) =====
// Release every cached-text texture: the three ofTexture member arrays
// holding small text (27 of the 30 slots), digit/glyph (60), and big-text
// (10) strips.
void graphicsclass::clearcache() {
    for (int i = 0; i < 27; i++)
        texts[i].clear();
    for (int i = 0; i < 60; i++)
        glyphs[i].clear();
    for (int i = 0; i < 10; i++)
        bigtexts[i].clear();
}
// ===== end graphicsclass_clearcache.inl =====
// ===== graphicsclass_clearbuffers.inl (merged in place) =====
// Zero every live record in the two draw buffers, then reset the counters:
// for each used slot, the 6-int vertex-attribute record at vindex[i] and the
// 3-double position record at index_map[i]. Each element index is widened
// separately: the 32-bit add is done unsigned then sign-extended
// ((long)(int)((unsigned)base + k)), which cannot fold to (long)base + k, so
// the per-element movslq of the original survives -fno-strict-overflow. The
// loop-end pointers use unsigned-int pointer offsets (zero-extension).
void graphicsclass::clearbuffers() {
    int n;

    n = vcount;
    for (int i = 0; i < n; i++) {
        int j = vindex[i];
        vdata[j] = 0;
        vdata[(int)((unsigned int)j + 1)] = 0;
        vdata[(int)((unsigned int)j + 2)] = 0;
        vdata[(int)((unsigned int)j + 3)] = 0;
        vdata[(int)((unsigned int)j + 4)] = 0;
        vdata[(int)((unsigned int)j + 5)] = 0;
    }
    n = index_count;
    vcount = 0;
    for (int i = 0; i < n; i++) {
        int j = index_map[i];
        verts[j] = 0;
        verts[(int)((unsigned int)j + 1)] = 0;
        verts[(int)((unsigned int)j + 2)] = 0;
    }
    index_count = 0;
}
// ===== end graphicsclass_clearbuffers.inl =====
// ===== graphicsclass_text.inl (merged in place) =====
// HUD text measurement. Fonts are five ofTrueTypeFont sizes in the fonts[5]
// array; `size` (1..5) selects one, anything else uses the first. In 3D/screen
// mode (transformflag) widths are divided back by sx so the caller works in
// unscaled game coordinates.
static ofTrueTypeFont *gfx_font(graphicsclass *self, int size) {
    int i = (size >= 1 && size <= 5) ? size - 1 : 0;
    return &self->fonts[i];
}

int graphicsclass::len(std::string txt, int size) {
    float w = gfx_font(this, size)->stringWidth(txt);
    if (transformflag == 0)
        return (int)w;
    return (int)((double)w / sx);
}

int graphicsclass::len_texture(std::string txt, int size) {
    return (int)gfx_font(this, size)->stringWidth(txt);
}

int graphicsclass::hig(std::string txt, int size) {
    return (int)gfx_font(this, size)->stringHeight(txt);
}

// Load the five HUD font sizes (a single TTF re-loaded at the pixel sizes that
// updategraphicsmode stored in fontsizes[]), then give them all a fixed space.
void graphicsclass::initfont() {
    ofLog(OF_LOG_NOTICE, "loadFont");
    for (int i = 0; i < 5; i++) {
        fonts[i].loadFont(ofToDataPath("data/bumpitup.ttf", false), fontsizes[i], true, false, false, 0.3f, 0);
    }
    ofLog(OF_LOG_NOTICE, "loadFont - done");
    for (int i = 0; i < 5; i++)
        fonts[i].setSpaceSize(0.4f);
    // Orig also tightens the glyph advance to 0.99 (letterSpacing); without
    // this HUD widths come out ~2px wide, perturbing gameclass len() reads.
    for (int i = 0; i < 5; i++)
        fonts[i].setLetterSpacing(0.99f);
}

static int clamp255(int v) { return v < 0 ? 0 : (v > 255 ? 255 : v); }

// map a game-space (x,y) to screen space when the 3D/screen transform is active
static void gfx_project(graphicsclass *self, int &x, int &y) {
    if (self->transformflag != 0) {
        x = (int)((double)(int)((double)x * self->sx) + self->ox);
        y = (int)((double)(int)((double)y * self->sy) + self->oy);
    }
}

// draw HUD text with font size 1, optionally centered on the layout origin.
void graphicsclass::print(int x, int y, std::string txt, int r, int g, int b, bool centered) {
    ofSetColor(clamp255(r), clamp255(g), clamp255(b));
    if (centered)
        x += gfield_8 - len(txt, 1) / 2;
    y += 4;
    gfx_project(this, x, y);
    int baseline = hig("X", 1);
    gfx_font(this, 1)->drawString(txt, (float)x, (float)(y + baseline));
}

// draw HUD text at a selectable font size (2..5); like print but the baseline is
// the actual text height. Size 2 uses a slightly larger vertical offset in 3D.
void graphicsclass::bigprint(int x, int y, std::string txt, int r, int g, int b,
                             bool centered, int size) {
    ofSetColor(clamp255(r), clamp255(g), clamp255(b));
    if (size < 2 || size > 5)
        return;
    if (centered)
        x += gfield_8 - len(txt, size) / 2;
    if (size == 2 && transformflag != 0) {
        x = (int)((double)(int)((double)x * sx) + ox);
        y = (int)((double)(int)((double)(y + 5) * sy) + oy);
    } else {
        y += 4;
        gfx_project(this, x, y);
    }
    int baseline = hig(txt, size);
    gfx_font(this, size)->drawString(txt, (float)x, (float)(y + baseline));
}

// Lay out the on-screen timer/score using pre-rendered digit textures (bigtexts,
// stride 0x50). Split the value into digits, compute the right-aligned origin,
// then position each digit texture (projected in 3D mode).
void graphicsclass::updatetimer(int value) {
    timerstr = ofToString(value);
    int n = (int)timerstr.length();
    timer_ndigits = n;

    int *digit = digit_a;
    if (n == 1) {
        digit[0] = value;
    } else {
        digit[0] = value % 10;
        digit[1] = (value / 10) % 10;
        for (int k = 0; k < n - 2; k++)                 // hundreds and up
            digit[2 + k] = (value / powers[2 + k]) % 10;
    }

    int width  = gfield_0;
    int margin = gfield_b8;
    float origin = (float)((width - margin - len(timerstr, 2)) - 4);
    *(float *)((char *)this + 0x14838) = origin;        // scratch @hud[2].x

    n = timer_ndigits;
    for (int i = 0; i < n; i++) {
        int di = (n - 1) - i;                            // draw most-significant first
        int spacing = gfield_c0;
        float x = (float)((spacing + 1) * i) + origin;
        ofTexture *t = &bigtexts[digit[di]];
        if (transformflag == 0) {
            t->draw(x, 6.0f);
        } else {
            t->draw((float)((double)x * sx + ox), (float)(6.0 * sy + oy));
        }
    }
}

// Store one HUD string (gametext) and pre-render it into its cached texture
// (texts) by drawing it and grabbing the screen region. Runs once, gated by the
// flag14844 one-shot.
void graphicsclass::setgametext(int idx, std::string txt) {
    if (flag14844 != 0)
        return;
    gametext[idx] = txt;
    ofTexture *tex = &texts[idx];
    if (transformflag == 0) {
        print(0xf, 2, txt, 0xff, 0xff, 0xff, false);
        int h = hig(txt, 1);
        int w = len_texture(txt, 1);
        tex->loadScreenData(0xf, 6, w + 2, h + 2);
    } else {
        print(0, -4, txt, 0xff, 0xff, 0xff, false);
        int h = hig(txt, 1);
        int w = len_texture(txt, 1);
        int ox_ = (int)ox;
        int oy_ = (int)oy;
        tex->loadScreenData(ox_, oy_, w + 2, h + 2);
    }
    flag14844 = 1;
}

// right-aligned variants: shift left by the text width, then print/bigprint.
void graphicsclass::rprint(int x, int y, std::string txt, int r, int g, int b) {
    x -= len(txt, 1);
    print(x, y, txt, r, g, b, false);
}

void graphicsclass::rbigprint(int x, int y, std::string txt, int r, int g, int b,
                              bool centered, int size) {
    x -= len(txt, size);
    bigprint(x, y, txt, r, g, b, centered, size);
}
// ===== end graphicsclass_text.inl =====
// ===== graphicsclass_ctordtor.inl (merged in place) =====
// graphicsclass construction/destruction. The nontrivial members (timer
// string, 5 fonts, the tri/hud staging vectors, three texture arrays, 100
// gametext strings, rect) are real members of graphicsclass (see
// graphicsclass.h), so the compiler emits their construction (in declaration
// order, with EH cleanup landing pads — the texture arrays are cleaned up
// through the virtual dtor) and destruction (reverse order) implicitly,
// exactly like the original; the ofVec3f default ctors of tri/hud are the 9
// zero stores at 0x12438/0x14820. The batch renderer is heap allocated in
// the body and never freed — the original leaks it.

graphicsclass::graphicsclass() {
    vcount = 0;                                                    // 0x87e8
    index_count = 0;                                               // 0x87ec
    for (int i = 0; i < 10; i++) {                                 // digit layout arrays
        digit_a[i] = 0;
        digit_b[i] = -1;
    }
    timer_val = -1;                                                // 0x2148
    this->changepal_flag = 0;
    (*(int *)((char*)this + 0x29f4)) = 0;
    this->changepal_val = 0;
    ((char*)this)[0x29fc] = 0;
    this->fully_detached = 0;
    (*(long *)((char*)this + 0x2a10)) = 0x3fdeaee8744b05f0LL; // default aspect (~0.4823)
    batch = new ofxShapeBatchRenderer(SBR_TRIANGLE, 1000, 1);
    hudint0 = -1;
    hudint1 = -1;
    hudint2 = -1;
    flag14845 = 0;
}

graphicsclass::~graphicsclass() {
}
// ===== end graphicsclass_ctordtor.inl =====
// ===== graphicsclass_initgfx.inl (merged in place) =====
#ifndef DAT_007880b8
#define DAT_007880b8 (5.0)
#endif
#ifndef DAT_00788130
#define DAT_00788130 (0.5)
#endif
#ifndef DAT_00788190
#define DAT_00788190 (16.0)
#endif
#ifndef DAT_00788198
#define DAT_00788198 (0.81)
#endif
#ifndef DAT_007881a0
#define DAT_007881a0 (32.0)
#endif
#ifndef DAT_007881a8
#define DAT_007881a8 (48.0)
#endif
#ifndef DAT_007881b0
#define DAT_007881b0 (64.0)
#endif
#ifndef DAT_007881b8
#define DAT_007881b8 (72.0)
#endif
#ifndef DAT_007881c0
#define DAT_007881c0 (30.0)
#endif
#ifndef DAT_007881c8
#define DAT_007881c8 (80.0)
#endif
#ifndef DAT_007881d0
#define DAT_007881d0 (75.0)
#endif
#ifndef DAT_007881d8
#define DAT_007881d8 (200.0)
#endif
#ifndef DAT_007881e0
#define DAT_007881e0 (150.0)
#endif
#ifndef DAT_007881e8
#define DAT_007881e8 (50.0)
#endif
#ifndef DAT_007881f0
#define DAT_007881f0 (25.0)
#endif
#ifndef DAT_007881f8
#define DAT_007881f8 (180.0)
#endif
#ifndef DAT_00788200
#define DAT_00788200 (400.0)
#endif
#ifndef DAT_00788208
#define DAT_00788208 (129.0)
#endif
#ifndef DAT_00788210
#define DAT_00788210 (234.0)
#endif
#ifndef DAT_00788218
#define DAT_00788218 (334.0)
#endif
#ifndef DAT_00788220
#define DAT_00788220 (101.0)
#endif
#ifndef DAT_00788228
#define DAT_00788228 (211.0)
#endif
#ifndef DAT_00788230
#define DAT_00788230 (311.0)
#endif
#ifndef DAT_00788238
#define DAT_00788238 (133.0)
#endif
#ifndef DAT_00788240
#define DAT_00788240 (55.0)
#endif
#ifndef DAT_00788248
#define DAT_00788248 (18.0)
#endif
#ifndef DAT_00788250
#define DAT_00788250 (35.0)
#endif
#ifndef DAT_00788258
#define DAT_00788258 (351.0)
#endif
#ifndef DAT_00788260
#define DAT_00788260 (374.0)
#endif
#ifndef DAT_00788268
#define DAT_00788268 (270.0)
#endif
#ifndef DAT_00788270
#define DAT_00788270 (45.0)
#endif
#ifndef DAT_00788278
#define DAT_00788278 (320.0)
#endif
#ifndef DAT_00788280
#define DAT_00788280 (162.0)
#endif
#ifndef DAT_00788288
#define DAT_00788288 (300.0)
#endif
#ifndef DAT_00788290
#define DAT_00788290 (252.0)
#endif
#ifndef DAT_00788298
#define DAT_00788298 (242.0)
#endif
#ifndef DAT_007882a0
#define DAT_007882a0 (195.0)
#endif
#ifndef DAT_007882a8
#define DAT_007882a8 (124.0)
#endif
#ifndef DAT_007882b0
#define DAT_007882b0 (210.0)
#endif
#ifndef DAT_007882b8
#define DAT_007882b8 (130.0)
#endif
#ifndef DAT_007882c0
#define DAT_007882c0 (22.0)
#endif
#ifndef DAT_007882c8
#define DAT_007882c8 (70.0)
#endif
#ifndef DAT_007882d0
#define DAT_007882d0 (3.0)
#endif
#ifndef DAT_007882d8
#define DAT_007882d8 (20.0)
#endif
#ifndef DAT_007882e0
#define DAT_007882e0 (140.0)
#endif
#ifndef DAT_007882e8
#define DAT_007882e8 (220.0)
#endif
#ifndef DAT_007882f0
#define DAT_007882f0 (250.0)
#endif
#ifndef DAT_007882f8
#define DAT_007882f8 (230.0)
#endif
#ifndef DAT_00788300
#define DAT_00788300 (110.0)
#endif
#ifndef DAT_00788308
#define DAT_00788308 (60.0)
#endif
#ifndef DAT_00788310
#define DAT_00788310 (128.0)
#endif
#ifndef DAT_00788318
#define DAT_00788318 (768.0)
#endif
#ifndef DAT_00788320
#define DAT_00788320 (480.0)
#endif
#ifndef DAT_00788328
#define DAT_00788328 (90.0)
#endif


/* graphicsclass::initgfx(deviceclass&) */

void graphicsclass::initgfx(deviceclass &param_1_ref)

{
  char *self = (char *)this;
  char *param_1 = (char *)&param_1_ref;
  int devicemode;     // deviceclass::devicemode (0xa0), stashed but unused for branching
  bool square;        // true when the custom (mode==6) resolution is square (w==h)
  double dVar3;
  long i;             // loop index, reused across the fill loops below
  char *p;            // walks byte offset i*4 across the 9 parallel palette arrays
  int mode;           // deviceclass::deviceparam (0xa4): selects a resolution profile
  int sharedval;      // scale-derived pixel value reused at a few UI offsets (mode==6)
  int tmp;            // short-lived scratch int for pixel casts (mode==6 tail section)
  double scale;       // mode==6: reference-height-normalized scale factor
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double half;        // mode==6: stable 0.5 constant (DAT_00788130) reused throughout
  double dVar18;
  double dVar19;
  double dVar20;

  devicemode = *(int *)(param_1 + 0xa0);
  mode = *(int *)(param_1 + 0xa4);
  *(int *)(self + 0x44) = 0;
  *(int *)(self + 0x48) = 0;
  *(int *)(self + 0x4c) = 0;
  *(int *)(self + 0x50) = 0;
  *(int *)(self + 0x2a00) = devicemode;
  *(int *)(self + 0x2a04) = mode;
  i = 0;
  *(int *)(self + 0x54) = 0;
  do {
    *(int *)(self + i + 0x6c) = 0;
    i = i + 4;
  } while (i != 400);
  i = 0;
  do {
    *(int *)(self + i * 4 + 0x1fc) = (int)i;
    i = i + 1;
  } while (i != 1000);
  i = 0;
  do {
    *(int *)(self + i * 4 + 0x119c) = (int)i;
    dVar16 = DAT_00788320;
    i = i + 1;
  } while (i != 1000);
  if (mode == 0) {
    *(int *)self = 0x300;
    *(int *)(self + 4) = 0x1e0;
    *(int *)(self + 8) = 0x180;
    *(int *)(self + 0xc) = 0xf0;
    *(int *)(self + 0x10) = 0x300;
    *(int *)(self + 0x14) = 0x1e0;
    *(int *)(self + 0x44) = 0xc;
    *(int *)(self + 0x48) = 0x19;
    *(int *)(self + 0x4c) = 0x26;
    *(int *)(self + 0x50) = 0x33;
    *(int *)(self + 0x54) = 0x3a;
    *(int *)(self + 0x6c) = 0x1e;
    *(int *)(self + 0x70) = 0x50;
    *(int *)(self + 0x74) = 0x4b;
    *(int *)(self + 0x78) = 200;
    *(int *)(self + 0x7c) = 0x96;
    *(int *)(self + 0x80) = 0x32;
    *(int *)(self + 0x84) = 0x19;
    *(int *)(self + 0x88) = 0xb4;
    *(int *)(self + 0x8c) = 200;
    *(int *)(self + 0x90) = 400;
    *(int *)(self + 0x94) = 1;
    *(int *)(self + 0x98) = 0x81;
    *(int *)(self + 0x9c) = 0xea;
    *(int *)(self + 0xa0) = 0x14e;
    *(int *)(self + 0xa4) = 0x65;
    *(int *)(self + 0xa8) = 0xd3;
    *(int *)(self + 0xac) = 0x137;
    *(int *)(self + 0xb0) = 0x85;
    *(int *)(self + 0xb4) = 0x32;
    *(int *)(self + 0xb8) = 0x37;
    *(int *)(self + 0xbc) = 0x12;
    *(int *)(self + 0xc0) = 0x23;
    *(int *)(self + 0xc4) = 0x15f;
    *(int *)(self + 200) = 0x176;
    *(int *)(self + 0xcc) = 0x48;
    *(int *)(self + 0xd0) = 0xb4;
    *(int *)(self + 0xd4) = 0x10e;
    *(int *)(self + 0xd8) = 0x2d;
    *(int *)(self + 0xdc) = 0x140;
    *(int *)(self + 0xe0) = 0xa2;
    *(int *)(self + 0xe4) = 300;
    *(int *)(self + 0xe8) = 0xfc;
    *(int *)(self + 0xec) = 0xf2;
    *(int *)(self + 0xf0) = 0xc3;
    *(int *)(self + 0xf4) = 0x19;
    *(int *)(self + 0xf8) = 0;
    *(int *)(self + 0xfc) = 0;
    *(int *)(self + 0x100) = 5;
    *(int *)(self + 0x104) = 0;
    *(int *)(self + 0x108) = 0x7c;
    *(int *)(self + 0x10c) = 0xd2;
    *(int *)(self + 0x110) = 0x140;
    *(int *)(self + 0x114) = 0x82;
    *(int *)(self + 0x118) = 0;
    *(int *)(self + 0x11c) = 0;
    *(int *)(self + 0x120) = 0;
    *(int *)(self + 0x124) = 5;
    *(int *)(self + 0x128) = 2;
    *(int *)(self + 300) = 2;
    *(int *)(self + 0x130) = 0x16;
    *(int *)(self + 0x134) = 1;
    *(int *)(self + 0x138) = 0x46;
    *(int *)(self + 0x13c) = 3;
    *(int *)(self + 0x140) = 0;
    *(int *)(self + 0x144) = 10;
    *(int *)(self + 0x148) = 0xb4;
    *(int *)(self + 0x14c) = 0xdc;
    *(int *)(self + 0x150) = 0xfa;
    *(int *)(self + 0x154) = 0x32;
    *(int *)(self + 0x158) = 0x8c;
    *(int *)(self + 0x15c) = 0xe6;
    *(int *)(self + 0x160) = 0x12;
    *(int *)(self + 0x164) = 0x2d;
    *(int *)(self + 0x168) = 0x14;
    *(int *)(self + 0x16c) = 0x6e;
    *(int *)(self + 0x170) = 0x3c;
    *(int *)(self + 0x174) = 0x23;
    *(int *)(self + 0x178) = 0x14;
    *(int *)(self + 0x17c) = 0;
    *(int *)(self + 0x180) = 0x80;
  }
  else if (mode == 1) {
    *(int *)self = 0x1e0;
    *(int *)(self + 4) = 0x140;
    *(int *)(self + 8) = 0xf0;
    *(int *)(self + 0xc) = 0xa0;
    *(int *)(self + 0x10) = 0x1e0;
    *(int *)(self + 0x14) = 0x140;
    *(int *)(self + 0x44) = 0xb;
    *(int *)(self + 0x48) = 0x14;
    *(int *)(self + 0x4c) = 0x20;
    *(int *)(self + 0x50) = 0x20;
    *(int *)(self + 0x54) = 0x2c;
    *(int *)(self + 0x6c) = 0x13;
    *(int *)(self + 0x70) = 0x32;
    *(int *)(self + 0x74) = 0x2f;
    *(int *)(self + 0x78) = 0x82;
    *(int *)(self + 0x7c) = 100;
    *(int *)(self + 0x80) = 0x20;
    *(int *)(self + 0x84) = 0x10;
    *(int *)(self + 0x88) = 0x70;
    *(int *)(self + 0x8c) = 0x7d;
    *(int *)(self + 0x90) = 0x104;
    *(int *)(self + 0x94) = 1;
    *(int *)(self + 0x98) = 0x4e;
    *(int *)(self + 0x9c) = 0x92;
    *(int *)(self + 0xa0) = 0xda;
    *(int *)(self + 0xa4) = 0x3c;
    *(int *)(self + 0xa8) = 0x83;
    *(int *)(self + 0xac) = 0xcc;
    *(int *)(self + 0xb0) = 0x53;
    *(int *)(self + 0xb4) = 0x22;
    *(int *)(self + 0xb8) = 0x22;
    *(int *)(self + 0xbc) = 10;
    *(int *)(self + 0xc0) = 0x16;
    *(int *)(self + 0xc4) = 0xf9;
    *(int *)(self + 200) = 0x108;
    *(int *)(self + 0xcc) = 0x30;
    *(int *)(self + 0xd0) = 0x70;
    *(int *)(self + 0xd4) = 0xa9;
    *(int *)(self + 0xd8) = 0x1b;
    *(int *)(self + 0xdc) = 0xcd;
    *(int *)(self + 0xe0) = 0x6c;
    *(int *)(self + 0xe4) = 200;
    *(int *)(self + 0xe8) = 0xa8;
    *(int *)(self + 0xec) = 0xa1;
    *(int *)(self + 0xf0) = 0x82;
    *(int *)(self + 0xf4) = 0x10;
    *(int *)(self + 0xf8) = 0xffffff88;
    *(int *)(self + 0xfc) = 0xffffff88;
    *(int *)(self + 0x100) = 1;
    *(int *)(self + 0x104) = 0xfffffff1;
    *(int *)(self + 0x108) = 0x57;
    *(int *)(self + 0x10c) = 0x8c;
    *(int *)(self + 0x110) = 0xd4;
    *(int *)(self + 0x114) = 0x5a;
    *(int *)(self + 0x118) = 3;
    *(int *)(self + 0x11c) = 0x50;
    *(int *)(self + 0x120) = 0x17;
    *(int *)(self + 0x124) = 3;
    *(int *)(self + 0x128) = 2;
    *(int *)(self + 300) = 2;
    *(int *)(self + 0x130) = 0x16;
    *(int *)(self + 0x134) = 1;
    *(int *)(self + 0x138) = 0x46;
    *(int *)(self + 0x13c) = 3;
    *(int *)(self + 0x140) = 0;
    *(int *)(self + 0x144) = 0;
    *(int *)(self + 0x148) = 0x78;
    *(int *)(self + 0x14c) = 0x8c;
    *(int *)(self + 0x150) = 0x9b;
    *(int *)(self + 0x154) = 0x2d;
    *(int *)(self + 0x158) = 100;
    *(int *)(self + 0x15c) = 0x9b;
    *(int *)(self + 0x160) = 9;
    *(int *)(self + 0x164) = 0x19;
    *(int *)(self + 0x168) = 10;
    *(int *)(self + 0x16c) = 0x40;
    *(int *)(self + 0x170) = 0x28;
    *(int *)(self + 0x174) = 0x18;
    *(int *)(self + 0x178) = 0x14;
    *(int *)(self + 0x17c) = 5;
    *(int *)(self + 0x180) = 0x40;
  }
  else if (mode == 2) {
    *(int *)self = 0x3c0;
    *(int *)(self + 4) = 0x280;
    *(int *)(self + 8) = 0x1e0;
    *(int *)(self + 0xc) = 0x140;
    *(int *)(self + 0x10) = 0x3c0;
    *(int *)(self + 0x14) = 0x280;
    *(int *)(self + 0x44) = 0x16;
    *(int *)(self + 0x48) = 0x28;
    *(int *)(self + 0x4c) = 0x40;
    *(int *)(self + 0x50) = 0x40;
    *(int *)(self + 0x54) = 0x58;
    *(int *)(self + 0x6c) = 0x26;
    *(int *)(self + 0x70) = 100;
    *(int *)(self + 0x74) = 0x5f;
    *(int *)(self + 0x78) = 0xfa;
    *(int *)(self + 0x7c) = 0xdc;
    *(int *)(self + 0x80) = 0x41;
    *(int *)(self + 0x84) = 0x21;
    *(int *)(self + 0x88) = 0xe1;
    *(int *)(self + 0x8c) = 0xfa;
    *(int *)(self + 0x90) = 0x208;
    *(int *)(self + 0x94) = 2;
    *(int *)(self + 0x98) = 0x9c;
    *(int *)(self + 0x9c) = 0x124;
    *(int *)(self + 0xa0) = 0x1a1;
    *(int *)(self + 0xa4) = 0x79;
    *(int *)(self + 0xa8) = 0x107;
    *(int *)(self + 0xac) = 0x184;
    *(int *)(self + 0xb0) = 0xa6;
    *(int *)(self + 0xb4) = 0x3a;
    *(int *)(self + 0xb8) = 0x44;
    *(int *)(self + 0xbc) = 0x14;
    *(int *)(self + 0xc0) = 0x2c;
    *(int *)(self + 0xc4) = 0x1b7;
    *(int *)(self + 200) = 0x1d4;
    *(int *)(self + 0xcc) = 0x60;
    *(int *)(self + 0xd0) = 0xe1;
    *(int *)(self + 0xd4) = 0x152;
    *(int *)(self + 0xd8) = 0x36;
    *(int *)(self + 0xdc) = 0x19a;
    *(int *)(self + 0xe0) = 0xd8;
    *(int *)(self + 0xe4) = 400;
    *(int *)(self + 0xe8) = 0x150;
    *(int *)(self + 0xec) = 0x142;
    *(int *)(self + 0xf0) = 0x104;
    *(int *)(self + 0xf4) = 0x20;
    *(int *)(self + 0xf8) = 0x50;
    *(int *)(self + 0xfc) = 0x1e;
    *(int *)(self + 0x100) = 3;
    *(int *)(self + 0x104) = 0x28;
    *(int *)(self + 0x108) = 0xae;
    *(int *)(self + 0x10c) = 0x118;
    *(int *)(self + 0x110) = 0x1a9;
    *(int *)(self + 0x114) = 0x8c;
    *(int *)(self + 0x118) = 0;
    *(int *)(self + 0x11c) = 0;
    *(int *)(self + 0x120) = 0;
    *(int *)(self + 0x124) = 5;
    *(int *)(self + 0x128) = 2;
    *(int *)(self + 300) = 2;
    *(int *)(self + 0x130) = 0x16;
    *(int *)(self + 0x134) = 1;
    *(int *)(self + 0x138) = 0x46;
    *(int *)(self + 0x13c) = 3;
    *(int *)(self + 0x140) = 0;
    *(int *)(self + 0x144) = 0;
    *(int *)(self + 0x148) = 0xf0;
    *(int *)(self + 0x14c) = 0x118;
    *(int *)(self + 0x150) = 0x136;
    *(int *)(self + 0x154) = 0x5a;
    *(int *)(self + 0x158) = 0xeb;
    *(int *)(self + 0x15c) = 0x168;
    *(int *)(self + 0x160) = 0x12;
    *(int *)(self + 0x164) = 0x32;
    *(int *)(self + 0x168) = 0x14;
    *(int *)(self + 0x16c) = 0x8c;
    *(int *)(self + 0x170) = 0x50;
    *(int *)(self + 0x174) = 0x23;
    *(int *)(self + 0x178) = 0;
    *(int *)(self + 0x17c) = 0;
    *(int *)(self + 0x180) = 0x80;
  }
  else if (mode == 5) {
    *(int *)self = 0x238;
    *(int *)(self + 4) = 0x140;
    *(int *)(self + 8) = 0x11c;
    *(int *)(self + 0xc) = 0xa0;
    *(int *)(self + 0x10) = 0x238;
    *(int *)(self + 0x14) = 0x140;
    *(int *)(self + 0x44) = 0xb;
    *(int *)(self + 0x48) = 0x14;
    *(int *)(self + 0x4c) = 0x20;
    *(int *)(self + 0x50) = 0x20;
    *(int *)(self + 0x54) = 0x2c;
    *(int *)(self + 0x6c) = 0x13;
    *(int *)(self + 0x70) = 0x32;
    *(int *)(self + 0x74) = 0x2f;
    *(int *)(self + 0x78) = 0x82;
    *(int *)(self + 0x7c) = 100;
    *(int *)(self + 0x80) = 0x20;
    *(int *)(self + 0x84) = 0x10;
    *(int *)(self + 0x88) = 0x70;
    *(int *)(self + 0x8c) = 0x7d;
    *(int *)(self + 0x90) = 0x104;
    *(int *)(self + 0x94) = 1;
    *(int *)(self + 0x98) = 0x4e;
    *(int *)(self + 0x9c) = 0x92;
    *(int *)(self + 0xa0) = 0xda;
    *(int *)(self + 0xa4) = 0x3c;
    *(int *)(self + 0xa8) = 0x83;
    *(int *)(self + 0xac) = 0xcc;
    *(int *)(self + 0xb0) = 0x53;
    *(int *)(self + 0xb4) = 0x22;
    *(int *)(self + 0xb8) = 0x22;
    *(int *)(self + 0xbc) = 10;
    *(int *)(self + 0xc0) = 0x16;
    *(int *)(self + 0xc4) = 0xf9;
    *(int *)(self + 200) = 0x108;
    *(int *)(self + 0xcc) = 0x30;
    *(int *)(self + 0xd0) = 0x70;
    *(int *)(self + 0xd4) = 0xa9;
    *(int *)(self + 0xd8) = 0x1b;
    *(int *)(self + 0xdc) = 0xcd;
    *(int *)(self + 0xe0) = 0x6c;
    *(int *)(self + 0xe4) = 200;
    *(int *)(self + 0xe8) = 0xa8;
    *(int *)(self + 0xec) = 0xa1;
    *(int *)(self + 0xf0) = 0x82;
    *(int *)(self + 0xf4) = 0x10;
    *(int *)(self + 0xf8) = 0xffffff88;
    *(int *)(self + 0xfc) = 0xffffff88;
    *(int *)(self + 0x100) = 1;
    *(int *)(self + 0x104) = 0xfffffff1;
    *(int *)(self + 0x108) = 0x57;
    *(int *)(self + 0x10c) = 0x8c;
    *(int *)(self + 0x110) = 0xd4;
    *(int *)(self + 0x114) = 0x5a;
    *(int *)(self + 0x118) = 3;
    *(int *)(self + 0x11c) = 0x50;
    *(int *)(self + 0x120) = 0x17;
    *(int *)(self + 0x124) = 3;
    *(int *)(self + 0x128) = 2;
    *(int *)(self + 300) = 2;
    *(int *)(self + 0x130) = 0x16;
    *(int *)(self + 0x134) = 1;
    *(int *)(self + 0x138) = 0x46;
    *(int *)(self + 0x13c) = 3;
    *(int *)(self + 0x140) = 0;
    *(int *)(self + 0x144) = 0;
    *(int *)(self + 0x148) = 0xa0;
    *(int *)(self + 0x14c) = 0xb4;
    *(int *)(self + 0x150) = 0xc3;
    *(int *)(self + 0x154) = 0x2d;
    *(int *)(self + 0x158) = 100;
    *(int *)(self + 0x15c) = 0x9b;
    *(int *)(self + 0x160) = 9;
    *(int *)(self + 0x164) = 0x19;
    *(int *)(self + 0x168) = 10;
    *(int *)(self + 0x16c) = 0x40;
    *(int *)(self + 0x170) = 0x28;
    *(int *)(self + 0x174) = 0x18;
    *(int *)(self + 0x178) = 0x14;
    *(int *)(self + 0x17c) = 5;
    *(int *)(self + 0x180) = 0x80;
  }
  else if (mode == 3) {
    *(int *)self = 0x400;
    *(int *)(self + 4) = 0x300;
    *(int *)(self + 8) = 0x200;
    *(int *)(self + 0xc) = 0x180;
    *(int *)(self + 0x10) = 0x400;
    *(int *)(self + 0x14) = 0x300;
    *(int *)(self + 0x44) = 0x11;
    *(int *)(self + 0x48) = 0x20;
    *(int *)(self + 0x4c) = 0x33;
    *(int *)(self + 0x50) = 0x33;
    *(int *)(self + 0x54) = 0x47;
    *(int *)(self + 0x6c) = 0x26;
    *(int *)(self + 0x70) = 100;
    *(int *)(self + 0x74) = 0x5f;
    *(int *)(self + 0x78) = 0xfa;
    *(int *)(self + 0x7c) = 0xdc;
    *(int *)(self + 0x80) = 0x41;
    *(int *)(self + 0x84) = 0x21;
    *(int *)(self + 0x88) = 0xe1;
    *(int *)(self + 0x8c) = 0xfa;
    *(int *)(self + 0x90) = 0x208;
    *(int *)(self + 0x94) = 2;
    *(int *)(self + 0x98) = 0x9c;
    *(int *)(self + 0x9c) = 0x124;
    *(int *)(self + 0xa0) = 0x1b5;
    *(int *)(self + 0xa4) = 0x79;
    *(int *)(self + 0xa8) = 0x107;
    *(int *)(self + 0xac) = 0x198;
    *(int *)(self + 0xb0) = 0xa6;
    *(int *)(self + 0xb4) = 0x3a;
    *(int *)(self + 0xb8) = 0x44;
    *(int *)(self + 0xbc) = 0x14;
    *(int *)(self + 0xc0) = 0x2c;
    *(int *)(self + 0xc4) = 0x1b7;
    *(int *)(self + 200) = 0x1d4;
    *(int *)(self + 0xcc) = 0x60;
    *(int *)(self + 0xd0) = 0x11d;
    *(int *)(self + 0xd4) = 0x18e;
    *(int *)(self + 0xd8) = 0x36;
    *(int *)(self + 0xdc) = 0x1d6;
    *(int *)(self + 0xe0) = 0x114;
    *(int *)(self + 0xe4) = 0x1cc;
    *(int *)(self + 0xe8) = 0x18c;
    *(int *)(self + 0xec) = 0x17e;
    *(int *)(self + 0xf0) = 0x140;
    *(int *)(self + 0xf4) = 0x20;
    *(int *)(self + 0xf8) = 0x50;
    *(int *)(self + 0xfc) = 0x1e;
    *(int *)(self + 0x100) = 3;
    *(int *)(self + 0x104) = 0x28;
    *(int *)(self + 0x108) = 0xea;
    *(int *)(self + 0x10c) = 0x154;
    *(int *)(self + 0x110) = 0x1e5;
    *(int *)(self + 0x114) = 0xb4;
    *(int *)(self + 0x118) = 0;
    *(int *)(self + 0x11c) = 0;
    *(int *)(self + 0x120) = 0;
    *(int *)(self + 0x124) = 5;
    *(int *)(self + 0x128) = 2;
    *(int *)(self + 300) = 2;
    *(int *)(self + 0x130) = 0x2c;
    *(int *)(self + 0x134) = 4;
    *(int *)(self + 0x138) = 100;
    *(int *)(self + 0x13c) = 3;
    *(int *)(self + 0x140) = 0xffffffc4;
    *(int *)(self + 0x144) = 0x14;
    *(int *)(self + 0x148) = 0xf0;
    *(int *)(self + 0x14c) = 0x118;
    *(int *)(self + 0x150) = 0x136;
    *(int *)(self + 0x154) = 100;
    *(int *)(self + 0x158) = 0xeb;
    *(int *)(self + 0x15c) = 0x172;
    *(int *)(self + 0x160) = 0x12;
    *(int *)(self + 0x164) = 0x32;
    *(int *)(self + 0x168) = 0x14;
    *(int *)(self + 0x16c) = 0x82;
    *(int *)(self + 0x170) = 0x46;
    *(int *)(self + 0x174) = 0x23;
    *(int *)(self + 0x178) = 0;
    *(int *)(self + 0x17c) = 0;
    *(int *)(self + 0x180) = 0x80;
  }
  else if (mode == 6) {
    // custom/auto resolution: derive the whole layout from the device's
    // actual width/height (0xa8/0xac) instead of a canned profile.
    int devh = *(int *)(param_1 + 0xac);
    int devw = *(int *)(param_1 + 0xa8);
    if (devh == devw) {
      *(int *)self = devh;
      half = DAT_00788130;
      int adj = devh * 0x15;
      *(int *)(self + 0x10) = devh;
      *(int *)(self + 0x14) = devh;
      square = true;
      if (adj < 0) {
        adj = adj + 0x1f;
      }
      *(int *)(self + 4) = adj >> 5;
      scale = (double)(adj >> 5) / dVar16;
      *(int *)(self + 8) = (int)((double)devh * half);
      *(int *)(self + 0xc) = (int)((double)devh * half);
      *(double *)(self + 0x2a20) = scale;
    }
    else {
      *(int *)self = devw;
      *(int *)(self + 4) = devh;
      half = DAT_00788130;
      *(int *)(self + 0x10) = devw;
      dVar16 = DAT_00788320;
      *(int *)(self + 0x14) = devh;
      square = false;
      scale = (double)devh / dVar16;
      *(int *)(self + 8) = (int)((double)devw * half);
      *(double *)(self + 0x2a20) = scale;
      *(int *)(self + 0xc) = (int)((double)devh * half);
    }
    dVar10 = DAT_007881e8;
    dVar3 = DAT_007881e0;
    dVar12 = DAT_00788198;
    dVar20 = DAT_007881b8 * scale;
    dVar18 = DAT_007881a0 * scale * DAT_00788198;
    *(int *)(self + 0x44) = (int)(DAT_00788190 * scale * DAT_00788198);
    dVar19 = DAT_007881a8 * scale;
    *(int *)(self + 0x48) = (int)dVar18;
    dVar18 = DAT_007881b0 * scale;
    *(int *)(self + 0x4c) = (int)(dVar19 * dVar12);
    *(int *)(self + 0x50) = (int)(dVar18 * dVar12);
    dVar18 = DAT_007881c0 * scale;
    *(int *)(self + 0x54) = (int)(dVar12 * dVar20);
    dVar12 = DAT_007881c8 * scale;
    *(int *)(self + 0x6c) = (int)dVar18;
    dVar18 = DAT_007881d0 * scale;
    *(int *)(self + 0x70) = (int)dVar12;
    dVar12 = DAT_007881d8 * scale;
    *(int *)(self + 0x74) = (int)dVar18;
    *(int *)(self + 0x78) = (int)dVar12;
    *(int *)(self + 0x8c) = (int)dVar12;
    tmp = (int)(scale * dVar10);
    dVar13 = DAT_007881f0 * scale;
    *(int *)(self + 0x7c) = (int)(scale * dVar3);
    dVar12 = DAT_007881f8 * scale;
    *(int *)(self + 0x80) = tmp;
    sharedval = (int)dVar12;
    dVar12 = DAT_00788200 * scale;
    *(int *)(self + 0x84) = (int)dVar13;
    dVar18 = DAT_00788208 * scale;
    *(int *)(self + 0x88) = sharedval;
    dVar19 = DAT_00788210 * scale;
    *(int *)(self + 0x90) = (int)dVar12;
    *(int *)(self + 0x98) = (int)dVar18;
    *(int *)(self + 0x94) = (int)scale;
    *(int *)(self + 0x9c) = (int)dVar19;
    dVar12 = DAT_00788218;
    *(int *)(self + 0xb4) = tmp;
    dVar18 = DAT_00788248;
    *(int *)(self + 0xd0) = sharedval;
    dVar11 = DAT_00788270;
    dVar19 = DAT_00788250;
    dVar14 = DAT_00788220 * scale;
    *(int *)(self + 0xa0) = (int)(dVar12 * scale);
    dVar12 = DAT_00788228 * scale;
    *(int *)(self + 0xa4) = (int)dVar14;
    dVar14 = DAT_00788230 * scale;
    *(int *)(self + 0xa8) = (int)dVar12;
    dVar12 = DAT_00788238 * scale;
    *(int *)(self + 0xac) = (int)dVar14;
    dVar14 = DAT_00788240 * scale;
    *(int *)(self + 0xb0) = (int)dVar12;
    *(int *)(self + 0xb8) = (int)dVar14;
    *(int *)(self + 0xbc) = (int)(scale * dVar18);
    dVar12 = DAT_00788258 * scale;
    *(int *)(self + 0xc0) = (int)(scale * dVar19);
    dVar14 = DAT_00788260 * scale;
    *(int *)(self + 0xc4) = (int)dVar12;
    dVar12 = DAT_00788268 * scale;
    *(int *)(self + 200) = (int)dVar14;
    *(int *)(self + 0xcc) = (int)dVar20;
    *(int *)(self + 0xd4) = (int)dVar12;
    dVar14 = DAT_00788278 * scale;
    dVar12 = DAT_00788280 * scale;
    *(int *)(self + 0xd8) = (int)(scale * dVar11);
    dVar20 = DAT_00788288 * scale;
    *(int *)(self + 0xdc) = (int)dVar14;
    *(int *)(self + 0xe0) = (int)dVar12;
    dVar12 = DAT_00788290 * scale;
    *(int *)(self + 0xe4) = (int)dVar20;
    *(int *)(self + 0xe8) = (int)dVar12;
    dVar12 = DAT_00788298;
    *(int *)(self + 0xf4) = (int)dVar13;
    *(int *)(self + 0x110) = (int)dVar14;
    *(int *)(self + 0x134) = (int)scale;
    dVar13 = DAT_007882d8;
    dVar14 = DAT_007882a0 * scale;
    *(int *)(self + 0xec) = (int)(dVar12 * scale);
    tmp = (int)(scale * 0.0);
    dVar12 = DAT_007880b8 * scale;
    *(int *)(self + 0xf0) = (int)dVar14;
    dVar14 = DAT_007882a8 * scale;
    *(int *)(self + 0xf8) = tmp;
    *(int *)(self + 0xfc) = tmp;
    *(int *)(self + 0x104) = tmp;
    *(int *)(self + 0x118) = tmp;
    *(int *)(self + 0x11c) = tmp;
    *(int *)(self + 0x120) = tmp;
    *(int *)(self + 0x140) = tmp;
    dVar20 = DAT_007882b0 * scale;
    *(int *)(self + 0x100) = (int)dVar12;
    *(int *)(self + 0x124) = (int)dVar12;
    *(int *)(self + 0x108) = (int)dVar14;
    dVar12 = DAT_007882b8 * scale;
    *(int *)(self + 0x10c) = (int)dVar20;
    dVar14 = DAT_007882c0 * scale;
    *(int *)(self + 0x114) = (int)dVar12;
    *(int *)(self + 0x128) = (int)(scale + scale);
    *(int *)(self + 300) = (int)(scale + scale);
    dVar12 = DAT_007882c8 * scale;
    dVar15 = DAT_007882d0 * scale;
    *(int *)(self + 0x130) = (int)dVar14;
    *(int *)(self + 0x138) = (int)dVar12;
    *(int *)(self + 0x13c) = (int)dVar15;
    *(int *)(self + 0x144) = (int)(scale * dVar13);
    dVar14 = DAT_007882e8;
    dVar12 = DAT_007882e0;
    if (square) {
      *(int *)(self + 0x14c) = sharedval;
      *(int *)(self + 0x150) = (int)dVar20;
      *(int *)(self + 0x148) = (int)(scale * dVar12);
    }
    else {
      *(int *)(self + 0x148) = sharedval;
      dVar12 = DAT_007882e0;
      dVar20 = scale * DAT_007882f0;
      *(int *)(self + 0x14c) = (int)(dVar14 * scale);
      *(int *)(self + 0x150) = (int)dVar20;
    }
    dVar14 = DAT_00788300;
    scale = *(double *)(self + 0x2a20);   // reload; same value stored at 0x2a20 above
    dVar20 = DAT_007882f8 * scale;
    tmp = (int)(dVar10 * scale);
    *(int *)(self + 0x158) = (int)(dVar12 * scale);
    *(int *)(self + 0x154) = tmp;
    *(int *)(self + 0x164) = tmp;
    dVar12 = DAT_00788308;
    tmp = (int)(dVar13 * scale);
    *(int *)(self + 0x15c) = (int)dVar20;
    *(int *)(self + 0x168) = tmp;
    *(int *)(self + 0x178) = tmp;
    *(int *)(self + 0x160) = (int)(dVar18 * scale);
    *(int *)(self + 0x17c) = (int)(scale * 0.0);
    *(int *)(self + 0x16c) = (int)(scale * dVar14);
    *(int *)(self + 0x170) = (int)(scale * dVar12);
    dVar10 = DAT_00788310 * scale;
    *(int *)(self + 0x174) = (int)(scale * dVar19);
    *(int *)(self + 0x180) = (int)dVar10;
    i = 0;
    do {
      *(int *)(self + i * 4 + 0x1fc) = (int)((double)(int)i * scale);
      i = i + 1;
    } while (i != 1000);
    // reassigned for a second, width-normalized scale used only by the next table
    double wscale = (double)*(int *)(param_1 + 0xa8) / DAT_00788318;
    i = 0;
    do {
      *(int *)(self + i * 4 + 0x119c) = (int)((double)(int)i * wscale);
      i = i + 1;
    } while (i != 1000);
    if (square) {
      *(int *)(self + 4) = devh;
      dVar16 = (double)devh / dVar16;
      dVar11 = dVar11 * dVar16;
      *(int *)(self + 0x74) = (int)((double)*(int *)(self + 0x74) + dVar11);
      *(int *)(self + 0x78) = (int)((double)*(int *)(self + 0x78) + dVar11);
      // uniform pixel bump applied to several offsets below (square-mode only)
      double bump = DAT_00788328 * dVar16;
      *(int *)(self + 0x7c) = (int)(dVar3 * dVar16);
      *(int *)(self + 0xd0) = (int)((double)*(int *)(self + 0xd0) + bump);
      *(int *)(self + 0xd4) = (int)((double)*(int *)(self + 0xd4) + bump);
      *(int *)(self + 0xdc) = (int)((double)*(int *)(self + 0xdc) + bump);
      *(int *)(self + 0xe0) = (int)((double)*(int *)(self + 0xe0) + bump);
      *(int *)(self + 0xe4) = (int)((double)*(int *)(self + 0xe4) + bump);
      *(int *)(self + 0xe8) = (int)((double)*(int *)(self + 0xe8) + bump);
      *(int *)(self + 0xec) = (int)((double)*(int *)(self + 0xec) + bump);
      *(int *)(self + 0xf0) = (int)((double)*(int *)(self + 0xf0) + bump);
      *(int *)(self + 0x108) = (int)((double)*(int *)(self + 0x108) + bump);
      *(int *)(self + 0x10c) = (int)((double)*(int *)(self + 0x10c) + bump);
      *(int *)(self + 0x110) = (int)((double)*(int *)(self + 0x110) + bump);
      *(int *)(self + 0x16c) = (int)(dVar14 * dVar16);
      *(int *)(self + 0x170) = (int)(dVar12 * dVar16);
      *(int *)(self + 0x174) = (int)(dVar19 * dVar16);
      *(int *)(self + 0xc) = (int)(half * (double)devh);
      *(int *)(self + 0x14) = devh;
    }
  }
  int count = 10;
  p = self;
  do {
    *(int *)(p + 0x2888) = 0;
    *(int *)(p + 0x28b0) = 0;
    *(int *)(p + 0x28d8) = 0;
    *(int *)(p + 0x2900) = 0;
    *(int *)(p + 0x2928) = 0;
    *(int *)(p + 0x2950) = 0;
    *(int *)(p + 0x2978) = 0;
    *(int *)(p + 0x29a0) = 0;
    *(int *)(p + 0x29c8) = 0;
    p = p + 4;
    count = count - 1;
  } while (count != 0);
  self[0x2884] = (char)0x1;
  return;
}
// ===== end graphicsclass_initgfx.inl =====
// ===== graphicsclass_precache.inl (merged in place) =====
// Warm the text-texture cache: fill the gametext slots (@0x143a0, stride 8) with
// the widest example string for each HUD element and pre-render every one into
// its ofTexture (@0x12460) so later draws never re-rasterise mid-frame.
void graphicsclass::precache(helpclass &) {
    // Clear the "precache pending" guard that superhex::gamerender tests
    // (superhex+0x1e634 == graphicsclass+0x1245c) so precache runs exactly
    // once; and reset the setgametext render gate (+0x14844).
    ((char*)this)[0x1245c] = 0;
    flag14844 = 0;
    static const char *const labels[27] = {
        "TIME", "HYPER MODE", "NEW RECORD", "BEST: 99999:59", "LEVEL UP", "LEVEL UP",
        "POINT", "LINE", "TRIANGLE", "SQUARE", "PENTAGON", "HEXAGON", "FPS: 9999",
        "NEW RECORD", "POINT", "LINE", "TRIANGLE", "SQUARE", "PENTAGON", "HEXAGON",
        "NEW RECORD", "POINT", "LINE", "TRIANGLE", "SQUARE", "PENTAGON", "HEXAGON",
    };
    for (int i = 0; i < 27; i++)
        gametext[i] = labels[i];
    field_146c0 = 4;    // NEW RECORD slot marker
    field_146c4 = 6;

    for (int i = 0; i < 27; i++) {
        std::string &s = gametext[i];
        print(0, 0, s, 0xff, 0xff, 0xff, false);
        int w = len_texture(s, 1);
        int h = hig(s, 1);
        ofTexture *tex = (&texts[i]);
        if (transformflag == 0)
            tex->loadScreenData(0, 0, w + 2, h + 2);
        else
            tex->loadScreenData((int)ox,
                                (int)oy, w + 2, h + 2);
    }

    // reset the timer origin and build the base-10 place-value table
    // (10^i, i=0..29) that updatetimer reads from +0x14724 (= +0x1471c + 8).
    *(int*)((char*)this + 0x14838) = 0;
    *(int*)((char*)this + 0x1483c) = 0;
    for (int i = 0; i < 30; i++)
        powers[i] = (int)powf(10.0f, (float)i);
    flag14844 = 0;
}
// ===== end graphicsclass_precache.inl =====
