// gameclass::generatewave — obstacle-wave spawner, split out of gameclass.cpp so
// it can be cleaned per-wave. Every wall/marker is placed with spawnwall().
#include "gameclass.h"
#include "ofMain.h"
#include <cmath>


void gameclass::generatewave(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  enemyclass *pgVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  long lVar9;
  int iVar10;
  float fVar11;
  
  if (param_1 != 200) {
    if (200 < param_1) {
      if (param_1 == 0x193) {
        spawnwall(0x14, 4000, 1, 0);              // lose-a-side marker
        spawnwall(0, 0x12c0, 200, 0);
        spawnwall(1, 0x12c0, 200, 0);
        spawnwall(2, 0x12c0, 200, 0);
        spawnwall(4, 0x12c0, 200, 0);
        wave_delay = 5;
        field_5414 = 1;
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      else {
        if (param_1 < 0x194) {
          if (param_1 == 0x12d) {
            int variant = (int)ofRandom(5.0f);
            wave_pattern_seed = variant;
            int seed = (int)ofRandom(4.0f);
            wave_pattern_seed = seed;
            if (variant == 0) {
              spawnwall(seed, 4000, 200, 0);
              spawnwall(seed, 0x1130, 200, 0);
              spawnwall((seed + 2) % 4, 4000, 200, 0);
              spawnwall((seed + 2) % 4, 0x1130, 200, 0);
              wave_delay = 0x46;
            } else if (variant == 1) {
              spawnwall(seed % 4, 4000, 200, 0);
              spawnwall((seed + 2) % 4, 0x11f8, 200, 0);
              spawnwall((seed + 1) % 4, 4000, 200, 0);
              spawnwall((seed + 3) % 4, 4000, 200, 0);
              wave_delay = 0x55;
            } else if (variant == 2) {
              spawnwall(seed % 4, 4000, 200, 0);
              spawnwall((seed + 1) % 4, 4000, 200, 0);
              spawnwall((seed + 2) % 4, 4000, 200, 0);
              spawnwall((seed + 1) % 4, 0x11f8, 200, 0);
              spawnwall((seed + 2) % 4, 0x11f8, 200, 0);
              spawnwall((seed + 3) % 4, 0x11f8, 200, 0);
              wave_delay = 0x55;
            } else if (variant == 3) {
              spawnwall(seed % 4, 4000, 200, 0);
              spawnwall((seed + 1) % 4, 4000, 200, 0);
              spawnwall((seed + 2) % 4, 4000, 200, 0);
              wave_delay = 0x3c;
            } else {
              for (int ring = 0; ring < 5; ring++) {
                int dist = 4000 + ring * 1000;
                spawnwall(seed % 4, dist, 200, 0);
                spawnwall((ring % 2 == 0 ? seed + 1 : seed + 2) % 4, dist, 200, 0);
                spawnwall((ring % 2 == 0 ? seed + 2 : seed + 3) % 4, dist, 200, 0);
              }
              wave_delay = 0xfa;
            }
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          else {
            if (0x12d < param_1) {
              if (param_1 == 400) {
                spawnwall(0x14, 4000, 1, 0);
                spawnwall(0, 0x12c0, 200, 0);
                spawnwall(1, 0x12c0, 200, 0);
                spawnwall(2, 0x12c0, 200, 0);
                return;
              }
              else {
                if (param_1 < 0x191) {
                  if (param_1 != 0x12e) {
                    wave_delay = (wave_delay * 0x14) / field_2878;
                    return;
                  }
                  fVar11 = (float)ofRandom(4.0f);
                  iVar2 = (int)fVar11;
                  wave_pattern_seed = iVar2;
                  if (iVar2 == 0) {
                    fVar11 = (float)ofRandom(3.0f);
                    iVar1 = (int)fVar11;
                    iVar2 = enemy_count;
                    wave_pattern_seed = iVar1;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      lVar9 = 0;
                      iVar3 = 1;
                    }
                    else {
                      lVar9 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          if (enemies[(long)iVar3].active == 0) {
                            lVar9 = (long)iVar3;
                            iVar3 = iVar2;
                          }
                          iVar3 = iVar3 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                      }
                      if (!((int)lVar9 != -1)) {
                        iVar3 = iVar2 + 1;
                        lVar9 = (long)iVar2;
                        enemy_count = iVar3;
                      }
                    }
                    enemies[lVar9].field0 = iVar1;
                    enemies[lVar9].distance = 4000;
                    enemies[lVar9].width = 200;
                    enemies[lVar9].fieldc = 0;
                    enemies[lVar9].active = 1;
                    if (iVar3 == 0) {
                      enemy_count = 1;
                      lVar9 = 0;
                      iVar2 = 1;
                    }
                    else {
                      lVar9 = -1;
                      iVar2 = 0;
                      if (0 < iVar3) {
                        do {
                          if (enemies[(long)iVar2].active == 0) {
                            lVar9 = (long)iVar2;
                            iVar2 = iVar3;
                          }
                          iVar2 = iVar2 + 1;
                        } while (iVar2 < iVar3);
                        iVar2 = iVar3;
                      }
                      if (!((int)lVar9 != -1)) {
                        iVar2 = iVar3 + 1;
                        lVar9 = (long)iVar3;
                        enemy_count = iVar2;
                      }
                    }
                    enemies[lVar9].field0 = iVar1;
                    enemies[lVar9].distance = 0x1130;
                    enemies[lVar9].width = 200;
                    enemies[lVar9].fieldc = 0;
                    enemies[lVar9].active = 1;
                    iVar1 = (iVar1 + 2) % 3;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      lVar9 = 0;
                      iVar3 = 1;
                    }
                    else {
                      lVar9 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          if (enemies[(long)iVar3].active == 0) {
                            lVar9 = (long)iVar3;
                            iVar3 = iVar2;
                          }
                          iVar3 = iVar3 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                      }
                      if (!((int)lVar9 != -1)) {
                        iVar3 = iVar2 + 1;
                        lVar9 = (long)iVar2;
                        enemy_count = iVar3;
                      }
                    }
                    enemies[lVar9].field0 = iVar1;
                    enemies[lVar9].distance = 4000;
                    enemies[lVar9].width = 200;
                    enemies[lVar9].fieldc = 0;
                    enemies[lVar9].active = 1;
                    iVar2 = iVar3;
                    if (iVar3 != 0) {
                      iVar2 = -1;
                      iVar4 = 0;
                      if (iVar3 < 1) goto LAB_0042bc1a;
                      do {
                        iVar7 = iVar4;
                        if (enemies[(long)iVar4].active == 0) {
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
                      if (iVar2 != 3) {
                        wave_delay = (wave_delay * 0x14) / field_2878;
                        return;
                      }
                      fVar11 = (float)ofRandom(3.0f);
                      iVar1 = (int)fVar11;
                      iVar2 = enemy_count;
                      wave_pattern_seed = iVar1;
                      if (iVar2 == 0) {
                        enemy_count = 1;
                        iVar3 = 1;
                        iVar4 = iVar2;
                      }
                      else {
                        iVar4 = -1;
                        iVar3 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar7 = iVar3;
                            if (enemies[(long)iVar3].active == 0) {
                              iVar7 = iVar2;
                              iVar4 = iVar3;
                            }
                            iVar3 = iVar7 + 1;
                          } while (iVar3 < iVar2);
                          iVar3 = iVar2;
                        }
                        if (!(iVar4 != -1)) {
                          enemy_count = iVar2 + 1;
                          iVar3 = iVar2 + 1;
                          iVar4 = iVar2;
                        }
                      }
                      enemies[(long)iVar4].field0 = iVar1 % 3;
                      enemies[(long)iVar4].distance = 4000;
                      enemies[(long)iVar4].width = 200;
                      enemies[(long)iVar4].fieldc = 0;
                      enemies[(long)iVar4].active = 1;
                      iVar1 = (iVar1 + 1) % 3;
                      iVar2 = iVar3;
                      if (iVar3 == 0) {
                        enemy_count = 1;
                        goto LAB_0041b378;
                      }
                      iVar2 = -1;
                      iVar4 = 0;
                      if (iVar3 < 1) goto LAB_0042bc28;
                      do {
                        iVar7 = iVar4;
                        if (enemies[(long)iVar4].active == 0) {
                          iVar7 = iVar3;
                          iVar2 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar3);
                      goto LAB_0041b36c;
                    }
                    fVar11 = (float)ofRandom(3.0f);
                    iVar1 = (int)fVar11;
                    iVar2 = enemy_count;
                    wave_pattern_seed = iVar1;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      iVar3 = 1;
                      iVar4 = iVar2;
                    }
                    else {
                      iVar4 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar7 = iVar3;
                          if (enemies[(long)iVar3].active == 0) {
                            iVar7 = iVar2;
                            iVar4 = iVar3;
                          }
                          iVar3 = iVar7 + 1;
                        } while (iVar3 < iVar2);
                        iVar3 = iVar2;
                      }
                      if (!(iVar4 != -1)) {
                        enemy_count = iVar2 + 1;
                        iVar3 = iVar2 + 1;
                        iVar4 = iVar2;
                      }
                    }
                    enemies[(long)iVar4].field0 = iVar1 % 3;
                    enemies[(long)iVar4].distance = 4000;
                    enemies[(long)iVar4].width = 200;
                    enemies[(long)iVar4].fieldc = 0;
                    enemies[(long)iVar4].active = 1;
                    iVar2 = (iVar1 + 1) % 3;
                    if (iVar3 == 0) {
                      enemy_count = 1;
                      iVar4 = 1;
                      iVar7 = iVar3;
                    }
                    else {
                      iVar7 = -1;
                      iVar4 = 0;
                      if (0 < iVar3) {
                        do {
                          iVar8 = iVar4;
                          if (enemies[(long)iVar4].active == 0) {
                            iVar8 = iVar3;
                            iVar7 = iVar4;
                          }
                          iVar4 = iVar8 + 1;
                        } while (iVar4 < iVar3);
                        iVar4 = iVar3;
                      }
                      if (!(iVar7 != -1)) {
                        enemy_count = iVar3 + 1;
                        iVar4 = iVar3 + 1;
                        iVar7 = iVar3;
                      }
                    }
                    enemies[(long)iVar7].field0 = iVar2;
                    enemies[(long)iVar7].distance = 4000;
                    enemies[(long)iVar7].width = 200;
                    enemies[(long)iVar7].fieldc = 0;
                    enemies[(long)iVar7].active = 1;
                    if (iVar4 == 0) {
                      enemy_count = 1;
                      iVar3 = 1;
                      iVar7 = iVar4;
                    }
                    else {
                      iVar7 = -1;
                      iVar3 = 0;
                      if (0 < iVar4) {
                        do {
                          iVar8 = iVar3;
                          if (enemies[(long)iVar3].active == 0) {
                            iVar8 = iVar4;
                            iVar7 = iVar3;
                          }
                          iVar3 = iVar8 + 1;
                        } while (iVar3 < iVar4);
                        iVar3 = iVar4;
                      }
                      if (!(iVar7 != -1)) {
                        enemy_count = iVar4 + 1;
                        iVar3 = iVar4 + 1;
                        iVar7 = iVar4;
                      }
                    }
                    enemies[(long)iVar7].field0 = iVar2;
                    enemies[(long)iVar7].distance = 0x11f8;
                    enemies[(long)iVar7].width = 200;
                    enemies[(long)iVar7].fieldc = 0;
                    enemies[(long)iVar7].active = 1;
                    if (iVar3 == 0) {
                      enemy_count = 1;
                      iVar2 = iVar3;
                    }
                    else {
                      iVar2 = -1;
                      iVar4 = 0;
                      if (0 < iVar3) {
                        do {
                          iVar7 = iVar4;
                          if (enemies[(long)iVar4].active == 0) {
                            iVar7 = iVar3;
                            iVar2 = iVar4;
                          }
                          iVar4 = iVar7 + 1;
                        } while (iVar4 < iVar3);
                      }
                      if (!(iVar2 != -1)) {
                        enemy_count = iVar3 + 1;
                        iVar2 = iVar3;
                      }
                    }
                    pgVar5 = &enemies[(long)iVar2];
                    pgVar5->field0 = (iVar1 + 2) % 3;
                    pgVar5->distance = 0x11f8;
                    pgVar5->width = 200;
                    pgVar5->fieldc = 0;
                    pgVar5->active = 1;
                    wave_delay = 0x55;
                    wave_delay = (wave_delay * 0x14) / field_2878;
                    return;
                  }
                  fVar11 = (float)ofRandom(3.0f);
                  iVar1 = (int)fVar11;
                  iVar2 = enemy_count;
                  wave_pattern_seed = iVar1;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    iVar3 = 1;
                    iVar4 = iVar2;
                  }
                  else {
                    iVar4 = -1;
                    iVar3 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar7 = iVar3;
                        if (enemies[(long)iVar3].active == 0) {
                          iVar7 = iVar2;
                          iVar4 = iVar3;
                        }
                        iVar3 = iVar7 + 1;
                      } while (iVar3 < iVar2);
                      iVar3 = iVar2;
                    }
                    if (!(iVar4 != -1)) {
                      enemy_count = iVar2 + 1;
                      iVar3 = iVar2 + 1;
                      iVar4 = iVar2;
                    }
                  }
                  enemies[(long)iVar4].field0 = iVar1 % 3;
                  enemies[(long)iVar4].distance = 4000;
                  enemies[(long)iVar4].width = 200;
                  enemies[(long)iVar4].fieldc = 0;
                  enemies[(long)iVar4].active = 1;
                  if (iVar3 == 0) {
                    enemy_count = 1;
                    iVar2 = 1;
                    iVar4 = iVar3;
                  }
                  else {
                    iVar4 = -1;
                    iVar2 = 0;
                    if (0 < iVar3) {
                      do {
                        iVar7 = iVar2;
                        if (enemies[(long)iVar2].active == 0) {
                          iVar7 = iVar3;
                          iVar4 = iVar2;
                        }
                        iVar2 = iVar7 + 1;
                      } while (iVar2 < iVar3);
                      iVar2 = iVar3;
                    }
                    if (!(iVar4 != -1)) {
                      enemy_count = iVar3 + 1;
                      iVar2 = iVar3 + 1;
                      iVar4 = iVar3;
                    }
                  }
                  enemies[(long)iVar4].field0 = (iVar1 + 2) % 3;
                  enemies[(long)iVar4].distance = 0x11f8;
                  enemies[(long)iVar4].width = 200;
                  enemies[(long)iVar4].fieldc = 0;
                  enemies[(long)iVar4].active = 1;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    iVar3 = iVar2;
                  }
                  else {
                    iVar3 = -1;
                    iVar4 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar7 = iVar4;
                        if (enemies[(long)iVar4].active == 0) {
                          iVar7 = iVar2;
                          iVar3 = iVar4;
                        }
                        iVar4 = iVar7 + 1;
                      } while (iVar4 < iVar2);
                    }
                    if (!(iVar3 != -1)) {
                      enemy_count = iVar2 + 1;
                      iVar3 = iVar2;
                    }
                  }
                  pgVar5 = &enemies[(long)iVar3];
                  pgVar5->field0 = (iVar1 + 1) % 3;
                  pgVar5->distance = 4000;
                  pgVar5->width = 200;
                  pgVar5->fieldc = 0;
                  pgVar5->active = 1;
                  wave_delay = 0x55;
                  wave_delay = (wave_delay * 0x14) / field_2878;
                  return;
                }
                if (param_1 == 0x191) {
                  spawnwall(0x14, 4000, 1, 0);
                  spawnwall(0, 0x12c0, 200, 0);
                  spawnwall(2, 0x12c0, 200, 0);
                  spawnwall(3, 0x12c0, 200, 0);
                  return;
                }
                else {
                  if (param_1 != 0x192) {
                    wave_delay = (wave_delay * 0x14) / field_2878;
                    return;
                  }
                  iVar2 = enemy_count;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (enemies[(long)iVar1].active == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar1 = iVar2 + 1;
                      lVar9 = (long)iVar2;
                      enemy_count = iVar1;
                    }
                  }
                  enemies[lVar9].field0 = 0x14;
                  enemies[lVar9].distance = 4000;
                  enemies[lVar9].width = 1;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar1 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (enemies[(long)iVar2].active == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar2 = iVar1 + 1;
                      lVar9 = (long)iVar1;
                      enemy_count = iVar2;
                    }
                  }
                  enemies[lVar9].field0 = 0;
                  enemies[lVar9].distance = 0x12c0;
                  enemies[lVar9].width = 200;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (enemies[(long)iVar1].active == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar1 = iVar2 + 1;
                      lVar9 = (long)iVar2;
                      enemy_count = iVar1;
                    }
                  }
                  enemies[lVar9].field0 = 1;
                  enemies[lVar9].distance = 0x12c0;
                  enemies[lVar9].width = 200;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar1 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (enemies[(long)iVar2].active == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar2 = iVar1 + 1;
                      lVar9 = (long)iVar1;
                      enemy_count = iVar2;
                    }
                  }
                  enemies[lVar9].field0 = 2;
                  enemies[lVar9].distance = 0x12c0;
                  enemies[lVar9].width = 200;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  // dead write below (never sets active=1, so this "spawn"
                  // never renders/collides) -- but the preceding slot search's
                  // enemy_count growth IS a real, observable side effect, so
                  // it must still run before returning.
                  iVar1 = iVar2;
                  if (iVar2 != 0) {
                    iVar1 = -1;
                    iVar3 = 0;
                    if (iVar2 < 1) {
                      iVar1 = iVar2;
                      enemy_count = iVar1 + 1;
                    }
                    else {
                      do {
                        iVar4 = iVar3;
                        if (enemies[(long)iVar3].active == 0) {
                          iVar4 = iVar2;
                          iVar1 = iVar3;
                        }
                        iVar3 = iVar4 + 1;
                      } while (iVar3 < iVar2);
                      if (iVar1 == -1) {
                        iVar1 = iVar2;
                        enemy_count = iVar1 + 1;
                      }
                    }
                  }
                  else {
                    enemy_count = 1;
                  }
                  pgVar5 = &enemies[(long)iVar1];
                  pgVar5->field0 = 4;
                  pgVar5->distance = 0x12c0;
                  return;
                }
              }
            }
            if (param_1 == 0xca) {
              {
                int outer = (int)ofRandom(4.0f);
                wave_pattern_seed = outer;
                int seed = (int)ofRandom(6.0f);
                wave_pattern_seed = seed;
                if (outer == 0) {
                  spawnwall(seed, 4000, 200, 0);
                  spawnwall(seed, 0x1130, 200, 0);
                  spawnwall((seed + 3) % 6, 4000, 200, 0);
                  spawnwall((seed + 3) % 6, 0x1130, 200, 0);
                  wave_delay = 0x46;
                } else if (outer == 1) {
                  for (int k = 1; k <= 5; k++) spawnwall((seed + k) % 6, 4000, 200, 0);
                  wave_delay = 0x3c;
                } else if (outer == 2) {
                  spawnwall(seed % 6, 4000, 200, 0);
                  spawnwall((seed + 2) % 6, 4000, 200, 0);
                  spawnwall((seed + 4) % 6, 4000, 200, 0);
                  spawnwall(seed % 6, 0x1130, 200, 0);
                  spawnwall((seed + 2) % 6, 0x1130, 200, 0);
                  spawnwall((seed + 4) % 6, 0x1130, 200, 0);
                  wave_delay = 0x3c;
                } else {
                  spawnwall(seed % 6, 4000, 200, 0);
                  spawnwall((seed + 1) % 6, 4000, 200, 0);
                  spawnwall((seed + 2) % 6, 4000, 200, 0);
                  spawnwall((seed + 4) % 6, 4000, 200, 0);
                  wave_delay = 0x3c;
                }
                wave_delay = (wave_delay * 0x14) / field_2878;
                return;
              }
              // goto-only tail below: still targeted by other (not-yet-cleaned)
              // waves' generic "resolve slot, spawn last rotation side" idiom
              // (byte-identical epilogue shared across many wave branches).
              if (iVar3 == 0) {
LAB_0042b2b0:
                enemy_count = 1;
              }
              else {
                iVar2 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    iVar7 = iVar4;
                    if (enemies[(long)iVar4].active == 0) {
                      iVar7 = iVar3;
                      iVar2 = iVar4;
                    }
                    iVar4 = iVar7 + 1;
                  } while (iVar4 < iVar3);
LAB_0042b284:
                }
                if (!(iVar2 != -1)) {
LAB_0042bc1a:
                  iVar2 = iVar3;
                  enemy_count = iVar2 + 1;
                }
              }
              pgVar5 = &enemies[(long)iVar2];
              pgVar5->field0 = iVar1;
              pgVar5->distance = 0x1130;
              pgVar5->width = 200;
              pgVar5->fieldc = 0;
              pgVar5->active = 1;
              wave_delay = 0x46;
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
LAB_0042bc28:
              iVar2 = iVar3;
              enemy_count = iVar2 + 1;
LAB_0041b378:
              lVar9 = (long)iVar2;
            }
            else {
              if (param_1 < 0xca) {
                fVar11 = (float)ofRandom(6.0f);
                iVar2 = (int)fVar11;
                wave_pattern_seed = iVar2;
                if (iVar2 == 0) {
                  iVar2 = enemy_count;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    if (0 < iVar2) {
                      iVar1 = 0;
                      do {
                        if (enemies[(long)iVar1].active == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar1 = iVar2 + 1;
                      lVar9 = (long)iVar2;
                      enemy_count = iVar1;
                    }
                  }
                  enemies[lVar9].field0 = 0;
                  enemies[lVar9].distance = 4000;
                  enemies[lVar9].width = 400;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar1 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (enemies[(long)iVar2].active == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar2 = iVar1 + 1;
                      lVar9 = (long)iVar1;
                      enemy_count = iVar2;
                    }
                  }
                  enemies[lVar9].field0 = 2;
                  enemies[lVar9].distance = 4000;
                  enemies[lVar9].width = 400;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    iVar1 = iVar2;
                  }
                  else {
                    iVar1 = -1;
                    iVar3 = 0;
                    if (0 < iVar2) {
                      do {
                        iVar4 = iVar3;
                        if (enemies[(long)iVar3].active == 0) {
                          iVar4 = iVar2;
                          iVar1 = iVar3;
                        }
                        iVar3 = iVar4 + 1;
                      } while (iVar3 < iVar2);
                    }
                    if (!(iVar1 != -1)) {
                      enemy_count = iVar2 + 1;
                      iVar1 = iVar2;
                    }
                  }
                  pgVar5 = &enemies[(long)iVar1];
                  pgVar5->field0 = 4;
                }
                else {
                  if (iVar2 != 1) {
                    if (iVar2 != 2) {
                      if (iVar2 != 3) {
                        if (iVar2 == 4) {
                          iVar2 = enemy_count;
                          if (iVar2 == 0) {
                            enemy_count = 1;
                            iVar1 = 1;
                            iVar3 = iVar2;
                          }
                          else {
                            iVar3 = -1;
                            iVar1 = 0;
                            if (0 < iVar2) {
                              do {
                                iVar4 = iVar1;
                                if (enemies[(long)iVar1].active == 0) {
                                  iVar4 = iVar2;
                                  iVar3 = iVar1;
                                }
                                iVar1 = iVar4 + 1;
                              } while (iVar1 < iVar2);
                              iVar1 = iVar2;
                            }
                            if (!(iVar3 != -1)) {
                              enemy_count = iVar2 + 1;
                              iVar1 = iVar2 + 1;
                              iVar3 = iVar2;
                            }
                          }
                          enemies[(long)iVar3].field0 = 1;
                          enemies[(long)iVar3].distance = 4000;
                          enemies[(long)iVar3].width = 200;
                          enemies[(long)iVar3].fieldc = 0;
                          enemies[(long)iVar3].active = 1;
                          if (iVar1 == 0) {
                            enemy_count = 1;
                            iVar2 = 1;
                            iVar3 = iVar1;
                          }
                          else {
                            iVar3 = -1;
                            iVar2 = 0;
                            if (0 < iVar1) {
                              do {
                                iVar4 = iVar2;
                                if (enemies[(long)iVar2].active == 0) {
                                  iVar4 = iVar1;
                                  iVar3 = iVar2;
                                }
                                iVar2 = iVar4 + 1;
                              } while (iVar2 < iVar1);
                              iVar2 = iVar1;
                            }
                            if (!(iVar3 != -1)) {
                              enemy_count = iVar1 + 1;
                              iVar2 = iVar1 + 1;
                              iVar3 = iVar1;
                            }
                          }
                          enemies[(long)iVar3].field0 = 2;
                          enemies[(long)iVar3].distance = 4000;
                          enemies[(long)iVar3].width = 200;
                          enemies[(long)iVar3].fieldc = 0;
                          enemies[(long)iVar3].active = 1;
                          if (iVar2 == 0) {
                            enemy_count = 1;
                            iVar1 = 1;
                            iVar3 = iVar2;
                          }
                          else {
                            iVar3 = -1;
                            iVar1 = 0;
                            if (0 < iVar2) {
                              do {
                                iVar4 = iVar1;
                                if (enemies[(long)iVar1].active == 0) {
                                  iVar4 = iVar2;
                                  iVar3 = iVar1;
                                }
                                iVar1 = iVar4 + 1;
                              } while (iVar1 < iVar2);
                              iVar1 = iVar2;
                            }
                            if (!(iVar3 != -1)) {
                              enemy_count = iVar2 + 1;
                              iVar1 = iVar2 + 1;
                              iVar3 = iVar2;
                            }
                          }
                          enemies[(long)iVar3].field0 = 3;
                          enemies[(long)iVar3].distance = 4000;
                          enemies[(long)iVar3].width = 200;
                          enemies[(long)iVar3].fieldc = 0;
                          enemies[(long)iVar3].active = 1;
                          if (iVar1 == 0) {
                            enemy_count = 1;
                            iVar2 = 1;
                            iVar3 = iVar1;
                          }
                          else {
                            iVar3 = -1;
                            iVar2 = 0;
                            if (0 < iVar1) {
                              do {
                                iVar4 = iVar2;
                                if (enemies[(long)iVar2].active == 0) {
                                  iVar4 = iVar1;
                                  iVar3 = iVar2;
                                }
                                iVar2 = iVar4 + 1;
                              } while (iVar2 < iVar1);
                              iVar2 = iVar1;
                            }
                            if (!(iVar3 != -1)) {
                              enemy_count = iVar1 + 1;
                              iVar2 = iVar1 + 1;
                              iVar3 = iVar1;
                            }
                          }
                          enemies[(long)iVar3].field0 = 4;
                          enemies[(long)iVar3].distance = 4000;
                          enemies[(long)iVar3].width = 200;
                          enemies[(long)iVar3].fieldc = 0;
                          enemies[(long)iVar3].active = 1;
                          iVar1 = iVar2;
                          if (iVar2 == 0) goto LAB_0042ae6c;
                          iVar1 = -1;
                          iVar3 = 0;
                          if (0 < iVar2) {
                            do {
                              iVar4 = iVar3;
                              if (enemies[(long)iVar3].active == 0) {
                                iVar4 = iVar2;
                                iVar1 = iVar3;
                              }
                              iVar3 = iVar4 + 1;
                            } while (iVar3 < iVar2);
                            goto LAB_0042a98c;
                          }
                          goto LAB_0042d8cb;
                        }
                        if (iVar2 != 5) {
                          wave_delay = (wave_delay * 0x14) / field_2878;
                          return;
                        }
                        fVar11 = (float)ofRandom(6.0f);
                        iVar1 = (int)fVar11;
                        wave_pattern_seed = iVar1;
                        iVar2 = enemy_count;
                        if (iVar2 == 0) {
                          enemy_count = 1;
                          iVar3 = 1;
                          iVar4 = iVar2;
                        }
                        else {
                          iVar4 = -1;
                          iVar3 = 0;
                          if (0 < iVar2) {
                            do {
                              iVar7 = iVar3;
                              if (enemies[(long)iVar3].active == 0) {
                                iVar7 = iVar2;
                                iVar4 = iVar3;
                              }
                              iVar3 = iVar7 + 1;
                            } while (iVar3 < iVar2);
                            iVar3 = iVar2;
                          }
                          if (!(iVar4 != -1)) {
                            enemy_count = iVar2 + 1;
                            iVar3 = iVar2 + 1;
                            iVar4 = iVar2;
                          }
                        }
                        enemies[(long)iVar4].field0 = iVar1 % 6;
                        enemies[(long)iVar4].distance = 4000;
                        enemies[(long)iVar4].width = 200;
                        enemies[(long)iVar4].fieldc = 0;
                        enemies[(long)iVar4].active = 1;
                        if (iVar3 == 0) {
                          enemy_count = 1;
                          iVar2 = 1;
                          iVar4 = iVar3;
                        }
                        else {
                          iVar4 = -1;
                          iVar2 = 0;
                          if (0 < iVar3) {
                            do {
                              iVar7 = iVar2;
                              if (enemies[(long)iVar2].active == 0) {
                                iVar7 = iVar3;
                                iVar4 = iVar2;
                              }
                              iVar2 = iVar7 + 1;
                            } while (iVar2 < iVar3);
                            iVar2 = iVar3;
                          }
                          if (!(iVar4 != -1)) {
                            enemy_count = iVar3 + 1;
                            iVar2 = iVar3 + 1;
                            iVar4 = iVar3;
                          }
                        }
                        enemies[(long)iVar4].field0 = (iVar1 + 1) % 6;
                        enemies[(long)iVar4].distance = 4000;
                        enemies[(long)iVar4].width = 200;
                        enemies[(long)iVar4].fieldc = 0;
                        enemies[(long)iVar4].active = 1;
                        if (iVar2 == 0) {
                          enemy_count = 1;
                          iVar3 = 1;
                          iVar4 = iVar2;
                        }
                        else {
                          iVar4 = -1;
                          iVar3 = 0;
                          if (0 < iVar2) {
                            do {
                              iVar7 = iVar3;
                              if (enemies[(long)iVar3].active == 0) {
                                iVar7 = iVar2;
                                iVar4 = iVar3;
                              }
                              iVar3 = iVar7 + 1;
                            } while (iVar3 < iVar2);
                            iVar3 = iVar2;
                          }
                          if (!(iVar4 != -1)) {
                            enemy_count = iVar2 + 1;
                            iVar3 = iVar2 + 1;
                            iVar4 = iVar2;
                          }
                        }
                        enemies[(long)iVar4].field0 = (iVar1 + 2) % 6;
                        enemies[(long)iVar4].distance = 4000;
                        enemies[(long)iVar4].width = 200;
                        enemies[(long)iVar4].fieldc = 0;
                        enemies[(long)iVar4].active = 1;
                        if (iVar3 == 0) {
                          enemy_count = 1;
                          iVar2 = 1;
                          iVar4 = iVar3;
                        }
                        else {
                          iVar4 = -1;
                          iVar2 = 0;
                          if (0 < iVar3) {
                            do {
                              iVar7 = iVar2;
                              if (enemies[(long)iVar2].active == 0) {
                                iVar7 = iVar3;
                                iVar4 = iVar2;
                              }
                              iVar2 = iVar7 + 1;
                            } while (iVar2 < iVar3);
                            iVar2 = iVar3;
                          }
                          if (!(iVar4 != -1)) {
                            enemy_count = iVar3 + 1;
                            iVar2 = iVar3 + 1;
                            iVar4 = iVar3;
                          }
                        }
                        enemies[(long)iVar4].field0 = (iVar1 + 4) % 6;
                        enemies[(long)iVar4].distance = 4000;
                        enemies[(long)iVar4].width = 200;
                        enemies[(long)iVar4].fieldc = 0;
                        enemies[(long)iVar4].active = 1;
                        iVar1 = (iVar1 + 5) % 6;
                        if (iVar2 == 0) {
                          enemy_count = 1;
                          iVar3 = iVar2;
                        }
                        else {
                          iVar3 = -1;
                          iVar4 = 0;
                          if (0 < iVar2) {
                            do {
                              iVar7 = iVar4;
                              if (enemies[(long)iVar4].active == 0) {
                                iVar7 = iVar2;
                                iVar3 = iVar4;
                              }
                              iVar4 = iVar7 + 1;
                            } while (iVar4 < iVar2);
                          }
                          if (!(iVar3 != -1)) {
                            enemy_count = iVar2 + 1;
                            iVar3 = iVar2;
                          }
                        }
                        lVar9 = (long)iVar3;
                        goto LAB_0041b383;
                      }
                      iVar2 = enemy_count;
                      if (iVar2 == 0) {
                        enemy_count = 1;
                        iVar1 = 1;
                        iVar3 = iVar2;
                      }
                      else {
                        iVar3 = -1;
                        iVar1 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar4 = iVar1;
                            if (enemies[(long)iVar1].active == 0) {
                              iVar4 = iVar2;
                              iVar3 = iVar1;
                            }
                            iVar1 = iVar4 + 1;
                          } while (iVar1 < iVar2);
                          iVar1 = iVar2;
                        }
                        if (!(iVar3 != -1)) {
                          enemy_count = iVar2 + 1;
                          iVar1 = iVar2 + 1;
                          iVar3 = iVar2;
                        }
                      }
                      enemies[(long)iVar3].field0 = 0;
                      enemies[(long)iVar3].distance = 4000;
                      enemies[(long)iVar3].width = 200;
                      enemies[(long)iVar3].fieldc = 0;
                      enemies[(long)iVar3].active = 1;
                      if (iVar1 == 0) {
                        enemy_count = 1;
                        iVar2 = 1;
                        iVar3 = iVar1;
                      }
                      else {
                        iVar3 = -1;
                        iVar2 = 0;
                        if (0 < iVar1) {
                          do {
                            iVar4 = iVar2;
                            if (enemies[(long)iVar2].active == 0) {
                              iVar4 = iVar1;
                              iVar3 = iVar2;
                            }
                            iVar2 = iVar4 + 1;
                          } while (iVar2 < iVar1);
                          iVar2 = iVar1;
                        }
                        if (!(iVar3 != -1)) {
                          enemy_count = iVar1 + 1;
                          iVar2 = iVar1 + 1;
                          iVar3 = iVar1;
                        }
                      }
                      enemies[(long)iVar3].field0 = 1;
                      enemies[(long)iVar3].distance = 4000;
                      enemies[(long)iVar3].width = 200;
                      enemies[(long)iVar3].fieldc = 0;
                      enemies[(long)iVar3].active = 1;
                      if (iVar2 == 0) {
                        enemy_count = 1;
                        iVar1 = 1;
                        iVar3 = iVar2;
                      }
                      else {
                        iVar3 = -1;
                        iVar1 = 0;
                        if (0 < iVar2) {
                          do {
                            iVar4 = iVar1;
                            if (enemies[(long)iVar1].active == 0) {
                              iVar4 = iVar2;
                              iVar3 = iVar1;
                            }
                            iVar1 = iVar4 + 1;
                          } while (iVar1 < iVar2);
                          iVar1 = iVar2;
                        }
                        if (!(iVar3 != -1)) {
                          enemy_count = iVar2 + 1;
                          iVar1 = iVar2 + 1;
                          iVar3 = iVar2;
                        }
                      }
                      enemies[(long)iVar3].field0 = 2;
                      enemies[(long)iVar3].distance = 4000;
                      enemies[(long)iVar3].width = 200;
                      enemies[(long)iVar3].fieldc = 0;
                      enemies[(long)iVar3].active = 1;
                      if (iVar1 == 0) {
                        enemy_count = 1;
                        iVar2 = 1;
                        iVar3 = iVar1;
                      }
                      else {
                        iVar3 = -1;
                        iVar2 = 0;
                        if (0 < iVar1) {
                          do {
                            iVar4 = iVar2;
                            if (enemies[(long)iVar2].active == 0) {
                              iVar4 = iVar1;
                              iVar3 = iVar2;
                            }
                            iVar2 = iVar4 + 1;
                          } while (iVar2 < iVar1);
                          iVar2 = iVar1;
                        }
                        if (!(iVar3 != -1)) {
                          enemy_count = iVar1 + 1;
                          iVar2 = iVar1 + 1;
                          iVar3 = iVar1;
                        }
                      }
                      enemies[(long)iVar3].field0 = 4;
                      enemies[(long)iVar3].distance = 4000;
                      enemies[(long)iVar3].width = 200;
                      enemies[(long)iVar3].fieldc = 0;
                      enemies[(long)iVar3].active = 1;
                      iVar1 = iVar2;
                      if (iVar2 == 0) goto LAB_0042ae6c;
                      iVar1 = -1;
                      iVar3 = 0;
                      if (iVar2 < 1) goto LAB_0042d8cb;
                      do {
                        iVar4 = iVar3;
                        if (enemies[(long)iVar3].active == 0) {
                          iVar4 = iVar2;
                          iVar1 = iVar3;
                        }
                        iVar3 = iVar4 + 1;
                      } while (iVar3 < iVar2);
                      goto LAB_0042a98c;
                    }
                    iVar2 = enemy_count;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      iVar1 = 1;
                      iVar3 = iVar2;
                    }
                    else {
                      iVar3 = -1;
                      iVar1 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar4 = iVar1;
                          if (enemies[(long)iVar1].active == 0) {
                            iVar4 = iVar2;
                            iVar3 = iVar1;
                          }
                          iVar1 = iVar4 + 1;
                        } while (iVar1 < iVar2);
                        iVar1 = iVar2;
                      }
                      if (!(iVar3 != -1)) {
                        enemy_count = iVar2 + 1;
                        iVar1 = iVar2 + 1;
                        iVar3 = iVar2;
                      }
                    }
                    enemies[(long)iVar3].field0 = 1;
                    enemies[(long)iVar3].distance = 4000;
                    enemies[(long)iVar3].width = 200;
                    enemies[(long)iVar3].fieldc = 0;
                    enemies[(long)iVar3].active = 1;
                    if (iVar1 == 0) {
                      enemy_count = 1;
                      iVar2 = 1;
                      iVar3 = iVar1;
                    }
                    else {
                      iVar3 = -1;
                      iVar2 = 0;
                      if (0 < iVar1) {
                        do {
                          iVar4 = iVar2;
                          if (enemies[(long)iVar2].active == 0) {
                            iVar4 = iVar1;
                            iVar3 = iVar2;
                          }
                          iVar2 = iVar4 + 1;
                        } while (iVar2 < iVar1);
                        iVar2 = iVar1;
                      }
                      if (!(iVar3 != -1)) {
                        enemy_count = iVar1 + 1;
                        iVar2 = iVar1 + 1;
                        iVar3 = iVar1;
                      }
                    }
                    enemies[(long)iVar3].field0 = 2;
                    enemies[(long)iVar3].distance = 4000;
                    enemies[(long)iVar3].width = 200;
                    enemies[(long)iVar3].fieldc = 0;
                    enemies[(long)iVar3].active = 1;
                    if (iVar2 == 0) {
                      enemy_count = 1;
                      iVar1 = 1;
                      iVar3 = iVar2;
                    }
                    else {
                      iVar3 = -1;
                      iVar1 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar4 = iVar1;
                          if (enemies[(long)iVar1].active == 0) {
                            iVar4 = iVar2;
                            iVar3 = iVar1;
                          }
                          iVar1 = iVar4 + 1;
                        } while (iVar1 < iVar2);
                        iVar1 = iVar2;
                      }
                      if (!(iVar3 != -1)) {
                        enemy_count = iVar2 + 1;
                        iVar1 = iVar2 + 1;
                        iVar3 = iVar2;
                      }
                    }
                    enemies[(long)iVar3].field0 = 3;
                    enemies[(long)iVar3].distance = 4000;
                    enemies[(long)iVar3].width = 200;
                    enemies[(long)iVar3].fieldc = 0;
                    enemies[(long)iVar3].active = 1;
                    if (iVar1 == 0) {
                      enemy_count = 1;
                      iVar2 = 1;
                      iVar3 = iVar1;
                    }
                    else {
                      iVar3 = -1;
                      iVar2 = 0;
                      if (0 < iVar1) {
                        do {
                          iVar4 = iVar2;
                          if (enemies[(long)iVar2].active == 0) {
                            iVar4 = iVar1;
                            iVar3 = iVar2;
                          }
                          iVar2 = iVar4 + 1;
                        } while (iVar2 < iVar1);
                        iVar2 = iVar1;
                      }
                      if (!(iVar3 != -1)) {
                        enemy_count = iVar1 + 1;
                        iVar2 = iVar1 + 1;
                        iVar3 = iVar1;
                      }
                    }
                    enemies[(long)iVar3].field0 = 4;
                    enemies[(long)iVar3].distance = 4000;
                    enemies[(long)iVar3].width = 200;
                    enemies[(long)iVar3].fieldc = 0;
                    enemies[(long)iVar3].active = 1;
                    iVar1 = iVar2;
                    if (iVar2 != 0) {
                      iVar1 = -1;
                      iVar3 = 0;
                      if (0 < iVar2) {
                        do {
                          iVar4 = iVar3;
                          if (enemies[(long)iVar3].active == 0) {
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
                  iVar2 = enemy_count;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar1 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (enemies[(long)iVar1].active == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                      iVar1 = iVar2;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar1 = iVar2 + 1;
                      lVar9 = (long)iVar2;
                      enemy_count = iVar1;
                    }
                  }
                  enemies[lVar9].field0 = 1;
                  enemies[lVar9].distance = 4000;
                  enemies[lVar9].width = 400;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar1 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                    iVar2 = 1;
                  }
                  else {
                    lVar9 = -1;
                    iVar2 = 0;
                    if (0 < iVar1) {
                      do {
                        if (enemies[(long)iVar2].active == 0) {
                          lVar9 = (long)iVar2;
                          iVar2 = iVar1;
                        }
                        iVar2 = iVar2 + 1;
                      } while (iVar2 < iVar1);
                      iVar2 = iVar1;
                    }
                    if (!((int)lVar9 != -1)) {
                      iVar2 = iVar1 + 1;
                      lVar9 = (long)iVar1;
                      enemy_count = iVar2;
                    }
                  }
                  enemies[lVar9].field0 = 3;
                  enemies[lVar9].distance = 4000;
                  enemies[lVar9].width = 400;
                  enemies[lVar9].fieldc = 0;
                  enemies[lVar9].active = 1;
                  if (iVar2 == 0) {
                    enemy_count = 1;
                    lVar9 = 0;
                  }
                  else {
                    lVar9 = -1;
                    iVar1 = 0;
                    if (0 < iVar2) {
                      do {
                        if (enemies[(long)iVar1].active == 0) {
                          lVar9 = (long)iVar1;
                          iVar1 = iVar2;
                        }
                        iVar1 = iVar1 + 1;
                      } while (iVar1 < iVar2);
                    }
                    if (!((int)lVar9 != -1)) {
                      lVar9 = (long)iVar2;
                      enemy_count = iVar2 + 1;
                    }
                  }
                  pgVar5 = &enemies[lVar9];
                  pgVar5->field0 = 5;
                }
                pgVar5->distance = 4000;
                pgVar5->width = 400;
                pgVar5->fieldc = 0;
                pgVar5->active = 1;
                wave_delay = 0x3c;
                wave_delay = (wave_delay * 0x14) / field_2878;
                return;
              }
              if (param_1 != 0xcd) {
                if (param_1 == 300) {
                  int variant = (int)ofRandom(5.0f);
                  wave_pattern_seed = variant;
                  int seed = (int)ofRandom(5.0f);
                  wave_pattern_seed = seed;
                  if (variant == 0) {
                    spawnwall(seed, 4000, 200, 0);
                    spawnwall(seed, 0x1130, 200, 0);
                    spawnwall((seed + 3) % 5, 4000, 200, 0);
                    spawnwall((seed + 3) % 5, 0x1130, 200, 0);
                    wave_delay = 0x46;
                  } else if (variant == 1) {
                    spawnwall((seed + 1) % 5, 4000, 200, 0);
                    spawnwall((seed + 2) % 5, 4000, 200, 0);
                    spawnwall((seed + 3) % 5, 4000, 200, 0);
                    spawnwall((seed + 4) % 5, 4000, 200, 0);
                    wave_delay = 0x3c;
                  } else if (variant == 2) {
                    spawnwall(seed % 5, 4000, 200, 0);
                    spawnwall((seed + 2) % 5, 4000, 200, 0);
                    spawnwall((seed + 4) % 5, 4000, 200, 0);
                    spawnwall(seed % 5, 0x1130, 200, 0);
                    spawnwall((seed + 2) % 5, 0x1130, 200, 0);
                    spawnwall((seed + 4) % 5, 0x1130, 200, 0);
                    wave_delay = 0x3c;
                  } else if (variant == 3) {
                    spawnwall(seed % 5, 4000, 200, 0);
                    spawnwall((seed + 1) % 5, 4000, 200, 0);
                    spawnwall((seed + 2) % 5, 4000, 200, 0);
                    spawnwall((seed + 4) % 5, 4000, 200, 0);
                    wave_delay = 0x3c;
                  } else {
                    // ring 0 and 2 skip (seed+3)%5; ring 1 skips seed%5 (NOT a
                    // shift of the other rings' pattern -- verified vs source).
                    static const int kOffsets[3][4] = {{0,1,2,4},{1,2,3,4},{0,1,2,4}};
                    for (int ring = 0; ring < 3; ring++) {
                      int dist = 4000 + ring * 1000;
                      for (int k = 0; k < 4; k++)
                        spawnwall((seed + kOffsets[ring][k]) % 5, dist, 200, 0);
                    }
                    wave_delay = 0xa0;
                  }
                  wave_delay = (wave_delay * 0x14) / field_2878;
                  return;
                }
              }
              {
                int outer = (int)ofRandom(2.0f);
                wave_pattern_seed = outer;
                int seed = (int)ofRandom(6.0f);
                wave_pattern_seed = seed;
                if (outer == 0) {
                  spawnwall(seed % 6, 4000, 200, 0);
                  spawnwall((seed + 3) % 6, 4000, 200, 0);
                } else {
                  spawnwall(seed % 6, 4000, 200, 0);
                  spawnwall((seed + 1) % 6, 4000, 200, 0);
                  spawnwall((seed + 2) % 6, 4000, 200, 0);
                }
                wave_delay = 0x3c;
                wave_delay = (wave_delay * 0x14) / field_2878;
                return;
              }
              // dead code below (early return above always fires first) —
              // kept verbatim: other (not-yet-cleaned) waves goto into its
              // LAB_0041b36c / LAB_0041b383 labels (shared slot-resolution idiom).
              fVar11 = (float)ofRandom(2.0f);
              iVar2 = (int)fVar11;
              wave_pattern_seed = iVar2;
              if (iVar2 == 0) {
                fVar11 = (float)ofRandom(6.0f);
                iVar1 = (int)fVar11;
                iVar2 = enemy_count;
                wave_pattern_seed = iVar1;
                if (iVar2 == 0) {
                  enemy_count = 1;
                  lVar9 = 0;
                  iVar3 = 1;
                }
                else {
                  lVar9 = -1;
                  iVar3 = 0;
                  if (0 < iVar2) {
                    do {
                      if (enemies[(long)iVar3].active == 0) {
                        lVar9 = (long)iVar3;
                        iVar3 = iVar2;
                      }
                      iVar3 = iVar3 + 1;
                    } while (iVar3 < iVar2);
                    iVar3 = iVar2;
                  }
                  if (!((int)lVar9 != -1)) {
                    iVar3 = iVar2 + 1;
                    lVar9 = (long)iVar2;
                    enemy_count = iVar3;
                  }
                }
                enemies[lVar9].field0 = iVar1 % 6;
                enemies[lVar9].distance = 4000;
                enemies[lVar9].width = 200;
                enemies[lVar9].fieldc = 0;
                enemies[lVar9].active = 1;
                iVar1 = (iVar1 + 3) % 6;
                iVar2 = iVar3;
                if (iVar3 == 0) {
                  enemy_count = 1;
                  goto LAB_0041b378;
                }
                iVar2 = -1;
                iVar4 = 0;
                if (iVar3 < 1) goto LAB_0042bc28;
                do {
                  iVar7 = iVar4;
                  if (enemies[(long)iVar4].active == 0) {
                    iVar7 = iVar3;
                    iVar2 = iVar4;
                  }
                  iVar4 = iVar7 + 1;
                } while (iVar4 < iVar3);
LAB_0041b36c:
                if (iVar2 == -1) goto LAB_0042bc28;
                goto LAB_0041b378;
              }
              if (iVar2 != 1) {
                wave_delay = (wave_delay * 0x14) / field_2878;
                return;
              }
              fVar11 = (float)ofRandom(6.0f);
              iVar1 = (int)fVar11;
              iVar2 = enemy_count;
              wave_pattern_seed = iVar1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1 % 6;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar2].active == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar2 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar2;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 1) % 6;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar1 = (iVar1 + 2) % 6;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  if ((int)lVar9 != -1) goto LAB_0041b383;
                }
                lVar9 = (long)iVar2;
                enemy_count = iVar2 + 1;
              }
            }
LAB_0041b383:
            pgVar5 = &enemies[lVar9];
            pgVar5->field0 = iVar1;
          }
          pgVar5->distance = 4000;
          pgVar5->width = 200;
          pgVar5->fieldc = 0;
          pgVar5->active = 1;
          wave_delay = 0x3c;
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        if (param_1 == 0x1f6) {
          fVar11 = (float)ofRandom(3.0f);
          iVar1 = (int)fVar11;
          iVar2 = enemy_count;
          wave_pattern_seed = iVar1;
          spawnwall(iVar1 % 3, 4000, 0xc80, 0);
          iVar2 = (iVar1 + 1) % 3;
          spawnwall(iVar2, 4000, 200, 0);
          iVar1 = (iVar1 + 2) % 3;
          spawnwall(iVar1, 0x11f8, 200, 0);
          spawnwall(iVar2, 0x1450, 200, 0);
          spawnwall(iVar1, 0x16a8, 200, 0);
          spawnwall(iVar2, 0x1900, 200, 0);
          spawnwall(iVar1, 7000, 200, 0);
          wave_delay = 300;
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        if (0x1f6 < param_1) {
          if (param_1 == 0x259) {
            iVar2 = enemy_count;
            spawnwall(0, 4000, 100, 0);
            spawnwall(0, 0x1036, 100, 0);
            spawnwall(0, 0x10cc, 100, 0);
            spawnwall(0, 0x1162, 100, 0);
            spawnwall(0, 0x11f8, 100, 0);
            spawnwall(0, 0x128e, 100, 0);
            spawnwall(0, 0x1324, 100, 0);
            spawnwall(0, 0x13ba, 100, 0);
            spawnwall(0, 0x1450, 100, 0);
            spawnwall(0, 0x14e6, 100, 0);
            spawnwall(3, 4000, 100, 0);
            spawnwall(3, 0x1036, 100, 0);
            spawnwall(3, 0x10cc, 100, 0);
            spawnwall(3, 0x1162, 100, 0);
            spawnwall(3, 0x11f8, 100, 0);
            spawnwall(3, 0x128e, 100, 0);
            spawnwall(3, 0x1324, 100, 0);
            spawnwall(3, 0x13ba, 100, 0);
            spawnwall(3, 0x1450, 100, 0);
            spawnwall(3, 0x14e6, 100, 0);
            wave_delay = 0x78;
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          if (0x259 < param_1) {
            if (param_1 == 1000) {
              iVar2 = enemy_count;
              spawnwall(0, 4000, 5000, 0);
              spawnwall(1, 4000, 5000, 0);
              spawnwall(2, 4000, 5000, 0);
              spawnwall(3, 4000, 5000, 0);
              spawnwall(4, 4000, 5000, 0);
              spawnwall(5, 4000, 5000, 0);
              wave_delay = 0x4b0;
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            if (param_1 != 0x3e9) {
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            iVar2 = enemy_count;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 0;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 1;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 2;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
                iVar2 = iVar1;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar1 + 1;
                lVar9 = (long)iVar1;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = 3;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar1 = 1;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
                iVar1 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar1 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar1;
              }
            }
            enemies[lVar9].field0 = 4;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar1 == 0) {
              enemy_count = 1;
              lVar9 = 0;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar1) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar1;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar1);
              }
              if (!((int)lVar9 != -1)) {
                lVar9 = (long)iVar1;
                enemy_count = iVar1 + 1;
              }
            }
            enemies[lVar9].field0 = 5;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            wave_delay = 0x32;
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          if (param_1 != 600) {
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          iVar2 = enemy_count;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 400;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 400;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 4;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 400;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 400;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 400;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            iVar2 = iVar1;
          }
          else {
            iVar2 = -1;
            iVar3 = 0;
            if (0 < iVar1) {
              do {
                iVar4 = iVar3;
                if (enemies[(long)iVar3].active == 0) {
                  iVar4 = iVar1;
                  iVar2 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar1);
            }
            if (!(iVar2 != -1)) {
              enemy_count = iVar1 + 1;
              iVar2 = iVar1;
            }
          }
          pgVar5 = &enemies[(long)iVar2];
          pgVar5->field0 = 4;
          pgVar5->distance = 0x1450;
          pgVar5->width = 400;
          pgVar5->fieldc = 0;
          pgVar5->active = 1;
          wave_delay = 0x78;
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        if (param_1 == 0x197) {
          spawnwall(0x15, 4000, 1, 0);              // grow-a-side marker
          for (int ring = 0; ring < 3; ring++)
            for (int side = 0; side < 5; side++)
              spawnwall(side, 0x12c0 + ring * 0x190, 200, 0);
          wave_delay = 5;
          field_5414 = 1;
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        else {
          if (0x197 < param_1) {
            if (param_1 == 500) {
              int seed = (int)ofRandom(5.0f);
              wave_pattern_seed = seed;
              spawnwall(seed % 5, 4000, 400, 0);
              spawnwall((seed + 1) % 5, 4000, 800, 0);
              spawnwall((seed + 2) % 5, 4000, 400, 0);
              spawnwall((seed + 3) % 5, 5000, 400, 0);
              spawnwall((seed + 4) % 5, 5000, 400, 0);
              spawnwall((seed + 2) % 5, 0x1450, 400, 0);
              spawnwall(seed % 5, 0x1450, 400, 0);
              wave_delay = 0x78;
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            if (param_1 != 0x1f5) {
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            fVar11 = (float)ofRandom(100.0f);
            if ((int)fVar11 < 0x33) {
              fVar11 = (float)ofRandom(4.0f);
              iVar1 = (int)fVar11;
              iVar2 = enemy_count;
              wave_pattern_seed = iVar1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1 % 4;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar2 = (iVar1 + 3) % 4;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar4].active == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar3;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar4 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar4;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar4 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar4) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar4;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar4);
                  iVar3 = iVar4;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar4 + 1;
                  lVar9 = (long)iVar4;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 2) % 4;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar4].active == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar3;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar4 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar4;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 1) % 4;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 0x578;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar4 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar4) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar4;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar4);
                  iVar3 = iVar4;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar4 + 1;
                  lVar9 = (long)iVar4;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1 % 4;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 != 0) {
                lVar9 = -1;
                iVar1 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar1].active == 0) {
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
              enemy_count = 1;
              lVar9 = 0;
            }
            else {
              fVar11 = (float)ofRandom(4.0f);
              iVar1 = (int)fVar11;
              iVar2 = enemy_count;
              wave_pattern_seed = iVar1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1 % 4;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar2 = (iVar1 + 1) % 4;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar4].active == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar3;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar4 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar4;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar4 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar4) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar4;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar4);
                  iVar3 = iVar4;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar4 + 1;
                  lVar9 = (long)iVar4;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 2) % 4;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar4].active == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar3;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar3);
                  iVar4 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar4 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar4;
                }
              }
              enemies[lVar9].field0 = (iVar1 + 3) % 4;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 0x578;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar4 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar4) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar4;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar4);
                  iVar3 = iVar4;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar4 + 1;
                  lVar9 = (long)iVar4;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar1 % 4;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 800;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) goto LAB_0042ae30;
              lVar9 = -1;
              iVar1 = 0;
              if (iVar3 < 1) {
LAB_0042d88e:
                lVar9 = (long)iVar3;
                enemy_count = iVar3 + 1;
              }
              else {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar3;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar3);
LAB_00427655:
                if ((int)lVar9 == -1) goto LAB_0042d88e;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 0x16a8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            wave_delay = 0xa0;
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          if (param_1 != 0x196) {
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          iVar2 = enemy_count;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 0x15;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 1;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 1;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 3;
          enemies[lVar9].distance = 0x12c0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 1;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 3;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 0;
          enemies[lVar9].distance = 0x15e0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar1 = 1;
          }
          else {
            lVar9 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar1].active == 0) {
                  lVar9 = (long)iVar1;
                  iVar1 = iVar2;
                }
                iVar1 = iVar1 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar1 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar1;
            }
          }
          enemies[lVar9].field0 = 1;
          enemies[lVar9].distance = 0x15e0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar1;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar1 + 1;
              lVar9 = (long)iVar1;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = 2;
          enemies[lVar9].distance = 0x15e0;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            iVar1 = iVar2;
          }
          else {
            iVar1 = -1;
            iVar3 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar3;
                if (enemies[(long)iVar3].active == 0) {
                  iVar4 = iVar2;
                  iVar1 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar2);
            }
            if (!(iVar1 != -1)) {
              enemy_count = iVar2 + 1;
              iVar1 = iVar2;
            }
          }
          pgVar5 = &enemies[(long)iVar1];
          pgVar5->field0 = 3;
        }
        pgVar5->distance = 0x15e0;
      }
      pgVar5->width = 200;
      pgVar5->fieldc = 0;
      pgVar5->active = 1;
      wave_delay = 5;
      field_5414 = 1;
      wave_delay = (wave_delay * 0x14) / field_2878;
      return;
    }
    if (param_1 == 0x6c) {
      fVar11 = (float)ofRandom(6.0f);
      iVar3 = (int)fVar11;
      wave_pattern_seed = iVar3;
      iVar2 = enemy_count;
      iVar1 = (iVar3 + 1) % 6;
      spawnwall(iVar1, 4000, 200, 0);
      iVar2 = (iVar3 + 2) % 6;
      spawnwall(iVar2, 4000, 200, 0);
      iVar4 = (iVar3 + 3) % 6;
      spawnwall(iVar4, 4000, 200, 0);
      iVar7 = (iVar3 + 4) % 6;
      spawnwall(iVar7, 4000, 200, 0);
      iVar8 = (iVar3 + 5) % 6;
      spawnwall(iVar8, 4000, 200, 0);
      spawnwall(iVar3 % 6, 0x12c0, 0x960, 0);
      spawnwall(iVar1, 0x12c0, 600, 0);
      spawnwall(iVar2, 5000, 400, 0);
      spawnwall(iVar7, 5000, 400, 0);
      spawnwall(iVar8, 0x12c0, 600, 0);
      spawnwall(iVar2, 6000, 400, 0);
      spawnwall(iVar4, 0x16a8, 1000, 0);
      spawnwall(iVar7, 6000, 400, 0);
      spawnwall(iVar1, 0x1a90, 400, 0);
      spawnwall(iVar8, 0x1a90, 400, 0);
      wave_delay = 200;
      wave_delay = (wave_delay * 0x14) / field_2878;
      return;
    }
    if (param_1 < 0x6d) {
      if (param_1 == 0x67) {
        visual_pulse_trigger = 1;
        addenemy(0x16,-1000,1,0);
        fVar11 = (float)ofRandom(6.0f);
        wave_pattern_seed = (int)fVar11;
        addenemy((int)fVar11 % 6,0,0xdc0,0);
        addenemy((wave_pattern_seed + 3) % 6,0,0xdc0,0);
        addenemy((wave_pattern_seed + 1) % 6,0,300,0);
        addenemy((wave_pattern_seed + 2) % 6,800,300,0);
        addenemy((wave_pattern_seed + 1) % 6,0x640,300,0);
        addenemy((wave_pattern_seed + 2) % 6,0x960,300,0);
        addenemy((wave_pattern_seed + 1) % 6,0xc80,300,0);
        addenemy((wave_pattern_seed + 4) % 6,0,300,0);
        addenemy((wave_pattern_seed + 5) % 6,800,300,0);
        addenemy((wave_pattern_seed + 4) % 6,0x640,300,0);
        addenemy((wave_pattern_seed + 5) % 6,0x960,300,0);
        addenemy((wave_pattern_seed + 4) % 6,0xc80,300,0);
        wave_delay = 0xf0;
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      if (param_1 < 0x68) {
        if (param_1 == 100) {
          fVar11 = (float)ofRandom(6.0f);
          wave_pattern_seed = (int)fVar11;
          addenemy((int)fVar11 % 6,-1000,200,0);
          addenemy((wave_pattern_seed + 2) % 6,-1000,200,0);
          addenemy((wave_pattern_seed + 4) % 6,-1000,200,0);
          fVar11 = (float)ofRandom(6.0f);
          wave_pattern_seed = (int)fVar11;
          addenemy((int)fVar11 % 6,-2000,200,0);
          addenemy((wave_pattern_seed + 3) % 6,-2000,200,0);
          wave_delay = 0x32;
        }
        else if (param_1 < 0x65) {
          if (param_1 == 0) {
            fVar11 = (float)ofRandom(6.0f);
            wave_pattern_seed = (int)fVar11;
            addenemy(((int)fVar11 + 5) % 6,0,200,0);
            addenemy((wave_pattern_seed + 4) % 6,0,200,0);
            addenemy((wave_pattern_seed + 3) % 6,0,200,0);
            addenemy((wave_pattern_seed + 2) % 6,0,200,0);
            addenemy((wave_pattern_seed + 1) % 6,0,200,0);
            addenemy(wave_pattern_seed % 6,600,200,0);
            addenemy((wave_pattern_seed + 5) % 6,600,200,0);
            addenemy((wave_pattern_seed + 4) % 6,600,200,0);
            addenemy((wave_pattern_seed + 3) % 6,600,200,0);
            addenemy((wave_pattern_seed + 2) % 6,600,200,0);
            addenemy((wave_pattern_seed + 1) % 6,0x4b0,200,0);
            addenemy(wave_pattern_seed % 6,0x4b0,200,0);
            addenemy((wave_pattern_seed + 5) % 6,0x4b0,200,0);
            addenemy((wave_pattern_seed + 4) % 6,0x4b0,200,0);
            addenemy((wave_pattern_seed + 3) % 6,0x4b0,200,0);
            addenemy((wave_pattern_seed + 2) % 6,0x708,200,0);
            addenemy((wave_pattern_seed + 1) % 6,0x708,200,0);
            addenemy(wave_pattern_seed % 6,0x708,200,0);
            addenemy((wave_pattern_seed + 5) % 6,0x708,200,0);
            addenemy((wave_pattern_seed + 4) % 6,0x708,200,0);
            addenemy((wave_pattern_seed + 3) % 6,0x960,200,0);
            addenemy((wave_pattern_seed + 2) % 6,0x960,200,0);
            addenemy((wave_pattern_seed + 1) % 6,0x960,200,0);
            addenemy(wave_pattern_seed % 6,0x960,200,0);
            addenemy((wave_pattern_seed + 5) % 6,0x960,200,0);
            addenemy((wave_pattern_seed + 4) % 6,3000,200,0);
            addenemy((wave_pattern_seed + 3) % 6,3000,200,0);
            addenemy((wave_pattern_seed + 2) % 6,3000,200,0);
            addenemy((wave_pattern_seed + 1) % 6,3000,200,0);
            addenemy(wave_pattern_seed % 6,3000,200,0);
            wave_delay = 200;
          }
        }
        else if (param_1 == 0x65) {
          fVar11 = (float)ofRandom(6.0f);
          wave_pattern_seed = (int)fVar11;
          addenemy((int)fVar11 % 6,0,200,0);
          addenemy((wave_pattern_seed + 1) % 6,0,200,0);
          addenemy((wave_pattern_seed + 2) % 6,0,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0,200,0);
          addenemy((wave_pattern_seed + 5) % 6,0,200,0);
          addenemy((wave_pattern_seed + 3) % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 5) % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 7) % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 8) % 6,0x4b0,200,0);
          addenemy(wave_pattern_seed % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 1) % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 2) % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 5) % 6,0x960,200,0);
          wave_delay = 200;
        }
        else if (param_1 == 0x66) {
          fVar11 = (float)ofRandom(6.0f);
          wave_pattern_seed = (int)fVar11;
          addenemy((int)fVar11 % 6,0,200,0);
          addenemy((wave_pattern_seed + 2) % 6,0,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0,200,0);
          addenemy((wave_pattern_seed + 1) % 6,600,200,0);
          addenemy((wave_pattern_seed + 3) % 6,600,200,0);
          addenemy((wave_pattern_seed + 5) % 6,600,200,0);
          addenemy(wave_pattern_seed % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 2) % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0x4b0,200,0);
          addenemy((wave_pattern_seed + 1) % 6,0x708,200,0);
          addenemy((wave_pattern_seed + 3) % 6,0x708,200,0);
          addenemy((wave_pattern_seed + 5) % 6,0x708,200,0);
          addenemy(wave_pattern_seed % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 2) % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0x960,200,0);
          addenemy((wave_pattern_seed + 1) % 6,0xc80,400,0);
          addenemy((wave_pattern_seed + 4) % 6,0xc80,400,0);
          wave_delay = 0xdc;
        }
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      if (param_1 == 0x69) {
        fVar11 = (float)ofRandom(6.0f);
        iVar3 = (int)fVar11;
        wave_pattern_seed = iVar3;
        iVar2 = enemy_count;
        iVar1 = (iVar3 + 1) % 6;
        spawnwall(iVar1, 4000, 200, 0);
        iVar2 = (iVar3 + 2) % 6;
        spawnwall(iVar2, 4000, 400, 0);
        iVar4 = (iVar3 + 3) % 6;
        spawnwall(iVar4, 4000, 600, 0);
        iVar7 = (iVar3 + 4) % 6;
        spawnwall(iVar7, 4000, 800, 0);
        iVar8 = (iVar3 + 5) % 6;
        spawnwall(iVar8, 4000, 1000, 0);
        spawnwall(iVar3 % 6, 0x12c0, 300, 0);
        spawnwall(iVar1, 5000, 300, 0);
        spawnwall(iVar2, 0x1450, 300, 0);
        spawnwall(iVar4, 0x1518, 300, 0);
        spawnwall(iVar7, 0x15e0, 300, 0);
        spawnwall(iVar8, 0x16a8, 300, 0);
        spawnwall(iVar3 % 6, 6000, 300, 0);
        spawnwall(iVar1, 0x1838, 0x44c, 0);
        spawnwall(iVar2, 0x1900, 900, 0);
        spawnwall(iVar4, 0x19c8, 700, 0);
        spawnwall(iVar7, 0x1a90, 500, 0);
        spawnwall(iVar8, 7000, 300, 0);
        wave_delay = 300;
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      if (param_1 < 0x69) {
        visual_pulse_trigger = 1;
        addenemy(0x16,-1000,1,0);
        fVar11 = (float)ofRandom(6.0f);
        wave_pattern_seed = (int)fVar11;
        addenemy(((int)fVar11 + 1) % 6,0,200,0);
        addenemy((wave_pattern_seed + 2) % 6,0,200,0);
        addenemy((wave_pattern_seed + 3) % 6,0,200,0);
        addenemy((wave_pattern_seed + 4) % 6,0,200,0);
        addenemy((wave_pattern_seed + 5) % 6,0,0xbc2,0);
        addenemy(wave_pattern_seed % 6,0x578,200,0);
        addenemy((wave_pattern_seed + 1) % 6,0x578,200,0);
        iVar2 = wave_pattern_seed;
        iVar1 = enemy_count;
        iVar3 = (iVar2 + 2) % 6;
        if (iVar1 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar1) {
            do {
              if (enemies[(long)iVar4].active == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar1;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar1);
            iVar4 = iVar1;
          }
          if (!((int)lVar9 != -1)) {
            iVar4 = iVar1 + 1;
            lVar9 = (long)iVar1;
            enemy_count = iVar4;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x1518;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar1 = (iVar2 + 3) % 6;
        if (iVar4 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar4 + 1;
            lVar9 = (long)iVar4;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x1518;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar4].active == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar7;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar7);
            iVar4 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar4 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar4;
          }
        }
        enemies[lVar9].field0 = (iVar2 + 4) % 6;
        enemies[lVar9].distance = 0x1a90;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar4 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar4 + 1;
            lVar9 = (long)iVar4;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x1a90;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar1 = 1;
        }
        else {
          lVar9 = -1;
          iVar1 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar1].active == 0) {
                lVar9 = (long)iVar1;
                iVar1 = iVar7;
              }
              iVar1 = iVar1 + 1;
            } while (iVar1 < iVar7);
            iVar1 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar1 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar1;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x1a90;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          iVar3 = iVar1;
        }
        else {
          iVar3 = -1;
          iVar4 = 0;
          if (0 < iVar1) {
            do {
              iVar7 = iVar4;
              if (enemies[(long)iVar4].active == 0) {
                iVar7 = iVar1;
                iVar3 = iVar4;
              }
              iVar4 = iVar7 + 1;
            } while (iVar4 < iVar1);
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar1 + 1;
            iVar3 = iVar1;
          }
        }
        enemies[(long)iVar3].field0 = (iVar2 + 1) % 6;
        enemies[(long)iVar3].distance = 0x1a90;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        wave_delay = 0xf0;
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      if (param_1 == 0x6a) {
        fVar11 = (float)ofRandom(6.0f);
        iVar3 = (int)fVar11;
        wave_pattern_seed = iVar3;
        iVar2 = enemy_count;
        iVar1 = (iVar3 + 5) % 6;
        spawnwall(iVar1, 4000, 200, 0);
        iVar2 = (iVar3 + 4) % 6;
        spawnwall(iVar2, 4000, 0x15e, 0);
        iVar4 = (iVar3 + 3) % 6;
        spawnwall(iVar4, 4000, 600, 0);
        iVar7 = (iVar3 + 2) % 6;
        spawnwall(iVar7, 4000, 0x2ee, 0);
        iVar8 = (iVar3 + 1) % 6;
        spawnwall(iVar8, 4000, 900, 0);
        spawnwall(iVar3 % 6, 0x128e, 200, 0);
        spawnwall(iVar1, 0x1324, 200, 0);
        spawnwall(iVar2, 0x13ba, 200, 0);
        spawnwall(iVar4, 0x1450, 200, 0);
        spawnwall(iVar7, 0x14e6, 200, 0);
        spawnwall(iVar8, 0x157c, 200, 0);
        spawnwall(iVar3 % 6, 0x1612, 200, 0);
        spawnwall(iVar1, 0x16a8, 0x38e, 0);
        spawnwall(iVar2, 0x173e, 0x2f8, 0);
        spawnwall(iVar4, 0x17d4, 0x262, 0);
        spawnwall(iVar7, 0x186a, 0x1c2, 0);
        spawnwall(iVar8, 0x1900, 300, 0);
        wave_delay = 200;
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      if (param_1 != 0x6b) {
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      fVar11 = (float)ofRandom(6.0f);
      iVar3 = (int)fVar11;
      wave_pattern_seed = iVar3;
      iVar2 = enemy_count;
      iVar1 = (iVar3 + 1) % 6;
      if (iVar2 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar4 = 1;
      }
      else {
        lVar9 = -1;
        iVar4 = 0;
        if (0 < iVar2) {
          do {
            if (enemies[(long)iVar4].active == 0) {
              lVar9 = (long)iVar4;
              iVar4 = iVar2;
            }
            iVar4 = iVar4 + 1;
          } while (iVar4 < iVar2);
          iVar4 = iVar2;
        }
        if (!((int)lVar9 != -1)) {
          iVar4 = iVar2 + 1;
          lVar9 = (long)iVar2;
          enemy_count = iVar4;
        }
      }
      enemies[lVar9].field0 = iVar1;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar2 = (iVar3 + 2) % 6;
      if (iVar4 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar7 = 1;
      }
      else {
        lVar9 = -1;
        iVar7 = 0;
        if (0 < iVar4) {
          do {
            if (enemies[(long)iVar7].active == 0) {
              lVar9 = (long)iVar7;
              iVar7 = iVar4;
            }
            iVar7 = iVar7 + 1;
          } while (iVar7 < iVar4);
          iVar7 = iVar4;
        }
        if (!((int)lVar9 != -1)) {
          iVar7 = iVar4 + 1;
          lVar9 = (long)iVar4;
          enemy_count = iVar7;
        }
      }
      enemies[lVar9].field0 = iVar2;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 800;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar7 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar4 = 1;
      }
      else {
        lVar9 = -1;
        iVar4 = 0;
        if (0 < iVar7) {
          do {
            if (enemies[(long)iVar4].active == 0) {
              lVar9 = (long)iVar4;
              iVar4 = iVar7;
            }
            iVar4 = iVar4 + 1;
          } while (iVar4 < iVar7);
          iVar4 = iVar7;
        }
        if (!((int)lVar9 != -1)) {
          iVar4 = iVar7 + 1;
          lVar9 = (long)iVar7;
          enemy_count = iVar4;
        }
      }
      enemies[lVar9].field0 = (iVar3 + 3) % 6;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 0x578;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar7 = (iVar3 + 4) % 6;
      if (iVar4 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar8 = 1;
      }
      else {
        lVar9 = -1;
        iVar8 = 0;
        if (0 < iVar4) {
          do {
            if (enemies[(long)iVar8].active == 0) {
              lVar9 = (long)iVar8;
              iVar8 = iVar4;
            }
            iVar8 = iVar8 + 1;
          } while (iVar8 < iVar4);
          iVar8 = iVar4;
        }
        if (!((int)lVar9 != -1)) {
          iVar8 = iVar4 + 1;
          lVar9 = (long)iVar4;
          enemy_count = iVar8;
        }
      }
      enemies[lVar9].field0 = iVar7;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 800;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar4 = (iVar3 + 5) % 6;
      if (iVar8 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar10 = 1;
      }
      else {
        lVar9 = -1;
        iVar10 = 0;
        if (0 < iVar8) {
          do {
            if (enemies[(long)iVar10].active == 0) {
              lVar9 = (long)iVar10;
              iVar10 = iVar8;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < iVar8);
          iVar10 = iVar8;
        }
        if (!((int)lVar9 != -1)) {
          iVar10 = iVar8 + 1;
          lVar9 = (long)iVar8;
          enemy_count = iVar10;
        }
      }
      enemies[lVar9].field0 = iVar4;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar10 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar8 = 1;
      }
      else {
        lVar9 = -1;
        iVar8 = 0;
        if (0 < iVar10) {
          do {
            if (enemies[(long)iVar8].active == 0) {
              lVar9 = (long)iVar8;
              iVar8 = iVar10;
            }
            iVar8 = iVar8 + 1;
          } while (iVar8 < iVar10);
          iVar8 = iVar10;
        }
        if (!((int)lVar9 != -1)) {
          iVar8 = iVar10 + 1;
          lVar9 = (long)iVar10;
          enemy_count = iVar8;
        }
      }
      enemies[lVar9].field0 = iVar3 % 6;
      enemies[lVar9].distance = 5000;
      enemies[lVar9].width = 0x708;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar8 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar8) {
          do {
            if (enemies[(long)iVar3].active == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar8;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar8);
          iVar3 = iVar8;
        }
        if (!((int)lVar9 != -1)) {
          iVar3 = iVar8 + 1;
          lVar9 = (long)iVar8;
          enemy_count = iVar3;
        }
      }
      enemies[lVar9].field0 = iVar1;
      enemies[lVar9].distance = 0x1518;
      enemies[lVar9].width = 0x640;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar3 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar1 = 1;
      }
      else {
        lVar9 = -1;
        iVar1 = 0;
        if (0 < iVar3) {
          do {
            if (enemies[(long)iVar1].active == 0) {
              lVar9 = (long)iVar1;
              iVar1 = iVar3;
            }
            iVar1 = iVar1 + 1;
          } while (iVar1 < iVar3);
          iVar1 = iVar3;
        }
        if (!((int)lVar9 != -1)) {
          iVar1 = iVar3 + 1;
          lVar9 = (long)iVar3;
          enemy_count = iVar1;
        }
      }
      enemies[lVar9].field0 = iVar4;
      enemies[lVar9].distance = 0x1518;
      enemies[lVar9].width = 0x640;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar1 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar3 = 1;
      }
      else {
        lVar9 = -1;
        iVar3 = 0;
        if (0 < iVar1) {
          do {
            if (enemies[(long)iVar3].active == 0) {
              lVar9 = (long)iVar3;
              iVar3 = iVar1;
            }
            iVar3 = iVar3 + 1;
          } while (iVar3 < iVar1);
          iVar3 = iVar1;
        }
        if (!((int)lVar9 != -1)) {
          iVar3 = iVar1 + 1;
          lVar9 = (long)iVar1;
          enemy_count = iVar3;
        }
      }
      enemies[lVar9].field0 = iVar2;
      enemies[lVar9].distance = 6000;
      enemies[lVar9].width = 800;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar3 == 0) {
        enemy_count = 1;
        iVar2 = iVar3;
      }
      else {
        iVar2 = -1;
        iVar1 = 0;
        if (0 < iVar3) {
          do {
            iVar4 = iVar1;
            if (enemies[(long)iVar1].active == 0) {
              iVar4 = iVar3;
              iVar2 = iVar1;
            }
            iVar1 = iVar4 + 1;
          } while (iVar1 < iVar3);
        }
        if (!(iVar2 != -1)) {
          enemy_count = iVar3 + 1;
          iVar2 = iVar3;
        }
      }
      enemies[(long)iVar2].field0 = iVar7;
      enemies[(long)iVar2].distance = 6000;
      enemies[(long)iVar2].width = 800;
      enemies[(long)iVar2].fieldc = 0;
      enemies[(long)iVar2].active = 1;
      wave_delay = 200;
      wave_delay = (wave_delay * 0x14) / field_2878;
      return;
    }
    if (param_1 == 0x71) {
      {
        spawnwall(0x16, 3000, 1, 0);
        int seed = (int)ofRandom(6.0f);
        wave_pattern_seed = seed;
        for (int ring = 0; ring < 6; ring++) {
          int dist = 4000 + ring * 600;
          int gap = (seed + ring) % 6;
          for (int k = 5; k >= 1; k--)
            spawnwall((gap + k) % 6, dist, 200, 0);
        }
        wave_delay = 0xc8;
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      // goto-only tail below: preserved VERBATIM from the original (not a
      // simplification) because other not-yet-cleaned waves' goto's depend
      // on its exact iVar2/iVar3/iVar4/iVar7 semantics, not just its net effect.
      iVar3 = iVar2;
      if (iVar2 == 0) {
LAB_0041c650:
        enemy_count = 1;
      }
      else {
        iVar3 = -1;
        iVar4 = 0;
        if (0 < iVar2) {
          do {
            iVar7 = iVar4;
            if (enemies[(long)iVar4].active == 0) {
              iVar7 = iVar2;
              iVar3 = iVar4;
            }
            iVar4 = iVar7 + 1;
          } while (iVar4 < iVar2);
LAB_0041c624:
        }
        if (!(iVar3 != -1)) {
LAB_00427aa0:
          iVar3 = iVar2;
          enemy_count = iVar3 + 1;
        }
      }
      pgVar5 = &enemies[(long)iVar3];
      pgVar5->field0 = iVar1;
    }
    else {
      if (param_1 < 0x72) {
        if (param_1 == 0x6e) {
          {
            int seed = (int)ofRandom(6.0f);
            wave_pattern_seed = seed;
            spawnwall((seed + 5) % 6, 4000, 300, 0);
            spawnwall((seed + 4) % 6, 4000, 600, 0);
            spawnwall((seed + 2) % 6, 4000, 300, 0);
            spawnwall((seed + 1) % 6, 4000, 600, 0);
            spawnwall(seed % 6, 4600, 300, 0);
            spawnwall((seed + 3) % 6, 4600, 300, 0);
            spawnwall((seed + 5) % 6, 4900, 300, 0);
            spawnwall((seed + 2) % 6, 4900, 300, 0);
            spawnwall((seed + 4) % 6, 5200, 300, 0);
            spawnwall((seed + 1) % 6, 5200, 300, 0);
            spawnwall((seed + 3) % 6, 5500, 300, 0);
            spawnwall(seed % 6, 5500, 300, 0);
            spawnwall((seed + 2) % 6, 5800, 300, 0);
            spawnwall((seed + 5) % 6, 5800, 300, 0);
            spawnwall((seed + 1) % 6, 6100, 600, 0);
            spawnwall((seed + 4) % 6, 6100, 600, 0);
            spawnwall(seed % 6, 6400, 300, 0);
            spawnwall((seed + 3) % 6, 6400, 300, 0);
            wave_delay = 0xb4;
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          // goto-only tail below: still targeted by 0x6f's generic
          // "resolve slot, spawn last rotation side" idiom.
          iVar3 = iVar2;
          if (iVar2 == 0) goto LAB_0041daa0;
          iVar3 = -1;
          iVar4 = 0;
          if (iVar2 < 1) {
        LAB_0042ae5e:
            iVar3 = iVar2;
            enemy_count = iVar3 + 1;
          }
          else {
            do {
              iVar7 = iVar4;
              if (enemies[(long)iVar4].active == 0) {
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
              if (param_1 != 0x70) {
                wave_delay = (wave_delay * 0x14) / field_2878;
                return;
              }
              iVar2 = enemy_count;
              visual_pulse_trigger = 1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
              }
              else {
                lVar9 = -1;
                iVar1 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar1].active == 0) {
                      lVar9 = (long)iVar1;
                      iVar1 = iVar2;
                    }
                    iVar1 = iVar1 + 1;
                  } while (iVar1 < iVar2);
                }
                if (!((int)lVar9 != -1)) {
                  lVar9 = (long)iVar2;
                  enemy_count = iVar2 + 1;
                }
              }
              fVar11 = 6.0f;
              enemies[lVar9].field0 = 0x16;
              enemies[lVar9].distance = 3000;
              enemies[lVar9].width = 1;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              fVar11 = (float)ofRandom(fVar11);
              iVar1 = (int)fVar11;
              wave_pattern_seed = iVar1;
              iVar2 = enemy_count;
              iVar3 = (iVar1 + 1) % 6;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar4 = 1;
              }
              else {
                lVar9 = -1;
                iVar4 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar4].active == 0) {
                      lVar9 = (long)iVar4;
                      iVar4 = iVar2;
                    }
                    iVar4 = iVar4 + 1;
                  } while (iVar4 < iVar2);
                  iVar4 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar4 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar4;
                }
              }
              enemies[lVar9].field0 = iVar3;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar2 = (iVar1 + 2) % 6;
              if (iVar4 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar7 = 1;
              }
              else {
                lVar9 = -1;
                iVar7 = 0;
                if (0 < iVar4) {
                  do {
                    if (enemies[(long)iVar7].active == 0) {
                      lVar9 = (long)iVar7;
                      iVar7 = iVar4;
                    }
                    iVar7 = iVar7 + 1;
                  } while (iVar7 < iVar4);
                  iVar7 = iVar4;
                }
                if (!((int)lVar9 != -1)) {
                  iVar7 = iVar4 + 1;
                  lVar9 = (long)iVar4;
                  enemy_count = iVar7;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar4 = (iVar1 + 3) % 6;
              if (iVar7 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar8 = 1;
              }
              else {
                lVar9 = -1;
                iVar8 = 0;
                if (0 < iVar7) {
                  do {
                    if (enemies[(long)iVar8].active == 0) {
                      lVar9 = (long)iVar8;
                      iVar8 = iVar7;
                    }
                    iVar8 = iVar8 + 1;
                  } while (iVar8 < iVar7);
                  iVar8 = iVar7;
                }
                if (!((int)lVar9 != -1)) {
                  iVar8 = iVar7 + 1;
                  lVar9 = (long)iVar7;
                  enemy_count = iVar8;
                }
              }
              enemies[lVar9].field0 = iVar4;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar7 = (iVar1 + 4) % 6;
              if (iVar8 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar8) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar8;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar8);
                  iVar10 = iVar8;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar8 + 1;
                  lVar9 = (long)iVar8;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar7;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar8 = (iVar1 + 5) % 6;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar8;
              enemies[lVar9].distance = 4000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar1 = iVar1 % 6;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar1;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar3;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar4;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar7;
              enemies[lVar9].distance = 0x11f8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar8;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar1;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar3;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar4;
              enemies[lVar9].distance = 0x1450;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar7;
              enemies[lVar9].distance = 0x16a8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar8;
              enemies[lVar9].distance = 0x16a8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar1;
              enemies[lVar9].distance = 0x16a8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar3;
              enemies[lVar9].distance = 0x16a8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 0x16a8;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar4;
              enemies[lVar9].distance = 0x1900;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar7;
              enemies[lVar9].distance = 0x1900;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar8;
              enemies[lVar9].distance = 0x1900;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar10 = 1;
              }
              else {
                lVar9 = -1;
                iVar10 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar10].active == 0) {
                      lVar9 = (long)iVar10;
                      iVar10 = iVar6;
                    }
                    iVar10 = iVar10 + 1;
                  } while (iVar10 < iVar6);
                  iVar10 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar10 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar10;
                }
              }
              enemies[lVar9].field0 = iVar1;
              enemies[lVar9].distance = 0x1900;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar10 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar6 = 1;
              }
              else {
                lVar9 = -1;
                iVar6 = 0;
                if (0 < iVar10) {
                  do {
                    if (enemies[(long)iVar6].active == 0) {
                      lVar9 = (long)iVar6;
                      iVar6 = iVar10;
                    }
                    iVar6 = iVar6 + 1;
                  } while (iVar6 < iVar10);
                  iVar6 = iVar10;
                }
                if (!((int)lVar9 != -1)) {
                  iVar6 = iVar10 + 1;
                  lVar9 = (long)iVar10;
                  enemy_count = iVar6;
                }
              }
              enemies[lVar9].field0 = iVar3;
              enemies[lVar9].distance = 0x1900;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar6 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar6) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar6;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar6);
                  iVar3 = iVar6;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar6 + 1;
                  lVar9 = (long)iVar6;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar2;
              enemies[lVar9].distance = 7000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar2].active == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar2 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar2;
                }
              }
              enemies[lVar9].field0 = iVar4;
              enemies[lVar9].distance = 7000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar2 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar3 = 1;
              }
              else {
                lVar9 = -1;
                iVar3 = 0;
                if (0 < iVar2) {
                  do {
                    if (enemies[(long)iVar3].active == 0) {
                      lVar9 = (long)iVar3;
                      iVar3 = iVar2;
                    }
                    iVar3 = iVar3 + 1;
                  } while (iVar3 < iVar2);
                  iVar3 = iVar2;
                }
                if (!((int)lVar9 != -1)) {
                  iVar3 = iVar2 + 1;
                  lVar9 = (long)iVar2;
                  enemy_count = iVar3;
                }
              }
              enemies[lVar9].field0 = iVar7;
              enemies[lVar9].distance = 7000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              if (iVar3 == 0) {
                enemy_count = 1;
                lVar9 = 0;
                iVar2 = 1;
              }
              else {
                lVar9 = -1;
                iVar2 = 0;
                if (0 < iVar3) {
                  do {
                    if (enemies[(long)iVar2].active == 0) {
                      lVar9 = (long)iVar2;
                      iVar2 = iVar3;
                    }
                    iVar2 = iVar2 + 1;
                  } while (iVar2 < iVar3);
                  iVar2 = iVar3;
                }
                if (!((int)lVar9 != -1)) {
                  iVar2 = iVar3 + 1;
                  lVar9 = (long)iVar3;
                  enemy_count = iVar2;
                }
              }
              enemies[lVar9].field0 = iVar8;
              enemies[lVar9].distance = 7000;
              enemies[lVar9].width = 200;
              enemies[lVar9].fieldc = 0;
              enemies[lVar9].active = 1;
              iVar3 = iVar2;
              if (iVar2 == 0) goto LAB_0041c650;
              iVar3 = -1;
              iVar4 = 0;
              if (0 < iVar2) {
                do {
                  iVar7 = iVar4;
                  if (enemies[(long)iVar4].active == 0) {
                    iVar7 = iVar2;
                    iVar3 = iVar4;
                  }
                  iVar4 = iVar7 + 1;
                } while (iVar4 < iVar2);
                goto LAB_0041c624;
              }
              goto LAB_00427aa0;
            }
            {
              spawnwall(0x16, 3000, 1, 0);
              int seed = (int)ofRandom(6.0f);
              wave_pattern_seed = seed;
              spawnwall((seed + 4) % 6, 4000, 3200, 0);
              for (int ring = 0; ring < 6; ring++) {
                int dist = 4000 + ring * 600;
                if (ring % 2 == 0) {
                  spawnwall((seed + 5) % 6, dist, 200, 0);
                  spawnwall(seed % 6, dist, 200, 0);
                  spawnwall((seed + 1) % 6, dist, 200, 0);
                } else {
                  spawnwall((seed + 1) % 6, dist, 200, 0);
                  spawnwall((seed + 2) % 6, dist, 200, 0);
                  spawnwall((seed + 3) % 6, dist, 200, 0);
                }
              }
              wave_delay = 0xc8;
              wave_delay = (wave_delay * 0x14) / field_2878;
              return;
            }
            // dead code below (early return above always fires first) --
            // kept verbatim: 0x6e's rare (iVar2==0) edge case goto's into
            // LAB_0041daa0 here.
            iVar2 = enemy_count;
            visual_pulse_trigger = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
            }
            else {
              lVar9 = -1;
              iVar1 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar1].active == 0) {
                    lVar9 = (long)iVar1;
                    iVar1 = iVar2;
                  }
                  iVar1 = iVar1 + 1;
                } while (iVar1 < iVar2);
              }
              if (!((int)lVar9 != -1)) {
                lVar9 = (long)iVar2;
                enemy_count = iVar2 + 1;
              }
            }
            fVar11 = 6.0f;
            enemies[lVar9].field0 = 0x16;
            enemies[lVar9].distance = 3000;
            enemies[lVar9].width = 1;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            fVar11 = (float)ofRandom(fVar11);
            iVar1 = (int)fVar11;
            wave_pattern_seed = iVar1;
            iVar2 = enemy_count;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar3 = 1;
            }
            else {
              lVar9 = -1;
              iVar3 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar3].active == 0) {
                    lVar9 = (long)iVar3;
                    iVar3 = iVar2;
                  }
                  iVar3 = iVar3 + 1;
                } while (iVar3 < iVar2);
                iVar3 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar3 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar3;
              }
            }
            enemies[lVar9].field0 = (iVar1 + 4) % 6;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 0xc80;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar2 = (iVar1 + 5) % 6;
            if (iVar3 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar4 = 1;
            }
            else {
              lVar9 = -1;
              iVar4 = 0;
              if (0 < iVar3) {
                do {
                  if (enemies[(long)iVar4].active == 0) {
                    lVar9 = (long)iVar4;
                    iVar4 = iVar3;
                  }
                  iVar4 = iVar4 + 1;
                } while (iVar4 < iVar3);
                iVar4 = iVar3;
              }
              if (!((int)lVar9 != -1)) {
                iVar4 = iVar3 + 1;
                lVar9 = (long)iVar3;
                enemy_count = iVar4;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar3 = iVar1 % 6;
            if (iVar4 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar4) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar4;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar4);
                iVar7 = iVar4;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar4 + 1;
                lVar9 = (long)iVar4;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar3;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar4 = (iVar1 + 1) % 6;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar8 = 1;
            }
            else {
              lVar9 = -1;
              iVar8 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar8].active == 0) {
                    lVar9 = (long)iVar8;
                    iVar8 = iVar7;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar8 < iVar7);
                iVar8 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar8 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar8;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 4000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar8 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar8) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar8;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar8);
                iVar7 = iVar8;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar8 + 1;
                lVar9 = (long)iVar8;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 0x11f8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar8 = (iVar1 + 2) % 6;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar10].active == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar10 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar10;
              }
            }
            enemies[lVar9].field0 = iVar8;
            enemies[lVar9].distance = 0x11f8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar1 = (iVar1 + 3) % 6;
            if (iVar10 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar10) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar10;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar10);
                iVar7 = iVar10;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar10 + 1;
                lVar9 = (long)iVar10;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar1;
            enemies[lVar9].distance = 0x11f8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar10].active == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar10 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar10;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 0x1450;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar10 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar10) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar10;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar10);
                iVar7 = iVar10;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar10 + 1;
                lVar9 = (long)iVar10;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar3;
            enemies[lVar9].distance = 0x1450;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar10].active == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar10 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar10;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 0x1450;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar10 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar10) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar10;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar10);
                iVar7 = iVar10;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar10 + 1;
                lVar9 = (long)iVar10;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 0x16a8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar10].active == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar10 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar10;
              }
            }
            enemies[lVar9].field0 = iVar8;
            enemies[lVar9].distance = 0x16a8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar10 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar7 = 0;
              if (0 < iVar10) {
                do {
                  if (enemies[(long)iVar7].active == 0) {
                    lVar9 = (long)iVar7;
                    iVar7 = iVar10;
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 < iVar10);
                iVar7 = iVar10;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar10 + 1;
                lVar9 = (long)iVar10;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar1;
            enemies[lVar9].distance = 0x16a8;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar10 = 1;
            }
            else {
              lVar9 = -1;
              iVar10 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar10].active == 0) {
                    lVar9 = (long)iVar10;
                    iVar10 = iVar7;
                  }
                  iVar10 = iVar10 + 1;
                } while (iVar10 < iVar7);
                iVar10 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar10 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar10;
              }
            }
            enemies[lVar9].field0 = iVar2;
            enemies[lVar9].distance = 0x1900;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar10 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar10) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar10;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar10);
                iVar2 = iVar10;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar10 + 1;
                lVar9 = (long)iVar10;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = iVar3;
            enemies[lVar9].distance = 0x1900;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar2 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar3 = 1;
            }
            else {
              lVar9 = -1;
              iVar3 = 0;
              if (0 < iVar2) {
                do {
                  if (enemies[(long)iVar3].active == 0) {
                    lVar9 = (long)iVar3;
                    iVar3 = iVar2;
                  }
                  iVar3 = iVar3 + 1;
                } while (iVar3 < iVar2);
                iVar3 = iVar2;
              }
              if (!((int)lVar9 != -1)) {
                iVar3 = iVar2 + 1;
                lVar9 = (long)iVar2;
                enemy_count = iVar3;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 0x1900;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar3 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar7 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar3) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar3;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar3);
                iVar7 = iVar3;
              }
              if (!((int)lVar9 != -1)) {
                iVar7 = iVar3 + 1;
                lVar9 = (long)iVar3;
                enemy_count = iVar7;
              }
            }
            enemies[lVar9].field0 = iVar4;
            enemies[lVar9].distance = 7000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            if (iVar7 == 0) {
              enemy_count = 1;
              lVar9 = 0;
              iVar2 = 1;
            }
            else {
              lVar9 = -1;
              iVar2 = 0;
              if (0 < iVar7) {
                do {
                  if (enemies[(long)iVar2].active == 0) {
                    lVar9 = (long)iVar2;
                    iVar2 = iVar7;
                  }
                  iVar2 = iVar2 + 1;
                } while (iVar2 < iVar7);
                iVar2 = iVar7;
              }
              if (!((int)lVar9 != -1)) {
                iVar2 = iVar7 + 1;
                lVar9 = (long)iVar7;
                enemy_count = iVar2;
              }
            }
            enemies[lVar9].field0 = iVar8;
            enemies[lVar9].distance = 7000;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            iVar3 = iVar2;
            if (iVar2 != 0) {
              iVar3 = -1;
              iVar4 = 0;
              if (iVar2 < 1) goto LAB_00427aa0;
              do {
                iVar7 = iVar4;
                if (enemies[(long)iVar4].active == 0) {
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
          wave_pattern_seed = iVar1;
          iVar2 = enemy_count;
          iVar3 = (iVar1 + 1) % 6;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar2;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar2);
              iVar4 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar2 = (iVar1 + 2) % 6;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar7 = 1;
          }
          else {
            lVar9 = -1;
            iVar7 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar7].active == 0) {
                  lVar9 = (long)iVar7;
                  iVar7 = iVar4;
                }
                iVar7 = iVar7 + 1;
              } while (iVar7 < iVar4);
              iVar7 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar7 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar7;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 600;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar4 = (iVar1 + 4) % 6;
          if (iVar7 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar8 = 1;
          }
          else {
            lVar9 = -1;
            iVar8 = 0;
            if (0 < iVar7) {
              do {
                if (enemies[(long)iVar8].active == 0) {
                  lVar9 = (long)iVar8;
                  iVar8 = iVar7;
                }
                iVar8 = iVar8 + 1;
              } while (iVar8 < iVar7);
              iVar8 = iVar7;
            }
            if (!((int)lVar9 != -1)) {
              iVar8 = iVar7 + 1;
              lVar9 = (long)iVar7;
              enemy_count = iVar8;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar7 = (iVar1 + 5) % 6;
          if (iVar8 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar8) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar8;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar8);
              iVar10 = iVar8;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar8 + 1;
              lVar9 = (long)iVar8;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 600;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar8 = iVar1 % 6;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar1 = (iVar1 + 3) % 6;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 0x1324;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 0x1324;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x157c;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x157c;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar6;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar6);
              iVar4 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar3].active == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar4;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar4);
              iVar3 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar3 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar3;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 0x17d4;
          enemies[lVar9].width = 600;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar3 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar3 + 1;
              lVar9 = (long)iVar3;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 0x17d4;
          enemies[lVar9].width = 600;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar4;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar4);
              iVar2 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x1900;
          enemies[lVar9].width = 300;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar3 = iVar2;
          if (iVar2 != 0) {
            iVar3 = -1;
            iVar4 = 0;
            if (0 < iVar2) {
              do {
                iVar7 = iVar4;
                if (enemies[(long)iVar4].active == 0) {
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
          enemy_count = 1;
        }
        enemies[(long)iVar3].field0 = iVar1;
        enemies[(long)iVar3].distance = 0x1900;
        enemies[(long)iVar3].width = 300;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        wave_delay = 0xb4;
        wave_delay = (wave_delay * 0x14) / field_2878;
        return;
      }
      if (param_1 == 0x79) {
        {
          int seed = (int)ofRandom(6.0f);
          wave_pattern_seed = seed;
          for (int ring = 0; ring < 6; ring++) {
            int dist = 4000 + ring * 600;
            int skip = (seed + ring % 3) % 6;
            int skip2 = (skip + 3) % 6;
            for (int side = 0; side < 6; side++)
              if (side != skip && side != skip2)
                spawnwall(side, dist, 200, 0);
          }
          wave_delay = 0xc8;
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        // goto-only tail below: preserved verbatim -- LAB_0041b640 is still
        // targeted by other (not-yet-cleaned) waves' generic slot-resolution idiom.
        if (iVar2 != 0) {
          iVar1 = -1;
          iVar3 = 0;
          if (0 < iVar2) {
            do {
              iVar7 = iVar3;
              if (enemies[(long)iVar3].active == 0) {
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
        enemy_count = 1;
      }
      else {
        if (0x79 < param_1) {
          if (param_1 == 0x7b) {
            fVar11 = (float)ofRandom(6.0f);
            iVar1 = (int)fVar11;
            iVar2 = enemy_count;
            wave_pattern_seed = iVar1;
            spawnwall(iVar1 % 6, 4000, 0x1518, 0);
            spawnwall((iVar1 + 5) % 6, 4000, 0x1518, 0);
            iVar3 = (iVar1 + 1) % 6;
            spawnwall(iVar3, 4000, 200, 0);
            iVar2 = (iVar1 + 2) % 6;
            spawnwall(iVar2, 4000, 200, 0);
            iVar4 = (iVar1 + 3) % 6;
            spawnwall(iVar4, 4000, 200, 0);
            spawnwall(iVar2, 0x1450, 200, 0);
            spawnwall(iVar4, 0x1450, 400, 0);
            iVar1 = (iVar1 + 4) % 6;
            spawnwall(iVar1, 0x1450, 600, 0);
            spawnwall(iVar3, 0x1900, 600, 0);
            spawnwall(iVar2, 0x1900, 400, 0);
            spawnwall(iVar4, 0x1900, 200, 0);
            spawnwall(iVar2, 0x1db0, 200, 0);
            spawnwall(iVar4, 0x1db0, 400, 0);
            spawnwall(iVar1, 0x1db0, 600, 0);
            spawnwall(iVar3, 0x2260, 600, 0);
            spawnwall(iVar2, 0x2260, 400, 0);
            spawnwall(iVar4, 0x2260, 200, 0);
            wave_delay = 0x15e;
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          if (param_1 != 0x7d) {
            wave_delay = (wave_delay * 0x14) / field_2878;
            return;
          }
          fVar11 = (float)ofRandom(6.0f);
          iVar1 = (int)fVar11;
          wave_pattern_seed = iVar1;
          iVar2 = enemy_count;
          iVar3 = (iVar1 + 1) % 6;
          if (iVar2 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar2) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar2;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar2);
              iVar4 = iVar2;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar2 + 1;
              lVar9 = (long)iVar2;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar2 = (iVar1 + 2) % 6;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar7 = 1;
          }
          else {
            lVar9 = -1;
            iVar7 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar7].active == 0) {
                  lVar9 = (long)iVar7;
                  iVar7 = iVar4;
                }
                iVar7 = iVar7 + 1;
              } while (iVar7 < iVar4);
              iVar7 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar7 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar7;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar4 = (iVar1 + 4) % 6;
          if (iVar7 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar8 = 1;
          }
          else {
            lVar9 = -1;
            iVar8 = 0;
            if (0 < iVar7) {
              do {
                if (enemies[(long)iVar8].active == 0) {
                  lVar9 = (long)iVar8;
                  iVar8 = iVar7;
                }
                iVar8 = iVar8 + 1;
              } while (iVar8 < iVar7);
              iVar8 = iVar7;
            }
            if (!((int)lVar9 != -1)) {
              iVar8 = iVar7 + 1;
              lVar9 = (long)iVar7;
              enemy_count = iVar8;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar7 = (iVar1 + 5) % 6;
          if (iVar8 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar8) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar8;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar8);
              iVar10 = iVar8;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar8 + 1;
              lVar9 = (long)iVar8;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 4000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar8 = iVar1 % 6;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          iVar1 = (iVar1 + 3) % 6;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 0x11f8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 0x1450;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar6;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar6);
              iVar10 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 0x16a8;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar6 = 1;
          }
          else {
            lVar9 = -1;
            iVar6 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar6].active == 0) {
                  lVar9 = (long)iVar6;
                  iVar6 = iVar10;
                }
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar10);
              iVar6 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar6 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar6;
            }
          }
          enemies[lVar9].field0 = iVar3;
          enemies[lVar9].distance = 0x1900;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar6 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar6) {
              do {
                if (enemies[(long)iVar3].active == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar6;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar6);
              iVar3 = iVar6;
            }
            if (!((int)lVar9 != -1)) {
              iVar3 = iVar6 + 1;
              lVar9 = (long)iVar6;
              enemy_count = iVar3;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 0x1900;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar3 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar10 = 1;
          }
          else {
            lVar9 = -1;
            iVar10 = 0;
            if (0 < iVar3) {
              do {
                if (enemies[(long)iVar10].active == 0) {
                  lVar9 = (long)iVar10;
                  iVar10 = iVar3;
                }
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar3);
              iVar10 = iVar3;
            }
            if (!((int)lVar9 != -1)) {
              iVar10 = iVar3 + 1;
              lVar9 = (long)iVar3;
              enemy_count = iVar10;
            }
          }
          enemies[lVar9].field0 = iVar4;
          enemies[lVar9].distance = 0x1900;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar10 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar10) {
              do {
                if (enemies[(long)iVar3].active == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar10;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar10);
              iVar3 = iVar10;
            }
            if (!((int)lVar9 != -1)) {
              iVar3 = iVar10 + 1;
              lVar9 = (long)iVar10;
              enemy_count = iVar3;
            }
          }
          enemies[lVar9].field0 = iVar7;
          enemies[lVar9].distance = 0x1900;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar3 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar4 = 1;
          }
          else {
            lVar9 = -1;
            iVar4 = 0;
            if (0 < iVar3) {
              do {
                if (enemies[(long)iVar4].active == 0) {
                  lVar9 = (long)iVar4;
                  iVar4 = iVar3;
                }
                iVar4 = iVar4 + 1;
              } while (iVar4 < iVar3);
              iVar4 = iVar3;
            }
            if (!((int)lVar9 != -1)) {
              iVar4 = iVar3 + 1;
              lVar9 = (long)iVar3;
              enemy_count = iVar4;
            }
          }
          enemies[lVar9].field0 = iVar8;
          enemies[lVar9].distance = 7000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar4 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar3 = 1;
          }
          else {
            lVar9 = -1;
            iVar3 = 0;
            if (0 < iVar4) {
              do {
                if (enemies[(long)iVar3].active == 0) {
                  lVar9 = (long)iVar3;
                  iVar3 = iVar4;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 < iVar4);
              iVar3 = iVar4;
            }
            if (!((int)lVar9 != -1)) {
              iVar3 = iVar4 + 1;
              lVar9 = (long)iVar4;
              enemy_count = iVar3;
            }
          }
          enemies[lVar9].field0 = iVar2;
          enemies[lVar9].distance = 7000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar3 == 0) {
            enemy_count = 1;
            lVar9 = 0;
            iVar2 = 1;
          }
          else {
            lVar9 = -1;
            iVar2 = 0;
            if (0 < iVar3) {
              do {
                if (enemies[(long)iVar2].active == 0) {
                  lVar9 = (long)iVar2;
                  iVar2 = iVar3;
                }
                iVar2 = iVar2 + 1;
              } while (iVar2 < iVar3);
              iVar2 = iVar3;
            }
            if (!((int)lVar9 != -1)) {
              iVar2 = iVar3 + 1;
              lVar9 = (long)iVar3;
              enemy_count = iVar2;
            }
          }
          enemies[lVar9].field0 = iVar1;
          enemies[lVar9].distance = 7000;
          enemies[lVar9].width = 200;
          enemies[lVar9].fieldc = 0;
          enemies[lVar9].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            iVar1 = iVar2;
          }
          else {
            iVar1 = -1;
            iVar3 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar3;
                if (enemies[(long)iVar3].active == 0) {
                  iVar4 = iVar2;
                  iVar1 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar2);
            }
            if (!(iVar1 != -1)) {
              enemy_count = iVar2 + 1;
              iVar1 = iVar2;
            }
          }
          enemies[(long)iVar1].field0 = iVar7;
          enemies[(long)iVar1].distance = 7000;
          enemies[(long)iVar1].width = 200;
          enemies[(long)iVar1].fieldc = 0;
          enemies[(long)iVar1].active = 1;
          wave_delay = 0xdc;
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        if (param_1 != 0x78) {
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        fVar11 = (float)ofRandom(6.0f);
        iVar1 = (int)fVar11;
        wave_pattern_seed = iVar1;
        iVar2 = enemy_count;
        iVar3 = (iVar1 + 1) % 6;
        if (iVar2 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar4 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar2) {
            do {
              if (enemies[(long)iVar4].active == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar2;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar2);
            iVar4 = iVar2;
          }
          if (!((int)lVar9 != -1)) {
            iVar4 = iVar2 + 1;
            lVar9 = (long)iVar2;
            enemy_count = iVar4;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar2 = (iVar1 + 2) % 6;
        if (iVar4 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar4) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar4;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar4);
            iVar7 = iVar4;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar4 + 1;
            lVar9 = (long)iVar4;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar8 = (iVar1 + 4) % 6;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar10 = 1;
        }
        else {
          lVar9 = -1;
          iVar4 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar4].active == 0) {
                lVar9 = (long)iVar4;
                iVar4 = iVar7;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < iVar7);
            iVar10 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar10 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar10;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar4 = (iVar1 + 5) % 6;
        if (iVar10 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar10) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar10;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar10);
            iVar7 = iVar10;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar10 + 1;
            lVar9 = (long)iVar10;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 4000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar10 = iVar1 % 6;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar10;
        enemies[lVar9].distance = 0x11f8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x11f8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar1 = (iVar1 + 3) % 6;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x11f8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 0x11f8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar10;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 0x1450;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar4;
        enemies[lVar9].distance = 0x16a8;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar6 = 1;
        }
        else {
          lVar9 = -1;
          iVar6 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar6].active == 0) {
                lVar9 = (long)iVar6;
                iVar6 = iVar7;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar7);
            iVar6 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar6 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar6;
          }
        }
        enemies[lVar9].field0 = iVar10;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar6 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar6) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar6;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
            iVar7 = iVar6;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar6 + 1;
            lVar9 = (long)iVar6;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar3;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar3 = 1;
        }
        else {
          lVar9 = -1;
          iVar3 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar3].active == 0) {
                lVar9 = (long)iVar3;
                iVar3 = iVar7;
              }
              iVar3 = iVar3 + 1;
            } while (iVar3 < iVar7);
            iVar3 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar3 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar3;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar3 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar3) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar3;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar3);
            iVar7 = iVar3;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar3 + 1;
            lVar9 = (long)iVar3;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar8;
        enemies[lVar9].distance = 0x1900;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar3 = 1;
        }
        else {
          lVar9 = -1;
          iVar3 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar3].active == 0) {
                lVar9 = (long)iVar3;
                iVar3 = iVar7;
              }
              iVar3 = iVar3 + 1;
            } while (iVar3 < iVar7);
            iVar3 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar3 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar3;
          }
        }
        enemies[lVar9].field0 = iVar10;
        enemies[lVar9].distance = 7000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar3 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar7 = 1;
        }
        else {
          lVar9 = -1;
          iVar7 = 0;
          if (0 < iVar3) {
            do {
              if (enemies[(long)iVar7].active == 0) {
                lVar9 = (long)iVar7;
                iVar7 = iVar3;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar3);
            iVar7 = iVar3;
          }
          if (!((int)lVar9 != -1)) {
            iVar7 = iVar3 + 1;
            lVar9 = (long)iVar3;
            enemy_count = iVar7;
          }
        }
        enemies[lVar9].field0 = iVar2;
        enemies[lVar9].distance = 7000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        if (iVar7 == 0) {
          enemy_count = 1;
          lVar9 = 0;
          iVar2 = 1;
        }
        else {
          lVar9 = -1;
          iVar2 = 0;
          if (0 < iVar7) {
            do {
              if (enemies[(long)iVar2].active == 0) {
                lVar9 = (long)iVar2;
                iVar2 = iVar7;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < iVar7);
            iVar2 = iVar7;
          }
          if (!((int)lVar9 != -1)) {
            iVar2 = iVar7 + 1;
            lVar9 = (long)iVar7;
            enemy_count = iVar2;
          }
        }
        enemies[lVar9].field0 = iVar1;
        enemies[lVar9].distance = 7000;
        enemies[lVar9].width = 200;
        enemies[lVar9].fieldc = 0;
        enemies[lVar9].active = 1;
        iVar1 = iVar2;
        if (iVar2 == 0) goto LAB_0041b640;
        iVar1 = -1;
        iVar3 = 0;
        if (iVar2 < 1) {
LAB_0042ae50:
          iVar1 = iVar2;
          enemy_count = iVar1 + 1;
        }
        else {
          do {
            iVar7 = iVar3;
            if (enemies[(long)iVar3].active == 0) {
              iVar7 = iVar2;
              iVar1 = iVar3;
            }
            iVar3 = iVar7 + 1;
          } while (iVar3 < iVar2);
LAB_0041976c:
          if (iVar1 == -1) goto LAB_0042ae50;
        }
      }
      pgVar5 = &enemies[(long)iVar1];
      pgVar5->field0 = iVar4;
    }
    pgVar5->distance = 7000;
    pgVar5->width = 200;
    pgVar5->fieldc = 0;
    pgVar5->active = 1;
    wave_delay = 200;
    wave_delay = (wave_delay * 0x14) / field_2878;
    return;
  }
  fVar11 = (float)ofRandom(11.0f);
  iVar1 = (int)fVar11;
  iVar2 = enemy_count;
  wave_pattern_seed = iVar1;
  if (iVar1 < 4) {
    if (iVar2 == 0) {
      enemy_count = 1;
      lVar9 = 0;
      iVar3 = 1;
    }
    else {
      lVar9 = -1;
      iVar1 = 0;
      if (0 < iVar2) {
        do {
          if (enemies[(long)iVar1].active == 0) {
            lVar9 = (long)iVar1;
            iVar1 = iVar2;
          }
          iVar1 = iVar1 + 1;
        } while (iVar1 < iVar2);
        iVar3 = iVar2;
      }
      if (!((int)lVar9 != -1)) {
        iVar3 = iVar2 + 1;
        lVar9 = (long)iVar2;
        enemy_count = iVar3;
      }
    }
    enemies[lVar9].field0 = 0;
    enemies[lVar9].distance = 4000;
    enemies[lVar9].width = 200;
    enemies[lVar9].fieldc = 0;
    enemies[lVar9].active = 1;
    if (iVar3 == 0) {
      enemy_count = 1;
      lVar9 = 0;
      iVar1 = 1;
    }
    else {
      lVar9 = -1;
      iVar2 = 0;
      if (0 < iVar3) {
        do {
          if (enemies[(long)iVar2].active == 0) {
            lVar9 = (long)iVar2;
            iVar2 = iVar3;
          }
          iVar2 = iVar2 + 1;
        } while (iVar2 < iVar3);
        iVar1 = iVar3;
      }
      if (!((int)lVar9 != -1)) {
        iVar1 = iVar3 + 1;
        lVar9 = (long)iVar3;
        enemy_count = iVar1;
      }
    }
    enemies[lVar9].field0 = 2;
    enemies[lVar9].distance = 4000;
    enemies[lVar9].width = 200;
    enemies[lVar9].fieldc = 0;
    enemies[lVar9].active = 1;
    iVar2 = iVar1;
    if (iVar1 == 0) {
LAB_0042b799:
      enemy_count = 1;
    }
    else {
      iVar2 = -1;
      iVar3 = 0;
      if (0 < iVar1) {
        do {
          iVar4 = iVar3;
          if (enemies[(long)iVar3].active == 0) {
            iVar4 = iVar1;
            iVar2 = iVar3;
          }
          iVar3 = iVar4 + 1;
        } while (iVar3 < iVar1);
LAB_0041edcc:
      }
if (!(iVar2 != -1)) {
  LAB_0042d8d9:
        iVar2 = iVar1;
        enemy_count = iVar2 + 1;
}
    }
    pgVar5 = &enemies[(long)iVar2];
    pgVar5->field0 = 4;
  }
  else {
    if (iVar1 < 7) {
      if (iVar2 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar1 = 1;
      }
      else {
        lVar9 = -1;
        iVar1 = 0;
        if (0 < iVar2) {
          do {
            if (enemies[(long)iVar1].active == 0) {
              lVar9 = (long)iVar1;
              iVar1 = iVar2;
            }
            iVar1 = iVar1 + 1;
          } while (iVar1 < iVar2);
          iVar1 = iVar2;
        }
        if (!((int)lVar9 != -1)) {
          iVar1 = iVar2 + 1;
          lVar9 = (long)iVar2;
          enemy_count = iVar1;
        }
      }
      enemies[lVar9].field0 = 1;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      if (iVar1 == 0) {
        enemy_count = 1;
        lVar9 = 0;
        iVar2 = 1;
      }
      else {
        lVar9 = -1;
        iVar2 = 0;
        if (0 < iVar1) {
          do {
            if (enemies[(long)iVar2].active == 0) {
              lVar9 = (long)iVar2;
              iVar2 = iVar1;
            }
            iVar2 = iVar2 + 1;
          } while (iVar2 < iVar1);
          iVar2 = iVar1;
        }
        if (!((int)lVar9 != -1)) {
          iVar2 = iVar1 + 1;
          lVar9 = (long)iVar1;
          enemy_count = iVar2;
        }
      }
      enemies[lVar9].field0 = 3;
      enemies[lVar9].distance = 4000;
      enemies[lVar9].width = 200;
      enemies[lVar9].fieldc = 0;
      enemies[lVar9].active = 1;
      iVar1 = iVar2;
      if (iVar2 == 0) goto LAB_0042ae6c;
      iVar1 = -1;
      iVar3 = 0;
      if (iVar2 < 1) {
LAB_0042d8cb:
        iVar1 = iVar2;
        enemy_count = iVar1 + 1;
      }
      else {
        do {
          iVar4 = iVar3;
          if (enemies[(long)iVar3].active == 0) {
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
          enemy_count = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (enemies[(long)iVar1].active == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar2 + 1;
            iVar1 = iVar2 + 1;
            iVar3 = iVar2;
          }
        }
        enemies[(long)iVar3].field0 = 0;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          iVar2 = 1;
          iVar3 = iVar1;
        }
        else {
          iVar3 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar2;
              if (enemies[(long)iVar2].active == 0) {
                iVar4 = iVar1;
                iVar3 = iVar2;
              }
              iVar2 = iVar4 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar1 + 1;
            iVar2 = iVar1 + 1;
            iVar3 = iVar1;
          }
        }
        enemies[(long)iVar3].field0 = 1;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        if (iVar2 == 0) {
          enemy_count = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (enemies[(long)iVar1].active == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar2 + 1;
            iVar1 = iVar2 + 1;
            iVar3 = iVar2;
          }
        }
        enemies[(long)iVar3].field0 = 2;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        iVar2 = iVar1;
        if (iVar1 != 0) {
          iVar2 = -1;
          iVar3 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar3;
              if (enemies[(long)iVar3].active == 0) {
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
          enemy_count = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (enemies[(long)iVar1].active == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar2 + 1;
            iVar1 = iVar2 + 1;
            iVar3 = iVar2;
          }
        }
        enemies[(long)iVar3].field0 = 1;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          iVar3 = 1;
          iVar2 = iVar1;
        }
        else {
          iVar2 = -1;
          iVar3 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar3;
              if (enemies[(long)iVar3].active == 0) {
                iVar4 = iVar1;
                iVar2 = iVar3;
              }
              iVar3 = iVar4 + 1;
            } while (iVar3 < iVar1);
            iVar3 = iVar1;
          }
          if (!(iVar2 != -1)) {
            enemy_count = iVar1 + 1;
            iVar3 = iVar1 + 1;
            iVar2 = iVar1;
          }
        }
        enemies[(long)iVar2].field0 = 3;
        enemies[(long)iVar2].distance = 4000;
        enemies[(long)iVar2].width = 200;
        enemies[(long)iVar2].fieldc = 0;
        enemies[(long)iVar2].active = 1;
        if (iVar3 == 0) {
          enemy_count = 1;
          iVar2 = 1;
          iVar1 = iVar3;
        }
        else {
          iVar1 = -1;
          iVar2 = 0;
          if (0 < iVar3) {
            do {
              iVar4 = iVar2;
              if (enemies[(long)iVar2].active == 0) {
                iVar4 = iVar3;
                iVar1 = iVar2;
              }
              iVar2 = iVar4 + 1;
            } while (iVar2 < iVar3);
            iVar2 = iVar3;
          }
          if (!(iVar1 != -1)) {
            enemy_count = iVar3 + 1;
            iVar2 = iVar3 + 1;
            iVar1 = iVar3;
          }
        }
        enemies[(long)iVar1].field0 = 4;
        enemies[(long)iVar1].distance = 4000;
        enemies[(long)iVar1].width = 200;
        enemies[(long)iVar1].fieldc = 0;
        enemies[(long)iVar1].active = 1;
        iVar1 = iVar2;
        if (iVar2 != 0) {
          iVar1 = -1;
          iVar3 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar3;
              if (enemies[(long)iVar3].active == 0) {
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
            enemy_count = 1;
            iVar1 = 1;
            iVar3 = iVar2;
          }
          else {
            iVar3 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar1;
                if (enemies[(long)iVar1].active == 0) {
                  iVar4 = iVar2;
                  iVar3 = iVar1;
                }
                iVar1 = iVar4 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!(iVar3 != -1)) {
              enemy_count = iVar2 + 1;
              iVar1 = iVar2 + 1;
              iVar3 = iVar2;
            }
          }
          enemies[(long)iVar3].field0 = 1;
          enemies[(long)iVar3].distance = 4000;
          enemies[(long)iVar3].width = 200;
          enemies[(long)iVar3].fieldc = 0;
          enemies[(long)iVar3].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            iVar2 = 1;
            iVar3 = iVar1;
          }
          else {
            iVar3 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                iVar4 = iVar2;
                if (enemies[(long)iVar2].active == 0) {
                  iVar4 = iVar1;
                  iVar3 = iVar2;
                }
                iVar2 = iVar4 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!(iVar3 != -1)) {
              enemy_count = iVar1 + 1;
              iVar2 = iVar1 + 1;
              iVar3 = iVar1;
            }
          }
          enemies[(long)iVar3].field0 = 2;
          enemies[(long)iVar3].distance = 4000;
          enemies[(long)iVar3].width = 200;
          enemies[(long)iVar3].fieldc = 0;
          enemies[(long)iVar3].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            iVar1 = 1;
            iVar3 = iVar2;
          }
          else {
            iVar3 = -1;
            iVar1 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar1;
                if (enemies[(long)iVar1].active == 0) {
                  iVar4 = iVar2;
                  iVar3 = iVar1;
                }
                iVar1 = iVar4 + 1;
              } while (iVar1 < iVar2);
              iVar1 = iVar2;
            }
            if (!(iVar3 != -1)) {
              enemy_count = iVar2 + 1;
              iVar1 = iVar2 + 1;
              iVar3 = iVar2;
            }
          }
          enemies[(long)iVar3].field0 = 3;
          enemies[(long)iVar3].distance = 4000;
          enemies[(long)iVar3].width = 200;
          enemies[(long)iVar3].fieldc = 0;
          enemies[(long)iVar3].active = 1;
          if (iVar1 == 0) {
            enemy_count = 1;
            iVar2 = 1;
            iVar3 = iVar1;
          }
          else {
            iVar3 = -1;
            iVar2 = 0;
            if (0 < iVar1) {
              do {
                iVar4 = iVar2;
                if (enemies[(long)iVar2].active == 0) {
                  iVar4 = iVar1;
                  iVar3 = iVar2;
                }
                iVar2 = iVar4 + 1;
              } while (iVar2 < iVar1);
              iVar2 = iVar1;
            }
            if (!(iVar3 != -1)) {
              enemy_count = iVar1 + 1;
              iVar2 = iVar1 + 1;
              iVar3 = iVar1;
            }
          }
          enemies[(long)iVar3].field0 = 4;
          enemies[(long)iVar3].distance = 4000;
          enemies[(long)iVar3].width = 200;
          enemies[(long)iVar3].fieldc = 0;
          enemies[(long)iVar3].active = 1;
          if (iVar2 == 0) {
            enemy_count = 1;
            iVar1 = iVar2;
          }
          else {
            iVar1 = -1;
            iVar3 = 0;
            if (0 < iVar2) {
              do {
                iVar4 = iVar3;
                if (enemies[(long)iVar3].active == 0) {
                  iVar4 = iVar2;
                  iVar1 = iVar3;
                }
                iVar3 = iVar4 + 1;
              } while (iVar3 < iVar2);
            }
            if (!(iVar1 != -1)) {
              enemy_count = iVar2 + 1;
              iVar1 = iVar2;
            }
          }
          pgVar5 = &enemies[(long)iVar1];
          pgVar5->field0 = 5;
          pgVar5->distance = 4000;
          pgVar5->width = 200;
          pgVar5->fieldc = 0;
          pgVar5->active = 1;
          wave_delay = 0x3c;
          wave_delay = (wave_delay * 0x14) / field_2878;
          return;
        }
        if (iVar2 == 0) {
          enemy_count = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (enemies[(long)iVar1].active == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar2 + 1;
            iVar1 = iVar2 + 1;
            iVar3 = iVar2;
          }
        }
        enemies[(long)iVar3].field0 = 0;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          iVar2 = 1;
          iVar3 = iVar1;
        }
        else {
          iVar3 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar2;
              if (enemies[(long)iVar2].active == 0) {
                iVar4 = iVar1;
                iVar3 = iVar2;
              }
              iVar2 = iVar4 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar1 + 1;
            iVar2 = iVar1 + 1;
            iVar3 = iVar1;
          }
        }
        enemies[(long)iVar3].field0 = 1;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        if (iVar2 == 0) {
          enemy_count = 1;
          iVar1 = 1;
          iVar3 = iVar2;
        }
        else {
          iVar3 = -1;
          iVar1 = 0;
          if (0 < iVar2) {
            do {
              iVar4 = iVar1;
              if (enemies[(long)iVar1].active == 0) {
                iVar4 = iVar2;
                iVar3 = iVar1;
              }
              iVar1 = iVar4 + 1;
            } while (iVar1 < iVar2);
            iVar1 = iVar2;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar2 + 1;
            iVar1 = iVar2 + 1;
            iVar3 = iVar2;
          }
        }
        enemies[(long)iVar3].field0 = 2;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        if (iVar1 == 0) {
          enemy_count = 1;
          iVar2 = 1;
          iVar3 = iVar1;
        }
        else {
          iVar3 = -1;
          iVar2 = 0;
          if (0 < iVar1) {
            do {
              iVar4 = iVar2;
              if (enemies[(long)iVar2].active == 0) {
                iVar4 = iVar1;
                iVar3 = iVar2;
              }
              iVar2 = iVar4 + 1;
            } while (iVar2 < iVar1);
            iVar2 = iVar1;
          }
          if (!(iVar3 != -1)) {
            enemy_count = iVar1 + 1;
            iVar2 = iVar1 + 1;
            iVar3 = iVar1;
          }
        }
        enemies[(long)iVar3].field0 = 4;
        enemies[(long)iVar3].distance = 4000;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        iVar1 = iVar2;
        if (iVar2 != 0) {
          iVar1 = -1;
          iVar3 = 0;
          if (iVar2 < 1) goto LAB_0042d8cb;
          do {
            iVar4 = iVar3;
            if (enemies[(long)iVar3].active == 0) {
              iVar4 = iVar2;
              iVar1 = iVar3;
            }
            iVar3 = iVar4 + 1;
          } while (iVar3 < iVar2);
          goto LAB_0042a98c;
        }
      }
LAB_0042ae6c:
      enemy_count = 1;
    }
    pgVar5 = &enemies[(long)iVar1];
    pgVar5->field0 = 5;
  }
  pgVar5->distance = 4000;
  pgVar5->width = 200;
  pgVar5->fieldc = 0;
  pgVar5->active = 1;
  wave_delay = 0x3c;
  wave_delay = (wave_delay * 0x14) / field_2878;
  return;
}
