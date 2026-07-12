static const double DAT_00788070 = -600.0;
static const double DAT_00788078 = 0.1;
static const double DAT_00788080 = 1500.0;
static const double DAT_007880d0 = -0.0;



void gameclass::transformscene(graphicsclass &param_1_ref)

{
  char *self = reinterpret_cast<char *>(this);
  char *param_1 = reinterpret_cast<char *>(&param_1_ref);
  double dVar1;
  double dVar2;
  int iVar3;
  int iVar4;
  char *pgVar5;
  int iVar6;
  char *pgVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  
  *(unsigned long *)(self + 0x5360) = 0;
  iVar3 = *(int *)(self + 0x5418) + *(int *)(self + 0x541c) + *(int *)(self + 0x5420);
  *(int *)(self + 0x542c) = iVar3;
  if (0 < iVar3) {
    iVar3 = *(int *)(self + 0x5388);
    pgVar7 = self + 0x49f8;
    pgVar5 = self + 0x3be8;
    iVar6 = 0;
    do {
      *(int *)(self + 0x55a4) = -iVar3;
      rotatepointy(iVar6,-iVar3);
      iVar3 = 0;
      *(int *)(self + 0x55a0) = 0;
      if (-1 < *(int *)(self + 0x539c)) {
        iVar3 = *(int *)(self + 0x53a0);
        *(int *)(self + 0x55a0) = iVar3;
      }
      if (((*(int *)(self + 0x53bc) == 1) || (*(int *)(self + 0x557c) == 1)) ||
         (*(int *)(self + 0x53bc) == 4)) {
        iVar3 = iVar3 + *(int *)(self + 0x53c0);
        *(int *)(self + 0x55a0) = iVar3;
      }
      rotatepointx(iVar6,iVar3);
      iVar3 = *(int *)(self + 0x53bc);
      *(int *)(self + 0x55ac) = 0;
      if (iVar3 < 0) {
        if (iVar3 == -1) {
          if ((*(int *)(self + 0x54fc) == 3) || (self[0x550c] != (char)0x0)) {
            *(int *)(self + 0x55ac) = 1000;
            iVar4 = 1000;
            *(unsigned long *)(self + 0x5360) = 0xc082c00000000000;
            dVar10 = DAT_00788070;
          }
          else {
            *(double *)(pgVar5 + -0x12c0) = *(double *)(pgVar5 + -0x12c0) + 0.0;
            *(double *)(pgVar5 + -0x960) = *(double *)(pgVar5 + -0x960) + 0.0;
            *(double *)pgVar5 = DAT_00788080 + *(double *)pgVar5;
            rotatepointy(iVar6,-0x37);
            iVar4 = *(int *)(self + 0x55ac);
            dVar10 = *(double *)(self + 0x5360);
          }
        }
        else {
          if (iVar3 != -2) goto LAB_00417bd5;
          rotatepointx(iVar6,-*(int *)(self + 0x288c));
          iVar3 = *(int *)(param_1 + 0x114);
          iVar4 = *(int *)(self + 0x55ac);
          *(double *)(self + 0x5360) = (double)-iVar3;
          dVar10 = (double)-iVar3;
        }
      }
      else {
LAB_00417bd5:
        iVar4 = 0;
        dVar10 = *(double *)(self + 0x5360);
      }
      iVar3 = *(int *)(self + 0x5388);
      if (0xfa < *(int *)(self + 0xf0)) {
        iVar4 = iVar4 + -1000 + *(int *)(self + 0xf0) * 4;
      }
      iVar4 = iVar4 + *(int *)(self + 0x5500) + iVar3 * -5;
      *(int *)(self + 0x55ac) = iVar4;
      if (-1 < *(int *)(self + 0x5390)) {
        iVar4 = iVar4 + *(int *)(self + 0x5394);
        *(int *)(self + 0x55ac) = iVar4;
      }
      dVar1 = *(double *)(pgVar5 + -0x12c0);
      dVar2 = *(double *)(pgVar5 + -0x960);
      *(double *)(pgVar5 + -0x12c0) = dVar1 + 0.0;
      dVar9 = (double)iVar4 + *(double *)pgVar5;
      *(double *)(pgVar5 + -0x960) = dVar2 + 0.0;
      dVar8 = DAT_00788078;
      if (dVar9 == 0.0) {
        *(double *)pgVar5 = 0.1;
      }
      else {
        if (dVar9 < 0.0) {
          dVar9 = -dVar9;
        }
        *(double *)pgVar5 = dVar9;
        dVar8 = dVar9;
      }
      iVar6 = iVar6 + 1;
      pgVar5 = pgVar5 + 8;
      *(int *)pgVar7 =
           (int)(((double)*(int *)(param_1 + 8) - *(double *)(self + 0x5358)) +
                ((dVar1 + 0.0) * *(double *)(self + 0x5588)) / dVar8);
      *(int *)(pgVar7 + 0x4b0) =
           (int)(((double)*(int *)(param_1 + 0xc) - dVar10) +
                ((dVar2 + 0.0) * *(double *)(self + 0x5590)) / dVar8);
      pgVar7 = pgVar7 + 4;
    } while (iVar6 < *(int *)(self + 0x542c));
  }
  return;
}


