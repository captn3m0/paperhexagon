// graphicsclass::initgfx — palette/geometry init, split out of graphicsclass.cpp
#include "graphicsclass.h"
#include "ofMain.h"
#include "ofxShapeBatchRenderer.h"
#include "gameclass.h"
#include "deviceclass.h"
#include "helpclass.h"
#include <iostream>
#include <new>
#include <string>
#include <cmath>


// DAT_ rodata constants used by initgfx (guarded copies; defined in graphicsclass.cpp too).
#ifndef DAT_007880b8
#define DAT_007880b8 (5.0)
#endif
#ifndef DAT_00788128
#define DAT_00788128 (1.6)
#endif
#ifndef DAT_00788130
#define DAT_00788130 (0.5)
#endif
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

void graphicsclass::initgfx(deviceclass &param_1_ref)

{
  char *self = (char *)this;
  char *param_1 = (char *)&param_1_ref;
    deviceclass *devp = (deviceclass *)param_1;
    graphicsclass *gfx = (graphicsclass *)self;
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

  devicemode = devp->devicemode;
  mode = devp->deviceparam;
  gfx->fontsizes[0] = 0;
  gfx->fontsizes[1] = 0;
  gfx->fontsizes[2] = 0;
  gfx->fontsizes[3] = 0;
  gfx->field_2a00 = devicemode;
  gfx->field_2a04 = mode;
  i = 0;
  gfx->fontsizes[4] = 0;
  do {
    *(int *)((char *)(&gfx->gfield_6c) + (i)) = 0;
    i = i + 4;
  } while (i != 400);
  i = 0;
  do {
    *(int *)((char *)(&gfx->_pad0a[0]) + (i * 4) + 0x78) = (int)i;
    i = i + 1;
  } while (i != 1000);
  i = 0;
  do {
    *(int *)((char *)(&gfx->_pad0a[0]) + (i * 4) + 0x1018) = (int)i;
    dVar16 = DAT_00788320;
    i = i + 1;
  } while (i != 1000);
  if (mode == 0) {
    gfx->design_w = 0x300;
    gfx->design_h = 0x1e0;
    gfx->center_x = 0x180;
    gfx->center_y = 0xf0;
    gfx->gfield_10 = 0x300;
    gfx->gfield_14 = 0x1e0;
    gfx->fontsizes[0] = 0xc;
    gfx->fontsizes[1] = 0x19;
    gfx->fontsizes[2] = 0x26;
    gfx->fontsizes[3] = 0x33;
    gfx->fontsizes[4] = 0x3a;
    gfx->gfield_6c = 0x1e;
    gfx->gfield_70 = 0x50;
    gfx->gfield_74 = 0x4b;
    gfx->gfield_78 = 200;
    gfx->gfield_7c = 0x96;
    gfx->gfield_80 = 0x32;
    gfx->gfield_84 = 0x19;
    gfx->gfield_88 = 0xb4;
    gfx->gfield_8c = 200;
    gfx->gfield_90 = 400;
    gfx->gfield_94 = 1;
    gfx->gfield_98 = 0x81;
    gfx->gfield_9c = 0xea;
    gfx->gfield_a0 = 0x14e;
    gfx->gfield_a4 = 0x65;
    gfx->gfield_a8 = 0xd3;
    gfx->gfield_ac = 0x137;
    gfx->gfield_b0 = 0x85;
    gfx->gfield_b4 = 0x32;
    gfx->gfield_b8 = 0x37;
    gfx->gfield_bc = 0x12;
    gfx->gfield_c0 = 0x23;
    gfx->gfield_c4 = 0x15f;
    gfx->gfield_c8 = 0x176;
    gfx->gfield_cc = 0x48;
    gfx->gfield_d0 = 0xb4;
    gfx->gfield_d4 = 0x10e;
    gfx->gfield_d8 = 0x2d;
    gfx->gfield_dc = 0x140;
    gfx->gfield_e0 = 0xa2;
    gfx->gfield_e4 = 300;
    gfx->gfield_e8 = 0xfc;
    gfx->gfield_ec = 0xf2;
    gfx->gfield_f0 = 0xc3;
    gfx->gfield_f4 = 0x19;
    gfx->gfield_f8 = 0;
    gfx->gfield_fc = 0;
    gfx->gfield_100 = 5;
    gfx->gfield_104 = 0;
    gfx->gfield_108 = 0x7c;
    gfx->gfield_10c = 0xd2;
    gfx->gfield_110 = 0x140;
    gfx->gfield_114 = 0x82;
    gfx->gfield_118 = 0;
    gfx->gfield_11c = 0;
    gfx->gfield_120 = 0;
    gfx->gfield_124 = 5;
    gfx->gfield_128 = 2;
    gfx->gfield_12c = 2;
    gfx->gfield_130 = 0x16;
    gfx->gfield_134 = 1;
    gfx->_pad0a_138[0] = 0x46;
    gfx->_pad0a_138[1] = 3;
    gfx->gfield_140 = 0;
    gfx->gfield_144 = 10;
    gfx->gfield_148 = 0xb4;
    gfx->gfield_14c = 0xdc;
    gfx->gfield_150 = 0xfa;
    gfx->gfield_154 = 0x32;
    gfx->gfield_158 = 0x8c;
    gfx->gfield_15c = 0xe6;
    gfx->gfield_160 = 0x12;
    gfx->gfield_164 = 0x2d;
    gfx->gfield_168 = 0x14;
    gfx->gfield_16c = 0x6e;
    gfx->gfield_170 = 0x3c;
    gfx->gfield_174 = 0x23;
    gfx->gfield_178 = 0x14;
    gfx->gfield_17c = 0;
    gfx->gfield_180 = 0x80;
  }
  else if (mode == 1) {
    gfx->design_w = 0x1e0;
    gfx->design_h = 0x140;
    gfx->center_x = 0xf0;
    gfx->center_y = 0xa0;
    gfx->gfield_10 = 0x1e0;
    gfx->gfield_14 = 0x140;
    gfx->fontsizes[0] = 0xb;
    gfx->fontsizes[1] = 0x14;
    gfx->fontsizes[2] = 0x20;
    gfx->fontsizes[3] = 0x20;
    gfx->fontsizes[4] = 0x2c;
    gfx->gfield_6c = 0x13;
    gfx->gfield_70 = 0x32;
    gfx->gfield_74 = 0x2f;
    gfx->gfield_78 = 0x82;
    gfx->gfield_7c = 100;
    gfx->gfield_80 = 0x20;
    gfx->gfield_84 = 0x10;
    gfx->gfield_88 = 0x70;
    gfx->gfield_8c = 0x7d;
    gfx->gfield_90 = 0x104;
    gfx->gfield_94 = 1;
    gfx->gfield_98 = 0x4e;
    gfx->gfield_9c = 0x92;
    gfx->gfield_a0 = 0xda;
    gfx->gfield_a4 = 0x3c;
    gfx->gfield_a8 = 0x83;
    gfx->gfield_ac = 0xcc;
    gfx->gfield_b0 = 0x53;
    gfx->gfield_b4 = 0x22;
    gfx->gfield_b8 = 0x22;
    gfx->gfield_bc = 10;
    gfx->gfield_c0 = 0x16;
    gfx->gfield_c4 = 0xf9;
    gfx->gfield_c8 = 0x108;
    gfx->gfield_cc = 0x30;
    gfx->gfield_d0 = 0x70;
    gfx->gfield_d4 = 0xa9;
    gfx->gfield_d8 = 0x1b;
    gfx->gfield_dc = 0xcd;
    gfx->gfield_e0 = 0x6c;
    gfx->gfield_e4 = 200;
    gfx->gfield_e8 = 0xa8;
    gfx->gfield_ec = 0xa1;
    gfx->gfield_f0 = 0x82;
    gfx->gfield_f4 = 0x10;
    gfx->gfield_f8 = 0xffffff88;
    gfx->gfield_fc = 0xffffff88;
    gfx->gfield_100 = 1;
    gfx->gfield_104 = 0xfffffff1;
    gfx->gfield_108 = 0x57;
    gfx->gfield_10c = 0x8c;
    gfx->gfield_110 = 0xd4;
    gfx->gfield_114 = 0x5a;
    gfx->gfield_118 = 3;
    gfx->gfield_11c = 0x50;
    gfx->gfield_120 = 0x17;
    gfx->gfield_124 = 3;
    gfx->gfield_128 = 2;
    gfx->gfield_12c = 2;
    gfx->gfield_130 = 0x16;
    gfx->gfield_134 = 1;
    gfx->_pad0a_138[0] = 0x46;
    gfx->_pad0a_138[1] = 3;
    gfx->gfield_140 = 0;
    gfx->gfield_144 = 0;
    gfx->gfield_148 = 0x78;
    gfx->gfield_14c = 0x8c;
    gfx->gfield_150 = 0x9b;
    gfx->gfield_154 = 0x2d;
    gfx->gfield_158 = 100;
    gfx->gfield_15c = 0x9b;
    gfx->gfield_160 = 9;
    gfx->gfield_164 = 0x19;
    gfx->gfield_168 = 10;
    gfx->gfield_16c = 0x40;
    gfx->gfield_170 = 0x28;
    gfx->gfield_174 = 0x18;
    gfx->gfield_178 = 0x14;
    gfx->gfield_17c = 5;
    gfx->gfield_180 = 0x40;
  }
  else if (mode == 2) {
    gfx->design_w = 0x3c0;
    gfx->design_h = 0x280;
    gfx->center_x = 0x1e0;
    gfx->center_y = 0x140;
    gfx->gfield_10 = 0x3c0;
    gfx->gfield_14 = 0x280;
    gfx->fontsizes[0] = 0x16;
    gfx->fontsizes[1] = 0x28;
    gfx->fontsizes[2] = 0x40;
    gfx->fontsizes[3] = 0x40;
    gfx->fontsizes[4] = 0x58;
    gfx->gfield_6c = 0x26;
    gfx->gfield_70 = 100;
    gfx->gfield_74 = 0x5f;
    gfx->gfield_78 = 0xfa;
    gfx->gfield_7c = 0xdc;
    gfx->gfield_80 = 0x41;
    gfx->gfield_84 = 0x21;
    gfx->gfield_88 = 0xe1;
    gfx->gfield_8c = 0xfa;
    gfx->gfield_90 = 0x208;
    gfx->gfield_94 = 2;
    gfx->gfield_98 = 0x9c;
    gfx->gfield_9c = 0x124;
    gfx->gfield_a0 = 0x1a1;
    gfx->gfield_a4 = 0x79;
    gfx->gfield_a8 = 0x107;
    gfx->gfield_ac = 0x184;
    gfx->gfield_b0 = 0xa6;
    gfx->gfield_b4 = 0x3a;
    gfx->gfield_b8 = 0x44;
    gfx->gfield_bc = 0x14;
    gfx->gfield_c0 = 0x2c;
    gfx->gfield_c4 = 0x1b7;
    gfx->gfield_c8 = 0x1d4;
    gfx->gfield_cc = 0x60;
    gfx->gfield_d0 = 0xe1;
    gfx->gfield_d4 = 0x152;
    gfx->gfield_d8 = 0x36;
    gfx->gfield_dc = 0x19a;
    gfx->gfield_e0 = 0xd8;
    gfx->gfield_e4 = 400;
    gfx->gfield_e8 = 0x150;
    gfx->gfield_ec = 0x142;
    gfx->gfield_f0 = 0x104;
    gfx->gfield_f4 = 0x20;
    gfx->gfield_f8 = 0x50;
    gfx->gfield_fc = 0x1e;
    gfx->gfield_100 = 3;
    gfx->gfield_104 = 0x28;
    gfx->gfield_108 = 0xae;
    gfx->gfield_10c = 0x118;
    gfx->gfield_110 = 0x1a9;
    gfx->gfield_114 = 0x8c;
    gfx->gfield_118 = 0;
    gfx->gfield_11c = 0;
    gfx->gfield_120 = 0;
    gfx->gfield_124 = 5;
    gfx->gfield_128 = 2;
    gfx->gfield_12c = 2;
    gfx->gfield_130 = 0x16;
    gfx->gfield_134 = 1;
    gfx->_pad0a_138[0] = 0x46;
    gfx->_pad0a_138[1] = 3;
    gfx->gfield_140 = 0;
    gfx->gfield_144 = 0;
    gfx->gfield_148 = 0xf0;
    gfx->gfield_14c = 0x118;
    gfx->gfield_150 = 0x136;
    gfx->gfield_154 = 0x5a;
    gfx->gfield_158 = 0xeb;
    gfx->gfield_15c = 0x168;
    gfx->gfield_160 = 0x12;
    gfx->gfield_164 = 0x32;
    gfx->gfield_168 = 0x14;
    gfx->gfield_16c = 0x8c;
    gfx->gfield_170 = 0x50;
    gfx->gfield_174 = 0x23;
    gfx->gfield_178 = 0;
    gfx->gfield_17c = 0;
    gfx->gfield_180 = 0x80;
  }
  else if (mode == 5) {
    gfx->design_w = 0x238;
    gfx->design_h = 0x140;
    gfx->center_x = 0x11c;
    gfx->center_y = 0xa0;
    gfx->gfield_10 = 0x238;
    gfx->gfield_14 = 0x140;
    gfx->fontsizes[0] = 0xb;
    gfx->fontsizes[1] = 0x14;
    gfx->fontsizes[2] = 0x20;
    gfx->fontsizes[3] = 0x20;
    gfx->fontsizes[4] = 0x2c;
    gfx->gfield_6c = 0x13;
    gfx->gfield_70 = 0x32;
    gfx->gfield_74 = 0x2f;
    gfx->gfield_78 = 0x82;
    gfx->gfield_7c = 100;
    gfx->gfield_80 = 0x20;
    gfx->gfield_84 = 0x10;
    gfx->gfield_88 = 0x70;
    gfx->gfield_8c = 0x7d;
    gfx->gfield_90 = 0x104;
    gfx->gfield_94 = 1;
    gfx->gfield_98 = 0x4e;
    gfx->gfield_9c = 0x92;
    gfx->gfield_a0 = 0xda;
    gfx->gfield_a4 = 0x3c;
    gfx->gfield_a8 = 0x83;
    gfx->gfield_ac = 0xcc;
    gfx->gfield_b0 = 0x53;
    gfx->gfield_b4 = 0x22;
    gfx->gfield_b8 = 0x22;
    gfx->gfield_bc = 10;
    gfx->gfield_c0 = 0x16;
    gfx->gfield_c4 = 0xf9;
    gfx->gfield_c8 = 0x108;
    gfx->gfield_cc = 0x30;
    gfx->gfield_d0 = 0x70;
    gfx->gfield_d4 = 0xa9;
    gfx->gfield_d8 = 0x1b;
    gfx->gfield_dc = 0xcd;
    gfx->gfield_e0 = 0x6c;
    gfx->gfield_e4 = 200;
    gfx->gfield_e8 = 0xa8;
    gfx->gfield_ec = 0xa1;
    gfx->gfield_f0 = 0x82;
    gfx->gfield_f4 = 0x10;
    gfx->gfield_f8 = 0xffffff88;
    gfx->gfield_fc = 0xffffff88;
    gfx->gfield_100 = 1;
    gfx->gfield_104 = 0xfffffff1;
    gfx->gfield_108 = 0x57;
    gfx->gfield_10c = 0x8c;
    gfx->gfield_110 = 0xd4;
    gfx->gfield_114 = 0x5a;
    gfx->gfield_118 = 3;
    gfx->gfield_11c = 0x50;
    gfx->gfield_120 = 0x17;
    gfx->gfield_124 = 3;
    gfx->gfield_128 = 2;
    gfx->gfield_12c = 2;
    gfx->gfield_130 = 0x16;
    gfx->gfield_134 = 1;
    gfx->_pad0a_138[0] = 0x46;
    gfx->_pad0a_138[1] = 3;
    gfx->gfield_140 = 0;
    gfx->gfield_144 = 0;
    gfx->gfield_148 = 0xa0;
    gfx->gfield_14c = 0xb4;
    gfx->gfield_150 = 0xc3;
    gfx->gfield_154 = 0x2d;
    gfx->gfield_158 = 100;
    gfx->gfield_15c = 0x9b;
    gfx->gfield_160 = 9;
    gfx->gfield_164 = 0x19;
    gfx->gfield_168 = 10;
    gfx->gfield_16c = 0x40;
    gfx->gfield_170 = 0x28;
    gfx->gfield_174 = 0x18;
    gfx->gfield_178 = 0x14;
    gfx->gfield_17c = 5;
    gfx->gfield_180 = 0x80;
  }
  else if (mode == 3) {
    gfx->design_w = 0x400;
    gfx->design_h = 0x300;
    gfx->center_x = 0x200;
    gfx->center_y = 0x180;
    gfx->gfield_10 = 0x400;
    gfx->gfield_14 = 0x300;
    gfx->fontsizes[0] = 0x11;
    gfx->fontsizes[1] = 0x20;
    gfx->fontsizes[2] = 0x33;
    gfx->fontsizes[3] = 0x33;
    gfx->fontsizes[4] = 0x47;
    gfx->gfield_6c = 0x26;
    gfx->gfield_70 = 100;
    gfx->gfield_74 = 0x5f;
    gfx->gfield_78 = 0xfa;
    gfx->gfield_7c = 0xdc;
    gfx->gfield_80 = 0x41;
    gfx->gfield_84 = 0x21;
    gfx->gfield_88 = 0xe1;
    gfx->gfield_8c = 0xfa;
    gfx->gfield_90 = 0x208;
    gfx->gfield_94 = 2;
    gfx->gfield_98 = 0x9c;
    gfx->gfield_9c = 0x124;
    gfx->gfield_a0 = 0x1b5;
    gfx->gfield_a4 = 0x79;
    gfx->gfield_a8 = 0x107;
    gfx->gfield_ac = 0x198;
    gfx->gfield_b0 = 0xa6;
    gfx->gfield_b4 = 0x3a;
    gfx->gfield_b8 = 0x44;
    gfx->gfield_bc = 0x14;
    gfx->gfield_c0 = 0x2c;
    gfx->gfield_c4 = 0x1b7;
    gfx->gfield_c8 = 0x1d4;
    gfx->gfield_cc = 0x60;
    gfx->gfield_d0 = 0x11d;
    gfx->gfield_d4 = 0x18e;
    gfx->gfield_d8 = 0x36;
    gfx->gfield_dc = 0x1d6;
    gfx->gfield_e0 = 0x114;
    gfx->gfield_e4 = 0x1cc;
    gfx->gfield_e8 = 0x18c;
    gfx->gfield_ec = 0x17e;
    gfx->gfield_f0 = 0x140;
    gfx->gfield_f4 = 0x20;
    gfx->gfield_f8 = 0x50;
    gfx->gfield_fc = 0x1e;
    gfx->gfield_100 = 3;
    gfx->gfield_104 = 0x28;
    gfx->gfield_108 = 0xea;
    gfx->gfield_10c = 0x154;
    gfx->gfield_110 = 0x1e5;
    gfx->gfield_114 = 0xb4;
    gfx->gfield_118 = 0;
    gfx->gfield_11c = 0;
    gfx->gfield_120 = 0;
    gfx->gfield_124 = 5;
    gfx->gfield_128 = 2;
    gfx->gfield_12c = 2;
    gfx->gfield_130 = 0x2c;
    gfx->gfield_134 = 4;
    gfx->_pad0a_138[0] = 100;
    gfx->_pad0a_138[1] = 3;
    gfx->gfield_140 = 0xffffffc4;
    gfx->gfield_144 = 0x14;
    gfx->gfield_148 = 0xf0;
    gfx->gfield_14c = 0x118;
    gfx->gfield_150 = 0x136;
    gfx->gfield_154 = 100;
    gfx->gfield_158 = 0xeb;
    gfx->gfield_15c = 0x172;
    gfx->gfield_160 = 0x12;
    gfx->gfield_164 = 0x32;
    gfx->gfield_168 = 0x14;
    gfx->gfield_16c = 0x82;
    gfx->gfield_170 = 0x46;
    gfx->gfield_174 = 0x23;
    gfx->gfield_178 = 0;
    gfx->gfield_17c = 0;
    gfx->gfield_180 = 0x80;
  }
  else if (mode == 6) {
    // custom/auto resolution: derive the whole layout from the device's
    // actual width/height (0xa8/0xac) instead of a canned profile.
    int devh = devp->height;
    int devw = devp->width;
    if (devh == devw) {
      gfx->design_w = devh;
      half = DAT_00788130;
      int adj = devh * 0x15;
      gfx->gfield_10 = devh;
      gfx->gfield_14 = devh;
      square = true;
      if (adj < 0) {
        adj = adj + 0x1f;
      }
      gfx->design_h = adj >> 5;
      scale = (double)(adj >> 5) / dVar16;
      gfx->center_x = (int)((double)devh * half);
      gfx->center_y = (int)((double)devh * half);
      gfx->field_2a20 = scale;
    }
    else {
      gfx->design_w = devw;
      gfx->design_h = devh;
      half = DAT_00788130;
      gfx->gfield_10 = devw;
      dVar16 = DAT_00788320;
      gfx->gfield_14 = devh;
      square = false;
      scale = (double)devh / dVar16;
      gfx->center_x = (int)((double)devw * half);
      gfx->field_2a20 = scale;
      gfx->center_y = (int)((double)devh * half);
    }
    dVar10 = DAT_007881e8;
    dVar3 = DAT_007881e0;
    dVar12 = DAT_00788198;
    dVar20 = DAT_007881b8 * scale;
    dVar18 = DAT_007881a0 * scale * DAT_00788198;
    gfx->fontsizes[0] = (int)(DAT_00788190 * scale * DAT_00788198);
    dVar19 = DAT_007881a8 * scale;
    gfx->fontsizes[1] = (int)dVar18;
    dVar18 = DAT_007881b0 * scale;
    gfx->fontsizes[2] = (int)(dVar19 * dVar12);
    gfx->fontsizes[3] = (int)(dVar18 * dVar12);
    dVar18 = DAT_007881c0 * scale;
    gfx->fontsizes[4] = (int)(dVar12 * dVar20);
    dVar12 = DAT_007881c8 * scale;
    gfx->gfield_6c = (int)dVar18;
    dVar18 = DAT_007881d0 * scale;
    gfx->gfield_70 = (int)dVar12;
    dVar12 = DAT_007881d8 * scale;
    gfx->gfield_74 = (int)dVar18;
    gfx->gfield_78 = (int)dVar12;
    gfx->gfield_8c = (int)dVar12;
    tmp = (int)(scale * dVar10);
    dVar13 = DAT_007881f0 * scale;
    gfx->gfield_7c = (int)(scale * dVar3);
    dVar12 = DAT_007881f8 * scale;
    gfx->gfield_80 = tmp;
    sharedval = (int)dVar12;
    dVar12 = DAT_00788200 * scale;
    gfx->gfield_84 = (int)dVar13;
    dVar18 = DAT_00788208 * scale;
    gfx->gfield_88 = sharedval;
    dVar19 = DAT_00788210 * scale;
    gfx->gfield_90 = (int)dVar12;
    gfx->gfield_98 = (int)dVar18;
    gfx->gfield_94 = (int)scale;
    gfx->gfield_9c = (int)dVar19;
    dVar12 = DAT_00788218;
    gfx->gfield_b4 = tmp;
    dVar18 = DAT_00788248;
    gfx->gfield_d0 = sharedval;
    dVar11 = DAT_00788270;
    dVar19 = DAT_00788250;
    dVar14 = DAT_00788220 * scale;
    gfx->gfield_a0 = (int)(dVar12 * scale);
    dVar12 = DAT_00788228 * scale;
    gfx->gfield_a4 = (int)dVar14;
    dVar14 = DAT_00788230 * scale;
    gfx->gfield_a8 = (int)dVar12;
    dVar12 = DAT_00788238 * scale;
    gfx->gfield_ac = (int)dVar14;
    dVar14 = DAT_00788240 * scale;
    gfx->gfield_b0 = (int)dVar12;
    gfx->gfield_b8 = (int)dVar14;
    gfx->gfield_bc = (int)(scale * dVar18);
    dVar12 = DAT_00788258 * scale;
    gfx->gfield_c0 = (int)(scale * dVar19);
    dVar14 = DAT_00788260 * scale;
    gfx->gfield_c4 = (int)dVar12;
    dVar12 = DAT_00788268 * scale;
    gfx->gfield_c8 = (int)dVar14;
    gfx->gfield_cc = (int)dVar20;
    gfx->gfield_d4 = (int)dVar12;
    dVar14 = DAT_00788278 * scale;
    dVar12 = DAT_00788280 * scale;
    gfx->gfield_d8 = (int)(scale * dVar11);
    dVar20 = DAT_00788288 * scale;
    gfx->gfield_dc = (int)dVar14;
    gfx->gfield_e0 = (int)dVar12;
    dVar12 = DAT_00788290 * scale;
    gfx->gfield_e4 = (int)dVar20;
    gfx->gfield_e8 = (int)dVar12;
    dVar12 = DAT_00788298;
    gfx->gfield_f4 = (int)dVar13;
    gfx->gfield_110 = (int)dVar14;
    gfx->gfield_134 = (int)scale;
    dVar13 = DAT_007882d8;
    dVar14 = DAT_007882a0 * scale;
    gfx->gfield_ec = (int)(dVar12 * scale);
    tmp = (int)(scale * 0.0);
    dVar12 = DAT_007880b8 * scale;
    gfx->gfield_f0 = (int)dVar14;
    dVar14 = DAT_007882a8 * scale;
    gfx->gfield_f8 = tmp;
    gfx->gfield_fc = tmp;
    gfx->gfield_104 = tmp;
    gfx->gfield_118 = tmp;
    gfx->gfield_11c = tmp;
    gfx->gfield_120 = tmp;
    gfx->gfield_140 = tmp;
    dVar20 = DAT_007882b0 * scale;
    gfx->gfield_100 = (int)dVar12;
    gfx->gfield_124 = (int)dVar12;
    gfx->gfield_108 = (int)dVar14;
    dVar12 = DAT_007882b8 * scale;
    gfx->gfield_10c = (int)dVar20;
    dVar14 = DAT_007882c0 * scale;
    gfx->gfield_114 = (int)dVar12;
    gfx->gfield_128 = (int)(scale + scale);
    gfx->gfield_12c = (int)(scale + scale);
    dVar12 = DAT_007882c8 * scale;
    dVar15 = DAT_007882d0 * scale;
    gfx->gfield_130 = (int)dVar14;
    gfx->_pad0a_138[0] = (int)dVar12;
    gfx->_pad0a_138[1] = (int)dVar15;
    gfx->gfield_144 = (int)(scale * dVar13);
    dVar14 = DAT_007882e8;
    dVar12 = DAT_007882e0;
    if (square) {
      gfx->gfield_14c = sharedval;
      gfx->gfield_150 = (int)dVar20;
      gfx->gfield_148 = (int)(scale * dVar12);
    }
    else {
      gfx->gfield_148 = sharedval;
      dVar12 = DAT_007882e0;
      dVar20 = scale * DAT_007882f0;
      gfx->gfield_14c = (int)(dVar14 * scale);
      gfx->gfield_150 = (int)dVar20;
    }
    dVar14 = DAT_00788300;
    scale = gfx->field_2a20;   // reload; same value stored at 0x2a20 above
    dVar20 = DAT_007882f8 * scale;
    tmp = (int)(dVar10 * scale);
    gfx->gfield_158 = (int)(dVar12 * scale);
    gfx->gfield_154 = tmp;
    gfx->gfield_164 = tmp;
    dVar12 = DAT_00788308;
    tmp = (int)(dVar13 * scale);
    gfx->gfield_15c = (int)dVar20;
    gfx->gfield_168 = tmp;
    gfx->gfield_178 = tmp;
    gfx->gfield_160 = (int)(dVar18 * scale);
    gfx->gfield_17c = (int)(scale * 0.0);
    gfx->gfield_16c = (int)(scale * dVar14);
    gfx->gfield_170 = (int)(scale * dVar12);
    dVar10 = DAT_00788310 * scale;
    gfx->gfield_174 = (int)(scale * dVar19);
    gfx->gfield_180 = (int)dVar10;
    i = 0;
    do {
      *(int *)((char *)(&gfx->_pad0a[0]) + (i * 4) + 0x78) = (int)((double)(int)i * scale);
      i = i + 1;
    } while (i != 1000);
    // reassigned for a second, width-normalized scale used only by the next table
    double wscale = (double)devp->width / DAT_00788318;
    i = 0;
    do {
      *(int *)((char *)(&gfx->_pad0a[0]) + (i * 4) + 0x1018) = (int)((double)(int)i * wscale);
      i = i + 1;
    } while (i != 1000);
    if (square) {
      gfx->design_h = devh;
      dVar16 = (double)devh / dVar16;
      dVar11 = dVar11 * dVar16;
      gfx->gfield_74 = (int)((double)gfx->gfield_74 + dVar11);
      gfx->gfield_78 = (int)((double)gfx->gfield_78 + dVar11);
      // uniform pixel bump applied to several offsets below (square-mode only)
      double bump = DAT_00788328 * dVar16;
      gfx->gfield_7c = (int)(dVar3 * dVar16);
      gfx->gfield_d0 = (int)((double)gfx->gfield_d0 + bump);
      gfx->gfield_d4 = (int)((double)gfx->gfield_d4 + bump);
      gfx->gfield_dc = (int)((double)gfx->gfield_dc + bump);
      gfx->gfield_e0 = (int)((double)gfx->gfield_e0 + bump);
      gfx->gfield_e4 = (int)((double)gfx->gfield_e4 + bump);
      gfx->gfield_e8 = (int)((double)gfx->gfield_e8 + bump);
      gfx->gfield_ec = (int)((double)gfx->gfield_ec + bump);
      gfx->gfield_f0 = (int)((double)gfx->gfield_f0 + bump);
      gfx->gfield_108 = (int)((double)gfx->gfield_108 + bump);
      gfx->gfield_10c = (int)((double)gfx->gfield_10c + bump);
      gfx->gfield_110 = (int)((double)gfx->gfield_110 + bump);
      gfx->gfield_16c = (int)(dVar14 * dVar16);
      gfx->gfield_170 = (int)(dVar12 * dVar16);
      gfx->gfield_174 = (int)(dVar19 * dVar16);
      gfx->center_y = (int)(half * (double)devh);
      gfx->gfield_14 = devh;
    }
  }
  int count = 10;
  int pi = 0;
  do {
    gfx->start_r[pi] = 0; gfx->start_g[pi] = 0; gfx->start_b[pi] = 0;
    gfx->end_r[pi]   = 0; gfx->end_g[pi]   = 0; gfx->end_b[pi]   = 0;
    gfx->light_r[pi] = 0; gfx->light_g[pi] = 0; gfx->light_b[pi] = 0;
    pi = pi + 1;
    count = count - 1;
  } while (count != 0);
  gfx->attached = (char)0x1;
  return;
}
