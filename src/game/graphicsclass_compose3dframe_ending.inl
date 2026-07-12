#ifndef DAT_007880c8
#define DAT_007880c8 (360.0)
#endif
#ifndef DAT_00788148
#define DAT_00788148 (20000.0)
#endif


static void graphicsclass_compose3dframe_ending_impl(char *self, char *param_1, char *param_2)

{
  int iVar1;
  int iVar2;
  long lVar3;
  long lVar4;
  int iVar5;
  char *pgVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  double dVar12;
  double dVar13;
  
  dVar12 = DAT_007880c8;
  iVar11 = *(int *)(param_1 + 0xfc);
  *(int *)(param_1 + 0x53c4) = 0;
  iVar9 = (int)(dVar12 / ((double)iVar11 - *(double *)(param_1 + 0x138)));
  *(int *)(param_1 + 0x144) = iVar9;
  if (*(int *)(param_1 + 0x53b0) == 1) {
    iVar5 = *(int *)(param_1 + 0xec);
    iVar10 = (((*(int *)(param_1 + 0x55b8) / 0x2ee) * 0x2ee) / 0x2ee) % 2;
    *(int *)(param_1 + 0x114) = iVar10;
    if (iVar10 == 1) {
      *(int *)(param_1 + 0x124) = (iVar9 + iVar5) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = iVar5;
    }
    if (0 < iVar11) {
      iVar5 = 0;
      while( true ) {
        iVar11 = *(int *)(param_1 + 0x124);
        *(int *)(param_1 + 0x120) = iVar11;
        lVar3 = *(long *)param_2;
        lVar4 = *(long *)(param_2 + 0x18);
        *(int *)(param_1 + 0x124) = (iVar9 + iVar11) % 0x168;
        reinterpret_cast<gameclass *>(param_1)->setpoint(iVar5,
                            *(double *)(lVar3 + (long)iVar11 * 8) *
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                            *(double *)(lVar4 + (long)iVar11 * 8),0.0,1);
        iVar11 = *(int *)(param_1 + 0xfc);
        if (iVar11 <= iVar5 + 1) break;
        iVar9 = *(int *)(param_1 + 0x144);
        iVar5 = iVar5 + 1;
      }
      iVar10 = *(int *)(param_1 + 0x114);
      iVar5 = *(int *)(param_1 + 0xec);
    }
    if (iVar10 == 1) {
      *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar5) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = iVar5;
    }
    dVar12 = DAT_00788148;
    if (0 < iVar11) {
      iVar9 = 6;
      do {
        iVar11 = *(int *)(param_1 + 0x124);
        *(int *)(param_1 + 0x120) = iVar11;
        dVar13 = *(double *)(*(long *)(param_2 + 0x18) + (long)iVar11 * 8);
        lVar3 = *(long *)param_2;
        *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar11) % 0x168;
        iVar5 = iVar9 + 1;
        reinterpret_cast<gameclass *>(param_1)->setpoint(iVar9,*(double *)(lVar3 + (long)iVar11 * 8) * dVar12,
                            dVar13 * dVar12,0.0,1);
        iVar11 = *(int *)(param_1 + 0xfc);
        iVar9 = iVar5;
      } while (iVar5 <= iVar11 + 5);
      iVar10 = *(int *)(param_1 + 0x114);
      iVar5 = *(int *)(param_1 + 0xec);
    }
    if (iVar10 == 1) {
      *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar5) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = iVar5;
    }
    if (0 < iVar11) {
      iVar9 = 0xc;
      do {
        iVar11 = *(int *)(param_1 + 0x124);
        *(int *)(param_1 + 0x120) = iVar11;
        dVar12 = (double)((*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) -
                         *(int *)(param_1 + 0x100));
        lVar3 = *(long *)param_2;
        lVar4 = *(long *)(param_2 + 0x18);
        *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar11) % 0x168;
        iVar5 = iVar9 + 1;
        reinterpret_cast<gameclass *>(param_1)->setpoint(iVar9,*(double *)(lVar3 + (long)iVar11 * 8) * dVar12,
                            dVar12 * *(double *)(lVar4 + (long)iVar11 * 8),0.0,2);
        iVar11 = *(int *)(param_1 + 0xfc);
        iVar9 = iVar5;
      } while (iVar5 <= iVar11 + 0xb);
      iVar10 = *(int *)(param_1 + 0x114);
      iVar5 = *(int *)(param_1 + 0xec);
    }
    if (iVar10 == 1) {
      *(int *)(param_1 + 0x124) = (iVar5 + *(int *)(param_1 + 0x144)) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = iVar5;
    }
    if (iVar11 < 1) goto LAB_0044f621;
    iVar9 = 0x12;
    do {
      iVar11 = *(int *)(param_1 + 0x124);
      *(int *)(param_1 + 0x120) = iVar11;
      lVar3 = *(long *)param_2;
      lVar4 = *(long *)(param_2 + 0x18);
      *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar11) % 0x168;
      iVar5 = iVar9 + 1;
      reinterpret_cast<gameclass *>(param_1)->setpoint(iVar9,
                          *(double *)(lVar3 + (long)iVar11 * 8) *
                          (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                          (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                          *(double *)(lVar4 + (long)iVar11 * 8),0.0,2);
      iVar11 = *(int *)(param_1 + 0xfc);
      iVar9 = iVar5;
    } while (iVar5 <= iVar11 + 0x11);
    *(int *)(param_1 + 0x5418) = 0x18;
    if (iVar11 != 5) goto LAB_0044ede2;
LAB_0044f4b2:
    reinterpret_cast<gameclass *>(param_1)->setpoint(0x18,*(double *)(param_1 + 0x2948),*(double *)(param_1 + 0x32a8),0.0
                        ,8);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 1,*(double *)(param_1 + 0x2928),
                        *(double *)(param_1 + 0x3288),0.0,8);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 2,*(double *)(param_1 + 0x2958),
                        *(double *)(param_1 + 0x32b8),0.0,8);
    iVar9 = *(int *)(param_1 + 0x5418);
    dVar12 = *(double *)(param_1 + 0x2978);
    dVar13 = *(double *)(param_1 + 0x32d8);
  }
  else {
    iVar5 = *(int *)(param_1 + 0xec);
    *(int *)(param_1 + 0x124) = iVar5;
    if (0 < iVar11) {
      iVar10 = 0;
      while( true ) {
        *(int *)(param_1 + 0x120) = iVar5;
        lVar3 = *(long *)param_2;
        lVar4 = *(long *)(param_2 + 0x18);
        *(int *)(param_1 + 0x124) = (iVar9 + iVar5) % 0x168;
        reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10,
                            *(double *)(lVar3 + (long)iVar5 * 8) *
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                            *(double *)(lVar4 + (long)iVar5 * 8),0.0,1);
        iVar11 = *(int *)(param_1 + 0xfc);
        if (iVar11 <= iVar10 + 1) break;
        iVar5 = *(int *)(param_1 + 0x124);
        iVar9 = *(int *)(param_1 + 0x144);
        iVar10 = iVar10 + 1;
      }
      iVar5 = *(int *)(param_1 + 0xec);
      *(int *)(param_1 + 0x124) = iVar5;
      dVar12 = DAT_00788148;
      if (0 < iVar11) {
        iVar9 = 6;
        while( true ) {
          *(int *)(param_1 + 0x120) = iVar5;
          dVar13 = *(double *)(*(long *)(param_2 + 0x18) + (long)iVar5 * 8);
          lVar3 = *(long *)param_2;
          *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar5) % 0x168;
          reinterpret_cast<gameclass *>(param_1)->setpoint(iVar9,*(double *)(lVar3 + (long)iVar5 * 8) * dVar12,
                              dVar13 * dVar12,0.0,1);
          iVar11 = *(int *)(param_1 + 0xfc);
          if (iVar11 + 5 < iVar9 + 1) break;
          iVar5 = *(int *)(param_1 + 0x124);
          iVar9 = iVar9 + 1;
        }
        iVar5 = *(int *)(param_1 + 0xec);
        *(int *)(param_1 + 0x124) = iVar5;
        if (0 < iVar11) {
          iVar9 = 0xc;
          while( true ) {
            *(int *)(param_1 + 0x120) = iVar5;
            dVar12 = (double)((*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) -
                             *(int *)(param_1 + 0x100));
            lVar3 = *(long *)param_2;
            lVar4 = *(long *)(param_2 + 0x18);
            *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar5) % 0x168;
            reinterpret_cast<gameclass *>(param_1)->setpoint(iVar9,*(double *)(lVar3 + (long)iVar5 * 8) * dVar12,
                                dVar12 * *(double *)(lVar4 + (long)iVar5 * 8),0.0,2);
            iVar11 = *(int *)(param_1 + 0xfc);
            if (iVar11 + 0xb < iVar9 + 1) break;
            iVar5 = *(int *)(param_1 + 0x124);
            iVar9 = iVar9 + 1;
          }
          iVar9 = *(int *)(param_1 + 0xec);
          *(int *)(param_1 + 0x124) = iVar9;
          if (0 < iVar11) {
            iVar5 = 0x12;
            while( true ) {
              *(int *)(param_1 + 0x120) = iVar9;
              lVar3 = *(long *)param_2;
              lVar4 = *(long *)(param_2 + 0x18);
              *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar9) % 0x168;
              reinterpret_cast<gameclass *>(param_1)->setpoint(iVar5,
                                  *(double *)(lVar3 + (long)iVar9 * 8) *
                                  (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                                  (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                                  *(double *)(lVar4 + (long)iVar9 * 8),0.0,2);
              iVar11 = *(int *)(param_1 + 0xfc);
              if (iVar11 + 0x11 < iVar5 + 1) break;
              iVar9 = *(int *)(param_1 + 0x124);
              iVar5 = iVar5 + 1;
            }
            *(int *)(param_1 + 0x5418) = 0x18;
            if (iVar11 == 5) goto LAB_0044f4b2;
            goto LAB_0044ede2;
          }
          goto LAB_0044f621;
        }
      }
    }
    *(int *)(param_1 + 0x124) = iVar5;
LAB_0044f621:
    *(int *)(param_1 + 0x5418) = 0x18;
LAB_0044ede2:
    iVar9 = 0x18;
    if (iVar11 != 3) goto LAB_0044edf0;
    *(int *)(param_1 + 0x53c4) = 4;
    reinterpret_cast<gameclass *>(param_1)->setpoint(0x18,*(double *)(param_1 + 0x2938),*(double *)(param_1 + 0x3298),0.0
                        ,8);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 1,*(double *)(param_1 + 0x2928),
                        *(double *)(param_1 + 0x3288),0.0,8);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 2,*(double *)(param_1 + 0x2958),
                        *(double *)(param_1 + 0x32b8),0.0,8);
    iVar9 = *(int *)(param_1 + 0x5418);
    dVar12 = *(double *)(param_1 + 0x2968);
    dVar13 = *(double *)(param_1 + 13000);
  }
  reinterpret_cast<gameclass *>(param_1)->setpoint(iVar9 + 3,dVar12,dVar13,0.0,8);
  iVar11 = *(int *)(param_1 + 0xfc);
  iVar9 = *(int *)(param_1 + 0x5418) + 4;
  *(int *)(param_1 + 0x5418) = iVar9;
LAB_0044edf0:
  *(int *)(param_1 + 0x542c) = iVar9;
  *(int *)(param_1 + 0x541c) = 0;
  *(int *)(param_1 + 0x114) = *(int *)(param_1 + 0x2884) / (0x168 / iVar11);
  iVar9 = *(int *)(param_1 + 0x2860);
  if (0 < iVar9) {
    pgVar6 = param_1 + 0x154;
    iVar11 = 0;
    do {
      iVar5 = *(int *)pgVar6;
      if ((iVar5 < *(int *)(param_1 + 0x538c)) && (pgVar6[0xc] != (char)0x0)) {
        iVar10 = *(int *)(param_1 + 0xec);
        iVar1 = *(int *)(param_1 + 0xfc);
        *(int *)(param_1 + 0x124) = iVar10;
        iVar2 = *(int *)(pgVar6 + -4);
        *(int *)(self + 0x2878) = iVar2;
        if (iVar2 < iVar1) {
          if (-1 < iVar2) {
            iVar9 = iVar10;
            iVar7 = iVar2;
            do {
              iVar8 = iVar9;
              iVar7 = iVar7 + -1;
              iVar9 = (*(int *)(param_1 + 0x144) + iVar8) % 0x168;
            } while (iVar7 != -1);
            *(int *)(param_1 + 0x124) = iVar9;
            *(int *)(param_1 + 0x120) = iVar8;
            *(int *)(self + 0x2878) = 0xffffffff;
          }
          if (iVar2 == iVar1 + -1) {
            *(int *)(param_1 + 0x124) = iVar10;
          }
          iVar10 = iVar5 >> 0x1f;
          iVar5 = iVar5 / 5 + iVar10;
          iVar9 = iVar5 - iVar10;
          *(int *)(param_1 + 0x118) = iVar9;
          if (iVar9 < 0x2bd) {
            iVar5 = (iVar10 - iVar5) + 700;
            *(int *)(param_1 + 0x118) = iVar5;
            iVar9 = *(int *)(pgVar6 + 4) / 5;
            *(int *)(param_1 + 0x11c) = iVar9;
            if (iVar5 < iVar9) {
              *(int *)(param_1 + 0x11c) = iVar5;
              *(int *)(param_1 + 0x118) = 0;
            }
            else {
              *(int *)(param_1 + 0x118) = iVar5 - iVar9;
            }
          }
          else {
            *(int *)(param_1 + 0x118) = 0;
            *(int *)(param_1 + 0x11c) = 0;
          }
          iVar9 = 0;
          if (*(int *)(param_1 + 0x124) + 1 != 0x168) {
            iVar9 = *(int *)(param_1 + 0x124) + 1;
          }
          *(int *)(param_1 + 0x124) = iVar9;
          if (iVar2 == *(int *)(param_1 + 0x114)) {
            iVar9 = iVar2 % 2 + 6;
          }
          else {
            iVar9 = iVar2 % 2 + 2;
          }
          iVar5 = iVar11 * 4;
          dVar12 = (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                           *(int *)(param_1 + 0x118));
          reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x542c) + iVar5,
                              *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8) *
                              dVar12,dVar12 * *(double *)
                                               (*(long *)(param_2 + 0x18) +
                                               (long)*(int *)(param_1 + 0x120) * 8),0.0,iVar9);
          dVar12 = (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                           *(int *)(param_1 + 0x118));
          reinterpret_cast<gameclass *>(param_1)->setpoint(iVar5 + 1 + *(int *)(param_1 + 0x542c),
                              *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8) *
                              dVar12,dVar12 * *(double *)
                                               (*(long *)(param_2 + 0x18) +
                                               (long)*(int *)(param_1 + 0x124) * 8),0.0,iVar9);
          dVar12 = (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                            *(int *)(param_1 + 0x118) + *(int *)(param_1 + 0x11c));
          reinterpret_cast<gameclass *>(param_1)->setpoint(iVar5 + 2 + *(int *)(param_1 + 0x542c),
                              *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8) *
                              dVar12,dVar12 * *(double *)
                                               (*(long *)(param_2 + 0x18) +
                                               (long)*(int *)(param_1 + 0x124) * 8),0.0,iVar9);
          dVar12 = (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                            *(int *)(param_1 + 0x118) + *(int *)(param_1 + 0x11c));
          reinterpret_cast<gameclass *>(param_1)->setpoint(iVar5 + 3 + *(int *)(param_1 + 0x542c),
                              *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8) *
                              dVar12,dVar12 * *(double *)
                                               (*(long *)(param_2 + 0x18) +
                                               (long)*(int *)(param_1 + 0x120) * 8),0.0,iVar9);
          iVar9 = *(int *)(param_1 + 0x124);
          *(int *)(param_1 + 0x124) = iVar9 + -1;
          if (iVar9 + -1 == -1) {
            *(int *)(param_1 + 0x124) = 0x167;
          }
          iVar9 = *(int *)(param_1 + 0x2860);
        }
      }
      iVar11 = iVar11 + 1;
      pgVar6 = pgVar6 + 0x14;
    } while (iVar11 < iVar9);
  }
  *(int *)(param_1 + 0x5424) = 0;
  *(int *)(param_1 + 0x5420) = iVar9 << 2;
  return;
}

void graphicsclass::compose3dframe_ending(gameclass &param_1, helpclass &param_2) {
    graphicsclass_compose3dframe_ending_impl(reinterpret_cast<char *>(this), reinterpret_cast<char *>(&param_1), reinterpret_cast<char *>(&param_2));
}

