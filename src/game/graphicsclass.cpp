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
#include "graphicsclass_setwindowsize.inl"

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
    if (*(reinterpret_cast<char *>(&g) + 0x14) != 0) {  // project through sx/sy + ox/oy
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
    char *g = reinterpret_cast<char *>(&gc);
    int state = *reinterpret_cast<int *>(g + 0xfc);

    if (state == 4) {
        draw3dquad(gc, 1, 2, 8, 7, 1);
        draw3dquad(gc, 3, 0, 6, 9, 1);
        draw3dquad(gc, 0x12, 0x13, 0xd, 0xc, 2);
        draw3dquad(gc, 0x13, 0x14, 0xe, 0xd, 2);
        draw3dquad(gc, 0x14, 0x15, 0xf, 0xe, 2);
        draw3dquad(gc, 0x15, 0x12, 0xc, 0xf, 2);
        state = *reinterpret_cast<int *>(g + 0xfc);
    } else if (state == 5) {
        draw3dquad(gc, 1, 2, 8, 7, 1);
        draw3dquad(gc, 3, 4, 10, 9, 1);
        draw3dquad(gc, 0x18, 0x19, 0x1a, 0x1b, 8);
        draw3dquad(gc, 0x12, 0x13, 0xd, 0xc, 2);
        draw3dquad(gc, 0x13, 0x14, 0xe, 0xd, 2);
        draw3dquad(gc, 0x14, 0x15, 0xf, 0xe, 2);
        draw3dquad(gc, 0x15, 0x16, 0x10, 0xf, 2);
        draw3dquad(gc, 0x16, 0x12, 0xc, 0x10, 2);
        state = *reinterpret_cast<int *>(g + 0xfc);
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
        state = *reinterpret_cast<int *>(g + 0xfc);
    }

    int wave_base = *reinterpret_cast<int *>(g + 0x5418);
    *reinterpret_cast<int *>(g + 0x542c) = *reinterpret_cast<int *>(g + 0x541c) + wave_base;
    *reinterpret_cast<int *>(g + 0x114) =
        *reinterpret_cast<int *>(g + 0x2884) / (0x168 / state);

    int enemy_count = *reinterpret_cast<int *>(g + 0x2860);
    if (enemy_count > 0) {
        for (int i = 0; i < enemy_count; i++) {
            char *e = g + 0x150 + i * 0x14;
            if (*reinterpret_cast<int *>(e + 4) < *reinterpret_cast<int *>(g + 0x538c) &&
                *reinterpret_cast<int *>(e) < *reinterpret_cast<int *>(g + 0xfc) &&
                *(e + 0x10) != 0) {
                int base = *reinterpret_cast<int *>(g + 0x542c) + i * 4;
                int colour = (*reinterpret_cast<int *>(e) == *reinterpret_cast<int *>(g + 0x114))
                                 ? (i & 1) + 6
                                 : (i & 1) + 2;
                draw3dquad(gc, base, base + 1, base + 2, base + 3, colour);
            }
        }
        wave_base = *reinterpret_cast<int *>(g + 0x5418);
    }
    *reinterpret_cast<int *>(g + 0x542c) = wave_base;

    if (*reinterpret_cast<int *>(g + 0xe4) != 0) {
        int b = *reinterpret_cast<int *>(g + 0x542c);
        draw3dquad(gc, b + 6, b + 7, b + 10, b + 9, 7);
        b = *reinterpret_cast<int *>(g + 0x542c);
        draw3dquad(gc, b + 7, b + 8, b + 0xb, b + 10, 7);
        b = *reinterpret_cast<int *>(g + 0x542c);
        draw3dquad(gc, b + 8, b + 6, b + 9, b + 0xb, 7);
        wave_base = *reinterpret_cast<int *>(g + 0x542c);
    }

    draw3dtriangle(gc, wave_base, wave_base + 1, wave_base + 2, 5);
    int b = *reinterpret_cast<int *>(g + 0x542c);
    draw3dtriangle(gc, b + 3, b + 4, b + 5, 7);
}

#include "graphicsclass_autopal.inl"
#include "graphicsclass_setpal.inl"
#include "graphicsclass_draw3dscene_ending.inl"
#include "graphicsclass_compose3dframe.inl"
#include "graphicsclass_compose3dframe_ending.inl"
#include "graphicsclass_updategraphicsmode.inl"
#include "graphicsclass_topleft.inl"
#include "graphicsclass_clearcache.inl"
#include "graphicsclass_clearbuffers.inl"
#include "graphicsclass_text.inl"
#include "graphicsclass_ctordtor.inl"
#include "graphicsclass_initgfx.inl"
#include "graphicsclass_precache.inl"
