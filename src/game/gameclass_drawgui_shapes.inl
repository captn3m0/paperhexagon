
static void gameclass_drawgui_shapes_impl(char *self, char *param_1, char *param_2)

{
  size_t __n;
  void *pvVar1;
  int iVar2;
  int iVar3;
  int uVar4;
  int iVar5;
  int iVar6;
  void **ppvVar7;
  char *pgVar8;
  void *pvVar11;
  int iVar12;
  bool bVar14;
  int iVar15;
  int local_5c;
  long local_58 [2];
  void *local_48 [3];
  
  iVar2 = *(int *)(self + 0x5418) + *(int *)(self + 0x5420) + *(int *)(self + 0x541c);
  *(int *)(self + 0x5424) = 0;
  *(int *)(self + 0x5428) = iVar2;
  if ((*(int *)(self + 0xe4) < 2) || (*(int *)(self + 0xf0) < 300)) {
    iVar12 = *(int *)(self + 0x53bc);
    if (iVar12 < 0) {
      if (iVar12 != -2) goto LAB_00436938;
      if (self[0x5740] == (char)0x0) {
        iVar2 = *(int *)(param_1 + 0x6c);
        iVar12 = *(int *)(self + 0x5544);
        iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x54b0)),1);
        pgVar8 = param_1;
        drawskewpoly_center_button
                  (self,param_1,-0x1e,-5 - *(int *)(self + 0x5544),
                   iVar3 + *(int *)(param_1 + 0x130) + 0x14 + *(int *)(param_1 + 0x144),
                   iVar2 - iVar12,-1);
      }
      drawleftbutton(self,param_1,0x50,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),
                     (bool)self[0x27]);
      drawrightbutton(self,param_1,(*(int *)param_1 + -0x50) - *(int *)(param_1 + 0x70),
                      *(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),(bool)self[0x28]);
      iVar2 = *(int *)param_1;
      iVar12 = *(int *)(param_1 + 0x6c);
      iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5458)),1);
      pgVar8 = param_1;
      drawskewpoly_center_button
                (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,iVar2 + 0x1e,
                 iVar12,-1);
      iVar2 = *(int *)(self + 0x53fc);
      *(int *)(self + 0x118) = 0;
      if (iVar2 == 0) {
        drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
                            *(int *)(param_1 + 0x78),1);
      }
      else if (iVar2 == 5) {
        param_1[0x29fc] = (char)0x1;
        drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
                            *(int *)(param_1 + 0x78),1);
        param_1[0x29fc] = (char)0x0;
      }
      else {
        if (iVar2 != 4) {
          if (iVar2 == 3) {
            if (*(int *)(self + 0x53c8) == 1) {
              drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
                                  *(int *)(param_1 + 0x78),1);
              iVar2 = *(int *)(param_1 + 0x6c);
              iVar12 = *(int *)(param_1 + 0x74);
              iVar3 = *(int *)param_1;
              iVar5 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("HYPER MODE"),1);
              drawskewpoly_left(self,param_1,(iVar3 - iVar5) + -0x23,iVar12 + -0xf,iVar3,
                                iVar2 + 0x4b);
LAB_0043808c:
              goto LAB_004379af;
            }
          }
          else if (iVar2 == 2) {
            if (*(int *)(self + 0x53cc) == 1) {
              param_1[0x29fc] = (char)0x1;
              drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
                                  *(int *)(param_1 + 0x78),1);
              iVar2 = *(int *)(param_1 + 0x6c);
              iVar12 = *(int *)(param_1 + 0x74);
              param_1[0x29fc] = (char)0x0;
              iVar3 = *(int *)param_1;
              iVar5 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("HYPER MODE"),1);
              drawskewpoly_left(self,param_1,(iVar3 - iVar5) + -0x23,iVar12 + -0xf,iVar3,
                                iVar2 + 0x4b);
              goto LAB_0043808c;
            }
          }
          else if ((iVar2 == 1) && (*(int *)(self + 0x53d0) == 1)) {
            drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
                                *(int *)(param_1 + 0x78),1);
            iVar2 = *(int *)(param_1 + 0x6c);
            iVar12 = *(int *)(param_1 + 0x74);
            iVar3 = *(int *)param_1;
            iVar5 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("HYPER MODE"),1);
            pgVar8 = param_1;
            drawskewpoly_left(self,param_1,(iVar3 - iVar5) + -0x23,iVar12 + -0xf,iVar3,iVar2 + 0x4b)
            ;
            goto LAB_004379af;
          }
          drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
                              *(int *)(param_1 + 0x78),1);
          *(int *)(self + 0x118) = 1;
          iVar2 = *(int *)(self + 0x5428);
          goto LAB_00436938;
        }
        drawskewpoly_center(self,param_1,0,*(int *)(param_1 + 0x74),*(int *)param_1,
                            *(int *)(param_1 + 0x78),1);
        iVar2 = *(int *)(param_2 + 0x34) - *(int *)(param_2 + 0x34) % 0x10;
        if (iVar2 < 0) {
          iVar2 = iVar2 + 0xf;
        }
        *(int *)(self + 0x114) = iVar2 >> 4;
      }
LAB_004379af:
      if (*(int *)(self + 0x118) == 0) {
        iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5460)),1);
        *(int *)(self + 0x114) = iVar2 / 2 + 0x28;
        iVar3 = *(int *)(param_1 + 8);
        iVar5 = *(int *)(self + 0x114);
        iVar15 = -1;
        iVar2 = *(int *)(param_1 + 0x78) + 0xf;
        iVar12 = *(int *)(param_1 + 0x78) + 0x14 + *(int *)(param_1 + 0x6c);
        iVar6 = iVar3 - iVar5;
        goto LAB_00437a27;
      }
      goto LAB_004368c5;
    }
    if (self[0x550d] != (char)0x0) {
      if (*(int *)(self + 0x5510) == 1) {
        iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5478)),1);
        *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
        drawskewpoly_center(self,param_1,*(int *)(param_1 + 8) - *(int *)(self + 0x114),
                            *(int *)(self + 0x5400) * -8 + 0x19,
                            *(int *)(param_1 + 8) + *(int *)(self + 0x114),
                            *(int *)(self + 0x5400) * -8 + 0x10 + *(int *)(param_1 + 0x138),1);
      }
      drawleftbutton(self,param_1,0x50,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),
                     (bool)self[0x27]);
      drawrightbutton(self,param_1,(*(int *)param_1 + -0x50) - *(int *)(param_1 + 0x70),
                      *(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),(bool)self[0x28]);
      iVar2 = *(int *)(self + 0x5428);
      goto LAB_00436938;
    }
    if (*(int *)(self + 0x28cc) < 1) {
      if (*(int *)(self + 0x28c8) < 1) {
        if (*(int *)(self + 0x28d4) < 5) {
          iVar2 = *(int *)(self + 0x28d8) + 6;
          *(int *)(self + 0x110) = iVar2;
        }
        else if (*(int *)(self + 0x28b8) ==
                 *(int *)(self + (long)(int)((~-(unsigned int)(self[0x5410] == (char)0x0) & 3) + iVar12
                                            ) * 4 + 0x28a0)) {
          *(int *)(self + 0x110) = 2;
          *(int *)(self + 0x5448) = 0;
          iVar2 = 2;
          *(int *)(self + 0x544c) = *(int *)(self + 0x28b8);
        }
        else {
          iVar2 = *(int *)(param_1 + 0x147e8);
          *(int *)(self + 0x110) = 3;
          if (iVar2 == 3) {
            iVar2 = 3;
          }
          else {
            // "BEST: <time>" — re-render the cached texture only when it changes
            std::string best = std::string("BEST: ") +
                reinterpret_cast<gameclass *>(self)->getbest(*reinterpret_cast<helpclass *>(param_2));
            std::string &cached = *reinterpret_cast<std::string *>(param_1 + 0x143b8);
            if (best != cached) {
              param_1[0x14844] = (char)0x0;
              cached = best;
            }
            iVar2 = *(int *)(self + 0x110);
          }
        }
        uVar4 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(param_1 + (long)iVar2 * 8 + 0x143a0)),1);
        *(int *)(self + 0x118) = uVar4;
        drawguipoly(self,param_1,
                    *(int *)(param_1 + 0x274) + *(int *)(self + 0x118) + *(int *)(param_1 + 600) +
                    *(int *)(self + 0x28d0),0,
                    *(int *)(self + 0x118) + *(int *)(param_1 + 0x274) + *(int *)(self + 0x28d0),
                    *(int *)(param_1 + 0x204) + *(int *)(param_1 + 0x6c),0,
                    *(int *)(param_1 + 0x204) + *(int *)(param_1 + 0x6c),0,0);
        iVar2 = (*(int *)(param_1 + 0x6c) - *(int *)(param_1 + 0x208)) + *(int *)(param_1 + 0x118);
        drawline(self,param_1,*(int *)(param_1 + 0x244),iVar2,
                 (*(int *)(self + 0x118) + *(int *)(param_1 + 0x244)) - *(int *)(param_1 + 0x204),
                 iVar2,1);
        iVar2 = *(int *)(param_1 + 0x204);
        iVar12 = *(int *)(param_1 + 0x244);
        iVar3 = *(int *)(param_1 + 0x6c);
        iVar5 = *(int *)(param_1 + 0x208);
        *(int *)(self + 0x5450) = *(int *)(self + 0x28b8);
        iVar3 = (iVar3 - iVar5) + *(int *)(param_1 + 0x118);
        drawline(self,param_1,iVar12,iVar3,
                 (int)((float)iVar12 +
                      (float)(*(int *)(self + 0x118) - iVar2) *
                      ((float)(*(int *)(self + 0x28b8) - *(int *)(self + 0x5448)) /
                      (float)(*(int *)(self + 0x544c) - *(int *)(self + 0x5448)))),iVar3,7);
      }
      else {
        iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(param_1 + 0x143b0)),2);
        *(int *)(self + 0x118) = iVar2 + *(int *)(param_1 + 0x274);
        drawguipoly(self,param_1,*(int *)(param_1 + 600) + *(int *)(self + 0x118),0,
                    *(int *)(self + 0x118),*(int *)(param_1 + 0xb4),0,*(int *)(param_1 + 0xb4),0,0);
      }
    }
    else {
      iVar2 = *(int *)(self + 0x28d4);
      *(int *)(self + 0x114) = 0;
      if (iVar2 == 1) {
        iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("LINE"),2);
        *(int *)(self + 0x114) = iVar2 + *(int *)(param_1 + 0x274);
        iVar2 = *(int *)(self + 0x28d4);
      }
      if (iVar2 == 2) {
        iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("TRIANGLE"),2);
        *(int *)(self + 0x114) = iVar2 + *(int *)(param_1 + 0x274);
        iVar2 = *(int *)(self + 0x28d4);
      }
      if (iVar2 == 3) {
        iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("SQUARE"),2);
        *(int *)(self + 0x114) = iVar2 + *(int *)(param_1 + 0x274);
        iVar2 = *(int *)(self + 0x28d4);
      }
      if (iVar2 == 4) {
        iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("PENTAGON"),2);
        *(int *)(self + 0x114) = iVar2 + *(int *)(param_1 + 0x274);
        iVar2 = *(int *)(self + 0x28d4);
      }
      if (iVar2 == 5) {
        iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("HEXAGON"),2);
        iVar2 = *(int *)(param_1 + 0x274) + iVar2;
        *(int *)(self + 0x114) = iVar2;
      }
      else {
LAB_004369c2:
        iVar2 = *(int *)(self + 0x114);
      }
      drawguipoly(self,param_1,*(int *)(param_1 + 600) + iVar2,0,iVar2,*(int *)(param_1 + 0xcc),0,
                  *(int *)(param_1 + 0xcc),0,0);
      *(int *)(self + 0x28cc) = *(int *)(self + 0x28cc) + -1;
    }
    ppvVar7 = local_48;
    local_5c = ((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c;
    (*reinterpret_cast<std::string *>(self + 0x108)) = ofToString(((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c);
    iVar2 = (int)(long)(*reinterpret_cast<std::string *>(self + 0x108)).length();
    if ((long)*(int *)(param_1 + 0x2148) != (long)(*reinterpret_cast<std::string *>(self + 0x108)).length()) {
      *(int *)(param_1 + 0x2148) = iVar2;
      *(int *)(param_1 + 0x147ec) = 0xffffffff;
    }
    iVar12 = *(int *)(param_1 + 0x6c);
    iVar2 = (iVar2 + -1) * *(int *)(param_1 + 0xc0);
    *(int *)(self + 0x114) = iVar2;
    if (self[0x5410] == (char)0x0) {
      iVar3 = *(int *)param_1;
      iVar6 = iVar3 - *(int *)(param_1 + 0xa8);
      iVar5 = iVar3 - *(int *)(param_1 + 0x9c);
    }
    else {
      iVar3 = *(int *)param_1;
      iVar6 = iVar3 - *(int *)(param_1 + 0xac);
      iVar5 = iVar3 - *(int *)(param_1 + 0xa0);
    }
    drawguipoly(self,param_1,iVar5 - iVar2,0,iVar6 - iVar2,iVar12 + 2,iVar3,iVar12 + 2,iVar3,0);
    iVar2 = *(int *)param_1;
    drawguipoly(self,param_1,(iVar2 - *(int *)(param_1 + 0x98)) - *(int *)(self + 0x114),0,
                (iVar2 - *(int *)(param_1 + 0xa4)) - *(int *)(self + 0x114),
                *(int *)(param_1 + 0xb4) + 2,iVar2,*(int *)(param_1 + 0xb4) + 2,iVar2,0);
    iVar2 = *(int *)(self + 0x5428);
    goto LAB_00436938;
  }
  iVar12 = *(int *)(self + 0x53bc);
  if (iVar12 == -1) {
    iVar12 = *(int *)(self + 0x53f8);
    if (iVar12 == 0) {
      if (*(int *)(self + 0xc1b4) == 1) {
        iVar2 = *(int *)(param_1 + 0x6c);
        iVar12 = *(int *)(self + 0x5544);
        iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("ACHIEVEMENTS"),1);
        pgVar8 = param_1;
        drawskewpoly_center_button
                  (self,param_1,-0x1e,-5 - *(int *)(self + 0x5544),
                   iVar3 + *(int *)(param_1 + 0x130) + 0x14 + *(int *)(param_1 + 0x144),
                   iVar2 - iVar12,-1);
      }
      iVar2 = *(int *)(param_1 + 0x6c);
      std::string uname = "USERNAME: " + *reinterpret_cast<std::string *>(self + 0x98b0);
      iVar12 = reinterpret_cast<graphicsclass *>(param_1)->len(uname,1);
      pgVar8 = param_1;
      drawskewpoly_center_button
                (self,param_1,-0x1e,-5 - *(int *)(self + 0x5544),
                 iVar12 + *(int *)(param_1 + 0x130) + 0x14,iVar2,-1);
      if (*(int *)(self + 0xc1b4) == 1) {
        iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5460)),1);
        *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
        drawskewpoly_center_button
                  (self,param_1,*(int *)(param_1 + 8) - *(int *)(self + 0x114),
                   *(int *)(param_1 + 0x110) + -5,*(int *)(param_1 + 8) + *(int *)(self + 0x114),
                   *(int *)(param_1 + 0x6c) + *(int *)(param_1 + 0x110),-1);
      }
      else if (*(int *)(self + 0xc1b4) == 0) {
        iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("STAGE SELECT XX"),1);
        *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
        drawskewpoly_center_button
                  (self,param_1,*(int *)(param_1 + 8) - *(int *)(self + 0x114),
                   *(int *)(param_1 + 0x110) + 0x1e,*(int *)(param_1 + 8) + *(int *)(self + 0x114),
                   *(int *)(param_1 + 0x6c) + *(int *)(param_1 + 0x110) + 0x28,-1);
        drawleftbutton(self,param_1,0x50,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),
                       (bool)self[0x27]);
        drawrightbutton(self,param_1,(*(int *)param_1 + -0x50) - *(int *)(param_1 + 0x70),
                        *(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),(bool)self[0x28]);
      }
      iVar2 = *(int *)param_1;
      iVar12 = *(int *)(param_1 + 0x6c);
      iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5490)),1);
      drawskewpoly_center_button
                (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,iVar2 + 0x1e,
                 iVar12,-1);
    }
    else if (iVar12 == 1) {
      if (*(int *)(self + 0xc1b4) == 1) {
        iVar2 = *(int *)(param_1 + 0x6c);
        iVar12 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x54a8)),1);
        pgVar8 = param_1;
        drawskewpoly_center_button
                  (self,param_1,-0x1e,-5,iVar12 + 0x19 + *(int *)(param_1 + 0x144),iVar2,-1);
      }
      drawleftbutton(self,param_1,0x50,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),
                     (bool)self[0x27]);
      drawrightbutton(self,param_1,(*(int *)param_1 + -0x50) - *(int *)(param_1 + 0x70),
                      *(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),(bool)self[0x28]);
      iVar2 = *(int *)param_1;
      iVar12 = *(int *)(param_1 + 0x6c);
      iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5458)),1);
      drawskewpoly_center_button
                (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,iVar2 + 0x1e,
                 iVar12,-1);
    }
    else {
      if (iVar12 == 2) {
        iVar2 = *(int *)param_1;
        iVar12 = *(int *)(param_1 + 0x6c);
        iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5498)),1);
        pgVar8 = param_1;
        drawskewpoly_center_button
                  (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,iVar2 + 0x1e
                   ,iVar12,-1);
        iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x54a0)),1);
        *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
        iVar3 = *(int *)(param_1 + 8);
        iVar5 = *(int *)(self + 0x114);
        iVar15 = -1;
        iVar2 = *(int *)(param_1 + 0xdc) + -5;
        iVar12 = *(int *)(param_1 + 0x6c) + *(int *)(param_1 + 0xdc);
        iVar6 = iVar3 - iVar5;
LAB_00437a27:
        drawskewpoly_center_button(self,param_1,iVar6,iVar2,iVar3 + iVar5,iVar12,iVar15);
        goto LAB_004368c5;
      }
      if (iVar12 == 3) {
        if ((self[0x9a90] != (char)0x0) && (*(int *)(self + 0xc1b4) == 1)) {
          iVar2 = *(int *)(param_1 + 0x6c);
          iVar12 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("FAVOURITE"),1);
          drawskewpoly_center_button
                    (self,param_1,-0x1e,-5,iVar12 + 0x19 + *(int *)(param_1 + 0x144),iVar2,-1);
        }
        iVar2 = *(int *)param_1;
        iVar12 = *(int *)(param_1 + 0x6c);
        iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5498)),1);
        drawskewpoly_center_button
                  (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,iVar2 + 0x1e
                   ,iVar12,-1);
      }
      else {
        if (iVar12 == 4) {
          iVar2 = *(int *)param_1;
          iVar12 = *(int *)(param_1 + 0x6c);
          iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5458)),1);
          pgVar8 = param_1;
          drawskewpoly_center_button
                    (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,
                     iVar2 + 0x1e,iVar12,-1);
          iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("CHANGE TO FULLSCREEN"),1);
          *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
          iVar3 = *(int *)(param_1 + 8);
          iVar5 = *(int *)(self + 0x114);
          iVar15 = 0;
          iVar2 = *(int *)(self + 0xc1b8) * 0x28 + 0xb1;
          iVar6 = iVar3 - iVar5;
          iVar12 = *(int *)(self + 0xc1b8) * 0x28 + 0xb1 + *(int *)(param_1 + 0x6c);
          goto LAB_00437a27;
        }
        if (iVar12 == 5) {
          iVar2 = *(int *)param_1;
          iVar12 = *(int *)(param_1 + 0x6c);
          iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5458)),1);
          pgVar8 = param_1;
          drawskewpoly_center_button
                    (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,
                     iVar2 + 0x1e,iVar12,-1);
          iVar2 = 0;
          if (self[0x550c] != (char)0x0) {
            iVar2 = *(int *)(param_1 + 0x454);
          }
          drawlevel(self,param_1,*(int *)(param_1 + 0x1ae8),iVar2 + *(int *)(param_1 + 0x61c),5,
                    (*(int *)(self + 0xec) * 2) % 0x168,*(int *)(param_1 + 0x238));
          iVar2 = *(int *)(self + 0x5428);
          goto LAB_00436938;
        }
        if (iVar12 == 6) {
          iVar2 = *(int *)param_1;
          iVar12 = *(int *)(param_1 + 0x6c);
          iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5458)),1);
          drawskewpoly_center_button
                    (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,
                     iVar2 + 0x1e,iVar12,-1);
        }
        else {
          if (iVar12 != 7) {
            if (iVar12 != 8) {
              if (iVar12 != 9) goto LAB_00436938;
              drawskewpoly_left(self,param_1,-0x1e,0x145,*(int *)param_1 + 0x1e,
                                *(int *)(param_1 + 0x6c) + 0x14a);
              iVar2 = *(int *)(param_1 + 0x6c);
              iVar12 = *(int *)param_1;
              iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("DEL  END"),1);
              pgVar8 = param_1;
              drawskewpoly_left(self,param_1,(iVar12 + -0x23) - iVar3,iVar2 + 0x14a,iVar12 + 0x1e,
                                iVar2 * 2 + 0x14a);
              iVar2 = *(int *)(self + 0x5744);
              if (iVar2 < 0x1b) {
                iVar2 = iVar2 * 0x1a;
                if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
                  drawbox(self,param_1,iVar2 + 0x1e,0x14a,iVar2 + 0x34,0x163,6,2);
                  iVar2 = *(int *)(self + 0x5428);
                }
                else {
                  drawbox(self,param_1,iVar2 + 0x1c,0x148,iVar2 + 0x36,0x165,6,2);
                  iVar2 = *(int *)(self + 0x5428);
                }
                goto LAB_00436938;
              }
              if (iVar2 == 0x1b) {
                if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
                  drawbox(self,param_1,0x271,0x168,0x2ad,0x181,6,2);
                  iVar2 = *(int *)(self + 0x5428);
                }
                else {
                  drawbox(self,param_1,0x26f,0x166,0x2af,0x183,6,2);
                  iVar2 = *(int *)(self + 0x5428);
                }
                goto LAB_00436938;
              }
              if (iVar2 == 0x1c) {
                if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
                  drawbox(self,param_1,0x2b5,0x168,0x2f1,0x181,6,2);
                  iVar2 = *(int *)(self + 0x5428);
                }
                else {
                  drawbox(self,param_1,0x2b3,0x166,0x2f3,0x183,6,2);
                  iVar2 = *(int *)(self + 0x5428);
                }
                goto LAB_00436938;
              }
              goto LAB_004368c5;
            }
            iVar2 = *(int *)param_1;
            iVar12 = *(int *)(param_1 + 0x6c);
            iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5458)),1);
            drawskewpoly_center_button
                      (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,
                       iVar2 + 0x1e,iVar12,-1);
            iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("CHANGE TO FULLSCREEN"),1);
            *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
            iVar3 = *(int *)(param_1 + 8);
            iVar5 = *(int *)(self + 0x114);
            iVar15 = 0;
            iVar2 = *(int *)(self + 0xc1b8) * 0x28 + 0x6b;
            iVar6 = iVar3 - iVar5;
            iVar12 = *(int *)(self + 0xc1b8) * 0x28 + 0x6b + *(int *)(param_1 + 0x6c);
            goto LAB_00437a27;
          }
          iVar2 = *(int *)param_1;
          iVar12 = *(int *)(param_1 + 0x6c);
          iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5458)),1);
          drawskewpoly_center_button
                    (self,param_1,((iVar2 - iVar3) + -0x14) - *(int *)(param_1 + 0x144),0,
                     iVar2 + 0x1e,iVar12,-1);
        }
      }
    }
LAB_004368c5:
    iVar2 = *(int *)(self + 0x5428);
    goto LAB_00436938;
  }
  if (iVar12 < 0) goto LAB_00436938;
  if (0 < *(int *)(self + 0x551c)) {
    drawskewpoly_left(self,param_1,0,*(int *)(param_1 + 0xd0) + -5,*(int *)param_1,
                      *(int *)(param_1 + 0xd4) + *(int *)(param_1 + 0x6c));
    if (0x3b < *(int *)(self + 0x5520)) {
      iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5480)),1);
      *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
      iVar3 = *(int *)(param_1 + 8);
      iVar5 = *(int *)(self + 0x114);
      iVar15 = -1;
      iVar12 = *(int *)(param_1 + 0x6c) + *(int *)(param_1 + 0xdc);
      iVar6 = iVar3 - iVar5;
      iVar2 = *(int *)(param_1 + 0xdc) + -5;
      goto LAB_00437a27;
    }
    goto LAB_004368c5;
  }
  if (self[0x5740] == (char)0x0) {
    iVar2 = *(int *)(self + 0x5400);
    iVar12 = *(int *)(param_1 + 0x6c);
    iVar3 = *(int *)(self + 0x5544);
    iVar5 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x54b0)),1);
    pgVar8 = param_1;
    drawskewpoly_center_button
              (self,param_1,-*(int *)(param_1 + 0x274),
               *(int *)(self + 0x5400) * -0xf + (-5 - *(int *)(self + 0x5544)),
               iVar5 + *(int *)(param_1 + 0x130) + 0x14 + *(int *)(param_1 + 0x144),
               iVar2 * -0xf + (iVar12 - iVar3),-1);
    iVar12 = *(int *)(self + 0x53bc);
  }
  if (iVar12 == 1) {
    param_1[0x29fc] = (char)0x1;
  }
  drawskewpoly_left(self,param_1,
                    *(int *)(self + 0x5400) * *(int *)(param_1 + 0x2ec) +
                    (((*(int *)param_1 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x72c)) -
                    *(int *)(param_1 + 0x210)),*(int *)(param_1 + 0xe0) - *(int *)(param_1 + 0x210),
                    *(int *)param_1,*(int *)(param_1 + 0xe0) + *(int *)(param_1 + 0x6c));
  local_5c = ((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c;
  (*reinterpret_cast<std::string *>(self + 0x108)) = ofToString(((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c);
  drawskewpoly_left(self,param_1,
                    *(int *)(self + 0x5400) * *(int *)(param_1 + 0x2ec) +
                    ((((*(int *)param_1 - *(int *)(param_1 + 0x104)) - *(int *)(param_1 + 0x360)) -
                     *(int *)(param_1 + 0x210)) -
                    (int)(long)(*reinterpret_cast<std::string *>(self + 0x108)).length() * *(int *)(param_1 + 0xc0)
                    ),*(int *)(param_1 + 0xe0) - *(int *)(param_1 + 0x210),*(int *)param_1,
                    *(int *)(param_1 + 0xe0) + *(int *)(param_1 + 0xd8));
  if ((self[0x5740] == (char)0x0) || (*(int *)(self + 0x5748) < 0)) {
    iVar2 = *(int *)(param_1 + 0xe8);
    iVar12 = *(int *)param_1;
    iVar3 = *(int *)(param_1 + 0x210);
    if (*(int *)(self + 0x28b8) ==
        *(int *)(self + (long)(int)((~-(unsigned int)(self[0x5410] == (char)0x0) & 3) +
                                   *(int *)(self + 0x53bc)) * 4 + 0x28a0)) {
      drawskewpoly_left(self,param_1,
                        *(int *)(self + 0x5400) * 0x3c +
                        (((iVar12 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x6ac)) - iVar3),
                        iVar2 - iVar3,iVar12,iVar2 + *(int *)(param_1 + 0x6c));
    }
    else {
      drawskewpoly_left(self,param_1,
                        *(int *)(self + 0x5400) * 0x3c +
                        (((iVar12 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x6ac)) - iVar3),
                        iVar2 - iVar3,iVar12,iVar2 + *(int *)(param_1 + 0x6c));
      local_5c = ((*(int *)(self + (long)(int)((~-(unsigned int)(self[0x5410] == (char)0x0) & 3) +
                                              *(int *)(self + 0x53bc)) * 4 + 0x28a0) / 0x3c) * 0x3c)
                 / 0x3c;
      (*reinterpret_cast<std::string *>(self + 0x108)) = ofToString(((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c);
      drawskewpoly_left(self,param_1,
                        *(int *)(self + 0x5400) * *(int *)(param_1 + 0x2ec) +
                        ((((*(int *)param_1 - *(int *)(param_1 + 0x104)) - *(int *)(param_1 + 0x2e8)
                          ) - *(int *)(param_1 + 0x210)) -
                        (int)(long)(*reinterpret_cast<std::string *>(self + 0x108)).length() *
                        *(int *)(param_1 + 0xc0)),
                        *(int *)(param_1 + 0xe8) - *(int *)(param_1 + 0x210),*(int *)param_1,
                        *(int *)(param_1 + 0xe8) + *(int *)(param_1 + 0xd8));
    }
  }
  else {
    drawskewpoly_left(self,param_1,
                      (*(int *)param_1 - *(int *)(param_1 + 0xf8)) + -0x131 +
                      *(int *)(self + 0x5400) * 0x3c,
                      *(int *)(param_1 + 0xe8) - *(int *)(param_1 + 0x210),*(int *)param_1,
                      *(int *)(param_1 + 0xe8) + *(int *)(param_1 + 0x6c));
  }
  drawskewpoly_left(self,param_1,*(int *)(self + 0x5400) * -0x3c,
                    *(int *)(param_1 + 0xe0) - *(int *)(param_1 + 0x210),
                    (*(int *)(param_1 + 0x74c) + *(int *)(param_1 + 0xf8)) -
                    *(int *)(param_1 + 0x2ec) * *(int *)(self + 0x5400),*(int *)(param_1 + 0xe4));
  if (self[0x5740] == (char)0x0) {
    iVar2 = *(int *)(self + 0x28d4);
    if (5 < iVar2) {
      iVar2 = *(int *)(param_1 + 0x210);
    }
    drawlevel(self,param_1,
              ((*(int *)(self + 0x114) + *(int *)(self + 0x118) + *(int *)(param_1 + 800)) -
              *(int *)(self + 0x5400) * *(int *)(param_1 + 0x2ec)) + *(int *)(param_1 + 0xfc) +
              *(int *)(param_1 + 0x11c) + *(int *)(param_1 + 0x120),*(int *)(param_1 + 0xf0),iVar2,
              *(int *)(self + 0xec),*(int *)(param_1 + 0xf4));
    if (self[0x5740] != (char)0x0) goto LAB_0043718b;
LAB_004373a5:
    iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5488)),1);
    *(int *)(self + 0x114) = iVar2 / 2 + 0x14;
    drawskewpoly_center(self,param_1,*(int *)(param_1 + 8) - *(int *)(self + 0x114),
                        ((*(int *)(param_1 + 4) - *(int *)(param_1 + 0x6c)) -
                        *(int *)(param_1 + 0x100)) + *(int *)(self + 0x5400) * 0xf,
                        *(int *)(param_1 + 8) + *(int *)(self + 0x114),
                        *(int *)(param_1 + 4) + *(int *)(self + 0x5400) * 0xf,1);
  }
  else {
LAB_0043718b:
    drawskewpoly_left(self,param_1,*(int *)(self + 0x5400) * -0x3c,*(int *)(param_1 + 0xe0) + -0x4b,
                      *(int *)(self + 0x5400) * -0x3c + 0x1b8 + *(int *)(param_1 + 0xf8),
                      *(int *)(param_1 + 0xe0) + -0x14);
    if (-1 < *(int *)(self + 0x5748)) {
      drawskewpoly_left(self,param_1,-0x1e,0x145,*(int *)param_1 + 0x1e,
                        *(int *)(param_1 + 0x6c) + 0x14a);
      iVar2 = *(int *)(param_1 + 0x6c);
      iVar12 = *(int *)param_1;
      iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("DEL  END"),1);
      pgVar8 = param_1;
      drawskewpoly_left(self,param_1,(iVar12 + -0x23) - iVar3,iVar2 + 0x14a,iVar12 + 0x1e,
                        iVar2 * 2 + 0x14a);
      iVar2 = *(int *)(self + 0x5744);
      if (iVar2 < 0x1b) {
        iVar2 = iVar2 * 0x1a;
        if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
          drawbox(self,param_1,iVar2 + 0x1e,0x14a,iVar2 + 0x34,0x163,6,2);
        }
        else {
          drawbox(self,param_1,iVar2 + 0x1c,0x148,iVar2 + 0x36,0x165,6,2);
        }
      }
      else if (iVar2 == 0x1b) {
        if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
          drawbox(self,param_1,0x271,0x168,0x2ad,0x181,6,2);
        }
        else {
          drawbox(self,param_1,0x26f,0x166,0x2af,0x183,6,2);
        }
      }
      else if (iVar2 == 0x1c) {
        if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
          drawbox(self,param_1,0x2b5,0x168,0x2f1,0x181,6,2);
        }
        else {
          drawbox(self,param_1,0x2b3,0x166,0x2f3,0x183,6,2);
        }
      }
    }
    if ((self[0x5740] == (char)0x0) || (*(int *)(self + 0x5748) < 0)) goto LAB_004373a5;
    drawskewpoly_center(self,param_1,*(int *)(param_1 + 8) + -0x96,
                        *(int *)(param_1 + 4) + -0x5f + *(int *)(self + 0x5400) * 0xf,
                        *(int *)(param_1 + 8) + 0x96,
                        *(int *)(param_1 + 4) + -0x23 + *(int *)(self + 0x5400) * 0xf,1);
  }
  param_1[0x29fc] = (char)0x0;
  iVar2 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5468)),1);
  *(int *)(self + 0x114) = iVar2 + *(int *)(param_1 + 0x224);
  drawskewpoly_center_button
            (self,param_1,
             ((*(int *)param_1 - *(int *)(self + 0x114)) - *(int *)(param_1 + 0x144)) -
             *(int *)(param_1 + 0x178),*(int *)(self + 0x5400) * -0xf,*(int *)param_1 + 0x28,
             *(int *)(param_1 + 0x6c) + *(int *)(self + 0x5400) * -0xf,-1);
  iVar2 = *(int *)(self + 0x5428);
LAB_00436938:
  *(int *)(self + 0x5424) = iVar2;
  return;
}

void gameclass::drawgui_shapes(graphicsclass &param_1, helpclass &param_2) {
    gameclass_drawgui_shapes_impl(reinterpret_cast<char *>(this), reinterpret_cast<char *>(&param_1), reinterpret_cast<char *>(&param_2));
}


