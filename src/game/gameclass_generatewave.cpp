// gameclass::generatewave — obstacle-wave spawner, split out of gameclass.cpp so
// it can be cleaned per-wave. Every wall/marker is placed with
// spawnwall(side, distance, width, kind): distances in track units (walls
// spawn at ~4000 = just outside the visible ring and march inward), widths in
// the same units (200 = a standard wall), wave_delay in wave-sequencer ticks.
// All literals are decimal, including the wave IDs dispatched on param_1.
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
      if (param_1 == 403) {
        spawnwall(20, 4000, 1, 0);              // lose-a-side marker
        spawnwall(0, 4800, 200, 0);
        spawnwall(1, 4800, 200, 0);
        spawnwall(2, 4800, 200, 0);
        spawnwall(4, 4800, 200, 0);
        wave_delay = 5;
        field_5414 = 1;
        wave_delay = (wave_delay * 20) / field_2878;
        return;
      }
      else {
        if (param_1 < 404) {
          if (param_1 == 301) {
            int variant = (int)ofRandom(5.0f);
            wave_pattern_seed = variant;
            int seed = (int)ofRandom(4.0f);
            wave_pattern_seed = seed;
            if (variant == 0) {
              spawnwall(seed, 4000, 200, 0);
              spawnwall(seed, 4400, 200, 0);
              spawnwall((seed + 2) % 4, 4000, 200, 0);
              spawnwall((seed + 2) % 4, 4400, 200, 0);
              wave_delay = 70;
            } else if (variant == 1) {
              spawnwall(seed % 4, 4000, 200, 0);
              spawnwall((seed + 2) % 4, 4600, 200, 0);
              spawnwall((seed + 1) % 4, 4000, 200, 0);
              spawnwall((seed + 3) % 4, 4000, 200, 0);
              wave_delay = 85;
            } else if (variant == 2) {
              spawnwall(seed % 4, 4000, 200, 0);
              spawnwall((seed + 1) % 4, 4000, 200, 0);
              spawnwall((seed + 2) % 4, 4000, 200, 0);
              spawnwall((seed + 1) % 4, 4600, 200, 0);
              spawnwall((seed + 2) % 4, 4600, 200, 0);
              spawnwall((seed + 3) % 4, 4600, 200, 0);
              wave_delay = 85;
            } else if (variant == 3) {
              spawnwall(seed % 4, 4000, 200, 0);
              spawnwall((seed + 1) % 4, 4000, 200, 0);
              spawnwall((seed + 2) % 4, 4000, 200, 0);
              wave_delay = 60;
            } else {
              for (int ring = 0; ring < 5; ring++) {
                int dist = 4000 + ring * 1000;
                spawnwall(seed % 4, dist, 200, 0);
                spawnwall((ring % 2 == 0 ? seed + 1 : seed + 2) % 4, dist, 200, 0);
                spawnwall((ring % 2 == 0 ? seed + 2 : seed + 3) % 4, dist, 200, 0);
              }
              wave_delay = 250;
            }
            wave_delay = (wave_delay * 20) / field_2878;
            return;
          }
          else {
            if (301 < param_1) {
              if (param_1 == 400) {
                spawnwall(20, 4000, 1, 0);
                spawnwall(0, 4800, 200, 0);
                spawnwall(1, 4800, 200, 0);
                spawnwall(2, 4800, 200, 0);
                return;
              }
              else {
                if (param_1 < 401) {
                  if (param_1 != 302) {
                    wave_delay = (wave_delay * 20) / field_2878;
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
                    enemies[lVar9].distance = 4400;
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
                        wave_delay = (wave_delay * 20) / field_2878;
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
                    enemies[(long)iVar7].distance = 4600;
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
                    pgVar5->distance = 4600;
                    pgVar5->width = 200;
                    pgVar5->fieldc = 0;
                    pgVar5->active = 1;
                    wave_delay = 85;
                    wave_delay = (wave_delay * 20) / field_2878;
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
                  enemies[(long)iVar4].distance = 4600;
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
                  wave_delay = 85;
                  wave_delay = (wave_delay * 20) / field_2878;
                  return;
                }
                if (param_1 == 401) {
                  spawnwall(20, 4000, 1, 0);
                  spawnwall(0, 4800, 200, 0);
                  spawnwall(2, 4800, 200, 0);
                  spawnwall(3, 4800, 200, 0);
                  return;
                }
                else {
                  if (param_1 != 402) {
                    wave_delay = (wave_delay * 20) / field_2878;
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
                  enemies[lVar9].field0 = 20;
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
                  enemies[lVar9].distance = 4800;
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
                  enemies[lVar9].distance = 4800;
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
                  enemies[lVar9].distance = 4800;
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
                  pgVar5->distance = 4800;
                  return;
                }
              }
            }
            if (param_1 == 202) {
              {
                int outer = (int)ofRandom(4.0f);
                wave_pattern_seed = outer;
                int seed = (int)ofRandom(6.0f);
                wave_pattern_seed = seed;
                if (outer == 0) {
                  spawnwall(seed, 4000, 200, 0);
                  spawnwall(seed, 4400, 200, 0);
                  spawnwall((seed + 3) % 6, 4000, 200, 0);
                  spawnwall((seed + 3) % 6, 4400, 200, 0);
                  wave_delay = 70;
                } else if (outer == 1) {
                  for (int k = 1; k <= 5; k++) spawnwall((seed + k) % 6, 4000, 200, 0);
                  wave_delay = 60;
                } else if (outer == 2) {
                  spawnwall(seed % 6, 4000, 200, 0);
                  spawnwall((seed + 2) % 6, 4000, 200, 0);
                  spawnwall((seed + 4) % 6, 4000, 200, 0);
                  spawnwall(seed % 6, 4400, 200, 0);
                  spawnwall((seed + 2) % 6, 4400, 200, 0);
                  spawnwall((seed + 4) % 6, 4400, 200, 0);
                  wave_delay = 60;
                } else {
                  spawnwall(seed % 6, 4000, 200, 0);
                  spawnwall((seed + 1) % 6, 4000, 200, 0);
                  spawnwall((seed + 2) % 6, 4000, 200, 0);
                  spawnwall((seed + 4) % 6, 4000, 200, 0);
                  wave_delay = 60;
                }
                wave_delay = (wave_delay * 20) / field_2878;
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
              pgVar5->distance = 4400;
              pgVar5->width = 200;
              pgVar5->fieldc = 0;
              pgVar5->active = 1;
              wave_delay = 70;
              wave_delay = (wave_delay * 20) / field_2878;
              return;
LAB_0042bc28:
              iVar2 = iVar3;
              enemy_count = iVar2 + 1;
LAB_0041b378:
              lVar9 = (long)iVar2;
            }
            else {
              if (param_1 < 202) {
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
                          wave_delay = (wave_delay * 20) / field_2878;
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
                wave_delay = 60;
                wave_delay = (wave_delay * 20) / field_2878;
                return;
              }
              if (param_1 != 205) {
                if (param_1 == 300) {
                  int variant = (int)ofRandom(5.0f);
                  wave_pattern_seed = variant;
                  int seed = (int)ofRandom(5.0f);
                  wave_pattern_seed = seed;
                  if (variant == 0) {
                    spawnwall(seed, 4000, 200, 0);
                    spawnwall(seed, 4400, 200, 0);
                    spawnwall((seed + 3) % 5, 4000, 200, 0);
                    spawnwall((seed + 3) % 5, 4400, 200, 0);
                    wave_delay = 70;
                  } else if (variant == 1) {
                    spawnwall((seed + 1) % 5, 4000, 200, 0);
                    spawnwall((seed + 2) % 5, 4000, 200, 0);
                    spawnwall((seed + 3) % 5, 4000, 200, 0);
                    spawnwall((seed + 4) % 5, 4000, 200, 0);
                    wave_delay = 60;
                  } else if (variant == 2) {
                    spawnwall(seed % 5, 4000, 200, 0);
                    spawnwall((seed + 2) % 5, 4000, 200, 0);
                    spawnwall((seed + 4) % 5, 4000, 200, 0);
                    spawnwall(seed % 5, 4400, 200, 0);
                    spawnwall((seed + 2) % 5, 4400, 200, 0);
                    spawnwall((seed + 4) % 5, 4400, 200, 0);
                    wave_delay = 60;
                  } else if (variant == 3) {
                    spawnwall(seed % 5, 4000, 200, 0);
                    spawnwall((seed + 1) % 5, 4000, 200, 0);
                    spawnwall((seed + 2) % 5, 4000, 200, 0);
                    spawnwall((seed + 4) % 5, 4000, 200, 0);
                    wave_delay = 60;
                  } else {
                    // ring 0 and 2 skip (seed+3)%5; ring 1 skips seed%5 (NOT a
                    // shift of the other rings' pattern -- verified vs source).
                    static const int kOffsets[3][4] = {{0,1,2,4},{1,2,3,4},{0,1,2,4}};
                    for (int ring = 0; ring < 3; ring++) {
                      int dist = 4000 + ring * 1000;
                      for (int k = 0; k < 4; k++)
                        spawnwall((seed + kOffsets[ring][k]) % 5, dist, 200, 0);
                    }
                    wave_delay = 160;
                  }
                  wave_delay = (wave_delay * 20) / field_2878;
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
                wave_delay = 60;
                wave_delay = (wave_delay * 20) / field_2878;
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
                wave_delay = (wave_delay * 20) / field_2878;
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
          wave_delay = 60;
          wave_delay = (wave_delay * 20) / field_2878;
          return;
        }
        if (param_1 == 502) {
          fVar11 = (float)ofRandom(3.0f);
          iVar1 = (int)fVar11;
          iVar2 = enemy_count;
          wave_pattern_seed = iVar1;
          spawnwall(iVar1 % 3, 4000, 3200, 0);
          iVar2 = (iVar1 + 1) % 3;
          spawnwall(iVar2, 4000, 200, 0);
          iVar1 = (iVar1 + 2) % 3;
          spawnwall(iVar1, 4600, 200, 0);
          spawnwall(iVar2, 5200, 200, 0);
          spawnwall(iVar1, 5800, 200, 0);
          spawnwall(iVar2, 6400, 200, 0);
          spawnwall(iVar1, 7000, 200, 0);
          wave_delay = 300;
          wave_delay = (wave_delay * 20) / field_2878;
          return;
        }
        if (502 < param_1) {
          if (param_1 == 601) {
            iVar2 = enemy_count;
            spawnwall(0, 4000, 100, 0);
            spawnwall(0, 4150, 100, 0);
            spawnwall(0, 4300, 100, 0);
            spawnwall(0, 4450, 100, 0);
            spawnwall(0, 4600, 100, 0);
            spawnwall(0, 4750, 100, 0);
            spawnwall(0, 4900, 100, 0);
            spawnwall(0, 5050, 100, 0);
            spawnwall(0, 5200, 100, 0);
            spawnwall(0, 5350, 100, 0);
            spawnwall(3, 4000, 100, 0);
            spawnwall(3, 4150, 100, 0);
            spawnwall(3, 4300, 100, 0);
            spawnwall(3, 4450, 100, 0);
            spawnwall(3, 4600, 100, 0);
            spawnwall(3, 4750, 100, 0);
            spawnwall(3, 4900, 100, 0);
            spawnwall(3, 5050, 100, 0);
            spawnwall(3, 5200, 100, 0);
            spawnwall(3, 5350, 100, 0);
            wave_delay = 120;
            wave_delay = (wave_delay * 20) / field_2878;
            return;
          }
          if (601 < param_1) {
            if (param_1 == 1000) {
              iVar2 = enemy_count;
              spawnwall(0, 4000, 5000, 0);
              spawnwall(1, 4000, 5000, 0);
              spawnwall(2, 4000, 5000, 0);
              spawnwall(3, 4000, 5000, 0);
              spawnwall(4, 4000, 5000, 0);
              spawnwall(5, 4000, 5000, 0);
              wave_delay = 1200;
              wave_delay = (wave_delay * 20) / field_2878;
              return;
            }
            if (param_1 != 1001) {
              wave_delay = (wave_delay * 20) / field_2878;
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
            wave_delay = 50;
            wave_delay = (wave_delay * 20) / field_2878;
            return;
          }
          if (param_1 != 600) {
            wave_delay = (wave_delay * 20) / field_2878;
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
          enemies[lVar9].distance = 5200;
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
          enemies[lVar9].distance = 5200;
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
          pgVar5->distance = 5200;
          pgVar5->width = 400;
          pgVar5->fieldc = 0;
          pgVar5->active = 1;
          wave_delay = 120;
          wave_delay = (wave_delay * 20) / field_2878;
          return;
        }
        if (param_1 == 407) {
          spawnwall(21, 4000, 1, 0);              // grow-a-side marker
          for (int ring = 0; ring < 3; ring++)
            for (int side = 0; side < 5; side++)
              spawnwall(side, 4800 + ring * 400, 200, 0);
          wave_delay = 5;
          field_5414 = 1;
          wave_delay = (wave_delay * 20) / field_2878;
          return;
        }
        else {
          if (407 < param_1) {
            if (param_1 == 500) {
              int seed = (int)ofRandom(5.0f);
              wave_pattern_seed = seed;
              spawnwall(seed % 5, 4000, 400, 0);
              spawnwall((seed + 1) % 5, 4000, 800, 0);
              spawnwall((seed + 2) % 5, 4000, 400, 0);
              spawnwall((seed + 3) % 5, 5000, 400, 0);
              spawnwall((seed + 4) % 5, 5000, 400, 0);
              spawnwall((seed + 2) % 5, 5200, 400, 0);
              spawnwall(seed % 5, 5200, 400, 0);
              wave_delay = 120;
              wave_delay = (wave_delay * 20) / field_2878;
              return;
            }
            if (param_1 != 501) {
              wave_delay = (wave_delay * 20) / field_2878;
              return;
            }
            fVar11 = (float)ofRandom(100.0f);
            if ((int)fVar11 < 51) {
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
              enemies[lVar9].distance = 4600;
              enemies[lVar9].width = 1400;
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
              enemies[lVar9].distance = 5200;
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
              enemies[lVar9].distance = 4600;
              enemies[lVar9].width = 1400;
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
              enemies[lVar9].distance = 5200;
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
            enemies[lVar9].distance = 5800;
            enemies[lVar9].width = 200;
            enemies[lVar9].fieldc = 0;
            enemies[lVar9].active = 1;
            wave_delay = 160;
            wave_delay = (wave_delay * 20) / field_2878;
            return;
          }
          if (param_1 != 406) {
            wave_delay = (wave_delay * 20) / field_2878;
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
          enemies[lVar9].field0 = 21;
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
          enemies[lVar9].distance = 4800;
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
          enemies[lVar9].distance = 4800;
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
          enemies[lVar9].distance = 4800;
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
          enemies[lVar9].distance = 4800;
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
          enemies[lVar9].distance = 5200;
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
          enemies[lVar9].distance = 5200;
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
          enemies[lVar9].distance = 5200;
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
          enemies[lVar9].distance = 5200;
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
          enemies[lVar9].distance = 5600;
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
          enemies[lVar9].distance = 5600;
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
          enemies[lVar9].distance = 5600;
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
        pgVar5->distance = 5600;
      }
      pgVar5->width = 200;
      pgVar5->fieldc = 0;
      pgVar5->active = 1;
      wave_delay = 5;
      field_5414 = 1;
      wave_delay = (wave_delay * 20) / field_2878;
      return;
    }
    if (param_1 == 108) {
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
      spawnwall(iVar3 % 6, 4800, 2400, 0);
      spawnwall(iVar1, 4800, 600, 0);
      spawnwall(iVar2, 5000, 400, 0);
      spawnwall(iVar7, 5000, 400, 0);
      spawnwall(iVar8, 4800, 600, 0);
      spawnwall(iVar2, 6000, 400, 0);
      spawnwall(iVar4, 5800, 1000, 0);
      spawnwall(iVar7, 6000, 400, 0);
      spawnwall(iVar1, 6800, 400, 0);
      spawnwall(iVar8, 6800, 400, 0);
      wave_delay = 200;
      wave_delay = (wave_delay * 20) / field_2878;
      return;
    }
    if (param_1 < 109) {
      if (param_1 == 103) {
        visual_pulse_trigger = 1;
        addenemy(22,-1000,1,0);
        fVar11 = (float)ofRandom(6.0f);
        wave_pattern_seed = (int)fVar11;
        addenemy((int)fVar11 % 6,0,3520,0);
        addenemy((wave_pattern_seed + 3) % 6,0,3520,0);
        addenemy((wave_pattern_seed + 1) % 6,0,300,0);
        addenemy((wave_pattern_seed + 2) % 6,800,300,0);
        addenemy((wave_pattern_seed + 1) % 6,1600,300,0);
        addenemy((wave_pattern_seed + 2) % 6,2400,300,0);
        addenemy((wave_pattern_seed + 1) % 6,3200,300,0);
        addenemy((wave_pattern_seed + 4) % 6,0,300,0);
        addenemy((wave_pattern_seed + 5) % 6,800,300,0);
        addenemy((wave_pattern_seed + 4) % 6,1600,300,0);
        addenemy((wave_pattern_seed + 5) % 6,2400,300,0);
        addenemy((wave_pattern_seed + 4) % 6,3200,300,0);
        wave_delay = 240;
        wave_delay = (wave_delay * 20) / field_2878;
        return;
      }
      if (param_1 < 104) {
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
          wave_delay = 50;
        }
        else if (param_1 < 101) {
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
            addenemy((wave_pattern_seed + 1) % 6,1200,200,0);
            addenemy(wave_pattern_seed % 6,1200,200,0);
            addenemy((wave_pattern_seed + 5) % 6,1200,200,0);
            addenemy((wave_pattern_seed + 4) % 6,1200,200,0);
            addenemy((wave_pattern_seed + 3) % 6,1200,200,0);
            addenemy((wave_pattern_seed + 2) % 6,1800,200,0);
            addenemy((wave_pattern_seed + 1) % 6,1800,200,0);
            addenemy(wave_pattern_seed % 6,1800,200,0);
            addenemy((wave_pattern_seed + 5) % 6,1800,200,0);
            addenemy((wave_pattern_seed + 4) % 6,1800,200,0);
            addenemy((wave_pattern_seed + 3) % 6,2400,200,0);
            addenemy((wave_pattern_seed + 2) % 6,2400,200,0);
            addenemy((wave_pattern_seed + 1) % 6,2400,200,0);
            addenemy(wave_pattern_seed % 6,2400,200,0);
            addenemy((wave_pattern_seed + 5) % 6,2400,200,0);
            addenemy((wave_pattern_seed + 4) % 6,3000,200,0);
            addenemy((wave_pattern_seed + 3) % 6,3000,200,0);
            addenemy((wave_pattern_seed + 2) % 6,3000,200,0);
            addenemy((wave_pattern_seed + 1) % 6,3000,200,0);
            addenemy(wave_pattern_seed % 6,3000,200,0);
            wave_delay = 200;
          }
        }
        else if (param_1 == 101) {
          fVar11 = (float)ofRandom(6.0f);
          wave_pattern_seed = (int)fVar11;
          addenemy((int)fVar11 % 6,0,200,0);
          addenemy((wave_pattern_seed + 1) % 6,0,200,0);
          addenemy((wave_pattern_seed + 2) % 6,0,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0,200,0);
          addenemy((wave_pattern_seed + 5) % 6,0,200,0);
          addenemy((wave_pattern_seed + 3) % 6,1200,200,0);
          addenemy((wave_pattern_seed + 4) % 6,1200,200,0);
          addenemy((wave_pattern_seed + 5) % 6,1200,200,0);
          addenemy((wave_pattern_seed + 7) % 6,1200,200,0);
          addenemy((wave_pattern_seed + 8) % 6,1200,200,0);
          addenemy(wave_pattern_seed % 6,2400,200,0);
          addenemy((wave_pattern_seed + 1) % 6,2400,200,0);
          addenemy((wave_pattern_seed + 2) % 6,2400,200,0);
          addenemy((wave_pattern_seed + 4) % 6,2400,200,0);
          addenemy((wave_pattern_seed + 5) % 6,2400,200,0);
          wave_delay = 200;
        }
        else if (param_1 == 102) {
          fVar11 = (float)ofRandom(6.0f);
          wave_pattern_seed = (int)fVar11;
          addenemy((int)fVar11 % 6,0,200,0);
          addenemy((wave_pattern_seed + 2) % 6,0,200,0);
          addenemy((wave_pattern_seed + 4) % 6,0,200,0);
          addenemy((wave_pattern_seed + 1) % 6,600,200,0);
          addenemy((wave_pattern_seed + 3) % 6,600,200,0);
          addenemy((wave_pattern_seed + 5) % 6,600,200,0);
          addenemy(wave_pattern_seed % 6,1200,200,0);
          addenemy((wave_pattern_seed + 2) % 6,1200,200,0);
          addenemy((wave_pattern_seed + 4) % 6,1200,200,0);
          addenemy((wave_pattern_seed + 1) % 6,1800,200,0);
          addenemy((wave_pattern_seed + 3) % 6,1800,200,0);
          addenemy((wave_pattern_seed + 5) % 6,1800,200,0);
          addenemy(wave_pattern_seed % 6,2400,200,0);
          addenemy((wave_pattern_seed + 2) % 6,2400,200,0);
          addenemy((wave_pattern_seed + 4) % 6,2400,200,0);
          addenemy((wave_pattern_seed + 1) % 6,3200,400,0);
          addenemy((wave_pattern_seed + 4) % 6,3200,400,0);
          wave_delay = 220;
        }
        wave_delay = (wave_delay * 20) / field_2878;
        return;
      }
      if (param_1 == 105) {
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
        spawnwall(iVar3 % 6, 4800, 300, 0);
        spawnwall(iVar1, 5000, 300, 0);
        spawnwall(iVar2, 5200, 300, 0);
        spawnwall(iVar4, 5400, 300, 0);
        spawnwall(iVar7, 5600, 300, 0);
        spawnwall(iVar8, 5800, 300, 0);
        spawnwall(iVar3 % 6, 6000, 300, 0);
        spawnwall(iVar1, 6200, 1100, 0);
        spawnwall(iVar2, 6400, 900, 0);
        spawnwall(iVar4, 6600, 700, 0);
        spawnwall(iVar7, 6800, 500, 0);
        spawnwall(iVar8, 7000, 300, 0);
        wave_delay = 300;
        wave_delay = (wave_delay * 20) / field_2878;
        return;
      }
      if (param_1 < 105) {
        visual_pulse_trigger = 1;
        addenemy(22,-1000,1,0);
        fVar11 = (float)ofRandom(6.0f);
        wave_pattern_seed = (int)fVar11;
        addenemy(((int)fVar11 + 1) % 6,0,200,0);
        addenemy((wave_pattern_seed + 2) % 6,0,200,0);
        addenemy((wave_pattern_seed + 3) % 6,0,200,0);
        addenemy((wave_pattern_seed + 4) % 6,0,200,0);
        addenemy((wave_pattern_seed + 5) % 6,0,3010,0);
        addenemy(wave_pattern_seed % 6,1400,200,0);
        addenemy((wave_pattern_seed + 1) % 6,1400,200,0);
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
        enemies[lVar9].distance = 5400;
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
        enemies[lVar9].distance = 5400;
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
        enemies[lVar9].distance = 6800;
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
        enemies[lVar9].distance = 6800;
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
        enemies[lVar9].distance = 6800;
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
        enemies[(long)iVar3].distance = 6800;
        enemies[(long)iVar3].width = 200;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        wave_delay = 240;
        wave_delay = (wave_delay * 20) / field_2878;
        return;
      }
      if (param_1 == 106) {
        fVar11 = (float)ofRandom(6.0f);
        iVar3 = (int)fVar11;
        wave_pattern_seed = iVar3;
        iVar2 = enemy_count;
        iVar1 = (iVar3 + 5) % 6;
        spawnwall(iVar1, 4000, 200, 0);
        iVar2 = (iVar3 + 4) % 6;
        spawnwall(iVar2, 4000, 350, 0);
        iVar4 = (iVar3 + 3) % 6;
        spawnwall(iVar4, 4000, 600, 0);
        iVar7 = (iVar3 + 2) % 6;
        spawnwall(iVar7, 4000, 750, 0);
        iVar8 = (iVar3 + 1) % 6;
        spawnwall(iVar8, 4000, 900, 0);
        spawnwall(iVar3 % 6, 4750, 200, 0);
        spawnwall(iVar1, 4900, 200, 0);
        spawnwall(iVar2, 5050, 200, 0);
        spawnwall(iVar4, 5200, 200, 0);
        spawnwall(iVar7, 5350, 200, 0);
        spawnwall(iVar8, 5500, 200, 0);
        spawnwall(iVar3 % 6, 5650, 200, 0);
        spawnwall(iVar1, 5800, 910, 0);
        spawnwall(iVar2, 5950, 760, 0);
        spawnwall(iVar4, 6100, 610, 0);
        spawnwall(iVar7, 6250, 450, 0);
        spawnwall(iVar8, 6400, 300, 0);
        wave_delay = 200;
        wave_delay = (wave_delay * 20) / field_2878;
        return;
      }
      if (param_1 != 107) {
        wave_delay = (wave_delay * 20) / field_2878;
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
      enemies[lVar9].width = 1400;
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
      enemies[lVar9].width = 1800;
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
      enemies[lVar9].distance = 5400;
      enemies[lVar9].width = 1600;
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
      enemies[lVar9].distance = 5400;
      enemies[lVar9].width = 1600;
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
      wave_delay = (wave_delay * 20) / field_2878;
      return;
    }
    if (param_1 == 113) {
      {
        spawnwall(22, 3000, 1, 0);
        int seed = (int)ofRandom(6.0f);
        wave_pattern_seed = seed;
        for (int ring = 0; ring < 6; ring++) {
          int dist = 4000 + ring * 600;
          int gap = (seed + ring) % 6;
          for (int k = 5; k >= 1; k--)
            spawnwall((gap + k) % 6, dist, 200, 0);
        }
        wave_delay = 200;
        wave_delay = (wave_delay * 20) / field_2878;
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
      if (param_1 < 114) {
        if (param_1 == 110) {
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
            wave_delay = 180;
            wave_delay = (wave_delay * 20) / field_2878;
            return;
          }
          // goto-only tail below: still targeted by 111's generic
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
          if (109 < param_1) {
            if (param_1 != 111) {
              if (param_1 != 112) {
                wave_delay = (wave_delay * 20) / field_2878;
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
              enemies[lVar9].field0 = 22;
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
              enemies[lVar9].distance = 4600;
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
              enemies[lVar9].distance = 4600;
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
              enemies[lVar9].distance = 4600;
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
              enemies[lVar9].distance = 4600;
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
              enemies[lVar9].distance = 4600;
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
              enemies[lVar9].distance = 5200;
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
              enemies[lVar9].distance = 5200;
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
              enemies[lVar9].distance = 5200;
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
              enemies[lVar9].distance = 5200;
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
              enemies[lVar9].distance = 5200;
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
              enemies[lVar9].distance = 5800;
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
              enemies[lVar9].distance = 5800;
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
              enemies[lVar9].distance = 5800;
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
              enemies[lVar9].distance = 5800;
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
              enemies[lVar9].distance = 5800;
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
              enemies[lVar9].distance = 6400;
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
              enemies[lVar9].distance = 6400;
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
              enemies[lVar9].distance = 6400;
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
              enemies[lVar9].distance = 6400;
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
              enemies[lVar9].distance = 6400;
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
              spawnwall(22, 3000, 1, 0);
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
              wave_delay = 200;
              wave_delay = (wave_delay * 20) / field_2878;
              return;
            }
            // dead code below (early return above always fires first) --
            // kept verbatim: 110's rare (iVar2==0) edge case goto's into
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
            enemies[lVar9].field0 = 22;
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
            enemies[lVar9].width = 3200;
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
            enemies[lVar9].distance = 4600;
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
            enemies[lVar9].distance = 4600;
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
            enemies[lVar9].distance = 4600;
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
            enemies[lVar9].distance = 5200;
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
            enemies[lVar9].distance = 5200;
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
            enemies[lVar9].distance = 5200;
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
            enemies[lVar9].distance = 5800;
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
            enemies[lVar9].distance = 5800;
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
            enemies[lVar9].distance = 5800;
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
            enemies[lVar9].distance = 6400;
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
            enemies[lVar9].distance = 6400;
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
            enemies[lVar9].distance = 6400;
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
          enemies[lVar9].distance = 4600;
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
          enemies[lVar9].distance = 4600;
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
          enemies[lVar9].distance = 4900;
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
          enemies[lVar9].distance = 4900;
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
          enemies[lVar9].distance = 5200;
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
          enemies[lVar9].distance = 5200;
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
          enemies[lVar9].distance = 5500;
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
          enemies[lVar9].distance = 5500;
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
          enemies[lVar9].distance = 5800;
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
          enemies[lVar9].distance = 5800;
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
          enemies[lVar9].distance = 6100;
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
          enemies[lVar9].distance = 6100;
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
          enemies[lVar9].distance = 6400;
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
        enemies[(long)iVar3].distance = 6400;
        enemies[(long)iVar3].width = 300;
        enemies[(long)iVar3].fieldc = 0;
        enemies[(long)iVar3].active = 1;
        wave_delay = 180;
        wave_delay = (wave_delay * 20) / field_2878;
        return;
      }
      if (param_1 == 121) {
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
          wave_delay = 200;
          wave_delay = (wave_delay * 20) / field_2878;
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
        if (121 < param_1) {
          if (param_1 == 123) {
            fVar11 = (float)ofRandom(6.0f);
            iVar1 = (int)fVar11;
            iVar2 = enemy_count;
            wave_pattern_seed = iVar1;
            spawnwall(iVar1 % 6, 4000, 5400, 0);
            spawnwall((iVar1 + 5) % 6, 4000, 5400, 0);
            iVar3 = (iVar1 + 1) % 6;
            spawnwall(iVar3, 4000, 200, 0);
            iVar2 = (iVar1 + 2) % 6;
            spawnwall(iVar2, 4000, 200, 0);
            iVar4 = (iVar1 + 3) % 6;
            spawnwall(iVar4, 4000, 200, 0);
            spawnwall(iVar2, 5200, 200, 0);
            spawnwall(iVar4, 5200, 400, 0);
            iVar1 = (iVar1 + 4) % 6;
            spawnwall(iVar1, 5200, 600, 0);
            spawnwall(iVar3, 6400, 600, 0);
            spawnwall(iVar2, 6400, 400, 0);
            spawnwall(iVar4, 6400, 200, 0);
            spawnwall(iVar2, 7600, 200, 0);
            spawnwall(iVar4, 7600, 400, 0);
            spawnwall(iVar1, 7600, 600, 0);
            spawnwall(iVar3, 8800, 600, 0);
            spawnwall(iVar2, 8800, 400, 0);
            spawnwall(iVar4, 8800, 200, 0);
            wave_delay = 350;
            wave_delay = (wave_delay * 20) / field_2878;
            return;
          }
          if (param_1 != 125) {
            wave_delay = (wave_delay * 20) / field_2878;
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
          enemies[lVar9].distance = 4600;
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
          enemies[lVar9].distance = 4600;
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
          enemies[lVar9].distance = 4600;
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
          enemies[lVar9].distance = 4600;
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
          enemies[lVar9].distance = 5200;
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
          enemies[lVar9].distance = 5200;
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
          enemies[lVar9].distance = 5200;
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
          enemies[lVar9].distance = 5200;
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
          enemies[lVar9].distance = 5800;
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
          enemies[lVar9].distance = 5800;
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
          enemies[lVar9].distance = 5800;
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
          enemies[lVar9].distance = 5800;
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
          enemies[lVar9].distance = 6400;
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
          enemies[lVar9].distance = 6400;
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
          enemies[lVar9].distance = 6400;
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
          enemies[lVar9].distance = 6400;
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
          wave_delay = 220;
          wave_delay = (wave_delay * 20) / field_2878;
          return;
        }
        if (param_1 != 120) {
          wave_delay = (wave_delay * 20) / field_2878;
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
        enemies[lVar9].distance = 4600;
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
        enemies[lVar9].distance = 4600;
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
        enemies[lVar9].distance = 4600;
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
        enemies[lVar9].distance = 4600;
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
        enemies[lVar9].distance = 5200;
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
        enemies[lVar9].distance = 5200;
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
        enemies[lVar9].distance = 5200;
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
        enemies[lVar9].distance = 5200;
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
        enemies[lVar9].distance = 5800;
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
        enemies[lVar9].distance = 5800;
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
        enemies[lVar9].distance = 5800;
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
        enemies[lVar9].distance = 5800;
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
        enemies[lVar9].distance = 6400;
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
        enemies[lVar9].distance = 6400;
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
        enemies[lVar9].distance = 6400;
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
        enemies[lVar9].distance = 6400;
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
    wave_delay = (wave_delay * 20) / field_2878;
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
          wave_delay = 60;
          wave_delay = (wave_delay * 20) / field_2878;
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
  wave_delay = 60;
  wave_delay = (wave_delay * 20) / field_2878;
  return;
}
