
/* gameclass::generatewave(int) */

void gameclass::generatewave(int param_1)

{
  char *self = reinterpret_cast<char *>(this);
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  char *pgVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  long lVar9;
  int iVar10;
  float fVar11;
  
  if (param_1 != 200) {
    if (200 < param_1) {
      if (param_1 == 0x193) {
        iVar2 = *(int *)(self + 0x2860);
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar2;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
            if ((int)lVar9 != -1) goto LAB_0041f67e;
          }
          iVar1 = iVar2 + 1;
          lVar9 = (long)iVar2;
          *(int *)(self + 0x2860) = iVar1;
        }
LAB_0041f67e:
        *(int *)(self + lVar9 * 0x14 + 0x150) = 0x14;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 1;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar1 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar1;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
            if ((int)lVar9 != -1) goto LAB_0041f6f6;
          }
          iVar2 = iVar1 + 1;
          lVar9 = (long)iVar1;
          *(int *)(self + 0x2860) = iVar2;
        }
LAB_0041f6f6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar2;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
            if ((int)lVar9 != -1) goto LAB_0041f776;
          }
          iVar1 = iVar2 + 1;
          lVar9 = (long)iVar2;
          *(int *)(self + 0x2860) = iVar1;
        }
LAB_0041f776:
        *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar1 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar1;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
            if ((int)lVar9 != -1) goto LAB_0041f7f6;
          }
          iVar2 = iVar1 + 1;
          lVar9 = (long)iVar1;
          *(int *)(self + 0x2860) = iVar2;
        }
LAB_0041f7f6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar1 = iVar2;
        if (iVar2 == 0) {
LAB_0041f898:
          *(int *)(self + 0x2860) = 1;
        }
        else {
          iVar1 = -1;
          iVar3 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar3;
              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                iVar4 = iVar2;
                iVar1 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar2);
LAB_0041f864:
            if (iVar1 != -1) goto LAB_0041f86f;
          }
LAB_00424c00:
          iVar1 = iVar2;
          *(int *)(self + 0x2860) = iVar1 + 1;
        }
LAB_0041f86f:
        pgVar5 = self + (long)iVar1 * 0x14;
        *(int *)(pgVar5 + 0x150) = 4;
        *(int *)(pgVar5 + 0x154) = 0x12c0;
      }
      else {
        if (param_1 < 0x194) {
          if (param_1 == 0x12d) {
            fVar11 = (float)ofRandom(5.0f);
            iVar2 = (int)fVar11;
            *(int *)(self + 0x28e4) = iVar2;
            if (iVar2 == 0) {
              fVar11 = (float)ofRandom(4.0f);
              iVar1 = (int)fVar11;
              iVar2 = *(int *)(self + 0x2860);
              *(int *)(self + 0x28e4) = iVar1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_0042aede;
                }
                iVar3 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar3;
              }
LAB_0042aede:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                  if ((int)lVar9 != -1) goto LAB_0042af56;
                }
                iVar2 = iVar3 + 1;
                lVar9 = (long)iVar3;
                *(int *)(self + 0x2860) = iVar2;
              }
LAB_0042af56:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1130;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              iVar1 = (iVar1 + 2) % 4;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_0042afe6;
                }
                iVar3 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar3;
              }
LAB_0042afe6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar2 = iVar3;
              }
              else {
                iVar2 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar4;
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      iVar7 = iVar3;
                      iVar2 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar3);
                  if (iVar2 != -1) goto LAB_0042b060;
                }
                *(int *)(self + 0x2860) = iVar3 + 1;
                iVar2 = iVar3;
              }
LAB_0042b060:
              pgVar5 = self + (long)iVar2 * 0x14;
              *(int *)(pgVar5 + 0x150) = iVar1;
LAB_0042b071:
              *(int *)(pgVar5 + 0x154) = 0x1130;
              *(int *)(pgVar5 + 0x158) = 200;
              *(int *)(pgVar5 + 0x15c) = 0;
              pgVar5[0x160] = 1;
              *(int *)(self + 0x2868) = 0x46;
              goto LAB_0041a550;
            }
            if (iVar2 == 1) {
              fVar11 = (float)ofRandom(4.0f);
              iVar1 = (int)fVar11;
              iVar2 = *(int *)(self + 0x2860);
              *(int *)(self + 0x28e4) = iVar1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar3 = 1;
                iVar4 = iVar2;
              }
              else {
                iVar4 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    iVar7 = iVar3;
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      iVar7 = iVar2;
                      iVar4 = iVar3;
                    }
                    iVar3 = iVar7 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                  if (iVar4 != -1) goto LAB_0042e09a;
                }
                *(int *)(self + 0x2860) = iVar2 + 1;
                iVar3 = iVar2 + 1;
                iVar4 = iVar2;
              }
LAB_0042e09a:
              *(int *)(self + (long)iVar4 * 0x14 + 0x150) = iVar1 % 4;
              *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
              *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
              self[(long)iVar4 * 0x14 + 0x160] = 1;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar2 = 1;
                iVar4 = iVar3;
              }
              else {
                iVar4 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar2;
                    if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                      iVar7 = iVar3;
                      iVar4 = iVar2;
                    }
                    iVar2 = iVar7 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                  if (iVar4 != -1) goto LAB_0042e12a;
                }
                *(int *)(self + 0x2860) = iVar3 + 1;
                iVar2 = iVar3 + 1;
                iVar4 = iVar3;
              }
LAB_0042e12a:
              *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 2) % 4;
              *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 0x11f8;
              *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
              self[(long)iVar4 * 0x14 + 0x160] = 1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar3 = 1;
                iVar4 = iVar2;
              }
              else {
                iVar4 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    iVar7 = iVar3;
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      iVar7 = iVar2;
                      iVar4 = iVar3;
                    }
                    iVar3 = iVar7 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                  if (iVar4 != -1) goto LAB_0042e1ba;
                }
                *(int *)(self + 0x2860) = iVar2 + 1;
                iVar3 = iVar2 + 1;
                iVar4 = iVar2;
              }
LAB_0042e1ba:
              *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 1) % 4;
              *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
              *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
              self[(long)iVar4 * 0x14 + 0x160] = 1;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar2 = iVar3;
              }
              else {
                iVar2 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar4;
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      iVar7 = iVar3;
                      iVar2 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar3);
                  if (iVar2 != -1) goto LAB_0042e248;
                }
                *(int *)(self + 0x2860) = iVar3 + 1;
                iVar2 = iVar3;
              }
LAB_0042e248:
              pgVar5 = self + (long)iVar2 * 0x14;
              *(int *)(pgVar5 + 0x150) = (iVar1 + 3) % 4;
LAB_0042dce9:
              *(int *)(pgVar5 + 0x154) = 4000;
              *(int *)(pgVar5 + 0x158) = 200;
              *(int *)(pgVar5 + 0x15c) = 0;
              pgVar5[0x160] = 1;
              *(int *)(self + 0x2868) = 0x55;
              goto LAB_0041a550;
            }
            if (iVar2 == 2) {
              fVar11 = (float)ofRandom(4.0f);
              iVar1 = (int)fVar11;
              iVar2 = *(int *)(self + 0x2860);
              *(int *)(self + 0x28e4) = iVar1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar3 = 1;
                iVar4 = iVar2;
              }
              else {
                iVar4 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    iVar7 = iVar3;
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      iVar7 = iVar2;
                      iVar4 = iVar3;
                    }
                    iVar3 = iVar7 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                  if (iVar4 != -1) goto LAB_0042eeba;
                }
                *(int *)(self + 0x2860) = iVar2 + 1;
                iVar3 = iVar2 + 1;
                iVar4 = iVar2;
              }
LAB_0042eeba:
              *(int *)(self + (long)iVar4 * 0x14 + 0x150) = iVar1 % 4;
              *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
              *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
              self[(long)iVar4 * 0x14 + 0x160] = 1;
              iVar2 = (iVar1 + 1) % 4;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar4 = 1;
                iVar7 = iVar3;
              }
              else {
                iVar7 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar8 = iVar4;
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      iVar8 = iVar3;
                      iVar7 = iVar4;
                    }
                    iVar4 = iVar8 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                  if (iVar7 != -1) goto LAB_0042ef50;
                }
                *(int *)(self + 0x2860) = iVar3 + 1;
                iVar4 = iVar3 + 1;
                iVar7 = iVar3;
              }
LAB_0042ef50:
              *(int *)(self + (long)iVar7 * 0x14 + 0x150) = iVar2;
              *(int *)(self + (long)iVar7 * 0x14 + 0x154) = 4000;
              *(int *)(self + (long)iVar7 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar7 * 0x14 + 0x15c) = 0;
              self[(long)iVar7 * 0x14 + 0x160] = 1;
              iVar3 = (iVar1 + 2) % 4;
              if (iVar4 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar7 = 1;
                iVar8 = iVar4;
              }
              else {
                iVar8 = -1;
                iVar7 = 0;
                if (0 < iVar4) {
                  do {
                    iVar10 = iVar7;
                    if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                      iVar10 = iVar4;
                      iVar8 = iVar7;
                    }
                    iVar7 = iVar10 + 1;
                  } while (iVar7 < iVar4);
                  iVar7 = iVar4;
                  if (iVar8 != -1) goto LAB_0042efea;
                }
                *(int *)(self + 0x2860) = iVar4 + 1;
                iVar7 = iVar4 + 1;
                iVar8 = iVar4;
              }
LAB_0042efea:
              *(int *)(self + (long)iVar8 * 0x14 + 0x150) = iVar3;
              *(int *)(self + (long)iVar8 * 0x14 + 0x154) = 4000;
              *(int *)(self + (long)iVar8 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar8 * 0x14 + 0x15c) = 0;
              self[(long)iVar8 * 0x14 + 0x160] = 1;
              if (iVar7 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar4 = 1;
                iVar8 = iVar7;
              }
              else {
                iVar8 = -1;
                iVar4 = 0;
                if (0 < iVar7) {
                  do {
                    iVar10 = iVar4;
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      iVar10 = iVar7;
                      iVar8 = iVar4;
                    }
                    iVar4 = iVar10 + 1;
                  } while (iVar4 < iVar7);
                  iVar4 = iVar7;
                  if (iVar8 != -1) goto LAB_0042f06a;
                }
                *(int *)(self + 0x2860) = iVar7 + 1;
                iVar4 = iVar7 + 1;
                iVar8 = iVar7;
              }
LAB_0042f06a:
              *(int *)(self + (long)iVar8 * 0x14 + 0x150) = iVar2;
              *(int *)(self + (long)iVar8 * 0x14 + 0x154) = 0x11f8;
              *(int *)(self + (long)iVar8 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar8 * 0x14 + 0x15c) = 0;
              self[(long)iVar8 * 0x14 + 0x160] = 1;
              if (iVar4 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar2 = 1;
                iVar7 = iVar4;
              }
              else {
                iVar7 = -1;
                iVar2 = 0;
                if (0 < iVar4) {
                  do {
                    iVar8 = iVar2;
                    if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                      iVar8 = iVar4;
                      iVar7 = iVar2;
                    }
                    iVar2 = iVar8 + 1;
                  } while (iVar2 < iVar4);
                  iVar2 = iVar4;
                  if (iVar7 != -1) goto LAB_0042f0ea;
                }
                *(int *)(self + 0x2860) = iVar4 + 1;
                iVar2 = iVar4 + 1;
                iVar7 = iVar4;
              }
LAB_0042f0ea:
              *(int *)(self + (long)iVar7 * 0x14 + 0x150) = iVar3;
              *(int *)(self + (long)iVar7 * 0x14 + 0x154) = 0x11f8;
              *(int *)(self + (long)iVar7 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar7 * 0x14 + 0x15c) = 0;
              self[(long)iVar7 * 0x14 + 0x160] = 1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar3 = iVar2;
              }
              else {
                iVar3 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    iVar7 = iVar4;
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      iVar7 = iVar2;
                      iVar3 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar2);
                  if (iVar3 != -1) goto LAB_0042f178;
                }
                *(int *)(self + 0x2860) = iVar2 + 1;
                iVar3 = iVar2;
              }
LAB_0042f178:
              pgVar5 = self + (long)iVar3 * 0x14;
              *(int *)(pgVar5 + 0x150) = (iVar1 + 3) % 4;
LAB_0042ee09:
              *(int *)(pgVar5 + 0x154) = 0x11f8;
              *(int *)(pgVar5 + 0x158) = 200;
              *(int *)(pgVar5 + 0x15c) = 0;
              pgVar5[0x160] = 1;
              *(int *)(self + 0x2868) = 0x55;
              goto LAB_0041a550;
            }
            if (iVar2 != 3) {
              if (iVar2 != 4) goto LAB_0041a550;
              fVar11 = (float)ofRandom(4.0f);
              iVar3 = (int)fVar11;
              iVar2 = *(int *)(self + 0x2860);
              *(int *)(self + 0x28e4) = iVar3;
              iVar1 = iVar3 % 4;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar4 = 1;
                iVar7 = iVar2;
              }
              else {
                iVar7 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    iVar8 = iVar4;
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      iVar8 = iVar2;
                      iVar7 = iVar4;
                    }
                    iVar4 = iVar8 + 1;
                  } while (iVar4 < iVar2);
                  iVar4 = iVar2;
                  if (iVar7 != -1) goto LAB_0041e4e8;
                }
                *(int *)(self + 0x2860) = iVar2 + 1;
                iVar4 = iVar2 + 1;
                iVar7 = iVar2;
              }
LAB_0041e4e8:
              *(int *)(self + (long)iVar7 * 0x14 + 0x150) = iVar1;
              *(int *)(self + (long)iVar7 * 0x14 + 0x154) = 4000;
              *(int *)(self + (long)iVar7 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar7 * 0x14 + 0x15c) = 0;
              self[(long)iVar7 * 0x14 + 0x160] = 1;
              iVar2 = (iVar3 + 1) % 4;
              if (iVar4 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar7 = 1;
                iVar8 = iVar4;
              }
              else {
                iVar8 = -1;
                iVar7 = 0;
                if (0 < iVar4) {
                  do {
                    iVar10 = iVar7;
                    if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                      iVar10 = iVar4;
                      iVar8 = iVar7;
                    }
                    iVar7 = iVar10 + 1;
                  } while (iVar7 < iVar4);
                  iVar7 = iVar4;
                  if (iVar8 != -1) goto LAB_0041e57a;
                }
                *(int *)(self + 0x2860) = iVar4 + 1;
                iVar7 = iVar4 + 1;
                iVar8 = iVar4;
              }
LAB_0041e57a:
              *(int *)(self + (long)iVar8 * 0x14 + 0x150) = iVar2;
              *(int *)(self + (long)iVar8 * 0x14 + 0x154) = 4000;
              *(int *)(self + (long)iVar8 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar8 * 0x14 + 0x15c) = 0;
              self[(long)iVar8 * 0x14 + 0x160] = 1;
              iVar4 = (iVar3 + 2) % 4;
              if (iVar7 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar8 = 1;
                iVar10 = iVar7;
              }
              else {
                iVar10 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    iVar6 = iVar8;
                    if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                      iVar6 = iVar7;
                      iVar10 = iVar8;
                    }
                    iVar8 = iVar6 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                  if (iVar10 != -1) goto LAB_0041e60b;
                }
                *(int *)(self + 0x2860) = iVar7 + 1;
                iVar8 = iVar7 + 1;
                iVar10 = iVar7;
              }
LAB_0041e60b:
              *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar4;
              *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 4000;
              *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
              self[(long)iVar10 * 0x14 + 0x160] = 1;
              if (iVar8 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar7 = 1;
                iVar10 = iVar8;
              }
              else {
                iVar10 = -1;
                iVar7 = 0;
                if (0 < iVar8) {
                  do {
                    iVar6 = iVar7;
                    if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                      iVar6 = iVar8;
                      iVar10 = iVar7;
                    }
                    iVar7 = iVar6 + 1;
                  } while (iVar7 < iVar8);
                  iVar7 = iVar8;
                  if (iVar10 != -1) goto LAB_0041e68b;
                }
                *(int *)(self + 0x2860) = iVar8 + 1;
                iVar7 = iVar8 + 1;
                iVar10 = iVar8;
              }
LAB_0041e68b:
              *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar1;
              *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 5000;
              *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
              self[(long)iVar10 * 0x14 + 0x160] = 1;
              if (iVar7 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar8 = 1;
                iVar10 = iVar7;
              }
              else {
                iVar10 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    iVar6 = iVar8;
                    if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                      iVar6 = iVar7;
                      iVar10 = iVar8;
                    }
                    iVar8 = iVar6 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                  if (iVar10 != -1) goto LAB_0041e70b;
                }
                *(int *)(self + 0x2860) = iVar7 + 1;
                iVar8 = iVar7 + 1;
                iVar10 = iVar7;
              }
LAB_0041e70b:
              *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar4;
              *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 5000;
              *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
              self[(long)iVar10 * 0x14 + 0x160] = 1;
              iVar3 = (iVar3 + 3) % 4;
              if (iVar8 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar7 = 1;
                iVar10 = iVar8;
              }
              else {
                iVar10 = -1;
                iVar7 = 0;
                if (0 < iVar8) {
                  do {
                    iVar6 = iVar7;
                    if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                      iVar6 = iVar8;
                      iVar10 = iVar7;
                    }
                    iVar7 = iVar6 + 1;
                  } while (iVar7 < iVar8);
                  iVar7 = iVar8;
                  if (iVar10 != -1) goto LAB_0041e7a3;
                }
                *(int *)(self + 0x2860) = iVar8 + 1;
                iVar7 = iVar8 + 1;
                iVar10 = iVar8;
              }
LAB_0041e7a3:
              *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar3;
              *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 5000;
              *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
              self[(long)iVar10 * 0x14 + 0x160] = 1;
              if (iVar7 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar8 = 1;
                iVar10 = iVar7;
              }
              else {
                iVar10 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    iVar6 = iVar8;
                    if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                      iVar6 = iVar7;
                      iVar10 = iVar8;
                    }
                    iVar8 = iVar6 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                  if (iVar10 != -1) goto LAB_0041e82b;
                }
                *(int *)(self + 0x2860) = iVar7 + 1;
                iVar8 = iVar7 + 1;
                iVar10 = iVar7;
              }
LAB_0041e82b:
              *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar1;
              *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 6000;
              *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
              self[(long)iVar10 * 0x14 + 0x160] = 1;
              if (iVar8 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar7 = 1;
                iVar10 = iVar8;
              }
              else {
                iVar10 = -1;
                iVar7 = 0;
                if (0 < iVar8) {
                  do {
                    iVar6 = iVar7;
                    if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                      iVar6 = iVar8;
                      iVar10 = iVar7;
                    }
                    iVar7 = iVar6 + 1;
                  } while (iVar7 < iVar8);
                  iVar7 = iVar8;
                  if (iVar10 != -1) goto LAB_0041e8ab;
                }
                *(int *)(self + 0x2860) = iVar8 + 1;
                iVar7 = iVar8 + 1;
                iVar10 = iVar8;
              }
LAB_0041e8ab:
              *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar2;
              *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 6000;
              *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
              self[(long)iVar10 * 0x14 + 0x160] = 1;
              if (iVar7 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar8 = 1;
                iVar10 = iVar7;
              }
              else {
                iVar10 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    iVar6 = iVar8;
                    if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                      iVar6 = iVar7;
                      iVar10 = iVar8;
                    }
                    iVar8 = iVar6 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                  if (iVar10 != -1) goto LAB_0041e92b;
                }
                *(int *)(self + 0x2860) = iVar7 + 1;
                iVar8 = iVar7 + 1;
                iVar10 = iVar7;
              }
LAB_0041e92b:
              *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar4;
              *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 6000;
              *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
              self[(long)iVar10 * 0x14 + 0x160] = 1;
              if (iVar8 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar7 = 1;
                iVar10 = iVar8;
              }
              else {
                iVar10 = -1;
                iVar7 = 0;
                if (0 < iVar8) {
                  do {
                    iVar6 = iVar7;
                    if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                      iVar6 = iVar8;
                      iVar10 = iVar7;
                    }
                    iVar7 = iVar6 + 1;
                  } while (iVar7 < iVar8);
                  iVar7 = iVar8;
                  if (iVar10 != -1) goto LAB_0041e9ab;
                }
                *(int *)(self + 0x2860) = iVar8 + 1;
                iVar7 = iVar8 + 1;
                iVar10 = iVar8;
              }
LAB_0041e9ab:
              *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar1;
              *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 7000;
              *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
              self[(long)iVar10 * 0x14 + 0x160] = 1;
              if (iVar7 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar8 = 1;
                iVar10 = iVar7;
              }
              else {
                iVar10 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    iVar6 = iVar8;
                    if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                      iVar6 = iVar7;
                      iVar10 = iVar8;
                    }
                    iVar8 = iVar6 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                  if (iVar10 != -1) goto LAB_0041ea2b;
                }
                *(int *)(self + 0x2860) = iVar7 + 1;
                iVar8 = iVar7 + 1;
                iVar10 = iVar7;
              }
LAB_0041ea2b:
              *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar4;
              *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 7000;
              *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
              self[(long)iVar10 * 0x14 + 0x160] = 1;
              if (iVar8 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar7 = 1;
                iVar10 = iVar8;
              }
              else {
                iVar10 = -1;
                iVar7 = 0;
                if (0 < iVar8) {
                  do {
                    iVar6 = iVar7;
                    if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                      iVar6 = iVar8;
                      iVar10 = iVar7;
                    }
                    iVar7 = iVar6 + 1;
                  } while (iVar7 < iVar8);
                  iVar7 = iVar8;
                  if (iVar10 != -1) goto LAB_0041eaab;
                }
                *(int *)(self + 0x2860) = iVar8 + 1;
                iVar7 = iVar8 + 1;
                iVar10 = iVar8;
              }
LAB_0041eaab:
              *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar3;
              *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 7000;
              *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
              self[(long)iVar10 * 0x14 + 0x160] = 1;
              if (iVar7 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar3 = 1;
                iVar8 = iVar7;
              }
              else {
                iVar8 = -1;
                iVar3 = 0;
                if (0 < iVar7) {
                  do {
                    iVar10 = iVar3;
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      iVar10 = iVar7;
                      iVar8 = iVar3;
                    }
                    iVar3 = iVar10 + 1;
                  } while (iVar3 < iVar7);
                  iVar3 = iVar7;
                  if (iVar8 != -1) goto LAB_0041eb2b;
                }
                *(int *)(self + 0x2860) = iVar7 + 1;
                iVar3 = iVar7 + 1;
                iVar8 = iVar7;
              }
LAB_0041eb2b:
              *(int *)(self + (long)iVar8 * 0x14 + 0x150) = iVar1;
              *(int *)(self + (long)iVar8 * 0x14 + 0x154) = 8000;
              *(int *)(self + (long)iVar8 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar8 * 0x14 + 0x15c) = 0;
              self[(long)iVar8 * 0x14 + 0x160] = 1;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar1 = 1;
                iVar7 = iVar3;
              }
              else {
                iVar7 = -1;
                iVar1 = 0;
                if (0 < iVar3) {
                  do {
                    iVar8 = iVar1;
                    if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                      iVar8 = iVar3;
                      iVar7 = iVar1;
                    }
                    iVar1 = iVar8 + 1;
                  } while (iVar1 < iVar3);
                  iVar1 = iVar3;
                  if (iVar7 != -1) goto LAB_0041ebaa;
                }
                *(int *)(self + 0x2860) = iVar3 + 1;
                iVar1 = iVar3 + 1;
                iVar7 = iVar3;
              }
LAB_0041ebaa:
              *(int *)(self + (long)iVar7 * 0x14 + 0x150) = iVar2;
              *(int *)(self + (long)iVar7 * 0x14 + 0x154) = 8000;
              *(int *)(self + (long)iVar7 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar7 * 0x14 + 0x15c) = 0;
              self[(long)iVar7 * 0x14 + 0x160] = 1;
              if (iVar1 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar2 = iVar1;
              }
              else {
                iVar2 = -1;
                iVar3 = 0;
                if (0 < iVar1) {
                  do {
                    iVar7 = iVar3;
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      iVar7 = iVar1;
                      iVar2 = iVar3;
                    }
                    iVar3 = iVar7 + 1;
                  } while (iVar3 < iVar1);
                  if (iVar2 != -1) goto LAB_0041ec28;
                }
                *(int *)(self + 0x2860) = iVar1 + 1;
                iVar2 = iVar1;
              }
LAB_0041ec28:
              *(int *)(self + (long)iVar2 * 0x14 + 0x150) = iVar4;
              *(int *)(self + (long)iVar2 * 0x14 + 0x154) = 8000;
              *(int *)(self + (long)iVar2 * 0x14 + 0x158) = 200;
              *(int *)(self + (long)iVar2 * 0x14 + 0x15c) = 0;
              self[(long)iVar2 * 0x14 + 0x160] = 1;
              *(int *)(self + 0x2868) = 0xfa;
              goto LAB_0041a550;
            }
            fVar11 = (float)ofRandom(4.0f);
            iVar1 = (int)fVar11;
            iVar2 = *(int *)(self + 0x2860);
            *(int *)(self + 0x28e4) = iVar1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              iVar3 = 1;
              iVar4 = iVar2;
            }
            else {
              iVar4 = -1;
              iVar3 = 0;
              if (0 < iVar2) {
                do {
                  iVar7 = iVar3;
                  if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                    iVar7 = iVar2;
                    iVar4 = iVar3;
                  }
                  iVar3 = iVar7 + 1;
                } while (iVar3 < iVar2);
                iVar3 = iVar2;
                if (iVar4 != -1) goto LAB_0042f218;
              }
              *(int *)(self + 0x2860) = iVar2 + 1;
              iVar3 = iVar2 + 1;
              iVar4 = iVar2;
            }
LAB_0042f218:
            *(int *)(self + (long)iVar4 * 0x14 + 0x150) = iVar1 % 4;
            *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
            *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
            *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
            self[(long)iVar4 * 0x14 + 0x160] = 1;
            if (iVar3 == 0) {
              *(int *)(self + 0x2860) = 1;
              iVar2 = 1;
              iVar4 = iVar3;
            }
            else {
              iVar4 = -1;
              iVar2 = 0;
              if (0 < iVar3) {
                do {
                  iVar7 = iVar2;
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    iVar7 = iVar3;
                    iVar4 = iVar2;
                  }
                  iVar2 = iVar7 + 1;
                } while (iVar2 < iVar3);
                iVar2 = iVar3;
                if (iVar4 != -1) goto LAB_0042f2aa;
              }
              *(int *)(self + 0x2860) = iVar3 + 1;
              iVar2 = iVar3 + 1;
              iVar4 = iVar3;
            }
LAB_0042f2aa:
            *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 1) % 4;
            *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
            *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
            *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
            self[(long)iVar4 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              iVar3 = iVar2;
            }
            else {
              iVar3 = -1;
              iVar4 = 0;
              if (0 < iVar2) {
                do {
                  iVar7 = iVar4;
                  if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                    iVar7 = iVar2;
                    iVar3 = iVar4;
                  }
                  iVar4 = iVar7 + 1;
                } while (iVar4 < iVar2);
                if (iVar3 != -1) goto LAB_0042f337;
              }
              *(int *)(self + 0x2860) = iVar2 + 1;
              iVar3 = iVar2;
            }
LAB_0042f337:
            pgVar5 = self + (long)iVar3 * 0x14;
            *(int *)(pgVar5 + 0x150) = (iVar1 + 2) % 4;
          }
          else {
            if (0x12d < param_1) {
              if (param_1 == 400) {
                iVar2 = *(int *)(self + 0x2860);
                if (iVar2 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  lVar9 = 0;
                  iVar1 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar1 = 0;
                  if (0 < iVar2) {
                    do {
                      if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                        lVar9 = (long)iVar1;
                        iVar1 = iVar2;
                      }
                      iVar1 = iVar1 + 1;
                    } while (iVar1 < iVar2);
                    iVar1 = iVar2;
                    if ((int)lVar9 != -1) goto LAB_00422f66;
                  }
                  iVar1 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  *(int *)(self + 0x2860) = iVar1;
                }
LAB_00422f66:
                *(int *)(self + lVar9 * 0x14 + 0x150) = 0x14;
                *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                *(int *)(self + lVar9 * 0x14 + 0x158) = 1;
                *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                self[lVar9 * 0x14 + 0x160] = 1;
                if (iVar1 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  lVar9 = 0;
                  iVar2 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar2 = 0;
                  if (0 < iVar1) {
                    do {
                      if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                        lVar9 = (long)iVar2;
                        iVar2 = iVar1;
                      }
                      iVar2 = iVar2 + 1;
                    } while (iVar2 < iVar1);
                    iVar2 = iVar1;
                    if ((int)lVar9 != -1) goto LAB_00422fe6;
                  }
                  iVar2 = iVar1 + 1;
                  lVar9 = (long)iVar1;
                  *(int *)(self + 0x2860) = iVar2;
                }
LAB_00422fe6:
                *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
                *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
                *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                self[lVar9 * 0x14 + 0x160] = 1;
                if (iVar2 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  lVar9 = 0;
                  iVar1 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar1 = 0;
                  if (0 < iVar2) {
                    do {
                      if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                        lVar9 = (long)iVar1;
                        iVar1 = iVar2;
                      }
                      iVar1 = iVar1 + 1;
                    } while (iVar1 < iVar2);
                    iVar1 = iVar2;
                    if ((int)lVar9 != -1) goto LAB_00423066;
                  }
                  iVar1 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  *(int *)(self + 0x2860) = iVar1;
                }
LAB_00423066:
                *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
                *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
                *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                self[lVar9 * 0x14 + 0x160] = 1;
                if (iVar1 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  lVar9 = 0;
                  iVar2 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar2 = 0;
                  if (0 < iVar1) {
                    do {
                      if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                        lVar9 = (long)iVar2;
                        iVar2 = iVar1;
                      }
                      iVar2 = iVar2 + 1;
                    } while (iVar2 < iVar1);
                    iVar2 = iVar1;
                    if ((int)lVar9 != -1) goto LAB_004230e6;
                  }
                  iVar2 = iVar1 + 1;
                  lVar9 = (long)iVar1;
                  *(int *)(self + 0x2860) = iVar2;
                }
LAB_004230e6:
                *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
                *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
                *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                self[lVar9 * 0x14 + 0x160] = 1;
                iVar1 = iVar2;
                if (iVar2 != 0) {
                  iVar1 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      iVar4 = iVar3;
                      if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                        iVar4 = iVar2;
                        iVar1 = iVar3;
                      }
                      iVar3 = iVar4 + 1;
                    } while (iVar3 < iVar2);
                    goto LAB_0041f864;
                  }
                  goto LAB_00424c00;
                }
              }
              else {
                if (param_1 < 0x191) {
                  if (param_1 != 0x12e) goto LAB_0041a550;
                  fVar11 = (float)ofRandom(4.0f);
                  iVar2 = (int)fVar11;
                  *(int *)(self + 0x28e4) = iVar2;
                  if (iVar2 == 0) {
                    fVar11 = (float)ofRandom(3.0f);
                    iVar1 = (int)fVar11;
                    iVar2 = *(int *)(self + 0x2860);
                    *(int *)(self + 0x28e4) = iVar1;
                    if (iVar2 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      lVar9 = 0;
                      iVar3 = 1;
                    }
                    else {
                      lVar9 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                            lVar9 = (long)iVar3;
                            iVar3 = iVar2;
                          }
                          iVar3 = iVar3 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                        if ((int)lVar9 != -1) goto LAB_0042b61e;
                      }
                      iVar3 = iVar2 + 1;
                      lVar9 = (long)iVar2;
                      *(int *)(self + 0x2860) = iVar3;
                    }
LAB_0042b61e:
                    *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
                    *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                    *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                    *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                    self[lVar9 * 0x14 + 0x160] = 1;
                    if (iVar3 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      lVar9 = 0;
                      iVar2 = 1;
                    }
                    else {
                      lVar9 = -1;
                      iVar2 = 0;
                      if (0 < iVar3) {
                        do {
                          if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                            lVar9 = (long)iVar2;
                            iVar2 = iVar3;
                          }
                          iVar2 = iVar2 + 1;
                        } while (iVar2 < iVar3);
                        iVar2 = iVar3;
                        if ((int)lVar9 != -1) goto LAB_0042b696;
                      }
                      iVar2 = iVar3 + 1;
                      lVar9 = (long)iVar3;
                      *(int *)(self + 0x2860) = iVar2;
                    }
LAB_0042b696:
                    *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
                    *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1130;
                    *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                    *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                    self[lVar9 * 0x14 + 0x160] = 1;
                    iVar1 = (iVar1 + 2) % 3;
                    if (iVar2 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      lVar9 = 0;
                      iVar3 = 1;
                    }
                    else {
                      lVar9 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                            lVar9 = (long)iVar3;
                            iVar3 = iVar2;
                          }
                          iVar3 = iVar3 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                        if ((int)lVar9 != -1) goto LAB_0042b726;
                      }
                      iVar3 = iVar2 + 1;
                      lVar9 = (long)iVar2;
                      *(int *)(self + 0x2860) = iVar3;
                    }
LAB_0042b726:
                    *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
                    *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                    *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                    *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                    self[lVar9 * 0x14 + 0x160] = 1;
                    iVar2 = iVar3;
                    if (iVar3 != 0) {
                      iVar2 = -1;
                      iVar4 = 0;
                      if (iVar3 < 1) goto LAB_0042bc1a;
                      do {
                        iVar7 = iVar4;
                        if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                          iVar7 = iVar3;
                          iVar2 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar3);
                      goto LAB_0042b284;
                    }
                    goto LAB_0042b2b0;
                  }
                  if (iVar2 != 1) {
                    if (iVar2 != 2) {
                      if (iVar2 != 3) goto LAB_0041a550;
                      fVar11 = (float)ofRandom(3.0f);
                      iVar1 = (int)fVar11;
                      iVar2 = *(int *)(self + 0x2860);
                      *(int *)(self + 0x28e4) = iVar1;
                      if (iVar2 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar3 = 1;
                        iVar4 = iVar2;
                      }
                      else {
                        iVar4 = -1;
                        iVar3 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar7 = iVar3;
                            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                              iVar7 = iVar2;
                              iVar4 = iVar3;
                            }
                            iVar3 = iVar7 + 1;
                          } while (iVar3 < iVar2);
                          iVar3 = iVar2;
                          if (iVar4 != -1) goto LAB_0041b2d8;
                        }
                        *(int *)(self + 0x2860) = iVar2 + 1;
                        iVar3 = iVar2 + 1;
                        iVar4 = iVar2;
                      }
LAB_0041b2d8:
                      *(int *)(self + (long)iVar4 * 0x14 + 0x150) = iVar1 % 3;
                      *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                      *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                      self[(long)iVar4 * 0x14 + 0x160] = 1;
                      iVar1 = (iVar1 + 1) % 3;
                      iVar2 = iVar3;
                      if (iVar3 == 0) goto LAB_0042ae41;
                      iVar2 = -1;
                      iVar4 = 0;
                      if (iVar3 < 1) goto LAB_0042bc28;
                      do {
                        iVar7 = iVar4;
                        if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                          iVar7 = iVar3;
                          iVar2 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar3);
                      goto LAB_0041b36c;
                    }
                    fVar11 = (float)ofRandom(3.0f);
                    iVar1 = (int)fVar11;
                    iVar2 = *(int *)(self + 0x2860);
                    *(int *)(self + 0x28e4) = iVar1;
                    if (iVar2 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar3 = 1;
                      iVar4 = iVar2;
                    }
                    else {
                      iVar4 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar7 = iVar3;
                          if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                            iVar7 = iVar2;
                            iVar4 = iVar3;
                          }
                          iVar3 = iVar7 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                        if (iVar4 != -1) goto LAB_0042ec40;
                      }
                      *(int *)(self + 0x2860) = iVar2 + 1;
                      iVar3 = iVar2 + 1;
                      iVar4 = iVar2;
                    }
LAB_0042ec40:
                    *(int *)(self + (long)iVar4 * 0x14 + 0x150) = iVar1 % 3;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                    self[(long)iVar4 * 0x14 + 0x160] = 1;
                    iVar2 = (iVar1 + 1) % 3;
                    if (iVar3 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar4 = 1;
                      iVar7 = iVar3;
                    }
                    else {
                      iVar7 = -1;
                      iVar4 = 0;
                      if (0 < iVar3) {
                        do {
                          iVar8 = iVar4;
                          if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                            iVar8 = iVar3;
                            iVar7 = iVar4;
                          }
                          iVar4 = iVar8 + 1;
                        } while (iVar4 < iVar3);
                        iVar4 = iVar3;
                        if (iVar7 != -1) goto LAB_0042ecd8;
                      }
                      *(int *)(self + 0x2860) = iVar3 + 1;
                      iVar4 = iVar3 + 1;
                      iVar7 = iVar3;
                    }
LAB_0042ecd8:
                    *(int *)(self + (long)iVar7 * 0x14 + 0x150) = iVar2;
                    *(int *)(self + (long)iVar7 * 0x14 + 0x154) = 4000;
                    *(int *)(self + (long)iVar7 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar7 * 0x14 + 0x15c) = 0;
                    self[(long)iVar7 * 0x14 + 0x160] = 1;
                    if (iVar4 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar3 = 1;
                      iVar7 = iVar4;
                    }
                    else {
                      iVar7 = -1;
                      iVar3 = 0;
                      if (0 < iVar4) {
                        do {
                          iVar8 = iVar3;
                          if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                            iVar8 = iVar4;
                            iVar7 = iVar3;
                          }
                          iVar3 = iVar8 + 1;
                        } while (iVar3 < iVar4);
                        iVar3 = iVar4;
                        if (iVar7 != -1) goto LAB_0042ed58;
                      }
                      *(int *)(self + 0x2860) = iVar4 + 1;
                      iVar3 = iVar4 + 1;
                      iVar7 = iVar4;
                    }
LAB_0042ed58:
                    *(int *)(self + (long)iVar7 * 0x14 + 0x150) = iVar2;
                    *(int *)(self + (long)iVar7 * 0x14 + 0x154) = 0x11f8;
                    *(int *)(self + (long)iVar7 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar7 * 0x14 + 0x15c) = 0;
                    self[(long)iVar7 * 0x14 + 0x160] = 1;
                    if (iVar3 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar2 = iVar3;
                    }
                    else {
                      iVar2 = -1;
                      iVar4 = 0;
                      if (0 < iVar3) {
                        do {
                          iVar7 = iVar4;
                          if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                            iVar7 = iVar3;
                            iVar2 = iVar4;
                          }
                          iVar4 = iVar7 + 1;
                        } while (iVar4 < iVar3);
                        if (iVar2 != -1) goto LAB_0042edf8;
                      }
                      *(int *)(self + 0x2860) = iVar3 + 1;
                      iVar2 = iVar3;
                    }
LAB_0042edf8:
                    pgVar5 = self + (long)iVar2 * 0x14;
                    *(int *)(pgVar5 + 0x150) = (iVar1 + 2) % 3;
                    goto LAB_0042ee09;
                  }
                  fVar11 = (float)ofRandom(3.0f);
                  iVar1 = (int)fVar11;
                  iVar2 = *(int *)(self + 0x2860);
                  *(int *)(self + 0x28e4) = iVar1;
                  if (iVar2 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    iVar3 = 1;
                    iVar4 = iVar2;
                  }
                  else {
                    iVar4 = -1;
                    iVar3 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar7 = iVar3;
                        if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                          iVar7 = iVar2;
                          iVar4 = iVar3;
                        }
                        iVar3 = iVar7 + 1;
                      } while (iVar3 < iVar2);
                      iVar3 = iVar2;
                      if (iVar4 != -1) goto LAB_0042dba8;
                    }
                    *(int *)(self + 0x2860) = iVar2 + 1;
                    iVar3 = iVar2 + 1;
                    iVar4 = iVar2;
                  }
LAB_0042dba8:
                  *(int *)(self + (long)iVar4 * 0x14 + 0x150) = iVar1 % 3;
                  *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                  *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                  *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                  self[(long)iVar4 * 0x14 + 0x160] = 1;
                  if (iVar3 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    iVar2 = 1;
                    iVar4 = iVar3;
                  }
                  else {
                    iVar4 = -1;
                    iVar2 = 0;
                    if (0 < iVar3) {
                      do {
                        iVar7 = iVar2;
                        if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                          iVar7 = iVar3;
                          iVar4 = iVar2;
                        }
                        iVar2 = iVar7 + 1;
                      } while (iVar2 < iVar3);
                      iVar2 = iVar3;
                      if (iVar4 != -1) goto LAB_0042dc40;
                    }
                    *(int *)(self + 0x2860) = iVar3 + 1;
                    iVar2 = iVar3 + 1;
                    iVar4 = iVar3;
                  }
LAB_0042dc40:
                  *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 2) % 3;
                  *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 0x11f8;
                  *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                  *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                  self[(long)iVar4 * 0x14 + 0x160] = 1;
                  if (iVar2 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    iVar3 = iVar2;
                  }
                  else {
                    iVar3 = -1;
                    iVar4 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar7 = iVar4;
                        if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                          iVar7 = iVar2;
                          iVar3 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar2);
                      if (iVar3 != -1) goto LAB_0042dcd8;
                    }
                    *(int *)(self + 0x2860) = iVar2 + 1;
                    iVar3 = iVar2;
                  }
LAB_0042dcd8:
                  pgVar5 = self + (long)iVar3 * 0x14;
                  *(int *)(pgVar5 + 0x150) = (iVar1 + 1) % 3;
                  goto LAB_0042dce9;
                }
                if (param_1 == 0x191) {
                  iVar2 = *(int *)(self + 0x2860);
                  if (iVar2 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                      if ((int)lVar9 != -1) goto LAB_00426ade;
                    }
                    iVar1 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    *(int *)(self + 0x2860) = iVar1;
                  }
LAB_00426ade:
                  *(int *)(self + lVar9 * 0x14 + 0x150) = 0x14;
                  *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                  *(int *)(self + lVar9 * 0x14 + 0x158) = 1;
                  *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                  self[lVar9 * 0x14 + 0x160] = 1;
                  if (iVar1 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                      if ((int)lVar9 != -1) goto LAB_00426b56;
                    }
                    iVar2 = iVar1 + 1;
                    lVar9 = (long)iVar1;
                    *(int *)(self + 0x2860) = iVar2;
                  }
LAB_00426b56:
                  *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
                  *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
                  *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                  *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                  self[lVar9 * 0x14 + 0x160] = 1;
                  if (iVar2 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                      if ((int)lVar9 != -1) goto LAB_00426bd6;
                    }
                    iVar1 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    *(int *)(self + 0x2860) = iVar1;
                  }
LAB_00426bd6:
                  *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
                  *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
                  *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                  *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                  self[lVar9 * 0x14 + 0x160] = 1;
                  if (iVar1 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                      if ((int)lVar9 != -1) goto LAB_00426c56;
                    }
                    iVar2 = iVar1 + 1;
                    lVar9 = (long)iVar1;
                    *(int *)(self + 0x2860) = iVar2;
                  }
LAB_00426c56:
                  *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
                  *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
                  *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                  *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                  self[lVar9 * 0x14 + 0x160] = 1;
                  iVar1 = iVar2;
                  if (iVar2 != 0) {
                    iVar1 = -1;
                    iVar3 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar4 = iVar3;
                        if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                          iVar4 = iVar2;
                          iVar1 = iVar3;
                        }
                        iVar3 = iVar4 + 1;
                      } while (iVar3 < iVar2);
                      goto LAB_0041f864;
                    }
                    goto LAB_00424c00;
                  }
                }
                else {
                  if (param_1 != 0x192) goto LAB_0041a550;
                  iVar2 = *(int *)(self + 0x2860);
                  if (iVar2 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                      if ((int)lVar9 != -1) goto LAB_00426896;
                    }
                    iVar1 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    *(int *)(self + 0x2860) = iVar1;
                  }
LAB_00426896:
                  *(int *)(self + lVar9 * 0x14 + 0x150) = 0x14;
                  *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                  *(int *)(self + lVar9 * 0x14 + 0x158) = 1;
                  *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                  self[lVar9 * 0x14 + 0x160] = 1;
                  if (iVar1 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                      if ((int)lVar9 != -1) goto LAB_00426916;
                    }
                    iVar2 = iVar1 + 1;
                    lVar9 = (long)iVar1;
                    *(int *)(self + 0x2860) = iVar2;
                  }
LAB_00426916:
                  *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
                  *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
                  *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                  *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                  self[lVar9 * 0x14 + 0x160] = 1;
                  if (iVar2 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                      if ((int)lVar9 != -1) goto LAB_00426996;
                    }
                    iVar1 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    *(int *)(self + 0x2860) = iVar1;
                  }
LAB_00426996:
                  *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
                  *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
                  *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                  *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                  self[lVar9 * 0x14 + 0x160] = 1;
                  if (iVar1 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                      if ((int)lVar9 != -1) goto LAB_00426a16;
                    }
                    iVar2 = iVar1 + 1;
                    lVar9 = (long)iVar1;
                    *(int *)(self + 0x2860) = iVar2;
                  }
LAB_00426a16:
                  *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
                  *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
                  *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                  *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                  self[lVar9 * 0x14 + 0x160] = 1;
                  iVar1 = iVar2;
                  if (iVar2 != 0) {
                    iVar1 = -1;
                    iVar3 = 0;
                    if (iVar2 < 1) goto LAB_00424c00;
                    do {
                      iVar4 = iVar3;
                      if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                        iVar4 = iVar2;
                        iVar1 = iVar3;
                      }
                      iVar3 = iVar4 + 1;
                    } while (iVar3 < iVar2);
                    goto LAB_0041f864;
                  }
                }
              }
              goto LAB_0041f898;
            }
            if (param_1 == 0xca) {
              fVar11 = (float)ofRandom(4.0f);
              iVar2 = (int)fVar11;
              *(int *)(self + 0x28e4) = iVar2;
              if (iVar2 == 0) {
                fVar11 = (float)ofRandom(6.0f);
                iVar1 = (int)fVar11;
                iVar2 = *(int *)(self + 0x2860);
                *(int *)(self + 0x28e4) = iVar1;
                if (iVar2 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  lVar9 = 0;
                  iVar3 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                        lVar9 = (long)iVar3;
                        iVar3 = iVar2;
                      }
                      iVar3 = iVar3 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                    if ((int)lVar9 != -1) goto LAB_0042b106;
                  }
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  *(int *)(self + 0x2860) = iVar3;
                }
LAB_0042b106:
                *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
                *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                self[lVar9 * 0x14 + 0x160] = 1;
                if (iVar3 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  lVar9 = 0;
                  iVar2 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar2 = 0;
                  if (0 < iVar3) {
                    do {
                      if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                        lVar9 = (long)iVar2;
                        iVar2 = iVar3;
                      }
                      iVar2 = iVar2 + 1;
                    } while (iVar2 < iVar3);
                    iVar2 = iVar3;
                    if ((int)lVar9 != -1) goto LAB_0042b17e;
                  }
                  iVar2 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  *(int *)(self + 0x2860) = iVar2;
                }
LAB_0042b17e:
                *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
                *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1130;
                *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                self[lVar9 * 0x14 + 0x160] = 1;
                iVar1 = (iVar1 + 3) % 6;
                if (iVar2 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  lVar9 = 0;
                  iVar3 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                        lVar9 = (long)iVar3;
                        iVar3 = iVar2;
                      }
                      iVar3 = iVar3 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                    if ((int)lVar9 != -1) goto LAB_0042b216;
                  }
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  *(int *)(self + 0x2860) = iVar3;
                }
LAB_0042b216:
                *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
                *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                self[lVar9 * 0x14 + 0x160] = 1;
                iVar2 = iVar3;
                if (iVar3 == 0) {
LAB_0042b2b0:
                  *(int *)(self + 0x2860) = 1;
                }
                else {
                  iVar2 = -1;
                  iVar4 = 0;
                  if (0 < iVar3) {
                    do {
                      iVar7 = iVar4;
                      if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                        iVar7 = iVar3;
                        iVar2 = iVar4;
                      }
                      iVar4 = iVar7 + 1;
                    } while (iVar4 < iVar3);
LAB_0042b284:
                    if (iVar2 != -1) goto LAB_0042b290;
                  }
LAB_0042bc1a:
                  iVar2 = iVar3;
                  *(int *)(self + 0x2860) = iVar2 + 1;
                }
LAB_0042b290:
                pgVar5 = self + (long)iVar2 * 0x14;
                *(int *)(pgVar5 + 0x150) = iVar1;
                goto LAB_0042b071;
              }
              if (iVar2 == 1) {
                fVar11 = (float)ofRandom(6.0f);
                iVar1 = (int)fVar11;
                *(int *)(self + 0x28e4) = iVar1;
                iVar2 = *(int *)(self + 0x2860);
                if (iVar2 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  iVar3 = 1;
                  iVar4 = iVar2;
                }
                else {
                  iVar4 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      iVar7 = iVar3;
                      if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                        iVar7 = iVar2;
                        iVar4 = iVar3;
                      }
                      iVar3 = iVar7 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                    if (iVar4 != -1) goto LAB_0042ddb2;
                  }
                  *(int *)(self + 0x2860) = iVar2 + 1;
                  iVar3 = iVar2 + 1;
                  iVar4 = iVar2;
                }
LAB_0042ddb2:
                *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 1) % 6;
                *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                self[(long)iVar4 * 0x14 + 0x160] = 1;
                if (iVar3 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  iVar2 = 1;
                  iVar4 = iVar3;
                }
                else {
                  iVar4 = -1;
                  iVar2 = 0;
                  if (0 < iVar3) {
                    do {
                      iVar7 = iVar2;
                      if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                        iVar7 = iVar3;
                        iVar4 = iVar2;
                      }
                      iVar2 = iVar7 + 1;
                    } while (iVar2 < iVar3);
                    iVar2 = iVar3;
                    if (iVar4 != -1) goto LAB_0042de52;
                  }
                  *(int *)(self + 0x2860) = iVar3 + 1;
                  iVar2 = iVar3 + 1;
                  iVar4 = iVar3;
                }
LAB_0042de52:
                *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 2) % 6;
                *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                self[(long)iVar4 * 0x14 + 0x160] = 1;
                if (iVar2 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  iVar4 = 1;
                  iVar3 = iVar2;
                }
                else {
                  iVar3 = -1;
                  iVar4 = 0;
                  if (0 < iVar2) {
                    do {
                      iVar7 = iVar4;
                      if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                        iVar7 = iVar2;
                        iVar3 = iVar4;
                      }
                      iVar4 = iVar7 + 1;
                    } while (iVar4 < iVar2);
                    iVar4 = iVar2;
                    if (iVar3 != -1) goto LAB_0042def2;
                  }
                  *(int *)(self + 0x2860) = iVar2 + 1;
                  iVar4 = iVar2 + 1;
                  iVar3 = iVar2;
                }
LAB_0042def2:
                *(int *)(self + (long)iVar3 * 0x14 + 0x150) = (iVar1 + 3) % 6;
                *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                self[(long)iVar3 * 0x14 + 0x160] = 1;
                if (iVar4 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  iVar3 = 1;
                  iVar2 = iVar4;
                }
                else {
                  iVar2 = -1;
                  iVar3 = 0;
                  if (0 < iVar4) {
                    do {
                      iVar7 = iVar3;
                      if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                        iVar7 = iVar4;
                        iVar2 = iVar3;
                      }
                      iVar3 = iVar7 + 1;
                    } while (iVar3 < iVar4);
                    iVar3 = iVar4;
                    if (iVar2 != -1) goto LAB_0042df92;
                  }
                  *(int *)(self + 0x2860) = iVar4 + 1;
                  iVar3 = iVar4 + 1;
                  iVar2 = iVar4;
                }
LAB_0042df92:
                *(int *)(self + (long)iVar2 * 0x14 + 0x150) = (iVar1 + 4) % 6;
                *(int *)(self + (long)iVar2 * 0x14 + 0x154) = 4000;
                *(int *)(self + (long)iVar2 * 0x14 + 0x158) = 200;
                *(int *)(self + (long)iVar2 * 0x14 + 0x15c) = 0;
                self[(long)iVar2 * 0x14 + 0x160] = 1;
                iVar1 = (iVar1 + 5) % 6;
                iVar2 = iVar3;
                if (iVar3 == 0) goto LAB_0042ae41;
                iVar2 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar4;
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      iVar7 = iVar3;
                      iVar2 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar3);
                  goto LAB_0041b36c;
                }
              }
              else {
                if (iVar2 == 2) {
                  fVar11 = (float)ofRandom(6.0f);
                  iVar1 = (int)fVar11;
                  iVar2 = *(int *)(self + 0x2860);
                  *(int *)(self + 0x28e4) = iVar1;
                  if (iVar2 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    iVar3 = 1;
                    iVar4 = iVar2;
                  }
                  else {
                    iVar4 = -1;
                    iVar3 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar7 = iVar3;
                        if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                          iVar7 = iVar2;
                          iVar4 = iVar3;
                        }
                        iVar3 = iVar7 + 1;
                      } while (iVar3 < iVar2);
                      iVar3 = iVar2;
                      if (iVar4 != -1) goto LAB_0042e8d8;
                    }
                    *(int *)(self + 0x2860) = iVar2 + 1;
                    iVar3 = iVar2 + 1;
                    iVar4 = iVar2;
                  }
LAB_0042e8d8:
                  *(int *)(self + (long)iVar4 * 0x14 + 0x150) = iVar1 % 6;
                  *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                  *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                  *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                  self[(long)iVar4 * 0x14 + 0x160] = 1;
                  iVar2 = (iVar1 + 2) % 6;
                  if (iVar3 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    iVar4 = 1;
                    iVar7 = iVar3;
                  }
                  else {
                    iVar7 = -1;
                    iVar4 = 0;
                    if (0 < iVar3) {
                      do {
                        iVar8 = iVar4;
                        if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                          iVar8 = iVar3;
                          iVar7 = iVar4;
                        }
                        iVar4 = iVar8 + 1;
                      } while (iVar4 < iVar3);
                      iVar4 = iVar3;
                      if (iVar7 != -1) goto LAB_0042e980;
                    }
                    *(int *)(self + 0x2860) = iVar3 + 1;
                    iVar4 = iVar3 + 1;
                    iVar7 = iVar3;
                  }
LAB_0042e980:
                  *(int *)(self + (long)iVar7 * 0x14 + 0x150) = iVar2;
                  *(int *)(self + (long)iVar7 * 0x14 + 0x154) = 4000;
                  *(int *)(self + (long)iVar7 * 0x14 + 0x158) = 200;
                  *(int *)(self + (long)iVar7 * 0x14 + 0x15c) = 0;
                  self[(long)iVar7 * 0x14 + 0x160] = 1;
                  iVar3 = (iVar1 + 4) % 6;
                  if (iVar4 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    iVar7 = 1;
                    iVar8 = iVar4;
                  }
                  else {
                    iVar8 = -1;
                    iVar7 = 0;
                    if (0 < iVar4) {
                      do {
                        iVar10 = iVar7;
                        if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                          iVar10 = iVar4;
                          iVar8 = iVar7;
                        }
                        iVar7 = iVar10 + 1;
                      } while (iVar7 < iVar4);
                      iVar7 = iVar4;
                      if (iVar8 != -1) goto LAB_0042ea2a;
                    }
                    *(int *)(self + 0x2860) = iVar4 + 1;
                    iVar7 = iVar4 + 1;
                    iVar8 = iVar4;
                  }
LAB_0042ea2a:
                  *(int *)(self + (long)iVar8 * 0x14 + 0x150) = iVar3;
                  *(int *)(self + (long)iVar8 * 0x14 + 0x154) = 4000;
                  *(int *)(self + (long)iVar8 * 0x14 + 0x158) = 200;
                  *(int *)(self + (long)iVar8 * 0x14 + 0x15c) = 0;
                  self[(long)iVar8 * 0x14 + 0x160] = 1;
                  if (iVar7 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    iVar4 = 1;
                    iVar8 = iVar7;
                  }
                  else {
                    iVar8 = -1;
                    iVar4 = 0;
                    if (0 < iVar7) {
                      do {
                        iVar10 = iVar4;
                        if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                          iVar10 = iVar7;
                          iVar8 = iVar4;
                        }
                        iVar4 = iVar10 + 1;
                      } while (iVar4 < iVar7);
                      iVar4 = iVar7;
                      if (iVar8 != -1) goto LAB_0042eaaa;
                    }
                    *(int *)(self + 0x2860) = iVar7 + 1;
                    iVar4 = iVar7 + 1;
                    iVar8 = iVar7;
                  }
LAB_0042eaaa:
                  *(int *)(self + (long)iVar8 * 0x14 + 0x150) = iVar1 % 6;
                  *(int *)(self + (long)iVar8 * 0x14 + 0x154) = 0x1130;
                  *(int *)(self + (long)iVar8 * 0x14 + 0x158) = 200;
                  *(int *)(self + (long)iVar8 * 0x14 + 0x15c) = 0;
                  self[(long)iVar8 * 0x14 + 0x160] = 1;
                  if (iVar4 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    iVar1 = 1;
                    iVar7 = iVar4;
                  }
                  else {
                    iVar7 = -1;
                    iVar1 = 0;
                    if (0 < iVar4) {
                      do {
                        iVar8 = iVar1;
                        if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                          iVar8 = iVar4;
                          iVar7 = iVar1;
                        }
                        iVar1 = iVar8 + 1;
                      } while (iVar1 < iVar4);
                      iVar1 = iVar4;
                      if (iVar7 != -1) goto LAB_0042eb28;
                    }
                    *(int *)(self + 0x2860) = iVar4 + 1;
                    iVar1 = iVar4 + 1;
                    iVar7 = iVar4;
                  }
LAB_0042eb28:
                  *(int *)(self + (long)iVar7 * 0x14 + 0x150) = iVar2;
                  *(int *)(self + (long)iVar7 * 0x14 + 0x154) = 0x1130;
                  *(int *)(self + (long)iVar7 * 0x14 + 0x158) = 200;
                  *(int *)(self + (long)iVar7 * 0x14 + 0x15c) = 0;
                  self[(long)iVar7 * 0x14 + 0x160] = 1;
                  if (iVar1 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    iVar2 = iVar1;
                  }
                  else {
                    iVar2 = -1;
                    iVar4 = 0;
                    if (0 < iVar1) {
                      do {
                        iVar7 = iVar4;
                        if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                          iVar7 = iVar1;
                          iVar2 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar1);
                      if (iVar2 != -1) goto LAB_0042eba8;
                    }
                    *(int *)(self + 0x2860) = iVar1 + 1;
                    iVar2 = iVar1;
                  }
LAB_0042eba8:
                  pgVar5 = self + (long)iVar2 * 0x14;
                  *(int *)(pgVar5 + 0x150) = iVar3;
LAB_0042e819:
                  *(int *)(pgVar5 + 0x154) = 0x1130;
                  *(int *)(pgVar5 + 0x158) = 200;
                  *(int *)(pgVar5 + 0x15c) = 0;
                  pgVar5[0x160] = 1;
                  *(int *)(self + 0x2868) = 0x3c;
                  goto LAB_0041a550;
                }
                if (iVar2 != 3) goto LAB_0041a550;
                fVar11 = (float)ofRandom(6.0f);
                iVar1 = (int)fVar11;
                iVar2 = *(int *)(self + 0x2860);
                *(int *)(self + 0x28e4) = iVar1;
                if (iVar2 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  iVar3 = 1;
                  iVar4 = iVar2;
                }
                else {
                  iVar4 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      iVar7 = iVar3;
                      if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                        iVar7 = iVar2;
                        iVar4 = iVar3;
                      }
                      iVar3 = iVar7 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                    if (iVar4 != -1) goto LAB_0041fb10;
                  }
                  *(int *)(self + 0x2860) = iVar2 + 1;
                  iVar3 = iVar2 + 1;
                  iVar4 = iVar2;
                }
LAB_0041fb10:
                *(int *)(self + (long)iVar4 * 0x14 + 0x150) = iVar1 % 6;
                *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                self[(long)iVar4 * 0x14 + 0x160] = 1;
                if (iVar3 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  iVar2 = 1;
                  iVar4 = iVar3;
                }
                else {
                  iVar4 = -1;
                  iVar2 = 0;
                  if (0 < iVar3) {
                    do {
                      iVar7 = iVar2;
                      if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                        iVar7 = iVar3;
                        iVar4 = iVar2;
                      }
                      iVar2 = iVar7 + 1;
                    } while (iVar2 < iVar3);
                    iVar2 = iVar3;
                    if (iVar4 != -1) goto LAB_0041fba8;
                  }
                  *(int *)(self + 0x2860) = iVar3 + 1;
                  iVar2 = iVar3 + 1;
                  iVar4 = iVar3;
                }
LAB_0041fba8:
                *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 1) % 6;
                *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                self[(long)iVar4 * 0x14 + 0x160] = 1;
                if (iVar2 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  iVar3 = 1;
                  iVar4 = iVar2;
                }
                else {
                  iVar4 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      iVar7 = iVar3;
                      if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                        iVar7 = iVar2;
                        iVar4 = iVar3;
                      }
                      iVar3 = iVar7 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                    if (iVar4 != -1) goto LAB_0041fc48;
                  }
                  *(int *)(self + 0x2860) = iVar2 + 1;
                  iVar3 = iVar2 + 1;
                  iVar4 = iVar2;
                }
LAB_0041fc48:
                *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 2) % 6;
                *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                self[(long)iVar4 * 0x14 + 0x160] = 1;
                iVar1 = (iVar1 + 4) % 6;
                iVar2 = iVar3;
                if (iVar3 == 0) {
LAB_0042ae41:
                  *(int *)(self + 0x2860) = 1;
                  goto LAB_0041b378;
                }
                iVar2 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar4;
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      iVar7 = iVar3;
                      iVar2 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar3);
                  goto LAB_0041b36c;
                }
              }
LAB_0042bc28:
              iVar2 = iVar3;
              *(int *)(self + 0x2860) = iVar2 + 1;
LAB_0041b378:
              lVar9 = (long)iVar2;
            }
            else {
              if (param_1 < 0xca) {
                fVar11 = (float)ofRandom(6.0f);
                iVar2 = (int)fVar11;
                *(int *)(self + 0x28e4) = iVar2;
                if (iVar2 == 0) {
                  iVar2 = *(int *)(self + 0x2860);
                  if (iVar2 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    if (0 < iVar2) {
                      iVar1 = 0;
                      do {
                        if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                      if ((int)lVar9 != -1) goto LAB_0041f90e;
                    }
                    iVar1 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    *(int *)(self + 0x2860) = iVar1;
                  }
LAB_0041f90e:
                  *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
                  *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                  *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
                  *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                  self[lVar9 * 0x14 + 0x160] = 1;
                  if (iVar1 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                      if ((int)lVar9 != -1) goto LAB_0041f986;
                    }
                    iVar2 = iVar1 + 1;
                    lVar9 = (long)iVar1;
                    *(int *)(self + 0x2860) = iVar2;
                  }
LAB_0041f986:
                  *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
                  *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                  *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
                  *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                  self[lVar9 * 0x14 + 0x160] = 1;
                  if (iVar2 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    iVar1 = iVar2;
                  }
                  else {
                    iVar1 = -1;
                    iVar3 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar4 = iVar3;
                        if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                          iVar4 = iVar2;
                          iVar1 = iVar3;
                        }
                        iVar3 = iVar4 + 1;
                      } while (iVar3 < iVar2);
                      if (iVar1 != -1) goto LAB_0041fa07;
                    }
                    *(int *)(self + 0x2860) = iVar2 + 1;
                    iVar1 = iVar2;
                  }
LAB_0041fa07:
                  pgVar5 = self + (long)iVar1 * 0x14;
                  *(int *)(pgVar5 + 0x150) = 4;
                }
                else {
                  if (iVar2 != 1) {
                    if (iVar2 != 2) {
                      if (iVar2 != 3) {
                        if (iVar2 == 4) {
                          iVar2 = *(int *)(self + 0x2860);
                          if (iVar2 == 0) {
                            *(int *)(self + 0x2860) = 1;
                            iVar1 = 1;
                            iVar3 = iVar2;
                          }
                          else {
                            iVar3 = -1;
                            iVar1 = 0;
                            if (0 < iVar2) {
                              do {
                                iVar4 = iVar1;
                                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                                  iVar4 = iVar2;
                                  iVar3 = iVar1;
                                }
                                iVar1 = iVar4 + 1;
                              } while (iVar1 < iVar2);
                              iVar1 = iVar2;
                              if (iVar3 != -1) goto LAB_0042fb3c;
                            }
                            *(int *)(self + 0x2860) = iVar2 + 1;
                            iVar1 = iVar2 + 1;
                            iVar3 = iVar2;
                          }
LAB_0042fb3c:
                          *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 1;
                          *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                          *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                          *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                          self[(long)iVar3 * 0x14 + 0x160] = 1;
                          if (iVar1 == 0) {
                            *(int *)(self + 0x2860) = 1;
                            iVar2 = 1;
                            iVar3 = iVar1;
                          }
                          else {
                            iVar3 = -1;
                            iVar2 = 0;
                            if (0 < iVar1) {
                              do {
                                iVar4 = iVar2;
                                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                                  iVar4 = iVar1;
                                  iVar3 = iVar2;
                                }
                                iVar2 = iVar4 + 1;
                              } while (iVar2 < iVar1);
                              iVar2 = iVar1;
                              if (iVar3 != -1) goto LAB_0042fbb8;
                            }
                            *(int *)(self + 0x2860) = iVar1 + 1;
                            iVar2 = iVar1 + 1;
                            iVar3 = iVar1;
                          }
LAB_0042fbb8:
                          *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 2;
                          *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                          *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                          *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                          self[(long)iVar3 * 0x14 + 0x160] = 1;
                          if (iVar2 == 0) {
                            *(int *)(self + 0x2860) = 1;
                            iVar1 = 1;
                            iVar3 = iVar2;
                          }
                          else {
                            iVar3 = -1;
                            iVar1 = 0;
                            if (0 < iVar2) {
                              do {
                                iVar4 = iVar1;
                                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                                  iVar4 = iVar2;
                                  iVar3 = iVar1;
                                }
                                iVar1 = iVar4 + 1;
                              } while (iVar1 < iVar2);
                              iVar1 = iVar2;
                              if (iVar3 != -1) goto LAB_0042fc34;
                            }
                            *(int *)(self + 0x2860) = iVar2 + 1;
                            iVar1 = iVar2 + 1;
                            iVar3 = iVar2;
                          }
LAB_0042fc34:
                          *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 3;
                          *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                          *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                          *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                          self[(long)iVar3 * 0x14 + 0x160] = 1;
                          if (iVar1 == 0) {
                            *(int *)(self + 0x2860) = 1;
                            iVar2 = 1;
                            iVar3 = iVar1;
                          }
                          else {
                            iVar3 = -1;
                            iVar2 = 0;
                            if (0 < iVar1) {
                              do {
                                iVar4 = iVar2;
                                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                                  iVar4 = iVar1;
                                  iVar3 = iVar2;
                                }
                                iVar2 = iVar4 + 1;
                              } while (iVar2 < iVar1);
                              iVar2 = iVar1;
                              if (iVar3 != -1) goto LAB_0042fcb0;
                            }
                            *(int *)(self + 0x2860) = iVar1 + 1;
                            iVar2 = iVar1 + 1;
                            iVar3 = iVar1;
                          }
LAB_0042fcb0:
                          *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 4;
                          *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                          *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                          *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                          self[(long)iVar3 * 0x14 + 0x160] = 1;
                          iVar1 = iVar2;
                          if (iVar2 == 0) goto LAB_0042ae6c;
                          iVar1 = -1;
                          iVar3 = 0;
                          if (0 < iVar2) {
                            do {
                              iVar4 = iVar3;
                              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                                iVar4 = iVar2;
                                iVar1 = iVar3;
                              }
                              iVar3 = iVar4 + 1;
                            } while (iVar3 < iVar2);
                            goto LAB_0042a98c;
                          }
                          goto LAB_0042d8cb;
                        }
                        if (iVar2 != 5) goto LAB_0041a550;
                        fVar11 = (float)ofRandom(6.0f);
                        iVar1 = (int)fVar11;
                        *(int *)(self + 0x28e4) = iVar1;
                        iVar2 = *(int *)(self + 0x2860);
                        if (iVar2 == 0) {
                          *(int *)(self + 0x2860) = 1;
                          iVar3 = 1;
                          iVar4 = iVar2;
                        }
                        else {
                          iVar4 = -1;
                          iVar3 = 0;
                          if (0 < iVar2) {
                            do {
                              iVar7 = iVar3;
                              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                                iVar7 = iVar2;
                                iVar4 = iVar3;
                              }
                              iVar3 = iVar7 + 1;
                            } while (iVar3 < iVar2);
                            iVar3 = iVar2;
                            if (iVar4 != -1) goto LAB_00429ff5;
                          }
                          *(int *)(self + 0x2860) = iVar2 + 1;
                          iVar3 = iVar2 + 1;
                          iVar4 = iVar2;
                        }
LAB_00429ff5:
                        *(int *)(self + (long)iVar4 * 0x14 + 0x150) = iVar1 % 6;
                        *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                        *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                        *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                        self[(long)iVar4 * 0x14 + 0x160] = 1;
                        if (iVar3 == 0) {
                          *(int *)(self + 0x2860) = 1;
                          iVar2 = 1;
                          iVar4 = iVar3;
                        }
                        else {
                          iVar4 = -1;
                          iVar2 = 0;
                          if (0 < iVar3) {
                            do {
                              iVar7 = iVar2;
                              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                                iVar7 = iVar3;
                                iVar4 = iVar2;
                              }
                              iVar2 = iVar7 + 1;
                            } while (iVar2 < iVar3);
                            iVar2 = iVar3;
                            if (iVar4 != -1) goto LAB_0042a07f;
                          }
                          *(int *)(self + 0x2860) = iVar3 + 1;
                          iVar2 = iVar3 + 1;
                          iVar4 = iVar3;
                        }
LAB_0042a07f:
                        *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 1) % 6;
                        *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                        *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                        *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                        self[(long)iVar4 * 0x14 + 0x160] = 1;
                        if (iVar2 == 0) {
                          *(int *)(self + 0x2860) = 1;
                          iVar3 = 1;
                          iVar4 = iVar2;
                        }
                        else {
                          iVar4 = -1;
                          iVar3 = 0;
                          if (0 < iVar2) {
                            do {
                              iVar7 = iVar3;
                              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                                iVar7 = iVar2;
                                iVar4 = iVar3;
                              }
                              iVar3 = iVar7 + 1;
                            } while (iVar3 < iVar2);
                            iVar3 = iVar2;
                            if (iVar4 != -1) goto LAB_0042a109;
                          }
                          *(int *)(self + 0x2860) = iVar2 + 1;
                          iVar3 = iVar2 + 1;
                          iVar4 = iVar2;
                        }
LAB_0042a109:
                        *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 2) % 6;
                        *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                        *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                        *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                        self[(long)iVar4 * 0x14 + 0x160] = 1;
                        if (iVar3 == 0) {
                          *(int *)(self + 0x2860) = 1;
                          iVar2 = 1;
                          iVar4 = iVar3;
                        }
                        else {
                          iVar4 = -1;
                          iVar2 = 0;
                          if (0 < iVar3) {
                            do {
                              iVar7 = iVar2;
                              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                                iVar7 = iVar3;
                                iVar4 = iVar2;
                              }
                              iVar2 = iVar7 + 1;
                            } while (iVar2 < iVar3);
                            iVar2 = iVar3;
                            if (iVar4 != -1) goto LAB_0042a193;
                          }
                          *(int *)(self + 0x2860) = iVar3 + 1;
                          iVar2 = iVar3 + 1;
                          iVar4 = iVar3;
                        }
LAB_0042a193:
                        *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 4) % 6;
                        *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                        *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                        *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                        self[(long)iVar4 * 0x14 + 0x160] = 1;
                        iVar1 = (iVar1 + 5) % 6;
                        if (iVar2 == 0) {
                          *(int *)(self + 0x2860) = 1;
                          iVar3 = iVar2;
                        }
                        else {
                          iVar3 = -1;
                          iVar4 = 0;
                          if (0 < iVar2) {
                            do {
                              iVar7 = iVar4;
                              if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                                iVar7 = iVar2;
                                iVar3 = iVar4;
                              }
                              iVar4 = iVar7 + 1;
                            } while (iVar4 < iVar2);
                            if (iVar3 != -1) goto LAB_0042a21c;
                          }
                          *(int *)(self + 0x2860) = iVar2 + 1;
                          iVar3 = iVar2;
                        }
LAB_0042a21c:
                        lVar9 = (long)iVar3;
                        goto LAB_0041b383;
                      }
                      iVar2 = *(int *)(self + 0x2860);
                      if (iVar2 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar1 = 1;
                        iVar3 = iVar2;
                      }
                      else {
                        iVar3 = -1;
                        iVar1 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar4 = iVar1;
                            if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                              iVar4 = iVar2;
                              iVar3 = iVar1;
                            }
                            iVar1 = iVar4 + 1;
                          } while (iVar1 < iVar2);
                          iVar1 = iVar2;
                          if (iVar3 != -1) goto LAB_0042f5f9;
                        }
                        *(int *)(self + 0x2860) = iVar2 + 1;
                        iVar1 = iVar2 + 1;
                        iVar3 = iVar2;
                      }
LAB_0042f5f9:
                      *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 0;
                      *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                      *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                      self[(long)iVar3 * 0x14 + 0x160] = 1;
                      if (iVar1 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar2 = 1;
                        iVar3 = iVar1;
                      }
                      else {
                        iVar3 = -1;
                        iVar2 = 0;
                        if (0 < iVar1) {
                          do {
                            iVar4 = iVar2;
                            if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                              iVar4 = iVar1;
                              iVar3 = iVar2;
                            }
                            iVar2 = iVar4 + 1;
                          } while (iVar2 < iVar1);
                          iVar2 = iVar1;
                          if (iVar3 != -1) goto LAB_0042f675;
                        }
                        *(int *)(self + 0x2860) = iVar1 + 1;
                        iVar2 = iVar1 + 1;
                        iVar3 = iVar1;
                      }
LAB_0042f675:
                      *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 1;
                      *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                      *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                      self[(long)iVar3 * 0x14 + 0x160] = 1;
                      if (iVar2 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar1 = 1;
                        iVar3 = iVar2;
                      }
                      else {
                        iVar3 = -1;
                        iVar1 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar4 = iVar1;
                            if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                              iVar4 = iVar2;
                              iVar3 = iVar1;
                            }
                            iVar1 = iVar4 + 1;
                          } while (iVar1 < iVar2);
                          iVar1 = iVar2;
                          if (iVar3 != -1) goto LAB_0042f6f1;
                        }
                        *(int *)(self + 0x2860) = iVar2 + 1;
                        iVar1 = iVar2 + 1;
                        iVar3 = iVar2;
                      }
LAB_0042f6f1:
                      *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 2;
                      *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                      *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                      self[(long)iVar3 * 0x14 + 0x160] = 1;
                      if (iVar1 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar2 = 1;
                        iVar3 = iVar1;
                      }
                      else {
                        iVar3 = -1;
                        iVar2 = 0;
                        if (0 < iVar1) {
                          do {
                            iVar4 = iVar2;
                            if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                              iVar4 = iVar1;
                              iVar3 = iVar2;
                            }
                            iVar2 = iVar4 + 1;
                          } while (iVar2 < iVar1);
                          iVar2 = iVar1;
                          if (iVar3 != -1) goto LAB_0042f76d;
                        }
                        *(int *)(self + 0x2860) = iVar1 + 1;
                        iVar2 = iVar1 + 1;
                        iVar3 = iVar1;
                      }
LAB_0042f76d:
                      *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 4;
                      *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                      *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                      self[(long)iVar3 * 0x14 + 0x160] = 1;
                      iVar1 = iVar2;
                      if (iVar2 == 0) goto LAB_0042ae6c;
                      iVar1 = -1;
                      iVar3 = 0;
                      if (iVar2 < 1) goto LAB_0042d8cb;
                      do {
                        iVar4 = iVar3;
                        if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                          iVar4 = iVar2;
                          iVar1 = iVar3;
                        }
                        iVar3 = iVar4 + 1;
                      } while (iVar3 < iVar2);
                      goto LAB_0042a98c;
                    }
                    iVar2 = *(int *)(self + 0x2860);
                    if (iVar2 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar1 = 1;
                      iVar3 = iVar2;
                    }
                    else {
                      iVar3 = -1;
                      iVar1 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar4 = iVar1;
                          if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                            iVar4 = iVar2;
                            iVar3 = iVar1;
                          }
                          iVar1 = iVar4 + 1;
                        } while (iVar1 < iVar2);
                        iVar1 = iVar2;
                        if (iVar3 != -1) goto LAB_0042d92f;
                      }
                      *(int *)(self + 0x2860) = iVar2 + 1;
                      iVar1 = iVar2 + 1;
                      iVar3 = iVar2;
                    }
LAB_0042d92f:
                    *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 1;
                    *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                    *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                    self[(long)iVar3 * 0x14 + 0x160] = 1;
                    if (iVar1 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar2 = 1;
                      iVar3 = iVar1;
                    }
                    else {
                      iVar3 = -1;
                      iVar2 = 0;
                      if (0 < iVar1) {
                        do {
                          iVar4 = iVar2;
                          if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                            iVar4 = iVar1;
                            iVar3 = iVar2;
                          }
                          iVar2 = iVar4 + 1;
                        } while (iVar2 < iVar1);
                        iVar2 = iVar1;
                        if (iVar3 != -1) goto LAB_0042d9af;
                      }
                      *(int *)(self + 0x2860) = iVar1 + 1;
                      iVar2 = iVar1 + 1;
                      iVar3 = iVar1;
                    }
LAB_0042d9af:
                    *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 2;
                    *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                    *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                    self[(long)iVar3 * 0x14 + 0x160] = 1;
                    if (iVar2 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar1 = 1;
                      iVar3 = iVar2;
                    }
                    else {
                      iVar3 = -1;
                      iVar1 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar4 = iVar1;
                          if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                            iVar4 = iVar2;
                            iVar3 = iVar1;
                          }
                          iVar1 = iVar4 + 1;
                        } while (iVar1 < iVar2);
                        iVar1 = iVar2;
                        if (iVar3 != -1) goto LAB_0042da2f;
                      }
                      *(int *)(self + 0x2860) = iVar2 + 1;
                      iVar1 = iVar2 + 1;
                      iVar3 = iVar2;
                    }
LAB_0042da2f:
                    *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 3;
                    *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                    *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                    self[(long)iVar3 * 0x14 + 0x160] = 1;
                    if (iVar1 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar2 = 1;
                      iVar3 = iVar1;
                    }
                    else {
                      iVar3 = -1;
                      iVar2 = 0;
                      if (0 < iVar1) {
                        do {
                          iVar4 = iVar2;
                          if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                            iVar4 = iVar1;
                            iVar3 = iVar2;
                          }
                          iVar2 = iVar4 + 1;
                        } while (iVar2 < iVar1);
                        iVar2 = iVar1;
                        if (iVar3 != -1) goto LAB_0042daaf;
                      }
                      *(int *)(self + 0x2860) = iVar1 + 1;
                      iVar2 = iVar1 + 1;
                      iVar3 = iVar1;
                    }
LAB_0042daaf:
                    *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 4;
                    *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
                    *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
                    self[(long)iVar3 * 0x14 + 0x160] = 1;
                    iVar1 = iVar2;
                    if (iVar2 != 0) {
                      iVar1 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar4 = iVar3;
                          if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                            iVar4 = iVar2;
                            iVar1 = iVar3;
                          }
                          iVar3 = iVar4 + 1;
                        } while (iVar3 < iVar2);
                        goto LAB_0042a98c;
                      }
                      goto LAB_0042d8cb;
                    }
                    goto LAB_0042ae6c;
                  }
                  iVar2 = *(int *)(self + 0x2860);
                  if (iVar2 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                      if ((int)lVar9 != -1) goto LAB_0042d2a6;
                    }
                    iVar1 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    *(int *)(self + 0x2860) = iVar1;
                  }
LAB_0042d2a6:
                  *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
                  *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                  *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
                  *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                  self[lVar9 * 0x14 + 0x160] = 1;
                  if (iVar1 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                      if ((int)lVar9 != -1) goto LAB_0042d326;
                    }
                    iVar2 = iVar1 + 1;
                    lVar9 = (long)iVar1;
                    *(int *)(self + 0x2860) = iVar2;
                  }
LAB_0042d326:
                  *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
                  *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                  *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
                  *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                  self[lVar9 * 0x14 + 0x160] = 1;
                  if (iVar2 == 0) {
                    *(int *)(self + 0x2860) = 1;
                    lVar9 = 0;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      if ((int)lVar9 != -1) goto LAB_0042d3a6;
                    }
                    lVar9 = (long)iVar2;
                    *(int *)(self + 0x2860) = iVar2 + 1;
                  }
LAB_0042d3a6:
                  pgVar5 = self + lVar9 * 0x14;
                  *(int *)(pgVar5 + 0x150) = 5;
                }
                *(int *)(pgVar5 + 0x154) = 4000;
                *(int *)(pgVar5 + 0x158) = 400;
                *(int *)(pgVar5 + 0x15c) = 0;
                pgVar5[0x160] = 1;
                *(int *)(self + 0x2868) = 0x3c;
                goto LAB_0041a550;
              }
              if (param_1 != 0xcd) {
                if (param_1 != 300) goto LAB_0041a550;
                fVar11 = (float)ofRandom(5.0f);
                iVar2 = (int)fVar11;
                *(int *)(self + 0x28e4) = iVar2;
                if (iVar2 != 0) {
                  if (iVar2 == 1) {
                    fVar11 = (float)ofRandom(5.0f);
                    iVar1 = (int)fVar11;
                    *(int *)(self + 0x28e4) = iVar1;
                    iVar2 = *(int *)(self + 0x2860);
                    if (iVar2 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar3 = 1;
                      iVar4 = iVar2;
                    }
                    else {
                      iVar4 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar7 = iVar3;
                          if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                            iVar7 = iVar2;
                            iVar4 = iVar3;
                          }
                          iVar3 = iVar7 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                        if (iVar4 != -1) goto LAB_0042e2e2;
                      }
                      *(int *)(self + 0x2860) = iVar2 + 1;
                      iVar3 = iVar2 + 1;
                      iVar4 = iVar2;
                    }
LAB_0042e2e2:
                    *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 1) % 5;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                    self[(long)iVar4 * 0x14 + 0x160] = 1;
                    if (iVar3 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar2 = 1;
                      iVar4 = iVar3;
                    }
                    else {
                      iVar4 = -1;
                      iVar2 = 0;
                      if (0 < iVar3) {
                        do {
                          iVar7 = iVar2;
                          if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                            iVar7 = iVar3;
                            iVar4 = iVar2;
                          }
                          iVar2 = iVar7 + 1;
                        } while (iVar2 < iVar3);
                        iVar2 = iVar3;
                        if (iVar4 != -1) goto LAB_0042e382;
                      }
                      *(int *)(self + 0x2860) = iVar3 + 1;
                      iVar2 = iVar3 + 1;
                      iVar4 = iVar3;
                    }
LAB_0042e382:
                    *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 2) % 5;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                    self[(long)iVar4 * 0x14 + 0x160] = 1;
                    if (iVar2 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar3 = 1;
                      iVar4 = iVar2;
                    }
                    else {
                      iVar4 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar7 = iVar3;
                          if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                            iVar7 = iVar2;
                            iVar4 = iVar3;
                          }
                          iVar3 = iVar7 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                        if (iVar4 != -1) goto LAB_0042e422;
                      }
                      *(int *)(self + 0x2860) = iVar2 + 1;
                      iVar3 = iVar2 + 1;
                      iVar4 = iVar2;
                    }
LAB_0042e422:
                    *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 3) % 5;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                    self[(long)iVar4 * 0x14 + 0x160] = 1;
                    iVar1 = (iVar1 + 4) % 5;
                    iVar2 = iVar3;
                    if (iVar3 == 0) goto LAB_0042ae41;
                    iVar2 = -1;
                    iVar4 = 0;
                    if (0 < iVar3) {
                      do {
                        iVar7 = iVar4;
                        if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                          iVar7 = iVar3;
                          iVar2 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar3);
                      goto LAB_0041b36c;
                    }
                  }
                  else {
                    if (iVar2 == 2) {
                      fVar11 = (float)ofRandom(5.0f);
                      iVar1 = (int)fVar11;
                      iVar2 = *(int *)(self + 0x2860);
                      *(int *)(self + 0x28e4) = iVar1;
                      if (iVar2 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar3 = 1;
                        iVar4 = iVar2;
                      }
                      else {
                        iVar4 = -1;
                        iVar3 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar7 = iVar3;
                            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                              iVar7 = iVar2;
                              iVar4 = iVar3;
                            }
                            iVar3 = iVar7 + 1;
                          } while (iVar3 < iVar2);
                          iVar3 = iVar2;
                          if (iVar4 != -1) goto LAB_0042e540;
                        }
                        *(int *)(self + 0x2860) = iVar2 + 1;
                        iVar3 = iVar2 + 1;
                        iVar4 = iVar2;
                      }
LAB_0042e540:
                      *(int *)(self + (long)iVar4 * 0x14 + 0x150) = iVar1 % 5;
                      *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                      *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                      self[(long)iVar4 * 0x14 + 0x160] = 1;
                      iVar2 = (iVar1 + 2) % 5;
                      if (iVar3 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar4 = 1;
                        iVar7 = iVar3;
                      }
                      else {
                        iVar7 = -1;
                        iVar4 = 0;
                        if (0 < iVar3) {
                          do {
                            iVar8 = iVar4;
                            if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                              iVar8 = iVar3;
                              iVar7 = iVar4;
                            }
                            iVar4 = iVar8 + 1;
                          } while (iVar4 < iVar3);
                          iVar4 = iVar3;
                          if (iVar7 != -1) goto LAB_0042e5e8;
                        }
                        *(int *)(self + 0x2860) = iVar3 + 1;
                        iVar4 = iVar3 + 1;
                        iVar7 = iVar3;
                      }
LAB_0042e5e8:
                      *(int *)(self + (long)iVar7 * 0x14 + 0x150) = iVar2;
                      *(int *)(self + (long)iVar7 * 0x14 + 0x154) = 4000;
                      *(int *)(self + (long)iVar7 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar7 * 0x14 + 0x15c) = 0;
                      self[(long)iVar7 * 0x14 + 0x160] = 1;
                      iVar3 = (iVar1 + 4) % 5;
                      if (iVar4 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar7 = 1;
                        iVar8 = iVar4;
                      }
                      else {
                        iVar8 = -1;
                        iVar7 = 0;
                        if (0 < iVar4) {
                          do {
                            iVar10 = iVar7;
                            if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                              iVar10 = iVar4;
                              iVar8 = iVar7;
                            }
                            iVar7 = iVar10 + 1;
                          } while (iVar7 < iVar4);
                          iVar7 = iVar4;
                          if (iVar8 != -1) goto LAB_0042e688;
                        }
                        *(int *)(self + 0x2860) = iVar4 + 1;
                        iVar7 = iVar4 + 1;
                        iVar8 = iVar4;
                      }
LAB_0042e688:
                      *(int *)(self + (long)iVar8 * 0x14 + 0x150) = iVar3;
                      *(int *)(self + (long)iVar8 * 0x14 + 0x154) = 4000;
                      *(int *)(self + (long)iVar8 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar8 * 0x14 + 0x15c) = 0;
                      self[(long)iVar8 * 0x14 + 0x160] = 1;
                      if (iVar7 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar4 = 1;
                        iVar8 = iVar7;
                      }
                      else {
                        iVar8 = -1;
                        iVar4 = 0;
                        if (0 < iVar7) {
                          do {
                            iVar10 = iVar4;
                            if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                              iVar10 = iVar7;
                              iVar8 = iVar4;
                            }
                            iVar4 = iVar10 + 1;
                          } while (iVar4 < iVar7);
                          iVar4 = iVar7;
                          if (iVar8 != -1) goto LAB_0042e708;
                        }
                        *(int *)(self + 0x2860) = iVar7 + 1;
                        iVar4 = iVar7 + 1;
                        iVar8 = iVar7;
                      }
LAB_0042e708:
                      *(int *)(self + (long)iVar8 * 0x14 + 0x150) = iVar1 % 5;
                      *(int *)(self + (long)iVar8 * 0x14 + 0x154) = 0x1130;
                      *(int *)(self + (long)iVar8 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar8 * 0x14 + 0x15c) = 0;
                      self[(long)iVar8 * 0x14 + 0x160] = 1;
                      if (iVar4 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar1 = 1;
                        iVar7 = iVar4;
                      }
                      else {
                        iVar7 = -1;
                        iVar1 = 0;
                        if (0 < iVar4) {
                          do {
                            iVar8 = iVar1;
                            if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                              iVar8 = iVar4;
                              iVar7 = iVar1;
                            }
                            iVar1 = iVar8 + 1;
                          } while (iVar1 < iVar4);
                          iVar1 = iVar4;
                          if (iVar7 != -1) goto LAB_0042e788;
                        }
                        *(int *)(self + 0x2860) = iVar4 + 1;
                        iVar1 = iVar4 + 1;
                        iVar7 = iVar4;
                      }
LAB_0042e788:
                      *(int *)(self + (long)iVar7 * 0x14 + 0x150) = iVar2;
                      *(int *)(self + (long)iVar7 * 0x14 + 0x154) = 0x1130;
                      *(int *)(self + (long)iVar7 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar7 * 0x14 + 0x15c) = 0;
                      self[(long)iVar7 * 0x14 + 0x160] = 1;
                      if (iVar1 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar2 = iVar1;
                      }
                      else {
                        iVar2 = -1;
                        iVar4 = 0;
                        if (0 < iVar1) {
                          do {
                            iVar7 = iVar4;
                            if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                              iVar7 = iVar1;
                              iVar2 = iVar4;
                            }
                            iVar4 = iVar7 + 1;
                          } while (iVar4 < iVar1);
                          if (iVar2 != -1) goto LAB_0042e808;
                        }
                        *(int *)(self + 0x2860) = iVar1 + 1;
                        iVar2 = iVar1;
                      }
LAB_0042e808:
                      pgVar5 = self + (long)iVar2 * 0x14;
                      *(int *)(pgVar5 + 0x150) = iVar3;
                      goto LAB_0042e819;
                    }
                    if (iVar2 != 3) {
                      if (iVar2 != 4) goto LAB_0041a550;
                      fVar11 = (float)ofRandom(5.0f);
                      iVar1 = (int)fVar11;
                      iVar2 = *(int *)(self + 0x2860);
                      *(int *)(self + 0x28e4) = iVar1;
                      if (iVar2 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar3 = 1;
                        iVar4 = iVar2;
                      }
                      else {
                        iVar4 = -1;
                        iVar3 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar7 = iVar3;
                            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                              iVar7 = iVar2;
                              iVar4 = iVar3;
                            }
                            iVar3 = iVar7 + 1;
                          } while (iVar3 < iVar2);
                          iVar3 = iVar2;
                          if (iVar4 != -1) goto LAB_004198c7;
                        }
                        *(int *)(self + 0x2860) = iVar2 + 1;
                        iVar3 = iVar2 + 1;
                        iVar4 = iVar2;
                      }
LAB_004198c7:
                      *(int *)(self + (long)iVar4 * 0x14 + 0x150) = iVar1 % 5;
                      *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                      *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                      self[(long)iVar4 * 0x14 + 0x160] = 1;
                      iVar2 = (iVar1 + 1) % 5;
                      if (iVar3 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar4 = 1;
                        iVar7 = iVar3;
                      }
                      else {
                        iVar7 = -1;
                        iVar4 = 0;
                        if (0 < iVar3) {
                          do {
                            iVar8 = iVar4;
                            if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                              iVar8 = iVar3;
                              iVar7 = iVar4;
                            }
                            iVar4 = iVar8 + 1;
                          } while (iVar4 < iVar3);
                          iVar4 = iVar3;
                          if (iVar7 != -1) goto LAB_00419967;
                        }
                        *(int *)(self + 0x2860) = iVar3 + 1;
                        iVar4 = iVar3 + 1;
                        iVar7 = iVar3;
                      }
LAB_00419967:
                      *(int *)(self + (long)iVar7 * 0x14 + 0x150) = iVar2;
                      *(int *)(self + (long)iVar7 * 0x14 + 0x154) = 4000;
                      *(int *)(self + (long)iVar7 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar7 * 0x14 + 0x15c) = 0;
                      self[(long)iVar7 * 0x14 + 0x160] = 1;
                      iVar3 = (iVar1 + 2) % 5;
                      if (iVar4 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar7 = 1;
                        iVar8 = iVar4;
                      }
                      else {
                        iVar8 = -1;
                        iVar7 = 0;
                        if (0 < iVar4) {
                          do {
                            iVar10 = iVar7;
                            if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                              iVar10 = iVar4;
                              iVar8 = iVar7;
                            }
                            iVar7 = iVar10 + 1;
                          } while (iVar7 < iVar4);
                          iVar7 = iVar4;
                          if (iVar8 != -1) goto LAB_00419a07;
                        }
                        *(int *)(self + 0x2860) = iVar4 + 1;
                        iVar7 = iVar4 + 1;
                        iVar8 = iVar4;
                      }
LAB_00419a07:
                      *(int *)(self + (long)iVar8 * 0x14 + 0x150) = iVar3;
                      *(int *)(self + (long)iVar8 * 0x14 + 0x154) = 4000;
                      *(int *)(self + (long)iVar8 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar8 * 0x14 + 0x15c) = 0;
                      self[(long)iVar8 * 0x14 + 0x160] = 1;
                      iVar4 = (iVar1 + 4) % 5;
                      if (iVar7 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar8 = 1;
                        iVar10 = iVar7;
                      }
                      else {
                        iVar10 = -1;
                        iVar8 = 0;
                        if (0 < iVar7) {
                          do {
                            iVar6 = iVar8;
                            if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                              iVar6 = iVar7;
                              iVar10 = iVar8;
                            }
                            iVar8 = iVar6 + 1;
                          } while (iVar8 < iVar7);
                          iVar8 = iVar7;
                          if (iVar10 != -1) goto LAB_00419aa7;
                        }
                        *(int *)(self + 0x2860) = iVar7 + 1;
                        iVar8 = iVar7 + 1;
                        iVar10 = iVar7;
                      }
LAB_00419aa7:
                      *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar4;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 4000;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
                      self[(long)iVar10 * 0x14 + 0x160] = 1;
                      if (iVar8 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar7 = 1;
                        iVar10 = iVar8;
                      }
                      else {
                        iVar10 = -1;
                        iVar7 = 0;
                        if (0 < iVar8) {
                          do {
                            iVar6 = iVar7;
                            if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                              iVar6 = iVar8;
                              iVar10 = iVar7;
                            }
                            iVar7 = iVar6 + 1;
                          } while (iVar7 < iVar8);
                          iVar7 = iVar8;
                          if (iVar10 != -1) goto LAB_00419b27;
                        }
                        *(int *)(self + 0x2860) = iVar8 + 1;
                        iVar7 = iVar8 + 1;
                        iVar10 = iVar8;
                      }
LAB_00419b27:
                      *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar2;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 5000;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
                      self[(long)iVar10 * 0x14 + 0x160] = 1;
                      if (iVar7 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar8 = 1;
                        iVar10 = iVar7;
                      }
                      else {
                        iVar10 = -1;
                        iVar8 = 0;
                        if (0 < iVar7) {
                          do {
                            iVar6 = iVar8;
                            if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                              iVar6 = iVar7;
                              iVar10 = iVar8;
                            }
                            iVar8 = iVar6 + 1;
                          } while (iVar8 < iVar7);
                          iVar8 = iVar7;
                          if (iVar10 != -1) goto LAB_00419ba7;
                        }
                        *(int *)(self + 0x2860) = iVar7 + 1;
                        iVar8 = iVar7 + 1;
                        iVar10 = iVar7;
                      }
LAB_00419ba7:
                      *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar3;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 5000;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
                      self[(long)iVar10 * 0x14 + 0x160] = 1;
                      if (iVar8 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar7 = 1;
                        iVar10 = iVar8;
                      }
                      else {
                        iVar10 = -1;
                        iVar7 = 0;
                        if (0 < iVar8) {
                          do {
                            iVar6 = iVar7;
                            if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                              iVar6 = iVar8;
                              iVar10 = iVar7;
                            }
                            iVar7 = iVar6 + 1;
                          } while (iVar7 < iVar8);
                          iVar7 = iVar8;
                          if (iVar10 != -1) goto LAB_00419c4a;
                        }
                        *(int *)(self + 0x2860) = iVar8 + 1;
                        iVar7 = iVar8 + 1;
                        iVar10 = iVar8;
                      }
LAB_00419c4a:
                      *(int *)(self + (long)iVar10 * 0x14 + 0x150) = (iVar1 + 3) % 5;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 5000;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
                      self[(long)iVar10 * 0x14 + 0x160] = 1;
                      if (iVar7 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar8 = 1;
                        iVar10 = iVar7;
                      }
                      else {
                        iVar10 = -1;
                        iVar8 = 0;
                        if (0 < iVar7) {
                          do {
                            iVar6 = iVar8;
                            if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                              iVar6 = iVar7;
                              iVar10 = iVar8;
                            }
                            iVar8 = iVar6 + 1;
                          } while (iVar8 < iVar7);
                          iVar8 = iVar7;
                          if (iVar10 != -1) goto LAB_00419cc8;
                        }
                        *(int *)(self + 0x2860) = iVar7 + 1;
                        iVar8 = iVar7 + 1;
                        iVar10 = iVar7;
                      }
LAB_00419cc8:
                      *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar4;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 5000;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
                      self[(long)iVar10 * 0x14 + 0x160] = 1;
                      if (iVar8 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar7 = 1;
                        iVar10 = iVar8;
                      }
                      else {
                        iVar10 = -1;
                        iVar7 = 0;
                        if (0 < iVar8) {
                          do {
                            iVar6 = iVar7;
                            if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                              iVar6 = iVar8;
                              iVar10 = iVar7;
                            }
                            iVar7 = iVar6 + 1;
                          } while (iVar7 < iVar8);
                          iVar7 = iVar8;
                          if (iVar10 != -1) goto LAB_00419d48;
                        }
                        *(int *)(self + 0x2860) = iVar8 + 1;
                        iVar7 = iVar8 + 1;
                        iVar10 = iVar8;
                      }
LAB_00419d48:
                      *(int *)(self + (long)iVar10 * 0x14 + 0x150) = iVar1 % 5;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x154) = 6000;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar10 * 0x14 + 0x15c) = 0;
                      self[(long)iVar10 * 0x14 + 0x160] = 1;
                      if (iVar7 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar1 = 1;
                        iVar8 = iVar7;
                      }
                      else {
                        iVar8 = -1;
                        iVar1 = 0;
                        if (0 < iVar7) {
                          do {
                            iVar10 = iVar1;
                            if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                              iVar10 = iVar7;
                              iVar8 = iVar1;
                            }
                            iVar1 = iVar10 + 1;
                          } while (iVar1 < iVar7);
                          iVar1 = iVar7;
                          if (iVar8 != -1) goto LAB_00419dc8;
                        }
                        *(int *)(self + 0x2860) = iVar7 + 1;
                        iVar1 = iVar7 + 1;
                        iVar8 = iVar7;
                      }
LAB_00419dc8:
                      *(int *)(self + (long)iVar8 * 0x14 + 0x150) = iVar2;
                      *(int *)(self + (long)iVar8 * 0x14 + 0x154) = 6000;
                      *(int *)(self + (long)iVar8 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar8 * 0x14 + 0x15c) = 0;
                      self[(long)iVar8 * 0x14 + 0x160] = 1;
                      if (iVar1 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar2 = 1;
                        iVar7 = iVar1;
                      }
                      else {
                        iVar7 = -1;
                        iVar2 = 0;
                        if (0 < iVar1) {
                          do {
                            iVar8 = iVar2;
                            if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                              iVar8 = iVar1;
                              iVar7 = iVar2;
                            }
                            iVar2 = iVar8 + 1;
                          } while (iVar2 < iVar1);
                          iVar2 = iVar1;
                          if (iVar7 != -1) goto LAB_00419e48;
                        }
                        *(int *)(self + 0x2860) = iVar1 + 1;
                        iVar2 = iVar1 + 1;
                        iVar7 = iVar1;
                      }
LAB_00419e48:
                      *(int *)(self + (long)iVar7 * 0x14 + 0x150) = iVar3;
                      *(int *)(self + (long)iVar7 * 0x14 + 0x154) = 6000;
                      *(int *)(self + (long)iVar7 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar7 * 0x14 + 0x15c) = 0;
                      self[(long)iVar7 * 0x14 + 0x160] = 1;
                      if (iVar2 == 0) {
                        *(int *)(self + 0x2860) = 1;
                        iVar1 = iVar2;
                      }
                      else {
                        iVar1 = -1;
                        iVar3 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar7 = iVar3;
                            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                              iVar7 = iVar2;
                              iVar1 = iVar3;
                            }
                            iVar3 = iVar7 + 1;
                          } while (iVar3 < iVar2);
                          if (iVar1 != -1) goto LAB_00419ec8;
                        }
                        *(int *)(self + 0x2860) = iVar2 + 1;
                        iVar1 = iVar2;
                      }
LAB_00419ec8:
                      *(int *)(self + (long)iVar1 * 0x14 + 0x150) = iVar4;
                      *(int *)(self + (long)iVar1 * 0x14 + 0x154) = 6000;
                      *(int *)(self + (long)iVar1 * 0x14 + 0x158) = 200;
                      *(int *)(self + (long)iVar1 * 0x14 + 0x15c) = 0;
                      self[(long)iVar1 * 0x14 + 0x160] = 1;
                      *(int *)(self + 0x2868) = 0xa0;
                      goto LAB_0041a550;
                    }
                    fVar11 = (float)ofRandom(5.0f);
                    iVar1 = (int)fVar11;
                    iVar2 = *(int *)(self + 0x2860);
                    *(int *)(self + 0x28e4) = iVar1;
                    if (iVar2 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar3 = 1;
                      iVar4 = iVar2;
                    }
                    else {
                      iVar4 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar7 = iVar3;
                          if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                            iVar7 = iVar2;
                            iVar4 = iVar3;
                          }
                          iVar3 = iVar7 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                        if (iVar4 != -1) goto LAB_0042f3cc;
                      }
                      *(int *)(self + 0x2860) = iVar2 + 1;
                      iVar3 = iVar2 + 1;
                      iVar4 = iVar2;
                    }
LAB_0042f3cc:
                    *(int *)(self + (long)iVar4 * 0x14 + 0x150) = iVar1 % 5;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                    self[(long)iVar4 * 0x14 + 0x160] = 1;
                    if (iVar3 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar2 = 1;
                      iVar4 = iVar3;
                    }
                    else {
                      iVar4 = -1;
                      iVar2 = 0;
                      if (0 < iVar3) {
                        do {
                          iVar7 = iVar2;
                          if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                            iVar7 = iVar3;
                            iVar4 = iVar2;
                          }
                          iVar2 = iVar7 + 1;
                        } while (iVar2 < iVar3);
                        iVar2 = iVar3;
                        if (iVar4 != -1) goto LAB_0042f463;
                      }
                      *(int *)(self + 0x2860) = iVar3 + 1;
                      iVar2 = iVar3 + 1;
                      iVar4 = iVar3;
                    }
LAB_0042f463:
                    *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 1) % 5;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                    self[(long)iVar4 * 0x14 + 0x160] = 1;
                    if (iVar2 == 0) {
                      *(int *)(self + 0x2860) = 1;
                      iVar3 = 1;
                      iVar4 = iVar2;
                    }
                    else {
                      iVar4 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar7 = iVar3;
                          if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                            iVar7 = iVar2;
                            iVar4 = iVar3;
                          }
                          iVar3 = iVar7 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                        if (iVar4 != -1) goto LAB_0042f4fa;
                      }
                      *(int *)(self + 0x2860) = iVar2 + 1;
                      iVar3 = iVar2 + 1;
                      iVar4 = iVar2;
                    }
LAB_0042f4fa:
                    *(int *)(self + (long)iVar4 * 0x14 + 0x150) = (iVar1 + 2) % 5;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x154) = 4000;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x158) = 200;
                    *(int *)(self + (long)iVar4 * 0x14 + 0x15c) = 0;
                    self[(long)iVar4 * 0x14 + 0x160] = 1;
                    iVar1 = (iVar1 + 4) % 5;
                    iVar2 = iVar3;
                    if (iVar3 == 0) goto LAB_0042ae41;
                    iVar2 = -1;
                    iVar4 = 0;
                    if (0 < iVar3) {
                      do {
                        iVar7 = iVar4;
                        if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                          iVar7 = iVar3;
                          iVar2 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar3);
                      goto LAB_0041b36c;
                    }
                  }
                  goto LAB_0042bc28;
                }
                fVar11 = (float)ofRandom(5.0f);
                iVar1 = (int)fVar11;
                iVar2 = *(int *)(self + 0x2860);
                *(int *)(self + 0x28e4) = iVar1;
                if (iVar2 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  lVar9 = 0;
                  iVar3 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                        lVar9 = (long)iVar3;
                        iVar3 = iVar2;
                      }
                      iVar3 = iVar3 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                    if ((int)lVar9 != -1) goto LAB_0042b436;
                  }
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  *(int *)(self + 0x2860) = iVar3;
                }
LAB_0042b436:
                *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
                *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                self[lVar9 * 0x14 + 0x160] = 1;
                if (iVar3 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  lVar9 = 0;
                  iVar2 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar2 = 0;
                  if (0 < iVar3) {
                    do {
                      if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                        lVar9 = (long)iVar2;
                        iVar2 = iVar3;
                      }
                      iVar2 = iVar2 + 1;
                    } while (iVar2 < iVar3);
                    iVar2 = iVar3;
                    if ((int)lVar9 != -1) goto LAB_0042b4ae;
                  }
                  iVar2 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  *(int *)(self + 0x2860) = iVar2;
                }
LAB_0042b4ae:
                *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
                *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1130;
                *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                self[lVar9 * 0x14 + 0x160] = 1;
                iVar1 = (iVar1 + 3) % 5;
                if (iVar2 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  lVar9 = 0;
                  iVar3 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                        lVar9 = (long)iVar3;
                        iVar3 = iVar2;
                      }
                      iVar3 = iVar3 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                    if ((int)lVar9 != -1) goto LAB_0042b546;
                  }
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  *(int *)(self + 0x2860) = iVar3;
                }
LAB_0042b546:
                *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
                *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                self[lVar9 * 0x14 + 0x160] = 1;
                iVar2 = iVar3;
                if (iVar3 == 0) goto LAB_0042b2b0;
                iVar2 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar4;
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      iVar7 = iVar3;
                      iVar2 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar3);
                  goto LAB_0042b284;
                }
                goto LAB_0042bc1a;
              }
              fVar11 = (float)ofRandom(2.0f);
              iVar2 = (int)fVar11;
              *(int *)(self + 0x28e4) = iVar2;
              if (iVar2 == 0) {
                fVar11 = (float)ofRandom(6.0f);
                iVar1 = (int)fVar11;
                iVar2 = *(int *)(self + 0x2860);
                *(int *)(self + 0x28e4) = iVar1;
                if (iVar2 == 0) {
                  *(int *)(self + 0x2860) = 1;
                  lVar9 = 0;
                  iVar3 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                        lVar9 = (long)iVar3;
                        iVar3 = iVar2;
                      }
                      iVar3 = iVar3 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                    if ((int)lVar9 != -1) goto LAB_0042b33e;
                  }
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  *(int *)(self + 0x2860) = iVar3;
                }
LAB_0042b33e:
                *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1 % 6;
                *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
                *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
                *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
                self[lVar9 * 0x14 + 0x160] = 1;
                iVar1 = (iVar1 + 3) % 6;
                iVar2 = iVar3;
                if (iVar3 == 0) goto LAB_0042ae41;
                iVar2 = -1;
                iVar4 = 0;
                if (iVar3 < 1) goto LAB_0042bc28;
                do {
                  iVar7 = iVar4;
                  if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                    iVar7 = iVar3;
                    iVar2 = iVar4;
                  }
                  iVar4 = iVar7 + 1;
                } while (iVar4 < iVar3);
LAB_0041b36c:
                if (iVar2 == -1) goto LAB_0042bc28;
                goto LAB_0041b378;
              }
              if (iVar2 != 1) goto LAB_0041a550;
              fVar11 = (float)ofRandom(6.0f);
              iVar1 = (int)fVar11;
              iVar2 = *(int *)(self + 0x2860);
              *(int *)(self + 0x28e4) = iVar1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_004249a6;
                }
                iVar3 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar3;
              }
LAB_004249a6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1 % 6;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                  if ((int)lVar9 != -1) goto LAB_00424a3e;
                }
                iVar2 = iVar3 + 1;
                lVar9 = (long)iVar3;
                *(int *)(self + 0x2860) = iVar2;
              }
LAB_00424a3e:
              *(int *)(self + lVar9 * 0x14 + 0x150) = (iVar1 + 1) % 6;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              iVar1 = (iVar1 + 2) % 6;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  if ((int)lVar9 != -1) goto LAB_0041b383;
                }
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar2 + 1;
              }
            }
LAB_0041b383:
            pgVar5 = self + lVar9 * 0x14;
            *(int *)(pgVar5 + 0x150) = iVar1;
          }
          goto LAB_0041b389;
        }
        if (param_1 == 0x1f6) {
          fVar11 = (float)ofRandom(3.0f);
          iVar1 = (int)fVar11;
          iVar2 = *(int *)(self + 0x2860);
          *(int *)(self + 0x28e4) = iVar1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar2;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar2);
              iVar3 = iVar2;
              if ((int)lVar9 != -1) goto LAB_00420f6e;
            }
            iVar3 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar3;
          }
LAB_00420f6e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1 % 3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 0xc80;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar2 = (iVar1 + 1) % 3;
          if (iVar3 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
              if ((int)lVar9 != -1) goto LAB_00421006;
            }
            iVar4 = iVar3 + 1;
            lVar9 = (long)iVar3;
            *(int *)(self + 0x2860) = iVar4;
          }
LAB_00421006:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar1 = (iVar1 + 2) % 3;
          if (iVar4 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar4;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar4);
              iVar3 = iVar4;
              if ((int)lVar9 != -1) goto LAB_0042109e;
            }
            iVar3 = iVar4 + 1;
            lVar9 = (long)iVar4;
            *(int *)(self + 0x2860) = iVar3;
          }
LAB_0042109e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar3 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
              if ((int)lVar9 != -1) goto LAB_00421116;
            }
            iVar4 = iVar3 + 1;
            lVar9 = (long)iVar3;
            *(int *)(self + 0x2860) = iVar4;
          }
LAB_00421116:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar4 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar4;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar4);
              iVar3 = iVar4;
              if ((int)lVar9 != -1) goto LAB_0042118e;
            }
            iVar3 = iVar4 + 1;
            lVar9 = (long)iVar4;
            *(int *)(self + 0x2860) = iVar3;
          }
LAB_0042118e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar3 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
              if ((int)lVar9 != -1) goto LAB_00421206;
            }
            iVar4 = iVar3 + 1;
            lVar9 = (long)iVar3;
            *(int *)(self + 0x2860) = iVar4;
          }
LAB_00421206:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar4 == 0) {
            *(int *)(self + 0x2860) = 1;
            iVar2 = iVar4;
          }
          else {
            iVar2 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                iVar7 = iVar3;
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  iVar7 = iVar4;
                  iVar2 = iVar3;
                }
                iVar3 = iVar7 + 1;
              } while (iVar3 < iVar4);
              if (iVar2 != -1) goto LAB_00421288;
            }
            *(int *)(self + 0x2860) = iVar4 + 1;
            iVar2 = iVar4;
          }
LAB_00421288:
          *(int *)(self + (long)iVar2 * 0x14 + 0x150) = iVar1;
          *(int *)(self + (long)iVar2 * 0x14 + 0x154) = 7000;
          *(int *)(self + (long)iVar2 * 0x14 + 0x158) = 200;
          *(int *)(self + (long)iVar2 * 0x14 + 0x15c) = 0;
          self[(long)iVar2 * 0x14 + 0x160] = 1;
          *(int *)(self + 0x2868) = 300;
          goto LAB_0041a550;
        }
        if (0x1f6 < param_1) {
          if (param_1 == 0x259) {
            iVar2 = *(int *)(self + 0x2860);
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00420526;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00420526:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
                if ((int)lVar9 != -1) goto LAB_004205a6;
              }
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_004205a6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1036;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00420626;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00420626:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x10cc;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
                if ((int)lVar9 != -1) goto LAB_004206a6;
              }
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_004206a6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1162;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00420726;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00420726:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
                if ((int)lVar9 != -1) goto LAB_004207a6;
              }
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_004207a6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x128e;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00420826;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00420826:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1324;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
                if ((int)lVar9 != -1) goto LAB_004208a6;
              }
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_004208a6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x13ba;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00420926;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00420926:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
                if ((int)lVar9 != -1) goto LAB_004209a6;
              }
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_004209a6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x14e6;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00420a26;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00420a26:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
                if ((int)lVar9 != -1) goto LAB_00420aa6;
              }
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_00420aa6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1036;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00420b26;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00420b26:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x10cc;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
                if ((int)lVar9 != -1) goto LAB_00420ba6;
              }
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_00420ba6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1162;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00420c26;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00420c26:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
                if ((int)lVar9 != -1) goto LAB_00420ca6;
              }
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_00420ca6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x128e;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00420d26;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00420d26:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1324;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
                if ((int)lVar9 != -1) goto LAB_00420da6;
              }
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_00420da6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x13ba;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00420e26;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00420e26:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 100;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              iVar2 = iVar1;
            }
            else {
              iVar2 = -1;
              iVar3 = 0;
              if (0 < iVar1) {
                do {
                  iVar4 = iVar3;
                  if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                    iVar4 = iVar1;
                    iVar2 = iVar3;
                  }
                  iVar3 = iVar4 + 1;
                } while (iVar3 < iVar1);
                if (iVar2 != -1) goto LAB_00420ea7;
              }
              *(int *)(self + 0x2860) = iVar1 + 1;
              iVar2 = iVar1;
            }
LAB_00420ea7:
            *(int *)(self + (long)iVar2 * 0x14 + 0x150) = 3;
            *(int *)(self + (long)iVar2 * 0x14 + 0x154) = 0x14e6;
            *(int *)(self + (long)iVar2 * 0x14 + 0x158) = 100;
            *(int *)(self + (long)iVar2 * 0x14 + 0x15c) = 0;
            self[(long)iVar2 * 0x14 + 0x160] = 1;
            *(int *)(self + 0x2868) = 0x78;
            goto LAB_0041a550;
          }
          if (0x259 < param_1) {
            if (param_1 == 1000) {
              iVar2 = *(int *)(self + 0x2860);
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar1 = 1;
              }
              else {
                lVar9 = -1;
                iVar1 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar1;
                      iVar1 = iVar2;
                    }
                    iVar1 = iVar1 + 1;
                  } while (iVar1 < iVar2);
                  iVar1 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_00426566;
                }
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar1;
              }
LAB_00426566:
              *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 5000;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar1 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar1) {
                  do {
                    if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar1;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar1);
                  iVar2 = iVar1;
                  if ((int)lVar9 != -1) goto LAB_004265e6;
                }
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                *(int *)(self + 0x2860) = iVar2;
              }
LAB_004265e6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 5000;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar1 = 1;
              }
              else {
                lVar9 = -1;
                iVar1 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar1;
                      iVar1 = iVar2;
                    }
                    iVar1 = iVar1 + 1;
                  } while (iVar1 < iVar2);
                  iVar1 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_00426666;
                }
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar1;
              }
LAB_00426666:
              *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 5000;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar1 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar1) {
                  do {
                    if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar1;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar1);
                  iVar2 = iVar1;
                  if ((int)lVar9 != -1) goto LAB_004266e6;
                }
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                *(int *)(self + 0x2860) = iVar2;
              }
LAB_004266e6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 5000;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar1 = 1;
              }
              else {
                lVar9 = -1;
                iVar1 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar1;
                      iVar1 = iVar2;
                    }
                    iVar1 = iVar1 + 1;
                  } while (iVar1 < iVar2);
                  iVar1 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_00426766;
                }
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar1;
              }
LAB_00426766:
              *(int *)(self + lVar9 * 0x14 + 0x150) = 4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 5000;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar1 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar2 = iVar1;
              }
              else {
                iVar2 = -1;
                iVar3 = 0;
                if (0 < iVar1) {
                  do {
                    iVar4 = iVar3;
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      iVar4 = iVar1;
                      iVar2 = iVar3;
                    }
                    iVar3 = iVar4 + 1;
                  } while (iVar3 < iVar1);
                  if (iVar2 != -1) goto LAB_004267e7;
                }
                *(int *)(self + 0x2860) = iVar1 + 1;
                iVar2 = iVar1;
              }
LAB_004267e7:
              *(int *)(self + (long)iVar2 * 0x14 + 0x150) = 5;
              *(int *)(self + (long)iVar2 * 0x14 + 0x154) = 4000;
              *(int *)(self + (long)iVar2 * 0x14 + 0x158) = 5000;
              *(int *)(self + (long)iVar2 * 0x14 + 0x15c) = 0;
              self[(long)iVar2 * 0x14 + 0x160] = 1;
              *(int *)(self + 0x2868) = 0x4b0;
              goto LAB_0041a550;
            }
            if (param_1 != 0x3e9) goto LAB_0041a550;
            iVar2 = *(int *)(self + 0x2860);
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00426256;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00426256:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
                if ((int)lVar9 != -1) goto LAB_004262d6;
              }
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_004262d6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00426356;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00426356:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
                if ((int)lVar9 != -1) goto LAB_004263d6;
              }
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_004263d6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00426456;
              }
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_00426456:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 4;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                if ((int)lVar9 != -1) goto LAB_004264d6;
              }
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar1 + 1;
            }
LAB_004264d6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = 5;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            *(int *)(self + 0x2868) = 0x32;
            goto LAB_0041a550;
          }
          if (param_1 != 600) goto LAB_0041a550;
          iVar2 = *(int *)(self + 0x2860);
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_0041882e;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_0041882e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_004188a6;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_004188a6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_00418926;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_00418926:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_004189a6;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_004189a6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_00418a26;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_00418a26:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            iVar2 = iVar1;
          }
          else {
            iVar2 = -1;
            iVar3 = 0;
            if (0 < iVar1) {
              do {
                iVar4 = iVar3;
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  iVar4 = iVar1;
                  iVar2 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar1);
              if (iVar2 != -1) goto LAB_00418aa7;
            }
            *(int *)(self + 0x2860) = iVar1 + 1;
            iVar2 = iVar1;
          }
LAB_00418aa7:
          pgVar5 = self + (long)iVar2 * 0x14;
          *(int *)(pgVar5 + 0x150) = 4;
LAB_00418abc:
          *(int *)(pgVar5 + 0x154) = 0x1450;
          *(int *)(pgVar5 + 0x158) = 400;
          *(int *)(pgVar5 + 0x15c) = 0;
          pgVar5[0x160] = 1;
          *(int *)(self + 0x2868) = 0x78;
          goto LAB_0041a550;
        }
        if (param_1 == 0x197) {
          iVar2 = *(int *)(self + 0x2860);
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_0041fd36;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_0041fd36:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 0x15;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 1;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_0041fdb6;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_0041fdb6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_0041fe36;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_0041fe36:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_0041feb6;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_0041feb6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_0041ff36;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_0041ff36:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_0041ffb6;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_0041ffb6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_00420036;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_00420036:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_004200b6;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_004200b6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_00420136;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_00420136:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_004201b6;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_004201b6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_00420236;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_00420236:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_004202b6;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_004202b6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x15e0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_00420336;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_00420336:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x15e0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_004203b6;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_004203b6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x15e0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_00420436;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_00420436:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x15e0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            iVar2 = iVar1;
          }
          else {
            iVar2 = -1;
            iVar3 = 0;
            if (0 < iVar1) {
              do {
                iVar4 = iVar3;
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  iVar4 = iVar1;
                  iVar2 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar1);
              if (iVar2 != -1) goto LAB_004204b7;
            }
            *(int *)(self + 0x2860) = iVar1 + 1;
            iVar2 = iVar1;
          }
LAB_004204b7:
          pgVar5 = self + (long)iVar2 * 0x14;
          *(int *)(pgVar5 + 0x150) = 4;
        }
        else {
          if (0x197 < param_1) {
            if (param_1 == 500) {
              fVar11 = (float)ofRandom(5.0f);
              iVar1 = (int)fVar11;
              iVar2 = *(int *)(self + 0x2860);
              *(int *)(self + 0x28e4) = iVar1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_00427727;
                }
                iVar3 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar3;
              }
LAB_00427727:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1 % 5;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                  if ((int)lVar9 != -1) goto LAB_004277bf;
                }
                iVar2 = iVar3 + 1;
                lVar9 = (long)iVar3;
                *(int *)(self + 0x2860) = iVar2;
              }
LAB_004277bf:
              *(int *)(self + lVar9 * 0x14 + 0x150) = (iVar1 + 1) % 5;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 800;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              iVar3 = (iVar1 + 2) % 5;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar2;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar2);
                  iVar4 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_0042785e;
                }
                iVar4 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar4;
              }
LAB_0042785e:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar4 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar4) {
                  do {
                    if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar4;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar4);
                  iVar2 = iVar4;
                  if ((int)lVar9 != -1) goto LAB_004278f7;
                }
                iVar2 = iVar4 + 1;
                lVar9 = (long)iVar4;
                *(int *)(self + 0x2860) = iVar2;
              }
LAB_004278f7:
              *(int *)(self + lVar9 * 0x14 + 0x150) = (iVar1 + 3) % 5;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 5000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar2;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar2);
                  iVar4 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_0042798f;
                }
                iVar4 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar4;
              }
LAB_0042798f:
              *(int *)(self + lVar9 * 0x14 + 0x150) = (iVar1 + 4) % 5;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 5000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar4 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar4) {
                  do {
                    if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar4;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar4);
                  iVar2 = iVar4;
                  if ((int)lVar9 != -1) goto LAB_00427a06;
                }
                iVar2 = iVar4 + 1;
                lVar9 = (long)iVar4;
                *(int *)(self + 0x2860) = iVar2;
              }
LAB_00427a06:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                iVar3 = iVar2;
              }
              else {
                iVar3 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    iVar7 = iVar4;
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      iVar7 = iVar2;
                      iVar3 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar2);
                  if (iVar3 != -1) goto LAB_00427a82;
                }
                *(int *)(self + 0x2860) = iVar2 + 1;
                iVar3 = iVar2;
              }
LAB_00427a82:
              pgVar5 = self + (long)iVar3 * 0x14;
              *(int *)(pgVar5 + 0x150) = iVar1 % 5;
              goto LAB_00418abc;
            }
            if (param_1 != 0x1f5) goto LAB_0041a550;
            fVar11 = (float)ofRandom(100.0f);
            if ((int)fVar11 < 0x33) {
              fVar11 = (float)ofRandom(4.0f);
              iVar1 = (int)fVar11;
              iVar2 = *(int *)(self + 0x2860);
              *(int *)(self + 0x28e4) = iVar1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_00427bee;
                }
                iVar3 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar3;
              }
LAB_00427bee:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1 % 4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              iVar2 = (iVar1 + 3) % 4;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar3;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                  if ((int)lVar9 != -1) goto LAB_00427c77;
                }
                iVar4 = iVar3 + 1;
                lVar9 = (long)iVar3;
                *(int *)(self + 0x2860) = iVar4;
              }
LAB_00427c77:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 800;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar4 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar4) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar4;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar4);
                  iVar3 = iVar4;
                  if ((int)lVar9 != -1) goto LAB_00427d07;
                }
                iVar3 = iVar4 + 1;
                lVar9 = (long)iVar4;
                *(int *)(self + 0x2860) = iVar3;
              }
LAB_00427d07:
              *(int *)(self + lVar9 * 0x14 + 0x150) = (iVar1 + 2) % 4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 800;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar3;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                  if ((int)lVar9 != -1) goto LAB_00427d97;
                }
                iVar4 = iVar3 + 1;
                lVar9 = (long)iVar3;
                *(int *)(self + 0x2860) = iVar4;
              }
LAB_00427d97:
              *(int *)(self + lVar9 * 0x14 + 0x150) = (iVar1 + 1) % 4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 0x578;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar4 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar4) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar4;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar4);
                  iVar3 = iVar4;
                  if ((int)lVar9 != -1) goto LAB_00427e17;
                }
                iVar3 = iVar4 + 1;
                lVar9 = (long)iVar4;
                *(int *)(self + 0x2860) = iVar3;
              }
LAB_00427e17:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1 % 4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 800;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar3 != 0) {
                lVar9 = -1;
                iVar1 = 0;
                if (0 < iVar3) {
                  do {
                    if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar1;
                      iVar1 = iVar3;
                    }
                    iVar1 = iVar1 + 1;
                  } while (iVar1 < iVar3);
                  goto LAB_00427655;
                }
                goto LAB_0042d88e;
              }
LAB_0042ae30:
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
            }
            else {
              fVar11 = (float)ofRandom(4.0f);
              iVar1 = (int)fVar11;
              iVar2 = *(int *)(self + 0x2860);
              *(int *)(self + 0x28e4) = iVar1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_004273b6;
                }
                iVar3 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar3;
              }
LAB_004273b6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1 % 4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              iVar2 = (iVar1 + 1) % 4;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar3;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                  if ((int)lVar9 != -1) goto LAB_00427447;
                }
                iVar4 = iVar3 + 1;
                lVar9 = (long)iVar3;
                *(int *)(self + 0x2860) = iVar4;
              }
LAB_00427447:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 800;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar4 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar4) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar4;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar4);
                  iVar3 = iVar4;
                  if ((int)lVar9 != -1) goto LAB_004274d7;
                }
                iVar3 = iVar4 + 1;
                lVar9 = (long)iVar4;
                *(int *)(self + 0x2860) = iVar3;
              }
LAB_004274d7:
              *(int *)(self + lVar9 * 0x14 + 0x150) = (iVar1 + 2) % 4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 800;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar3;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                  if ((int)lVar9 != -1) goto LAB_00427567;
                }
                iVar4 = iVar3 + 1;
                lVar9 = (long)iVar3;
                *(int *)(self + 0x2860) = iVar4;
              }
LAB_00427567:
              *(int *)(self + lVar9 * 0x14 + 0x150) = (iVar1 + 3) % 4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 0x578;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar4 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar4) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar4;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar4);
                  iVar3 = iVar4;
                  if ((int)lVar9 != -1) goto LAB_004275e7;
                }
                iVar3 = iVar4 + 1;
                lVar9 = (long)iVar4;
                *(int *)(self + 0x2860) = iVar3;
              }
LAB_004275e7:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1 % 4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 800;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar3 == 0) goto LAB_0042ae30;
              lVar9 = -1;
              iVar1 = 0;
              if (iVar3 < 1) {
LAB_0042d88e:
                lVar9 = (long)iVar3;
                *(int *)(self + 0x2860) = iVar3 + 1;
              }
              else {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar3;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar3);
LAB_00427655:
                if ((int)lVar9 == -1) goto LAB_0042d88e;
              }
            }
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            *(int *)(self + 0x2868) = 0xa0;
            goto LAB_0041a550;
          }
          if (param_1 != 0x196) goto LAB_0041a550;
          iVar2 = *(int *)(self + 0x2860);
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_0041aba6;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_0041aba6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 0x15;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 1;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_0041ac26;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_0041ac26:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_0041aca6;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_0041aca6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_0041ad26;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_0041ad26:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_0041ada6;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_0041ada6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_0041ae26;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_0041ae26:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_0041aea6;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_0041aea6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_0041af26;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_0041af26:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_0041afa6;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_0041afa6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_0041b026;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_0041b026:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x15e0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if ((int)lVar9 != -1) goto LAB_0041b0a6;
            }
            iVar1 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar1;
          }
LAB_0041b0a6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x15e0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if ((int)lVar9 != -1) goto LAB_0041b126;
            }
            iVar2 = iVar1 + 1;
            lVar9 = (long)iVar1;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_0041b126:
          *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x15e0;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            iVar1 = iVar2;
          }
          else {
            iVar1 = -1;
            iVar3 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar3;
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  iVar4 = iVar2;
                  iVar1 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar2);
              if (iVar1 != -1) goto LAB_0041b1a7;
            }
            *(int *)(self + 0x2860) = iVar2 + 1;
            iVar1 = iVar2;
          }
LAB_0041b1a7:
          pgVar5 = self + (long)iVar1 * 0x14;
          *(int *)(pgVar5 + 0x150) = 3;
        }
        *(int *)(pgVar5 + 0x154) = 0x15e0;
      }
      *(int *)(pgVar5 + 0x158) = 200;
      *(int *)(pgVar5 + 0x15c) = 0;
      pgVar5[0x160] = 1;
      *(int *)(self + 0x2868) = 5;
      *(int *)(self + 0x5414) = 1;
      goto LAB_0041a550;
    }
    if (param_1 == 0x6c) {
      fVar11 = (float)ofRandom(6.0f);
      iVar3 = (int)fVar11;
      *(int *)(self + 0x28e4) = iVar3;
      iVar2 = *(int *)(self + 0x2860);
      iVar1 = (iVar3 + 1) % 6;
      if (iVar2 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar4 = 1;
      }
      else {
        lVar9 = -1;
        iVar4 = 0;
        if (0 < iVar2) {
          do {
            if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar4;
              iVar4 = iVar2;
            }
            iVar4 = iVar4 + 1;
          } while (iVar4 < iVar2);
          iVar4 = iVar2;
          if ((int)lVar9 != -1) goto LAB_0041ee7e;
        }
        iVar4 = iVar2 + 1;
        lVar9 = (long)iVar2;
        *(int *)(self + 0x2860) = iVar4;
      }
LAB_0041ee7e:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar2 = (iVar3 + 2) % 6;
      if (iVar4 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar7 = 1;
      }
      else {
        lVar9 = -1;
        iVar7 = 0;
        if (0 < iVar4) {
          do {
            if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar7;
              iVar7 = iVar4;
            }
            iVar7 = iVar7 + 1;
          } while (iVar7 < iVar4);
          iVar7 = iVar4;
          if ((int)lVar9 != -1) goto LAB_0041ef1e;
        }
        iVar7 = iVar4 + 1;
        lVar9 = (long)iVar4;
        *(int *)(self + 0x2860) = iVar7;
      }
LAB_0041ef1e:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar4 = (iVar3 + 3) % 6;
      if (iVar7 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar8 = 1;
      }
      else {
        lVar9 = -1;
        iVar8 = 0;
        if (0 < iVar7) {
          do {
            if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar8;
              iVar8 = iVar7;
            }
            iVar8 = iVar8 + 1;
          } while (iVar8 < iVar7);
          iVar8 = iVar7;
          if ((int)lVar9 != -1) goto LAB_0041efbe;
        }
        iVar8 = iVar7 + 1;
        lVar9 = (long)iVar7;
        *(int *)(self + 0x2860) = iVar8;
      }
LAB_0041efbe:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar7 = (iVar3 + 4) % 6;
      if (iVar8 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar8) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar8;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar8);
          iVar10 = iVar8;
          if ((int)lVar9 != -1) goto LAB_0041f05e;
        }
        iVar10 = iVar8 + 1;
        lVar9 = (long)iVar8;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_0041f05e:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar8 = (iVar3 + 5) % 6;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
          if ((int)lVar9 != -1) goto LAB_0041f0f6;
        }
        iVar6 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar6;
      }
LAB_0041f0f6:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar6 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
          if ((int)lVar9 != -1) goto LAB_0041f18f;
        }
        iVar10 = iVar6 + 1;
        lVar9 = (long)iVar6;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_0041f18f:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3 % 6;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 0x960;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar10;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar10);
          iVar3 = iVar10;
          if ((int)lVar9 != -1) goto LAB_0041f207;
        }
        iVar3 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar3;
      }
LAB_0041f207:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar3 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar3) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar3;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar3);
          iVar10 = iVar3;
          if ((int)lVar9 != -1) goto LAB_0041f27f;
        }
        iVar10 = iVar3 + 1;
        lVar9 = (long)iVar3;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_0041f27f:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 5000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar10;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar10);
          iVar3 = iVar10;
          if ((int)lVar9 != -1) goto LAB_0041f2f7;
        }
        iVar3 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar3;
      }
LAB_0041f2f7:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 5000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar3 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar3) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar3;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar3);
          iVar10 = iVar3;
          if ((int)lVar9 != -1) goto LAB_0041f377;
        }
        iVar10 = iVar3 + 1;
        lVar9 = (long)iVar3;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_0041f377:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar10;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar10);
          iVar3 = iVar10;
          if ((int)lVar9 != -1) goto LAB_0041f3ef;
        }
        iVar3 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar3;
      }
LAB_0041f3ef:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 6000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar3 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar2 = 1;
      }
      else {
        lVar9 = -1;
        iVar2 = 0;
        if (0 < iVar3) {
          do {
            if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar2;
              iVar2 = iVar3;
            }
            iVar2 = iVar2 + 1;
          } while (iVar2 < iVar3);
          iVar2 = iVar3;
          if ((int)lVar9 != -1) goto LAB_0041f467;
        }
        iVar2 = iVar3 + 1;
        lVar9 = (long)iVar3;
        *(int *)(self + 0x2860) = iVar2;
      }
LAB_0041f467:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 1000;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar2 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar2) {
          do {
            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar2;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar2);
          iVar3 = iVar2;
          if ((int)lVar9 != -1) goto LAB_0041f4e7;
        }
        iVar3 = iVar2 + 1;
        lVar9 = (long)iVar2;
        *(int *)(self + 0x2860) = iVar3;
      }
LAB_0041f4e7:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 6000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar3 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar2 = 1;
      }
      else {
        lVar9 = -1;
        iVar2 = 0;
        if (0 < iVar3) {
          do {
            if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar2;
              iVar2 = iVar3;
            }
            iVar2 = iVar2 + 1;
          } while (iVar2 < iVar3);
          iVar2 = iVar3;
          if ((int)lVar9 != -1) goto LAB_0041f567;
        }
        iVar2 = iVar3 + 1;
        lVar9 = (long)iVar3;
        *(int *)(self + 0x2860) = iVar2;
      }
LAB_0041f567:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1a90;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar2 == 0) {
        *(int *)(self + 0x2860) = 1;
        iVar1 = iVar2;
      }
      else {
        iVar1 = -1;
        iVar3 = 0;
        if (0 < iVar2) {
          do {
            iVar4 = iVar3;
            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
              iVar4 = iVar2;
              iVar1 = iVar3;
            }
            iVar3 = iVar4 + 1;
          } while (iVar3 < iVar2);
          if (iVar1 != -1) goto LAB_0041f5e8;
        }
        *(int *)(self + 0x2860) = iVar2 + 1;
        iVar1 = iVar2;
      }
LAB_0041f5e8:
      *(int *)(self + (long)iVar1 * 0x14 + 0x150) = iVar8;
      *(int *)(self + (long)iVar1 * 0x14 + 0x154) = 0x1a90;
      *(int *)(self + (long)iVar1 * 0x14 + 0x158) = 400;
      *(int *)(self + (long)iVar1 * 0x14 + 0x15c) = 0;
      self[(long)iVar1 * 0x14 + 0x160] = 1;
      *(int *)(self + 0x2868) = 200;
      goto LAB_0041a550;
    }
    if (param_1 < 0x6d) {
      if (param_1 == 0x67) {
        *(int *)(self + 0x5398) = 1;
        addenemy(self,0x16,-1000,1,0);
        fVar11 = (float)ofRandom(6.0f);
        *(int *)(self + 0x28e4) = (int)fVar11;
        addenemy(self,(int)fVar11 % 6,0,0xdc0,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 3) % 6,0,0xdc0,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,0,300,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,800,300,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,0x640,300,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,0x960,300,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,0xc80,300,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0,300,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 5) % 6,800,300,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0x640,300,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 5) % 6,0x960,300,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0xc80,300,0);
        *(int *)(self + 0x2868) = 0xf0;
        goto LAB_0041a550;
      }
      if (param_1 < 0x68) {
        if (param_1 == 100) {
          fVar11 = (float)ofRandom(6.0f);
          *(int *)(self + 0x28e4) = (int)fVar11;
          addenemy(self,(int)fVar11 % 6,-1000,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,-1000,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,-1000,200,0);
          fVar11 = (float)ofRandom(6.0f);
          *(int *)(self + 0x28e4) = (int)fVar11;
          addenemy(self,(int)fVar11 % 6,-2000,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 3) % 6,-2000,200,0);
          *(int *)(self + 0x2868) = 0x32;
        }
        else if (param_1 < 0x65) {
          if (param_1 == 0) {
            fVar11 = (float)ofRandom(6.0f);
            *(int *)(self + 0x28e4) = (int)fVar11;
            addenemy(self,((int)fVar11 + 5) % 6,0,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 3) % 6,0,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,0,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,0,200,0);
            addenemy(self,*(int *)(self + 0x28e4) % 6,600,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 5) % 6,600,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,600,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 3) % 6,600,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,600,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,0x4b0,200,0);
            addenemy(self,*(int *)(self + 0x28e4) % 6,0x4b0,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 5) % 6,0x4b0,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0x4b0,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 3) % 6,0x4b0,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,0x708,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,0x708,200,0);
            addenemy(self,*(int *)(self + 0x28e4) % 6,0x708,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 5) % 6,0x708,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0x708,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 3) % 6,0x960,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,0x960,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,0x960,200,0);
            addenemy(self,*(int *)(self + 0x28e4) % 6,0x960,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 5) % 6,0x960,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,3000,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 3) % 6,3000,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,3000,200,0);
            addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,3000,200,0);
            addenemy(self,*(int *)(self + 0x28e4) % 6,3000,200,0);
            *(int *)(self + 0x2868) = 200;
          }
        }
        else if (param_1 == 0x65) {
          fVar11 = (float)ofRandom(6.0f);
          *(int *)(self + 0x28e4) = (int)fVar11;
          addenemy(self,(int)fVar11 % 6,0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 5) % 6,0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 3) % 6,0x4b0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0x4b0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 5) % 6,0x4b0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 7) % 6,0x4b0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 8) % 6,0x4b0,200,0);
          addenemy(self,*(int *)(self + 0x28e4) % 6,0x960,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,0x960,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,0x960,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0x960,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 5) % 6,0x960,200,0);
          *(int *)(self + 0x2868) = 200;
        }
        else if (param_1 == 0x66) {
          fVar11 = (float)ofRandom(6.0f);
          *(int *)(self + 0x28e4) = (int)fVar11;
          addenemy(self,(int)fVar11 % 6,0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,600,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 3) % 6,600,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 5) % 6,600,200,0);
          addenemy(self,*(int *)(self + 0x28e4) % 6,0x4b0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,0x4b0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0x4b0,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,0x708,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 3) % 6,0x708,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 5) % 6,0x708,200,0);
          addenemy(self,*(int *)(self + 0x28e4) % 6,0x960,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,0x960,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0x960,200,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,0xc80,400,0);
          addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0xc80,400,0);
          *(int *)(self + 0x2868) = 0xdc;
        }
        goto LAB_0041a550;
      }
      if (param_1 == 0x69) {
        fVar11 = (float)ofRandom(6.0f);
        iVar3 = (int)fVar11;
        *(int *)(self + 0x28e4) = iVar3;
        iVar2 = *(int *)(self + 0x2860);
        iVar1 = (iVar3 + 1) % 6;
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar2) {
            do {
              if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar2;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar2);
            iVar4 = iVar2;
            if ((int)lVar9 != -1) goto LAB_00424036;
          }
          iVar4 = iVar2 + 1;
          lVar9 = (long)iVar2;
          *(int *)(self + 0x2860) = iVar4;
        }
LAB_00424036:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar2 = (iVar3 + 2) % 6;
        if (iVar4 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
            if ((int)lVar9 != -1) goto LAB_004240d6;
          }
          iVar7 = iVar4 + 1;
          lVar9 = (long)iVar4;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_004240d6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar4 = (iVar3 + 3) % 6;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar8 = 1;
        }
        else {
          lVar9 = -1;
          iVar8 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar8;
                iVar8 = iVar7;
              }
              iVar8 = iVar8 + 1;
            } while (iVar8 < iVar7);
            iVar8 = iVar7;
            if ((int)lVar9 != -1) goto LAB_00424176;
          }
          iVar8 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar8;
        }
LAB_00424176:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar7 = (iVar3 + 4) % 6;
        if (iVar8 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar8) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar8;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar8);
            iVar10 = iVar8;
            if ((int)lVar9 != -1) goto LAB_0042420e;
          }
          iVar10 = iVar8 + 1;
          lVar9 = (long)iVar8;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_0042420e:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 800;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar8 = (iVar3 + 5) % 6;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_004242a6;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_004242a6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 1000;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_0042433f;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_0042433f:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3 % 6;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x12c0;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_004243b7;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_004243b7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 5000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00424437;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00424437:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_004244b7;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_004244b7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1518;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00424537;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00424537:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x15e0;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_004245b7;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_004245b7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00424637;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00424637:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3 % 6;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 6000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar3 = 1;
        }
        else {
          lVar9 = -1;
          iVar3 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar3;
                iVar3 = iVar10;
              }
              iVar3 = iVar3 + 1;
            } while (iVar3 < iVar10);
            iVar3 = iVar10;
            if ((int)lVar9 != -1) goto LAB_004246b7;
          }
          iVar3 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar3;
        }
LAB_004246b7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1838;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 0x44c;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar3 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar3) {
            do {
              if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar3;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar3);
            iVar1 = iVar3;
            if ((int)lVar9 != -1) goto LAB_00424737;
          }
          iVar1 = iVar3 + 1;
          lVar9 = (long)iVar3;
          *(int *)(self + 0x2860) = iVar1;
        }
LAB_00424737:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 900;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar1 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar1;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
            if ((int)lVar9 != -1) goto LAB_004247b7;
          }
          iVar2 = iVar1 + 1;
          lVar9 = (long)iVar1;
          *(int *)(self + 0x2860) = iVar2;
        }
LAB_004247b7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x19c8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 700;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar2;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
            if ((int)lVar9 != -1) goto LAB_00424837;
          }
          iVar1 = iVar2 + 1;
          lVar9 = (long)iVar2;
          *(int *)(self + 0x2860) = iVar1;
        }
LAB_00424837:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1a90;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 500;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar1 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar2 = iVar1;
        }
        else {
          iVar2 = -1;
          iVar3 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar3;
              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                iVar4 = iVar1;
                iVar2 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar1);
            if (iVar2 != -1) goto LAB_004248b8;
          }
          *(int *)(self + 0x2860) = iVar1 + 1;
          iVar2 = iVar1;
        }
LAB_004248b8:
        *(int *)(self + (long)iVar2 * 0x14 + 0x150) = iVar8;
        *(int *)(self + (long)iVar2 * 0x14 + 0x154) = 7000;
        *(int *)(self + (long)iVar2 * 0x14 + 0x158) = 300;
        *(int *)(self + (long)iVar2 * 0x14 + 0x15c) = 0;
        self[(long)iVar2 * 0x14 + 0x160] = 1;
        *(int *)(self + 0x2868) = 300;
        goto LAB_0041a550;
      }
      if (param_1 < 0x69) {
        *(int *)(self + 0x5398) = 1;
        addenemy(self,0x16,-1000,1,0);
        fVar11 = (float)ofRandom(6.0f);
        *(int *)(self + 0x28e4) = (int)fVar11;
        addenemy(self,((int)fVar11 + 1) % 6,0,200,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 2) % 6,0,200,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 3) % 6,0,200,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 4) % 6,0,200,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 5) % 6,0,0xbc2,0);
        addenemy(self,*(int *)(self + 0x28e4) % 6,0x578,200,0);
        addenemy(self,(*(int *)(self + 0x28e4) + 1) % 6,0x578,200,0);
        iVar2 = *(int *)(self + 0x28e4);
        iVar1 = *(int *)(self + 0x2860);
        iVar3 = (iVar2 + 2) % 6;
        if (iVar1 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar1) {
            do {
              if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar1;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar1);
            iVar4 = iVar1;
            if ((int)lVar9 != -1) goto LAB_00423ca6;
          }
          iVar4 = iVar1 + 1;
          lVar9 = (long)iVar1;
          *(int *)(self + 0x2860) = iVar4;
        }
LAB_00423ca6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1518;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar1 = (iVar2 + 3) % 6;
        if (iVar4 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
            if ((int)lVar9 != -1) goto LAB_00423d47;
          }
          iVar7 = iVar4 + 1;
          lVar9 = (long)iVar4;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_00423d47:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1518;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar7;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar7);
            iVar4 = iVar7;
            if ((int)lVar9 != -1) goto LAB_00423ddf;
          }
          iVar4 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar4;
        }
LAB_00423ddf:
        *(int *)(self + lVar9 * 0x14 + 0x150) = (iVar2 + 4) % 6;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1a90;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar4 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
            if ((int)lVar9 != -1) goto LAB_00423e56;
          }
          iVar7 = iVar4 + 1;
          lVar9 = (long)iVar4;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_00423e56:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1a90;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar7;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar7);
            iVar1 = iVar7;
            if ((int)lVar9 != -1) goto LAB_00423ecf;
          }
          iVar1 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar1;
        }
LAB_00423ecf:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1a90;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar1 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar3 = iVar1;
        }
        else {
          iVar3 = -1;
          iVar4 = 0;
          if (0 < iVar1) {
            do {
              iVar7 = iVar4;
              if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                iVar7 = iVar1;
                iVar3 = iVar4;
              }
              iVar4 = iVar7 + 1;
            } while (iVar4 < iVar1);
            if (iVar3 != -1) goto LAB_00423f68;
          }
          *(int *)(self + 0x2860) = iVar1 + 1;
          iVar3 = iVar1;
        }
LAB_00423f68:
        *(int *)(self + (long)iVar3 * 0x14 + 0x150) = (iVar2 + 1) % 6;
        *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 0x1a90;
        *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
        *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
        self[(long)iVar3 * 0x14 + 0x160] = 1;
        *(int *)(self + 0x2868) = 0xf0;
        goto LAB_0041a550;
      }
      if (param_1 == 0x6a) {
        fVar11 = (float)ofRandom(6.0f);
        iVar3 = (int)fVar11;
        *(int *)(self + 0x28e4) = iVar3;
        iVar2 = *(int *)(self + 0x2860);
        iVar1 = (iVar3 + 5) % 6;
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar2) {
            do {
              if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar2;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar2);
            iVar4 = iVar2;
            if ((int)lVar9 != -1) goto LAB_004231ee;
          }
          iVar4 = iVar2 + 1;
          lVar9 = (long)iVar2;
          *(int *)(self + 0x2860) = iVar4;
        }
LAB_004231ee:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar2 = (iVar3 + 4) % 6;
        if (iVar4 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
            if ((int)lVar9 != -1) goto LAB_0042328e;
          }
          iVar7 = iVar4 + 1;
          lVar9 = (long)iVar4;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_0042328e:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 0x15e;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar4 = (iVar3 + 3) % 6;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar8 = 1;
        }
        else {
          lVar9 = -1;
          iVar8 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar8;
                iVar8 = iVar7;
              }
              iVar8 = iVar8 + 1;
            } while (iVar8 < iVar7);
            iVar8 = iVar7;
            if ((int)lVar9 != -1) goto LAB_0042332e;
          }
          iVar8 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar8;
        }
LAB_0042332e:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar7 = (iVar3 + 2) % 6;
        if (iVar8 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar8) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar8;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar8);
            iVar10 = iVar8;
            if ((int)lVar9 != -1) goto LAB_004233c6;
          }
          iVar10 = iVar8 + 1;
          lVar9 = (long)iVar8;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_004233c6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 0x2ee;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar8 = (iVar3 + 1) % 6;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_0042345e;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_0042345e:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 900;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_004234f7;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_004234f7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3 % 6;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x128e;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_00423577;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_00423577:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1324;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_004235f7;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_004235f7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x13ba;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_00423677;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_00423677:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_004236f7;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_004236f7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x14e6;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_00423777;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_00423777:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x157c;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_004237f7;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_004237f7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3 % 6;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1612;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar3 = 1;
        }
        else {
          lVar9 = -1;
          iVar3 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar3;
                iVar3 = iVar10;
              }
              iVar3 = iVar3 + 1;
            } while (iVar3 < iVar10);
            iVar3 = iVar10;
            if ((int)lVar9 != -1) goto LAB_00423877;
          }
          iVar3 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar3;
        }
LAB_00423877:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 0x38e;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar3 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar3) {
            do {
              if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar3;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar3);
            iVar1 = iVar3;
            if ((int)lVar9 != -1) goto LAB_004238f7;
          }
          iVar1 = iVar3 + 1;
          lVar9 = (long)iVar3;
          *(int *)(self + 0x2860) = iVar1;
        }
LAB_004238f7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x173e;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 0x2f8;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar1 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar1;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
            if ((int)lVar9 != -1) goto LAB_00423977;
          }
          iVar2 = iVar1 + 1;
          lVar9 = (long)iVar1;
          *(int *)(self + 0x2860) = iVar2;
        }
LAB_00423977:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x17d4;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 0x262;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar2;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
            if ((int)lVar9 != -1) goto LAB_004239f7;
          }
          iVar1 = iVar2 + 1;
          lVar9 = (long)iVar2;
          *(int *)(self + 0x2860) = iVar1;
        }
LAB_004239f7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x186a;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 0x1c2;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar1 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar2 = iVar1;
        }
        else {
          iVar2 = -1;
          iVar3 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar3;
              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                iVar4 = iVar1;
                iVar2 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar1);
            if (iVar2 != -1) goto LAB_00423a78;
          }
          *(int *)(self + 0x2860) = iVar1 + 1;
          iVar2 = iVar1;
        }
LAB_00423a78:
        *(int *)(self + (long)iVar2 * 0x14 + 0x150) = iVar8;
        *(int *)(self + (long)iVar2 * 0x14 + 0x154) = 0x1900;
        *(int *)(self + (long)iVar2 * 0x14 + 0x158) = 300;
        *(int *)(self + (long)iVar2 * 0x14 + 0x15c) = 0;
        self[(long)iVar2 * 0x14 + 0x160] = 1;
        *(int *)(self + 0x2868) = 200;
        goto LAB_0041a550;
      }
      if (param_1 != 0x6b) goto LAB_0041a550;
      fVar11 = (float)ofRandom(6.0f);
      iVar3 = (int)fVar11;
      *(int *)(self + 0x28e4) = iVar3;
      iVar2 = *(int *)(self + 0x2860);
      iVar1 = (iVar3 + 1) % 6;
      if (iVar2 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar4 = 1;
      }
      else {
        lVar9 = -1;
        iVar4 = 0;
        if (0 < iVar2) {
          do {
            if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar4;
              iVar4 = iVar2;
            }
            iVar4 = iVar4 + 1;
          } while (iVar4 < iVar2);
          iVar4 = iVar2;
          if ((int)lVar9 != -1) goto LAB_00419fd6;
        }
        iVar4 = iVar2 + 1;
        lVar9 = (long)iVar2;
        *(int *)(self + 0x2860) = iVar4;
      }
LAB_00419fd6:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar2 = (iVar3 + 2) % 6;
      if (iVar4 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar7 = 1;
      }
      else {
        lVar9 = -1;
        iVar7 = 0;
        if (0 < iVar4) {
          do {
            if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar7;
              iVar7 = iVar4;
            }
            iVar7 = iVar7 + 1;
          } while (iVar7 < iVar4);
          iVar7 = iVar4;
          if ((int)lVar9 != -1) goto LAB_0041a076;
        }
        iVar7 = iVar4 + 1;
        lVar9 = (long)iVar4;
        *(int *)(self + 0x2860) = iVar7;
      }
LAB_0041a076:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 800;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar7 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar4 = 1;
      }
      else {
        lVar9 = -1;
        iVar4 = 0;
        if (0 < iVar7) {
          do {
            if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar4;
              iVar4 = iVar7;
            }
            iVar4 = iVar4 + 1;
          } while (iVar4 < iVar7);
          iVar4 = iVar7;
          if ((int)lVar9 != -1) goto LAB_0041a10e;
        }
        iVar4 = iVar7 + 1;
        lVar9 = (long)iVar7;
        *(int *)(self + 0x2860) = iVar4;
      }
LAB_0041a10e:
      *(int *)(self + lVar9 * 0x14 + 0x150) = (iVar3 + 3) % 6;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 0x578;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar7 = (iVar3 + 4) % 6;
      if (iVar4 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar8 = 1;
      }
      else {
        lVar9 = -1;
        iVar8 = 0;
        if (0 < iVar4) {
          do {
            if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar8;
              iVar8 = iVar4;
            }
            iVar8 = iVar8 + 1;
          } while (iVar8 < iVar4);
          iVar8 = iVar4;
          if ((int)lVar9 != -1) goto LAB_0041a1a6;
        }
        iVar8 = iVar4 + 1;
        lVar9 = (long)iVar4;
        *(int *)(self + 0x2860) = iVar8;
      }
LAB_0041a1a6:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 800;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar4 = (iVar3 + 5) % 6;
      if (iVar8 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar8) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar8;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar8);
          iVar10 = iVar8;
          if ((int)lVar9 != -1) goto LAB_0041a246;
        }
        iVar10 = iVar8 + 1;
        lVar9 = (long)iVar8;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_0041a246:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar8 = 1;
      }
      else {
        lVar9 = -1;
        iVar8 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar8;
              iVar8 = iVar10;
            }
            iVar8 = iVar8 + 1;
          } while (iVar8 < iVar10);
          iVar8 = iVar10;
          if ((int)lVar9 != -1) goto LAB_0041a2df;
        }
        iVar8 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar8;
      }
LAB_0041a2df:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3 % 6;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 5000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 0x708;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar8 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar8) {
          do {
            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar8;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar8);
          iVar3 = iVar8;
          if ((int)lVar9 != -1) goto LAB_0041a357;
        }
        iVar3 = iVar8 + 1;
        lVar9 = (long)iVar8;
        *(int *)(self + 0x2860) = iVar3;
      }
LAB_0041a357:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1518;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 0x640;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar3 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar1 = 1;
      }
      else {
        lVar9 = -1;
        iVar1 = 0;
        if (0 < iVar3) {
          do {
            if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar1;
              iVar1 = iVar3;
            }
            iVar1 = iVar1 + 1;
          } while (iVar1 < iVar3);
          iVar1 = iVar3;
          if ((int)lVar9 != -1) goto LAB_0041a3d7;
        }
        iVar1 = iVar3 + 1;
        lVar9 = (long)iVar3;
        *(int *)(self + 0x2860) = iVar1;
      }
LAB_0041a3d7:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1518;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 0x640;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar1 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar1) {
          do {
            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar1;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar1);
          iVar3 = iVar1;
          if ((int)lVar9 != -1) goto LAB_0041a457;
        }
        iVar3 = iVar1 + 1;
        lVar9 = (long)iVar1;
        *(int *)(self + 0x2860) = iVar3;
      }
LAB_0041a457:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 6000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 800;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar3 == 0) {
        *(int *)(self + 0x2860) = 1;
        iVar2 = iVar3;
      }
      else {
        iVar2 = -1;
        iVar1 = 0;
        if (0 < iVar3) {
          do {
            iVar4 = iVar1;
            if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
              iVar4 = iVar3;
              iVar2 = iVar1;
            }
            iVar1 = iVar4 + 1;
          } while (iVar1 < iVar3);
          if (iVar2 != -1) goto LAB_0041a4da;
        }
        *(int *)(self + 0x2860) = iVar3 + 1;
        iVar2 = iVar3;
      }
LAB_0041a4da:
      *(int *)(self + (long)iVar2 * 0x14 + 0x150) = iVar7;
      *(int *)(self + (long)iVar2 * 0x14 + 0x154) = 6000;
      *(int *)(self + (long)iVar2 * 0x14 + 0x158) = 800;
      *(int *)(self + (long)iVar2 * 0x14 + 0x15c) = 0;
      self[(long)iVar2 * 0x14 + 0x160] = 1;
      *(int *)(self + 0x2868) = 200;
      goto LAB_0041a550;
    }
    if (param_1 == 0x71) {
      iVar2 = *(int *)(self + 0x2860);
      *(int *)(self + 0x5398) = 1;
      if (iVar2 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
      }
      else {
        lVar9 = -1;
        iVar1 = 0;
        if (0 < iVar2) {
          do {
            if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar1;
              iVar1 = iVar2;
            }
            iVar1 = iVar1 + 1;
          } while (iVar1 < iVar2);
          if ((int)lVar9 != -1) goto LAB_00421f8e;
        }
        lVar9 = (long)iVar2;
        *(int *)(self + 0x2860) = iVar2 + 1;
      }
LAB_00421f8e:
      fVar11 = 6.0f;
      *(int *)(self + lVar9 * 0x14 + 0x150) = 0x16;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 3000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 1;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      fVar11 = (float)ofRandom(fVar11);
      iVar1 = (int)fVar11;
      *(int *)(self + 0x28e4) = iVar1;
      iVar2 = *(int *)(self + 0x2860);
      iVar3 = (iVar1 + 5) % 6;
      if (iVar2 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar4 = 1;
      }
      else {
        lVar9 = -1;
        iVar4 = 0;
        if (0 < iVar2) {
          do {
            if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar4;
              iVar4 = iVar2;
            }
            iVar4 = iVar4 + 1;
          } while (iVar4 < iVar2);
          iVar4 = iVar2;
          if ((int)lVar9 != -1) goto LAB_0042204e;
        }
        iVar4 = iVar2 + 1;
        lVar9 = (long)iVar2;
        *(int *)(self + 0x2860) = iVar4;
      }
LAB_0042204e:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar2 = (iVar1 + 4) % 6;
      if (iVar4 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar7 = 1;
      }
      else {
        lVar9 = -1;
        iVar7 = 0;
        if (0 < iVar4) {
          do {
            if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar7;
              iVar7 = iVar4;
            }
            iVar7 = iVar7 + 1;
          } while (iVar7 < iVar4);
          iVar7 = iVar4;
          if ((int)lVar9 != -1) goto LAB_004220ee;
        }
        iVar7 = iVar4 + 1;
        lVar9 = (long)iVar4;
        *(int *)(self + 0x2860) = iVar7;
      }
LAB_004220ee:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar4 = (iVar1 + 3) % 6;
      if (iVar7 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar8 = 1;
      }
      else {
        lVar9 = -1;
        iVar8 = 0;
        if (0 < iVar7) {
          do {
            if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar8;
              iVar8 = iVar7;
            }
            iVar8 = iVar8 + 1;
          } while (iVar8 < iVar7);
          iVar8 = iVar7;
          if ((int)lVar9 != -1) goto LAB_0042218e;
        }
        iVar8 = iVar7 + 1;
        lVar9 = (long)iVar7;
        *(int *)(self + 0x2860) = iVar8;
      }
LAB_0042218e:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar7 = (iVar1 + 2) % 6;
      if (iVar8 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar8) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar8;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar8);
          iVar10 = iVar8;
          if ((int)lVar9 != -1) goto LAB_0042222e;
        }
        iVar10 = iVar8 + 1;
        lVar9 = (long)iVar8;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_0042222e:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar8 = (iVar1 + 1) % 6;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
          if ((int)lVar9 != -1) goto LAB_004222c6;
        }
        iVar6 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar6;
      }
LAB_004222c6:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar1 = iVar1 % 6;
      if (iVar6 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
          if ((int)lVar9 != -1) goto LAB_00422356;
        }
        iVar10 = iVar6 + 1;
        lVar9 = (long)iVar6;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_00422356:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
          if ((int)lVar9 != -1) goto LAB_004223ce;
        }
        iVar6 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar6;
      }
LAB_004223ce:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar6 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
          if ((int)lVar9 != -1) goto LAB_00422446;
        }
        iVar10 = iVar6 + 1;
        lVar9 = (long)iVar6;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_00422446:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
          if ((int)lVar9 != -1) goto LAB_004224c6;
        }
        iVar6 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar6;
      }
LAB_004224c6:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar6 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
          if ((int)lVar9 != -1) goto LAB_00422546;
        }
        iVar10 = iVar6 + 1;
        lVar9 = (long)iVar6;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_00422546:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
          if ((int)lVar9 != -1) goto LAB_004225c6;
        }
        iVar6 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar6;
      }
LAB_004225c6:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar6 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
          if ((int)lVar9 != -1) goto LAB_0042263e;
        }
        iVar10 = iVar6 + 1;
        lVar9 = (long)iVar6;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_0042263e:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
          if ((int)lVar9 != -1) goto LAB_004226b6;
        }
        iVar6 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar6;
      }
LAB_004226b6:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar6 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
          if ((int)lVar9 != -1) goto LAB_00422736;
        }
        iVar10 = iVar6 + 1;
        lVar9 = (long)iVar6;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_00422736:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
          if ((int)lVar9 != -1) goto LAB_004227b6;
        }
        iVar6 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar6;
      }
LAB_004227b6:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar6 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
          if ((int)lVar9 != -1) goto LAB_00422836;
        }
        iVar10 = iVar6 + 1;
        lVar9 = (long)iVar6;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_00422836:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
          if ((int)lVar9 != -1) goto LAB_004228b6;
        }
        iVar6 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar6;
      }
LAB_004228b6:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar6 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
          if ((int)lVar9 != -1) goto LAB_0042292e;
        }
        iVar10 = iVar6 + 1;
        lVar9 = (long)iVar6;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_0042292e:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
          if ((int)lVar9 != -1) goto LAB_004229a6;
        }
        iVar6 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar6;
      }
LAB_004229a6:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar6 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
          if ((int)lVar9 != -1) goto LAB_00422a26;
        }
        iVar10 = iVar6 + 1;
        lVar9 = (long)iVar6;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_00422a26:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
          if ((int)lVar9 != -1) goto LAB_00422aa6;
        }
        iVar6 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar6;
      }
LAB_00422aa6:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar6 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
          if ((int)lVar9 != -1) goto LAB_00422b26;
        }
        iVar10 = iVar6 + 1;
        lVar9 = (long)iVar6;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_00422b26:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
          if ((int)lVar9 != -1) goto LAB_00422ba6;
        }
        iVar6 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar6;
      }
LAB_00422ba6:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar6 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar6) {
          do {
            if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar6;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar6);
          iVar10 = iVar6;
          if ((int)lVar9 != -1) goto LAB_00422c1e;
        }
        iVar10 = iVar6 + 1;
        lVar9 = (long)iVar6;
        *(int *)(self + 0x2860) = iVar10;
      }
LAB_00422c1e:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar10 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar6 = 1;
      }
      else {
        lVar9 = -1;
        iVar6 = 0;
        if (0 < iVar10) {
          do {
            if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar6;
              iVar6 = iVar10;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar10);
          iVar6 = iVar10;
          if ((int)lVar9 != -1) goto LAB_00422c96;
        }
        iVar6 = iVar10 + 1;
        lVar9 = (long)iVar10;
        *(int *)(self + 0x2860) = iVar6;
      }
LAB_00422c96:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar6 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar6) {
          do {
            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar6;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar6);
          iVar3 = iVar6;
          if ((int)lVar9 != -1) goto LAB_00422d17;
        }
        iVar3 = iVar6 + 1;
        lVar9 = (long)iVar6;
        *(int *)(self + 0x2860) = iVar3;
      }
LAB_00422d17:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar3 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar2 = 1;
      }
      else {
        lVar9 = -1;
        iVar2 = 0;
        if (0 < iVar3) {
          do {
            if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar2;
              iVar2 = iVar3;
            }
            iVar2 = iVar2 + 1;
          } while (iVar2 < iVar3);
          iVar2 = iVar3;
          if ((int)lVar9 != -1) goto LAB_00422d97;
        }
        iVar2 = iVar3 + 1;
        lVar9 = (long)iVar3;
        *(int *)(self + 0x2860) = iVar2;
      }
LAB_00422d97:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar2 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar2) {
          do {
            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar2;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar2);
          iVar3 = iVar2;
          if ((int)lVar9 != -1) goto LAB_00422e17;
        }
        iVar3 = iVar2 + 1;
        lVar9 = (long)iVar2;
        *(int *)(self + 0x2860) = iVar3;
      }
LAB_00422e17:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar3 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar2 = 1;
      }
      else {
        lVar9 = -1;
        iVar2 = 0;
        if (0 < iVar3) {
          do {
            if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar2;
              iVar2 = iVar3;
            }
            iVar2 = iVar2 + 1;
          } while (iVar2 < iVar3);
          iVar2 = iVar3;
          if ((int)lVar9 != -1) goto LAB_00422e97;
        }
        iVar2 = iVar3 + 1;
        lVar9 = (long)iVar3;
        *(int *)(self + 0x2860) = iVar2;
      }
LAB_00422e97:
      *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar3 = iVar2;
      if (iVar2 == 0) {
LAB_0041c650:
        *(int *)(self + 0x2860) = 1;
      }
      else {
        iVar3 = -1;
        iVar4 = 0;
        if (0 < iVar2) {
          do {
            iVar7 = iVar4;
            if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
              iVar7 = iVar2;
              iVar3 = iVar4;
            }
            iVar4 = iVar7 + 1;
          } while (iVar4 < iVar2);
LAB_0041c624:
          if (iVar3 != -1) goto LAB_0041c630;
        }
LAB_00427aa0:
        iVar3 = iVar2;
        *(int *)(self + 0x2860) = iVar3 + 1;
      }
LAB_0041c630:
      pgVar5 = self + (long)iVar3 * 0x14;
      *(int *)(pgVar5 + 0x150) = iVar1;
    }
    else {
      if (param_1 < 0x72) {
        if (param_1 == 0x6e) {
          fVar11 = (float)ofRandom(6.0f);
          iVar1 = (int)fVar11;
          *(int *)(self + 0x28e4) = iVar1;
          iVar2 = *(int *)(self + 0x2860);
          iVar3 = (iVar1 + 5) % 6;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar2;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar2);
              iVar4 = iVar2;
              if ((int)lVar9 != -1) goto LAB_0041db36;
            }
            iVar4 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar4;
          }
LAB_0041db36:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar2 = (iVar1 + 4) % 6;
          if (iVar4 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar7 = 1;
          }
          else {
            lVar9 = -1;
            iVar7 = 0;
            if (0 < iVar4) {
              do {
                if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar7;
                  iVar7 = iVar4;
                }
                iVar7 = iVar7 + 1;
              } while (iVar7 < iVar4);
              iVar7 = iVar4;
              if ((int)lVar9 != -1) goto LAB_0041dbd6;
            }
            iVar7 = iVar4 + 1;
            lVar9 = (long)iVar4;
            *(int *)(self + 0x2860) = iVar7;
          }
LAB_0041dbd6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar4 = (iVar1 + 2) % 6;
          if (iVar7 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar8 = 1;
          }
          else {
            lVar9 = -1;
            iVar8 = 0;
            if (0 < iVar7) {
              do {
                if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar8;
                  iVar8 = iVar7;
                }
                iVar8 = iVar8 + 1;
              } while (iVar8 < iVar7);
              iVar8 = iVar7;
              if ((int)lVar9 != -1) goto LAB_0041dc76;
            }
            iVar8 = iVar7 + 1;
            lVar9 = (long)iVar7;
            *(int *)(self + 0x2860) = iVar8;
          }
LAB_0041dc76:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar7 = (iVar1 + 1) % 6;
          if (iVar8 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar8) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar8;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar8);
              iVar10 = iVar8;
              if ((int)lVar9 != -1) goto LAB_0041dd16;
            }
            iVar10 = iVar8 + 1;
            lVar9 = (long)iVar8;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_0041dd16:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar8 = iVar1 % 6;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_0041dda6;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_0041dda6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar1 = (iVar1 + 3) % 6;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_0041de3e;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_0041de3e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_0041deb6;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_0041deb6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1324;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_0041df36;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_0041df36:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1324;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_0041dfb6;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_0041dfb6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_0041e036;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_0041e036:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_0041e0b6;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_0041e0b6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x157c;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_0041e12e;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_0041e12e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x157c;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_0041e1a6;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_0041e1a6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar6;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar6);
              iVar4 = iVar6;
              if ((int)lVar9 != -1) goto LAB_0041e227;
            }
            iVar4 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar4;
          }
LAB_0041e227:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar4 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar4;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar4);
              iVar3 = iVar4;
              if ((int)lVar9 != -1) goto LAB_0041e2a7;
            }
            iVar3 = iVar4 + 1;
            lVar9 = (long)iVar4;
            *(int *)(self + 0x2860) = iVar3;
          }
LAB_0041e2a7:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x17d4;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar3 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
              if ((int)lVar9 != -1) goto LAB_0041e327;
            }
            iVar4 = iVar3 + 1;
            lVar9 = (long)iVar3;
            *(int *)(self + 0x2860) = iVar4;
          }
LAB_0041e327:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x17d4;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar4 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar4) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar4;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar4);
              iVar2 = iVar4;
              if ((int)lVar9 != -1) goto LAB_0041e3a7;
            }
            iVar2 = iVar4 + 1;
            lVar9 = (long)iVar4;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_0041e3a7:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar3 = iVar2;
          if (iVar2 == 0) goto LAB_0041daa0;
          iVar3 = -1;
          iVar4 = 0;
          if (iVar2 < 1) {
LAB_0042ae5e:
            iVar3 = iVar2;
            *(int *)(self + 0x2860) = iVar3 + 1;
          }
          else {
            do {
              iVar7 = iVar4;
              if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                iVar7 = iVar2;
                iVar3 = iVar4;
              }
              iVar4 = iVar7 + 1;
            } while (iVar4 < iVar2);
LAB_0041da4c:
            if (iVar3 == -1) goto LAB_0042ae5e;
          }
        }
        else {
          if (0x6d < param_1) {
            if (param_1 != 0x6f) {
              if (param_1 != 0x70) goto LAB_0041a550;
              iVar2 = *(int *)(self + 0x2860);
              *(int *)(self + 0x5398) = 1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
              }
              else {
                lVar9 = -1;
                iVar1 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar1;
                      iVar1 = iVar2;
                    }
                    iVar1 = iVar1 + 1;
                  } while (iVar1 < iVar2);
                  if ((int)lVar9 != -1) goto LAB_0041b6a6;
                }
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar2 + 1;
              }
LAB_0041b6a6:
              fVar11 = 6.0f;
              *(int *)(self + lVar9 * 0x14 + 0x150) = 0x16;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 3000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 1;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              fVar11 = (float)ofRandom(fVar11);
              iVar1 = (int)fVar11;
              *(int *)(self + 0x28e4) = iVar1;
              iVar2 = *(int *)(self + 0x2860);
              iVar3 = (iVar1 + 1) % 6;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar2;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar2);
                  iVar4 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_0041b766;
                }
                iVar4 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar4;
              }
LAB_0041b766:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              iVar2 = (iVar1 + 2) % 6;
              if (iVar4 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar7 = 1;
              }
              else {
                lVar9 = -1;
                iVar7 = 0;
                if (0 < iVar4) {
                  do {
                    if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar7;
                      iVar7 = iVar4;
                    }
                    iVar7 = iVar7 + 1;
                  } while (iVar7 < iVar4);
                  iVar7 = iVar4;
                  if ((int)lVar9 != -1) goto LAB_0041b806;
                }
                iVar7 = iVar4 + 1;
                lVar9 = (long)iVar4;
                *(int *)(self + 0x2860) = iVar7;
              }
LAB_0041b806:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              iVar4 = (iVar1 + 3) % 6;
              if (iVar7 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar8 = 1;
              }
              else {
                lVar9 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar8;
                      iVar8 = iVar7;
                    }
                    iVar8 = iVar8 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                  if ((int)lVar9 != -1) goto LAB_0041b8a6;
                }
                iVar8 = iVar7 + 1;
                lVar9 = (long)iVar7;
                *(int *)(self + 0x2860) = iVar8;
              }
LAB_0041b8a6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              iVar7 = (iVar1 + 4) % 6;
              if (iVar8 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar8) {
                  do {
                    if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar8;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar8);
                  iVar10 = iVar8;
                  if ((int)lVar9 != -1) goto LAB_0041b946;
                }
                iVar10 = iVar8 + 1;
                lVar9 = (long)iVar8;
                *(int *)(self + 0x2860) = iVar10;
              }
LAB_0041b946:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              iVar8 = (iVar1 + 5) % 6;
              if (iVar10 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                  if ((int)lVar9 != -1) goto LAB_0041b9de;
                }
                iVar6 = iVar10 + 1;
                lVar9 = (long)iVar10;
                *(int *)(self + 0x2860) = iVar6;
              }
LAB_0041b9de:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              iVar1 = iVar1 % 6;
              if (iVar6 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                  if ((int)lVar9 != -1) goto LAB_0041ba76;
                }
                iVar10 = iVar6 + 1;
                lVar9 = (long)iVar6;
                *(int *)(self + 0x2860) = iVar10;
              }
LAB_0041ba76:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar10 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                  if ((int)lVar9 != -1) goto LAB_0041baee;
                }
                iVar6 = iVar10 + 1;
                lVar9 = (long)iVar10;
                *(int *)(self + 0x2860) = iVar6;
              }
LAB_0041baee:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar6 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                  if ((int)lVar9 != -1) goto LAB_0041bb66;
                }
                iVar10 = iVar6 + 1;
                lVar9 = (long)iVar6;
                *(int *)(self + 0x2860) = iVar10;
              }
LAB_0041bb66:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar10 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                  if ((int)lVar9 != -1) goto LAB_0041bbe6;
                }
                iVar6 = iVar10 + 1;
                lVar9 = (long)iVar10;
                *(int *)(self + 0x2860) = iVar6;
              }
LAB_0041bbe6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar6 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                  if ((int)lVar9 != -1) goto LAB_0041bc66;
                }
                iVar10 = iVar6 + 1;
                lVar9 = (long)iVar6;
                *(int *)(self + 0x2860) = iVar10;
              }
LAB_0041bc66:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar10 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                  if ((int)lVar9 != -1) goto LAB_0041bce6;
                }
                iVar6 = iVar10 + 1;
                lVar9 = (long)iVar10;
                *(int *)(self + 0x2860) = iVar6;
              }
LAB_0041bce6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar6 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                  if ((int)lVar9 != -1) goto LAB_0041bd5e;
                }
                iVar10 = iVar6 + 1;
                lVar9 = (long)iVar6;
                *(int *)(self + 0x2860) = iVar10;
              }
LAB_0041bd5e:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar10 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                  if ((int)lVar9 != -1) goto LAB_0041bdd6;
                }
                iVar6 = iVar10 + 1;
                lVar9 = (long)iVar10;
                *(int *)(self + 0x2860) = iVar6;
              }
LAB_0041bdd6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar6 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                  if ((int)lVar9 != -1) goto LAB_0041be56;
                }
                iVar10 = iVar6 + 1;
                lVar9 = (long)iVar6;
                *(int *)(self + 0x2860) = iVar10;
              }
LAB_0041be56:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar10 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                  if ((int)lVar9 != -1) goto LAB_0041bed6;
                }
                iVar6 = iVar10 + 1;
                lVar9 = (long)iVar10;
                *(int *)(self + 0x2860) = iVar6;
              }
LAB_0041bed6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar6 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                  if ((int)lVar9 != -1) goto LAB_0041bf56;
                }
                iVar10 = iVar6 + 1;
                lVar9 = (long)iVar6;
                *(int *)(self + 0x2860) = iVar10;
              }
LAB_0041bf56:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar10 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                  if ((int)lVar9 != -1) goto LAB_0041bfd6;
                }
                iVar6 = iVar10 + 1;
                lVar9 = (long)iVar10;
                *(int *)(self + 0x2860) = iVar6;
              }
LAB_0041bfd6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar6 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                  if ((int)lVar9 != -1) goto LAB_0041c04e;
                }
                iVar10 = iVar6 + 1;
                lVar9 = (long)iVar6;
                *(int *)(self + 0x2860) = iVar10;
              }
LAB_0041c04e:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar10 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                  if ((int)lVar9 != -1) goto LAB_0041c0c6;
                }
                iVar6 = iVar10 + 1;
                lVar9 = (long)iVar10;
                *(int *)(self + 0x2860) = iVar6;
              }
LAB_0041c0c6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar6 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                  if ((int)lVar9 != -1) goto LAB_0041c146;
                }
                iVar10 = iVar6 + 1;
                lVar9 = (long)iVar6;
                *(int *)(self + 0x2860) = iVar10;
              }
LAB_0041c146:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar10 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                  if ((int)lVar9 != -1) goto LAB_0041c1c6;
                }
                iVar6 = iVar10 + 1;
                lVar9 = (long)iVar10;
                *(int *)(self + 0x2860) = iVar6;
              }
LAB_0041c1c6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar6 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                  if ((int)lVar9 != -1) goto LAB_0041c246;
                }
                iVar10 = iVar6 + 1;
                lVar9 = (long)iVar6;
                *(int *)(self + 0x2860) = iVar10;
              }
LAB_0041c246:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar10 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                  if ((int)lVar9 != -1) goto LAB_0041c2c6;
                }
                iVar6 = iVar10 + 1;
                lVar9 = (long)iVar10;
                *(int *)(self + 0x2860) = iVar6;
              }
LAB_0041c2c6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar6 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                  if ((int)lVar9 != -1) goto LAB_0041c33e;
                }
                iVar10 = iVar6 + 1;
                lVar9 = (long)iVar6;
                *(int *)(self + 0x2860) = iVar10;
              }
LAB_0041c33e:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar10 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                  if ((int)lVar9 != -1) goto LAB_0041c3b6;
                }
                iVar6 = iVar10 + 1;
                lVar9 = (long)iVar10;
                *(int *)(self + 0x2860) = iVar6;
              }
LAB_0041c3b6:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar6 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar6) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar6;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar6);
                  iVar3 = iVar6;
                  if ((int)lVar9 != -1) goto LAB_0041c437;
                }
                iVar3 = iVar6 + 1;
                lVar9 = (long)iVar6;
                *(int *)(self + 0x2860) = iVar3;
              }
LAB_0041c437:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                  if ((int)lVar9 != -1) goto LAB_0041c4b7;
                }
                iVar2 = iVar3 + 1;
                lVar9 = (long)iVar3;
                *(int *)(self + 0x2860) = iVar2;
              }
LAB_0041c4b7:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar2 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                  if ((int)lVar9 != -1) goto LAB_0041c537;
                }
                iVar3 = iVar2 + 1;
                lVar9 = (long)iVar2;
                *(int *)(self + 0x2860) = iVar3;
              }
LAB_0041c537:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              if (iVar3 == 0) {
                *(int *)(self + 0x2860) = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                  if ((int)lVar9 != -1) goto LAB_0041c5b7;
                }
                iVar2 = iVar3 + 1;
                lVar9 = (long)iVar3;
                *(int *)(self + 0x2860) = iVar2;
              }
LAB_0041c5b7:
              *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
              *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
              *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
              *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
              self[lVar9 * 0x14 + 0x160] = 1;
              iVar3 = iVar2;
              if (iVar2 == 0) goto LAB_0041c650;
              iVar3 = -1;
              iVar4 = 0;
              if (0 < iVar2) {
                do {
                  iVar7 = iVar4;
                  if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                    iVar7 = iVar2;
                    iVar3 = iVar4;
                  }
                  iVar4 = iVar7 + 1;
                } while (iVar4 < iVar2);
                goto LAB_0041c624;
              }
              goto LAB_00427aa0;
            }
            iVar2 = *(int *)(self + 0x2860);
            *(int *)(self + 0x5398) = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                if ((int)lVar9 != -1) goto LAB_0041c6b6;
              }
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar2 + 1;
            }
LAB_0041c6b6:
            fVar11 = 6.0f;
            *(int *)(self + lVar9 * 0x14 + 0x150) = 0x16;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 3000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 1;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            fVar11 = (float)ofRandom(fVar11);
            iVar1 = (int)fVar11;
            *(int *)(self + 0x28e4) = iVar1;
            iVar2 = *(int *)(self + 0x2860);
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar3 = 1;
            }
            else {
              lVar9 = -1;
              iVar3 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar3;
                    iVar3 = iVar2;
                  }
                  iVar3 = iVar3 + 1;
                } while (iVar3 < iVar2);
                iVar3 = iVar2;
                if ((int)lVar9 != -1) goto LAB_0041c76f;
              }
              iVar3 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar3;
            }
LAB_0041c76f:
            *(int *)(self + lVar9 * 0x14 + 0x150) = (iVar1 + 4) % 6;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 0xc80;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            iVar2 = (iVar1 + 5) % 6;
            if (iVar3 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar4 = 1;
            }
            else {
              lVar9 = -1;
              iVar4 = 0;
              if (0 < iVar3) {
                do {
                  if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar4;
                    iVar4 = iVar3;
                  }
                  iVar4 = iVar4 + 1;
                } while (iVar4 < iVar3);
                iVar4 = iVar3;
                if ((int)lVar9 != -1) goto LAB_0041c80e;
              }
              iVar4 = iVar3 + 1;
              lVar9 = (long)iVar3;
              *(int *)(self + 0x2860) = iVar4;
            }
LAB_0041c80e:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            iVar3 = iVar1 % 6;
            if (iVar4 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar4) {
                do {
                  if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar4;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar4);
                iVar7 = iVar4;
                if ((int)lVar9 != -1) goto LAB_0041c8a6;
              }
              iVar7 = iVar4 + 1;
              lVar9 = (long)iVar4;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_0041c8a6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            iVar4 = (iVar1 + 1) % 6;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
                if ((int)lVar9 != -1) goto LAB_0041c946;
              }
              iVar8 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar8;
            }
LAB_0041c946:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar8 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
                if ((int)lVar9 != -1) goto LAB_0041c9be;
              }
              iVar7 = iVar8 + 1;
              lVar9 = (long)iVar8;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_0041c9be:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            iVar8 = (iVar1 + 2) % 6;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
                if ((int)lVar9 != -1) goto LAB_0041ca57;
              }
              iVar10 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar10;
            }
LAB_0041ca57:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            iVar1 = (iVar1 + 3) % 6;
            if (iVar10 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar10) {
                do {
                  if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar10;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar10);
                iVar7 = iVar10;
                if ((int)lVar9 != -1) goto LAB_0041caf7;
              }
              iVar7 = iVar10 + 1;
              lVar9 = (long)iVar10;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_0041caf7:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
                if ((int)lVar9 != -1) goto LAB_0041cb6f;
              }
              iVar10 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar10;
            }
LAB_0041cb6f:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar10 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar10) {
                do {
                  if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar10;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar10);
                iVar7 = iVar10;
                if ((int)lVar9 != -1) goto LAB_0041cbe7;
              }
              iVar7 = iVar10 + 1;
              lVar9 = (long)iVar10;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_0041cbe7:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
                if ((int)lVar9 != -1) goto LAB_0041cc67;
              }
              iVar10 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar10;
            }
LAB_0041cc67:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar10 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar10) {
                do {
                  if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar10;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar10);
                iVar7 = iVar10;
                if ((int)lVar9 != -1) goto LAB_0041cce7;
              }
              iVar7 = iVar10 + 1;
              lVar9 = (long)iVar10;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_0041cce7:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
                if ((int)lVar9 != -1) goto LAB_0041cd67;
              }
              iVar10 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar10;
            }
LAB_0041cd67:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar10 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar10) {
                do {
                  if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar10;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar10);
                iVar7 = iVar10;
                if ((int)lVar9 != -1) goto LAB_0041cddf;
              }
              iVar7 = iVar10 + 1;
              lVar9 = (long)iVar10;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_0041cddf:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
                if ((int)lVar9 != -1) goto LAB_0041ce57;
              }
              iVar10 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar10;
            }
LAB_0041ce57:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar10 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar10) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar10;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar10);
                iVar2 = iVar10;
                if ((int)lVar9 != -1) goto LAB_0041ced7;
              }
              iVar2 = iVar10 + 1;
              lVar9 = (long)iVar10;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_0041ced7:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar3 = 1;
            }
            else {
              lVar9 = -1;
              iVar3 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar3;
                    iVar3 = iVar2;
                  }
                  iVar3 = iVar3 + 1;
                } while (iVar3 < iVar2);
                iVar3 = iVar2;
                if ((int)lVar9 != -1) goto LAB_0041cf57;
              }
              iVar3 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar3;
            }
LAB_0041cf57:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar3 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar3) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar3;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar3);
                iVar7 = iVar3;
                if ((int)lVar9 != -1) goto LAB_0041cfd7;
              }
              iVar7 = iVar3 + 1;
              lVar9 = (long)iVar3;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_0041cfd7:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar7;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar7);
                iVar2 = iVar7;
                if ((int)lVar9 != -1) goto LAB_0041d057;
              }
              iVar2 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_0041d057:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            iVar3 = iVar2;
            if (iVar2 != 0) {
              iVar3 = -1;
              iVar4 = 0;
              if (iVar2 < 1) goto LAB_00427aa0;
              do {
                iVar7 = iVar4;
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  iVar7 = iVar2;
                  iVar3 = iVar4;
                }
                iVar4 = iVar7 + 1;
              } while (iVar4 < iVar2);
              goto LAB_0041c624;
            }
            goto LAB_0041c650;
          }
          fVar11 = (float)ofRandom(6.0f);
          iVar1 = (int)fVar11;
          *(int *)(self + 0x28e4) = iVar1;
          iVar2 = *(int *)(self + 0x2860);
          iVar3 = (iVar1 + 1) % 6;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar2;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar2);
              iVar4 = iVar2;
              if ((int)lVar9 != -1) goto LAB_0041d15e;
            }
            iVar4 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar4;
          }
LAB_0041d15e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar2 = (iVar1 + 2) % 6;
          if (iVar4 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar7 = 1;
          }
          else {
            lVar9 = -1;
            iVar7 = 0;
            if (0 < iVar4) {
              do {
                if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar7;
                  iVar7 = iVar4;
                }
                iVar7 = iVar7 + 1;
              } while (iVar7 < iVar4);
              iVar7 = iVar4;
              if ((int)lVar9 != -1) goto LAB_0041d1fe;
            }
            iVar7 = iVar4 + 1;
            lVar9 = (long)iVar4;
            *(int *)(self + 0x2860) = iVar7;
          }
LAB_0041d1fe:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar4 = (iVar1 + 4) % 6;
          if (iVar7 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar8 = 1;
          }
          else {
            lVar9 = -1;
            iVar8 = 0;
            if (0 < iVar7) {
              do {
                if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar8;
                  iVar8 = iVar7;
                }
                iVar8 = iVar8 + 1;
              } while (iVar8 < iVar7);
              iVar8 = iVar7;
              if ((int)lVar9 != -1) goto LAB_0041d29e;
            }
            iVar8 = iVar7 + 1;
            lVar9 = (long)iVar7;
            *(int *)(self + 0x2860) = iVar8;
          }
LAB_0041d29e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar7 = (iVar1 + 5) % 6;
          if (iVar8 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar8) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar8;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar8);
              iVar10 = iVar8;
              if ((int)lVar9 != -1) goto LAB_0041d33e;
            }
            iVar10 = iVar8 + 1;
            lVar9 = (long)iVar8;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_0041d33e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar8 = iVar1 % 6;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_0041d3d6;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_0041d3d6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar1 = (iVar1 + 3) % 6;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_0041d46e;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_0041d46e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_0041d4e6;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_0041d4e6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1324;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_0041d566;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_0041d566:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1324;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_0041d5e6;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_0041d5e6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_0041d666;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_0041d666:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_0041d6e6;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_0041d6e6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x157c;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_0041d75e;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_0041d75e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x157c;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_0041d7d6;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_0041d7d6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar6;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar6);
              iVar4 = iVar6;
              if ((int)lVar9 != -1) goto LAB_0041d857;
            }
            iVar4 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar4;
          }
LAB_0041d857:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar4 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar4;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar4);
              iVar3 = iVar4;
              if ((int)lVar9 != -1) goto LAB_0041d8d7;
            }
            iVar3 = iVar4 + 1;
            lVar9 = (long)iVar4;
            *(int *)(self + 0x2860) = iVar3;
          }
LAB_0041d8d7:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x17d4;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar3 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
              if ((int)lVar9 != -1) goto LAB_0041d957;
            }
            iVar4 = iVar3 + 1;
            lVar9 = (long)iVar3;
            *(int *)(self + 0x2860) = iVar4;
          }
LAB_0041d957:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x17d4;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar4 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar4) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar4;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar4);
              iVar2 = iVar4;
              if ((int)lVar9 != -1) goto LAB_0041d9d7;
            }
            iVar2 = iVar4 + 1;
            lVar9 = (long)iVar4;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_0041d9d7:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 300;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar3 = iVar2;
          if (iVar2 != 0) {
            iVar3 = -1;
            iVar4 = 0;
            if (0 < iVar2) {
              do {
                iVar7 = iVar4;
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  iVar7 = iVar2;
                  iVar3 = iVar4;
                }
                iVar4 = iVar7 + 1;
              } while (iVar4 < iVar2);
              goto LAB_0041da4c;
            }
            goto LAB_0042ae5e;
          }
LAB_0041daa0:
          *(int *)(self + 0x2860) = 1;
        }
        *(int *)(self + (long)iVar3 * 0x14 + 0x150) = iVar1;
        *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 0x1900;
        *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 300;
        *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
        self[(long)iVar3 * 0x14 + 0x160] = 1;
        *(int *)(self + 0x2868) = 0xb4;
        goto LAB_0041a550;
      }
      if (param_1 == 0x79) {
        fVar11 = (float)ofRandom(6.0f);
        iVar3 = (int)fVar11;
        *(int *)(self + 0x28e4) = iVar3;
        iVar2 = *(int *)(self + 0x2860);
        iVar1 = (iVar3 + 1) % 6;
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar2) {
            do {
              if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar2;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar2);
            iVar4 = iVar2;
            if ((int)lVar9 != -1) goto LAB_00421356;
          }
          iVar4 = iVar2 + 1;
          lVar9 = (long)iVar2;
          *(int *)(self + 0x2860) = iVar4;
        }
LAB_00421356:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar2 = (iVar3 + 2) % 6;
        if (iVar4 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
            if ((int)lVar9 != -1) goto LAB_004213f6;
          }
          iVar7 = iVar4 + 1;
          lVar9 = (long)iVar4;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_004213f6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar4 = (iVar3 + 4) % 6;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar8 = 1;
        }
        else {
          lVar9 = -1;
          iVar8 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar8;
                iVar8 = iVar7;
              }
              iVar8 = iVar8 + 1;
            } while (iVar8 < iVar7);
            iVar8 = iVar7;
            if ((int)lVar9 != -1) goto LAB_00421497;
          }
          iVar8 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar8;
        }
LAB_00421497:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar7 = (iVar3 + 5) % 6;
        if (iVar8 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar8) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar8;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar8);
            iVar10 = iVar8;
            if ((int)lVar9 != -1) goto LAB_00421537;
          }
          iVar10 = iVar8 + 1;
          lVar9 = (long)iVar8;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00421537:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar8 = iVar3 % 6;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_004215d6;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_004215d6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00421656;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00421656:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar3 = (iVar3 + 3) % 6;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_004216f6;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_004216f6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00421776;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00421776:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_004217f6;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_004217f6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00421876;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00421876:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_004218ee;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_004218ee:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00421966;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00421966:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_004219de;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_004219de:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00421a56;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00421a56:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_00421ad6;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_00421ad6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00421b4e;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00421b4e:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar10;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar10);
            iVar6 = iVar10;
            if ((int)lVar9 != -1) goto LAB_00421bc6;
          }
          iVar6 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_00421bc6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar6;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar6);
            iVar10 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00421c46;
          }
          iVar10 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00421c46:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar10;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar10);
            iVar2 = iVar10;
            if ((int)lVar9 != -1) goto LAB_00421cc7;
          }
          iVar2 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar2;
        }
LAB_00421cc7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar10 = 0;
          if (0 < iVar2) {
            do {
              if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar10;
                iVar10 = iVar2;
              }
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar2);
            iVar10 = iVar2;
            if ((int)lVar9 != -1) goto LAB_00421d47;
          }
          iVar10 = iVar2 + 1;
          lVar9 = (long)iVar2;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00421d47:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar10;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar10);
            iVar2 = iVar10;
            if ((int)lVar9 != -1) goto LAB_00421dc7;
          }
          iVar2 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar2;
        }
LAB_00421dc7:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar2) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar2;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar2);
            iVar7 = iVar2;
            if ((int)lVar9 != -1) goto LAB_00421e47;
          }
          iVar7 = iVar2 + 1;
          lVar9 = (long)iVar2;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_00421e47:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar7;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar7);
            iVar2 = iVar7;
            if ((int)lVar9 != -1) goto LAB_00421ebe;
          }
          iVar2 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar2;
        }
LAB_00421ebe:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar1 = iVar2;
        if (iVar2 != 0) {
          iVar1 = -1;
          iVar3 = 0;
          if (0 < iVar2) {
            do {
              iVar7 = iVar3;
              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                iVar7 = iVar2;
                iVar1 = iVar3;
              }
              iVar3 = iVar7 + 1;
            } while (iVar3 < iVar2);
            goto LAB_0041976c;
          }
          goto LAB_0042ae50;
        }
LAB_0041b640:
        *(int *)(self + 0x2860) = 1;
      }
      else {
        if (0x79 < param_1) {
          if (param_1 == 0x7b) {
            fVar11 = (float)ofRandom(6.0f);
            iVar1 = (int)fVar11;
            iVar2 = *(int *)(self + 0x2860);
            *(int *)(self + 0x28e4) = iVar1;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar3 = 1;
            }
            else {
              lVar9 = -1;
              iVar3 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar3;
                    iVar3 = iVar2;
                  }
                  iVar3 = iVar3 + 1;
                } while (iVar3 < iVar2);
                iVar3 = iVar2;
                if ((int)lVar9 != -1) goto LAB_0042593e;
              }
              iVar3 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar3;
            }
LAB_0042593e:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1 % 6;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 0x1518;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar3 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar3) {
                do {
                  if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar3;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar3);
                iVar2 = iVar3;
                if ((int)lVar9 != -1) goto LAB_004259d6;
              }
              iVar2 = iVar3 + 1;
              lVar9 = (long)iVar3;
              *(int *)(self + 0x2860) = iVar2;
            }
LAB_004259d6:
            *(int *)(self + lVar9 * 0x14 + 0x150) = (iVar1 + 5) % 6;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 0x1518;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            iVar3 = (iVar1 + 1) % 6;
            if (iVar2 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar4 = 1;
            }
            else {
              lVar9 = -1;
              iVar4 = 0;
              if (0 < iVar2) {
                do {
                  if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar4;
                    iVar4 = iVar2;
                  }
                  iVar4 = iVar4 + 1;
                } while (iVar4 < iVar2);
                iVar4 = iVar2;
                if ((int)lVar9 != -1) goto LAB_00425a76;
              }
              iVar4 = iVar2 + 1;
              lVar9 = (long)iVar2;
              *(int *)(self + 0x2860) = iVar4;
            }
LAB_00425a76:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            iVar2 = (iVar1 + 2) % 6;
            if (iVar4 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar4) {
                do {
                  if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar4;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar4);
                iVar7 = iVar4;
                if ((int)lVar9 != -1) goto LAB_00425b0e;
              }
              iVar7 = iVar4 + 1;
              lVar9 = (long)iVar4;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_00425b0e:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            iVar4 = (iVar1 + 3) % 6;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
                if ((int)lVar9 != -1) goto LAB_00425ba7;
              }
              iVar8 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar8;
            }
LAB_00425ba7:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar8 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
                if ((int)lVar9 != -1) goto LAB_00425c1f;
              }
              iVar7 = iVar8 + 1;
              lVar9 = (long)iVar8;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_00425c1f:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
                if ((int)lVar9 != -1) goto LAB_00425c97;
              }
              iVar8 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar8;
            }
LAB_00425c97:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            iVar1 = (iVar1 + 4) % 6;
            if (iVar8 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
                if ((int)lVar9 != -1) goto LAB_00425d30;
              }
              iVar7 = iVar8 + 1;
              lVar9 = (long)iVar8;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_00425d30:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
                if ((int)lVar9 != -1) goto LAB_00425da8;
              }
              iVar8 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar8;
            }
LAB_00425da8:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar8 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
                if ((int)lVar9 != -1) goto LAB_00425e28;
              }
              iVar7 = iVar8 + 1;
              lVar9 = (long)iVar8;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_00425e28:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
                if ((int)lVar9 != -1) goto LAB_00425ea8;
              }
              iVar8 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar8;
            }
LAB_00425ea8:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar8 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
                if ((int)lVar9 != -1) goto LAB_00425f28;
              }
              iVar7 = iVar8 + 1;
              lVar9 = (long)iVar8;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_00425f28:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1db0;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
                if ((int)lVar9 != -1) goto LAB_00425fa8;
              }
              iVar8 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar8;
            }
LAB_00425fa8:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1db0;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar8 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
                if ((int)lVar9 != -1) goto LAB_00426028;
              }
              iVar7 = iVar8 + 1;
              lVar9 = (long)iVar8;
              *(int *)(self + 0x2860) = iVar7;
            }
LAB_00426028:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1db0;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar7 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar7) {
                do {
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar7;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar7);
                iVar1 = iVar7;
                if ((int)lVar9 != -1) goto LAB_004260a7;
              }
              iVar1 = iVar7 + 1;
              lVar9 = (long)iVar7;
              *(int *)(self + 0x2860) = iVar1;
            }
LAB_004260a7:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x2260;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 600;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar1 == 0) {
              *(int *)(self + 0x2860) = 1;
              lVar9 = 0;
              iVar3 = 1;
            }
            else {
              lVar9 = -1;
              iVar3 = 0;
              if (0 < iVar1) {
                do {
                  if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                    lVar9 = (long)iVar3;
                    iVar3 = iVar1;
                  }
                  iVar3 = iVar3 + 1;
                } while (iVar3 < iVar1);
                iVar3 = iVar1;
                if ((int)lVar9 != -1) goto LAB_00426127;
              }
              iVar3 = iVar1 + 1;
              lVar9 = (long)iVar1;
              *(int *)(self + 0x2860) = iVar3;
            }
LAB_00426127:
            *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
            *(int *)(self + lVar9 * 0x14 + 0x154) = 0x2260;
            *(int *)(self + lVar9 * 0x14 + 0x158) = 400;
            *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
            self[lVar9 * 0x14 + 0x160] = 1;
            if (iVar3 == 0) {
              *(int *)(self + 0x2860) = 1;
              iVar2 = iVar3;
            }
            else {
              iVar2 = -1;
              iVar1 = 0;
              if (0 < iVar3) {
                do {
                  iVar7 = iVar1;
                  if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                    iVar7 = iVar3;
                    iVar2 = iVar1;
                  }
                  iVar1 = iVar7 + 1;
                } while (iVar1 < iVar3);
                if (iVar2 != -1) goto LAB_004261a8;
              }
              *(int *)(self + 0x2860) = iVar3 + 1;
              iVar2 = iVar3;
            }
LAB_004261a8:
            *(int *)(self + (long)iVar2 * 0x14 + 0x150) = iVar4;
            *(int *)(self + (long)iVar2 * 0x14 + 0x154) = 0x2260;
            *(int *)(self + (long)iVar2 * 0x14 + 0x158) = 200;
            *(int *)(self + (long)iVar2 * 0x14 + 0x15c) = 0;
            self[(long)iVar2 * 0x14 + 0x160] = 1;
            *(int *)(self + 0x2868) = 0x15e;
            goto LAB_0041a550;
          }
          if (param_1 != 0x7d) goto LAB_0041a550;
          fVar11 = (float)ofRandom(6.0f);
          iVar1 = (int)fVar11;
          *(int *)(self + 0x28e4) = iVar1;
          iVar2 = *(int *)(self + 0x2860);
          iVar3 = (iVar1 + 1) % 6;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar2) {
              do {
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar2;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar2);
              iVar4 = iVar2;
              if ((int)lVar9 != -1) goto LAB_00424cae;
            }
            iVar4 = iVar2 + 1;
            lVar9 = (long)iVar2;
            *(int *)(self + 0x2860) = iVar4;
          }
LAB_00424cae:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar2 = (iVar1 + 2) % 6;
          if (iVar4 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar7 = 1;
          }
          else {
            lVar9 = -1;
            iVar7 = 0;
            if (0 < iVar4) {
              do {
                if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar7;
                  iVar7 = iVar4;
                }
                iVar7 = iVar7 + 1;
              } while (iVar7 < iVar4);
              iVar7 = iVar4;
              if ((int)lVar9 != -1) goto LAB_00424d46;
            }
            iVar7 = iVar4 + 1;
            lVar9 = (long)iVar4;
            *(int *)(self + 0x2860) = iVar7;
          }
LAB_00424d46:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar4 = (iVar1 + 4) % 6;
          if (iVar7 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar8 = 1;
          }
          else {
            lVar9 = -1;
            iVar8 = 0;
            if (0 < iVar7) {
              do {
                if (self[(long)iVar8 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar8;
                  iVar8 = iVar7;
                }
                iVar8 = iVar8 + 1;
              } while (iVar8 < iVar7);
              iVar8 = iVar7;
              if ((int)lVar9 != -1) goto LAB_00424de6;
            }
            iVar8 = iVar7 + 1;
            lVar9 = (long)iVar7;
            *(int *)(self + 0x2860) = iVar8;
          }
LAB_00424de6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar7 = (iVar1 + 5) % 6;
          if (iVar8 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar8) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar8;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar8);
              iVar10 = iVar8;
              if ((int)lVar9 != -1) goto LAB_00424e87;
            }
            iVar10 = iVar8 + 1;
            lVar9 = (long)iVar8;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_00424e87:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar8 = iVar1 % 6;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_00424f26;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_00424f26:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_00424fa6;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_00424fa6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          iVar1 = (iVar1 + 3) % 6;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_00425046;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_00425046:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_004250c6;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_004250c6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_00425146;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_00425146:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_004251c6;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_004251c6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_0042523e;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_0042523e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_004252b6;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_004252b6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_0042532e;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_0042532e:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_004253a6;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_004253a6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_00425426;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_00425426:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
              if ((int)lVar9 != -1) goto LAB_004254a6;
            }
            iVar10 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_004254a6:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
              if ((int)lVar9 != -1) goto LAB_00425526;
            }
            iVar6 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar6;
          }
LAB_00425526:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar6 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar6) {
              do {
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar6;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar6);
              iVar3 = iVar6;
              if ((int)lVar9 != -1) goto LAB_004255a7;
            }
            iVar3 = iVar6 + 1;
            lVar9 = (long)iVar6;
            *(int *)(self + 0x2860) = iVar3;
          }
LAB_004255a7:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar3 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar3) {
              do {
                if (self[(long)iVar10 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar3;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar3);
              iVar10 = iVar3;
              if ((int)lVar9 != -1) goto LAB_0042561f;
            }
            iVar10 = iVar3 + 1;
            lVar9 = (long)iVar3;
            *(int *)(self + 0x2860) = iVar10;
          }
LAB_0042561f:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar10 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar10) {
              do {
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar10;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar10);
              iVar3 = iVar10;
              if ((int)lVar9 != -1) goto LAB_00425697;
            }
            iVar3 = iVar10 + 1;
            lVar9 = (long)iVar10;
            *(int *)(self + 0x2860) = iVar3;
          }
LAB_00425697:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar7;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar3 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
              if ((int)lVar9 != -1) goto LAB_0042570f;
            }
            iVar4 = iVar3 + 1;
            lVar9 = (long)iVar3;
            *(int *)(self + 0x2860) = iVar4;
          }
LAB_0042570f:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar4 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar4;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar4);
              iVar3 = iVar4;
              if ((int)lVar9 != -1) goto LAB_00425787;
            }
            iVar3 = iVar4 + 1;
            lVar9 = (long)iVar4;
            *(int *)(self + 0x2860) = iVar3;
          }
LAB_00425787:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar3 == 0) {
            *(int *)(self + 0x2860) = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar3) {
              do {
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar3;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar3);
              iVar2 = iVar3;
              if ((int)lVar9 != -1) goto LAB_004257fe;
            }
            iVar2 = iVar3 + 1;
            lVar9 = (long)iVar3;
            *(int *)(self + 0x2860) = iVar2;
          }
LAB_004257fe:
          *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
          *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
          *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
          *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
          self[lVar9 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            iVar1 = iVar2;
          }
          else {
            iVar1 = -1;
            iVar3 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar3;
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  iVar4 = iVar2;
                  iVar1 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar2);
              if (iVar1 != -1) goto LAB_00425878;
            }
            *(int *)(self + 0x2860) = iVar2 + 1;
            iVar1 = iVar2;
          }
LAB_00425878:
          *(int *)(self + (long)iVar1 * 0x14 + 0x150) = iVar7;
          *(int *)(self + (long)iVar1 * 0x14 + 0x154) = 7000;
          *(int *)(self + (long)iVar1 * 0x14 + 0x158) = 200;
          *(int *)(self + (long)iVar1 * 0x14 + 0x15c) = 0;
          self[(long)iVar1 * 0x14 + 0x160] = 1;
          *(int *)(self + 0x2868) = 0xdc;
          goto LAB_0041a550;
        }
        if (param_1 != 0x78) goto LAB_0041a550;
        fVar11 = (float)ofRandom(6.0f);
        iVar1 = (int)fVar11;
        *(int *)(self + 0x28e4) = iVar1;
        iVar2 = *(int *)(self + 0x2860);
        iVar3 = (iVar1 + 1) % 6;
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar2) {
            do {
              if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar2;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar2);
            iVar4 = iVar2;
            if ((int)lVar9 != -1) goto LAB_00418bb6;
          }
          iVar4 = iVar2 + 1;
          lVar9 = (long)iVar2;
          *(int *)(self + 0x2860) = iVar4;
        }
LAB_00418bb6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar2 = (iVar1 + 2) % 6;
        if (iVar4 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
            if ((int)lVar9 != -1) goto LAB_00418c4e;
          }
          iVar7 = iVar4 + 1;
          lVar9 = (long)iVar4;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_00418c4e:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar8 = (iVar1 + 4) % 6;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar4 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar7;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar7);
            iVar10 = iVar7;
            if ((int)lVar9 != -1) goto LAB_00418cee;
          }
          iVar10 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar10;
        }
LAB_00418cee:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar4 = (iVar1 + 5) % 6;
        if (iVar10 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar10) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar10;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar10);
            iVar7 = iVar10;
            if ((int)lVar9 != -1) goto LAB_00418d87;
          }
          iVar7 = iVar10 + 1;
          lVar9 = (long)iVar10;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_00418d87:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar10 = iVar1 % 6;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
            if ((int)lVar9 != -1) goto LAB_00418e26;
          }
          iVar6 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_00418e26:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar10;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00418ea6;
          }
          iVar7 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_00418ea6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar1 = (iVar1 + 3) % 6;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
            if ((int)lVar9 != -1) goto LAB_00418f46;
          }
          iVar6 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_00418f46:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00418fc6;
          }
          iVar7 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_00418fc6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x11f8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
            if ((int)lVar9 != -1) goto LAB_00419046;
          }
          iVar6 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_00419046:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar10;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
            if ((int)lVar9 != -1) goto LAB_004190c6;
          }
          iVar7 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_004190c6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
            if ((int)lVar9 != -1) goto LAB_0041913e;
          }
          iVar6 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_0041913e:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
            if ((int)lVar9 != -1) goto LAB_004191b6;
          }
          iVar7 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_004191b6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1450;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
            if ((int)lVar9 != -1) goto LAB_0041922e;
          }
          iVar6 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_0041922e:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
            if ((int)lVar9 != -1) goto LAB_004192a6;
          }
          iVar7 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_004192a6:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
            if ((int)lVar9 != -1) goto LAB_0041931e;
          }
          iVar6 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_0041931e:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00419396;
          }
          iVar7 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_00419396:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar4;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x16a8;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar6 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
            if ((int)lVar9 != -1) goto LAB_0041940e;
          }
          iVar6 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar6;
        }
LAB_0041940e:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar10;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar6 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
            if ((int)lVar9 != -1) goto LAB_00419486;
          }
          iVar7 = iVar6 + 1;
          lVar9 = (long)iVar6;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_00419486:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar3;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar3 = 1;
        }
        else {
          lVar9 = -1;
          iVar3 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar3;
                iVar3 = iVar7;
              }
              iVar3 = iVar3 + 1;
            } while (iVar3 < iVar7);
            iVar3 = iVar7;
            if ((int)lVar9 != -1) goto LAB_00419507;
          }
          iVar3 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar3;
        }
LAB_00419507:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar3 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar3) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar3;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar3);
            iVar7 = iVar3;
            if ((int)lVar9 != -1) goto LAB_00419587;
          }
          iVar7 = iVar3 + 1;
          lVar9 = (long)iVar3;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_00419587:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar8;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 0x1900;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar3 = 1;
        }
        else {
          lVar9 = -1;
          iVar3 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar3;
                iVar3 = iVar7;
              }
              iVar3 = iVar3 + 1;
            } while (iVar3 < iVar7);
            iVar3 = iVar7;
            if ((int)lVar9 != -1) goto LAB_00419607;
          }
          iVar3 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar3;
        }
LAB_00419607:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar10;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar3 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar3) {
            do {
              if (self[(long)iVar7 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar3;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar3);
            iVar7 = iVar3;
            if ((int)lVar9 != -1) goto LAB_00419687;
          }
          iVar7 = iVar3 + 1;
          lVar9 = (long)iVar3;
          *(int *)(self + 0x2860) = iVar7;
        }
LAB_00419687:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar2;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        if (iVar7 == 0) {
          *(int *)(self + 0x2860) = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar7) {
            do {
              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar7;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar7);
            iVar2 = iVar7;
            if ((int)lVar9 != -1) goto LAB_004196fe;
          }
          iVar2 = iVar7 + 1;
          lVar9 = (long)iVar7;
          *(int *)(self + 0x2860) = iVar2;
        }
LAB_004196fe:
        *(int *)(self + lVar9 * 0x14 + 0x150) = iVar1;
        *(int *)(self + lVar9 * 0x14 + 0x154) = 7000;
        *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
        *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
        self[lVar9 * 0x14 + 0x160] = 1;
        iVar1 = iVar2;
        if (iVar2 == 0) goto LAB_0041b640;
        iVar1 = -1;
        iVar3 = 0;
        if (iVar2 < 1) {
LAB_0042ae50:
          iVar1 = iVar2;
          *(int *)(self + 0x2860) = iVar1 + 1;
        }
        else {
          do {
            iVar7 = iVar3;
            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
              iVar7 = iVar2;
              iVar1 = iVar3;
            }
            iVar3 = iVar7 + 1;
          } while (iVar3 < iVar2);
LAB_0041976c:
          if (iVar1 == -1) goto LAB_0042ae50;
        }
      }
      pgVar5 = self + (long)iVar1 * 0x14;
      *(int *)(pgVar5 + 0x150) = iVar4;
    }
    *(int *)(pgVar5 + 0x154) = 7000;
    *(int *)(pgVar5 + 0x158) = 200;
    *(int *)(pgVar5 + 0x15c) = 0;
    pgVar5[0x160] = 1;
    *(int *)(self + 0x2868) = 200;
    goto LAB_0041a550;
  }
  fVar11 = (float)ofRandom(11.0f);
  iVar1 = (int)fVar11;
  iVar2 = *(int *)(self + 0x2860);
  *(int *)(self + 0x28e4) = iVar1;
  if (iVar1 < 4) {
    if (iVar2 == 0) {
      *(int *)(self + 0x2860) = 1;
      lVar9 = 0;
      iVar3 = 1;
    }
    else {
      lVar9 = -1;
      iVar1 = 0;
      if (0 < iVar2) {
        do {
          if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
            lVar9 = (long)iVar1;
            iVar1 = iVar2;
          }
          iVar1 = iVar1 + 1;
        } while (iVar1 < iVar2);
        iVar3 = iVar2;
        if ((int)lVar9 != -1) goto LAB_0041ecde;
      }
      iVar3 = iVar2 + 1;
      lVar9 = (long)iVar2;
      *(int *)(self + 0x2860) = iVar3;
    }
LAB_0041ecde:
    *(int *)(self + lVar9 * 0x14 + 0x150) = 0;
    *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
    *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
    *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
    self[lVar9 * 0x14 + 0x160] = 1;
    if (iVar3 == 0) {
      *(int *)(self + 0x2860) = 1;
      lVar9 = 0;
      iVar1 = 1;
    }
    else {
      lVar9 = -1;
      iVar2 = 0;
      if (0 < iVar3) {
        do {
          if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
            lVar9 = (long)iVar2;
            iVar2 = iVar3;
          }
          iVar2 = iVar2 + 1;
        } while (iVar2 < iVar3);
        iVar1 = iVar3;
        if ((int)lVar9 != -1) goto LAB_0041ed56;
      }
      iVar1 = iVar3 + 1;
      lVar9 = (long)iVar3;
      *(int *)(self + 0x2860) = iVar1;
    }
LAB_0041ed56:
    *(int *)(self + lVar9 * 0x14 + 0x150) = 2;
    *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
    *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
    *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
    self[lVar9 * 0x14 + 0x160] = 1;
    iVar2 = iVar1;
    if (iVar1 == 0) {
LAB_0042b799:
      *(int *)(self + 0x2860) = 1;
    }
    else {
      iVar2 = -1;
      iVar3 = 0;
      if (0 < iVar1) {
        do {
          iVar4 = iVar3;
          if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
            iVar4 = iVar1;
            iVar2 = iVar3;
          }
          iVar3 = iVar4 + 1;
        } while (iVar3 < iVar1);
LAB_0041edcc:
        if (iVar2 != -1) goto LAB_0041edd7;
      }
LAB_0042d8d9:
      iVar2 = iVar1;
      *(int *)(self + 0x2860) = iVar2 + 1;
    }
LAB_0041edd7:
    pgVar5 = self + (long)iVar2 * 0x14;
    *(int *)(pgVar5 + 0x150) = 4;
  }
  else {
    if (iVar1 < 7) {
      if (iVar2 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar1 = 1;
      }
      else {
        lVar9 = -1;
        iVar1 = 0;
        if (0 < iVar2) {
          do {
            if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar1;
              iVar1 = iVar2;
            }
            iVar1 = iVar1 + 1;
          } while (iVar1 < iVar2);
          iVar1 = iVar2;
          if ((int)lVar9 != -1) goto LAB_0042a89e;
        }
        iVar1 = iVar2 + 1;
        lVar9 = (long)iVar2;
        *(int *)(self + 0x2860) = iVar1;
      }
LAB_0042a89e:
      *(int *)(self + lVar9 * 0x14 + 0x150) = 1;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      if (iVar1 == 0) {
        *(int *)(self + 0x2860) = 1;
        lVar9 = 0;
        iVar2 = 1;
      }
      else {
        lVar9 = -1;
        iVar2 = 0;
        if (0 < iVar1) {
          do {
            if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
              lVar9 = (long)iVar2;
              iVar2 = iVar1;
            }
            iVar2 = iVar2 + 1;
          } while (iVar2 < iVar1);
          iVar2 = iVar1;
          if ((int)lVar9 != -1) goto LAB_0042a916;
        }
        iVar2 = iVar1 + 1;
        lVar9 = (long)iVar1;
        *(int *)(self + 0x2860) = iVar2;
      }
LAB_0042a916:
      *(int *)(self + lVar9 * 0x14 + 0x150) = 3;
      *(int *)(self + lVar9 * 0x14 + 0x154) = 4000;
      *(int *)(self + lVar9 * 0x14 + 0x158) = 200;
      *(int *)(self + lVar9 * 0x14 + 0x15c) = 0;
      self[lVar9 * 0x14 + 0x160] = 1;
      iVar1 = iVar2;
      if (iVar2 == 0) goto LAB_0042ae6c;
      iVar1 = -1;
      iVar3 = 0;
      if (iVar2 < 1) {
LAB_0042d8cb:
        iVar1 = iVar2;
        *(int *)(self + 0x2860) = iVar1 + 1;
      }
      else {
        do {
          iVar4 = iVar3;
          if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
            iVar4 = iVar2;
            iVar1 = iVar3;
          }
          iVar3 = iVar4 + 1;
        } while (iVar3 < iVar2);
LAB_0042a98c:
        if (iVar1 == -1) goto LAB_0042d8cb;
      }
    }
    else {
      if (iVar1 == 7) {
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
            if (iVar3 != -1) goto LAB_0042f954;
          }
          *(int *)(self + 0x2860) = iVar2 + 1;
          iVar1 = iVar2 + 1;
          iVar3 = iVar2;
        }
LAB_0042f954:
        *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 0;
        *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
        *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
        *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
        self[(long)iVar3 * 0x14 + 0x160] = 1;
        if (iVar1 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar2 = 1;
          iVar3 = iVar1;
        }
        else {
          iVar3 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar2;
              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                iVar4 = iVar1;
                iVar3 = iVar2;
              }
              iVar2 = iVar4 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
            if (iVar3 != -1) goto LAB_0042f9d0;
          }
          *(int *)(self + 0x2860) = iVar1 + 1;
          iVar2 = iVar1 + 1;
          iVar3 = iVar1;
        }
LAB_0042f9d0:
        *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 1;
        *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
        *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
        *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
        self[(long)iVar3 * 0x14 + 0x160] = 1;
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
            if (iVar3 != -1) goto LAB_0042fa4c;
          }
          *(int *)(self + 0x2860) = iVar2 + 1;
          iVar1 = iVar2 + 1;
          iVar3 = iVar2;
        }
LAB_0042fa4c:
        *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 2;
        *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
        *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
        *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
        self[(long)iVar3 * 0x14 + 0x160] = 1;
        iVar2 = iVar1;
        if (iVar1 != 0) {
          iVar2 = -1;
          iVar3 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar3;
              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                iVar4 = iVar1;
                iVar2 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar1);
            goto LAB_0041edcc;
          }
          goto LAB_0042d8d9;
        }
        goto LAB_0042b799;
      }
      if (iVar1 == 8) {
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
            if (iVar3 != -1) goto LAB_0042fdb3;
          }
          *(int *)(self + 0x2860) = iVar2 + 1;
          iVar1 = iVar2 + 1;
          iVar3 = iVar2;
        }
LAB_0042fdb3:
        *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 1;
        *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
        *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
        *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
        self[(long)iVar3 * 0x14 + 0x160] = 1;
        if (iVar1 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar3 = 1;
          iVar2 = iVar1;
        }
        else {
          iVar2 = -1;
          iVar3 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar3;
              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                iVar4 = iVar1;
                iVar2 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar1);
            iVar3 = iVar1;
            if (iVar2 != -1) goto LAB_0042fe2f;
          }
          *(int *)(self + 0x2860) = iVar1 + 1;
          iVar3 = iVar1 + 1;
          iVar2 = iVar1;
        }
LAB_0042fe2f:
        *(int *)(self + (long)iVar2 * 0x14 + 0x150) = 3;
        *(int *)(self + (long)iVar2 * 0x14 + 0x154) = 4000;
        *(int *)(self + (long)iVar2 * 0x14 + 0x158) = 200;
        *(int *)(self + (long)iVar2 * 0x14 + 0x15c) = 0;
        self[(long)iVar2 * 0x14 + 0x160] = 1;
        if (iVar3 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar2 = 1;
          iVar1 = iVar3;
        }
        else {
          iVar1 = -1;
          iVar2 = 0;
          if (0 < iVar3) {
            do {
              iVar4 = iVar2;
              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                iVar4 = iVar3;
                iVar1 = iVar2;
              }
              iVar2 = iVar4 + 1;
            } while (iVar2 < iVar3);
            iVar2 = iVar3;
            if (iVar1 != -1) goto LAB_0042feab;
          }
          *(int *)(self + 0x2860) = iVar3 + 1;
          iVar2 = iVar3 + 1;
          iVar1 = iVar3;
        }
LAB_0042feab:
        *(int *)(self + (long)iVar1 * 0x14 + 0x150) = 4;
        *(int *)(self + (long)iVar1 * 0x14 + 0x154) = 4000;
        *(int *)(self + (long)iVar1 * 0x14 + 0x158) = 200;
        *(int *)(self + (long)iVar1 * 0x14 + 0x15c) = 0;
        self[(long)iVar1 * 0x14 + 0x160] = 1;
        iVar1 = iVar2;
        if (iVar2 != 0) {
          iVar1 = -1;
          iVar3 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar3;
              if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                iVar4 = iVar2;
                iVar1 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar2);
            goto LAB_0042a98c;
          }
          goto LAB_0042d8cb;
        }
      }
      else {
        if (iVar1 == 9) {
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            iVar1 = 1;
            iVar3 = iVar2;
          }
          else {
            iVar3 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar1;
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  iVar4 = iVar2;
                  iVar3 = iVar1;
                }
                iVar1 = iVar4 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if (iVar3 != -1) goto LAB_004305cd;
            }
            *(int *)(self + 0x2860) = iVar2 + 1;
            iVar1 = iVar2 + 1;
            iVar3 = iVar2;
          }
LAB_004305cd:
          *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 1;
          *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
          *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
          *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
          self[(long)iVar3 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            iVar2 = 1;
            iVar3 = iVar1;
          }
          else {
            iVar3 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                iVar4 = iVar2;
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  iVar4 = iVar1;
                  iVar3 = iVar2;
                }
                iVar2 = iVar4 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if (iVar3 != -1) goto LAB_00430648;
            }
            *(int *)(self + 0x2860) = iVar1 + 1;
            iVar2 = iVar1 + 1;
            iVar3 = iVar1;
          }
LAB_00430648:
          *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 2;
          *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
          *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
          *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
          self[(long)iVar3 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            iVar1 = 1;
            iVar3 = iVar2;
          }
          else {
            iVar3 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar1;
                if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                  iVar4 = iVar2;
                  iVar3 = iVar1;
                }
                iVar1 = iVar4 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
              if (iVar3 != -1) goto LAB_004306c3;
            }
            *(int *)(self + 0x2860) = iVar2 + 1;
            iVar1 = iVar2 + 1;
            iVar3 = iVar2;
          }
LAB_004306c3:
          *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 3;
          *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
          *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
          *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
          self[(long)iVar3 * 0x14 + 0x160] = 1;
          if (iVar1 == 0) {
            *(int *)(self + 0x2860) = 1;
            iVar2 = 1;
            iVar3 = iVar1;
          }
          else {
            iVar3 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                iVar4 = iVar2;
                if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                  iVar4 = iVar1;
                  iVar3 = iVar2;
                }
                iVar2 = iVar4 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
              if (iVar3 != -1) goto LAB_0043073e;
            }
            *(int *)(self + 0x2860) = iVar1 + 1;
            iVar2 = iVar1 + 1;
            iVar3 = iVar1;
          }
LAB_0043073e:
          *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 4;
          *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
          *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
          *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
          self[(long)iVar3 * 0x14 + 0x160] = 1;
          if (iVar2 == 0) {
            *(int *)(self + 0x2860) = 1;
            iVar1 = iVar2;
          }
          else {
            iVar1 = -1;
            iVar3 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar3;
                if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
                  iVar4 = iVar2;
                  iVar1 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar2);
              if (iVar1 != -1) goto LAB_004307b9;
            }
            *(int *)(self + 0x2860) = iVar2 + 1;
            iVar1 = iVar2;
          }
LAB_004307b9:
          pgVar5 = self + (long)iVar1 * 0x14;
          *(int *)(pgVar5 + 0x150) = 5;
          goto LAB_0041b389;
        }
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
            if (iVar3 != -1) goto LAB_0042b827;
          }
          *(int *)(self + 0x2860) = iVar2 + 1;
          iVar1 = iVar2 + 1;
          iVar3 = iVar2;
        }
LAB_0042b827:
        *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 0;
        *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
        *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
        *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
        self[(long)iVar3 * 0x14 + 0x160] = 1;
        if (iVar1 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar2 = 1;
          iVar3 = iVar1;
        }
        else {
          iVar3 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar2;
              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                iVar4 = iVar1;
                iVar3 = iVar2;
              }
              iVar2 = iVar4 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
            if (iVar3 != -1) goto LAB_0042b8a7;
          }
          *(int *)(self + 0x2860) = iVar1 + 1;
          iVar2 = iVar1 + 1;
          iVar3 = iVar1;
        }
LAB_0042b8a7:
        *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 1;
        *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
        *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
        *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
        self[(long)iVar3 * 0x14 + 0x160] = 1;
        if (iVar2 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (self[(long)iVar1 * 0x14 + 0x160] == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
            if (iVar3 != -1) goto LAB_0042b927;
          }
          *(int *)(self + 0x2860) = iVar2 + 1;
          iVar1 = iVar2 + 1;
          iVar3 = iVar2;
        }
LAB_0042b927:
        *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 2;
        *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
        *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
        *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
        self[(long)iVar3 * 0x14 + 0x160] = 1;
        if (iVar1 == 0) {
          *(int *)(self + 0x2860) = 1;
          iVar2 = 1;
          iVar3 = iVar1;
        }
        else {
          iVar3 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar2;
              if (self[(long)iVar2 * 0x14 + 0x160] == 0) {
                iVar4 = iVar1;
                iVar3 = iVar2;
              }
              iVar2 = iVar4 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
            if (iVar3 != -1) goto LAB_0042b9a7;
          }
          *(int *)(self + 0x2860) = iVar1 + 1;
          iVar2 = iVar1 + 1;
          iVar3 = iVar1;
        }
LAB_0042b9a7:
        *(int *)(self + (long)iVar3 * 0x14 + 0x150) = 4;
        *(int *)(self + (long)iVar3 * 0x14 + 0x154) = 4000;
        *(int *)(self + (long)iVar3 * 0x14 + 0x158) = 200;
        *(int *)(self + (long)iVar3 * 0x14 + 0x15c) = 0;
        self[(long)iVar3 * 0x14 + 0x160] = 1;
        iVar1 = iVar2;
        if (iVar2 != 0) {
          iVar1 = -1;
          iVar3 = 0;
          if (iVar2 < 1) goto LAB_0042d8cb;
          do {
            iVar4 = iVar3;
            if (self[(long)iVar3 * 0x14 + 0x160] == 0) {
              iVar4 = iVar2;
              iVar1 = iVar3;
            }
            iVar3 = iVar4 + 1;
          } while (iVar3 < iVar2);
          goto LAB_0042a98c;
        }
      }
LAB_0042ae6c:
      *(int *)(self + 0x2860) = 1;
    }
    pgVar5 = self + (long)iVar1 * 0x14;
    *(int *)(pgVar5 + 0x150) = 5;
  }
LAB_0041b389:
  *(int *)(pgVar5 + 0x154) = 4000;
  *(int *)(pgVar5 + 0x158) = 200;
  *(int *)(pgVar5 + 0x15c) = 0;
  pgVar5[0x160] = 1;
  *(int *)(self + 0x2868) = 0x3c;
LAB_0041a550:
  *(int *)(self + 0x2868) = (*(int *)(self + 0x2868) * 0x14) / *(int *)(self + 0x2878);
  return;
}

