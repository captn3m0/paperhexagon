// shim: draw3dquad is a graphicsclass method; call it through the char* self/g.
static void d3se_draw3dquad(char *self, char *g, int a, int b, int c, int d, int e) {
    reinterpret_cast<graphicsclass *>(self)->draw3dquad(*reinterpret_cast<gameclass *>(g), a, b, c, d, e);
}


static void graphicsclass_draw3dscene_ending_impl(char *self, char *param_1)

{
  int iVar1;
  int iVar2;
  char *pgVar3;
  unsigned int uVar4;
  int iVar5;
  
  iVar1 = *(int *)(param_1 + 0xfc);
  if (iVar1 == 4) {
    d3se_draw3dquad(self, param_1, 1,2,8,7,1);
    d3se_draw3dquad(self, param_1, 3,0,6,9,1);
    d3se_draw3dquad(self, param_1, 0x12,0x13,0xd,0xc,2);
    d3se_draw3dquad(self, param_1, 0x13,0x14,0xe,0xd,2);
    d3se_draw3dquad(self, param_1, 0x14,0x15,0xf,0xe,2);
    d3se_draw3dquad(self, param_1, 0x15,0x12,0xc,0xf,2);
  }
  else if (iVar1 == 5) {
    d3se_draw3dquad(self, param_1, 1,2,8,7,1);
    d3se_draw3dquad(self, param_1, 3,4,10,9,1);
    d3se_draw3dquad(self, param_1, 0x18,0x19,0x1a,0x1b,8);
    d3se_draw3dquad(self, param_1, 0x12,0x13,0xd,0xc,2);
    d3se_draw3dquad(self, param_1, 0x13,0x14,0xe,0xd,2);
    d3se_draw3dquad(self, param_1, 0x14,0x15,0xf,0xe,2);
    d3se_draw3dquad(self, param_1, 0x15,0x16,0x10,0xf,2);
    d3se_draw3dquad(self, param_1, 0x16,0x12,0xc,0x10,2);
  }
  else if (iVar1 == 6) {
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
    pgVar3 = param_1 + 0x154;
    uVar4 = 0;
    do {
      if (((*(int *)pgVar3 < *(int *)(param_1 + 0x538c)) &&
          (*(int *)(pgVar3 + -4) < *(int *)(param_1 + 0xfc))) && (pgVar3[0xc] != (char)0x0)) {
        iVar2 = *(int *)(param_1 + 0x542c);
        iVar1 = uVar4 * 4;
        d3se_draw3dquad(self, param_1, iVar2 + iVar1,iVar2 + 1 + iVar1,iVar2 + 2 + iVar1,
                   iVar2 + 3 + iVar1,(uVar4 & 1) + 2);
      }
      uVar4 = uVar4 + 1;
      pgVar3 = pgVar3 + 0x14;
    } while ((int)uVar4 < *(int *)(param_1 + 0x2860));
  }
  return;
}

void graphicsclass::draw3dscene_ending(gameclass &param_1) {
    graphicsclass_draw3dscene_ending_impl(reinterpret_cast<char *>(this), reinterpret_cast<char *>(&param_1));
}

