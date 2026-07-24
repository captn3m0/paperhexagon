// Paper Hexagon `graphicsclass` — matched method implementations.
//
// Verify with:  tools/match.py build src/game/graphicsclass.cpp --update
#include "graphicsclass.h"
#include "ofMain.h"
#include "ofxShapeBatchRenderer.h"
#include "gameclass.h"
#include "deviceclass.h"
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
    deviceclass *devp = (deviceclass *)param_1;
    graphicsclass *gfx = (graphicsclass *)self;
  if (param_2 == 0) {
    int screen_w = ofGetScreenWidth();
    gfx->winw = screen_w;
    param_4 = ofGetScreenHeight();
    param_3 = gfx->winw;
    gfx->winh = param_4;
  }
  else {
    gfx->winw = param_3;
    gfx->winh = param_4;
  }
  int ref_w = devp->width;
  int ref_h = devp->height;
  double scale_x = (double)((float)param_3 / (float)ref_w);
  gfx->sx = scale_x;
  double scale_y = (double)((float)param_4 / (float)ref_h);
  gfx->sy = scale_y;
  if (DAT_00788128 < (double)((float)param_3 / (float)param_4)) {
    gfx->oy = 0.0;
    gfx->sx = scale_y;
    double v = ((double)param_3 - (double)ref_w * scale_y) * DAT_00788130;
    double r = v;
    if (v < DAT_007880b8) r = 0.0;
    gfx->ox = r;
    return;
  }
  gfx->ox = 0.0;
  gfx->sy = scale_x;
  double v = ((double)param_4 - (double)ref_h * scale_x) * DAT_00788130;
  double r = v;
  if (v < DAT_007880b8) r = 0.0;
  gfx->oy = r;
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
    gc.cursector = gc.start_val_a / (360 / state);

    int enemy_count = gc.enemy_count;
    if (enemy_count > 0) {
        for (int i = 0; i < enemy_count; i++) {
            enemyclass &e = gc.enemies[i];
            if (e.distance < gc.visual_override_value &&
                e.field0 < gc.start_divisor &&
                e.active != 0) {
                int base = gc.field_542c + i * 4;
                int colour = (e.field0 == gc.cursector)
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

// Shared setpal epilogue: optionally push the freshly-set palette live, then
// record which palette id is active. Every palette case ends here.
static void setpal_apply(char *self, int idx, bool commit) {
    if (commit) updatepal(self, 0);
    ((graphicsclass *)self)->_pad3[0] = idx;
}

static void graphicsclass_setpal_impl(char *self, int param_1, bool param_2)

{
    graphicsclass *gfx = (graphicsclass *)self;
  int i;           // array index for the start_*/end_*/light_* walking loops below
  int trip_count;  // invert-loop trip counter (param_1==6/7 blocks)
  int remaining;   // usually a plain "copy 8 entries" countdown; in the param_1==6/7
                   // invert blocks it doubles as a prefetched start_g[i+1] scratch value
  int next_start_b;  // prefetched start_b[i+1], used one iteration later (param_1==6/7)
  int next_start_r;  // prefetched start_r[i+1], used one iteration later (param_1==6/7)

  if (param_1 == 10) {
    gfx->start_r[0] = 11;
    gfx->start_g[0] = 82;
    gfx->start_b[0] = 0;
    gfx->start_r[1] = 17;
    remaining = 8;
    gfx->start_g[1] = 99;
    gfx->start_b[1] = 0;
    gfx->start_r[2] = 70;
    gfx->start_g[2] = 249;
    gfx->start_b[2] = 16;
    gfx->start_r[3] = 70;
    gfx->start_g[3] = 249;
    gfx->start_b[3] = 16;
    gfx->start_r[4] = 31;
    gfx->start_g[4] = 166;
    gfx->start_b[4] = 0;
    gfx->start_r[5] = 70;
    gfx->start_g[5] = 249;
    gfx->start_b[5] = 16;
    gfx->start_r[6] = 70;
    gfx->start_g[6] = 249;
    gfx->start_b[6] = 16;
    gfx->start_r[7] = 70;
    gfx->start_g[7] = 249;
    gfx->start_b[7] = 16;
    gfx->start_r[8] = 70;
    gfx->start_g[8] = 249;
    gfx->start_b[8] = 16;
    i = 0;
    do {
      gfx->end_g[i] = gfx->start_g[i];
      gfx->end_b[i] = gfx->start_b[i];
      gfx->end_r[i] = gfx->start_r[i];
      i = i + 1;
      remaining = remaining + -1;
    } while (remaining != 0);
    { setpal_apply(self, param_1, param_2); return; }
  }
  if (param_1 < 0xb) {
    if (param_1 == 4) {
      gfx->start_r[0] = 62;
      gfx->start_g[0] = 0;
      gfx->start_b[0] = 0;
      gfx->start_r[2] = 226;
      gfx->start_g[2] = 25;
      gfx->start_b[2] = 17;
      gfx->start_r[6] = 255;
      gfx->start_g[6] = 46;
      gfx->start_b[6] = 31;
      gfx->start_r[7] = 224;
      gfx->start_g[7] = 40;
      gfx->start_b[7] = 27;
      autopal(self,false);
      gfx->end_r[0] = 61;
      gfx->end_g[0] = 51;
      gfx->end_b[0] = 6;
      gfx->end_r[2] = 226;
      gfx->end_g[2] = 226;
      gfx->end_b[2] = 17;
      gfx->end_r[6] = 255;
      gfx->end_g[6] = 255;
      gfx->end_b[6] = 31;
      gfx->end_r[7] = 224;
      gfx->end_g[7] = 224;
      gfx->end_b[7] = 27;
      autopal(self,false);
      { setpal_apply(self, param_1, param_2); return; }
    }
    if (param_1 < 5) {
      if (param_1 == 1) {
        gfx->start_r[0] = 68;
        gfx->start_g[0] = 0;
        gfx->start_b[0] = 67;
        gfx->start_r[2] = 186;
        gfx->start_g[2] = 15;
        gfx->start_b[2] = 181;
        gfx->start_r[6] = 211;
        gfx->start_g[6] = 18;
        gfx->start_b[6] = 203;
        gfx->start_r[7] = 185;
        gfx->start_g[7] = 15;
        gfx->start_b[7] = 178;
        autopal(self,false);
        gfx->end_r[0] = 71;
        gfx->end_g[0] = 9;
        gfx->end_b[0] = 5;
        gfx->end_r[2] = 201;
        gfx->end_g[2] = 71;
        gfx->end_b[2] = 57;
        gfx->end_r[6] = 255;
        gfx->end_g[6] = 83;
        gfx->end_b[6] = 94;
        gfx->end_r[7] = 224;
        gfx->end_g[7] = 73;
        gfx->end_b[7] = 82;
        autopal(self,false);
        { setpal_apply(self, param_1, param_2); return; }
      }
      if (param_1 < 2) {
        if (param_1 == 0) {
          gfx->start_r[0] = 71;
          gfx->start_g[0] = 17;
          gfx->start_b[0] = 5;
          gfx->start_r[2] = 193;
          gfx->start_g[2] = 17;
          gfx->start_b[2] = 30;
          gfx->start_r[6] = 255;
          gfx->start_g[6] = 31;
          gfx->start_b[6] = 55;
          gfx->start_r[7] = 224;
          gfx->start_g[7] = 27;
          gfx->start_b[7] = 48;
          autopal(self,false);
          gfx->end_r[0] = 61;
          gfx->end_g[0] = 51;
          gfx->end_b[0] = 6;
          gfx->end_r[2] = 215;
          gfx->end_g[2] = 189;
          gfx->end_b[2] = 17;
          gfx->end_r[6] = 255;
          gfx->end_g[6] = 255;
          gfx->end_b[6] = 31;
          gfx->end_r[7] = 224;
          gfx->end_g[7] = 224;
          gfx->end_b[7] = 27;
          autopal(self,false);
          { setpal_apply(self, param_1, param_2); return; }
        }
      }
      else {
        if (param_1 == 2) {
          gfx->start_r[0] = 16;
          gfx->start_g[0] = 16;
          gfx->start_b[0] = 16;
          gfx->end_r[0] = 16;
          gfx->end_g[0] = 16;
          gfx->end_b[0] = 16;
          gfx->start_r[2] = 128;
          gfx->start_g[2] = 128;
          gfx->start_b[2] = 128;
          gfx->end_r[2] = 128;
          gfx->end_g[2] = 128;
          gfx->end_b[2] = 128;
          autopal(self,true);
          { setpal_apply(self, param_1, param_2); return; }
        }
        if (param_1 == 3) {
          gfx->start_r[0] = 0;
          gfx->start_g[0] = 69;
          gfx->start_b[0] = 68;
          gfx->start_r[2] = 15;
          gfx->start_g[2] = 186;
          gfx->start_b[2] = 186;
          gfx->start_r[6] = 18;
          gfx->start_g[6] = 209;
          gfx->start_b[6] = 211;
          gfx->start_r[7] = 15;
          gfx->start_g[7] = 183;
          gfx->start_b[7] = 185;
          autopal(self,false);
          gfx->end_r[0] = 7;
          gfx->end_g[0] = 5;
          gfx->end_b[0] = 71;
          gfx->end_r[2] = 67;
          gfx->end_g[2] = 57;
          gfx->end_b[2] = 201;
          gfx->end_r[6] = 83;
          gfx->end_g[6] = 100;
          gfx->end_b[6] = 255;
          gfx->end_r[7] = 73;
          gfx->end_g[7] = 88;
          gfx->end_b[7] = 224;
          autopal(self,false);
          { setpal_apply(self, param_1, param_2); return; }
        }
      }
    }
    else {
      if (param_1 == 6) {
        gfx->start_r[0] = 0;
        gfx->start_g[0] = 0;
        gfx->start_b[0] = 0;
        gfx->start_r[1] = 40;
        next_start_b = 0;
        gfx->start_g[1] = 20;
        gfx->start_b[1] = 0;
        next_start_r = 0;
        gfx->start_r[2] = 255;
        gfx->start_g[2] = 128;
        trip_count = 0;
        gfx->start_b[2] = 0;
        gfx->start_r[3] = 255;
        gfx->start_g[3] = 128;
        gfx->start_b[3] = 0;
        gfx->start_r[4] = 255;
        gfx->start_g[4] = 128;
        gfx->start_b[4] = 0;
        gfx->start_r[5] = 64;
        gfx->start_g[5] = 32;
        gfx->start_b[5] = 0;
        gfx->start_r[6] = 255;
        gfx->start_g[6] = 128;
        gfx->start_b[6] = 0;
        gfx->start_r[7] = 255;
        gfx->start_g[7] = 128;
        gfx->start_b[7] = 0;
        gfx->start_r[8] = 0;
        gfx->start_g[8] = 0;
        gfx->start_b[8] = 0;
        remaining = 0;  // here: prefetched start_g[i+1], not a countdown (see decl comment)
        i = 0;
        while( true ) {
          trip_count = trip_count + 1;
          gfx->end_r[i] = 0xff - next_start_b;
          gfx->start_b[i] = 0xff - next_start_b;
          gfx->end_b[i] = 0xff - remaining;
          gfx->end_g[i] = 0xff - next_start_r;
          gfx->start_g[i] = 0xff - gfx->start_g[i];
          gfx->start_r[i] = 0xff - gfx->start_r[i];
          if (trip_count == 8) break;
          remaining = gfx->start_g[i+1];
          next_start_r = gfx->start_r[i+1];
          next_start_b = gfx->start_b[i+1];
          i = i + 1;
        }
        { setpal_apply(self, param_1, param_2); return; }
      }
      if (param_1 < 6) {
        gfx->start_r[0] = 0;
        gfx->start_g[0] = 0;
        gfx->start_b[0] = 0;
        gfx->start_r[1] = 40;
        remaining = 8;
        gfx->start_g[1] = 20;
        gfx->start_b[1] = 0;
        gfx->start_r[2] = 255;
        gfx->start_g[2] = 128;
        gfx->start_b[2] = 0;
        gfx->start_r[3] = 255;
        gfx->start_g[3] = 128;
        gfx->start_b[3] = 0;
        gfx->start_r[4] = 255;
        gfx->start_g[4] = 128;
        gfx->start_b[4] = 0;
        gfx->start_r[5] = 64;
        gfx->start_g[5] = 32;
        gfx->start_b[5] = 0;
        gfx->start_r[6] = 255;
        gfx->start_g[6] = 128;
        gfx->start_b[6] = 0;
        gfx->start_r[7] = 255;
        gfx->start_g[7] = 128;
        gfx->start_b[7] = 0;
        gfx->start_r[8] = 0;
        gfx->start_g[8] = 0;
        gfx->start_b[8] = 0;
        i = 0;
        do {
          gfx->end_g[i] = gfx->start_r[i];
          gfx->end_b[i] = gfx->start_g[i];
          gfx->end_r[i] = gfx->start_b[i];
          i = i + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
        { setpal_apply(self, param_1, param_2); return; }
      }
      if (param_1 == 7) {
        gfx->start_r[0] = 255;
        gfx->start_g[0] = 128;
        gfx->start_b[0] = 0;
        gfx->start_r[1] = 191;
        trip_count = 8;
        gfx->start_g[1] = 144;
        gfx->start_b[1] = 0;
        next_start_b = 0;
        gfx->start_r[2] = 40;
        gfx->start_g[2] = 20;
        next_start_r = 0xff;
        gfx->start_b[2] = 0;
        gfx->start_r[3] = 40;
        gfx->start_g[3] = 20;
        gfx->start_b[3] = 0;
        gfx->start_r[4] = 40;
        gfx->start_g[4] = 20;
        gfx->start_b[4] = 0;
        gfx->start_r[5] = 255;
        gfx->start_g[5] = 128;
        gfx->start_b[5] = 0;
        gfx->start_r[6] = 64;
        gfx->start_g[6] = 32;
        gfx->start_b[6] = 0;
        gfx->start_r[7] = 64;
        gfx->start_g[7] = 32;
        gfx->start_b[7] = 0;
        gfx->start_r[8] = 255;
        gfx->start_g[8] = 128;
        gfx->start_b[8] = 0;
        remaining = 0x80;  // here too: prefetched start_g[i+1] scratch, not a countdown
        i = 0;
        while( true ) {
          gfx->end_r[i] = 0xff - next_start_b;
          gfx->start_b[i] = 0xff - next_start_b;
          gfx->end_b[i] = 0xff - remaining;
          gfx->end_g[i] = 0xff - next_start_r;
          gfx->start_g[i] = 0xff - gfx->start_g[i];
          gfx->start_r[i] = 0xff - gfx->start_r[i];
          trip_count = trip_count + -1;
          if (trip_count == 0) break;
          remaining = gfx->start_g[i+1];
          next_start_r = gfx->start_r[i+1];
          next_start_b = gfx->start_b[i+1];
          i = i + 1;
        }
        { setpal_apply(self, param_1, param_2); return; }
      }
      if (param_1 == 9) {
        gfx->start_r[0] = 76;
        gfx->start_g[0] = 76;
        gfx->start_b[0] = 76;
        gfx->start_r[1] = 96;
        remaining = 8;
        gfx->start_g[1] = 96;
        gfx->start_b[1] = 96;
        gfx->start_r[2] = 242;
        gfx->start_g[2] = 242;
        gfx->start_b[2] = 242;
        gfx->start_r[3] = 242;
        gfx->start_g[3] = 242;
        gfx->start_b[3] = 242;
        gfx->start_r[4] = 164;
        gfx->start_g[4] = 164;
        gfx->start_b[4] = 164;
        gfx->start_r[5] = 242;
        gfx->start_g[5] = 242;
        gfx->start_b[5] = 242;
        gfx->start_r[6] = 242;
        gfx->start_g[6] = 242;
        gfx->start_b[6] = 242;
        gfx->start_r[7] = 242;
        gfx->start_g[7] = 242;
        gfx->start_b[7] = 242;
        gfx->start_r[8] = 242;
        gfx->start_g[8] = 242;
        gfx->start_b[8] = 242;
        i = 0;
        do {
          gfx->end_g[i] = gfx->start_g[i];
          gfx->end_b[i] = gfx->start_b[i];
          gfx->end_r[i] = gfx->start_r[i];
          i = i + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
        brightendpal(self);
        { setpal_apply(self, param_1, param_2); return; }
      }
    }
  }
  else {
    if (param_1 == 0xf) {
      gfx->start_r[0] = 82;
      gfx->start_g[0] = 76;
      gfx->start_b[0] = 0;
      gfx->start_r[1] = 98;
      remaining = 8;
      gfx->start_g[1] = 96;
      gfx->start_b[1] = 0;
      gfx->start_r[2] = 242;
      gfx->start_g[2] = 249;
      gfx->start_b[2] = 16;
      gfx->start_r[3] = 242;
      gfx->start_g[3] = 249;
      gfx->start_b[3] = 16;
      gfx->start_r[4] = 165;
      gfx->start_g[4] = 163;
      gfx->start_b[4] = 0;
      gfx->start_r[5] = 242;
      gfx->start_g[5] = 249;
      gfx->start_b[5] = 16;
      gfx->start_r[6] = 242;
      gfx->start_g[6] = 249;
      gfx->start_b[6] = 16;
      gfx->start_r[7] = 242;
      gfx->start_g[7] = 249;
      gfx->start_b[7] = 16;
      gfx->start_r[8] = 242;
      gfx->start_g[8] = 249;
      gfx->start_b[8] = 16;
      i = 0;
      do {
        gfx->end_g[i] = gfx->start_g[i];
        gfx->end_b[i] = gfx->start_b[i];
        gfx->end_r[i] = gfx->start_r[i];
        i = i + 1;
        remaining = remaining + -1;
      } while (remaining != 0);
      { setpal_apply(self, param_1, param_2); return; }
    }
    if (param_1 < 0x10) {
      if (param_1 == 0xc) {
        gfx->start_r[0] = 82;
        gfx->start_g[0] = 11;
        gfx->start_b[0] = 0;
        gfx->start_r[1] = 99;
        remaining = 8;
        gfx->start_g[1] = 17;
        gfx->start_b[1] = 0;
        gfx->start_r[2] = 249;
        gfx->start_g[2] = 70;
        gfx->start_b[2] = 16;
        gfx->start_r[3] = 249;
        gfx->start_g[3] = 70;
        gfx->start_b[3] = 16;
        gfx->start_r[4] = 166;
        gfx->start_g[4] = 31;
        gfx->start_b[4] = 0;
        gfx->start_r[5] = 249;
        gfx->start_g[5] = 70;
        gfx->start_b[5] = 16;
        gfx->start_r[6] = 249;
        gfx->start_g[6] = 70;
        gfx->start_b[6] = 16;
        gfx->start_r[7] = 249;
        gfx->start_g[7] = 70;
        gfx->start_b[7] = 16;
        gfx->start_r[8] = 249;
        gfx->start_g[8] = 70;
        gfx->start_b[8] = 16;
        i = 0;
        do {
          gfx->end_g[i] = gfx->start_g[i];
          gfx->end_b[i] = gfx->start_b[i];
          gfx->end_r[i] = gfx->start_r[i];
          i = i + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
        { setpal_apply(self, param_1, param_2); return; }
      }
      if (param_1 < 0xc) {
        gfx->start_r[0] = 24;
        gfx->start_g[0] = 0;
        gfx->start_b[0] = 82;
        gfx->start_r[1] = 34;
        remaining = 8;
        gfx->start_g[1] = 0;
        gfx->start_b[1] = 99;
        gfx->start_r[2] = 109;
        gfx->start_g[2] = 16;
        gfx->start_b[2] = 249;
        gfx->start_r[3] = 109;
        gfx->start_g[3] = 16;
        gfx->start_b[3] = 249;
        gfx->start_r[4] = 59;
        gfx->start_g[4] = 0;
        gfx->start_b[4] = 166;
        gfx->start_r[5] = 109;
        gfx->start_g[5] = 16;
        gfx->start_b[5] = 249;
        gfx->start_r[6] = 109;
        gfx->start_g[6] = 16;
        gfx->start_b[6] = 249;
        gfx->start_r[7] = 109;
        gfx->start_g[7] = 16;
        gfx->start_b[7] = 249;
        gfx->start_r[8] = 109;
        gfx->start_g[8] = 16;
        gfx->start_b[8] = 249;
        i = 0;
        do {
          gfx->end_g[i] = gfx->start_g[i];
          gfx->end_b[i] = gfx->start_b[i];
          gfx->end_r[i] = gfx->start_r[i];
          i = i + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
        { setpal_apply(self, param_1, param_2); return; }
      }
      if (param_1 == 0xd) {
        gfx->start_r[0] = 0;
        gfx->start_g[0] = 78;
        gfx->start_b[0] = 82;
        gfx->start_r[1] = 0;
        remaining = 8;
        gfx->start_g[1] = 89;
        gfx->start_b[1] = 99;
        gfx->start_r[2] = 16;
        gfx->start_g[2] = 215;
        gfx->start_b[2] = 249;
        gfx->start_r[3] = 16;
        gfx->start_g[3] = 215;
        gfx->start_b[3] = 249;
        gfx->start_r[4] = 0;
        gfx->start_g[4] = 148;
        gfx->start_b[4] = 166;
        gfx->start_r[5] = 16;
        gfx->start_g[5] = 215;
        gfx->start_b[5] = 249;
        gfx->start_r[6] = 16;
        gfx->start_g[6] = 215;
        gfx->start_b[6] = 249;
        gfx->start_r[7] = 16;
        gfx->start_g[7] = 215;
        gfx->start_b[7] = 249;
        gfx->start_r[8] = 16;
        gfx->start_g[8] = 215;
        gfx->start_b[8] = 249;
        i = 0;
        do {
          gfx->end_g[i] = gfx->start_g[i];
          gfx->end_b[i] = gfx->start_b[i];
          gfx->end_r[i] = gfx->start_r[i];
          i = i + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
        { setpal_apply(self, param_1, param_2); return; }
      }
      if (param_1 == 0xe) {
        gfx->start_r[0] = 82;
        gfx->start_g[0] = 0;
        gfx->start_b[0] = 78;
        gfx->start_r[1] = 99;
        remaining = 8;
        gfx->start_g[1] = 0;
        gfx->start_b[1] = 89;
        gfx->start_r[2] = 249;
        gfx->start_g[2] = 16;
        gfx->start_b[2] = 215;
        gfx->start_r[3] = 249;
        gfx->start_g[3] = 16;
        gfx->start_b[3] = 215;
        gfx->start_r[4] = 166;
        gfx->start_g[4] = 0;
        gfx->start_b[4] = 148;
        gfx->start_r[5] = 249;
        gfx->start_g[5] = 16;
        gfx->start_b[5] = 215;
        gfx->start_r[6] = 249;
        gfx->start_g[6] = 16;
        gfx->start_b[6] = 215;
        gfx->start_r[7] = 249;
        gfx->start_g[7] = 16;
        gfx->start_b[7] = 215;
        gfx->start_r[8] = 249;
        gfx->start_g[8] = 16;
        gfx->start_b[8] = 215;
        i = 0;
        do {
          gfx->end_g[i] = gfx->start_g[i];
          gfx->end_b[i] = gfx->start_b[i];
          gfx->end_r[i] = gfx->start_r[i];
          i = i + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
        { setpal_apply(self, param_1, param_2); return; }
      }
    }
    else {
      if (param_1 == 100) {
        gfx->start_r[0] = 38;
        gfx->start_g[0] = 38;
        gfx->start_b[0] = 38;
        gfx->start_r[1] = 48;
        remaining = 8;
        gfx->start_g[1] = 48;
        gfx->start_b[1] = 48;
        gfx->start_r[2] = 121;
        gfx->start_g[2] = 121;
        gfx->start_b[2] = 121;
        gfx->start_r[3] = 121;
        gfx->start_g[3] = 121;
        gfx->start_b[3] = 121;
        gfx->start_r[4] = 82;
        gfx->start_g[4] = 82;
        gfx->start_b[4] = 82;
        gfx->start_r[5] = 121;
        gfx->start_g[5] = 121;
        gfx->start_b[5] = 121;
        gfx->start_r[6] = 121;
        gfx->start_g[6] = 121;
        gfx->start_b[6] = 121;
        gfx->start_r[7] = 121;
        gfx->start_g[7] = 121;
        gfx->start_b[7] = 121;
        gfx->start_r[8] = 121;
        gfx->start_g[8] = 121;
        gfx->start_b[8] = 121;
        i = 0;
        do {
          gfx->end_g[i] = gfx->start_g[i];
          gfx->end_b[i] = gfx->start_b[i];
          gfx->end_r[i] = gfx->start_r[i];
          i = i + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
        gfx->start_r[5] = 64;
        gfx->start_g[5] = 64;
        gfx->start_b[5] = 64;
        gfx->end_r[5] = 64;
        gfx->end_g[5] = 64;
        gfx->end_b[5] = 64;
        { setpal_apply(self, param_1, param_2); return; }
      }
      if (param_1 < 0x65) {
        if (param_1 == 0x1e) {
          gfx->start_r[0] = 0;
          gfx->start_g[0] = 0;
          gfx->start_b[0] = 0;
          gfx->start_r[1] = 0;
          remaining = 8;
          gfx->start_g[1] = 0;
          gfx->start_b[1] = 0;
          gfx->start_r[2] = 255;
          gfx->start_g[2] = 255;
          gfx->start_b[2] = 255;
          gfx->start_r[3] = 255;
          gfx->start_g[3] = 255;
          gfx->start_b[3] = 255;
          gfx->start_r[4] = 255;
          gfx->start_g[4] = 255;
          gfx->start_b[4] = 255;
          gfx->start_r[5] = 255;
          gfx->start_g[5] = 255;
          gfx->start_b[5] = 255;
          gfx->start_r[6] = 255;
          gfx->start_g[6] = 255;
          gfx->start_b[6] = 255;
          gfx->start_r[7] = 255;
          gfx->start_g[7] = 255;
          gfx->start_b[7] = 255;
          gfx->start_r[8] = 255;
          gfx->start_g[8] = 255;
          gfx->start_b[8] = 255;
          i = 0;
          do {
            gfx->end_g[i] = gfx->start_g[i];
            gfx->end_b[i] = gfx->start_b[i];
            gfx->end_r[i] = gfx->start_r[i];
            i = i + 1;
            remaining = remaining + -1;
          } while (remaining != 0);
          gfx->end_r[0] = 0;
          gfx->end_g[0] = 0;
          gfx->end_b[0] = 0;
          gfx->end_r[1] = 0;
          gfx->end_g[1] = 0;
          gfx->end_b[1] = 0;
          gfx->end_r[2] = 255;
          gfx->end_g[2] = 255;
          gfx->end_b[2] = 255;
          gfx->end_r[3] = 255;
          gfx->end_g[3] = 255;
          gfx->end_b[3] = 255;
          gfx->end_r[4] = 255;
          gfx->end_g[4] = 255;
          gfx->end_b[4] = 255;
          gfx->end_r[5] = 255;
          gfx->end_g[5] = 255;
          gfx->end_b[5] = 255;
          gfx->end_r[6] = 255;
          gfx->end_g[6] = 255;
          gfx->end_b[6] = 255;
          gfx->end_r[7] = 255;
          gfx->end_g[7] = 255;
          gfx->end_b[7] = 255;
          gfx->end_r[8] = 255;
          gfx->end_g[8] = 255;
          gfx->end_b[8] = 255;
          { setpal_apply(self, param_1, param_2); return; }
        }
      }
      else {
        if (param_1 == 0x65) {
          gfx->start_r[0] = 38;
          gfx->start_g[0] = 7;
          gfx->start_b[0] = 7;
          gfx->start_r[1] = 48;
          remaining = 8;
          gfx->start_g[1] = 9;
          gfx->start_b[1] = 9;
          gfx->start_r[2] = 121;
          gfx->start_g[2] = 24;
          gfx->start_b[2] = 24;
          gfx->start_r[3] = 121;
          gfx->start_g[3] = 24;
          gfx->start_b[3] = 24;
          gfx->start_r[4] = 82;
          gfx->start_g[4] = 16;
          gfx->start_b[4] = 16;
          gfx->start_r[5] = 121;
          gfx->start_g[5] = 24;
          gfx->start_b[5] = 24;
          gfx->start_r[6] = 121;
          gfx->start_g[6] = 24;
          gfx->start_b[6] = 24;
          gfx->start_r[7] = 121;
          gfx->start_g[7] = 24;
          gfx->start_b[7] = 24;
          gfx->start_r[8] = 121;
          gfx->start_g[8] = 24;
          gfx->start_b[8] = 24;
          i = 0;
          do {
            gfx->end_g[i] = gfx->start_g[i];
            gfx->end_b[i] = gfx->start_b[i];
            gfx->end_r[i] = gfx->start_r[i];
            i = i + 1;
            remaining = remaining + -1;
          } while (remaining != 0);
          gfx->start_r[5] = 64;
          gfx->start_g[5] = 6;
          gfx->start_b[5] = 6;
          gfx->end_r[5] = 64;
          gfx->end_g[5] = 6;
          gfx->end_b[5] = 6;
          { setpal_apply(self, param_1, param_2); return; }
        }
        if (param_1 == 1000) {
          remaining = 8;
          i = 0;
          do {
            gfx->start_g[i] = gfx->light_g[i];
            gfx->start_b[i] = gfx->light_b[i];
            gfx->start_r[i] = gfx->light_r[i];
            i = i + 1;
            remaining = remaining + -1;
          } while (remaining != 0);
          { setpal_apply(self, param_1, param_2); return; }
        }
      }
    }
  }
  gfx->start_r[0] = 32;
  gfx->start_g[0] = 32;
  gfx->start_b[0] = 0;
  gfx->end_r[0] = 32;
  gfx->end_g[0] = 0;
  gfx->end_b[0] = 0;
  gfx->start_r[1] = 48;
  gfx->start_g[1] = 48;
  gfx->start_b[1] = 0;
  gfx->end_r[1] = 48;
  gfx->end_g[1] = 0;
  gfx->end_b[1] = 0;
  gfx->start_r[2] = 255;
  gfx->start_g[2] = 255;
  gfx->start_b[2] = 0;
  gfx->end_r[2] = 255;
  gfx->end_g[2] = 0;
  gfx->end_b[2] = 0;
  gfx->start_r[3] = 225;
  gfx->start_g[3] = 225;
  gfx->start_b[3] = 0;
  gfx->end_r[3] = 225;
  gfx->end_g[3] = 0;
  gfx->end_b[3] = 0;
  gfx->start_r[4] = 164;
  gfx->start_g[4] = 164;
  gfx->start_b[4] = 0;
  gfx->end_r[4] = 164;
  gfx->end_g[4] = 0;
  gfx->end_b[4] = 0;
  gfx->start_r[5] = 96;
  gfx->start_g[5] = 96;
  gfx->start_b[5] = 0;
  gfx->end_r[5] = 96;
  gfx->end_g[5] = 0;
  gfx->end_b[5] = 0;
  gfx->start_r[6] = 255;
  gfx->start_g[6] = 255;
  gfx->start_b[6] = 0;
  gfx->end_r[6] = 255;
  gfx->end_g[6] = 0;
  gfx->end_b[6] = 0;
  gfx->start_r[7] = 255;
  gfx->start_g[7] = 255;
  gfx->start_b[7] = 0;
  gfx->end_r[7] = 255;
  gfx->end_g[7] = 0;
  gfx->end_b[7] = 0;
  gfx->start_r[8] = 40;
  gfx->start_g[8] = 40;
  gfx->start_b[8] = 0;
  gfx->end_r[8] = 40;
  gfx->end_g[8] = 0;
  gfx->end_b[8] = 0;
  setpal_apply(self, param_1, param_2);   // fell through: no palette id matched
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


// Draw the "ending" collapsing shape: the front/back cap quads for the current
// side count, then one quad per active wall. Vertex indices are fixed slots in
// the transformed-geometry buffer that draw3dscene() filled.
static void graphicsclass_draw3dscene_ending_impl(char *self, char *param_1)
{
    gameclass *gc = (gameclass *)param_1;

  int sides = gc->start_divisor;
  if (sides == 4) {
    d3se_draw3dquad(self, param_1,  1, 2, 8, 7, 1);
    d3se_draw3dquad(self, param_1,  3, 0, 6, 9, 1);
    d3se_draw3dquad(self, param_1, 18,19,13,12, 2);
    d3se_draw3dquad(self, param_1, 19,20,14,13, 2);
    d3se_draw3dquad(self, param_1, 20,21,15,14, 2);
    d3se_draw3dquad(self, param_1, 21,18,12,15, 2);
  }
  else if (sides == 5) {
    d3se_draw3dquad(self, param_1,  1, 2, 8, 7, 1);
    d3se_draw3dquad(self, param_1,  3, 4,10, 9, 1);
    d3se_draw3dquad(self, param_1, 24,25,26,27, 8);
    d3se_draw3dquad(self, param_1, 18,19,13,12, 2);
    d3se_draw3dquad(self, param_1, 19,20,14,13, 2);
    d3se_draw3dquad(self, param_1, 20,21,15,14, 2);
    d3se_draw3dquad(self, param_1, 21,22,16,15, 2);
    d3se_draw3dquad(self, param_1, 22,18,12,16, 2);
  }
  else if (sides == 6) {
    d3se_draw3dquad(self, param_1,  1, 2, 8, 7, 1);
    d3se_draw3dquad(self, param_1,  3, 4,10, 9, 1);
    d3se_draw3dquad(self, param_1,  5, 0, 6,11, 1);
    d3se_draw3dquad(self, param_1, 18,19,13,12, 2);
    d3se_draw3dquad(self, param_1, 19,20,14,13, 2);
    d3se_draw3dquad(self, param_1, 20,21,15,14, 2);
    d3se_draw3dquad(self, param_1, 21,22,16,15, 2);
    d3se_draw3dquad(self, param_1, 22,23,17,16, 2);
    d3se_draw3dquad(self, param_1, 23,18,12,17, 2);
  }
  gc->field_542c = gc->field_5418 + gc->field_541c;
  for (int i = 0; i < gc->enemy_count; i++) {
    enemyclass &wall = gc->enemies[i];
    if (wall.distance < gc->visual_override_value &&
        wall.field0 < gc->start_divisor && wall.active != 0) {
      int base = gc->field_542c;
      int quad = i * 4;
      d3se_draw3dquad(self, param_1, base + quad, base + 1 + quad, base + 2 + quad,
                      base + 3 + quad, (i & 1) + 2);
    }
  }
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
    helpclass *help = (helpclass *)param_2;
    graphicsclass *gfx = (graphicsclass *)self;
    gameclass *gc = (gameclass *)param_1;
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
  int curAngle;             // current rotation angle (gameclass+0xec)
  int stepsLeft;            // countdown counter for the angle-chase loop
  int vertIdx;              // next output vertex slot index
  int prevAngleSlot;        // angle slot one step behind vertIdx in the chase loop
  int parityFlag;           // even/odd side toggle (gameclass+0x114)
  int wallAngle;            // start angle slot for the wall currently being drawn
  double depth;             // radial distance applied to cos/sin samples
  double ySample;           // scratch coordinate sample (sin/cos lookup or cached y)
  
  depth = DAT_007880c8;
  numSides = gc->start_divisor;
  gc->_pe[0] = 0;
  vertIdx = (int)(depth / ((double)numSides - gc->field_138));
  gc->_p_144[0] = vertIdx;
  if (gc->stage_transition_state == 1) {
    curAngle = gc->scene_rotation;
    parityFlag = (((gc->current_time / 45) * 45) / 45) % 2;
    gc->cursector = parityFlag;
    if (parityFlag == 1) {
      gc->field_124 = (vertIdx + curAngle) % 360;
    }
    else {
      gc->field_124 = curAngle;
    }
    if (0 < numSides) {
      curAngle = 0;  // reused here as the 0-based output vertex index for this ring
      while( true ) {
        numSides = gc->field_124;
        gc->field_120 = numSides;
        cosTable = *(long *)param_2;
        sinTable = *(long *)(&help->costable);
        gc->field_124 = (vertIdx + numSides) % 360;
        gc->setpoint(curAngle,
                            *(double *)(cosTable + (long)numSides * 8) *
                            (double)(gc->start_camera + gc->camera_offset),
                            (double)(gc->start_camera + gc->camera_offset) *
                            *(double *)(sinTable + (long)numSides * 8),0.0,1);
        numSides = gc->start_divisor;
        if (numSides <= curAngle + 1) break;
        vertIdx = gc->_p_144[0];
        curAngle = curAngle + 1;
      }
      parityFlag = gc->cursector;
      curAngle = gc->scene_rotation;
    }
    if (parityFlag == 1) {
      gc->field_124 = (gc->_p_144[0] + curAngle) % 360;
    }
    else {
      gc->field_124 = curAngle;
    }
    depth = DAT_00788148;
    if (0 < numSides) {
      vertIdx = 6;
      do {
        numSides = gc->field_124;
        gc->field_120 = numSides;
        ySample = *(double *)(*(long *)(&help->costable) + (long)numSides * 8);
        cosTable = *(long *)param_2;
        gc->field_124 = (gc->_p_144[0] + numSides) % 360;
        curAngle = vertIdx + 1;
        gc->setpoint(vertIdx,*(double *)(cosTable + (long)numSides * 8) * depth,
                            ySample * depth,0.0,1);
        numSides = gc->start_divisor;
        vertIdx = curAngle;
      } while (curAngle <= numSides + 5);
      parityFlag = gc->cursector;
      curAngle = gc->scene_rotation;
    }
    if (parityFlag == 1) {
      gc->field_124 = (gc->_p_144[0] + curAngle) % 360;
    }
    else {
      gc->field_124 = curAngle;
    }
    if (0 < numSides) {
      vertIdx = 0xc;
      do {
        numSides = gc->field_124;
        gc->field_120 = numSides;
        depth = (double)((gc->start_camera + gc->camera_offset) -
                         gc->_p_100[0]);
        cosTable = *(long *)param_2;
        sinTable = *(long *)(&help->costable);
        gc->field_124 = (gc->_p_144[0] + numSides) % 360;
        curAngle = vertIdx + 1;
        gc->setpoint(vertIdx,*(double *)(cosTable + (long)numSides * 8) * depth,
                            depth * *(double *)(sinTable + (long)numSides * 8),0.0,2);
        numSides = gc->start_divisor;
        vertIdx = curAngle;
      } while (curAngle <= numSides + 0xb);
      parityFlag = gc->cursector;
      curAngle = gc->scene_rotation;
    }
    if (parityFlag == 1) {
      gc->field_124 = (curAngle + gc->_p_144[0]) % 360;
    }
    else {
      gc->field_124 = curAngle;
    }
    if (numSides < 1) goto LAB_0044e9f8;
    vertIdx = 0x12;
    do {
      numSides = gc->field_124;
      gc->field_120 = numSides;
      cosTable = *(long *)param_2;
      sinTable = *(long *)(&help->costable);
      gc->field_124 = (gc->_p_144[0] + numSides) % 360;
      curAngle = vertIdx + 1;
      gc->setpoint(vertIdx,
                          *(double *)(cosTable + (long)numSides * 8) *
                          (double)(gc->start_camera + gc->camera_offset),
                          (double)(gc->start_camera + gc->camera_offset) *
                          *(double *)(sinTable + (long)numSides * 8),0.0,2);
      numSides = gc->start_divisor;
      vertIdx = curAngle;
    } while (curAngle <= numSides + 0x11);
    gc->field_5418 = 0x18;
    if (numSides != 5) goto LAB_0044d9bc;
LAB_0044e894:
    gc->setpoint(0x18,gc->geom_x[4],gc->geom_y[4],0.0
                        ,8);
    gc->setpoint(gc->field_5418 + 1,gc->geom_x[0],
                        gc->geom_y[0],0.0,8);
    gc->setpoint(gc->field_5418 + 2,gc->geom_x[6],
                        gc->geom_y[6],0.0,8);
    vertIdx = gc->field_5418;
    depth = gc->geom_x[10];
    ySample = gc->geom_y[10];
  }
  else {
    curAngle = gc->scene_rotation;
    gc->field_124 = curAngle;
    if (0 < numSides) {
      parityFlag = 0;
      while( true ) {
        gc->field_120 = curAngle;
        cosTable = *(long *)param_2;
        sinTable = *(long *)(&help->costable);
        gc->field_124 = (vertIdx + curAngle) % 360;
        gc->setpoint(parityFlag,
                            *(double *)(cosTable + (long)curAngle * 8) *
                            (double)(gc->start_camera + gc->camera_offset),
                            (double)(gc->start_camera + gc->camera_offset) *
                            *(double *)(sinTable + (long)curAngle * 8),0.0,1);
        numSides = gc->start_divisor;
        if (numSides <= parityFlag + 1) break;
        curAngle = gc->field_124;
        vertIdx = gc->_p_144[0];
        parityFlag = parityFlag + 1;
      }
      curAngle = gc->scene_rotation;
      gc->field_124 = curAngle;
      depth = DAT_00788148;
      if (0 < numSides) {
        vertIdx = 6;
        while( true ) {
          gc->field_120 = curAngle;
          ySample = *(double *)(*(long *)(&help->costable) + (long)curAngle * 8);
          cosTable = *(long *)param_2;
          gc->field_124 = (gc->_p_144[0] + curAngle) % 360;
          gc->setpoint(vertIdx,*(double *)(cosTable + (long)curAngle * 8) * depth,
                              ySample * depth,0.0,1);
          numSides = gc->start_divisor;
          if (numSides + 5 < vertIdx + 1) break;
          curAngle = gc->field_124;
          vertIdx = vertIdx + 1;
        }
        curAngle = gc->scene_rotation;
        gc->field_124 = curAngle;
        if (0 < numSides) {
          vertIdx = 0xc;
          while( true ) {
            gc->field_120 = curAngle;
            depth = (double)((gc->start_camera + gc->camera_offset) -
                             gc->_p_100[0]);
            cosTable = *(long *)param_2;
            sinTable = *(long *)(&help->costable);
            gc->field_124 = (gc->_p_144[0] + curAngle) % 360;
            gc->setpoint(vertIdx,*(double *)(cosTable + (long)curAngle * 8) * depth,
                                depth * *(double *)(sinTable + (long)curAngle * 8),0.0,2);
            numSides = gc->start_divisor;
            if (numSides + 0xb < vertIdx + 1) break;
            curAngle = gc->field_124;
            vertIdx = vertIdx + 1;
          }
          vertIdx = gc->scene_rotation;
          gc->field_124 = vertIdx;
          if (0 < numSides) {
            curAngle = 0x12;
            while( true ) {
              gc->field_120 = vertIdx;
              cosTable = *(long *)param_2;
              sinTable = *(long *)(&help->costable);
              gc->field_124 = (gc->_p_144[0] + vertIdx) % 360;
              gc->setpoint(curAngle,
                                  *(double *)(cosTable + (long)vertIdx * 8) *
                                  (double)(gc->start_camera + gc->camera_offset),
                                  (double)(gc->start_camera + gc->camera_offset) *
                                  *(double *)(sinTable + (long)vertIdx * 8),0.0,2);
              numSides = gc->start_divisor;
              if (numSides + 0x11 < curAngle + 1) break;
              vertIdx = gc->field_124;
              curAngle = curAngle + 1;
            }
            gc->field_5418 = 0x18;
            if (numSides == 5) goto LAB_0044e894;
            goto LAB_0044d9bc;
          }
          goto LAB_0044e9f8;
        }
      }
    }
    gc->field_124 = curAngle;
LAB_0044e9f8:
    gc->field_5418 = 0x18;
LAB_0044d9bc:
    vertIdx = 0x18;
    if (numSides != 3) goto LAB_0044d9cb;
    gc->_pe[0] = 4;
    gc->setpoint(0x18,gc->geom_x[2],gc->geom_y[2],0.0
                        ,8);
    gc->setpoint(gc->field_5418 + 1,gc->geom_x[0],
                        gc->geom_y[0],0.0,8);
    gc->setpoint(gc->field_5418 + 2,gc->geom_x[6],
                        gc->geom_y[6],0.0,8);
    vertIdx = gc->field_5418;
    depth = gc->geom_x[8];
    ySample = gc->geom_y[8];
  }
  gc->setpoint(vertIdx + 3,depth,ySample,0.0,8);
  vertIdx = gc->field_5418 + 4;
  gc->field_5418 = vertIdx;
LAB_0044d9cb:
  markerScale = DAT_00788150;
#ifdef PLAYAGON_PLAYDATE
  markerScale *= 1.4;   /* bigger player triangle — easier to read on the 400x240 1-bit LCD */
#endif
  curAngle = (gc->scene_rotation + gc->start_val_a) % 360;
  depth = (double)(gc->start_camera + gc->camera_offset + 0xe);
  parityFlag = (int)(*(double *)(*(long *)param_2 + (long)curAngle * 8) * depth);
  numSides = (int)(depth * *(double *)(*(long *)(&help->costable) + (long)curAngle * 8));
  curAngle = (curAngle + 360 + gc->_p1e[0] * -4) % 360;
  depth = *(double *)(*(long *)(&help->costable) + (long)curAngle * 8);
  ySample = *(double *)(*(long *)param_2 + (long)curAngle * 8);
  gc->field_120 = curAngle;
  gc->_p1d2[0] = parityFlag;
  gc->_p1d2[1] = numSides;
  curAngle = (curAngle + 0x78) % 360;
  gc->field_124 = curAngle;
  gc->_p_128[0] = (curAngle + 0x78) % 360;
  gc->setpoint(vertIdx,(double)parityFlag + ySample * markerScale,depth * markerScale + (double)numSides,
                      0.0,5);
  gc->setpoint(gc->field_5418 + 1,
                      (double)gc->_p1d2[0] +
                      *(double *)(*(long *)param_2 + (long)gc->field_124 * 8) * markerScale,
                      *(double *)(*(long *)(&help->costable) + (long)gc->field_124 * 8) *
                      markerScale + (double)gc->_p1d2[1],0.0,5);
  gc->setpoint(gc->field_5418 + 2,
                      (double)gc->_p1d2[0] +
                      *(double *)(*(long *)param_2 + (long)gc->_p_128[0] * 8) * markerScale,
                      *(double *)(*(long *)(&help->costable) + (long)gc->_p_128[0] * 8) *
                      markerScale + (double)gc->_p1d2[1],0.0,5);
  gc->setpoint(gc->field_5418 + 3,
                      (double)gc->_p1d2[0] +
                      *(double *)(*(long *)param_2 + (long)gc->field_120 * 8) * markerScale,
                      *(double *)(*(long *)(&help->costable) + (long)gc->field_120 * 8) *
                      markerScale + (double)gc->_p1d2[1],DAT_00788158,7);
  gc->setpoint(gc->field_5418 + 4,
                      (double)gc->_p1d2[0] +
                      *(double *)(*(long *)param_2 + (long)gc->field_124 * 8) * markerScale,
                      *(double *)(*(long *)(&help->costable) + (long)gc->field_124 * 8) *
                      markerScale + (double)gc->_p1d2[1],DAT_00788158,7);
  gc->setpoint(gc->field_5418 + 5,
                      (double)gc->_p1d2[0] +
                      markerScale * *(double *)(*(long *)param_2 + (long)gc->_p_128[0] * 8),
                      *(double *)(*(long *)(&help->costable) + (long)gc->_p_128[0] * 8) *
                      markerScale + (double)gc->_p1d2[1],DAT_00788158,7);
  level = *(unsigned int *)(&gc->start_pulse);
  gc->field_541c = 6;
  vertIdx = 6;
  if (0 < (int)level) {
    depth = (double)((int)level % 0xf + 10);
    gc->setpoint(gc->field_5418 + 6,
                        (double)gc->_p1d2[0] +
                        depth * *(double *)(*(long *)param_2 + (long)gc->field_120 * 8)
                        ,*(double *)
                          (*(long *)(&help->costable) + (long)gc->field_120 * 8) * depth
                         + (double)gc->_p1d2[1],0.0,(level & 1) + 6);
    depth = (double)(gc->start_pulse % 0xf + 10);
    gc->setpoint(gc->field_5418 + 7,
                        (double)gc->_p1d2[0] +
                        depth * *(double *)(*(long *)param_2 + (long)gc->field_124 * 8)
                        ,*(double *)
                          (*(long *)(&help->costable) + (long)gc->field_124 * 8) * depth
                         + (double)gc->_p1d2[1],0.0,gc->start_pulse % 2 + 6);
    depth = (double)(gc->start_pulse % 0xf + 10);
    gc->setpoint(gc->field_5418 + 8,
                        (double)gc->_p1d2[0] +
                        depth * *(double *)(*(long *)param_2 + (long)gc->_p_128[0] * 8)
                        ,*(double *)
                          (*(long *)(&help->costable) + (long)gc->_p_128[0] * 8) * depth
                         + (double)gc->_p1d2[1],0.0,gc->start_pulse % 2 + 6);
    depth = (double)(gc->start_pulse % 0xf + 2);
    gc->setpoint(gc->field_5418 + 9,
                        (double)gc->_p1d2[0] +
                        depth * *(double *)(*(long *)param_2 + (long)gc->field_120 * 8)
                        ,*(double *)
                          (*(long *)(&help->costable) + (long)gc->field_120 * 8) * depth
                         + (double)gc->_p1d2[1],0.0,gc->start_pulse % 2 + 6);
    depth = (double)(gc->start_pulse % 0xf + 2);
    gc->setpoint(gc->field_5418 + 10,
                        (double)gc->_p1d2[0] +
                        depth * *(double *)(*(long *)param_2 + (long)gc->field_124 * 8)
                        ,*(double *)
                          (*(long *)(&help->costable) + (long)gc->field_124 * 8) * depth
                         + (double)gc->_p1d2[1],0.0,gc->start_pulse % 2 + 6);
    depth = (double)(gc->start_pulse % 0xf + 2);
    gc->setpoint(gc->field_5418 + 0xb,
                        (double)gc->_p1d2[0] +
                        depth * *(double *)(*(long *)param_2 + (long)gc->_p_128[0] * 8)
                        ,*(double *)
                          (*(long *)(&help->costable) + (long)gc->_p_128[0] * 8) * depth
                         + (double)gc->_p1d2[1],0.0,gc->start_pulse % 2 + 6);
    gc->field_541c = 0xc;
    vertIdx = 0xc;
  }
  gc->field_542c = vertIdx + gc->field_5418;
  gc->cursector =
       gc->start_val_a / (360 / gc->start_divisor);
  vertIdx = gc->enemy_count;
  if (0 < vertIdx) {
    numSides = 0;  // reused here as the wall-array loop counter (and enemies[] index)
    do {
      curAngle = gc->enemies[numSides].distance;  // reused here as this wall's raw distance value
      if ((curAngle < gc->visual_override_value) && (gc->enemies[numSides].active != 0)) {
        wallAngle = gc->scene_rotation;
        parityFlag = gc->start_divisor;  // reused here as side count for the wallSide compare below
        gc->field_124 = wallAngle;
        wallSide = gc->enemies[numSides].field0;
        gfx->_pad0c[0] = wallSide;
        if (wallSide < parityFlag) {
          if (-1 < wallSide) {
            vertIdx = wallAngle;
            stepsLeft = wallSide;
            do {
              prevAngleSlot = vertIdx;
              stepsLeft = stepsLeft + -1;
              vertIdx = (gc->_p_144[0] + prevAngleSlot) % 360;
            } while (stepsLeft != -1);
            gc->field_124 = vertIdx;
            gc->field_120 = prevAngleSlot;
            gfx->_pad0c[0] = 0xffffffff;
          }
          if (wallSide == parityFlag + -1) {
            gc->field_124 = wallAngle;
          }
          else {
            wallAngle = gc->field_124;
          }
          vertIdx = 0;
          if (wallAngle + 1 != 360) {
            vertIdx = wallAngle + 1;
          }
          gc->field_124 = vertIdx;
          if (wallSide == gc->cursector) {
            vertIdx = numSides * 4;
            parityFlag = wallSide % 2 + 6;  // reused here as the color/edge index for setpoint()
            depth = (double)(curAngle / 5 + gc->start_camera + gc->camera_offset);
            gc->setpoint(gc->field_542c + vertIdx,
                                *(double *)(*(long *)param_2 + (long)gc->field_120 * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(&help->costable) +
                                                   (long)gc->field_120 * 8),0.0,parityFlag);
            depth = (double)(gc->enemies[numSides].distance / 5 +
                             gc->start_camera + gc->camera_offset);
            gc->setpoint(vertIdx + 1 + gc->field_542c,
                                *(double *)(*(long *)param_2 + (long)gc->field_124 * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(&help->costable) +
                                                   (long)gc->field_124 * 8),0.0,parityFlag);
            depth = (double)(gc->enemies[numSides].width / 5 +
                             gc->start_camera + gc->camera_offset +
                             gc->enemies[numSides].distance / 5);
            gc->setpoint(vertIdx + 2 + gc->field_542c,
                                *(double *)(*(long *)param_2 + (long)gc->field_124 * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(&help->costable) +
                                                   (long)gc->field_124 * 8),0.0,parityFlag);
            depth = (double)(gc->enemies[numSides].width / 5 +
                             gc->start_camera + gc->camera_offset +
                             gc->enemies[numSides].distance / 5);
            gc->setpoint(vertIdx + 3 + gc->field_542c,
                                *(double *)(*(long *)param_2 + (long)gc->field_120 * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(&help->costable) +
                                                   (long)gc->field_120 * 8),0.0,parityFlag);
          }
          else {
            vertIdx = numSides * 4;
            parityFlag = wallSide % 2 + 2;  // reused here as the color/edge index for setpoint()
            depth = (double)(curAngle / 5 + gc->start_camera + gc->camera_offset);
            gc->setpoint(gc->field_542c + vertIdx,
                                *(double *)(*(long *)param_2 + (long)gc->field_120 * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(&help->costable) +
                                                   (long)gc->field_120 * 8),0.0,parityFlag);
            depth = (double)(gc->enemies[numSides].distance / 5 +
                             gc->start_camera + gc->camera_offset);
            gc->setpoint(vertIdx + 1 + gc->field_542c,
                                *(double *)(*(long *)param_2 + (long)gc->field_124 * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(&help->costable) +
                                                   (long)gc->field_124 * 8),0.0,parityFlag);
            depth = (double)(gc->enemies[numSides].width / 5 +
                             gc->start_camera + gc->camera_offset +
                             gc->enemies[numSides].distance / 5);
            gc->setpoint(vertIdx + 2 + gc->field_542c,
                                *(double *)(*(long *)param_2 + (long)gc->field_124 * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(&help->costable) +
                                                   (long)gc->field_124 * 8),0.0,parityFlag);
            depth = (double)(gc->enemies[numSides].width / 5 +
                             gc->start_camera + gc->camera_offset +
                             gc->enemies[numSides].distance / 5);
            gc->setpoint(vertIdx + 3 + gc->field_542c,
                                *(double *)(*(long *)param_2 + (long)gc->field_120 * 8)
                                * depth,depth * *(double *)
                                                   (*(long *)(&help->costable) +
                                                   (long)gc->field_120 * 8),0.0,parityFlag);
          }
          vertIdx = gc->field_124;
          gc->field_124 = vertIdx + -1;
          if (vertIdx + -1 == -1) {
            gc->field_124 = 359;
          }
          vertIdx = gc->enemy_count;
        }
      }
      numSides = numSides + 1;
    } while (numSides < vertIdx);
  }
  gc->field_5424 = 0;
  gc->field_5420 = vertIdx << 2;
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
    helpclass *help = (helpclass *)param_2;
    graphicsclass *gfx = (graphicsclass *)self;
    gameclass *gc = (gameclass *)param_1;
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
  int stepsLeft;            // countdown counter for the angle-chase loop
  int prevAngleSlot;        // angle slot one step behind the chase value
  int vertIdx;              // next output vertex slot index
  int parityFlag;           // even/odd side toggle (gameclass+0x114)
  int numSides;             // side count of the polygon tunnel (gameclass+0xfc)
  double depth;             // radial distance applied to cos/sin samples
  double ySample;           // scratch coordinate sample (sin/cos lookup or cached y)
  
  depth = DAT_007880c8;
  numSides = gc->start_divisor;
  gc->_pe[0] = 0;
  vertIdx = (int)(depth / ((double)numSides - gc->field_138));
  gc->_p_144[0] = vertIdx;
  if (gc->stage_transition_state == 1) {
    curAngle = gc->scene_rotation;
    parityFlag = (((gc->_p_55b8[0] / 750) * 750) / 750) % 2;
    gc->cursector = parityFlag;
    if (parityFlag == 1) {
      gc->field_124 = (vertIdx + curAngle) % 360;
    }
    else {
      gc->field_124 = curAngle;
    }
    if (0 < numSides) {
      curAngle = 0;  // reused here as the 0-based output vertex index for this ring
      while( true ) {
        numSides = gc->field_124;
        gc->field_120 = numSides;
        cosTable = *(long *)param_2;
        sinTable = *(long *)(&help->costable);
        gc->field_124 = (vertIdx + numSides) % 360;
        gc->setpoint(curAngle,
                            *(double *)(cosTable + (long)numSides * 8) *
                            (double)(gc->start_camera + gc->camera_offset),
                            (double)(gc->start_camera + gc->camera_offset) *
                            *(double *)(sinTable + (long)numSides * 8),0.0,1);
        numSides = gc->start_divisor;
        if (numSides <= curAngle + 1) break;
        vertIdx = gc->_p_144[0];
        curAngle = curAngle + 1;
      }
      parityFlag = gc->cursector;
      curAngle = gc->scene_rotation;
    }
    if (parityFlag == 1) {
      gc->field_124 = (gc->_p_144[0] + curAngle) % 360;
    }
    else {
      gc->field_124 = curAngle;
    }
    depth = DAT_00788148;
    if (0 < numSides) {
      vertIdx = 6;
      do {
        numSides = gc->field_124;
        gc->field_120 = numSides;
        ySample = *(double *)(*(long *)(&help->costable) + (long)numSides * 8);
        cosTable = *(long *)param_2;
        gc->field_124 = (gc->_p_144[0] + numSides) % 360;
        curAngle = vertIdx + 1;
        gc->setpoint(vertIdx,*(double *)(cosTable + (long)numSides * 8) * depth,
                            ySample * depth,0.0,1);
        numSides = gc->start_divisor;
        vertIdx = curAngle;
      } while (curAngle <= numSides + 5);
      parityFlag = gc->cursector;
      curAngle = gc->scene_rotation;
    }
    if (parityFlag == 1) {
      gc->field_124 = (gc->_p_144[0] + curAngle) % 360;
    }
    else {
      gc->field_124 = curAngle;
    }
    if (0 < numSides) {
      vertIdx = 0xc;
      do {
        numSides = gc->field_124;
        gc->field_120 = numSides;
        depth = (double)((gc->start_camera + gc->camera_offset) -
                         gc->_p_100[0]);
        cosTable = *(long *)param_2;
        sinTable = *(long *)(&help->costable);
        gc->field_124 = (gc->_p_144[0] + numSides) % 360;
        curAngle = vertIdx + 1;
        gc->setpoint(vertIdx,*(double *)(cosTable + (long)numSides * 8) * depth,
                            depth * *(double *)(sinTable + (long)numSides * 8),0.0,2);
        numSides = gc->start_divisor;
        vertIdx = curAngle;
      } while (curAngle <= numSides + 0xb);
      parityFlag = gc->cursector;
      curAngle = gc->scene_rotation;
    }
    if (parityFlag == 1) {
      gc->field_124 = (curAngle + gc->_p_144[0]) % 360;
    }
    else {
      gc->field_124 = curAngle;
    }
    if (numSides < 1) goto LAB_0044f621;
    vertIdx = 0x12;
    do {
      numSides = gc->field_124;
      gc->field_120 = numSides;
      cosTable = *(long *)param_2;
      sinTable = *(long *)(&help->costable);
      gc->field_124 = (gc->_p_144[0] + numSides) % 360;
      curAngle = vertIdx + 1;
      gc->setpoint(vertIdx,
                          *(double *)(cosTable + (long)numSides * 8) *
                          (double)(gc->start_camera + gc->camera_offset),
                          (double)(gc->start_camera + gc->camera_offset) *
                          *(double *)(sinTable + (long)numSides * 8),0.0,2);
      numSides = gc->start_divisor;
      vertIdx = curAngle;
    } while (curAngle <= numSides + 0x11);
    gc->field_5418 = 0x18;
    if (numSides != 5) goto LAB_0044ede2;
LAB_0044f4b2:
    gc->setpoint(0x18,gc->geom_x[4],gc->geom_y[4],0.0
                        ,8);
    gc->setpoint(gc->field_5418 + 1,gc->geom_x[0],
                        gc->geom_y[0],0.0,8);
    gc->setpoint(gc->field_5418 + 2,gc->geom_x[6],
                        gc->geom_y[6],0.0,8);
    vertIdx = gc->field_5418;
    depth = gc->geom_x[10];
    ySample = gc->geom_y[10];
  }
  else {
    curAngle = gc->scene_rotation;
    gc->field_124 = curAngle;
    if (0 < numSides) {
      parityFlag = 0;
      while( true ) {
        gc->field_120 = curAngle;
        cosTable = *(long *)param_2;
        sinTable = *(long *)(&help->costable);
        gc->field_124 = (vertIdx + curAngle) % 360;
        gc->setpoint(parityFlag,
                            *(double *)(cosTable + (long)curAngle * 8) *
                            (double)(gc->start_camera + gc->camera_offset),
                            (double)(gc->start_camera + gc->camera_offset) *
                            *(double *)(sinTable + (long)curAngle * 8),0.0,1);
        numSides = gc->start_divisor;
        if (numSides <= parityFlag + 1) break;
        curAngle = gc->field_124;
        vertIdx = gc->_p_144[0];
        parityFlag = parityFlag + 1;
      }
      curAngle = gc->scene_rotation;
      gc->field_124 = curAngle;
      depth = DAT_00788148;
      if (0 < numSides) {
        vertIdx = 6;
        while( true ) {
          gc->field_120 = curAngle;
          ySample = *(double *)(*(long *)(&help->costable) + (long)curAngle * 8);
          cosTable = *(long *)param_2;
          gc->field_124 = (gc->_p_144[0] + curAngle) % 360;
          gc->setpoint(vertIdx,*(double *)(cosTable + (long)curAngle * 8) * depth,
                              ySample * depth,0.0,1);
          numSides = gc->start_divisor;
          if (numSides + 5 < vertIdx + 1) break;
          curAngle = gc->field_124;
          vertIdx = vertIdx + 1;
        }
        curAngle = gc->scene_rotation;
        gc->field_124 = curAngle;
        if (0 < numSides) {
          vertIdx = 0xc;
          while( true ) {
            gc->field_120 = curAngle;
            depth = (double)((gc->start_camera + gc->camera_offset) -
                             gc->_p_100[0]);
            cosTable = *(long *)param_2;
            sinTable = *(long *)(&help->costable);
            gc->field_124 = (gc->_p_144[0] + curAngle) % 360;
            gc->setpoint(vertIdx,*(double *)(cosTable + (long)curAngle * 8) * depth,
                                depth * *(double *)(sinTable + (long)curAngle * 8),0.0,2);
            numSides = gc->start_divisor;
            if (numSides + 0xb < vertIdx + 1) break;
            curAngle = gc->field_124;
            vertIdx = vertIdx + 1;
          }
          vertIdx = gc->scene_rotation;
          gc->field_124 = vertIdx;
          if (0 < numSides) {
            curAngle = 0x12;
            while( true ) {
              gc->field_120 = vertIdx;
              cosTable = *(long *)param_2;
              sinTable = *(long *)(&help->costable);
              gc->field_124 = (gc->_p_144[0] + vertIdx) % 360;
              gc->setpoint(curAngle,
                                  *(double *)(cosTable + (long)vertIdx * 8) *
                                  (double)(gc->start_camera + gc->camera_offset),
                                  (double)(gc->start_camera + gc->camera_offset) *
                                  *(double *)(sinTable + (long)vertIdx * 8),0.0,2);
              numSides = gc->start_divisor;
              if (numSides + 0x11 < curAngle + 1) break;
              vertIdx = gc->field_124;
              curAngle = curAngle + 1;
            }
            gc->field_5418 = 0x18;
            if (numSides == 5) goto LAB_0044f4b2;
            goto LAB_0044ede2;
          }
          goto LAB_0044f621;
        }
      }
    }
    gc->field_124 = curAngle;
LAB_0044f621:
    gc->field_5418 = 0x18;
LAB_0044ede2:
    vertIdx = 0x18;
    if (numSides != 3) goto LAB_0044edf0;
    gc->_pe[0] = 4;
    gc->setpoint(0x18,gc->geom_x[2],gc->geom_y[2],0.0
                        ,8);
    gc->setpoint(gc->field_5418 + 1,gc->geom_x[0],
                        gc->geom_y[0],0.0,8);
    gc->setpoint(gc->field_5418 + 2,gc->geom_x[6],
                        gc->geom_y[6],0.0,8);
    vertIdx = gc->field_5418;
    depth = gc->geom_x[8];
    ySample = gc->geom_y[8];
  }
  gc->setpoint(vertIdx + 3,depth,ySample,0.0,8);
  numSides = gc->start_divisor;
  vertIdx = gc->field_5418 + 4;
  gc->field_5418 = vertIdx;
LAB_0044edf0:
  gc->field_542c = vertIdx;
  gc->field_541c = 0;
  gc->cursector = gc->start_val_a / (360 / numSides);
  vertIdx = gc->enemy_count;
  if (0 < vertIdx) {
    numSides = 0;  // reused here as the wall-array loop counter
    do {
      curAngle = gc->enemies[numSides].distance;  // this wall's raw distance value
      if ((curAngle < gc->visual_override_value) && (gc->enemies[numSides].active != 0)) {
        parityFlag = gc->scene_rotation;  // reused here as curAngle for this wall
        sideCount = gc->start_divisor;
        gc->field_124 = parityFlag;
        wallSide = gc->enemies[numSides].field0;
        gfx->_pad0c[0] = wallSide;
        if (wallSide < sideCount) {
          if (-1 < wallSide) {
            vertIdx = parityFlag;
            stepsLeft = wallSide;
            do {
              prevAngleSlot = vertIdx;
              stepsLeft = stepsLeft + -1;
              vertIdx = (gc->_p_144[0] + prevAngleSlot) % 360;
            } while (stepsLeft != -1);
            gc->field_124 = vertIdx;
            gc->field_120 = prevAngleSlot;
            gfx->_pad0c[0] = 0xffffffff;
          }
          if (wallSide == sideCount + -1) {
            gc->field_124 = parityFlag;
          }
          parityFlag = curAngle >> 0x1f;  // reused here as sign bit for the near/far depth blend below
          curAngle = curAngle / 5 + parityFlag;
          vertIdx = curAngle - parityFlag;
          gc->field_118 = vertIdx;
          if (vertIdx < 0x2bd) {
            curAngle = (parityFlag - curAngle) + 700;
            gc->field_118 = curAngle;
            vertIdx = gc->enemies[numSides].width / 5;  // wall-band thickness = width/5. (The decompiler lost `wallPtr`: it cursors the distance field, so wallPtr+4 is the WIDTH, not distance — verified against orig wall-vertex radii: thickness is exactly width/5, giving thin bands not center-filling wedges.)
            gc->_p_11c[0] = vertIdx;
            if (curAngle < vertIdx) {
              gc->_p_11c[0] = curAngle;
              gc->field_118 = 0;
            }
            else {
              gc->field_118 = curAngle - vertIdx;
            }
          }
          else {
            gc->field_118 = 0;
            gc->_p_11c[0] = 0;
          }
          vertIdx = 0;
          if (gc->field_124 + 1 != 360) {
            vertIdx = gc->field_124 + 1;
          }
          gc->field_124 = vertIdx;
          if (wallSide == gc->cursector) {
            vertIdx = wallSide % 2 + 6;  // reused here as the color/edge index for setpoint()
          }
          else {
            vertIdx = wallSide % 2 + 2;  // reused here as the color/edge index for setpoint()
          }
          curAngle = numSides * 4;  // reused here as this wall's vertex-slot base index
          depth = (double)(gc->start_camera + gc->camera_offset +
                           gc->field_118);
          gc->setpoint(gc->field_542c + curAngle,
                              *(double *)(*(long *)param_2 + (long)gc->field_120 * 8) *
                              depth,depth * *(double *)
                                               (*(long *)(&help->costable) +
                                               (long)gc->field_120 * 8),0.0,vertIdx);
          depth = (double)(gc->start_camera + gc->camera_offset +
                           gc->field_118);
          gc->setpoint(curAngle + 1 + gc->field_542c,
                              *(double *)(*(long *)param_2 + (long)gc->field_124 * 8) *
                              depth,depth * *(double *)
                                               (*(long *)(&help->costable) +
                                               (long)gc->field_124 * 8),0.0,vertIdx);
          depth = (double)(gc->start_camera + gc->camera_offset +
                            gc->field_118 + gc->_p_11c[0]);
          gc->setpoint(curAngle + 2 + gc->field_542c,
                              *(double *)(*(long *)param_2 + (long)gc->field_124 * 8) *
                              depth,depth * *(double *)
                                               (*(long *)(&help->costable) +
                                               (long)gc->field_124 * 8),0.0,vertIdx);
          depth = (double)(gc->start_camera + gc->camera_offset +
                            gc->field_118 + gc->_p_11c[0]);
          gc->setpoint(curAngle + 3 + gc->field_542c,
                              *(double *)(*(long *)param_2 + (long)gc->field_120 * 8) *
                              depth,depth * *(double *)
                                               (*(long *)(&help->costable) +
                                               (long)gc->field_120 * 8),0.0,vertIdx);
          vertIdx = gc->field_124;
          gc->field_124 = vertIdx + -1;
          if (vertIdx + -1 == -1) {
            gc->field_124 = 359;
          }
          vertIdx = gc->enemy_count;
        }
      }
      numSides = numSides + 1;
    } while (numSides < vertIdx);
  }
  gc->field_5424 = 0;
  gc->field_5420 = vertIdx << 2;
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

    _pad8a[0] = 1;      // precache pending (gfx+0x1245c in the original layout)
    clearcache();
    if (game.fullscreen != 0) {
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
    if (fullscreen == 0) {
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
        texts[idx].draw((float)((double)((design_w - gfield_b0) - a) * sx -
                       (double)texts[idx].getWidth() + ox),
               (float)(6.0 * sy + oy));
    } else {
        texts[idx].draw((float)((design_w - gfield_b0) - a) - texts[idx].getWidth(),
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
        x += center_x - len(txt, 1) / 2;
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
        x += center_x - len(txt, size) / 2;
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

    int width  = design_w;
    int margin = gfield_b8;
    float origin = (float)((width - margin - len(timerstr, 2)) - 4);
    this->hud[2].x = origin;        // scratch @hud[2].x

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

graphicsclass::graphicsclass()
    : vcount(0),
      index_count(0),
      timer_val(-1),
      changepal_flag(0),
      changepal_val(0),
      field_29fc(0),
      field_2a10(0x3fdeaee8744b05f0LL),   // default aspect (~0.4823, double bits)
      fully_detached(0),
      batch(new ofxShapeBatchRenderer(SBR_TRIANGLE, 1000, 1)),
      hudint0(-1),
      hudint1(-1),
      hudint2(-1),
      flag14845(0) {
    for (int i = 0; i < 10; i++) {   // digit layout tables
        digit_a[i] = 0;
        digit_b[i] = -1;
    }
    _pad3[0] = 0;   // faithful: the original ctor zeroes this padding int too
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
// ===== end graphicsclass_initgfx.inl =====
// ===== graphicsclass_precache.inl (merged in place) =====
// Warm the text-texture cache: fill the gametext slots (@0x143a0, stride 8) with
// the widest example string for each HUD element and pre-render every one into
// its ofTexture (@0x12460) so later draws never re-rasterise mid-frame.
void graphicsclass::precache(helpclass &) {
    // Clear the "precache pending" guard that superhex::gamerender tests
    // (superhex+0x1e634 == graphicsclass+0x1245c in the original layout) so
    // precache runs exactly once; and reset the setgametext render gate
    // (+0x14844).
    _pad8a[0] = 0;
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
        // (re)allocate to fit — loadScreenData refuses oversized uploads,
        // and font sizes change with the graphics mode.
        if (!tex->bAllocated() || tex->getWidth() < (float)(w + 2) ||
            tex->getHeight() < (float)(h + 2))
            tex->allocate(w + 2, h + 2, GL_RGB);
        if (transformflag == 0)
            tex->loadScreenData(0, 0, w + 2, h + 2);
        else
            tex->loadScreenData((int)ox,
                                (int)oy, w + 2, h + 2);
    }

    // reset the timer origin (hud[2].x/.y, cf. updatetimer's "scratch @hud[2].x")
    // and build the base-10 place-value table 10^i for digit extraction.
    // BUGFIX: powers is int[10] (indices 0..9 cover every int digit; 10^10+
    // overflows int anyway). The original looped i<30, but powers[10..29] are
    // dead — writing them overran the array and, on the Playdate's tighter
    // object layout, corrupted the adjacent musicclass::beatdata vector (heap
    // crash the first time a level's music loads). Write only the 10 real ones.
    hud[2].x = 0.0f;
    hud[2].y = 0.0f;
    for (int i = 0; i < 10; i++)
        powers[i] = (int)powf(10.0f, (float)i);
    flag14844 = 0;
}
// ===== end graphicsclass_precache.inl =====
