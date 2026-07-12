
// shims: unqualified graphicsclass methods called on char* self
static void autopal(char *self, bool b) { reinterpret_cast<graphicsclass *>(self)->autopal(b); }
static void brightendpal(char *self) { reinterpret_cast<graphicsclass *>(self)->brightendpal(); }
static void updatepal(char *self, int l) { reinterpret_cast<graphicsclass *>(self)->updatepal(l); }

static void graphicsclass_setpal_impl(char *self, int param_1, bool param_2)

{
  char *pgVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  if (param_1 == 10) {
    *(int *)(self + 0x2888) = 0xb;
    *(int *)(self + 0x28b0) = 0x52;
    *(int *)(self + 0x28d8) = 0;
    *(int *)(self + 0x288c) = 0x11;
    iVar3 = 8;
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
    pgVar1 = self;
    do {
      *(int *)(pgVar1 + 0x2928) = *(int *)(pgVar1 + 0x28b0);
      *(int *)(pgVar1 + 0x2950) = *(int *)(pgVar1 + 0x28d8);
      *(int *)(pgVar1 + 0x2900) = *(int *)(pgVar1 + 0x2888);
      pgVar1 = pgVar1 + 4;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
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
        iVar4 = 0;
        *(int *)(self + 0x28b4) = 0x14;
        *(int *)(self + 0x28dc) = 0;
        iVar5 = 0;
        *(int *)(self + 0x2890) = 0xff;
        *(int *)(self + 0x28b8) = 0x80;
        iVar2 = 0;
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
        iVar3 = 0;
        pgVar1 = self;
        while( true ) {
          iVar2 = iVar2 + 1;
          *(int *)(pgVar1 + 0x2900) = 0xff - iVar4;
          *(int *)(pgVar1 + 0x28d8) = 0xff - iVar4;
          *(int *)(pgVar1 + 0x2950) = 0xff - iVar3;
          *(int *)(pgVar1 + 0x2928) = 0xff - iVar5;
          *(int *)(pgVar1 + 0x28b0) = 0xff - *(int *)(pgVar1 + 0x28b0);
          *(int *)(pgVar1 + 0x2888) = 0xff - *(int *)(pgVar1 + 0x2888);
          if (iVar2 == 8) break;
          iVar3 = *(int *)(pgVar1 + 0x28b4);
          iVar5 = *(int *)(pgVar1 + 0x288c);
          iVar4 = *(int *)(pgVar1 + 0x28dc);
          pgVar1 = pgVar1 + 4;
        }
        goto LAB_004502d0;
      }
      if (param_1 < 6) {
        *(int *)(self + 0x2888) = 0;
        *(int *)(self + 0x28b0) = 0;
        *(int *)(self + 0x28d8) = 0;
        *(int *)(self + 0x288c) = 0x28;
        iVar3 = 8;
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
        pgVar1 = self;
        do {
          *(int *)(pgVar1 + 0x2928) = *(int *)(pgVar1 + 0x2888);
          *(int *)(pgVar1 + 0x2950) = *(int *)(pgVar1 + 0x28b0);
          *(int *)(pgVar1 + 0x2900) = *(int *)(pgVar1 + 0x28d8);
          pgVar1 = pgVar1 + 4;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
        goto LAB_004502d0;
      }
      if (param_1 == 7) {
        *(int *)(self + 0x2888) = 0xff;
        *(int *)(self + 0x28b0) = 0x80;
        *(int *)(self + 0x28d8) = 0;
        *(int *)(self + 0x288c) = 0xbf;
        iVar2 = 8;
        *(int *)(self + 0x28b4) = 0x90;
        *(int *)(self + 0x28dc) = 0;
        iVar4 = 0;
        *(int *)(self + 0x2890) = 0x28;
        *(int *)(self + 0x28b8) = 0x14;
        iVar5 = 0xff;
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
        iVar3 = 0x80;
        pgVar1 = self;
        while( true ) {
          *(int *)(pgVar1 + 0x2900) = 0xff - iVar4;
          *(int *)(pgVar1 + 0x28d8) = 0xff - iVar4;
          *(int *)(pgVar1 + 0x2950) = 0xff - iVar3;
          *(int *)(pgVar1 + 0x2928) = 0xff - iVar5;
          *(int *)(pgVar1 + 0x28b0) = 0xff - *(int *)(pgVar1 + 0x28b0);
          *(int *)(pgVar1 + 0x2888) = 0xff - *(int *)(pgVar1 + 0x2888);
          iVar2 = iVar2 + -1;
          if (iVar2 == 0) break;
          iVar3 = *(int *)(pgVar1 + 0x28b4);
          iVar5 = *(int *)(pgVar1 + 0x288c);
          iVar4 = *(int *)(pgVar1 + 0x28dc);
          pgVar1 = pgVar1 + 4;
        }
        goto LAB_004502d0;
      }
      if (param_1 == 9) {
        *(int *)(self + 0x2888) = 0x4c;
        *(int *)(self + 0x28b0) = 0x4c;
        *(int *)(self + 0x28d8) = 0x4c;
        *(int *)(self + 0x288c) = 0x60;
        iVar3 = 8;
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
        pgVar1 = self;
        do {
          *(int *)(pgVar1 + 0x2928) = *(int *)(pgVar1 + 0x28b0);
          *(int *)(pgVar1 + 0x2950) = *(int *)(pgVar1 + 0x28d8);
          *(int *)(pgVar1 + 0x2900) = *(int *)(pgVar1 + 0x2888);
          pgVar1 = pgVar1 + 4;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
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
      iVar3 = 8;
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
      pgVar1 = self;
      do {
        *(int *)(pgVar1 + 0x2928) = *(int *)(pgVar1 + 0x28b0);
        *(int *)(pgVar1 + 0x2950) = *(int *)(pgVar1 + 0x28d8);
        *(int *)(pgVar1 + 0x2900) = *(int *)(pgVar1 + 0x2888);
        pgVar1 = pgVar1 + 4;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
      goto LAB_004502d0;
    }
    if (param_1 < 0x10) {
      if (param_1 == 0xc) {
        *(int *)(self + 0x2888) = 0x52;
        *(int *)(self + 0x28b0) = 0xb;
        *(int *)(self + 0x28d8) = 0;
        *(int *)(self + 0x288c) = 99;
        iVar3 = 8;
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
        pgVar1 = self;
        do {
          *(int *)(pgVar1 + 0x2928) = *(int *)(pgVar1 + 0x28b0);
          *(int *)(pgVar1 + 0x2950) = *(int *)(pgVar1 + 0x28d8);
          *(int *)(pgVar1 + 0x2900) = *(int *)(pgVar1 + 0x2888);
          pgVar1 = pgVar1 + 4;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
        goto LAB_004502d0;
      }
      if (param_1 < 0xc) {
        *(int *)(self + 0x2888) = 0x18;
        *(int *)(self + 0x28b0) = 0;
        *(int *)(self + 0x28d8) = 0x52;
        *(int *)(self + 0x288c) = 0x22;
        iVar3 = 8;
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
        pgVar1 = self;
        do {
          *(int *)(pgVar1 + 0x2928) = *(int *)(pgVar1 + 0x28b0);
          *(int *)(pgVar1 + 0x2950) = *(int *)(pgVar1 + 0x28d8);
          *(int *)(pgVar1 + 0x2900) = *(int *)(pgVar1 + 0x2888);
          pgVar1 = pgVar1 + 4;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
        goto LAB_004502d0;
      }
      if (param_1 == 0xd) {
        *(int *)(self + 0x2888) = 0;
        *(int *)(self + 0x28b0) = 0x4e;
        *(int *)(self + 0x28d8) = 0x52;
        *(int *)(self + 0x288c) = 0;
        iVar3 = 8;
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
        pgVar1 = self;
        do {
          *(int *)(pgVar1 + 0x2928) = *(int *)(pgVar1 + 0x28b0);
          *(int *)(pgVar1 + 0x2950) = *(int *)(pgVar1 + 0x28d8);
          *(int *)(pgVar1 + 0x2900) = *(int *)(pgVar1 + 0x2888);
          pgVar1 = pgVar1 + 4;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
        goto LAB_004502d0;
      }
      if (param_1 == 0xe) {
        *(int *)(self + 0x2888) = 0x52;
        *(int *)(self + 0x28b0) = 0;
        *(int *)(self + 0x28d8) = 0x4e;
        *(int *)(self + 0x288c) = 99;
        iVar3 = 8;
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
        pgVar1 = self;
        do {
          *(int *)(pgVar1 + 0x2928) = *(int *)(pgVar1 + 0x28b0);
          *(int *)(pgVar1 + 0x2950) = *(int *)(pgVar1 + 0x28d8);
          *(int *)(pgVar1 + 0x2900) = *(int *)(pgVar1 + 0x2888);
          pgVar1 = pgVar1 + 4;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
        goto LAB_004502d0;
      }
    }
    else {
      if (param_1 == 100) {
        *(int *)(self + 0x2888) = 0x26;
        *(int *)(self + 0x28b0) = 0x26;
        *(int *)(self + 0x28d8) = 0x26;
        *(int *)(self + 0x288c) = 0x30;
        iVar3 = 8;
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
        pgVar1 = self;
        do {
          *(int *)(pgVar1 + 0x2928) = *(int *)(pgVar1 + 0x28b0);
          *(int *)(pgVar1 + 0x2950) = *(int *)(pgVar1 + 0x28d8);
          *(int *)(pgVar1 + 0x2900) = *(int *)(pgVar1 + 0x2888);
          pgVar1 = pgVar1 + 4;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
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
          iVar3 = 8;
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
          pgVar1 = self;
          do {
            *(int *)(pgVar1 + 0x2928) = *(int *)(pgVar1 + 0x28b0);
            *(int *)(pgVar1 + 0x2950) = *(int *)(pgVar1 + 0x28d8);
            *(int *)(pgVar1 + 0x2900) = *(int *)(pgVar1 + 0x2888);
            pgVar1 = pgVar1 + 4;
            iVar3 = iVar3 + -1;
          } while (iVar3 != 0);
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
          iVar3 = 8;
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
          pgVar1 = self;
          do {
            *(int *)(pgVar1 + 0x2928) = *(int *)(pgVar1 + 0x28b0);
            *(int *)(pgVar1 + 0x2950) = *(int *)(pgVar1 + 0x28d8);
            *(int *)(pgVar1 + 0x2900) = *(int *)(pgVar1 + 0x2888);
            pgVar1 = pgVar1 + 4;
            iVar3 = iVar3 + -1;
          } while (iVar3 != 0);
          *(int *)(self + 0x289c) = 0x40;
          *(int *)(self + 0x28c4) = 6;
          *(int *)(self + 0x28ec) = 6;
          *(int *)(self + 0x2914) = 0x40;
          *(int *)(self + 0x293c) = 6;
          *(int *)(self + 0x2964) = 6;
          goto LAB_004502d0;
        }
        if (param_1 == 1000) {
          iVar3 = 8;
          pgVar1 = self;
          do {
            *(int *)(pgVar1 + 0x28b0) = *(int *)(pgVar1 + 0x29a0);
            *(int *)(pgVar1 + 0x28d8) = *(int *)(pgVar1 + 0x29c8);
            *(int *)(pgVar1 + 0x2888) = *(int *)(pgVar1 + 0x2978);
            pgVar1 = pgVar1 + 4;
            iVar3 = iVar3 + -1;
          } while (iVar3 != 0);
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
    graphicsclass_setpal_impl(reinterpret_cast<char *>(this), param_1, param_2);
}

