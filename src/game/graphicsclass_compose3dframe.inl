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


static void graphicsclass_compose3dframe_impl(char *self, char *param_1, char *param_2)

{
  unsigned int uVar1;
  int iVar2;
  long lVar3;
  long lVar4;
  double dVar5;
  int iVar6;
  char *pgVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  double dVar14;
  double dVar15;
  
  dVar14 = DAT_007880c8;
  iVar6 = *(int *)(param_1 + 0xfc);
  *(int *)(param_1 + 0x53c4) = 0;
  iVar10 = (int)(dVar14 / ((double)iVar6 - *(double *)(param_1 + 0x138)));
  *(int *)(param_1 + 0x144) = iVar10;
  if (*(int *)(param_1 + 0x53b0) == 1) {
    iVar8 = *(int *)(param_1 + 0xec);
    iVar12 = (((*(int *)(param_1 + 0x28b8) / 0x2d) * 0x2d) / 0x2d) % 2;
    *(int *)(param_1 + 0x114) = iVar12;
    if (iVar12 == 1) {
      *(int *)(param_1 + 0x124) = (iVar10 + iVar8) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = iVar8;
    }
    if (0 < iVar6) {
      iVar8 = 0;
      while( true ) {
        iVar6 = *(int *)(param_1 + 0x124);
        *(int *)(param_1 + 0x120) = iVar6;
        lVar3 = *(long *)param_2;
        lVar4 = *(long *)(param_2 + 0x18);
        *(int *)(param_1 + 0x124) = (iVar10 + iVar6) % 0x168;
        reinterpret_cast<gameclass *>(param_1)->setpoint(iVar8,
                            *(double *)(lVar3 + (long)iVar6 * 8) *
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                            *(double *)(lVar4 + (long)iVar6 * 8),0.0,1);
        iVar6 = *(int *)(param_1 + 0xfc);
        if (iVar6 <= iVar8 + 1) break;
        iVar10 = *(int *)(param_1 + 0x144);
        iVar8 = iVar8 + 1;
      }
      iVar12 = *(int *)(param_1 + 0x114);
      iVar8 = *(int *)(param_1 + 0xec);
    }
    if (iVar12 == 1) {
      *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar8) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = iVar8;
    }
    dVar14 = DAT_00788148;
    if (0 < iVar6) {
      iVar10 = 6;
      do {
        iVar6 = *(int *)(param_1 + 0x124);
        *(int *)(param_1 + 0x120) = iVar6;
        dVar15 = *(double *)(*(long *)(param_2 + 0x18) + (long)iVar6 * 8);
        lVar3 = *(long *)param_2;
        *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar6) % 0x168;
        iVar8 = iVar10 + 1;
        reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10,*(double *)(lVar3 + (long)iVar6 * 8) * dVar14,
                            dVar15 * dVar14,0.0,1);
        iVar6 = *(int *)(param_1 + 0xfc);
        iVar10 = iVar8;
      } while (iVar8 <= iVar6 + 5);
      iVar12 = *(int *)(param_1 + 0x114);
      iVar8 = *(int *)(param_1 + 0xec);
    }
    if (iVar12 == 1) {
      *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar8) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = iVar8;
    }
    if (0 < iVar6) {
      iVar10 = 0xc;
      do {
        iVar6 = *(int *)(param_1 + 0x124);
        *(int *)(param_1 + 0x120) = iVar6;
        dVar14 = (double)((*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) -
                         *(int *)(param_1 + 0x100));
        lVar3 = *(long *)param_2;
        lVar4 = *(long *)(param_2 + 0x18);
        *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar6) % 0x168;
        iVar8 = iVar10 + 1;
        reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10,*(double *)(lVar3 + (long)iVar6 * 8) * dVar14,
                            dVar14 * *(double *)(lVar4 + (long)iVar6 * 8),0.0,2);
        iVar6 = *(int *)(param_1 + 0xfc);
        iVar10 = iVar8;
      } while (iVar8 <= iVar6 + 0xb);
      iVar12 = *(int *)(param_1 + 0x114);
      iVar8 = *(int *)(param_1 + 0xec);
    }
    if (iVar12 == 1) {
      *(int *)(param_1 + 0x124) = (iVar8 + *(int *)(param_1 + 0x144)) % 0x168;
    }
    else {
      *(int *)(param_1 + 0x124) = iVar8;
    }
    if (iVar6 < 1) goto LAB_0044e9f8;
    iVar10 = 0x12;
    do {
      iVar6 = *(int *)(param_1 + 0x124);
      *(int *)(param_1 + 0x120) = iVar6;
      lVar3 = *(long *)param_2;
      lVar4 = *(long *)(param_2 + 0x18);
      *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar6) % 0x168;
      iVar8 = iVar10 + 1;
      reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10,
                          *(double *)(lVar3 + (long)iVar6 * 8) *
                          (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                          (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                          *(double *)(lVar4 + (long)iVar6 * 8),0.0,2);
      iVar6 = *(int *)(param_1 + 0xfc);
      iVar10 = iVar8;
    } while (iVar8 <= iVar6 + 0x11);
    *(int *)(param_1 + 0x5418) = 0x18;
    if (iVar6 != 5) goto LAB_0044d9bc;
LAB_0044e894:
    reinterpret_cast<gameclass *>(param_1)->setpoint(0x18,*(double *)(param_1 + 0x2948),*(double *)(param_1 + 0x32a8),0.0
                        ,8);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 1,*(double *)(param_1 + 0x2928),
                        *(double *)(param_1 + 0x3288),0.0,8);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 2,*(double *)(param_1 + 0x2958),
                        *(double *)(param_1 + 0x32b8),0.0,8);
    iVar10 = *(int *)(param_1 + 0x5418);
    dVar14 = *(double *)(param_1 + 0x2978);
    dVar15 = *(double *)(param_1 + 0x32d8);
  }
  else {
    iVar8 = *(int *)(param_1 + 0xec);
    *(int *)(param_1 + 0x124) = iVar8;
    if (0 < iVar6) {
      iVar12 = 0;
      while( true ) {
        *(int *)(param_1 + 0x120) = iVar8;
        lVar3 = *(long *)param_2;
        lVar4 = *(long *)(param_2 + 0x18);
        *(int *)(param_1 + 0x124) = (iVar10 + iVar8) % 0x168;
        reinterpret_cast<gameclass *>(param_1)->setpoint(iVar12,
                            *(double *)(lVar3 + (long)iVar8 * 8) *
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                            (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                            *(double *)(lVar4 + (long)iVar8 * 8),0.0,1);
        iVar6 = *(int *)(param_1 + 0xfc);
        if (iVar6 <= iVar12 + 1) break;
        iVar8 = *(int *)(param_1 + 0x124);
        iVar10 = *(int *)(param_1 + 0x144);
        iVar12 = iVar12 + 1;
      }
      iVar8 = *(int *)(param_1 + 0xec);
      *(int *)(param_1 + 0x124) = iVar8;
      dVar14 = DAT_00788148;
      if (0 < iVar6) {
        iVar10 = 6;
        while( true ) {
          *(int *)(param_1 + 0x120) = iVar8;
          dVar15 = *(double *)(*(long *)(param_2 + 0x18) + (long)iVar8 * 8);
          lVar3 = *(long *)param_2;
          *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar8) % 0x168;
          reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10,*(double *)(lVar3 + (long)iVar8 * 8) * dVar14,
                              dVar15 * dVar14,0.0,1);
          iVar6 = *(int *)(param_1 + 0xfc);
          if (iVar6 + 5 < iVar10 + 1) break;
          iVar8 = *(int *)(param_1 + 0x124);
          iVar10 = iVar10 + 1;
        }
        iVar8 = *(int *)(param_1 + 0xec);
        *(int *)(param_1 + 0x124) = iVar8;
        if (0 < iVar6) {
          iVar10 = 0xc;
          while( true ) {
            *(int *)(param_1 + 0x120) = iVar8;
            dVar14 = (double)((*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) -
                             *(int *)(param_1 + 0x100));
            lVar3 = *(long *)param_2;
            lVar4 = *(long *)(param_2 + 0x18);
            *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar8) % 0x168;
            reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10,*(double *)(lVar3 + (long)iVar8 * 8) * dVar14,
                                dVar14 * *(double *)(lVar4 + (long)iVar8 * 8),0.0,2);
            iVar6 = *(int *)(param_1 + 0xfc);
            if (iVar6 + 0xb < iVar10 + 1) break;
            iVar8 = *(int *)(param_1 + 0x124);
            iVar10 = iVar10 + 1;
          }
          iVar10 = *(int *)(param_1 + 0xec);
          *(int *)(param_1 + 0x124) = iVar10;
          if (0 < iVar6) {
            iVar8 = 0x12;
            while( true ) {
              *(int *)(param_1 + 0x120) = iVar10;
              lVar3 = *(long *)param_2;
              lVar4 = *(long *)(param_2 + 0x18);
              *(int *)(param_1 + 0x124) = (*(int *)(param_1 + 0x144) + iVar10) % 0x168;
              reinterpret_cast<gameclass *>(param_1)->setpoint(iVar8,
                                  *(double *)(lVar3 + (long)iVar10 * 8) *
                                  (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)),
                                  (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc)) *
                                  *(double *)(lVar4 + (long)iVar10 * 8),0.0,2);
              iVar6 = *(int *)(param_1 + 0xfc);
              if (iVar6 + 0x11 < iVar8 + 1) break;
              iVar10 = *(int *)(param_1 + 0x124);
              iVar8 = iVar8 + 1;
            }
            *(int *)(param_1 + 0x5418) = 0x18;
            if (iVar6 == 5) goto LAB_0044e894;
            goto LAB_0044d9bc;
          }
          goto LAB_0044e9f8;
        }
      }
    }
    *(int *)(param_1 + 0x124) = iVar8;
LAB_0044e9f8:
    *(int *)(param_1 + 0x5418) = 0x18;
LAB_0044d9bc:
    iVar10 = 0x18;
    if (iVar6 != 3) goto LAB_0044d9cb;
    *(int *)(param_1 + 0x53c4) = 4;
    reinterpret_cast<gameclass *>(param_1)->setpoint(0x18,*(double *)(param_1 + 0x2938),*(double *)(param_1 + 0x3298),0.0
                        ,8);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 1,*(double *)(param_1 + 0x2928),
                        *(double *)(param_1 + 0x3288),0.0,8);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 2,*(double *)(param_1 + 0x2958),
                        *(double *)(param_1 + 0x32b8),0.0,8);
    iVar10 = *(int *)(param_1 + 0x5418);
    dVar14 = *(double *)(param_1 + 0x2968);
    dVar15 = *(double *)(param_1 + 13000);
  }
  reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10 + 3,dVar14,dVar15,0.0,8);
  iVar10 = *(int *)(param_1 + 0x5418) + 4;
  *(int *)(param_1 + 0x5418) = iVar10;
LAB_0044d9cb:
  dVar5 = DAT_00788150;
  iVar8 = (*(int *)(param_1 + 0xec) + *(int *)(param_1 + 0x2884)) % 0x168;
  dVar14 = (double)(*(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) + 0xe);
  iVar12 = (int)(*(double *)(*(long *)param_2 + (long)iVar8 * 8) * dVar14);
  iVar6 = (int)(dVar14 * *(double *)(*(long *)(param_2 + 0x18) + (long)iVar8 * 8));
  iVar8 = (iVar8 + 0x168 + *(int *)(param_1 + 0x288c) * -4) % 0x168;
  dVar14 = *(double *)(*(long *)(param_2 + 0x18) + (long)iVar8 * 8);
  dVar15 = *(double *)(*(long *)param_2 + (long)iVar8 * 8);
  *(int *)(param_1 + 0x120) = iVar8;
  *(int *)(param_1 + 0x287c) = iVar12;
  *(int *)(param_1 + 0x2880) = iVar6;
  iVar8 = (iVar8 + 0x78) % 0x168;
  *(int *)(param_1 + 0x124) = iVar8;
  *(int *)(param_1 + 0x128) = (iVar8 + 0x78) % 0x168;
  reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10,(double)iVar12 + dVar15 * dVar5,dVar14 * dVar5 + (double)iVar6,
                      0.0,5);
  reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 1,
                      (double)*(int *)(param_1 + 0x287c) +
                      *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8) * dVar5,
                      *(double *)(*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x124) * 8) *
                      dVar5 + (double)*(int *)(param_1 + 0x2880),0.0,5);
  reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 2,
                      (double)*(int *)(param_1 + 0x287c) +
                      *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x128) * 8) * dVar5,
                      *(double *)(*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x128) * 8) *
                      dVar5 + (double)*(int *)(param_1 + 0x2880),0.0,5);
  reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 3,
                      (double)*(int *)(param_1 + 0x287c) +
                      *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8) * dVar5,
                      *(double *)(*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x120) * 8) *
                      dVar5 + (double)*(int *)(param_1 + 0x2880),DAT_00788158,7);
  reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 4,
                      (double)*(int *)(param_1 + 0x287c) +
                      *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8) * dVar5,
                      *(double *)(*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x124) * 8) *
                      dVar5 + (double)*(int *)(param_1 + 0x2880),DAT_00788158,7);
  reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 5,
                      (double)*(int *)(param_1 + 0x287c) +
                      dVar5 * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x128) * 8),
                      *(double *)(*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x128) * 8) *
                      dVar5 + (double)*(int *)(param_1 + 0x2880),DAT_00788158,7);
  uVar1 = *(unsigned int *)(param_1 + 0xe4);
  *(int *)(param_1 + 0x541c) = 6;
  iVar10 = 6;
  if (0 < (int)uVar1) {
    dVar14 = (double)((int)uVar1 % 0xf + 10);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 6,
                        (double)*(int *)(param_1 + 0x287c) +
                        dVar14 * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8)
                        ,*(double *)
                          (*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x120) * 8) * dVar14
                         + (double)*(int *)(param_1 + 0x2880),0.0,(uVar1 & 1) + 6);
    dVar14 = (double)(*(int *)(param_1 + 0xe4) % 0xf + 10);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 7,
                        (double)*(int *)(param_1 + 0x287c) +
                        dVar14 * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8)
                        ,*(double *)
                          (*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x124) * 8) * dVar14
                         + (double)*(int *)(param_1 + 0x2880),0.0,*(int *)(param_1 + 0xe4) % 2 + 6);
    dVar14 = (double)(*(int *)(param_1 + 0xe4) % 0xf + 10);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 8,
                        (double)*(int *)(param_1 + 0x287c) +
                        dVar14 * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x128) * 8)
                        ,*(double *)
                          (*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x128) * 8) * dVar14
                         + (double)*(int *)(param_1 + 0x2880),0.0,*(int *)(param_1 + 0xe4) % 2 + 6);
    dVar14 = (double)(*(int *)(param_1 + 0xe4) % 0xf + 2);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 9,
                        (double)*(int *)(param_1 + 0x287c) +
                        dVar14 * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8)
                        ,*(double *)
                          (*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x120) * 8) * dVar14
                         + (double)*(int *)(param_1 + 0x2880),0.0,*(int *)(param_1 + 0xe4) % 2 + 6);
    dVar14 = (double)(*(int *)(param_1 + 0xe4) % 0xf + 2);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 10,
                        (double)*(int *)(param_1 + 0x287c) +
                        dVar14 * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8)
                        ,*(double *)
                          (*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x124) * 8) * dVar14
                         + (double)*(int *)(param_1 + 0x2880),0.0,*(int *)(param_1 + 0xe4) % 2 + 6);
    dVar14 = (double)(*(int *)(param_1 + 0xe4) % 0xf + 2);
    reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x5418) + 0xb,
                        (double)*(int *)(param_1 + 0x287c) +
                        dVar14 * *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x128) * 8)
                        ,*(double *)
                          (*(long *)(param_2 + 0x18) + (long)*(int *)(param_1 + 0x128) * 8) * dVar14
                         + (double)*(int *)(param_1 + 0x2880),0.0,*(int *)(param_1 + 0xe4) % 2 + 6);
    *(int *)(param_1 + 0x541c) = 0xc;
    iVar10 = 0xc;
  }
  *(int *)(param_1 + 0x542c) = iVar10 + *(int *)(param_1 + 0x5418);
  *(int *)(param_1 + 0x114) =
       *(int *)(param_1 + 0x2884) / (0x168 / *(int *)(param_1 + 0xfc));
  iVar10 = *(int *)(param_1 + 0x2860);
  if (0 < iVar10) {
    pgVar7 = param_1 + 0x154;
    iVar6 = 0;
    do {
      iVar8 = *(int *)pgVar7;
      if ((iVar8 < *(int *)(param_1 + 0x538c)) && (pgVar7[0xc] != (char)0x0)) {
        iVar13 = *(int *)(param_1 + 0xec);
        iVar12 = *(int *)(param_1 + 0xfc);
        *(int *)(param_1 + 0x124) = iVar13;
        iVar2 = *(int *)(pgVar7 + -4);
        *(int *)(self + 0x2878) = iVar2;
        if (iVar2 < iVar12) {
          if (-1 < iVar2) {
            iVar10 = iVar13;
            iVar9 = iVar2;
            do {
              iVar11 = iVar10;
              iVar9 = iVar9 + -1;
              iVar10 = (*(int *)(param_1 + 0x144) + iVar11) % 0x168;
            } while (iVar9 != -1);
            *(int *)(param_1 + 0x124) = iVar10;
            *(int *)(param_1 + 0x120) = iVar11;
            *(int *)(self + 0x2878) = 0xffffffff;
          }
          if (iVar2 == iVar12 + -1) {
            *(int *)(param_1 + 0x124) = iVar13;
          }
          else {
            iVar13 = *(int *)(param_1 + 0x124);
          }
          iVar10 = 0;
          if (iVar13 + 1 != 0x168) {
            iVar10 = iVar13 + 1;
          }
          *(int *)(param_1 + 0x124) = iVar10;
          if (iVar2 == *(int *)(param_1 + 0x114)) {
            iVar10 = iVar6 * 4;
            iVar12 = iVar2 % 2 + 6;
            dVar14 = (double)(iVar8 / 5 + *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc));
            reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x542c) + iVar10,
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8)
                                * dVar14,dVar14 * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x120) * 8),0.0,iVar12);
            dVar14 = (double)(*(int *)pgVar7 / 5 +
                             *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc));
            reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10 + 1 + *(int *)(param_1 + 0x542c),
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8)
                                * dVar14,dVar14 * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x124) * 8),0.0,iVar12);
            dVar14 = (double)(*(int *)(pgVar7 + 4) / 5 +
                             *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                             *(int *)pgVar7 / 5);
            reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10 + 2 + *(int *)(param_1 + 0x542c),
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8)
                                * dVar14,dVar14 * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x124) * 8),0.0,iVar12);
            dVar14 = (double)(*(int *)(pgVar7 + 4) / 5 +
                             *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                             *(int *)pgVar7 / 5);
            reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10 + 3 + *(int *)(param_1 + 0x542c),
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8)
                                * dVar14,dVar14 * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x120) * 8),0.0,iVar12);
          }
          else {
            iVar10 = iVar6 * 4;
            iVar12 = iVar2 % 2 + 2;
            dVar14 = (double)(iVar8 / 5 + *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc));
            reinterpret_cast<gameclass *>(param_1)->setpoint(*(int *)(param_1 + 0x542c) + iVar10,
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8)
                                * dVar14,dVar14 * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x120) * 8),0.0,iVar12);
            dVar14 = (double)(*(int *)pgVar7 / 5 +
                             *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc));
            reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10 + 1 + *(int *)(param_1 + 0x542c),
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8)
                                * dVar14,dVar14 * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x124) * 8),0.0,iVar12);
            dVar14 = (double)(*(int *)(pgVar7 + 4) / 5 +
                             *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                             *(int *)pgVar7 / 5);
            reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10 + 2 + *(int *)(param_1 + 0x542c),
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x124) * 8)
                                * dVar14,dVar14 * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x124) * 8),0.0,iVar12);
            dVar14 = (double)(*(int *)(pgVar7 + 4) / 5 +
                             *(int *)(param_1 + 0xf0) + *(int *)(param_1 + 0x28bc) +
                             *(int *)pgVar7 / 5);
            reinterpret_cast<gameclass *>(param_1)->setpoint(iVar10 + 3 + *(int *)(param_1 + 0x542c),
                                *(double *)(*(long *)param_2 + (long)*(int *)(param_1 + 0x120) * 8)
                                * dVar14,dVar14 * *(double *)
                                                   (*(long *)(param_2 + 0x18) +
                                                   (long)*(int *)(param_1 + 0x120) * 8),0.0,iVar12);
          }
          iVar10 = *(int *)(param_1 + 0x124);
          *(int *)(param_1 + 0x124) = iVar10 + -1;
          if (iVar10 + -1 == -1) {
            *(int *)(param_1 + 0x124) = 0x167;
          }
          iVar10 = *(int *)(param_1 + 0x2860);
        }
      }
      iVar6 = iVar6 + 1;
      pgVar7 = pgVar7 + 0x14;
    } while (iVar6 < iVar10);
  }
  *(int *)(param_1 + 0x5424) = 0;
  *(int *)(param_1 + 0x5420) = iVar10 << 2;
  return;
}

void graphicsclass::compose3dframe(gameclass &param_1, helpclass &param_2) {
    graphicsclass_compose3dframe_impl(reinterpret_cast<char *>(this), reinterpret_cast<char *>(&param_1), reinterpret_cast<char *>(&param_2));
}

