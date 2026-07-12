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
  char *self = reinterpret_cast<char *>(this);
  char *param_1 = reinterpret_cast<char *>(&dev);
  if (param_2 == 0) {
    int uVar3 = ofGetScreenWidth();
    *(int *)(self + 0x18) = uVar3;
    param_4 = ofGetScreenHeight();
    param_3 = *(int *)(self + 0x18);
    *(int *)(self + 0x1c) = param_4;
  }
  else {
    *(int *)(self + 0x18) = param_3;
    *(int *)(self + 0x1c) = param_4;
  }
  int iVar1 = *(int *)(param_1 + 0xa8);
  int iVar2 = *(int *)(param_1 + 0xac);
  double dVar5 = (double)((float)param_3 / (float)iVar1);
  *(double *)(self + 0x20) = dVar5;
  double dVar6 = (double)((float)param_4 / (float)iVar2);
  *(double *)(self + 0x28) = dVar6;
  if (DAT_00788128 < (double)((float)param_3 / (float)param_4)) {
    *(double *)(self + 0x38) = 0.0;
    *(double *)(self + 0x20) = dVar6;
    double v = ((double)param_3 - (double)iVar1 * dVar6) * DAT_00788130;
    double r = v;
    if (v < DAT_007880b8) r = 0.0;
    *(double *)(self + 0x30) = r;
    return;
  }
  *(double *)(self + 0x30) = 0.0;
  *(double *)(self + 0x28) = dVar5;
  double v = ((double)param_4 - (double)iVar2 * dVar5) * DAT_00788130;
  double r = v;
  if (v < DAT_007880b8) r = 0.0;
  *(double *)(self + 0x38) = r;
}
