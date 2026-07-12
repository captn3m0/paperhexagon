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
  char *self = reinterpret_cast<char *>(this);
  char *param_1 = reinterpret_cast<char *>(&param_1_ref);
  int uVar1;
  bool bVar2;
  double dVar3;
  long lVar4;
  char *pgVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  
  uVar1 = *(int *)(param_1 + 0xa0);
  iVar6 = *(int *)(param_1 + 0xa4);
  *(int *)(self + 0x44) = 0;
  *(int *)(self + 0x48) = 0;
  *(int *)(self + 0x4c) = 0;
  *(int *)(self + 0x50) = 0;
  *(int *)(self + 0x2a00) = uVar1;
  *(int *)(self + 0x2a04) = iVar6;
  lVar4 = 0;
  *(int *)(self + 0x54) = 0;
  do {
    *(int *)(self + lVar4 + 0x6c) = 0;
    lVar4 = lVar4 + 4;
  } while (lVar4 != 400);
  lVar4 = 0;
  do {
    *(int *)(self + lVar4 * 4 + 0x1fc) = (int)lVar4;
    lVar4 = lVar4 + 1;
  } while (lVar4 != 1000);
  lVar4 = 0;
  do {
    *(int *)(self + lVar4 * 4 + 0x119c) = (int)lVar4;
    dVar16 = DAT_00788320;
    lVar4 = lVar4 + 1;
  } while (lVar4 != 1000);
  if (iVar6 == 0) {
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
  else if (iVar6 == 1) {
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
  else if (iVar6 == 2) {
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
  else if (iVar6 == 5) {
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
  else if (iVar6 == 3) {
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
  else if (iVar6 == 6) {
    iVar6 = *(int *)(param_1 + 0xac);
    iVar8 = *(int *)(param_1 + 0xa8);
    if (iVar6 == iVar8) {
      *(int *)self = iVar6;
      dVar17 = DAT_00788130;
      iVar8 = iVar6 * 0x15;
      *(int *)(self + 0x10) = iVar6;
      *(int *)(self + 0x14) = iVar6;
      bVar2 = true;
      if (iVar8 < 0) {
        iVar8 = iVar8 + 0x1f;
      }
      *(int *)(self + 4) = iVar8 >> 5;
      dVar9 = (double)(iVar8 >> 5) / dVar16;
      *(int *)(self + 8) = (int)((double)iVar6 * dVar17);
      *(int *)(self + 0xc) = (int)((double)iVar6 * dVar17);
      *(double *)(self + 0x2a20) = dVar9;
    }
    else {
      *(int *)self = iVar8;
      *(int *)(self + 4) = iVar6;
      dVar17 = DAT_00788130;
      *(int *)(self + 0x10) = iVar8;
      dVar16 = DAT_00788320;
      *(int *)(self + 0x14) = iVar6;
      bVar2 = false;
      dVar9 = (double)iVar6 / dVar16;
      *(int *)(self + 8) = (int)((double)iVar8 * dVar17);
      *(double *)(self + 0x2a20) = dVar9;
      *(int *)(self + 0xc) = (int)((double)iVar6 * dVar17);
    }
    dVar10 = DAT_007881e8;
    dVar3 = DAT_007881e0;
    dVar12 = DAT_00788198;
    dVar20 = DAT_007881b8 * dVar9;
    dVar18 = DAT_007881a0 * dVar9 * DAT_00788198;
    *(int *)(self + 0x44) = (int)(DAT_00788190 * dVar9 * DAT_00788198);
    dVar19 = DAT_007881a8 * dVar9;
    *(int *)(self + 0x48) = (int)dVar18;
    dVar18 = DAT_007881b0 * dVar9;
    *(int *)(self + 0x4c) = (int)(dVar19 * dVar12);
    *(int *)(self + 0x50) = (int)(dVar18 * dVar12);
    dVar18 = DAT_007881c0 * dVar9;
    *(int *)(self + 0x54) = (int)(dVar12 * dVar20);
    dVar12 = DAT_007881c8 * dVar9;
    *(int *)(self + 0x6c) = (int)dVar18;
    dVar18 = DAT_007881d0 * dVar9;
    *(int *)(self + 0x70) = (int)dVar12;
    dVar12 = DAT_007881d8 * dVar9;
    *(int *)(self + 0x74) = (int)dVar18;
    *(int *)(self + 0x78) = (int)dVar12;
    *(int *)(self + 0x8c) = (int)dVar12;
    iVar8 = (int)(dVar9 * dVar10);
    dVar13 = DAT_007881f0 * dVar9;
    *(int *)(self + 0x7c) = (int)(dVar9 * dVar3);
    dVar12 = DAT_007881f8 * dVar9;
    *(int *)(self + 0x80) = iVar8;
    iVar7 = (int)dVar12;
    dVar12 = DAT_00788200 * dVar9;
    *(int *)(self + 0x84) = (int)dVar13;
    dVar18 = DAT_00788208 * dVar9;
    *(int *)(self + 0x88) = iVar7;
    dVar19 = DAT_00788210 * dVar9;
    *(int *)(self + 0x90) = (int)dVar12;
    *(int *)(self + 0x98) = (int)dVar18;
    *(int *)(self + 0x94) = (int)dVar9;
    *(int *)(self + 0x9c) = (int)dVar19;
    dVar12 = DAT_00788218;
    *(int *)(self + 0xb4) = iVar8;
    dVar18 = DAT_00788248;
    *(int *)(self + 0xd0) = iVar7;
    dVar11 = DAT_00788270;
    dVar19 = DAT_00788250;
    dVar14 = DAT_00788220 * dVar9;
    *(int *)(self + 0xa0) = (int)(dVar12 * dVar9);
    dVar12 = DAT_00788228 * dVar9;
    *(int *)(self + 0xa4) = (int)dVar14;
    dVar14 = DAT_00788230 * dVar9;
    *(int *)(self + 0xa8) = (int)dVar12;
    dVar12 = DAT_00788238 * dVar9;
    *(int *)(self + 0xac) = (int)dVar14;
    dVar14 = DAT_00788240 * dVar9;
    *(int *)(self + 0xb0) = (int)dVar12;
    *(int *)(self + 0xb8) = (int)dVar14;
    *(int *)(self + 0xbc) = (int)(dVar9 * dVar18);
    dVar12 = DAT_00788258 * dVar9;
    *(int *)(self + 0xc0) = (int)(dVar9 * dVar19);
    dVar14 = DAT_00788260 * dVar9;
    *(int *)(self + 0xc4) = (int)dVar12;
    dVar12 = DAT_00788268 * dVar9;
    *(int *)(self + 200) = (int)dVar14;
    *(int *)(self + 0xcc) = (int)dVar20;
    *(int *)(self + 0xd4) = (int)dVar12;
    dVar14 = DAT_00788278 * dVar9;
    dVar12 = DAT_00788280 * dVar9;
    *(int *)(self + 0xd8) = (int)(dVar9 * dVar11);
    dVar20 = DAT_00788288 * dVar9;
    *(int *)(self + 0xdc) = (int)dVar14;
    *(int *)(self + 0xe0) = (int)dVar12;
    dVar12 = DAT_00788290 * dVar9;
    *(int *)(self + 0xe4) = (int)dVar20;
    *(int *)(self + 0xe8) = (int)dVar12;
    dVar12 = DAT_00788298;
    *(int *)(self + 0xf4) = (int)dVar13;
    *(int *)(self + 0x110) = (int)dVar14;
    *(int *)(self + 0x134) = (int)dVar9;
    dVar13 = DAT_007882d8;
    dVar14 = DAT_007882a0 * dVar9;
    *(int *)(self + 0xec) = (int)(dVar12 * dVar9);
    iVar8 = (int)(dVar9 * 0.0);
    dVar12 = DAT_007880b8 * dVar9;
    *(int *)(self + 0xf0) = (int)dVar14;
    dVar14 = DAT_007882a8 * dVar9;
    *(int *)(self + 0xf8) = iVar8;
    *(int *)(self + 0xfc) = iVar8;
    *(int *)(self + 0x104) = iVar8;
    *(int *)(self + 0x118) = iVar8;
    *(int *)(self + 0x11c) = iVar8;
    *(int *)(self + 0x120) = iVar8;
    *(int *)(self + 0x140) = iVar8;
    dVar20 = DAT_007882b0 * dVar9;
    *(int *)(self + 0x100) = (int)dVar12;
    *(int *)(self + 0x124) = (int)dVar12;
    *(int *)(self + 0x108) = (int)dVar14;
    dVar12 = DAT_007882b8 * dVar9;
    *(int *)(self + 0x10c) = (int)dVar20;
    dVar14 = DAT_007882c0 * dVar9;
    *(int *)(self + 0x114) = (int)dVar12;
    *(int *)(self + 0x128) = (int)(dVar9 + dVar9);
    *(int *)(self + 300) = (int)(dVar9 + dVar9);
    dVar12 = DAT_007882c8 * dVar9;
    dVar15 = DAT_007882d0 * dVar9;
    *(int *)(self + 0x130) = (int)dVar14;
    *(int *)(self + 0x138) = (int)dVar12;
    *(int *)(self + 0x13c) = (int)dVar15;
    *(int *)(self + 0x144) = (int)(dVar9 * dVar13);
    dVar14 = DAT_007882e8;
    dVar12 = DAT_007882e0;
    if (bVar2) {
      *(int *)(self + 0x14c) = iVar7;
      *(int *)(self + 0x150) = (int)dVar20;
      *(int *)(self + 0x148) = (int)(dVar9 * dVar12);
    }
    else {
      *(int *)(self + 0x148) = iVar7;
      dVar12 = DAT_007882e0;
      dVar20 = dVar9 * DAT_007882f0;
      *(int *)(self + 0x14c) = (int)(dVar14 * dVar9);
      *(int *)(self + 0x150) = (int)dVar20;
    }
    dVar14 = DAT_00788300;
    dVar9 = *(double *)(self + 0x2a20);
    dVar20 = DAT_007882f8 * dVar9;
    iVar8 = (int)(dVar10 * dVar9);
    *(int *)(self + 0x158) = (int)(dVar12 * dVar9);
    *(int *)(self + 0x154) = iVar8;
    *(int *)(self + 0x164) = iVar8;
    dVar12 = DAT_00788308;
    iVar8 = (int)(dVar13 * dVar9);
    *(int *)(self + 0x15c) = (int)dVar20;
    *(int *)(self + 0x168) = iVar8;
    *(int *)(self + 0x178) = iVar8;
    *(int *)(self + 0x160) = (int)(dVar18 * dVar9);
    *(int *)(self + 0x17c) = (int)(dVar9 * 0.0);
    *(int *)(self + 0x16c) = (int)(dVar9 * dVar14);
    *(int *)(self + 0x170) = (int)(dVar9 * dVar12);
    dVar10 = DAT_00788310 * dVar9;
    *(int *)(self + 0x174) = (int)(dVar9 * dVar19);
    *(int *)(self + 0x180) = (int)dVar10;
    lVar4 = 0;
    do {
      *(int *)(self + lVar4 * 4 + 0x1fc) = (int)((double)(int)lVar4 * dVar9);
      lVar4 = lVar4 + 1;
    } while (lVar4 != 1000);
    dVar9 = (double)*(int *)(param_1 + 0xa8) / DAT_00788318;
    lVar4 = 0;
    do {
      *(int *)(self + lVar4 * 4 + 0x119c) = (int)((double)(int)lVar4 * dVar9);
      lVar4 = lVar4 + 1;
    } while (lVar4 != 1000);
    if (bVar2) {
      *(int *)(self + 4) = iVar6;
      dVar16 = (double)iVar6 / dVar16;
      dVar11 = dVar11 * dVar16;
      *(int *)(self + 0x74) = (int)((double)*(int *)(self + 0x74) + dVar11);
      *(int *)(self + 0x78) = (int)((double)*(int *)(self + 0x78) + dVar11);
      dVar9 = DAT_00788328 * dVar16;
      *(int *)(self + 0x7c) = (int)(dVar3 * dVar16);
      *(int *)(self + 0xd0) = (int)((double)*(int *)(self + 0xd0) + dVar9);
      *(int *)(self + 0xd4) = (int)((double)*(int *)(self + 0xd4) + dVar9);
      *(int *)(self + 0xdc) = (int)((double)*(int *)(self + 0xdc) + dVar9);
      *(int *)(self + 0xe0) = (int)((double)*(int *)(self + 0xe0) + dVar9);
      *(int *)(self + 0xe4) = (int)((double)*(int *)(self + 0xe4) + dVar9);
      *(int *)(self + 0xe8) = (int)((double)*(int *)(self + 0xe8) + dVar9);
      *(int *)(self + 0xec) = (int)((double)*(int *)(self + 0xec) + dVar9);
      *(int *)(self + 0xf0) = (int)((double)*(int *)(self + 0xf0) + dVar9);
      *(int *)(self + 0x108) = (int)((double)*(int *)(self + 0x108) + dVar9);
      *(int *)(self + 0x10c) = (int)((double)*(int *)(self + 0x10c) + dVar9);
      *(int *)(self + 0x110) = (int)((double)*(int *)(self + 0x110) + dVar9);
      *(int *)(self + 0x16c) = (int)(dVar14 * dVar16);
      *(int *)(self + 0x170) = (int)(dVar12 * dVar16);
      *(int *)(self + 0x174) = (int)(dVar19 * dVar16);
      *(int *)(self + 0xc) = (int)(dVar17 * (double)iVar6);
      *(int *)(self + 0x14) = iVar6;
    }
  }
  iVar6 = 10;
  pgVar5 = self;
  do {
    *(int *)(pgVar5 + 0x2888) = 0;
    *(int *)(pgVar5 + 0x28b0) = 0;
    *(int *)(pgVar5 + 0x28d8) = 0;
    *(int *)(pgVar5 + 0x2900) = 0;
    *(int *)(pgVar5 + 0x2928) = 0;
    *(int *)(pgVar5 + 0x2950) = 0;
    *(int *)(pgVar5 + 0x2978) = 0;
    *(int *)(pgVar5 + 0x29a0) = 0;
    *(int *)(pgVar5 + 0x29c8) = 0;
    pgVar5 = pgVar5 + 4;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  self[0x2884] = (char)0x1;
  return;
}

