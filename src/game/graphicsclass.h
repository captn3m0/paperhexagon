// Reconstructed declaration of Super Hexagon's `graphicsclass`.
//
// Field offsets come from the disassembly (cross-checked against ../SuperHexagonRE).
// Members are placed with explicit padding (offset arithmetic in the array sizes)
// so each lands at its exact offset; the harness diff catches any mistake. No
// vtable is modelled yet.
//
// The nontrivial members (timer string, 5 fonts, 3 ofTexture arrays, 100
// gametext strings, rect) are REAL members: the original ctor/dtor construct
// and destroy them implicitly (with EH cleanup landing pads and virtual array
// destruction) — placement-new reconstructions can never byte-match that.
// Declaration order is proven by the ctor's construction order and the dtor's
// reverse order.
#ifndef PLAYAGON_GRAPHICSCLASS_H
#define PLAYAGON_GRAPHICSCLASS_H

#include <string>
#include "ofMain.h"
#include "ofxShapeBatchRenderer.h"

class gameclass;
class helpclass;
class deviceclass;

class graphicsclass {
public:
    graphicsclass();
    ~graphicsclass();
    char   _pad0[0x18];
    int    winw;                          // 0x18 (setwindowsize)
    int    winh;                          // 0x1c
    double sx;                            // 0x20 scale
    double sy;                            // 0x28
    double ox;                            // 0x30 offset
    double oy;                            // 0x38
    char   transformflag;                 // 0x40 (scale/offset transform active)
    int    fontsizes[5];                  // 0x44 (five HUD font pixel sizes)
    char   _pad0a[0x2140 - 0x58];
    std::string timerstr;                 // 0x2140
    int    timer_val;                     // 0x2148 (ctor: -1)
    char   _pad0b[0x2170 - 0x214c];
    ofTrueTypeFont font0;                 // 0x2170 (stride 0x168)
    ofTrueTypeFont font1;                 // 0x22d8
    ofTrueTypeFont font2;                 // 0x2440
    ofTrueTypeFont font3;                 // 0x25a8
    ofTrueTypeFont font4;                 // 0x2710 (ends 0x2878)
    char   _pad0c[0x2884 - 0x2878];
    char   attached;                      // 0x2884
    char   _pad1[0x2888 - 0x2885];
    int    start_r[10];                   // 0x2888
    int    start_g[10];                   // 0x28b0
    int    start_b[10];                   // 0x28d8
    int    end_r[10];                     // 0x2900
    int    end_g[10];                     // 0x2928
    int    end_b[10];                     // 0x2950
    int    light_r[10];                   // 0x2978
    int    light_g[10];                   // 0x29a0
    int    light_b[10];                   // 0x29c8
    int    changepal_flag;                // 0x29f0
    char   _pad3[0x29f8 - 0x29f4];
    int    changepal_val;                 // 0x29f8
    char   _pad4[0x2a08 - 0x29fc];
    char   fully_detached;                // 0x2a08
    char   _pad4b[0x2a28 - 0x2a09];
    int    vdata[3000];                   // 0x2a28 (vertex attribute buffer, ends 0x5908)
    double verts[1500];                   // 0x5908 (vertex position buffer, ends 0x87e8)
    int    vcount;                        // 0x87e8 (running vertex counter)
    int    index_count;                   // 0x87ec (running index counter)
    int    vindex[5000];                  // 0x87f0 (per-slot base offsets, ends 0xd610)
    int    index_map[5000];               // 0xd610 (ends 0x12430)
    ofxShapeBatchRenderer *batch;         // 0x12430 (heap; leaked by the original dtor)
    ofPoint tri[3];                       // 0x12438 (vertex staging for addTriangle;
                                          // default ctors give the ctor's 9 zero stores)
    char   _pad8a[0x12460 - 0x1245c];
    ofTexture texts[30];                  // 0x12460 (small-text cache, stride 0x50)
    ofTexture glyphs[60];                 // 0x12dc0 (glyph cache)
    ofTexture bigtexts[10];               // 0x14080 (big-text cache)
    std::string gametext[100];            // 0x143a0 (ends 0x146c0)
    char   _pad8b[0x146c8 - 0x146c0];
    int    digit_a[10];                   // 0x146c8 (ctor body: 0)
    int    digit_b[10];                   // 0x146f0 (ctor body: -1)
    char   _pad8c[0x1471c - 0x14718];
    int    powers[10];                    // 0x1471c (1, 10, 100, ... for digit extraction)
    char   _pad9[0x147e4 - 0x14744];
    int    hudint0;                       // 0x147e4 (ctor body: -1)
    int    hudint1;                       // 0x147e8
    int    hudint2;                       // 0x147ec
    ofRectangle rect;                     // 0x147f0 (0x30 bytes, ends 0x14820)
    ofPoint hud[3];                       // 0x14820 (vertex staging, ends 0x14844)
    char   _pad9a;                        // 0x14844
    char   flag14845;                     // 0x14845 (ctor body: 0)
    char   _pad10[2];                     // -> 0x14848

    // pure converters
    double getcoorx(int);
    double getcoory(int);
    double toN(int);
    int    nthdigit(int value, int n);

    // attach/detach flags + palette setters
    void detach();
    void fulldetach();
    void fullattach();
    void changepal(int);
    void setpal(int, bool);
    void clearbuffers();
    void setstartpal(int i, int r, int g, int b);
    void setendpal(int i, int r, int g, int b);
    void setendpal_checklimit(int i, int r, int g, int b);
    void setindex(int i, int a, int b, int c);
    void draw3dtriangle(gameclass&, int, int, int, int);
    void draw3dquad(gameclass&, int, int, int, int, int, int = 0);
    void draw3dscene(gameclass&);
    void draw3dscene_ending(gameclass&);
    void compose3dframe(gameclass&, helpclass&);
    void compose3dframe_ending(gameclass&, helpclass&);
    void attach();
    void flashlight();
    void setcurrentpal(int i, int light);
    void updatepal(int light);
    void brightendpal();
    void setgbendpal(int, int, int, int, int, int, int, int, int, int, int, int);
    void setgbpal(int, int, int, int, int, int, int, int, int, int, int, int);
    void autopal(bool complete);
    void setcompletepal_end(int, int, int, int, int, int, int, int, int);
    void setcompletepal_start(int, int, int, int, int, int, int, int, int);
    void initgfx(deviceclass&);
    void initfont();
    void init(deviceclass&);
    void addindex(int a, int b, int c);
    void setvertex(int i, int a, int b, int c, int d, int e, int f);
    void addvertex(int a, int b, int c, int d, int e, int f);

    // no-op stubs on this build
    void addimage();
    void drawimage(int, int, int, bool);
    void compose3dframe_descend(gameclass&);
    void clearcache();
    void updategraphicsmode(gameclass&, bool);
    void setwindowsize(deviceclass&, int, int, int);
    void updatetopleft(int, int);
    void updatebigtopleft(int, int);
    void updatetopright(int, int);
    void updatetimer(int);
    void precache(helpclass&);
    int  len(std::string, int);
    int  len_texture(std::string, int);
    int  hig(std::string, int);
    void print(int, int, std::string, int, int, int, bool);
    void bigprint(int, int, std::string, int, int, int, bool, int);
    void rprint(int, int, std::string, int, int, int);
    void rbigprint(int, int, std::string, int, int, int, bool, int);
    void setgametext(int, std::string);
};

// layout proof (gnu++98-safe compile-time asserts)
typedef char _gfx_chk_timer[(__builtin_offsetof(graphicsclass, timerstr) == 0x2140) ? 1 : -1];
typedef char _gfx_chk_font[(__builtin_offsetof(graphicsclass, font1) == 0x22d8) ? 1 : -1];
typedef char _gfx_chk_texts[(__builtin_offsetof(graphicsclass, texts) == 0x12460) ? 1 : -1];
typedef char _gfx_chk_glyph[(__builtin_offsetof(graphicsclass, glyphs) == 0x12dc0) ? 1 : -1];
typedef char _gfx_chk_bigt[(__builtin_offsetof(graphicsclass, bigtexts) == 0x14080) ? 1 : -1];
typedef char _gfx_chk_gt[(__builtin_offsetof(graphicsclass, gametext) == 0x143a0) ? 1 : -1];
typedef char _gfx_chk_rect[(__builtin_offsetof(graphicsclass, rect) == 0x147f0) ? 1 : -1];
typedef char _gfx_chk_size[(sizeof(graphicsclass) == 0x14848) ? 1 : -1];
typedef char _gfx_chk_tri[(__builtin_offsetof(graphicsclass, tri) == 0x12438) ? 1 : -1];
typedef char _gfx_chk_hud[(__builtin_offsetof(graphicsclass, hud) == 0x14820) ? 1 : -1];
typedef char _gfx_chk_flag[(__builtin_offsetof(graphicsclass, flag14845) == 0x14845) ? 1 : -1];

#endif  // PLAYAGON_GRAPHICSCLASS_H
