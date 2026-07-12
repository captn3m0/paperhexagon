#ifndef DAT_007880b8
#define DAT_007880b8 (5.0)
#endif
#ifndef DAT_007db048
#define DAT_007db048 (2.87e-322)
#endif


static void gameclass_drawgui_text_impl(char *self, char *param_1, char *param_2)

{
  int uVar1;
  int uVar2;
  int iVar3;
  int uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  long *plVar11;
  char cVar14;
  unsigned int uVar15;
  unsigned int uVar16;
  unsigned long uVar18;
  long lVar19;
  char *pgVar20;
  double dVar21;
  double dVar22;
  int local_98;
  int local_7c;
  long local_78 [2];
  long local_68 [2];
  long local_58 [2];
  long local_48 [3];
  
  if ((*(int *)(self + 0xe4) < 2) || (*(int *)(self + 0xf0) < 300)) {
    if (-1 < *(int *)(self + 0x53bc)) {
      if (self[0x550d] != (char)0x0) {
        if (*(int *)(self + 0x5510) == 1) {
          iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5478)),1);
          *(int *)(self + 0x114) = iVar3 / 2 + *(int *)(param_1 + 0x24c);
          drawskewpoly_center(self,param_1,*(int *)(param_1 + 8) - *(int *)(self + 0x114),
                              *(int *)(self + 0x5400) * -8 + 0x19,
                              *(int *)(param_1 + 8) + *(int *)(self + 0x114),
                              *(int *)(param_1 + 0x138) + *(int *)(self + 0x5400) * -8,1);
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x274) + *(int *)(self + 0x5400) * -8, (*reinterpret_cast<std::string *>(self + 0x5470)),0xff,0xff,0xff,1);
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,
                     *(int *)(param_1 + 0x274) + *(int *)(param_1 + 0x84) +
                     *(int *)(self + 0x5400) * -8,(*reinterpret_cast<std::string *>(self + 0x5478)),0xff,0xff,0xff,1);
        }
        drawleftbutton(self,param_1,0x50,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c), (bool)self[0x27]);
        drawrightbutton(self,param_1,(*(int *)param_1 + -0x50) - *(int *)(param_1 + 0x70),
                        *(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),(bool)self[0x28]);
        return;
      }
      if (param_1[0x14845] != (char)0x0) {
        ofSetColor(0xff,0xff,0xff);
        if (*(int *)(self + 0x28cc) < 1) {
          if ((int)*(unsigned int *)(self + 0x28c8) < 1) {
            if (*(int *)(self + 0x28d4) < 5) {
              iVar3 = *(int *)(self + 0x28d8) + 6;
              *(int *)(self + 0x110) = iVar3;
            }
            else if (*(int *)(self + 0x28b8) ==
                     *(int *)(self + (long)(int)((~-(unsigned int)(self[0x5410] == (char)0x0) & 3) +
                                                *(int *)(self + 0x53bc)) * 4 + 0x28a0)) {
              *(int *)(self + 0x110) = 2;
              *(int *)(self + 0x5448) = 0;
              iVar3 = 2;
              *(int *)(self + 0x544c) = *(int *)(self + 0x28b8);
            }
            else {
              iVar3 = *(int *)(param_1 + 0x147e8);
              *(int *)(self + 0x110) = 3;
              if (iVar3 == 3) {
                iVar3 = 3;
              }
              else {
                reinterpret_cast<graphicsclass *>(param_1)->setgametext(3,(std::string("BEST: ") + (*reinterpret_cast<std::string *>(self + 0x5478))));
                iVar3 = *(int *)(self + 0x110);
              }
            }
            uVar4 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(param_1 + (long)iVar3 * 8 + 0x143a0)),1);
            *(int *)(self + 0x118) = uVar4;
            reinterpret_cast<graphicsclass *>(param_1)->updatetopleft(*(int *)(self + 0x110),*(int *)(self + 0x28d0));
          }
          else if ((*(unsigned int *)(self + 0x28c8) & 8) == 0) {
            reinterpret_cast<graphicsclass *>(param_1)->updatebigtopleft(0xd,2);
          }
          else {
            reinterpret_cast<graphicsclass *>(param_1)->updatebigtopleft(0x14,2);
          }
        }
        else {
          iVar3 = *(int *)(self + 0x28d4);
          *(int *)(self + 0x114) = 0;
          if (iVar3 == 1) {
            iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("LINE"),2);
            *(int *)(self + 0x114) = iVar3 + 0x1e;
            iVar3 = *(int *)(self + 0x28d4);
          }
          if (iVar3 == 2) {
            iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("TRIANGLE"),2);
            *(int *)(self + 0x114) = iVar3 + 0x1e;
            iVar3 = *(int *)(self + 0x28d4);
          }
          if (iVar3 == 3) {
            iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("SQUARE"),2);
            *(int *)(self + 0x114) = iVar3 + 0x1e;
            iVar3 = *(int *)(self + 0x28d4);
          }
          if (iVar3 == 4) {
            iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("PENTAGON"),2);
            *(int *)(self + 0x114) = iVar3 + 0x1e;
            iVar3 = *(int *)(self + 0x28d4);
          }
          if (iVar3 == 5) {
            iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("HEXAGON"),2);
            *(int *)(self + 0x114) = iVar3 + 0x1e;
          }
          uVar16 = *(unsigned int *)(self + 0x28cc);
          if ((int)uVar16 < 0) {
            uVar16 = uVar16 + 7;
          }
          if ((uVar16 & 8) == 0) {
            reinterpret_cast<graphicsclass *>(param_1)->updatetopleft(4,0);
            reinterpret_cast<graphicsclass *>(param_1)->updatebigtopleft(*(int *)(self + 0x28d4) + 0xe,*(int *)(param_1 + 0x84) + -1);
          }
          else {
            reinterpret_cast<graphicsclass *>(param_1)->updatetopleft(5,0);
            reinterpret_cast<graphicsclass *>(param_1)->updatebigtopleft(*(int *)(self + 0x28d4) + 0x15,*(int *)(param_1 + 0x84) + -1);
          }
        }
        plVar11 = local_48;
        local_7c = ((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c;
        (*reinterpret_cast<std::string *>(self + 0x108)) = ofToString(0);
        iVar3 = (int)(long)(*reinterpret_cast<std::string *>(self + 0x108)).length();
        if ((long)*(int *)(param_1 + 0x2148) != (long)(*reinterpret_cast<std::string *>(self + 0x108)).length()) {
          *(int *)(param_1 + 0x2148) = iVar3;
          *(int *)(param_1 + 0x147ec) = 0xffffffff;
        }
        iVar3 = (iVar3 + -1) * *(int *)(param_1 + 0xc0);
        *(int *)(self + 0x114) = iVar3;
        if (self[0x5410] == (char)0x0) {
          reinterpret_cast<graphicsclass *>(param_1)->updatetopright(0,iVar3);
        }
        else {
          reinterpret_cast<graphicsclass *>(param_1)->updatetopright(1,iVar3);
        }
        reinterpret_cast<graphicsclass *>(param_1)->updatetimer(((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c);
        if (self[0x14] != (char)0x0) {
          dVar22 = (double)*(float *)(param_1 + 0x14824) * *(double *)(param_1 + 0x28) +
                   *(double *)(param_1 + 0x38);
          dVar21 = (double)*(float *)(param_1 + 84000) * *(double *)(param_1 + 0x20) +
                   *(double *)(param_1 + 0x30);
          lVar19 = (long)(*(int *)(self + 0x28b8) % 0x3c) * 0x50;
          reinterpret_cast<ofTexture *>(param_1 + lVar19 + 0x12dc0)->draw((float)dVar21, (float)dVar22);
          return;
        }
        lVar19 = (long)(*(int *)(self + 0x28b8) % 0x3c) * 0x50;
        reinterpret_cast<ofTexture *>(param_1 + lVar19 + 0x12dc0)->draw((float)(*(int *)(param_1 + 84000)), (float)(*(int *)(param_1 + 0x14824)));
        return;
      }
      ofSetColor(0xff,0xff,0xff);
      if (*(int *)(self + 0x28cc) < 1) {
        if (0 < (int)*(unsigned int *)(self + 0x28c8)) {
          if ((*(unsigned int *)(self + 0x28c8) & 8) == 0) {
            iVar3 = *(int *)(param_1 + 0x238);
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar3,*(int *)(param_1 + 0x204),std::string("NEW RECORD"),0xff,0xff, 0xff,0,2);
          }
          else {
            iVar3 = *(int *)(param_1 + 0x238);
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar3,*(int *)(param_1 + 0x204),std::string("NEW RECORD"),0xa4,0xa4, 0xa4,0,2);
          }
          goto LAB_0043965a;
        }
        if (*(int *)(self + 0x28d4) < 5) {
          // PORT (from disasm @+0x747e): string@0x108 = getlevel(self+0x28d8),
          // the level name. Ghidra dropped the getlevel arg + the sret slot.
          *reinterpret_cast<std::string *>(self + 0x108) =
              reinterpret_cast<gameclass *>(self)->getlevel(*(int *)(self + 0x28d8));
        }
        else {
          if (*(int *)(self + 0x28b8) !=
              *(int *)(self + (long)(int)((~-(unsigned int)(self[0x5410] == (char)0x0) & 3) +
                                         *(int *)(self + 0x53bc)) * 4 + 0x28a0)) {
            // PORT (from disasm @+0x22.. getbest + operator+): "BEST: " + best time
            *reinterpret_cast<std::string *>(self + 0x108) = std::string("BEST: ") +
                reinterpret_cast<gameclass *>(self)->getbest(*reinterpret_cast<helpclass *>(param_2));
          }
          else {
            *reinterpret_cast<std::string *>(self + 0x108) = "NEW RECORD";
            *(int *)(self + 0x5448) = 0;
            *(int *)(self + 0x544c) = *(int *)(self + 0x28b8);
          }
        }
        uVar4 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(param_1 + (long)*(int *)(self + 0x110) * 8 + 0x143a0)),1);
        *(int *)(self + 0x118) = uVar4;
        iVar3 = *(int *)(param_1 + 0x238) + *(int *)(self + 0x28d0);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,*(int *)(param_1 + 0x204),(*reinterpret_cast<std::string *>(self + 0x108)),0xff,0xff,0xff, 0);
      }
      else {
        iVar3 = *(int *)(self + 0x28d4);
        *(int *)(self + 0x114) = 0;
        if (iVar3 == 1) {
          iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("LINE"),2);
          *(int *)(self + 0x114) = iVar3 + *(int *)(param_1 + 0x274);
          iVar3 = *(int *)(self + 0x28d4);
        }
        if (iVar3 == 2) {
          iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("TRIANGLE"),2);
          *(int *)(self + 0x114) = iVar3 + *(int *)(param_1 + 0x274);
          iVar3 = *(int *)(self + 0x28d4);
        }
        if (iVar3 == 3) {
          iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("SQUARE"),2);
          *(int *)(self + 0x114) = iVar3 + *(int *)(param_1 + 0x274);
          iVar3 = *(int *)(self + 0x28d4);
        }
        if (iVar3 == 4) {
          iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("PENTAGON"),2);
          *(int *)(self + 0x114) = iVar3 + *(int *)(param_1 + 0x274);
          iVar3 = *(int *)(self + 0x28d4);
        }
        if (iVar3 == 5) {
          iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("HEXAGON"),2);
          *(int *)(self + 0x114) = iVar3 + *(int *)(param_1 + 0x274);
        }
        uVar16 = *(unsigned int *)(self + 0x28cc);
        if ((int)uVar16 < 0) {
          uVar16 = uVar16 + 7;
        }
        // PORT (from disasm): "LEVEL UP" small header, then the level NAME
        // (getlevel(self+0x28d4)) big below. Ghidra collapsed both the getlevel
        // arg and its returned string into a bogus std::string("LEVEL UP").
        if ((uVar16 & 8) == 0) {
          iVar7 = *(int *)(param_1 + 0x238);
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar7,*(int *)(param_1 + 0x204),std::string("LEVEL UP"),0xff,0xff, 0xff,0);
          iVar3 = *(int *)(param_1 + 0x238);
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar3,*(int *)(param_1 + 0x25c),reinterpret_cast<gameclass *>(self)->getlevel(*(int *)(self + 0x28d4)),0xff,0xff, 0xff,0,2);
        }
        else {
          iVar7 = *(int *)(param_1 + 0x238);
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar7,*(int *)(param_1 + 0x204),std::string("LEVEL UP"),0xa4,0xa4, 0xa4,0);
          iVar3 = *(int *)(param_1 + 0x238);
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar3,*(int *)(param_1 + 0x25c),reinterpret_cast<gameclass *>(self)->getlevel(*(int *)(self + 0x28d4)),0xa4,0xa4, 0xa4,0,2);
        }
LAB_0043965a:
      }
      local_7c = ((*(int *)(self + 0x28b8) / 0x3c) * 0x3c) / 0x3c;
      // PORT: string@0x108 = whole seconds as text (Ghidra lost the ofToString arg).
      *reinterpret_cast<std::string *>(self + 0x108) = ofToString(local_7c);
      iVar3 = (int)(long)(*reinterpret_cast<std::string *>(self + 0x108)).length();
      if ((long)*(int *)(param_1 + 0x2148) != (long)(*reinterpret_cast<std::string *>(self + 0x108)).length()) {
        *(int *)(param_1 + 0x2148) = iVar3;
        *(int *)(param_1 + 0x147ec) = 0xffffffff;
      }
      *(int *)(self + 0x114) = (iVar3 + -1) * *(int *)(param_1 + 0xc0);
      if (self[0x5410] == (char)0x0) {
        iVar3 = ((*(int *)param_1 - *(int *)(param_1 + 0x4b0)) + *(int *)(param_1 + 0x29c)) -
                *(int *)(self + 0x114);
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x204),std::string("TIME"),0xff,0xff,0xff) ;
      }
      else {
        iVar3 = ((*(int *)param_1 - *(int *)(param_1 + 0x4b0)) + *(int *)(param_1 + 0x29c)) -
                *(int *)(self + 0x114);
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x204),std::string("HYPER MODE"),0xff,0xff,0xff) ;
      }
      iVar3 = (*(int *)param_1 - *(int *)(param_1 + 0x4b0)) + *(int *)(param_1 + 0x33c) +
              *(int *)(param_1 + 0x284);
      reinterpret_cast<graphicsclass *>(param_1)->rbigprint(iVar3,*(int *)(param_1 + 0x204),(*reinterpret_cast<std::string *>(self + 0x108)),0xd7,0xd7,0xd7,0, 2);
      // PORT: ":CC" sub-second part = ":" + twodigits(frames % 60), drawn small
      // right of the big seconds. (Ghidra tangled the stack-temp reuse here; the
      // disasm shows twodigits + operator+(const char* ":", string), no getbest.)
      {
        std::string frac = std::string(":") +
            reinterpret_cast<helpclass *>(param_2)->twodigits(*(int *)(self + 0x28b8) % 0x3c);
        iVar3 = (*(int *)param_1 - *(int *)(param_1 + 0x4b0)) + *(int *)(param_1 + 0x294) +
                *(int *)(param_1 + 0x33c);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,*(int *)(param_1 + 0x204) + *(int *)(param_1 + 0x244), frac,0xd7,0xd7,0xd7,0);
      }
      goto LAB_0043aab9;
    }
    if (*(int *)(self + 0x53bc) != -2) {
      return;
    }
    if (self[0x5740] == (char)0x0) {
      // PORT: drawimage(int,int,int,bool) is a no-op stub; Ghidra dropped its
      // 3rd int arg (*(param_1+0x12c), recovered from disasm @0x439943).
      reinterpret_cast<graphicsclass *>(param_1)->drawimage((*(int *)(self + 0x54fc) == 3),*(int *)(param_1 + 0x128),*(int *)(param_1 + 0x12c), (bool)((char)*(int *)(param_1 + 0x12c) - (char)*(int *)(self + 0x5544)) );
      iVar3 = *(int *)(param_1 + 0x130);
      reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,*(int *)(param_1 + 0x134) - *(int *)(self + 0x5544), (*reinterpret_cast<std::string *>(self + 0x54b0)),0xff,0xff,0xff,0);
    }
    iVar3 = *(int *)(self + 0x53fc);
    *(int *)(self + 0x118) = 0;
    // PORT-approx: iVar7 feeds getbestmenu(stage). The original uses a per-branch
    // constant stage (0..5); Ghidra collapsed them into this garbage read. Best
    // times are empty until a run is recorded, so the selected-stage index is a
    // faithful-enough proxy for the on-screen best-time readouts.
    iVar7 = *(int *)(self + 0x53fc);
    if (iVar3 == 0) {
      iVar3 = *(int *)(param_2 + 0x30);
      iVar9 = *(int *)(param_1 + 0x88);
      reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar9,*(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224), std::string("HEXAGON"),0xff - iVar3,0xc4 - iVar3,0x40,0,2);
      iVar3 = *(int *)(param_1 + 0x8c);
      reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                 *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                 std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
      iVar3 = *(int *)(param_1 + 0x90);
      reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                 *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                 std::string("HARD"),0xff,0xff,0xff,0);
      if (self[0x5740] == (char)0x0) {
        iVar3 = *(int *)(param_1 + 0x8c);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
        iVar3 = *(int *)(param_1 + 0x90);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),reinterpret_cast<gameclass *>(self)->getbestmenu(iVar7, *reinterpret_cast<helpclass *>(param_2)),0xff,0xff,0xff,0);
        local_68[0] = local_48[0];
      }
      else {
        iVar3 = *(int *)(param_1 + 0x8c);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
        // PORT-simplified (hypermode-only, unreachable until unlocked): the
        // original appends " (" + per-stage hyper-best (self+0x55c0) + ")" to the
        // best time. Ghidra tangled the COW temp reuse; the port shows the plain
        // best time below (the parenthesised hyper-best suffix is dropped).
        iVar3 = *(int *)(param_1 + 0x90);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),reinterpret_cast<gameclass *>(self)->getbest(*reinterpret_cast<helpclass *>(param_2)),0xff,0xff,0xff,0);
LAB_0043aef7:
      }
joined_r0x0043da3a:
    }
    else {
      if (iVar3 == 5) {
        iVar3 = *(int *)(param_2 + 0x30);
        iVar9 = *(int *)(param_1 + 0x88);
        reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar9,*(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224), std::string("HEXAGONER"),0xc4 - iVar3,0xff - iVar3,0x40,0,2);
        iVar3 = *(int *)(param_1 + 0x8c);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        iVar3 = *(int *)(param_1 + 0x90);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("HARDER"),0xff,0xff,0xff,0);
        if (self[0x5740] != (char)0x0) {
          iVar3 = *(int *)(param_1 + 0x8c);
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // PORT-simplified (hypermode-only): plain best time; parenthesised
          // hyper-best suffix (self+0x55e8) dropped — see the 0x55c0 note above.
          iVar3 = *(int *)(param_1 + 0x90);
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),reinterpret_cast<gameclass *>(self)->getbest(*reinterpret_cast<helpclass *>(param_2)),0xff,0xff,0xff,0);
          goto LAB_0043aef7;
        }
        iVar3 = *(int *)(param_1 + 0x8c);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
        iVar3 = *(int *)(param_1 + 0x90);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),reinterpret_cast<gameclass *>(self)->getbestmenu(iVar7, *reinterpret_cast<helpclass *>(param_2)),0xff,0xff,0xff,0);
        local_68[0] = local_48[0];
        goto joined_r0x0043da3a;
      }
      if (iVar3 == 4) {
        iVar3 = *(int *)(param_2 + 0x34) - *(int *)(param_2 + 0x34) % 0x10;
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0xf;
        }
        iVar3 = iVar3 >> 4;
        *(int *)(self + 0x114) = iVar3;
        if (iVar3 == 0) {
          iVar3 = *(int *)(param_2 + 0x30);
          iVar9 = *(int *)(param_1 + 0x88);
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar9,*(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224), std::string("HEXAGONEST"),0xff - iVar3,0xff - iVar3,0x40,0,2);
          iVar3 = *(int *)(self + 0x114);
        }
        if (iVar3 == 1) {
          iVar3 = *(int *)(param_2 + 0x30);
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x88),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224),std::string("HEXAGONEST"),0x40,
                     0xff - iVar3,0xff - iVar3,0,2);
          iVar3 = *(int *)(self + 0x114);
        }
        if (iVar3 == 2) {
          iVar3 = *(int *)(param_2 + 0x30);
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x88),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224),std::string("HEXAGONEST"),
                     0xff - iVar3,0x40,0xff - iVar3,0,2);
          iVar3 = *(int *)(self + 0x114);
        }
        if (iVar3 == 3) {
          iVar3 = *(int *)(param_2 + 0x30);
          iVar9 = *(int *)(param_1 + 0x88);
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar9,*(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224), std::string("HEXAGONEST"),0x40,0xff - iVar3,0x40,0,2);
        }
        iVar3 = *(int *)(param_1 + 0x8c);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        iVar3 = *(int *)(param_1 + 0x90);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("HARDEST"),0xff,0xff,0xff,0);
        if (self[0x5740] != (char)0x0) {
          iVar3 = *(int *)(param_1 + 0x8c);
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // PORT-simplified (hypermode-only): plain best time; parenthesised
          // hyper-best suffix (self+0x5610) dropped — see the 0x55c0 note above.
          iVar3 = *(int *)(param_1 + 0x90);
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),reinterpret_cast<gameclass *>(self)->getbest(*reinterpret_cast<helpclass *>(param_2)),0xff,0xff,0xff,0);
          goto LAB_0043aef7;
        }
        iVar3 = *(int *)(param_1 + 0x8c);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
        iVar3 = *(int *)(param_1 + 0x90);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84) +
                   *(int *)(param_1 + 0x224),reinterpret_cast<gameclass *>(self)->getbestmenu(iVar7, *reinterpret_cast<helpclass *>(param_2)),0xff,0xff,0xff,0);
        local_68[0] = local_48[0];
        goto joined_r0x0043da3a;
      }
      if (iVar3 == 3) {
        if (*(int *)(self + 0x53c8) != 1) goto LAB_00439a18;
        iVar3 = *(int *)(param_2 + 0x30);
        reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x88),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224),std::string("HEXAGON"),0x40,
                   0x80 - iVar3,0xff - iVar3 / 2,0,2);
        reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x8c),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x90),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("HARDESTER"),0xff,0xff,0xff,0);
        if (self[0x5740] == (char)0x0) {
          reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x8c),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
          reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x90),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),reinterpret_cast<gameclass *>(self)->getbestmenu(iVar7, *reinterpret_cast<helpclass *>(param_2)),0xff,0xff,0xff,0);
        }
        else {
          reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x8c),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // PORT-simplified (hypermode-only, unreachable until unlocked): the
          // original value line is best + converttotimer(self+0x5638 record).
          // Ghidra tangled the temp reuse; the port shows the plain best time.
          reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x90),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),reinterpret_cast<gameclass *>(self)->getbest(*reinterpret_cast<helpclass *>(param_2)),0xff,0xff,0xff,0);
        }
        iVar3 = *(int *)(param_2 + 0x30);
        reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)param_1 - *(int *)(param_1 + 0x224),
                   *(int *)(param_1 + 0x74) - *(int *)(param_1 + 0x224),std::string("HYPER MODE"),0x40,
                   0x80 - iVar3,0xff - iVar3 / 2);
      }
      else if (iVar3 == 2) {
        if (*(int *)(self + 0x53cc) != 1) goto LAB_00439a18;
        uVar4 = *(int *)(param_1 + 0x29e4);
        uVar1 = *(int *)(param_1 + 0x29bc);
        uVar2 = *(int *)(param_1 + 0x2994);
        reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x88),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224),std::string("HEXAGONER"),uVar2,
                   uVar1,uVar4,0,2);
        reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x8c),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x90),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("HARDESTEST"),0xff,0xff,0xff,0);
        if (self[0x5740] == (char)0x0) {
          reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x8c),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
          reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x90),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),reinterpret_cast<gameclass *>(self)->getbestmenu(iVar7, *reinterpret_cast<helpclass *>(param_2)),0xff,0xff,0xff,0);
        }
        else {
          reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x8c),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // PORT-simplified (hypermode-only): plain best time (see 0x5638 note).
          reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x90),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),reinterpret_cast<gameclass *>(self)->getbest(*reinterpret_cast<helpclass *>(param_2)),0xff,0xff,0xff,0);
        }
        uVar4 = *(int *)(param_1 + 0x29e4);
        uVar1 = *(int *)(param_1 + 0x29bc);
        uVar2 = *(int *)(param_1 + 0x2994);
        reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)param_1 - *(int *)(param_1 + 0x224),
                   *(int *)(param_1 + 0x74) - *(int *)(param_1 + 0x224),std::string("HYPER MODE"),uVar2,
                   uVar1,uVar4);
      }
      else {
        if ((iVar3 != 1) || (*(int *)(self + 0x53d0) != 1)) {
LAB_00439a18:
          uVar4 = *(int *)(param_1 + 0x2994);
          uVar1 = *(int *)(param_1 + 0x29e4);
          uVar2 = *(int *)(param_1 + 0x29bc);
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,*(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224), std::string("LOCKED"),uVar4,uVar2,uVar1,1,2);
          iVar3 = *(int *)(self + 0x53fc);
          if (iVar3 == 3) {
            iVar3 = 0;
            reinterpret_cast<graphicsclass *>(param_1)->print(0,
                       *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) +
                       *(int *)(param_1 + 0x84),std::string("COMPLETE HEXAGON TO UNLOCK"),0xff,0xff,0xff,1);
            iVar3 = *(int *)(self + 0x53fc);
          }
          if (iVar3 == 2) {
            iVar3 = 0;
            reinterpret_cast<graphicsclass *>(param_1)->print(0,
                       *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) +
                       *(int *)(param_1 + 0x84),std::string("COMPLETE HEXAGONER TO UNLOCK"),0xff,0xff,0xff,1);
            iVar3 = *(int *)(self + 0x53fc);
          }
          if (iVar3 == 1) {
            iVar3 = 0;
            reinterpret_cast<graphicsclass *>(param_1)->print(0,
                       *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) +
                       *(int *)(param_1 + 0x84),std::string("COMPLETE HEXAGONEST TO UNLOCK"),0xff,0xff,0xff,1);
          }
          iVar3 = *(int *)param_1 - *(int *)(param_1 + 0x224);
          reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x5458)),0xff,0xff, 0xff);
          *(int *)(self + 0x118) = 1;
          return;
        }
        uVar4 = *(int *)(param_1 + 0x29e4);
        uVar1 = *(int *)(param_1 + 0x29bc);
        uVar2 = *(int *)(param_1 + 0x2994);
        reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x88),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x224),std::string("HEXAGONEST"),uVar2,
                   uVar1,uVar4,0,2);
        reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x8c),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x90),
                   *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x224),
                   std::string("HARDESTESTEST"),0xff,0xff,0xff,0);
        if (self[0x5740] == (char)0x0) {
          reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x8c),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
          reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x90),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),reinterpret_cast<gameclass *>(self)->getbestmenu(iVar7, *reinterpret_cast<helpclass *>(param_2)),0xff,0xff,0xff,0);
        }
        else {
          reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x8c),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // disasm 0x440e35..0x440eb7: holder name + " (" + top-score time + ")"
          reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x90),
                     *(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x80) + *(int *)(param_1 + 0x84)
                     + *(int *)(param_1 + 0x224),
                     (*reinterpret_cast<std::string *>(self + 0x5688)) + " (" +
                     reinterpret_cast<gameclass *>(self)->converttotimer(*(int *)(self + 0x5714), *reinterpret_cast<helpclass *>(param_2)) + ")",
                     0xff,0xff,0xff,0);
        }
        uVar4 = *(int *)(param_1 + 0x29e4);
        uVar1 = *(int *)(param_1 + 0x29bc);
        uVar2 = *(int *)(param_1 + 0x2994);
        reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)param_1 - *(int *)(param_1 + 0x224),
                   *(int *)(param_1 + 0x74) - *(int *)(param_1 + 0x224),std::string("HYPER MODE"),uVar2,
                   uVar1,uVar4);
      }
    }
    if (*(int *)(self + 0x118) != 0) {
      return;
    }
    // ---- in-game banner: level-name @0x5460 centered + username @0x5458 right
    //      (disasm 0x43af6b..0x43b0xx; paused/black variant 0x440f6d) ----
    iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5460)),1);
    *(int *)(self + 0x114) = iVar3 / 2 + 0x28;
    if ((*(int *)(self + 0x53fc) == 1) && (*(int *)(self + 0x53d0) == 1)) {
      reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x78) + 0x14,(*reinterpret_cast<std::string *>(self + 0x5460)),0,0,0,1);
      reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)param_1 + -10,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x5458)),0 ,0,0);
      if (self[0x5740] != (char)0x0) {
        return;
      }
      reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x130),
                 *(int *)(param_1 + 0x134) - *(int *)(self + 0x5544),(*reinterpret_cast<std::string *>(self + 0x54b0)),0,0,0,0);
      return;
    }
    reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x78) + 0x14,(*reinterpret_cast<std::string *>(self + 0x5460)),0xff,0xff,0xff,1);
    iVar3 = *(int *)param_1 + -10;
    reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x5458)),0xff,0xff,0xff);
  }
  else if (*(int *)(self + 0x53bc) == -1) {
    iVar3 = *(int *)(self + 0x53f8);
    if (iVar3 == 0) {
      iVar3 = 5;
      // disasm 0x43b438: the username lives @0x98b0 (not the hint string @0x5458)
      reinterpret_cast<graphicsclass *>(param_1)->print(5,2,(std::string("USERNAME: ") + (*reinterpret_cast<std::string *>(self + 0x98b0))),0xff,0xff,0xff,0);
      iVar3 = 0;
      reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,*(int *)(param_1 + 0x108),std::string("SUPER "),0xff,0xff,0xff,1,5);
      iVar3 = -10;
      reinterpret_cast<graphicsclass *>(param_1)->bigprint(0xfffffff6,*(int *)(param_1 + 0x10c),std::string("   HEXAGON"),0xff,0xff, 0xff,1,3);
      if (self[0x5740] != (char)0x0) {
        iVar3 = 600;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(600,*(int *)(param_1 + 0x10c) + 0x3c,std::string("ARCADE MODE"),0xff,0xff,0xff);
      }
      if (*(int *)(self + 0xc1b4) == 1) {
        iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5460)),1);
        *(int *)(self + 0x114) = iVar3 / 2 + 0x14;
        iVar7 = 0xe1 - *(int *)(param_2 + 0x30);
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x110),(*reinterpret_cast<std::string *>(self + 0x5460)),iVar7,iVar7,iVar7,1 );
LAB_0043b63a:
      }
      else if (*(int *)(self + 0xc1b4) == 0) {
        iVar3 = *(int *)(self + 0xc1b8);
        if (iVar3 == 0) {
          iVar7 = 0xe1 - *(int *)(param_2 + 0x30);
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x110) + 0x23,std::string("START GAME"),iVar7,iVar7,iVar7 ,1);
        }
        else {
          if (iVar3 == 1) {
            iVar3 = 0xe1 - *(int *)(param_2 + 0x30);
            reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x110) + 0x23,std::string("OPTIONS"),iVar3,iVar3, iVar3,1);
          }
          else {
            if (iVar3 != 2) goto LAB_0043b5a2;
            iVar3 = 0xe1 - *(int *)(param_2 + 0x30);
            reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x110) + 0x23,std::string("CREDITS"),iVar3,iVar3, iVar3,1);
          }
        }
LAB_0043b5a2:
        iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("PRESS SPACE TO SELECT"),1);
        *(int *)(self + 0x114) = iVar3 / 2 + 0x14;
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x6c)) +
                   *(int *)(self + 0x5400) * 0xf,std::string("PRESS SPACE TO SELECT"),0xff,0xff,0xff,1);
        goto LAB_0043b63a;
      }
      iVar3 = *(int *)param_1 + -10;
      reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x5490)),0xff,0xff,0xff);
    }
    else if (iVar3 == 1) {
      if (*(int *)(self + 0xc1b4) == 1) {
        iVar3 = 5;
        reinterpret_cast<graphicsclass *>(param_1)->print(5,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x54a8)),0xff,0xff,0xff,0);
      }
      iVar3 = 0;
      reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c),std::string("CREDITS"),0xff, 0xff,0xff,1,2);
      iVar3 = *(int *)param_1 + -10;
      reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x5458)),0xff,0xff,0xff);
      iVar3 = 0;
      reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 4) - *(int *)(param_1 + 0x6c),std::string("THANK YOU FOR PLAYING"),0xff, 0xff,0xff,1);
      if ((*(int *)(self + 0x54f8) != 0) && (iVar3 = *(int *)(self + 0x54fc), iVar3 != 6)) {
        if (iVar3 == 3) {
          if (*(int *)(self + 0x53fc) == 0) {
            reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x154) + *(int *)(param_1 + 0x160),std::string("GAME BY"),0xc4
                       ,0xc4,0xc4);
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x154), std::string("TERRY CAVANAGH"),0xff,0xff,0xff,0,2);
            reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x154) + *(int *)(param_1 + 0x164),std::string("WWW.DISTRACTIONWARE.COM"),0x80
                       ,0x80,0x80,0);
            reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x158) + *(int *)(param_1 + 0x160),std::string("MUSIC BY"),0xc4
                       ,0xc4,0xc4);
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x158), std::string("CHIPZEL"),0xff,0xff,0xff,0,2);
            reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x158) + *(int *)(param_1 + 0x164),std::string("CHIPZELMUSIC.BANDCAMP.COM"),0x80
                       ,0x80,0x80,0);
            reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x15c) + *(int *)(param_1 + 0x160),std::string("VOICE BY"),0xc4
                       ,0xc4,0xc4);
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x15c), std::string("JENN FRANK"),0xff,0xff,0xff,0,2);
            reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x15c) + *(int *)(param_1 + 0x164),std::string("WWW.INFINITELIVES.NET"),0x80
                       ,0x80,0x80,0);
            reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 1/2"),0xa4,0xa4,0xa4,1);
          }
          else {
            if (*(int *)(self + 0x53fc) != 1) {
              return;
            }
            reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            lVar19 = 0;
            do {
              iVar3 = *(int *)(param_1 + 8) - *(int *)(param_1 + 0x168);
              reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                         *(int *)(param_1 + 0x174) * (int)lVar19 + *(int *)(param_1 + 0x16c),
                         (*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + lVar19 * 8)),0xff,0xff,0xff);
              iVar3 = *(int *)(param_1 + 8) + *(int *)(param_1 + 0x168);
              reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                         *(int *)(param_1 + 0x174) * (int)lVar19 + *(int *)(param_1 + 0x16c),
                         (*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + 0x58 + lVar19 * 8)),0xff,0xff,0xff,0);
              lVar19 = lVar19 + 1;
            } while (lVar19 != 0xb);
            reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 2/2"),0xa4,0xa4,0xa4,1);
          }
        }
        else if (iVar3 == 1) {
          iVar3 = *(int *)(self + 0x53fc);
          if (iVar3 == 0) {
            reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x154) + *(int *)(param_1 + 0x160),std::string("GAME BY"),0xc4
                       ,0xc4,0xc4);
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x154), std::string("TERRY CAVANAGH"),0xff,0xff,0xff,0,2);
            reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x154) + *(int *)(param_1 + 0x164),std::string("WWW.DISTRACTIONWARE.COM"),0x80
                       ,0x80,0x80,0);
            reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x158) + *(int *)(param_1 + 0x160),std::string("MUSIC BY"),0xc4
                       ,0xc4,0xc4);
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x158), std::string("CHIPZEL"),0xff,0xff,0xff,0,2);
            reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x158) + *(int *)(param_1 + 0x164),std::string("CHIPZELMUSIC.BANDCAMP.COM"),0x80
                       ,0x80,0x80,0);
            reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x15c) + *(int *)(param_1 + 0x160),std::string("VOICE BY"),0xc4
                       ,0xc4,0xc4);
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x15c), std::string("JENN FRANK"),0xff,0xff,0xff,0,2);
            reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x15c) + *(int *)(param_1 + 0x164),std::string("WWW.INFINITELIVES.NET"),0x80
                       ,0x80,0x80,0);
            reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 1/3"),0xa4,0xa4,0xa4,1);
          }
          else if (iVar3 == 1) {
            reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            lVar19 = 0;
            do {
              reinterpret_cast<graphicsclass *>(param_1)->rprint((*(int *)(param_1 + 8) - *(int *)(param_1 + 0x168)) + -0x1e,
                         *(int *)(param_1 + 0x174) * (int)lVar19 + *(int *)(param_1 + 0x16c),
                         (*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + lVar19 * 8)),0xff,0xff,0xff);
              reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 8) + *(int *)(param_1 + 0x168) + -0x1e,
                         *(int *)(param_1 + 0x174) * (int)lVar19 + *(int *)(param_1 + 0x16c),
                         (*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + 0x30 + lVar19 * 8)),0xff,0xff,0xff,0);
              lVar19 = lVar19 + 1;
            } while (lVar19 != 6);
            reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 2/3"),0xa4,0xa4,0xa4,1);
          }
          else {
            if (iVar3 != 2) {
              return;
            }
            reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            lVar19 = 0;
            do {
              reinterpret_cast<graphicsclass *>(param_1)->rprint((*(int *)(param_1 + 8) - *(int *)(param_1 + 0x168)) + -0x1e, (int)lVar19 * *(int *)(param_1 + 0x174) +
                         *(int *)(param_1 + 0x174) / 2 + *(int *)(param_1 + 0x16c),
                         (*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + 0x60 + lVar19 * 8)),0xff,0xff,0xff);
              reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 8) + *(int *)(param_1 + 0x168) + -0x1e, (int)lVar19 * *(int *)(param_1 + 0x174) +
                         *(int *)(param_1 + 0x174) / 2 + *(int *)(param_1 + 0x16c),
                         (*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + 0x88 + lVar19 * 8)),0xff,0xff,0xff,0);
              lVar19 = lVar19 + 1;
            } while (lVar19 != 5);
            reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 3/3"),0xa4,0xa4,0xa4,1);
          }
        }
        else {
          if (iVar3 != 5) {
            return;
          }
          iVar3 = *(int *)(self + 0x53fc);
          if (iVar3 == 0) {
            reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x154) + *(int *)(param_1 + 0x160),std::string("GAME BY"),0xc4
                       ,0xc4,0xc4);
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x154), std::string("TERRY CAVANAGH"),0xff,0xff,0xff,0,2);
            reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x154) + *(int *)(param_1 + 0x164),std::string("WWW.DISTRACTIONWARE.COM"),0x80
                       ,0x80,0x80,0);
            reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x158) + *(int *)(param_1 + 0x160),std::string("MUSIC BY"),0xc4
                       ,0xc4,0xc4);
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x158), std::string("CHIPZEL"),0xff,0xff,0xff,0,2);
            reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x158) + *(int *)(param_1 + 0x164),std::string("CHIPZELMUSIC.BANDCAMP.COM"),0x80
                       ,0x80,0x80,0);
            reinterpret_cast<graphicsclass *>(param_1)->rprint(*(int *)(param_1 + 0x148),
                       *(int *)(param_1 + 0x15c) + *(int *)(param_1 + 0x160),std::string("VOICE BY"),0xc4
                       ,0xc4,0xc4);
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(*(int *)(param_1 + 0x14c),*(int *)(param_1 + 0x15c), std::string("JENN FRANK"),0xff,0xff,0xff,0,2);
            reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 0x150),
                       *(int *)(param_1 + 0x15c) + *(int *)(param_1 + 0x164),std::string("WWW.INFINITELIVES.NET"),0x80
                       ,0x80,0x80,0);
            reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 1/3"),0xa4,0xa4,0xa4,1);
          }
          else if (iVar3 == 1) {
            reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            lVar19 = 0;
            do {
              reinterpret_cast<graphicsclass *>(param_1)->rprint((*(int *)(param_1 + 8) - *(int *)(param_1 + 0x168)) + -0x1e,
                         *(int *)(param_1 + 0x174) * (int)lVar19 + *(int *)(param_1 + 0x16c),
                         (*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + lVar19 * 8)),0xff,0xff,0xff);
              reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 8) + *(int *)(param_1 + 0x168) + -0x1e,
                         *(int *)(param_1 + 0x174) * (int)lVar19 + *(int *)(param_1 + 0x16c),
                         (*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + 0x30 + lVar19 * 8)),0xff,0xff,0xff,0);
              lVar19 = lVar19 + 1;
            } while (lVar19 != 6);
            reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 2/3"),0xa4,0xa4,0xa4,1);
          }
          else {
            if (iVar3 != 2) {
              return;
            }
            reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            lVar19 = 0;
            do {
              reinterpret_cast<graphicsclass *>(param_1)->rprint((*(int *)(param_1 + 8) - *(int *)(param_1 + 0x168)) + -0x1e, (int)lVar19 * *(int *)(param_1 + 0x174) +
                         *(int *)(param_1 + 0x174) / 2 + *(int *)(param_1 + 0x16c),
                         (*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + 0x60 + lVar19 * 8)),0xff,0xff,0xff);
              reinterpret_cast<graphicsclass *>(param_1)->print(*(int *)(param_1 + 8) + *(int *)(param_1 + 0x168) + -0x1e, (int)lVar19 * *(int *)(param_1 + 0x174) +
                         *(int *)(param_1 + 0x174) / 2 + *(int *)(param_1 + 0x16c),
                         (*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + 0x88 + lVar19 * 8)),0xff,0xff,0xff,0);
              lVar19 = lVar19 + 1;
            } while (lVar19 != 5);
            reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4) ,std::string("PAGE 3/3"),0xa4,0xa4,0xa4,1);
          }
        }
        return;
      }
      iVar3 = *(int *)(self + 0x53fc);
      if (iVar3 != 0) {
        if (iVar3 == 1) {
          reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4,1) ;
          lVar19 = 0;
          do {
            iVar3 = (*(int *)(param_1 + 8) - *(int *)(param_1 + 0x168)) + -0x1e;
            reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                       *(int *)(param_1 + 0x174) * (int)lVar19 + *(int *)(param_1 + 0x16c),
                       (*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + lVar19 * 8)),0xff,0xff,0xff);
            iVar3 = *(int *)(param_1 + 8) + *(int *)(param_1 + 0x168) + -0x1e;
            reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                       *(int *)(param_1 + 0x174) * (int)lVar19 + *(int *)(param_1 + 0x16c),
                       (*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + 0x30 + lVar19 * 8)),0xff,0xff,0xff,0);
            lVar19 = lVar19 + 1;
          } while (lVar19 != 6);
          reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4), std::string("PAGE 2/3"),0xa4,0xa4,0xa4,1);
        }
        else {
          if (iVar3 != 2) {
            return;
          }
          reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x170),std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4,1) ;
          lVar19 = 0x60;
          iVar3 = 0;
          do {
            iVar7 = (*(int *)(param_1 + 8) - *(int *)(param_1 + 0x168)) + -0x1e;
            reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar7,
                       *(int *)(param_1 + 0x174) * iVar3 +
                       *(int *)(param_1 + 0x174) / 2 + *(int *)(param_1 + 0x16c),(*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + lVar19)),
                       0xff,0xff,0xff);
            iVar7 = *(int *)(param_1 + 8) + *(int *)(param_1 + 0x168) + -0x1e;
            reinterpret_cast<graphicsclass *>(param_1)->print(iVar7,
                       *(int *)(param_1 + 0x174) * iVar3 +
                       *(int *)(param_1 + 0x174) / 2 + *(int *)(param_1 + 0x16c),(*reinterpret_cast<std::string *>(*(long *)(self + 0x5550) + 0x28 + lVar19)),
                       0xff,0xff,0xff,0);
            iVar3 = iVar3 + 1;
            lVar19 = lVar19 + 8;
          } while (iVar3 != 5);
          reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4), std::string("PAGE 3/3"),0xa4,0xa4,0xa4,1);
        }
        return;
      }
      if (self[0x550c] == (char)0x0) {
        iVar7 = 0;
        iVar3 = 0;
      }
      else {
        iVar3 = *(int *)(param_1 + 0x24c);
        iVar7 = iVar3 * 3;
      }
      iVar9 = *(int *)(param_1 + 0x148);
      reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar9,*(int *)(param_1 + 0x29c) + iVar7 + *(int *)(param_1 + 0x160), std::string("GAME BY"),0xc4,0xc4,0xc4);
      iVar9 = *(int *)(param_1 + 0x14c);
      reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar9,*(int *)(param_1 + 0x29c) + iVar7,std::string("TERRY CAVANAGH"),0xff,0xff,0xff,0 ,2);
      iVar9 = *(int *)(param_1 + 0x150);
      reinterpret_cast<graphicsclass *>(param_1)->print(iVar9,*(int *)(param_1 + 0x29c) + iVar7 + *(int *)(param_1 + 0x164), std::string("WWW.DISTRACTIONWARE.COM"),0x80,0x80,0x80,0);
      iVar7 = iVar3 * 4;
      iVar9 = *(int *)(param_1 + 0x148);
      reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar9,*(int *)(param_1 + 0x3b4) + iVar7 + *(int *)(param_1 + 0x160), std::string("MUSIC BY"),0xc4,0xc4,0xc4);
      iVar9 = *(int *)(param_1 + 0x14c);
      reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar9,*(int *)(param_1 + 0x3b4) + iVar7,std::string("CHIPZEL"),0xff,0xff,0xff,0 ,2);
      iVar9 = *(int *)(param_1 + 0x150);
      reinterpret_cast<graphicsclass *>(param_1)->print(iVar9,*(int *)(param_1 + 0x3b4) + iVar7 + *(int *)(param_1 + 0x164), std::string("CHIPZELMUSIC.BANDCAMP.COM"),0x80,0x80,0x80,0);
      iVar9 = iVar3 * 5;
      iVar7 = *(int *)(param_1 + 0x148);
      reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar7,*(int *)(param_1 + 0x4cc) + iVar9 + *(int *)(param_1 + 0x160), std::string("VOICE BY"),0xc4,0xc4,0xc4);
      iVar7 = *(int *)(param_1 + 0x14c);
      reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar7,*(int *)(param_1 + 0x4cc) + iVar9,std::string("JENN FRANK"),0xff,0xff,0xff,0 ,2);
      iVar7 = *(int *)(param_1 + 0x150);
      reinterpret_cast<graphicsclass *>(param_1)->print(iVar7,*(int *)(param_1 + 0x4cc) + iVar9 + *(int *)(param_1 + 0x164), std::string("WWW.INFINITELIVES.NET"),0x80,0x80,0x80,0);
      iVar7 = *(int *)(param_1 + 0x148);
      iVar3 = iVar3 * 6;
      reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar7,*(int *)(param_1 + 0x5e4) + iVar3 + *(int *)(param_1 + 0x160), std::string("PORT BY"),0xc4,0xc4,0xc4);
      iVar7 = *(int *)(param_1 + 0x14c);
      reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar7,*(int *)(param_1 + 0x5e4) + iVar3,std::string("ETHAN LEE"),0xff,0xff,0xff,0 ,2);
      iVar7 = *(int *)(param_1 + 0x150);
      reinterpret_cast<graphicsclass *>(param_1)->print(iVar7,*(int *)(param_1 + 0x5e4) + iVar3 + *(int *)(param_1 + 0x164), std::string("FLIBITIJIBIBO.COM"),0x80,0x80,0x80,0);
      iVar3 = 0;
      reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x7c)) + *(int *)(param_1 + 0xb4), std::string("PAGE 1/3"),0xa4,0xa4,0xa4,1);
    }
    else if (iVar3 == 2) {
      iVar3 = *(int *)param_1 + -10;
      reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x5498)),0xff,0xff,0xff);
      uVar16 = *(unsigned int *)(param_2 + 0x30);
      if ((int)uVar16 < 0) {
        uVar16 = uVar16 + 0xf;
      }
      if ((uVar16 & 0x10) == 0) {
        *(int *)(self + 0x114) = 0xff;
        uVar18 = 0xff;
      }
      else {
        *(int *)(self + 0x114) = 200;
        uVar18 = 200;
      }
      iVar3 = 0;
      reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,*(int *)(param_1 + 0xd0) - *(int *)(param_1 + 0xd8),std::string("WARNING"), uVar18,uVar18,0,1,3);
      uVar4 = *(int *)(self + 0x114);
      iVar3 = 0;
      reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8),std::string("THIS WILL DELETE YOUR PROGRESS"), uVar4,uVar4,0,1);
      uVar4 = *(int *)(self + 0x114);
      iVar3 = 0;
      reinterpret_cast<graphicsclass *>(param_1)->print(0,
                 *(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8) + *(int *)(param_1 + 0xb4),
                 std::string("ARE YOU SURE?"),uVar4,uVar4,0,1);
      iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x54a0)),1);
      *(int *)(self + 0x114) = iVar3 / 2 + 0x14;
      iVar3 = 0;
      reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0xdc),(*reinterpret_cast<std::string *>(self + 0x54a0)),0xff,0xff,0xff,1);
    }
    else if (iVar3 == 3) {
      if (self[0x9a90] != (char)0x0) {
        iVar3 = 5;
        reinterpret_cast<graphicsclass *>(param_1)->print(5,*(int *)(param_1 + 0x134),std::string("FAVOURITE"),0xff,0xff,0xff,0);
      }
      iVar3 = *(int *)param_1 + -10;
      reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x5498)),0xff,0xff,0xff);
      if (*(int *)(self + 0x53c8) == 0) {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) / 2,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) / 2,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) / 2,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) / 2,std::string("POINT"),0xff,0xff,0xff);
      }
      if (*(int *)(self + 0x53cc) == 0) {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) + *(int *)(param_1 + 0x174)
                   ,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) + *(int *)(param_1 + 0x174)
                   ,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) + *(int *)(param_1 + 0x174)
                   ,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) + *(int *)(param_1 + 0x174)
                   ,std::string("LINE"),0xff,0xff,0xff);
      }
      if (*(int *)(self + 0x53d0) == 0) {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 2,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 2,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 2,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 2,std::string("TRIANGLE"),0xff,0xff,0xff);
      }
      if (*(int *)(self + 0x53e0) == 0) {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 3,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 3,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 3,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 3,std::string("SQUARE"),0xff,0xff,0xff);
      }
      if (*(int *)(self + 0x53e4) == 0) {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 4,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 4,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 4,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 4,std::string("PENTAGON"),0xff,0xff,0xff);
      }
      if (*(int *)(self + 0x53e8) == 0) {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 5,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 5,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = *(int *)(param_1 + 8) + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 5,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = *(int *)(param_1 + 8) + -0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,
                   *(int *)(param_1 + 0x174) / 2 +
                   *(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x16c) +
                   *(int *)(param_1 + 0x174) * 5,std::string("HEXAGON"),0xff,0xff,0xff);
      }
      iVar3 = 0;
      reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,*(int *)(param_1 + 0x2c4) + *(int *)(param_1 + 0x29c),std::string("ACHIEVEMENTS"), 0xff,0xff,0xff,1,2);
    }
    else {
      if (iVar3 == 4) {
        iVar3 = *(int *)param_1 + -10;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x5458)),0xff,0xff,0xff) ;
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,0x5a,std::string("OPTIONS"),0xff,0xff,0xff,1,3);
        if (self[0x14] == (char)0x0) {
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,0xb4,std::string("CHANGE TO FULLSCREEN"),0xff,0xff,0xff,1);
        }
        else {
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,0xb4,std::string("CHANGE TO WINDOW"),0xff,0xff,0xff,1);
        }
        if (*(int *)(self + 0xc) == 1) {
          reinterpret_cast<graphicsclass *>(param_1)->print(0,0xdc,std::string("DISABLE SOUND"),0xff,0xff,0xff,1);
        }
        else {
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,0xdc,std::string("ENABLE SOUND"),0xff,0xff,0xff,1);
        }
        if (*(int *)(self + 0xc1a4) == 1) {
          reinterpret_cast<graphicsclass *>(param_1)->print(0,0x104,std::string("DISABLE VSYNC"),0xff,0xff,0xff,1);
        }
        else {
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,0x104,std::string("ENABLE VSYNC"),0xff,0xff,0xff,1);
        }
        if (self[0x5740] == (char)0x0) {
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,300,std::string("ENABLE ARCADE MODE"),0xff,0xff,0xff,1);
        }
        else {
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,300,std::string("DISABLE ARCADE MODE"),0xff,0xff,0xff,1);
        }
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->print(0,0x154,std::string("DELETE RECORDS"),0xff,0xff,0xff,1);
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->print(0,0x17c,std::string("CHANGE USERNAME"),0xff,0xff,0xff,1);
        if (*(int *)(self + 0xc1b8) != 3) {
          return;
        }
        iVar3 = *(int *)(param_2 + 0x30);
        iVar3 = iVar3 + 0x80;
        reinterpret_cast<graphicsclass *>(param_1)->print(0,0x1b8,std::string("FOR ARCADES, TOURNAMENTS, PARTIES AND EVENTS!"),iVar3,iVar3,iVar3,1);
        return;
      }
      if (iVar3 == 5) {
        iVar3 = *(int *)param_1 + -10;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x5458)),0xff,0xff,0xff) ;
        iVar7 = 0;
        if (self[0x550c] != (char)0x0) {
          iVar7 = *(int *)(param_1 + 0x454);
        }
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,*(int *)(param_1 + 0x29c) + iVar7,std::string("LEADERBOARDS"),0xff,0xff,0xff,1,2 );
        // disasm 0x43f3bb..0x43f43b: stagename((6 - menu@0x53fc) % 6) + " GLOBAL HIGHSCORES"
        reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x350) + iVar7,
                   reinterpret_cast<gameclass *>(self)->stagename((6 - *(int *)(self + 0x53fc)) % 6) + " GLOBAL HIGHSCORES",
                   0xff,0xff,0xff,1);
        iVar3 = *(int *)(param_1 + 0x1a34);
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x5bc) + iVar7,std::string("FETCHING DATA FROM SCOREOID"),0xff,0xff,0xff );
        iVar3 = *(int *)(param_1 + 0x1a34) - *(int *)(param_2 + 0x30) / 10;
        reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,iVar7 + *(int *)(param_1 + 0x620),std::string("PLEASE WAIT"),0xc0,0xc0,0xc0 );
      }
      else {
        if (iVar3 == 6) {
          iVar3 = *(int *)param_1 + -10;
          reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x5458)),0xff,0xff, 0xff);
          iVar3 = 0;
          if (self[0x550c] != (char)0x0) {
            iVar3 = *(int *)(param_1 + 0x454);
          }
          iVar7 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,iVar3 + *(int *)(param_1 + 0x29c),std::string("LEADERBOARDS"),0xff,0xff,0xff,1 ,2);
          // disasm 0x43f77f..: stagename((6 - menu@0x53fc) % 6) + " TOP 500 - VERSUS FRIENDS"
          reinterpret_cast<graphicsclass *>(param_1)->print(0,iVar3 + *(int *)(param_1 + 0x350),
                     reinterpret_cast<gameclass *>(self)->stagename((6 - *(int *)(self + 0x53fc)) % 6) + " TOP 500 - VERSUS FRIENDS",
                     0xff,0xff,0xff,1 );
          iVar7 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,iVar3 + *(int *)(param_1 + 0x8b4),std::string("PRESS UP AND DOWN TO SCROLL"),0xff,0xff,0xff,1 );
          iVar7 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,iVar3 + *(int *)(param_1 + 0x918),std::string("PRESS LEFT AND RIGHT TO CHANGE PAGE"),0xff,0xff,0xff,1 );
          iVar7 = *(int *)(self + 0x95e8);
          if (iVar7 == 0) {
            if (*(int *)(self + 0x95ec) == 0) {
              iVar7 = *(int *)(param_2 + 0x30) + 0x80;
              reinterpret_cast<graphicsclass *>(param_1)->print(0,iVar3 + *(int *)(param_1 + 0x5bc),std::string("ERROR: SCORES UNAVAILABLE"),iVar7,iVar7, iVar7,1);
            }
            else {
              iVar7 = *(int *)(param_2 + 0x30) + 0x80;
              reinterpret_cast<graphicsclass *>(param_1)->print(0,iVar3 + *(int *)(param_1 + 0x594),std::string("ADD FRIENDS ON STEAM TO"),iVar7,iVar7, iVar7,1);
              iVar7 = *(int *)(param_2 + 0x30) + 0x80;
              reinterpret_cast<graphicsclass *>(param_1)->print(0,iVar3 + *(int *)(param_1 + 0x5f8),std::string("FILL THIS LEADERBOARD"),iVar7,iVar7, iVar7,1);
            }
            iVar7 = *(int *)(self + 0x95e8);
          }
          if (iVar7 == 1) {
            iVar7 = *(int *)(param_2 + 0x30);
            iVar7 = iVar7 + 0x80;
            reinterpret_cast<graphicsclass *>(param_1)->print(0,iVar3 + *(int *)(param_1 + 0x594),std::string("ADD FRIENDS ON STEAM TO"),iVar7,iVar7, iVar7,1);
            iVar7 = *(int *)(param_2 + 0x30) + 0x80;
            reinterpret_cast<graphicsclass *>(param_1)->print(0,iVar3 + *(int *)(param_1 + 0x5f8),std::string("FILL THIS LEADERBOARD"),iVar7,iVar7, iVar7,1);
          }
          uVar16 = *(unsigned int *)(self + 0xc1b8);
          uVar15 = uVar16;
          do {
            if ((uVar15 < 500) && ((int)uVar15 < *(int *)(self + 0x95e8))) {
              // row entry (disasm 0x43f978..0x43faa0): rank int @ (row+0x576)*0x10+0x14,
              // name string @ +8, score int @ +0x10
              uVar16 = *(unsigned int *)(self + 0x95f0);
              if (uVar16 == uVar15) {
                iVar9 = *(int *)(param_2 + 0x30);
                iVar10 = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1444);
                reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar10, iVar3 + *(int *)(param_1 + (long)(int)((uVar15 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),ofToString<int>(*(int *)(self + ((long)(int)uVar16 + 0x576) * 0x10 + 0x14)), 0xff - iVar9,0x80,0x80);
                iVar9 = *(int *)(param_2 + 0x30);
                iVar10 = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1480);
                reinterpret_cast<graphicsclass *>(param_1)->print(iVar10, iVar3 + *(int *)(param_1 + (long)(int)((uVar16 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),(*reinterpret_cast<std::string *>(self + ((long)(int)uVar16 + 0x576) * 0x10 + 8)), 0xff - iVar9,0x80,0x80,0);
                iVar9 = *(int *)(param_2 + 0x30);
                iVar7 = *(int *)(self + 0x5400) * 0x32 + *(int *)(param_1 + 0x1af4);
                reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar7, iVar3 + *(int *)(param_1 + (long)(int)((uVar16 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),reinterpret_cast<gameclass *>(self)->converttotimer(*(int *)(self + ((long)(int)uVar16 + 0x576) * 0x10 + 0x10), *reinterpret_cast<helpclass *>(param_2)), 0xff - iVar9,0x80,0x80);
              }
              else {
                iVar9 = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1444);
                reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar9, iVar3 + *(int *)(param_1 + (long)(int)((uVar15 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),ofToString<int>(*(int *)(self + ((long)(int)uVar15 + 0x576) * 0x10 + 0x14)),0xc0, 0xc0,0xc0);
                iVar9 = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1480);
                reinterpret_cast<graphicsclass *>(param_1)->print(iVar9, iVar3 + *(int *)(param_1 + (long)(int)((uVar15 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),(*reinterpret_cast<std::string *>(self + ((long)(int)uVar15 + 0x576) * 0x10 + 8)),0xc0, 0xc0,0xc0,0);
                iVar7 = *(int *)(self + 0x5400) * 0x32 + *(int *)(param_1 + 0x1af4);
                reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar7, iVar3 + *(int *)(param_1 + (long)(int)((uVar15 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),reinterpret_cast<gameclass *>(self)->converttotimer(*(int *)(self + ((long)(int)uVar15 + 0x576) * 0x10 + 0x10), *reinterpret_cast<helpclass *>(param_2)),0xc0, 0xc0,0xc0);
              }
              uVar16 = *(unsigned int *)(self + 0xc1b8);
            }
            uVar15 = uVar15 + 1;
          } while ((int)uVar15 <= (int)(uVar16 + 0xb));
          return;
        }
        if (iVar3 == 7) {
          iVar3 = *(int *)param_1 + -10;
          reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x5458)),0xff,0xff, 0xff);
          iVar3 = 0;
          if (self[0x550c] != (char)0x0) {
            iVar3 = *(int *)(param_1 + 0x454);
          }
          iVar7 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,iVar3 + *(int *)(param_1 + 0x29c),std::string("LEADERBOARDS"),0xff,0xff,0xff,1 ,2);
          // disasm 0x4400cc..0x440116: stagename((6 - menu@0x53fc) % 6) + " GLOBAL HIGHSCORES"
          reinterpret_cast<graphicsclass *>(param_1)->print(0,iVar3 + *(int *)(param_1 + 0x350),
                     reinterpret_cast<gameclass *>(self)->stagename((6 - *(int *)(self + 0x53fc)) % 6) + " GLOBAL HIGHSCORES",
                     0xff,0xff,0xff,1 );
          iVar7 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,iVar3 + *(int *)(param_1 + 0x8b4),std::string("PRESS UP AND DOWN TO SCROLL"),0xff,0xff,0xff,1 );
          if (*(int *)(self + 0x95ec) == 0) {
            iVar7 = *(int *)(param_2 + 0x30) + 0x80;
            reinterpret_cast<graphicsclass *>(param_1)->print(0,iVar3 + *(int *)(param_1 + 0x5bc),std::string("ERROR: SCORES UNAVAILABLE"),iVar7,iVar7, iVar7,1);
          }
          uVar16 = *(unsigned int *)(self + 0xc1b8);
          if ((int)uVar16 < 0) {
            *(int *)(self + 0xc1b8) = 0;
            uVar16 = 0;
          }
          do {
            if ((uVar16 < 500) && ((int)uVar16 < *(int *)(self + 0x95ec))) {
              // row entry (base 0x76a, same layout as menu 6): rank @ +0x14,
              // name @ +8, score @ +0x10
              uVar15 = *(unsigned int *)(self + 0x95f4);
              if (uVar15 == uVar16) {
                iVar9 = *(int *)(param_2 + 0x30);
                iVar10 = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1444);
                reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar10, iVar3 + *(int *)(param_1 + (long)(int)((uVar16 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),ofToString<int>(*(int *)(self + ((long)(int)uVar15 + 0x76a) * 0x10 + 0x14)), 0xff - iVar9,0x80,0x80);
                iVar9 = *(int *)(param_2 + 0x30);
                iVar10 = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1480);
                reinterpret_cast<graphicsclass *>(param_1)->print(iVar10, iVar3 + *(int *)(param_1 + (long)(int)((uVar15 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),(*reinterpret_cast<std::string *>(self + ((long)(int)uVar15 + 0x76a) * 0x10 + 8)), 0xff - iVar9,0x80,0x80,0);
                iVar9 = *(int *)(param_2 + 0x30);
                iVar7 = *(int *)(self + 0x5400) * 0x32 + *(int *)(param_1 + 0x1af4);
                reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar7, iVar3 + *(int *)(param_1 + (long)(int)((uVar15 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),reinterpret_cast<gameclass *>(self)->converttotimer(*(int *)(self + ((long)(int)uVar15 + 0x76a) * 0x10 + 0x10), *reinterpret_cast<helpclass *>(param_2)), 0xff - iVar9,0x80,0x80);
              }
              else {
                iVar9 = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1444);
                reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar9, iVar3 + *(int *)(param_1 + (long)(int)((uVar16 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),ofToString<int>(*(int *)(self + ((long)(int)uVar16 + 0x76a) * 0x10 + 0x14)),0xc0, 0xc0,0xc0);
                iVar9 = *(int *)(self + 0x5400) * -0x32 + *(int *)(param_1 + 0x1480);
                reinterpret_cast<graphicsclass *>(param_1)->print(iVar9, iVar3 + *(int *)(param_1 + (long)(int)((uVar16 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),(*reinterpret_cast<std::string *>(self + ((long)(int)uVar16 + 0x76a) * 0x10 + 8)),0xc0, 0xc0,0xc0,0);
                iVar7 = *(int *)(self + 0x5400) * 0x32 + *(int *)(param_1 + 0x1af4);
                reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar7, iVar3 + *(int *)(param_1 + (long)(int)((uVar16 - *(int *)(self + 0xc1b8)) * 0x19 + 0x78) * 4 + 0x1fc),reinterpret_cast<gameclass *>(self)->converttotimer(*(int *)(self + ((long)(int)uVar16 + 0x76a) * 0x10 + 0x10), *reinterpret_cast<helpclass *>(param_2)),0xc0, 0xc0,0xc0);
              }
            }
            uVar16 = uVar16 + 1;
          } while ((int)uVar16 <= *(int *)(self + 0xc1b8) + 0xb);
          return;
        }
        if (iVar3 == 8) {
          iVar3 = *(int *)param_1 + -10;
          reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x134),(*reinterpret_cast<std::string *>(self + 0x5458)),0xff,0xff, 0xff);
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,0x2d,std::string("JOYPAD SETTINGS"),0xff,0xff,0xff,1,2);
          // PORT (SCOPE-CUT joypad config, faithfully reconstructed): the original
          // built each label into a reused stack temp then printed it; Ghidra
          // rendered every temp as std::string("JOYPAD SETTINGS"). Restored to the
          // real labels and gc->getcontrolname(code) results (getcontrolname is
          // const — no game-state side effects).
          if (self[0x98] == (char)0x0) {
            reinterpret_cast<graphicsclass *>(param_1)->print(0,0x6e,std::string("ENABLE JOYPAD"),0xff,0xff,0xff,1);
          }
          else {
            reinterpret_cast<graphicsclass *>(param_1)->print(0,0x6e,std::string("DISABLE JOYPAD"),0xff,0xff,0xff,1);
            if (*(int *)(self + 0x94) != 0) {
              reinterpret_cast<graphicsclass *>(param_1)->print(0,0x96,std::string("SWITCH TO XBOX MODE"),0xff,0xff,0xff,1);
              if (self[0x99] != (char)0x0) {
                iVar3 = *(int *)(param_2 + 0x30) + 0x80;
                reinterpret_cast<graphicsclass *>(param_1)->rprint(0x224,*(int *)(self + 0xc1b8) * 0x28 + 0x6e,std::string("???"), iVar3,iVar3,iVar3);
              }
              reinterpret_cast<graphicsclass *>(param_1)->print(0xdc,0xbe,std::string("LEFT: "),0xff,0xff,0xff,0);
              if ((self[0x99] == (char)0x0) || (*(int *)(self + 0xc1b8) != 2)) {
                reinterpret_cast<graphicsclass *>(param_1)->rprint(0x224,0xbe,reinterpret_cast<gameclass *>(self)->getcontrolname(*reinterpret_cast<std::string *>(self + 0x50)),0xc4,0xc4,0xc4);
              }
              reinterpret_cast<graphicsclass *>(param_1)->print(0xdc,0xe6,std::string("RIGHT: "),0xff,0xff,0xff,0);
              if ((self[0x99] == (char)0x0) || (*(int *)(self + 0xc1b8) != 3)) {
                reinterpret_cast<graphicsclass *>(param_1)->rprint(0x224,0xe6,reinterpret_cast<gameclass *>(self)->getcontrolname(*reinterpret_cast<std::string *>(self + 0x58)),0xc4,0xc4,0xc4);
              }
              reinterpret_cast<graphicsclass *>(param_1)->print(0xdc,0x10e,std::string("ACTION: "),0xff,0xff,0xff,0);
              if ((self[0x99] == (char)0x0) || (*(int *)(self + 0xc1b8) != 4)) {
                reinterpret_cast<graphicsclass *>(param_1)->rprint(0x224,0x10e,reinterpret_cast<gameclass *>(self)->getcontrolname(*reinterpret_cast<std::string *>(self + 0x60)),0xc4,0xc4,0xc4);
              }
              reinterpret_cast<graphicsclass *>(param_1)->print(0xdc,0x136,std::string("BACK: "),0xff,0xff,0xff,0);
              if ((self[0x99] == (char)0x0) || (*(int *)(self + 0xc1b8) != 5)) {
                reinterpret_cast<graphicsclass *>(param_1)->rprint(0x224,0x136,reinterpret_cast<gameclass *>(self)->getcontrolname(*reinterpret_cast<std::string *>(self + 0x68)),0xc4,0xc4,0xc4);
              }
              reinterpret_cast<graphicsclass *>(param_1)->print(0xdc,0x15e,std::string("SCORES: "),0xff,0xff,0xff,0);
              if ((self[0x99] == (char)0x0) || (*(int *)(self + 0xc1b8) != 6)) {
                reinterpret_cast<graphicsclass *>(param_1)->rprint(0x224,0x15e,reinterpret_cast<gameclass *>(self)->getcontrolname(*reinterpret_cast<std::string *>(self + 0x70)),0xc4,0xc4,0xc4);
              }
              reinterpret_cast<graphicsclass *>(param_1)->print(0xdc,0x186,std::string("UP: "),0xff,0xff,0xff,0);
              if ((self[0x99] == (char)0x0) || (*(int *)(self + 0xc1b8) != 7)) {
                reinterpret_cast<graphicsclass *>(param_1)->rprint(0x224,0x186,reinterpret_cast<gameclass *>(self)->getcontrolname(*reinterpret_cast<std::string *>(self + 0x40)),0xc4,0xc4,0xc4);
              }
              reinterpret_cast<graphicsclass *>(param_1)->print(0xdc,0x1ae,std::string("DOWN: "),0xff,0xff,0xff,0);
              if ((self[0x99] != (char)0x0) && (*(int *)(self + 0xc1b8) == 8)) {
                return;
              }
              reinterpret_cast<graphicsclass *>(param_1)->rprint(0x224,0x1ae,reinterpret_cast<gameclass *>(self)->getcontrolname(*reinterpret_cast<std::string *>(self + 0x48)),0xc4,0xc4,0xc4);
              return;
            }
            reinterpret_cast<graphicsclass *>(param_1)->print(0,0x96,std::string("CUSTOMIZE CONTROLS"),0xff,0xff,0xff,1);
            iVar3 = *(int *)(param_2 + 0x30) + 0x80;
            reinterpret_cast<graphicsclass *>(param_1)->print(0,0x104,std::string("JOYPAD IS AUTO CONFIGURED"),iVar3,iVar3,iVar3,1);
            iVar3 = *(int *)(param_2 + 0x30) + 0x80;
            reinterpret_cast<graphicsclass *>(param_1)->print(0,0x11d,std::string("FOR XBOX 360 PADS"),iVar3,iVar3,iVar3,1);
          }
          return;
        }
        if (iVar3 == 9) {
          // PORT (SCOPE-CUT username entry — typed-text input is out of scope):
          // reconstructed so it compiles/renders. The A..Z on-screen keyboard is
          // ofToString(char) per key; Ghidra rendered every letter temp as "_".
          reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0x3b4),std::string("ENTER YOUR NAME FOR ONLINE LEADERBOARDS"),0xc4,0xc4,0xc4,1) ;
          if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,*(int *)(param_1 + 0x544),(*reinterpret_cast<std::string *>(self + 0x98b0)),0xff,0xff,0xff, 1,2);
          }
          else {
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,*(int *)(param_1 + 0x544),(*reinterpret_cast<std::string *>(self + 0x98b0)),0xff,0xff,0xff, 1,2);
            uVar4 = *(int *)(param_1 + 0x5b4);
            iVar3 = *(int *)(param_1 + 0x17c4);
            iVar7 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x98b0)),2);
            reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar3 + iVar7 / 2,uVar4,std::string("_"),0xff,0xff,0xff,0,2);
          }
          pgVar20 = param_1 + 0x121c;
          cVar14 = 'A';
          do {
            std::string letter(1, cVar14);
            iVar3 = *(int *)pgVar20;
            reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,*(int *)(param_1 + 0x724),letter,0xd7,0xd7, 0xd7,0);
            cVar14 = cVar14 + '\x01';
            pgVar20 = pgVar20 + 0x68;
          } while (cVar14 != '[');
          iVar3 = *(int *)(param_1 + 0x1cac);
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,*(int *)(param_1 + 0x724),std::string(" "),0xd7,0xd7, 0xd7,0);  // PORT: space-bar key
          iVar3 = *(int *)(param_1 + (long)(*(int *)param_1 + -0x14) * 4 + 0x119c);
          reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,*(int *)(param_1 + 0x79c),std::string("DEL  END"),0xd7,0xd7, 0xd7);
        }
        else {
          if (iVar3 != 10) {
            return;
          }
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,*(int *)(param_1 + 0xd0),std::string("OVERSCAN SETTINGS"),0xff,0xff,0xff,1,2 );
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8), std::string("USE OUYA D-PAD TO ADJUST TV OVERSCAN"),0xc4,0xc4,0xc4,1);
          iVar3 = 0;
          reinterpret_cast<graphicsclass *>(param_1)->print(0, ((*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8) +
                      *(int *)(param_1 + 0xb4)) - *(int *)(param_1 + 0x17c)) -
                     *(int *)(param_1 + 0x20c),std::string("PRESS O BUTTON TO START GAME"),0xc4,0xc4,0xc4,1);
        }
      }
    }
  }
  else {
    if (*(int *)(self + 0x53bc) < 0) {
      return;
    }
    if (*(int *)(self + 0x551c) < 1) {
      if (self[0x5740] == (char)0x0) {
        // disasm 0x439ed5..0x439f12: drawimage(sel = (mode@0x54fc==3), x = gfx+0x128,
        // y = gfx+0x12c - fade@0x5544 - 15*offset@0x5400, flip=false)
        reinterpret_cast<graphicsclass *>(param_1)->drawimage(
                   (*(int *)(self + 0x54fc) == 3) ? 1 : 0,
                   *(int *)(param_1 + 0x128),
                   (*(int *)(param_1 + 0x12c) - *(int *)(self + 0x5544)) +
                   *(int *)(self + 0x5400) * -0xf, false);
        iVar3 = *(int *)(param_1 + 0x130);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(self + 0x5400) * -0xf +
                   (*(int *)(param_1 + 0x134) - *(int *)(self + 0x5544)),(*reinterpret_cast<std::string *>(self + 0x54b0)),0xff, 0xff,0xff,0);
      }
      // ---- game-over "LAST m:ss" readout (disasm 0x439fa0..0x43a1d7) ----
      {
        int t = *(int *)(self + 0x28b8);
        *reinterpret_cast<std::string *>(self + 0x108) = ofToString<int>(t / 0x3c);
        iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x72c));
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,*(int *)(param_1 + 0xe0),std::string("LAST"),0xff,0xff,0xff,0);
        iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0x104)) - *(int *)(param_1 + 0x360));
        reinterpret_cast<graphicsclass *>(param_1)->rbigprint(iVar3,*(int *)(param_1 + 0xe0) - *(int *)(param_1 + 0x13c), (*reinterpret_cast<std::string *>(self + 0x108)),0xd7,0xd7,0xd7,0,2);
        iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0x104)) - *(int *)(param_1 + 0x350));
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3, (*(int *)(param_1 + 0xe0) + *(int *)(param_1 + 0xbc)) - *(int *)(param_1 + 0x13c), std::string(":") + ofToString<std::string>(reinterpret_cast<helpclass *>(param_2)->twodigits(t % 0x3c)),0xd7,0xd7,0xd7,0);
      }
      // ---- "BEST m:ss" / "NEW RECORD" / "NEW HIGH SCORE" (0x43a1e0..0x43a4cd) ----
      if ((self[0x5740] == (char)0x0) || (*(int *)(self + 0x5748) < 0)) {
        iVar3 = *(int *)(self + 0x53bc);
        iVar7 = (self[0x5410] == (char)0x0) ? 0 : 3;
        int tb = *(int *)(self + (long)(iVar3 + iVar7) * 4 + 0x28a0);
        if (*(int *)(self + 0x28b8) != tb) {
          *reinterpret_cast<std::string *>(self + 0x108) = ofToString<int>(tb / 0x3c);
          iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x6ac));
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,*(int *)(param_1 + 0xe8),std::string("BEST"),0xff,0xff,0xff ,0);
          iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0x104)) - *(int *)(param_1 + 0x2e8));
          reinterpret_cast<graphicsclass *>(param_1)->rbigprint(iVar3,*(int *)(param_1 + 0xe8) - *(int *)(param_1 + 0x13c), (*reinterpret_cast<std::string *>(self + 0x108)),0xd7,0xd7,0xd7,0,2);
          iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0x104)) - *(int *)(param_1 + 0x2d8));
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar3, (*(int *)(param_1 + 0xe8) + *(int *)(param_1 + 0xbc)) -
                     *(int *)(param_1 + 0x13c),std::string(":") + ofToString<std::string>(reinterpret_cast<helpclass *>(param_2)->twodigits(tb % 0x3c)),0xd7,0xd7,0xd7,0);
        }
        else {
          iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x65c));
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,*(int *)(param_1 + 0xe8),std::string("NEW RECORD"),0xff,0xff,0xff,0 );
        }
      }
      else {
        iVar3 = *(int *)(self + 0x5400) * 0x3c + ((*(int *)param_1 - *(int *)(param_1 + 0xf8)) - *(int *)(param_1 + 0x65c));
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,*(int *)(param_1 + 0xe8),std::string("NEW HIGH SCORE"),0xff,0xff,0xff,0 );
      }
      // ---- left panel: "LEVEL n" + level name / NEXT LEVEL AT (0x43a4e0..0x43a760,
      //      rank>5 branch 0x43b870, rank<5 branch 0x43ba61) ----
      if (self[0x5740] == (char)0x0) {
        int rank = *(int *)(self + 0x28d4);
        if (rank < 6) {
          *(int *)(self + 0x118) = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("LEVEL ") + ofToString<int>(rank + 1),2);
          *(int *)(self + 0x114) = *(int *)(param_1 + 0x404) - *(int *)(self + 0x118) / 2;
          iVar7 = *(int *)(self + 0x5400) * -0x3c + *(int *)(self + 0x114) +
                  *(int *)(param_1 + 0xfc) + *(int *)(param_1 + 0x11c);
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar7,*(int *)(param_1 + 0xe0),std::string("LEVEL ") + ofToString<int>(rank + 1),0xff,0xff,0xff ,0,2);
          iVar7 = *(int *)(self + 0x5400) * -0x3c + *(int *)(self + 0x114) + *(int *)(self + 0x118) + *(int *)(param_1 + 0xfc) + *(int *)(param_1 + 0x11c);
          reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar7,*(int *)(param_1 + 0xe0) + *(int *)(param_1 + 0xd8), reinterpret_cast<gameclass *>(self)->getlevel(rank),0xff,0xff,0xff);
        }
        else {
          *(int *)(self + 0x118) = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("LEVEL ") + ofToString<int>(6),2);
          *(int *)(self + 0x114) = *(int *)(param_1 + 0x404) - *(int *)(self + 0x118) / 2;
          iVar7 = *(int *)(self + 0x5400) * -0x3c + *(int *)(self + 0x114) +
                  *(int *)(param_1 + 0xfc) + *(int *)(param_1 + 0x11c);
          reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar7,*(int *)(param_1 + 0xe0),std::string("LEVEL ") + ofToString<int>(6),0xff,0xff,0xff ,0,2);
          iVar7 = *(int *)(self + 0x5400) * -0x3c + *(int *)(self + 0x114) + *(int *)(self + 0x118) + *(int *)(param_1 + 0xfc) + *(int *)(param_1 + 0x11c);
          reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar7,*(int *)(param_1 + 0xe0) + *(int *)(param_1 + 0xd8), std::string("HEXAGON"),0xff,0xff,0xff);
        }
        if (*(int *)(self + 0x28d4) < 5) {
          iVar7 = *(int *)(self + 0x5400) * -0x3c + *(int *)(param_1 + 0x42c) +
                  *(int *)(param_1 + 0xfc);
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar7,*(int *)(param_1 + 0xec),std::string("NEXT LEVEL AT"),0xff,0xff,0xff ,0);
          iVar3 = *(int *)(self + 0x5400) * -0x3c + *(int *)(param_1 + 0x51c) +
                  *(int *)(param_1 + 0xfc);
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,*(int *)(param_1 + 0xec) + *(int *)(param_1 + 0x84), reinterpret_cast<gameclass *>(self)->rankuptime(*(int *)(self + 0x28d4)),0xff,0xff,0xff,0);
        }
        else {
          iVar3 = *(int *)(self + 0x5400) * -0x3c + *(int *)(param_1 + 0x42c) +
                  *(int *)(param_1 + 0xfc) + *(int *)(param_1 + 0x140) + -5;
          reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,*(int *)(param_1 + 0x84) / 2 + *(int *)(param_1 + 0xec), std::string("STAGE COMPLETE"),0xff,0xff,0xff,0);
        }
      }
      else {
        iVar7 = *(int *)(self + 0x5400) * -0x3c + 0x1e;
        reinterpret_cast<graphicsclass *>(param_1)->bigprint(iVar7,*(int *)(param_1 + 0xe0) + -0x46,std::string("HIGH SCORES"),0xff,0xff,0xff, 0,2);
        iVar9 = 0;
        iVar7 = 0;
        do {
          local_98 = *(int *)(self + 0x5748);
          if (local_98 == iVar7) {
            uVar4 = *(int *)(param_1 + 0x29e0);
            if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
              uVar1 = *(int *)(param_1 + 0x29b8);
              uVar2 = *(int *)(param_1 + 0x2990);
              // disasm 0x43bfd7..0x43c0c9: entered name + two-space pad, right-aligned
              // by len("W") on the skewed column
              iVar8 = *(int *)(param_1 + 0xe0);
              iVar10 = *(int *)(self + 0x5400);
              dVar21 = *(double *)(self + 0x5530);
              iVar6 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("W"),1);
              iVar10 = (int)((((double)(local_98 * 0x1b) * dVar21 + (double)(iVar10 * -0x3c + 0xc6)) - (double)iVar6) - DAT_007880b8);
              reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar10,local_98 * 0x1b + iVar8,(*reinterpret_cast<std::string *>(self + (long)(iVar7 + *(int *)(self + 0x574c)) * 8 + 0x55c0)) + "  ",uVar2,uVar1,uVar4 );
            }
            else {
              uVar1 = *(int *)(param_1 + 0x2990);
              uVar2 = *(int *)(param_1 + 0x29b8);
              iVar8 = *(int *)(param_1 + 0xe0);
              iVar6 = local_98 * 0x1b;
              iVar10 = *(int *)(self + 0x5400);
              dVar21 = *(double *)(self + 0x5530);
              iVar5 = reinterpret_cast<graphicsclass *>(param_1)->len(std::string("W"),1);
              iVar10 = (int)((((double)iVar6 * dVar21 + (double)(iVar10 * -0x3c + 0xc6)) - (double)iVar5) - DAT_007880b8);
              reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar10,iVar8 + iVar6,(*reinterpret_cast<std::string *>(self + (long)(iVar7 + *(int *)(self + 0x574c)) * 8 + 0x55c0)) + "  ",uVar1,uVar2,uVar4);
              uVar4 = *(int *)(param_1 + 0x29b8);
              uVar1 = *(int *)(param_1 + 0x2990);
              uVar2 = *(int *)(param_1 + 0x29e0);
              iVar10 = (int)((double)(*(int *)(self + 0x5400) * -0x3c + 0xc6) + (double)iVar6 * *(double *)(self + 0x5530));
              reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar10,iVar6 + *(int *)(param_1 + 0xe0),std::string("_"),uVar1, uVar4,uVar2);
            }
            local_98 = local_98 * 0x1b;
            uVar4 = *(int *)(param_1 + 0x29b8);
            uVar1 = *(int *)(param_1 + 0x2990);
            uVar2 = *(int *)(param_1 + 0x29e0);
            iVar10 = (int)((double)(*(int *)(self + 0x5400) * -0x3c + 0x148) + (double)local_98 * *(double *)(self + 0x5530));
            reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar10,local_98 + *(int *)(param_1 + 0xe0),reinterpret_cast<gameclass *>(self)->converttotimer(*(int *)(self + (long)(iVar7 + *(int *)(self + 0x574c)) * 4 + 0x56b0), *reinterpret_cast<helpclass *>(param_2)),uVar1, uVar4,uVar2);
          }
          else {
            // disasm 0x43c290..0x43c39c: name @ 0x55c0[idx] (white), time from
            // score array @ 0x56b0[idx] (gray)
            iVar10 = (int)((double)(*(int *)(self + 0x5400) * -0x3c + 0xc6) + (double)iVar9 * *(double *)(self + 0x5530));
            reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar10,iVar9 + *(int *)(param_1 + 0xe0),(*reinterpret_cast<std::string *>(self + (long)(iVar7 + *(int *)(self + 0x574c)) * 8 + 0x55c0)),0xff,0xff, 0xff);
            iVar10 = (int)((double)(*(int *)(self + 0x5400) * -0x3c + 0x148) + (double)iVar9 * *(double *)(self + 0x5530));
            reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar10,iVar9 + *(int *)(param_1 + 0xe0),reinterpret_cast<gameclass *>(self)->converttotimer(*(int *)(self + (long)(iVar7 + *(int *)(self + 0x574c)) * 4 + 0x56b0), *reinterpret_cast<helpclass *>(param_2)),0xd7,0xd7, 0xd7);
          }
          iVar7 = iVar7 + 1;
          iVar9 = iVar9 + 0x1b;
        } while (iVar7 != 5);
        if (-1 < *(int *)(self + 0x5748)) {
          iVar3 = 0x20;
          cVar14 = 'A';
          do {
            // disasm 0x43c508..0x43c580: A..Z picker row at y=0x14a, 26px apart
            reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,0x14a,ofToString<char>(cVar14),0xd7,0xd7,0xd7,0);
            cVar14 = cVar14 + '\x01';
            iVar3 = iVar3 + 0x1a;
          } while (cVar14 != '[');
          iVar3 = 0x2c4;
          reinterpret_cast<graphicsclass *>(param_1)->print(0x2c4,0x14a,std::string("_"),0xd7,0xd7,0xd7,0);
          iVar3 = *(int *)param_1 + -0x14;
          reinterpret_cast<graphicsclass *>(param_1)->rprint(iVar3,0x168,std::string("DEL  END"),0xd7,0xd7,0xd7);
          // orig: goto 0x43bb2c — joins the same fall-through point below
        }
      }
      if ((self[0x5740] == (char)0x0) || (*(int *)(self + 0x5748) < 0)) {
        iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5488)),1);
        *(int *)(self + 0x114) = iVar3 / 2 + *(int *)(param_1 + 0x24c);
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->print(0, (*(int *)(param_1 + 4) - *(int *)(param_1 + 0x6c)) +
                   *(int *)(self + 0x5400) * 0xf,(*reinterpret_cast<std::string *>(self + 0x5488)),0xff,0xff,0xff,1);
      }
      else if (*(int *)(param_2 + 0x34) % 0x20 < 0x11) {
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 4) + -0x5a + *(int *)(self + 0x5400) * 0xf, std::string("CONGRATULATIONS"),0xa4,0xa4,0xa4,1);
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 4) + -0x41 + *(int *)(self + 0x5400) * 0xf, std::string("ENTER YOUR NAME"),0xa4,0xa4,0xa4,1);
      }
      else {
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 4) + -0x5a + *(int *)(self + 0x5400) * 0xf, std::string("CONGRATULATIONS"),0xff,0xff,0xff,1);
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 4) + -0x41 + *(int *)(self + 0x5400) * 0xf, std::string("ENTER YOUR NAME"),0xff,0xff,0xff,1);
      }
      // disasm 0x43a856..0x43a903 (+black variant 0x43dd65): bottom-right prompt
      // string @0x5468
      param_1[0x29fc] = (char)0x0;
      iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5468)),1);
      *(int *)(self + 0x114) = iVar3 + *(int *)(param_1 + 0x224);
      if ((*(int *)(self + 0x53bc) == 2) && (self[0x5410] != (char)0x0)) {
        iVar3 = *(int *)param_1 - *(int *)(self + 0x114);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x134) - *(int *)(self + 0x5400) * *(int *)(param_1 + 0x238),
                   (*reinterpret_cast<std::string *>(self + 0x5468)),0,0,0,0);
        if (self[0x5740] != (char)0x0) {
          return;
        }
        iVar3 = *(int *)(param_1 + 0x130);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(self + 0x5400) * -0xf +
                   (*(int *)(param_1 + 0x134) - *(int *)(self + 0x5544)),(*reinterpret_cast<std::string *>(self + 0x54b0)),0,0,0,0) ;
      }
      else {
        iVar3 = *(int *)param_1 - *(int *)(self + 0x114);
        reinterpret_cast<graphicsclass *>(param_1)->print(iVar3,
                   *(int *)(param_1 + 0x134) - *(int *)(self + 0x5400) * *(int *)(param_1 + 0x238),
                   (*reinterpret_cast<std::string *>(self + 0x5468)),0xff,0xff,0xff,0);
      }
    }
    else {
      uVar16 = *(unsigned int *)(param_2 + 0x30);
      if ((int)uVar16 < 0) {
        uVar16 = uVar16 + 0xf;
      }
      if ((uVar16 & 0x10) == 0) {
        *(int *)(self + 0x114) = 0xff;
        uVar4 = 0xff;
      }
      else {
        *(int *)(self + 0x114) = 200;
        uVar4 = 200;
      }
      iVar3 = 0;
      reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,*(int *)(param_1 + 0xd0),std::string("CONGRATULATIONS"),uVar4,uVar4,uVar4,1,2) ;
      if (*(int *)(self + 0x551c) == 1) {
        uVar4 = *(int *)(self + 0x114);
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8),std::string("LEVEL COMPLETE"), uVar4,uVar4,uVar4,1);
        *(int *)(self + 0x118) =
             ((*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8) + *(int *)(param_1 + 0xb4)) -
             *(int *)(param_1 + 0x17c)) - *(int *)(param_1 + 0x20c);
        iVar3 = *(int *)(self + 0x53bc);
        if (self[0x5410] == (char)0x0) {
          if (iVar3 == 0) {
            uVar4 = *(int *)(self + 0x114);
            iVar3 = 0;
            reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(self + 0x118),std::string("A NEW HYPER MODE IS AVAILABLE"),uVar4,uVar4,uVar4, 1);
            goto LAB_0043bee2;
          }
          if (iVar3 == 1) {
            uVar4 = *(int *)(self + 0x114);
            reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(self + 0x118),std::string("A NEW HYPER MODE IS AVAILABLE"),uVar4,uVar4,uVar4, 1);
          }
          else {
            if (iVar3 != 2) goto LAB_00439406;
            uVar4 = *(int *)(self + 0x114);
            reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(self + 0x118),std::string("A NEW HYPER MODE IS AVAILABLE"),uVar4,uVar4,uVar4, 1);
          }
        }
        else if (iVar3 == 0) {
          uVar4 = *(int *)(self + 0x114);
          local_7c = *(int *)(self + 0x53c8) + *(int *)(self + 0x53cc) + *(int *)(self + 0x53d0) +
                     *(int *)(self + 0x53e0) + *(int *)(self + 0x53e4) + *(int *)(self + 0x53e8);
          reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(self + 0x118),ofToString<int>(local_7c) + "/6 SIDES COMPLETE",uVar4,uVar4,uVar4,1) ;
          if (iVar3 == 1) {
            uVar4 = *(int *)(self + 0x114);
            local_7c = *(int *)(self + 0x53c8) + *(int *)(self + 0x53cc) + *(int *)(self + 0x53d0) +
                       *(int *)(self + 0x53e0) + *(int *)(self + 0x53e4) + *(int *)(self + 0x53e8);
            reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(self + 0x118),ofToString<int>(local_7c) + "/6 SIDES COMPLETE",uVar4,uVar4,uVar4, 1);
          }
          else {
            if (iVar3 != 2) goto LAB_00439406;
            uVar4 = *(int *)(self + 0x114);
            local_7c = *(int *)(self + 0x53c8) + *(int *)(self + 0x53cc) + *(int *)(self + 0x53d0) +
                       *(int *)(self + 0x53e0) + *(int *)(self + 0x53e4) + *(int *)(self + 0x53e8);
            reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(self + 0x118),ofToString<int>(local_7c) + "/6 SIDES COMPLETE",uVar4,uVar4,uVar4, 1);
          }
        }
      }
      else if (*(int *)(self + 0x551c) == 2) {
        uVar4 = *(int *)(self + 0x114);
        *(int *)(self + 0x118) =
             (*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0xd8) + *(int *)(param_1 + 0xb4)) -
             *(int *)(param_1 + 0x84);
        iVar3 = 0;
        reinterpret_cast<graphicsclass *>(param_1)->bigprint(0,*(int *)(self + 0x118),std::string("GAME COMPLETE"),uVar4,uVar4,uVar4,1,2) ;
LAB_0043bee2:
      }
LAB_00439406:
      if (*(int *)(self + 0x5520) < 0x3c) {
        return;
      }
      // bottom prompt string @0x5480 (black on stage 2, else white)
      iVar3 = reinterpret_cast<graphicsclass *>(param_1)->len((*reinterpret_cast<std::string *>(self + 0x5480)),1);
      *(int *)(self + 0x114) = iVar3 / 2 + *(int *)(param_1 + 0x24c);
      if (*(int *)(self + 0x53bc) == 2) {
        reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0xdc),(*reinterpret_cast<std::string *>(self + 0x5480)),0,0,0,1);
      }
      else {
        reinterpret_cast<graphicsclass *>(param_1)->print(0,*(int *)(param_1 + 0xdc),(*reinterpret_cast<std::string *>(self + 0x5480)),0xff,0xff,0xff,1);
      }
    }
  }
LAB_0043aab9:
  // PORT: the original's manual COW-string refcount decrement + _Rep::_M_destroy
  // of the last temporary is handled automatically by C++ RAII here.
  return;
}

// PORT-only member wrapper. The match build uses the byte-exact asm stub in
// stubs_auto.cpp (gated out here); the port calls this real C++ body instead.
void gameclass::drawgui_text(graphicsclass &param_1, helpclass &param_2) {
    gameclass_drawgui_text_impl(reinterpret_cast<char *>(this),
                                reinterpret_cast<char *>(&param_1),
                                reinterpret_cast<char *>(&param_2));
}
