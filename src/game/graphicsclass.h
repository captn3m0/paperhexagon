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
    int  gfield_0;                        // 0x0
    int  gfield_4;                        // 0x4
    int  gfield_8;                        // 0x8
    int  gfield_c;                        // 0xc
    int  gfield_10;                       // 0x10
    int  gfield_14;                       // 0x14
    int    winw;                          // 0x18 (setwindowsize)
    int    winh;                          // 0x1c
    double sx;                            // 0x20 scale
    double sy;                            // 0x28
    double ox;                            // 0x30 offset
    double oy;                            // 0x38
    char   transformflag;                 // 0x40 (scale/offset transform active)
    int    fontsizes[5];                  // 0x44 (five HUD font pixel sizes)
    char _pad0a0[0x6c - 0x58];            // 0x58
    int  gfield_6c;   int  gfield_70;   int  gfield_74;   int  gfield_78;   // 0x6c
    int  gfield_7c;   int  gfield_80;   int  gfield_84;   int  gfield_88;
    int  gfield_8c;   int  gfield_90;   int  gfield_94;   int  gfield_98;
    int  gfield_9c;   int  gfield_a0;   int  gfield_a4;   int  gfield_a8;
    int  gfield_ac;   int  gfield_b0;   int  gfield_b4;   int  gfield_b8;
    int  gfield_bc;   int  gfield_c0;   int  gfield_c4;   int  gfield_c8;
    int  gfield_cc;   int  gfield_d0;   int  gfield_d4;   int  gfield_d8;
    int  gfield_dc;   int  gfield_e0;   int  gfield_e4;   int  gfield_e8;
    int  gfield_ec;   int  gfield_f0;   int  gfield_f4;   int  gfield_f8;
    int  gfield_fc;   int  gfield_100;  int  gfield_104;  int  gfield_108;
    int  gfield_10c;  int  gfield_110;  int  gfield_114;  int  gfield_118;
    int  gfield_11c;  int  gfield_120;  int  gfield_124;  int  gfield_128;
    int  gfield_12c;  int  gfield_130;  int  gfield_134;                   // -> 0x138
    int _pad0a_138[(0x140 - 0x138)/4];       // 0x138 (double punned as int; C-cast)
    int  gfield_140;  int  gfield_144;  int  gfield_148;  int  gfield_14c; // 0x140
    int  gfield_150;  int  gfield_154;  int  gfield_158;  int  gfield_15c;
    int  gfield_160;  int  gfield_164;  int  gfield_168;  int  gfield_16c;
    int  gfield_170;  int  gfield_174;  int  gfield_178;  int  gfield_17c;
    int  gfield_180;                                                       // -> 0x184
    int   _pad0a[(0x2140 - 0x184)/4];        // 0x184
    std::string timerstr;                 // 0x2140
    int    timer_val;                     // 0x2148 (ctor: -1)
    int   _pad0b[(0x2170 - 0x214c)/4];
    ofTrueTypeFont fonts[5];              // 0x2170 (stride 0x168, ends 0x2878)
    int   _pad0c[(0x2884 - 0x2878)/4];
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
    int   _pad3[(0x29f8 - 0x29f4)/4];
    int    changepal_val;                 // 0x29f8
    char field_29fc;
    char _p_29fd[3];
    int field_2a00;
    int field_2a04;
    char   fully_detached;                // 0x2a08
    char _p_2a09[7];
    long field_2a10;
    char _p_2a18[8];
    double field_2a20;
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
    int    field_146c0;                   // 0x146c0 (precache: NEW RECORD slot markers)
    int    field_146c4;                   // 0x146c4
    int    digit_a[10];                   // 0x146c8 (ctor body: 0)
    int    digit_b[10];                   // 0x146f0 (ctor body: -1)
    int    timer_ndigits;                 // 0x14718 (updatetimer digit count)
    int    powers[10];                    // 0x1471c (1, 10, 100, ... for digit extraction)
    char   _pad9[0x147e4 - 0x14744];
    int    hudint0;                       // 0x147e4 (ctor body: -1)
    int    hudint1;                       // 0x147e8
    int    hudint2;                       // 0x147ec
    ofRectangle rect;                     // 0x147f0 (0x30 bytes, ends 0x14820)
    ofPoint hud[3];                       // 0x14820 (vertex staging, ends 0x14844)
    char   flag14844;                     // 0x14844 (setgametext one-shot gate)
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
typedef char _gfx_chk_g6c[(__builtin_offsetof(graphicsclass, gfield_6c) == 0x6c) ? 1 : -1];
typedef char _gfx_chk_g180[(__builtin_offsetof(graphicsclass, gfield_180) == 0x180) ? 1 : -1];
typedef char _gfx_chk_g14[(__builtin_offsetof(graphicsclass, gfield_14) == 0x14) ? 1 : -1];
typedef char _gfx_chk_timer[(__builtin_offsetof(graphicsclass, timerstr) == 0x2140) ? 1 : -1];
typedef char _gfx_chk_font[(__builtin_offsetof(graphicsclass, fonts) == 0x2170) ? 1 : -1];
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
