// gameclass::drawgui_text — HUD/menu text geometry, split out of gameclass.cpp
// (largest function). Static _impl + method wrapper.
#include "gameclass.h"
#include "ofMain.h"
#include "graphicsclass.h"
#include "helpclass.h"
#include "ofxShapeBatchRenderer.h"
#include <cmath>
#include <cstring>
#include <string>

// Static char*-forwarders (self as char*), duplicated for this TU.
// DAT_ rodata constants (guarded copies; also in gameclass.cpp).
#ifndef DAT_007880b8
#define DAT_007880b8 (5.0)
#endif
#ifndef DAT_007db048
#define DAT_007db048 (2.87e-322)
#endif

#define GC(s) static_cast<gameclass *>(static_cast<void *>(s))
#define GX(g) (*static_cast<graphicsclass *>(static_cast<void *>(g)))
static void drawbox(char *s, char *g, int a, int b, int c, int d, int e, int f) { GC(s)->drawbox(GX(g), a, b, c, d, e, f); }
static void drawline(char *s, char *g, int a, int b, int c, int d, int e) { GC(s)->drawline(GX(g), a, b, c, d, e); }
static void drawrealline(char *s, char *g, int a, int b, int c, int d, int e, int f, int h, int i, int j) { GC(s)->drawrealline(GX(g), a, b, c, d, e, f, h, i, j); }
static void drawguipoly(char *s, char *g, int a, int b, int c, int d, int e, int f, int h, int i) { GC(s)->drawguipoly(GX(g), a, b, c, d, e, f, h, i); }
static void drawlevel(char *s, char *g, int a, int b, int c, int d, int e) { GC(s)->drawlevel(GX(g), a, b, c, d, e); }
static void drawskewpoly_left(char *s, char *g, int a, int b, int c, int d) { GC(s)->drawskewpoly_left(GX(g), a, b, c, d); }
static void drawskewpoly_right(char *s, char *g, int a, int b, int c, int d) { GC(s)->drawskewpoly_right(GX(g), a, b, c, d); }
static void drawskewpoly_center(char *s, char *g, int a, int b, int c, int d, int e) { GC(s)->drawskewpoly_center(GX(g), a, b, c, d, e); }
static void drawskewpoly_center_button(char *s, char *g, int a, int b, int c, int d, int e) { GC(s)->drawskewpoly_center_button(GX(g), a, b, c, d, e); }
static void drawleftbutton(char *s, char *g, int a, int b, bool c) { GC(s)->drawleftbutton(GX(g), a, b, c); }
static void drawrightbutton(char *s, char *g, int a, int b, bool c) { GC(s)->drawrightbutton(GX(g), a, b, c); }



static void gameclass_drawgui_text_impl(char *self, char *param_1, char *param_2)

{
    gameclass *gc = (gameclass *)self;
    graphicsclass *gfx = (graphicsclass *)param_1;
    helpclass *help = (helpclass *)param_2;
  // NOTE: this function is one giant reused-scratch-register decompile. A
  // handful of locals below have one consistent role throughout and were
  // renamed; iVar3/iVar5/iVar6/iVar7/iVar8/iVar9/uVar15/uVar16/dVar21/
  // local_98/local_7c are each reused for several *unrelated* things
  // (x/y positions, string lengths, stage/row indices, fade values...) in
  // different branches, so they're left under their Ghidra names rather
  // than given a name that would be wrong in some of their uses.
  int color2;
  int color3;
  int iVar3;
  // color1/color2/color3: scratch ints that hold an r/g/b (or greyscale)
  // channel byte just before a print()/bigprint() call; which of the three
  // maps to r/g/b varies per call site. color1 is also reused twice, very
  // briefly, to hold a text width (see the two call sites below flagged
  // "reused as a width here").
  int color1;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  // rowy: computed y-coordinate for a leaderboard/rank row, fed straight
  // into the following print()/rprint() call.
  int rowy;
  // unused_cowptr/unused_strbuf_*: dead stack temps left over from the
  // decompiled std::string COW refcount juggling. They're written but
  // never read back (RAII handles the real string lifetime in the port);
  // kept as inert no-ops rather than deleted since this pass is rename-only.
  long *unused_cowptr;
  // keych: 'A'..'Z' iterator for the on-screen keyboard picker (two
  // identical loops render the same picker row twice).
  char keych;
  unsigned int uVar15;
  unsigned int uVar16;
  // blinklevel: 0xff or 200 depending on the blink/pulse phase bit, used as
  // the r=g channel (b=0) for the flashing "WARNING" text.
  unsigned long blinklevel;
  // idx: generic loop index / byte offset. Dominant role is the credits
  // list loop counter (0..N over the self+0x5550 vector); reused once,
  // briefly, for an unrelated texture-frame byte offset (flagged below).
  long idx;
  // keyxptr: walks the array of on-screen-keyboard key x-positions
  // (self+param_1 + 0x121c, stride 0x68) while keych advances 'A'->'Z'.
  char *keyxptr;
  double dVar21;
  // drawy: y draw-position for the countdown/record texture, paired with
  // the (unrenamed, similarly tangled) dVar21 x-position.
  double drawy;
  int local_98;
  int local_7c;
  long unused_strbuf_a [2];
  long unused_strbuf_b [2];
  long unused_strbuf_c [2];
  long unused_strbuf_src [3];

  if ((gc->start_pulse < 2) || (gc->start_camera < 300)) {
    if (-1 < gc->curstage) {
      if (gc->field_550d != (char)0x0) {
        if (gc->field_5510 == 1) {
          iVar3 = gfx->len((gc->levelnames[4]),1);
          gc->field_114 = iVar3 / 2 + gfx->_pad0a[50];
          drawskewpoly_center(self,param_1,gfx->center_x - gc->field_114,
                              gc->_pg1[1] * -8 + 0x19,
                              gfx->center_x + gc->field_114,
                              gfx->_pad0a_138[0] + gc->_pg1[1] * -8,1);
          iVar3 = 0;
          gfx->print(0,gfx->_pad0a[60] + gc->_pg1[1] * -8, (gc->levelnames[3]),0xff,0xff,0xff,1);
          iVar3 = 0;
          gfx->print(0,
                     gfx->_pad0a[60] + gfx->gfield_84 +
                     gc->_pg1[1] * -8,(gc->levelnames[4]),0xff,0xff,0xff,1);
        }
        drawleftbutton(self,param_1,0x50,gfx->design_h - gfx->gfield_7c, (bool)gc->assigned[2]);
        drawrightbutton(self,param_1,(gfx->design_w + -0x50) - gfx->gfield_70,
                        gfx->design_h - gfx->gfield_7c,(bool)gc->assigned[3]);
        return;
      }
      if (gfx->flag14845 != (char)0x0) {
        ofSetColor(0xff,0xff,0xff);
        if (gc->levelup_flag < 1) {
          if ((int)*(unsigned int *)(&gc->damage_flash_timer) < 1) {
            if (gc->cur_stage_num < 5) {
              iVar3 = gc->field_28d8 + 6;
              gc->_p_110[0] = iVar3;
            }
            else if (gc->current_time ==
                     *(int *)(self + (long)(int)((~-(unsigned int)(gc->hyperflag == (char)0x0) & 3) +
                                                gc->curstage) * 4 + 0x28a0)) {
              gc->_p_110[0] = 2;
              gc->bar_start = 0;
              iVar3 = 2;
              gc->bar_end = gc->current_time;
            }
            else {
              iVar3 = gfx->hudint1;
              gc->_p_110[0] = 3;
              if (iVar3 == 3) {
                iVar3 = 3;
              }
              else {
                gfx->setgametext(3,(std::string("BEST: ") + (gc->levelnames[4])));
                iVar3 = gc->_p_110[0];
              }
            }
            // color1 reused as a text width here, not a color.
            color1 = gfx->len((gfx->gametext[iVar3]),1);
            gc->field_118 = color1;
            gfx->updatetopleft(gc->_p_110[0],gc->pulse_decay_timer);
          }
          else if ((*(unsigned int *)(&gc->damage_flash_timer) & 8) == 0) {
            gfx->updatebigtopleft(0xd,2);
          }
          else {
            gfx->updatebigtopleft(0x14,2);
          }
        }
        else {
          iVar3 = gc->cur_stage_num;
          gc->field_114 = 0;
          if (iVar3 == 1) {
            iVar3 = gfx->len(std::string("LINE"),2);
            gc->field_114 = iVar3 + 0x1e;
            iVar3 = gc->cur_stage_num;
          }
          if (iVar3 == 2) {
            iVar3 = gfx->len(std::string("TRIANGLE"),2);
            gc->field_114 = iVar3 + 0x1e;
            iVar3 = gc->cur_stage_num;
          }
          if (iVar3 == 3) {
            iVar3 = gfx->len(std::string("SQUARE"),2);
            gc->field_114 = iVar3 + 0x1e;
            iVar3 = gc->cur_stage_num;
          }
          if (iVar3 == 4) {
            iVar3 = gfx->len(std::string("PENTAGON"),2);
            gc->field_114 = iVar3 + 0x1e;
            iVar3 = gc->cur_stage_num;
          }
          if (iVar3 == 5) {
            iVar3 = gfx->len(std::string("HEXAGON"),2);
            gc->field_114 = iVar3 + 0x1e;
          }
          uVar16 = *(unsigned int *)(&gc->levelup_flag);
          if ((int)uVar16 < 0) {
            uVar16 = uVar16 + 7;
          }
          if ((uVar16 & 8) == 0) {
            gfx->updatetopleft(4,0);
            gfx->updatebigtopleft(gc->cur_stage_num + 0xe,gfx->gfield_84 + -1);
          }
          else {
            gfx->updatetopleft(5,0);
            gfx->updatebigtopleft(gc->cur_stage_num + 0x15,gfx->gfield_84 + -1);
          }
        }
        unused_cowptr = unused_strbuf_src;
        local_7c = ((gc->current_time / 0x3c) * 0x3c) / 0x3c;
        (gc->str_108) = ofToString(0);
        iVar3 = (int)(long)(gc->str_108).length();
        if ((long)gfx->timer_val != (long)(gc->str_108).length()) {
          gfx->timer_val = iVar3;
          gfx->hudint2 = 0xffffffff;
        }
        iVar3 = (iVar3 + -1) * gfx->gfield_c0;
        gc->field_114 = iVar3;
        if (gc->hyperflag == (char)0x0) {
          gfx->updatetopright(0,iVar3);
        }
        else {
          gfx->updatetopright(1,iVar3);
        }
        gfx->updatetimer(((gc->current_time / 0x3c) * 0x3c) / 0x3c);
        if (gc->fullscreen != (char)0x0) {
          drawy = (double)*(float *)((char *)(&gfx->hud[0]) + 4) * gfx->sy +
                   gfx->oy;
          dVar21 = (double)*(float *)(&gfx->hud[0]) * gfx->sx +
                   gfx->ox;
          // idx reused as a texture-frame byte offset here, unrelated to the
          // credits-loop counter role documented at its declaration.
          idx = (long)(gc->current_time % 0x3c) * 0x50;
          ((ofTexture *)((char *)(&gfx->glyphs[0]) + (idx)))->draw((float)dVar21, (float)drawy);
          return;
        }
        // idx reused as a texture-frame byte offset here too (see above).
        idx = (long)(gc->current_time % 0x3c) * 0x50;
        ((ofTexture *)((char *)(&gfx->glyphs[0]) + (idx)))->draw((float)(*(int *)(&gfx->hud[0])), (float)(*(int *)((char *)(&gfx->hud[0]) + 4)));
        return;
      }
      ofSetColor(0xff,0xff,0xff);
      if (gc->levelup_flag < 1) {
        if (0 < (int)*(unsigned int *)(&gc->damage_flash_timer)) {
          if ((*(unsigned int *)(&gc->damage_flash_timer) & 8) == 0) {
            iVar3 = gfx->_pad0a[45];
            gfx->bigprint(iVar3,gfx->_pad0a[32],std::string("NEW RECORD"),0xff,0xff, 0xff,0,2);
          }
          else {
            iVar3 = gfx->_pad0a[45];
            gfx->bigprint(iVar3,gfx->_pad0a[32],std::string("NEW RECORD"),0xa4,0xa4, 0xa4,0,2);
          }
        }
        else if (gc->cur_stage_num < 5) {
          // PORT (from disasm @+0x747e): string@0x108 = getlevel(self+0x28d8),
          // the level name. Ghidra dropped the getlevel arg + the sret slot.
          gc->str_108 =
              gc->getlevel(gc->field_28d8);
        }
        else {
          if (gc->current_time !=
              *(int *)(self + (long)(int)((~-(unsigned int)(gc->hyperflag == (char)0x0) & 3) +
                                         gc->curstage) * 4 + 0x28a0)) {
            // PORT (from disasm @+0x22.. getbest + operator+): "BEST: " + best time
            gc->str_108 = std::string("BEST: ") +
                gc->getbest(*(helpclass *)(param_2));
          }
          else {
            gc->str_108 = "NEW RECORD";
            gc->bar_start = 0;
            gc->bar_end = gc->current_time;
          }
        }
        // color1 reused as a text width here, not a color.
        color1 = gfx->len(gfx->gametext[gc->_p_110[0]],1);
        gc->field_118 = color1;
        iVar3 = gfx->_pad0a[45] + gc->pulse_decay_timer;
        gfx->print(iVar3,gfx->_pad0a[32],(gc->str_108),0xff,0xff,0xff, 0);
      }
      else {
        iVar3 = gc->cur_stage_num;
        gc->field_114 = 0;
        if (iVar3 == 1) {
          iVar3 = gfx->len(std::string("LINE"),2);
          gc->field_114 = iVar3 + gfx->_pad0a[60];
          iVar3 = gc->cur_stage_num;
        }
        if (iVar3 == 2) {
          iVar3 = gfx->len(std::string("TRIANGLE"),2);
          gc->field_114 = iVar3 + gfx->_pad0a[60];
          iVar3 = gc->cur_stage_num;
        }
        if (iVar3 == 3) {
          iVar3 = gfx->len(std::string("SQUARE"),2);
          gc->field_114 = iVar3 + gfx->_pad0a[60];
          iVar3 = gc->cur_stage_num;
        }
        if (iVar3 == 4) {
          iVar3 = gfx->len(std::string("PENTAGON"),2);
          gc->field_114 = iVar3 + gfx->_pad0a[60];
          iVar3 = gc->cur_stage_num;
        }
        if (iVar3 == 5) {
          iVar3 = gfx->len(std::string("HEXAGON"),2);
          gc->field_114 = iVar3 + gfx->_pad0a[60];
        }
        uVar16 = *(unsigned int *)(&gc->levelup_flag);
        if ((int)uVar16 < 0) {
          uVar16 = uVar16 + 7;
        }
        // PORT (from disasm): "LEVEL UP" small header, then the level NAME
        // (getlevel(self+0x28d4)) big below. Ghidra collapsed both the getlevel
        // arg and its returned string into a bogus std::string("LEVEL UP").
        if ((uVar16 & 8) == 0) {
          iVar7 = gfx->_pad0a[45];
          gfx->print(iVar7,gfx->_pad0a[32],std::string("LEVEL UP"),0xff,0xff, 0xff,0);
          iVar3 = gfx->_pad0a[45];
          gfx->bigprint(iVar3,gfx->_pad0a[54],gc->getlevel(gc->cur_stage_num),0xff,0xff, 0xff,0,2);
        }
        else {
          iVar7 = gfx->_pad0a[45];
          gfx->print(iVar7,gfx->_pad0a[32],std::string("LEVEL UP"),0xa4,0xa4, 0xa4,0);
          iVar3 = gfx->_pad0a[45];
          gfx->bigprint(iVar3,gfx->_pad0a[54],gc->getlevel(gc->cur_stage_num),0xa4,0xa4, 0xa4,0,2);
        }
      }
      local_7c = ((gc->current_time / 0x3c) * 0x3c) / 0x3c;
      // PORT: string@0x108 = whole seconds as text (Ghidra lost the ofToString arg).
      gc->str_108 = ofToString(local_7c);
      iVar3 = (int)(long)(gc->str_108).length();
      if ((long)gfx->timer_val != (long)(gc->str_108).length()) {
        gfx->timer_val = iVar3;
        gfx->hudint2 = 0xffffffff;
      }
      gc->field_114 = (iVar3 + -1) * gfx->gfield_c0;
      if (gc->hyperflag == (char)0x0) {
        iVar3 = ((gfx->design_w - gfx->_pad0a[203]) + gfx->_pad0a[70]) -
                gc->field_114;
        gfx->rprint(iVar3,gfx->_pad0a[32],std::string("TIME"),0xff,0xff,0xff) ;
      }
      else {
        iVar3 = ((gfx->design_w - gfx->_pad0a[203]) + gfx->_pad0a[70]) -
                gc->field_114;
        gfx->rprint(iVar3,gfx->_pad0a[32],std::string("HYPER MODE"),0xff,0xff,0xff) ;
      }
      iVar3 = (gfx->design_w - gfx->_pad0a[203]) + gfx->_pad0a[110] +
              gfx->_pad0a[64];
      gfx->rbigprint(iVar3,gfx->_pad0a[32],(gc->str_108),0xd7,0xd7,0xd7,0, 2);
      // PORT: ":CC" sub-second part = ":" + twodigits(frames % 60), drawn small
      // right of the big seconds. (Ghidra tangled the stack-temp reuse here; the
      // disasm shows twodigits + operator+(const char* ":", string), no getbest.)
      {
        std::string frac = std::string(":") +
            help->twodigits(gc->current_time % 0x3c);
        iVar3 = (gfx->design_w - gfx->_pad0a[203]) + gfx->_pad0a[68] +
                gfx->_pad0a[110];
        gfx->print(iVar3,gfx->_pad0a[32] + gfx->_pad0a[48], frac,0xd7,0xd7,0xd7,0);
      }
      return;
    }
    if (gc->curstage != -2) {
      return;
    }
    if (gc->arcademode == (char)0x0) {
      // PORT: drawimage(int,int,int,bool) is a no-op stub; Ghidra dropped its
      // 3rd int arg (*(param_1+0x12c), recovered from disasm @0x439943).
      gfx->drawimage((gc->graphicsmode == 3),gfx->gfield_128,gfx->gfield_12c, (bool)((char)gfx->gfield_12c - (char)gc->field_5544) );
      iVar3 = gfx->gfield_130;
      gfx->print(iVar3,gfx->gfield_134 - gc->field_5544, (gc->levelnames[11]),0xff,0xff,0xff,0);
    }
    iVar3 = gc->_pg1[0];
    gc->field_118 = 0;
    // PORT-approx: iVar7 feeds getbestmenu(stage). The original uses a per-branch
    // constant stage (0..5); Ghidra collapsed them into this garbage read. Best
    // times are empty until a run is recorded, so the selected-stage index is a
    // faithful-enough proxy for the on-screen best-time readouts.
    iVar7 = gc->_pg1[0];
    if (iVar3 == 0) {
      iVar3 = help->glow;
      iVar9 = gfx->gfield_88;
      gfx->bigprint(iVar9,gfx->gfield_74 + gfx->_pad0a[40], std::string("HEXAGON"),0xff - iVar3,0xc4 - iVar3,0x40,0,2);
      iVar3 = gfx->gfield_8c;
      gfx->print(iVar3,
                 gfx->gfield_74 + gfx->gfield_80 + gfx->_pad0a[40],
                 std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
      iVar3 = gfx->gfield_90;
      gfx->print(iVar3,
                 gfx->gfield_74 + gfx->gfield_80 + gfx->_pad0a[40],
                 std::string("HARD"),0xff,0xff,0xff,0);
      if (gc->arcademode == (char)0x0) {
        iVar3 = gfx->gfield_8c;
        gfx->print(iVar3,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84 +
                   gfx->_pad0a[40],std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
        iVar3 = gfx->gfield_90;
        gfx->print(iVar3,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84 +
                   gfx->_pad0a[40],gc->getbestmenu(iVar7, *(helpclass *)(param_2)),0xff,0xff,0xff,0);
        unused_strbuf_b[0] = unused_strbuf_src[0];
      }
      else {
        iVar3 = gfx->gfield_8c;
        gfx->print(iVar3,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84 +
                   gfx->_pad0a[40],std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
        // PORT-simplified (hypermode-only, unreachable until unlocked): the
        // original appends " (" + per-stage hyper-best (self+0x55c0) + ")" to the
        // best time. Ghidra tangled the COW temp reuse; the port shows the plain
        // best time below (the parenthesised hyper-best suffix is dropped).
        iVar3 = gfx->gfield_90;
        gfx->print(iVar3,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84 +
                   gfx->_pad0a[40],gc->getbest(*(helpclass *)(param_2)),0xff,0xff,0xff,0);
LAB_0043aef7:
      }
joined_r0x0043da3a:
    }
    else {
      if (iVar3 == 5) {
        iVar3 = help->glow;
        iVar9 = gfx->gfield_88;
        gfx->bigprint(iVar9,gfx->gfield_74 + gfx->_pad0a[40], std::string("HEXAGONER"),0xc4 - iVar3,0xff - iVar3,0x40,0,2);
        iVar3 = gfx->gfield_8c;
        gfx->print(iVar3,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->_pad0a[40],
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        iVar3 = gfx->gfield_90;
        gfx->print(iVar3,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->_pad0a[40],
                   std::string("HARDER"),0xff,0xff,0xff,0);
        if (gc->arcademode != (char)0x0) {
          iVar3 = gfx->gfield_8c;
          gfx->print(iVar3,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // PORT-simplified (hypermode-only): plain best time; parenthesised
          // hyper-best suffix (self+0x55e8) dropped — see the 0x55c0 note above.
          iVar3 = gfx->gfield_90;
          gfx->print(iVar3,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],gc->getbest(*(helpclass *)(param_2)),0xff,0xff,0xff,0);
          goto LAB_0043aef7;
        }
        iVar3 = gfx->gfield_8c;
        gfx->print(iVar3,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84 +
                   gfx->_pad0a[40],std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
        iVar3 = gfx->gfield_90;
        gfx->print(iVar3,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84 +
                   gfx->_pad0a[40],gc->getbestmenu(iVar7, *(helpclass *)(param_2)),0xff,0xff,0xff,0);
        unused_strbuf_b[0] = unused_strbuf_src[0];
        goto joined_r0x0043da3a;
      }
      if (iVar3 == 4) {
        iVar3 = help->glow_counter - help->glow_counter % 0x10;
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0xf;
        }
        iVar3 = iVar3 >> 4;
        gc->field_114 = iVar3;
        if (iVar3 == 0) {
          iVar3 = help->glow;
          iVar9 = gfx->gfield_88;
          gfx->bigprint(iVar9,gfx->gfield_74 + gfx->_pad0a[40], std::string("HEXAGONEST"),0xff - iVar3,0xff - iVar3,0x40,0,2);
          iVar3 = gc->field_114;
        }
        if (iVar3 == 1) {
          iVar3 = help->glow;
          gfx->bigprint(gfx->gfield_88,
                     gfx->gfield_74 + gfx->_pad0a[40],std::string("HEXAGONEST"),0x40,
                     0xff - iVar3,0xff - iVar3,0,2);
          iVar3 = gc->field_114;
        }
        if (iVar3 == 2) {
          iVar3 = help->glow;
          gfx->bigprint(gfx->gfield_88,
                     gfx->gfield_74 + gfx->_pad0a[40],std::string("HEXAGONEST"),
                     0xff - iVar3,0x40,0xff - iVar3,0,2);
          iVar3 = gc->field_114;
        }
        if (iVar3 == 3) {
          iVar3 = help->glow;
          iVar9 = gfx->gfield_88;
          gfx->bigprint(iVar9,gfx->gfield_74 + gfx->_pad0a[40], std::string("HEXAGONEST"),0x40,0xff - iVar3,0x40,0,2);
        }
        iVar3 = gfx->gfield_8c;
        gfx->print(iVar3,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->_pad0a[40],
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        iVar3 = gfx->gfield_90;
        gfx->print(iVar3,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->_pad0a[40],
                   std::string("HARDEST"),0xff,0xff,0xff,0);
        if (gc->arcademode != (char)0x0) {
          iVar3 = gfx->gfield_8c;
          gfx->print(iVar3,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // PORT-simplified (hypermode-only): plain best time; parenthesised
          // hyper-best suffix (self+0x5610) dropped — see the 0x55c0 note above.
          iVar3 = gfx->gfield_90;
          gfx->print(iVar3,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],gc->getbest(*(helpclass *)(param_2)),0xff,0xff,0xff,0);
          goto LAB_0043aef7;
        }
        iVar3 = gfx->gfield_8c;
        gfx->print(iVar3,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84 +
                   gfx->_pad0a[40],std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
        iVar3 = gfx->gfield_90;
        gfx->print(iVar3,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84 +
                   gfx->_pad0a[40],gc->getbestmenu(iVar7, *(helpclass *)(param_2)),0xff,0xff,0xff,0);
        unused_strbuf_b[0] = unused_strbuf_src[0];
        goto joined_r0x0043da3a;
      }
      if (iVar3 == 3) {
        if (gc->compl_a[0] != 1) goto LAB_00439a18;
        iVar3 = help->glow;
        gfx->bigprint(gfx->gfield_88,
                   gfx->gfield_74 + gfx->_pad0a[40],std::string("HEXAGON"),0x40,
                   0x80 - iVar3,0xff - iVar3 / 2,0,2);
        gfx->print(gfx->gfield_8c,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->_pad0a[40],
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        gfx->print(gfx->gfield_90,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->_pad0a[40],
                   std::string("HARDESTER"),0xff,0xff,0xff,0);
        if (gc->arcademode == (char)0x0) {
          gfx->print(gfx->gfield_8c,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
          gfx->print(gfx->gfield_90,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],gc->getbestmenu(iVar7, *(helpclass *)(param_2)),0xff,0xff,0xff,0);
        }
        else {
          gfx->print(gfx->gfield_8c,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // PORT-simplified (hypermode-only, unreachable until unlocked): the
          // original value line is best + converttotimer(self+0x5638 record).
          // Ghidra tangled the temp reuse; the port shows the plain best time.
          gfx->print(gfx->gfield_90,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],gc->getbest(*(helpclass *)(param_2)),0xff,0xff,0xff,0);
        }
        iVar3 = help->glow;
        gfx->rprint(gfx->design_w - gfx->_pad0a[40],
                   gfx->gfield_74 - gfx->_pad0a[40],std::string("HYPER MODE"),0x40,
                   0x80 - iVar3,0xff - iVar3 / 2);
      }
      else if (iVar3 == 2) {
        if (gc->compl_a[1] != 1) goto LAB_00439a18;
        color1 = gfx->light_b[7];
        color2 = gfx->light_g[7];
        color3 = gfx->light_r[7];
        gfx->bigprint(gfx->gfield_88,
                   gfx->gfield_74 + gfx->_pad0a[40],std::string("HEXAGONER"),color3,
                   color2,color1,0,2);
        gfx->print(gfx->gfield_8c,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->_pad0a[40],
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        gfx->print(gfx->gfield_90,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->_pad0a[40],
                   std::string("HARDESTEST"),0xff,0xff,0xff,0);
        if (gc->arcademode == (char)0x0) {
          gfx->print(gfx->gfield_8c,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
          gfx->print(gfx->gfield_90,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],gc->getbestmenu(iVar7, *(helpclass *)(param_2)),0xff,0xff,0xff,0);
        }
        else {
          gfx->print(gfx->gfield_8c,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // PORT-simplified (hypermode-only): plain best time (see 0x5638 note).
          gfx->print(gfx->gfield_90,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],gc->getbest(*(helpclass *)(param_2)),0xff,0xff,0xff,0);
        }
        color1 = gfx->light_b[7];
        color2 = gfx->light_g[7];
        color3 = gfx->light_r[7];
        gfx->rprint(gfx->design_w - gfx->_pad0a[40],
                   gfx->gfield_74 - gfx->_pad0a[40],std::string("HYPER MODE"),color3,
                   color2,color1);
      }
      else {
        if ((iVar3 != 1) || (gc->compl_a[2] != 1)) {
LAB_00439a18:
          color1 = gfx->light_r[7];
          color2 = gfx->light_b[7];
          color3 = gfx->light_g[7];
          iVar3 = 0;
          gfx->bigprint(0,gfx->gfield_74 + gfx->_pad0a[40], std::string("LOCKED"),color1,color3,color2,1,2);
          iVar3 = gc->_pg1[0];
          if (iVar3 == 3) {
            iVar3 = 0;
            gfx->print(0,
                       gfx->gfield_74 + gfx->gfield_80 +
                       gfx->gfield_84,std::string("COMPLETE HEXAGON TO UNLOCK"),0xff,0xff,0xff,1);
            iVar3 = gc->_pg1[0];
          }
          if (iVar3 == 2) {
            iVar3 = 0;
            gfx->print(0,
                       gfx->gfield_74 + gfx->gfield_80 +
                       gfx->gfield_84,std::string("COMPLETE HEXAGONER TO UNLOCK"),0xff,0xff,0xff,1);
            iVar3 = gc->_pg1[0];
          }
          if (iVar3 == 1) {
            iVar3 = 0;
            gfx->print(0,
                       gfx->gfield_74 + gfx->gfield_80 +
                       gfx->gfield_84,std::string("COMPLETE HEXAGONEST TO UNLOCK"),0xff,0xff,0xff,1);
          }
          iVar3 = gfx->design_w - gfx->_pad0a[40];
          gfx->rprint(iVar3,gfx->gfield_134,(gc->levelnames[0]),0xff,0xff, 0xff);
          gc->field_118 = 1;
          return;
        }
        color1 = gfx->light_b[7];
        color2 = gfx->light_g[7];
        color3 = gfx->light_r[7];
        gfx->bigprint(gfx->gfield_88,
                   gfx->gfield_74 + gfx->_pad0a[40],std::string("HEXAGONEST"),color3,
                   color2,color1,0,2);
        gfx->print(gfx->gfield_8c,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->_pad0a[40],
                   std::string("DIFFICULTY:"),0xa4,0xa4,0xa4,0);
        gfx->print(gfx->gfield_90,
                   gfx->gfield_74 + gfx->gfield_80 + gfx->_pad0a[40],
                   std::string("HARDESTESTEST"),0xff,0xff,0xff,0);
        if (gc->arcademode == (char)0x0) {
          gfx->print(gfx->gfield_8c,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],std::string("BEST TIME:"),0xa4,0xa4,0xa4,0);
          gfx->print(gfx->gfield_90,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],gc->getbestmenu(iVar7, *(helpclass *)(param_2)),0xff,0xff,0xff,0);
        }
        else {
          gfx->print(gfx->gfield_8c,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],std::string("TOP SCORE:"),0xa4,0xa4,0xa4,0);
          // disasm 0x440e35..0x440eb7: holder name + " (" + top-score time + ")"
          gfx->print(gfx->gfield_90,
                     gfx->gfield_74 + gfx->gfield_80 + gfx->gfield_84
                     + gfx->_pad0a[40],
                     (gc->arcadenames[25]) + " (" +
                     gc->converttotimer(gc->arcadetimes[5][0], *(helpclass *)(param_2)) + ")",
                     0xff,0xff,0xff,0);
        }
        color1 = gfx->light_b[7];
        color2 = gfx->light_g[7];
        color3 = gfx->light_r[7];
        gfx->rprint(gfx->design_w - gfx->_pad0a[40],
                   gfx->gfield_74 - gfx->_pad0a[40],std::string("HYPER MODE"),color3,
                   color2,color1);
      }
    }
    if (gc->field_118 != 0) {
      return;
    }
    // ---- in-game banner: level-name @0x5460 centered + username @0x5458 right
    //      (disasm 0x43af6b..0x43b0xx; paused/black variant 0x440f6d) ----
    iVar3 = gfx->len((gc->levelnames[1]),1);
    gc->field_114 = iVar3 / 2 + 0x28;
    if ((gc->_pg1[0] == 1) && (gc->compl_a[2] == 1)) {
      gfx->print(0,gfx->gfield_78 + 0x14,(gc->levelnames[1]),0,0,0,1);
      gfx->rprint(gfx->design_w + -10,gfx->gfield_134,(gc->levelnames[0]),0 ,0,0);
      if (gc->arcademode != (char)0x0) {
        return;
      }
      gfx->print(gfx->gfield_130,
                 gfx->gfield_134 - gc->field_5544,(gc->levelnames[11]),0,0,0,0);
      return;
    }
    gfx->print(0,gfx->gfield_78 + 0x14,(gc->levelnames[1]),0xff,0xff,0xff,1);
    iVar3 = gfx->design_w + -10;
    gfx->rprint(iVar3,gfx->gfield_134,(gc->levelnames[0]),0xff,0xff,0xff);
  }
  else if (gc->curstage == -1) {
    iVar3 = gc->field_53f8;
    if (iVar3 == 0) {
      iVar3 = 5;
      // disasm 0x43b438: the username lives @0x98b0 (not the hint string @0x5458)
      gfx->print(5,2,(std::string("USERNAME: ") + (gc->sc.username)),0xff,0xff,0xff,0);
      iVar3 = 0;
      gfx->bigprint(0,gfx->gfield_108,std::string("SUPER "),0xff,0xff,0xff,1,5);
      iVar3 = -10;
      gfx->bigprint(0xfffffff6,gfx->gfield_10c,std::string("   HEXAGON"),0xff,0xff, 0xff,1,3);
      if (gc->arcademode != (char)0x0) {
        iVar3 = 600;
        gfx->rprint(600,gfx->gfield_10c + 0x3c,std::string("ARCADE MODE"),0xff,0xff,0xff);
      }
      if (gc->field_c1b4 == 1) {
        iVar3 = gfx->len((gc->levelnames[1]),1);
        gc->field_114 = iVar3 / 2 + 0x14;
        iVar7 = 0xe1 - help->glow;
        iVar3 = 0;
        gfx->print(0,gfx->gfield_110,(gc->levelnames[1]),iVar7,iVar7,iVar7,1 );
      }
      else if (gc->field_c1b4 == 0) {
        iVar3 = gc->field_c1b8;
        if (iVar3 == 0) {
          iVar7 = 0xe1 - help->glow;
          iVar3 = 0;
          gfx->print(0,gfx->gfield_110 + 0x23,std::string("START GAME"),iVar7,iVar7,iVar7 ,1);
        }
        else {
          if (iVar3 == 1) {
            iVar3 = 0xe1 - help->glow;
            gfx->print(0,gfx->gfield_110 + 0x23,std::string("OPTIONS"),iVar3,iVar3, iVar3,1);
          }
          else {
            if (iVar3 == 2) {
              iVar3 = 0xe1 - help->glow;
              gfx->print(0,gfx->gfield_110 + 0x23,std::string("CREDITS"),iVar3,iVar3, iVar3,1);
            }
          }
        }
        iVar3 = gfx->len(std::string("PRESS SPACE TO SELECT"),1);
        gc->field_114 = iVar3 / 2 + 0x14;
        iVar3 = 0;
        gfx->print(0, (gfx->design_h - gfx->gfield_6c) +
                   gc->_pg1[1] * 0xf,std::string("PRESS SPACE TO SELECT"),0xff,0xff,0xff,1);
      }
      iVar3 = gfx->design_w + -10;
      gfx->rprint(iVar3,gfx->gfield_134,(gc->levelnames[7]),0xff,0xff,0xff);
    }
    else if (iVar3 == 1) {
      if (gc->field_c1b4 == 1) {
        iVar3 = 5;
        gfx->print(5,gfx->gfield_134,(gc->levelnames[10]),0xff,0xff,0xff,0);
      }
      iVar3 = 0;
      gfx->bigprint(0,gfx->design_h - gfx->gfield_7c,std::string("CREDITS"),0xff, 0xff,0xff,1,2);
      iVar3 = gfx->design_w + -10;
      gfx->rprint(iVar3,gfx->gfield_134,(gc->levelnames[0]),0xff,0xff,0xff);
      iVar3 = 0;
      gfx->print(0,gfx->design_h - gfx->gfield_6c,std::string("THANK YOU FOR PLAYING"),0xff, 0xff,0xff,1);
      if ((gc->_p_54f8[0] != 0) && (iVar3 = gc->graphicsmode, iVar3 != 6)) {
        if (iVar3 == 3) {
          if (gc->_pg1[0] == 0) {
            gfx->rprint(gfx->gfield_148,
                       gfx->gfield_154 + gfx->gfield_160,std::string("GAME BY"),0xc4
                       ,0xc4,0xc4);
            gfx->bigprint(gfx->gfield_14c,gfx->gfield_154, std::string("TERRY CAVANAGH"),0xff,0xff,0xff,0,2);
            gfx->print(gfx->gfield_150,
                       gfx->gfield_154 + gfx->gfield_164,std::string("WWW.DISTRACTIONWARE.COM"),0x80
                       ,0x80,0x80,0);
            gfx->rprint(gfx->gfield_148,
                       gfx->gfield_158 + gfx->gfield_160,std::string("MUSIC BY"),0xc4
                       ,0xc4,0xc4);
            gfx->bigprint(gfx->gfield_14c,gfx->gfield_158, std::string("CHIPZEL"),0xff,0xff,0xff,0,2);
            gfx->print(gfx->gfield_150,
                       gfx->gfield_158 + gfx->gfield_164,std::string("CHIPZELMUSIC.BANDCAMP.COM"),0x80
                       ,0x80,0x80,0);
            gfx->rprint(gfx->gfield_148,
                       gfx->gfield_15c + gfx->gfield_160,std::string("VOICE BY"),0xc4
                       ,0xc4,0xc4);
            gfx->bigprint(gfx->gfield_14c,gfx->gfield_15c, std::string("JENN FRANK"),0xff,0xff,0xff,0,2);
            gfx->print(gfx->gfield_150,
                       gfx->gfield_15c + gfx->gfield_164,std::string("WWW.INFINITELIVES.NET"),0x80
                       ,0x80,0x80,0);
            gfx->print(0, (gfx->design_h - gfx->gfield_7c) + gfx->gfield_b4 ,std::string("PAGE 1/2"),0xa4,0xa4,0xa4,1);
          }
          else {
            if (gc->_pg1[0] != 1) {
              return;
            }
            gfx->print(0,gfx->gfield_170,std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            idx = 0;
            do {
              iVar3 = gfx->center_x - gfx->gfield_168;
              gfx->rprint(iVar3,
                         gfx->gfield_174 * (int)idx + gfx->gfield_16c,
                         (gc->credits[idx]),0xff,0xff,0xff);
              iVar3 = gfx->center_x + gfx->gfield_168;
              gfx->print(iVar3,
                         gfx->gfield_174 * (int)idx + gfx->gfield_16c,
                         (gc->credits[11 + idx]),0xff,0xff,0xff,0);
              idx = idx + 1;
            } while (idx != 0xb);
            gfx->print(0, (gfx->design_h - gfx->gfield_7c) + gfx->gfield_b4 ,std::string("PAGE 2/2"),0xa4,0xa4,0xa4,1);
          }
        }
        else if (iVar3 == 1) {
          iVar3 = gc->_pg1[0];
          if (iVar3 == 0) {
            gfx->rprint(gfx->gfield_148,
                       gfx->gfield_154 + gfx->gfield_160,std::string("GAME BY"),0xc4
                       ,0xc4,0xc4);
            gfx->bigprint(gfx->gfield_14c,gfx->gfield_154, std::string("TERRY CAVANAGH"),0xff,0xff,0xff,0,2);
            gfx->print(gfx->gfield_150,
                       gfx->gfield_154 + gfx->gfield_164,std::string("WWW.DISTRACTIONWARE.COM"),0x80
                       ,0x80,0x80,0);
            gfx->rprint(gfx->gfield_148,
                       gfx->gfield_158 + gfx->gfield_160,std::string("MUSIC BY"),0xc4
                       ,0xc4,0xc4);
            gfx->bigprint(gfx->gfield_14c,gfx->gfield_158, std::string("CHIPZEL"),0xff,0xff,0xff,0,2);
            gfx->print(gfx->gfield_150,
                       gfx->gfield_158 + gfx->gfield_164,std::string("CHIPZELMUSIC.BANDCAMP.COM"),0x80
                       ,0x80,0x80,0);
            gfx->rprint(gfx->gfield_148,
                       gfx->gfield_15c + gfx->gfield_160,std::string("VOICE BY"),0xc4
                       ,0xc4,0xc4);
            gfx->bigprint(gfx->gfield_14c,gfx->gfield_15c, std::string("JENN FRANK"),0xff,0xff,0xff,0,2);
            gfx->print(gfx->gfield_150,
                       gfx->gfield_15c + gfx->gfield_164,std::string("WWW.INFINITELIVES.NET"),0x80
                       ,0x80,0x80,0);
            gfx->print(0, (gfx->design_h - gfx->gfield_7c) + gfx->gfield_b4 ,std::string("PAGE 1/3"),0xa4,0xa4,0xa4,1);
          }
          else if (iVar3 == 1) {
            gfx->print(0,gfx->gfield_170,std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            idx = 0;
            do {
              gfx->rprint((gfx->center_x - gfx->gfield_168) + -0x1e,
                         gfx->gfield_174 * (int)idx + gfx->gfield_16c,
                         (gc->credits[idx]),0xff,0xff,0xff);
              gfx->print(gfx->center_x + gfx->gfield_168 + -0x1e,
                         gfx->gfield_174 * (int)idx + gfx->gfield_16c,
                         (gc->credits[6 + idx]),0xff,0xff,0xff,0);
              idx = idx + 1;
            } while (idx != 6);
            gfx->print(0, (gfx->design_h - gfx->gfield_7c) + gfx->gfield_b4 ,std::string("PAGE 2/3"),0xa4,0xa4,0xa4,1);
          }
          else {
            if (iVar3 != 2) {
              return;
            }
            gfx->print(0,gfx->gfield_170,std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            idx = 0;
            do {
              gfx->rprint((gfx->center_x - gfx->gfield_168) + -0x1e, (int)idx * gfx->gfield_174 +
                         gfx->gfield_174 / 2 + gfx->gfield_16c,
                         (gc->credits[12 + idx]),0xff,0xff,0xff);
              gfx->print(gfx->center_x + gfx->gfield_168 + -0x1e, (int)idx * gfx->gfield_174 +
                         gfx->gfield_174 / 2 + gfx->gfield_16c,
                         (gc->credits[17 + idx]),0xff,0xff,0xff,0);
              idx = idx + 1;
            } while (idx != 5);
            gfx->print(0, (gfx->design_h - gfx->gfield_7c) + gfx->gfield_b4 ,std::string("PAGE 3/3"),0xa4,0xa4,0xa4,1);
          }
        }
        else {
          if (iVar3 != 5) {
            return;
          }
          iVar3 = gc->_pg1[0];
          if (iVar3 == 0) {
            gfx->rprint(gfx->gfield_148,
                       gfx->gfield_154 + gfx->gfield_160,std::string("GAME BY"),0xc4
                       ,0xc4,0xc4);
            gfx->bigprint(gfx->gfield_14c,gfx->gfield_154, std::string("TERRY CAVANAGH"),0xff,0xff,0xff,0,2);
            gfx->print(gfx->gfield_150,
                       gfx->gfield_154 + gfx->gfield_164,std::string("WWW.DISTRACTIONWARE.COM"),0x80
                       ,0x80,0x80,0);
            gfx->rprint(gfx->gfield_148,
                       gfx->gfield_158 + gfx->gfield_160,std::string("MUSIC BY"),0xc4
                       ,0xc4,0xc4);
            gfx->bigprint(gfx->gfield_14c,gfx->gfield_158, std::string("CHIPZEL"),0xff,0xff,0xff,0,2);
            gfx->print(gfx->gfield_150,
                       gfx->gfield_158 + gfx->gfield_164,std::string("CHIPZELMUSIC.BANDCAMP.COM"),0x80
                       ,0x80,0x80,0);
            gfx->rprint(gfx->gfield_148,
                       gfx->gfield_15c + gfx->gfield_160,std::string("VOICE BY"),0xc4
                       ,0xc4,0xc4);
            gfx->bigprint(gfx->gfield_14c,gfx->gfield_15c, std::string("JENN FRANK"),0xff,0xff,0xff,0,2);
            gfx->print(gfx->gfield_150,
                       gfx->gfield_15c + gfx->gfield_164,std::string("WWW.INFINITELIVES.NET"),0x80
                       ,0x80,0x80,0);
            gfx->print(0, (gfx->design_h - gfx->gfield_7c) + gfx->gfield_b4 ,std::string("PAGE 1/3"),0xa4,0xa4,0xa4,1);
          }
          else if (iVar3 == 1) {
            gfx->print(0,gfx->gfield_170,std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            idx = 0;
            do {
              gfx->rprint((gfx->center_x - gfx->gfield_168) + -0x1e,
                         gfx->gfield_174 * (int)idx + gfx->gfield_16c,
                         (gc->credits[idx]),0xff,0xff,0xff);
              gfx->print(gfx->center_x + gfx->gfield_168 + -0x1e,
                         gfx->gfield_174 * (int)idx + gfx->gfield_16c,
                         (gc->credits[6 + idx]),0xff,0xff,0xff,0);
              idx = idx + 1;
            } while (idx != 6);
            gfx->print(0, (gfx->design_h - gfx->gfield_7c) + gfx->gfield_b4 ,std::string("PAGE 2/3"),0xa4,0xa4,0xa4,1);
          }
          else {
            if (iVar3 != 2) {
              return;
            }
            gfx->print(0,gfx->gfield_170,std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4, 1);
            idx = 0;
            do {
              gfx->rprint((gfx->center_x - gfx->gfield_168) + -0x1e, (int)idx * gfx->gfield_174 +
                         gfx->gfield_174 / 2 + gfx->gfield_16c,
                         (gc->credits[12 + idx]),0xff,0xff,0xff);
              gfx->print(gfx->center_x + gfx->gfield_168 + -0x1e, (int)idx * gfx->gfield_174 +
                         gfx->gfield_174 / 2 + gfx->gfield_16c,
                         (gc->credits[17 + idx]),0xff,0xff,0xff,0);
              idx = idx + 1;
            } while (idx != 5);
            gfx->print(0, (gfx->design_h - gfx->gfield_7c) + gfx->gfield_b4 ,std::string("PAGE 3/3"),0xa4,0xa4,0xa4,1);
          }
        }
        return;
      }
      iVar3 = gc->_pg1[0];
      if (iVar3 != 0) {
        if (iVar3 == 1) {
          gfx->print(0,gfx->gfield_170,std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4,1) ;
          idx = 0;
          do {
            iVar3 = (gfx->center_x - gfx->gfield_168) + -0x1e;
            gfx->rprint(iVar3,
                       gfx->gfield_174 * (int)idx + gfx->gfield_16c,
                       (gc->credits[idx]),0xff,0xff,0xff);
            iVar3 = gfx->center_x + gfx->gfield_168 + -0x1e;
            gfx->print(iVar3,
                       gfx->gfield_174 * (int)idx + gfx->gfield_16c,
                       (gc->credits[6 + idx]),0xff,0xff,0xff,0);
            idx = idx + 1;
          } while (idx != 6);
          gfx->print(0, (gfx->design_h - gfx->gfield_7c) + gfx->gfield_b4, std::string("PAGE 2/3"),0xa4,0xa4,0xa4,1);
        }
        else {
          if (iVar3 != 2) {
            return;
          }
          gfx->print(0,gfx->gfield_170,std::string("TESTING AND FEEDBACK BY"),0xc4,0xc4,0xc4,1) ;
          idx = 0x60;
          iVar3 = 0;
          do {
            iVar7 = (gfx->center_x - gfx->gfield_168) + -0x1e;
            gfx->rprint(iVar7,
                       gfx->gfield_174 * iVar3 +
                       gfx->gfield_174 / 2 + gfx->gfield_16c,(gc->credits[idx / 8]),
                       0xff,0xff,0xff);
            iVar7 = gfx->center_x + gfx->gfield_168 + -0x1e;
            gfx->print(iVar7,
                       gfx->gfield_174 * iVar3 +
                       gfx->gfield_174 / 2 + gfx->gfield_16c,(gc->credits[(0x28 + idx) / 8]),
                       0xff,0xff,0xff,0);
            iVar3 = iVar3 + 1;
            idx = idx + 8;
          } while (iVar3 != 5);
          gfx->print(0, (gfx->design_h - gfx->gfield_7c) + gfx->gfield_b4, std::string("PAGE 3/3"),0xa4,0xa4,0xa4,1);
        }
        return;
      }
      if (gc->field_550c == (char)0x0) {
        iVar7 = 0;
        iVar3 = 0;
      }
      else {
        iVar3 = gfx->_pad0a[50];
        iVar7 = iVar3 * 3;
      }
      iVar9 = gfx->gfield_148;
      gfx->rprint(iVar9,gfx->_pad0a[70] + iVar7 + gfx->gfield_160, std::string("GAME BY"),0xc4,0xc4,0xc4);
      iVar9 = gfx->gfield_14c;
      gfx->bigprint(iVar9,gfx->_pad0a[70] + iVar7,std::string("TERRY CAVANAGH"),0xff,0xff,0xff,0 ,2);
      iVar9 = gfx->gfield_150;
      gfx->print(iVar9,gfx->_pad0a[70] + iVar7 + gfx->gfield_164, std::string("WWW.DISTRACTIONWARE.COM"),0x80,0x80,0x80,0);
      iVar7 = iVar3 * 4;
      iVar9 = gfx->gfield_148;
      gfx->rprint(iVar9,gfx->_pad0a[140] + iVar7 + gfx->gfield_160, std::string("MUSIC BY"),0xc4,0xc4,0xc4);
      iVar9 = gfx->gfield_14c;
      gfx->bigprint(iVar9,gfx->_pad0a[140] + iVar7,std::string("CHIPZEL"),0xff,0xff,0xff,0 ,2);
      iVar9 = gfx->gfield_150;
      gfx->print(iVar9,gfx->_pad0a[140] + iVar7 + gfx->gfield_164, std::string("CHIPZELMUSIC.BANDCAMP.COM"),0x80,0x80,0x80,0);
      iVar9 = iVar3 * 5;
      iVar7 = gfx->gfield_148;
      gfx->rprint(iVar7,gfx->_pad0a[210] + iVar9 + gfx->gfield_160, std::string("VOICE BY"),0xc4,0xc4,0xc4);
      iVar7 = gfx->gfield_14c;
      gfx->bigprint(iVar7,gfx->_pad0a[210] + iVar9,std::string("JENN FRANK"),0xff,0xff,0xff,0 ,2);
      iVar7 = gfx->gfield_150;
      gfx->print(iVar7,gfx->_pad0a[210] + iVar9 + gfx->gfield_164, std::string("WWW.INFINITELIVES.NET"),0x80,0x80,0x80,0);
      iVar7 = gfx->gfield_148;
      iVar3 = iVar3 * 6;
      gfx->rprint(iVar7,gfx->_pad0a[280] + iVar3 + gfx->gfield_160, std::string("PORT BY"),0xc4,0xc4,0xc4);
      iVar7 = gfx->gfield_14c;
      gfx->bigprint(iVar7,gfx->_pad0a[280] + iVar3,std::string("ETHAN LEE"),0xff,0xff,0xff,0 ,2);
      iVar7 = gfx->gfield_150;
      gfx->print(iVar7,gfx->_pad0a[280] + iVar3 + gfx->gfield_164, std::string("FLIBITIJIBIBO.COM"),0x80,0x80,0x80,0);
      iVar3 = 0;
      gfx->print(0, (gfx->design_h - gfx->gfield_7c) + gfx->gfield_b4, std::string("PAGE 1/3"),0xa4,0xa4,0xa4,1);
    }
    else if (iVar3 == 2) {
      iVar3 = gfx->design_w + -10;
      gfx->rprint(iVar3,gfx->gfield_134,(gc->levelnames[8]),0xff,0xff,0xff);
      uVar16 = *(unsigned int *)(&help->glow);
      if ((int)uVar16 < 0) {
        uVar16 = uVar16 + 0xf;
      }
      if ((uVar16 & 0x10) == 0) {
        gc->field_114 = 0xff;
        blinklevel = 0xff;
      }
      else {
        gc->field_114 = 200;
        blinklevel = 200;
      }
      iVar3 = 0;
      gfx->bigprint(0,gfx->gfield_d0 - gfx->gfield_d8,std::string("WARNING"), blinklevel,blinklevel,0,1,3);
      color1 = gc->field_114;
      iVar3 = 0;
      gfx->print(0,gfx->gfield_d0 + gfx->gfield_d8,std::string("THIS WILL DELETE YOUR PROGRESS"), color1,color1,0,1);
      color1 = gc->field_114;
      iVar3 = 0;
      gfx->print(0,
                 gfx->gfield_d0 + gfx->gfield_d8 + gfx->gfield_b4,
                 std::string("ARE YOU SURE?"),color1,color1,0,1);
      iVar3 = gfx->len((gc->levelnames[9]),1);
      gc->field_114 = iVar3 / 2 + 0x14;
      iVar3 = 0;
      gfx->print(0,gfx->gfield_dc,(gc->levelnames[9]),0xff,0xff,0xff,1);
    }
    else if (iVar3 == 3) {
      if (gc->flag_9a90 != (char)0x0) {
        iVar3 = 5;
        gfx->print(5,gfx->gfield_134,std::string("FAVOURITE"),0xff,0xff,0xff,0);
      }
      iVar3 = gfx->design_w + -10;
      gfx->rprint(iVar3,gfx->gfield_134,(gc->levelnames[8]),0xff,0xff,0xff);
      if (gc->compl_a[0] == 0) {
        iVar3 = gfx->center_x + 0x1e;
        gfx->print(iVar3,
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 / 2,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = gfx->center_x + -0x1e;
        gfx->rprint(iVar3,
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 / 2,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = gfx->center_x + 0x1e;
        gfx->print(iVar3,
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 / 2,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = gfx->center_x + -0x1e;
        gfx->rprint(iVar3,
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 / 2,std::string("POINT"),0xff,0xff,0xff);
      }
      if (gc->compl_a[1] == 0) {
        iVar3 = gfx->center_x + 0x1e;
        gfx->print(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c + gfx->gfield_174
                   ,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = gfx->center_x + -0x1e;
        gfx->rprint(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c + gfx->gfield_174
                   ,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = gfx->center_x + 0x1e;
        gfx->print(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c + gfx->gfield_174
                   ,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = gfx->center_x + -0x1e;
        gfx->rprint(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c + gfx->gfield_174
                   ,std::string("LINE"),0xff,0xff,0xff);
      }
      if (gc->compl_a[2] == 0) {
        iVar3 = gfx->center_x + 0x1e;
        gfx->print(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 2,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = gfx->center_x + -0x1e;
        gfx->rprint(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 2,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = gfx->center_x + 0x1e;
        gfx->print(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 2,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = gfx->center_x + -0x1e;
        gfx->rprint(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 2,std::string("TRIANGLE"),0xff,0xff,0xff);
      }
      if (gc->compl_b[0] == 0) {
        iVar3 = gfx->center_x + 0x1e;
        gfx->print(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 3,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = gfx->center_x + -0x1e;
        gfx->rprint(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 3,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = gfx->center_x + 0x1e;
        gfx->print(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 3,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = gfx->center_x + -0x1e;
        gfx->rprint(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 3,std::string("SQUARE"),0xff,0xff,0xff);
      }
      if (gc->compl_b[1] == 0) {
        iVar3 = gfx->center_x + 0x1e;
        gfx->print(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 4,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = gfx->center_x + -0x1e;
        gfx->rprint(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 4,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = gfx->center_x + 0x1e;
        gfx->print(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 4,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = gfx->center_x + -0x1e;
        gfx->rprint(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 4,std::string("PENTAGON"),0xff,0xff,0xff);
      }
      if (gc->compl_b[2] == 0) {
        iVar3 = gfx->center_x + 0x1e;
        gfx->print(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 5,std::string("LOCKED..."),0x80,0x80,0x80,0);
        iVar3 = gfx->center_x + -0x1e;
        gfx->rprint(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 5,std::string("???"),0x80,0x80,0x80);
      }
      else {
        iVar3 = gfx->center_x + 0x1e;
        gfx->print(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 5,std::string("UNLOCKED!"),0xc4,0xc4,0xc4,0);
        iVar3 = gfx->center_x + -0x1e;
        gfx->rprint(iVar3,
                   gfx->gfield_174 / 2 +
                   gfx->_pad0a[80] + gfx->gfield_16c +
                   gfx->gfield_174 * 5,std::string("HEXAGON"),0xff,0xff,0xff);
      }
      iVar3 = 0;
      gfx->bigprint(0,gfx->_pad0a[80] + gfx->_pad0a[70],std::string("ACHIEVEMENTS"), 0xff,0xff,0xff,1,2);
    }
    else {
      if (iVar3 == 4) {
        iVar3 = gfx->design_w + -10;
        gfx->rprint(iVar3,gfx->gfield_134,(gc->levelnames[0]),0xff,0xff,0xff) ;
        iVar3 = 0;
        gfx->bigprint(0,0x5a,std::string("OPTIONS"),0xff,0xff,0xff,1,3);
        if (gc->fullscreen == (char)0x0) {
          iVar3 = 0;
          gfx->print(0,0xb4,std::string("CHANGE TO FULLSCREEN"),0xff,0xff,0xff,1);
        }
        else {
          iVar3 = 0;
          gfx->print(0,0xb4,std::string("CHANGE TO WINDOW"),0xff,0xff,0xff,1);
        }
        if (gc->soundenabled == 1) {
          gfx->print(0,0xdc,std::string("DISABLE SOUND"),0xff,0xff,0xff,1);
        }
        else {
          iVar3 = 0;
          gfx->print(0,0xdc,std::string("ENABLE SOUND"),0xff,0xff,0xff,1);
        }
        if (gc->field_c1a4 == 1) {
          gfx->print(0,0x104,std::string("DISABLE VSYNC"),0xff,0xff,0xff,1);
        }
        else {
          iVar3 = 0;
          gfx->print(0,0x104,std::string("ENABLE VSYNC"),0xff,0xff,0xff,1);
        }
        if (gc->arcademode == (char)0x0) {
          iVar3 = 0;
          gfx->print(0,300,std::string("ENABLE ARCADE MODE"),0xff,0xff,0xff,1);
        }
        else {
          iVar3 = 0;
          gfx->print(0,300,std::string("DISABLE ARCADE MODE"),0xff,0xff,0xff,1);
        }
        iVar3 = 0;
        gfx->print(0,0x154,std::string("DELETE RECORDS"),0xff,0xff,0xff,1);
        iVar3 = 0;
        gfx->print(0,0x17c,std::string("CHANGE USERNAME"),0xff,0xff,0xff,1);
        if (gc->field_c1b8 != 3) {
          return;
        }
        iVar3 = help->glow;
        iVar3 = iVar3 + 0x80;
        gfx->print(0,0x1b8,std::string("FOR ARCADES, TOURNAMENTS, PARTIES AND EVENTS!"),iVar3,iVar3,iVar3,1);
        return;
      }
      if (iVar3 == 5) {
        iVar3 = gfx->design_w + -10;
        gfx->rprint(iVar3,gfx->gfield_134,(gc->levelnames[0]),0xff,0xff,0xff) ;
        iVar7 = 0;
        if (gc->field_550c != (char)0x0) {
          iVar7 = gfx->_pad0a[180];
        }
        iVar3 = 0;
        gfx->bigprint(0,gfx->_pad0a[70] + iVar7,std::string("LEADERBOARDS"),0xff,0xff,0xff,1,2 );
        // disasm 0x43f3bb..0x43f43b: stagename((6 - menu@0x53fc) % 6) + " GLOBAL HIGHSCORES"
        gfx->print(0,gfx->_pad0a[115] + iVar7,
                   gc->stagename((6 - gc->_pg1[0]) % 6) + " GLOBAL HIGHSCORES",
                   0xff,0xff,0xff,1);
        iVar3 = gfx->_pad0a[1580];
        gfx->rprint(iVar3,gfx->_pad0a[270] + iVar7,std::string("FETCHING DATA FROM SCOREOID"),0xff,0xff,0xff );
        iVar3 = gfx->_pad0a[1580] - help->glow / 10;
        gfx->rprint(iVar3,iVar7 + gfx->_pad0a[295],std::string("PLEASE WAIT"),0xc0,0xc0,0xc0 );
      }
      else {
        if (iVar3 == 6) {
          iVar3 = gfx->design_w + -10;
          gfx->rprint(iVar3,gfx->gfield_134,(gc->levelnames[0]),0xff,0xff, 0xff);
          iVar3 = 0;
          if (gc->field_550c != (char)0x0) {
            iVar3 = gfx->_pad0a[180];
          }
          iVar7 = 0;
          gfx->bigprint(0,iVar3 + gfx->_pad0a[70],std::string("LEADERBOARDS"),0xff,0xff,0xff,1 ,2);
          // disasm 0x43f77f..: stagename((6 - menu@0x53fc) % 6) + " TOP 500 - VERSUS FRIENDS"
          gfx->print(0,iVar3 + gfx->_pad0a[115],
                     gc->stagename((6 - gc->_pg1[0]) % 6) + " TOP 500 - VERSUS FRIENDS",
                     0xff,0xff,0xff,1 );
          iVar7 = 0;
          gfx->print(0,iVar3 + gfx->_pad0a[460],std::string("PRESS UP AND DOWN TO SCROLL"),0xff,0xff,0xff,1 );
          iVar7 = 0;
          gfx->print(0,iVar3 + gfx->_pad0a[485],std::string("PRESS LEFT AND RIGHT TO CHANGE PAGE"),0xff,0xff,0xff,1 );
          iVar7 = gc->sc.reqcount;
          if (iVar7 == 0) {
            if (gc->sc.numplayers == 0) {
              iVar7 = help->glow + 0x80;
              gfx->print(0,iVar3 + gfx->_pad0a[270],std::string("ERROR: SCORES UNAVAILABLE"),iVar7,iVar7, iVar7,1);
            }
            else {
              iVar7 = help->glow + 0x80;
              gfx->print(0,iVar3 + gfx->_pad0a[260],std::string("ADD FRIENDS ON STEAM TO"),iVar7,iVar7, iVar7,1);
              iVar7 = help->glow + 0x80;
              gfx->print(0,iVar3 + gfx->_pad0a[285],std::string("FILL THIS LEADERBOARD"),iVar7,iVar7, iVar7,1);
            }
            iVar7 = gc->sc.reqcount;
          }
          if (iVar7 == 1) {
            iVar7 = help->glow;
            iVar7 = iVar7 + 0x80;
            gfx->print(0,iVar3 + gfx->_pad0a[260],std::string("ADD FRIENDS ON STEAM TO"),iVar7,iVar7, iVar7,1);
            iVar7 = help->glow + 0x80;
            gfx->print(0,iVar3 + gfx->_pad0a[285],std::string("FILL THIS LEADERBOARD"),iVar7,iVar7, iVar7,1);
          }
          uVar16 = gc->field_c1b8;
          uVar15 = uVar16;
          do {
            if ((uVar15 < 500) && ((int)uVar15 < gc->sc.reqcount)) {
              // row entry (disasm 0x43f978..0x43faa0): rank int @ (row+0x576)*0x10+0x14,
              // name string @ +8, score int @ +0x10
              uVar16 = gc->sc.myrank;
              if (uVar16 == uVar15) {
                iVar9 = help->glow;
                rowy = gc->_pg1[1] * -0x32 + gfx->_pad0a[1200];
                gfx->rprint(rowy, iVar3 + *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(int)((uVar15 - gc->field_c1b8) * 0x19 + 0x78) * 4) + 0x78),ofToString<int>(gc->sc.boardA[(int)uVar16].extra), 0xff - iVar9,0x80,0x80);
                iVar9 = help->glow;
                rowy = gc->_pg1[1] * -0x32 + gfx->_pad0a[1215];
                gfx->print(rowy, iVar3 + *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(int)((uVar16 - gc->field_c1b8) * 0x19 + 0x78) * 4) + 0x78),(gc->sc.boardA[(int)uVar16].name), 0xff - iVar9,0x80,0x80,0);
                iVar9 = help->glow;
                iVar7 = gc->_pg1[1] * 0x32 + gfx->_pad0a[1628];
                gfx->rprint(iVar7, iVar3 + *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(int)((uVar16 - gc->field_c1b8) * 0x19 + 0x78) * 4) + 0x78),gc->converttotimer(gc->sc.boardA[(int)uVar16].score, *(helpclass *)(param_2)), 0xff - iVar9,0x80,0x80);
              }
              else {
                iVar9 = gc->_pg1[1] * -0x32 + gfx->_pad0a[1200];
                gfx->rprint(iVar9, iVar3 + *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(int)((uVar15 - gc->field_c1b8) * 0x19 + 0x78) * 4) + 0x78),ofToString<int>(gc->sc.boardA[(int)uVar15].extra),0xc0, 0xc0,0xc0);
                iVar9 = gc->_pg1[1] * -0x32 + gfx->_pad0a[1215];
                gfx->print(iVar9, iVar3 + *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(int)((uVar15 - gc->field_c1b8) * 0x19 + 0x78) * 4) + 0x78),(gc->sc.boardA[(int)uVar15].name),0xc0, 0xc0,0xc0,0);
                iVar7 = gc->_pg1[1] * 0x32 + gfx->_pad0a[1628];
                gfx->rprint(iVar7, iVar3 + *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(int)((uVar15 - gc->field_c1b8) * 0x19 + 0x78) * 4) + 0x78),gc->converttotimer(gc->sc.boardA[(int)uVar15].score, *(helpclass *)(param_2)),0xc0, 0xc0,0xc0);
              }
              uVar16 = gc->field_c1b8;
            }
            uVar15 = uVar15 + 1;
          } while ((int)uVar15 <= (int)(uVar16 + 0xb));
          return;
        }
        if (iVar3 == 7) {
          iVar3 = gfx->design_w + -10;
          gfx->rprint(iVar3,gfx->gfield_134,(gc->levelnames[0]),0xff,0xff, 0xff);
          iVar3 = 0;
          if (gc->field_550c != (char)0x0) {
            iVar3 = gfx->_pad0a[180];
          }
          iVar7 = 0;
          gfx->bigprint(0,iVar3 + gfx->_pad0a[70],std::string("LEADERBOARDS"),0xff,0xff,0xff,1 ,2);
          // disasm 0x4400cc..0x440116: stagename((6 - menu@0x53fc) % 6) + " GLOBAL HIGHSCORES"
          gfx->print(0,iVar3 + gfx->_pad0a[115],
                     gc->stagename((6 - gc->_pg1[0]) % 6) + " GLOBAL HIGHSCORES",
                     0xff,0xff,0xff,1 );
          iVar7 = 0;
          gfx->print(0,iVar3 + gfx->_pad0a[460],std::string("PRESS UP AND DOWN TO SCROLL"),0xff,0xff,0xff,1 );
          if (gc->sc.numplayers == 0) {
            iVar7 = help->glow + 0x80;
            gfx->print(0,iVar3 + gfx->_pad0a[270],std::string("ERROR: SCORES UNAVAILABLE"),iVar7,iVar7, iVar7,1);
          }
          uVar16 = gc->field_c1b8;
          if ((int)uVar16 < 0) {
            gc->field_c1b8 = 0;
            uVar16 = 0;
          }
          do {
            if ((uVar16 < 500) && ((int)uVar16 < gc->sc.numplayers)) {
              // row entry (base 0x76a, same layout as menu 6): rank @ +0x14,
              // name @ +8, score @ +0x10
              uVar15 = gc->sc.field_3e94;
              if (uVar15 == uVar16) {
                iVar9 = help->glow;
                rowy = gc->_pg1[1] * -0x32 + gfx->_pad0a[1200];
                gfx->rprint(rowy, iVar3 + *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(int)((uVar16 - gc->field_c1b8) * 0x19 + 0x78) * 4) + 0x78),ofToString<int>(gc->sc.boardB[(int)uVar15].extra), 0xff - iVar9,0x80,0x80);
                iVar9 = help->glow;
                rowy = gc->_pg1[1] * -0x32 + gfx->_pad0a[1215];
                gfx->print(rowy, iVar3 + *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(int)((uVar15 - gc->field_c1b8) * 0x19 + 0x78) * 4) + 0x78),(gc->sc.boardB[(int)uVar15].name), 0xff - iVar9,0x80,0x80,0);
                iVar9 = help->glow;
                iVar7 = gc->_pg1[1] * 0x32 + gfx->_pad0a[1628];
                gfx->rprint(iVar7, iVar3 + *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(int)((uVar15 - gc->field_c1b8) * 0x19 + 0x78) * 4) + 0x78),gc->converttotimer(gc->sc.boardB[(int)uVar15].score, *(helpclass *)(param_2)), 0xff - iVar9,0x80,0x80);
              }
              else {
                iVar9 = gc->_pg1[1] * -0x32 + gfx->_pad0a[1200];
                gfx->rprint(iVar9, iVar3 + *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(int)((uVar16 - gc->field_c1b8) * 0x19 + 0x78) * 4) + 0x78),ofToString<int>(gc->sc.boardB[(int)uVar16].extra),0xc0, 0xc0,0xc0);
                iVar9 = gc->_pg1[1] * -0x32 + gfx->_pad0a[1215];
                gfx->print(iVar9, iVar3 + *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(int)((uVar16 - gc->field_c1b8) * 0x19 + 0x78) * 4) + 0x78),(gc->sc.boardB[(int)uVar16].name),0xc0, 0xc0,0xc0,0);
                iVar7 = gc->_pg1[1] * 0x32 + gfx->_pad0a[1628];
                gfx->rprint(iVar7, iVar3 + *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(int)((uVar16 - gc->field_c1b8) * 0x19 + 0x78) * 4) + 0x78),gc->converttotimer(gc->sc.boardB[(int)uVar16].score, *(helpclass *)(param_2)),0xc0, 0xc0,0xc0);
              }
            }
            uVar16 = uVar16 + 1;
          } while ((int)uVar16 <= gc->field_c1b8 + 0xb);
          return;
        }
        if (iVar3 == 8) {
          iVar3 = gfx->design_w + -10;
          gfx->rprint(iVar3,gfx->gfield_134,(gc->levelnames[0]),0xff,0xff, 0xff);
          iVar3 = 0;
          gfx->bigprint(0,0x2d,std::string("JOYPAD SETTINGS"),0xff,0xff,0xff,1,2);
          // PORT (SCOPE-CUT joypad config, faithfully reconstructed): the original
          // built each label into a reused stack temp then printed it; Ghidra
          // rendered every temp as std::string("JOYPAD SETTINGS"). Restored to the
          // real labels and gc->getcontrolname(code) results (getcontrolname is
          // const — no game-state side effects).
          if (gc->usejoypad == (char)0x0) {
            gfx->print(0,0x6e,std::string("ENABLE JOYPAD"),0xff,0xff,0xff,1);
          }
          else {
            gfx->print(0,0x6e,std::string("DISABLE JOYPAD"),0xff,0xff,0xff,1);
            if (gc->profile != 0) {
              gfx->print(0,0x96,std::string("SWITCH TO XBOX MODE"),0xff,0xff,0xff,1);
              if (gc->field_99 != (char)0x0) {
                iVar3 = help->glow + 0x80;
                gfx->rprint(0x224,gc->field_c1b8 * 0x28 + 0x6e,std::string("???"), iVar3,iVar3,iVar3);
              }
              gfx->print(0xdc,0xbe,std::string("LEFT: "),0xff,0xff,0xff,0);
              if ((gc->field_99 == (char)0x0) || (gc->field_c1b8 != 2)) {
                gfx->rprint(0x224,0xbe,gc->getcontrolname(gc->controlnames[2]),0xc4,0xc4,0xc4);
              }
              gfx->print(0xdc,0xe6,std::string("RIGHT: "),0xff,0xff,0xff,0);
              if ((gc->field_99 == (char)0x0) || (gc->field_c1b8 != 3)) {
                gfx->rprint(0x224,0xe6,gc->getcontrolname(gc->controlnames[3]),0xc4,0xc4,0xc4);
              }
              gfx->print(0xdc,0x10e,std::string("ACTION: "),0xff,0xff,0xff,0);
              if ((gc->field_99 == (char)0x0) || (gc->field_c1b8 != 4)) {
                gfx->rprint(0x224,0x10e,gc->getcontrolname(gc->controlnames[4]),0xc4,0xc4,0xc4);
              }
              gfx->print(0xdc,0x136,std::string("BACK: "),0xff,0xff,0xff,0);
              if ((gc->field_99 == (char)0x0) || (gc->field_c1b8 != 5)) {
                gfx->rprint(0x224,0x136,gc->getcontrolname(gc->controlnames[5]),0xc4,0xc4,0xc4);
              }
              gfx->print(0xdc,0x15e,std::string("SCORES: "),0xff,0xff,0xff,0);
              if ((gc->field_99 == (char)0x0) || (gc->field_c1b8 != 6)) {
                gfx->rprint(0x224,0x15e,gc->getcontrolname(gc->controlnames[6]),0xc4,0xc4,0xc4);
              }
              gfx->print(0xdc,0x186,std::string("UP: "),0xff,0xff,0xff,0);
              if ((gc->field_99 == (char)0x0) || (gc->field_c1b8 != 7)) {
                gfx->rprint(0x224,0x186,gc->getcontrolname(gc->controlnames[0]),0xc4,0xc4,0xc4);
              }
              gfx->print(0xdc,0x1ae,std::string("DOWN: "),0xff,0xff,0xff,0);
              if ((gc->field_99 != (char)0x0) && (gc->field_c1b8 == 8)) {
                return;
              }
              gfx->rprint(0x224,0x1ae,gc->getcontrolname(gc->controlnames[1]),0xc4,0xc4,0xc4);
              return;
            }
            gfx->print(0,0x96,std::string("CUSTOMIZE CONTROLS"),0xff,0xff,0xff,1);
            iVar3 = help->glow + 0x80;
            gfx->print(0,0x104,std::string("JOYPAD IS AUTO CONFIGURED"),iVar3,iVar3,iVar3,1);
            iVar3 = help->glow + 0x80;
            gfx->print(0,0x11d,std::string("FOR XBOX 360 PADS"),iVar3,iVar3,iVar3,1);
          }
          return;
        }
        if (iVar3 == 9) {
          // PORT (SCOPE-CUT username entry — typed-text input is out of scope):
          // reconstructed so it compiles/renders. The A..Z on-screen keyboard is
          // ofToString(char) per key; Ghidra rendered every letter temp as "_".
          gfx->print(0,gfx->_pad0a[140],std::string("ENTER YOUR NAME FOR ONLINE LEADERBOARDS"),0xc4,0xc4,0xc4,1) ;
          if (help->glow_counter % 0x20 < 0x11) {
            gfx->bigprint(0,gfx->_pad0a[240],(gc->sc.username),0xff,0xff,0xff, 1,2);
          }
          else {
            gfx->bigprint(0,gfx->_pad0a[240],(gc->sc.username),0xff,0xff,0xff, 1,2);
            color1 = gfx->_pad0a[268];
            iVar3 = gfx->_pad0a[1424];
            iVar7 = gfx->len((gc->sc.username),2);
            gfx->bigprint(iVar3 + iVar7 / 2,color1,std::string("_"),0xff,0xff,0xff,0,2);
          }
          keyxptr = param_1 + 0x121c;
          keych = 'A';
          do {
            std::string letter(1, keych);
            iVar3 = *(int *)keyxptr;
            gfx->print(iVar3,gfx->_pad0a[360],letter,0xd7,0xd7, 0xd7,0);
            keych = keych + '\x01';
            keyxptr = keyxptr + 0x68;
          } while (keych != '[');
          iVar3 = gfx->_pad0a[1738];
          gfx->print(iVar3,gfx->_pad0a[360],std::string(" "),0xd7,0xd7, 0xd7,0);  // PORT: space-bar key
          iVar3 = *(int *)((char *)(&gfx->_pad0a[0]) + ((long)(gfx->design_w + -0x14) * 4) + 0x1018);
          gfx->rprint(iVar3,gfx->_pad0a[390],std::string("DEL  END"),0xd7,0xd7, 0xd7);
        }
        else {
          if (iVar3 != 10) {
            return;
          }
          iVar3 = 0;
          gfx->bigprint(0,gfx->gfield_d0,std::string("OVERSCAN SETTINGS"),0xff,0xff,0xff,1,2 );
          iVar3 = 0;
          gfx->print(0,gfx->gfield_d0 + gfx->gfield_d8, std::string("USE OUYA D-PAD TO ADJUST TV OVERSCAN"),0xc4,0xc4,0xc4,1);
          iVar3 = 0;
          gfx->print(0, ((gfx->gfield_d0 + gfx->gfield_d8 +
                      gfx->gfield_b4) - gfx->gfield_17c) -
                     gfx->_pad0a[34],std::string("PRESS O BUTTON TO START GAME"),0xc4,0xc4,0xc4,1);
        }
      }
    }
  }
  else {
    if (gc->curstage < 0) {
      return;
    }
    if (gc->field_551c < 1) {
      if (gc->arcademode == (char)0x0) {
        // disasm 0x439ed5..0x439f12: drawimage(sel = (mode@0x54fc==3), x = gfx+0x128,
        // y = gfx+0x12c - fade@0x5544 - 15*offset@0x5400, flip=false)
        gfx->drawimage(
                   (gc->graphicsmode == 3) ? 1 : 0,
                   gfx->gfield_128,
                   (gfx->gfield_12c - gc->field_5544) +
                   gc->_pg1[1] * -0xf, false);
        iVar3 = gfx->gfield_130;
        gfx->print(iVar3,
                   gc->_pg1[1] * -0xf +
                   (gfx->gfield_134 - gc->field_5544),(gc->levelnames[11]),0xff, 0xff,0xff,0);
      }
      // ---- game-over "LAST m:ss" readout (disasm 0x439fa0..0x43a1d7) ----
      {
        int t = gc->current_time;
        gc->str_108 = ofToString<int>(t / 0x3c);
        iVar3 = gc->_pg1[1] * 0x3c + ((gfx->design_w - gfx->gfield_f8) - gfx->_pad0a[362]);
        gfx->print(iVar3,gfx->gfield_e0,std::string("LAST"),0xff,0xff,0xff,0);
        iVar3 = gc->_pg1[1] * 0x3c + ((gfx->design_w - gfx->gfield_104) - gfx->_pad0a[119]);
        gfx->rbigprint(iVar3,gfx->gfield_e0 - gfx->_pad0a_138[1], (gc->str_108),0xd7,0xd7,0xd7,0,2);
        iVar3 = gc->_pg1[1] * 0x3c + ((gfx->design_w - gfx->gfield_104) - gfx->_pad0a[115]);
        gfx->print(iVar3, (gfx->gfield_e0 + gfx->gfield_bc) - gfx->_pad0a_138[1], std::string(":") + ofToString<std::string>(help->twodigits(t % 0x3c)),0xd7,0xd7,0xd7,0);
      }
      // ---- "BEST m:ss" / "NEW RECORD" / "NEW HIGH SCORE" (0x43a1e0..0x43a4cd) ----
      if ((gc->arcademode == (char)0x0) || (gc->field_5748 < 0)) {
        iVar3 = gc->curstage;
        iVar7 = (gc->hyperflag == (char)0x0) ? 0 : 3;
        int tb = gc->besttimes[(iVar3 + iVar7)];
        if (gc->current_time != tb) {
          gc->str_108 = ofToString<int>(tb / 0x3c);
          iVar3 = gc->_pg1[1] * 0x3c + ((gfx->design_w - gfx->gfield_f8) - gfx->_pad0a[330]);
          gfx->print(iVar3,gfx->gfield_e8,std::string("BEST"),0xff,0xff,0xff ,0);
          iVar3 = gc->_pg1[1] * 0x3c + ((gfx->design_w - gfx->gfield_104) - gfx->_pad0a[89]);
          gfx->rbigprint(iVar3,gfx->gfield_e8 - gfx->_pad0a_138[1], (gc->str_108),0xd7,0xd7,0xd7,0,2);
          iVar3 = gc->_pg1[1] * 0x3c + ((gfx->design_w - gfx->gfield_104) - gfx->_pad0a[85]);
          gfx->print(iVar3, (gfx->gfield_e8 + gfx->gfield_bc) -
                     gfx->_pad0a_138[1],std::string(":") + ofToString<std::string>(help->twodigits(tb % 0x3c)),0xd7,0xd7,0xd7,0);
        }
        else {
          iVar3 = gc->_pg1[1] * 0x3c + ((gfx->design_w - gfx->gfield_f8) - gfx->_pad0a[310]);
          gfx->print(iVar3,gfx->gfield_e8,std::string("NEW RECORD"),0xff,0xff,0xff,0 );
        }
      }
      else {
        iVar3 = gc->_pg1[1] * 0x3c + ((gfx->design_w - gfx->gfield_f8) - gfx->_pad0a[310]);
        gfx->print(iVar3,gfx->gfield_e8,std::string("NEW HIGH SCORE"),0xff,0xff,0xff,0 );
      }
      // ---- left panel: "LEVEL n" + level name / NEXT LEVEL AT (0x43a4e0..0x43a760,
      //      rank>5 branch 0x43b870, rank<5 branch 0x43ba61) ----
      if (gc->arcademode == (char)0x0) {
        int rank = gc->cur_stage_num;
        if (rank < 6) {
          gc->field_118 = gfx->len(std::string("LEVEL ") + ofToString<int>(rank + 1),2);
          gc->field_114 = gfx->_pad0a[160] - gc->field_118 / 2;
          iVar7 = gc->_pg1[1] * -0x3c + gc->field_114 +
                  gfx->gfield_fc + gfx->gfield_11c;
          gfx->bigprint(iVar7,gfx->gfield_e0,std::string("LEVEL ") + ofToString<int>(rank + 1),0xff,0xff,0xff ,0,2);
          iVar7 = gc->_pg1[1] * -0x3c + gc->field_114 + gc->field_118 + gfx->gfield_fc + gfx->gfield_11c;
          gfx->rprint(iVar7,gfx->gfield_e0 + gfx->gfield_d8, gc->getlevel(rank),0xff,0xff,0xff);
        }
        else {
          gc->field_118 = gfx->len(std::string("LEVEL ") + ofToString<int>(6),2);
          gc->field_114 = gfx->_pad0a[160] - gc->field_118 / 2;
          iVar7 = gc->_pg1[1] * -0x3c + gc->field_114 +
                  gfx->gfield_fc + gfx->gfield_11c;
          gfx->bigprint(iVar7,gfx->gfield_e0,std::string("LEVEL ") + ofToString<int>(6),0xff,0xff,0xff ,0,2);
          iVar7 = gc->_pg1[1] * -0x3c + gc->field_114 + gc->field_118 + gfx->gfield_fc + gfx->gfield_11c;
          gfx->rprint(iVar7,gfx->gfield_e0 + gfx->gfield_d8, std::string("HEXAGON"),0xff,0xff,0xff);
        }
        if (gc->cur_stage_num < 5) {
          iVar7 = gc->_pg1[1] * -0x3c + gfx->_pad0a[170] +
                  gfx->gfield_fc;
          gfx->print(iVar7,gfx->gfield_ec,std::string("NEXT LEVEL AT"),0xff,0xff,0xff ,0);
          iVar3 = gc->_pg1[1] * -0x3c + gfx->_pad0a[230] +
                  gfx->gfield_fc;
          gfx->print(iVar3,gfx->gfield_ec + gfx->gfield_84, gc->rankuptime(gc->cur_stage_num),0xff,0xff,0xff,0);
        }
        else {
          iVar3 = gc->_pg1[1] * -0x3c + gfx->_pad0a[170] +
                  gfx->gfield_fc + gfx->gfield_140 + -5;
          gfx->print(iVar3,gfx->gfield_84 / 2 + gfx->gfield_ec, std::string("STAGE COMPLETE"),0xff,0xff,0xff,0);
        }
      }
      else {
        iVar7 = gc->_pg1[1] * -0x3c + 0x1e;
        gfx->bigprint(iVar7,gfx->gfield_e0 + -0x46,std::string("HIGH SCORES"),0xff,0xff,0xff, 0,2);
        iVar9 = 0;
        iVar7 = 0;
        do {
          local_98 = gc->field_5748;
          if (local_98 == iVar7) {
            color1 = gfx->light_b[6];
            if (help->glow_counter % 0x20 < 0x11) {
              color2 = gfx->light_g[6];
              color3 = gfx->light_r[6];
              // disasm 0x43bfd7..0x43c0c9: entered name + two-space pad, right-aligned
              // by len("W") on the skewed column
              iVar8 = gfx->gfield_e0;
              rowy = gc->_pg1[1];
              dVar21 = gc->field_5530;
              iVar6 = gfx->len(std::string("W"),1);
              rowy = (int)((((double)(local_98 * 0x1b) * dVar21 + (double)(rowy * -0x3c + 0xc6)) - (double)iVar6) - DAT_007880b8);
              gfx->rprint(rowy,local_98 * 0x1b + iVar8,(gc->arcadenames[(iVar7 + gc->field_574c)]) + "  ",color3,color2,color1 );
            }
            else {
              color2 = gfx->light_r[6];
              color3 = gfx->light_g[6];
              iVar8 = gfx->gfield_e0;
              iVar6 = local_98 * 0x1b;
              rowy = gc->_pg1[1];
              dVar21 = gc->field_5530;
              iVar5 = gfx->len(std::string("W"),1);
              rowy = (int)((((double)iVar6 * dVar21 + (double)(rowy * -0x3c + 0xc6)) - (double)iVar5) - DAT_007880b8);
              gfx->rprint(rowy,iVar8 + iVar6,(gc->arcadenames[(iVar7 + gc->field_574c)]) + "  ",color2,color3,color1);
              color1 = gfx->light_g[6];
              color2 = gfx->light_r[6];
              color3 = gfx->light_b[6];
              rowy = (int)((double)(gc->_pg1[1] * -0x3c + 0xc6) + (double)iVar6 * gc->field_5530);
              gfx->rprint(rowy,iVar6 + gfx->gfield_e0,std::string("_"),color2, color1,color3);
            }
            local_98 = local_98 * 0x1b;
            color1 = gfx->light_g[6];
            color2 = gfx->light_r[6];
            color3 = gfx->light_b[6];
            rowy = (int)((double)(gc->_pg1[1] * -0x3c + 0x148) + (double)local_98 * gc->field_5530);
            gfx->rprint(rowy,local_98 + gfx->gfield_e0,gc->converttotimer(gc->arcadetimes[(iVar7 + gc->field_574c) / 5][(iVar7 + gc->field_574c) % 5], *(helpclass *)(param_2)),color2, color1,color3);
          }
          else {
            // disasm 0x43c290..0x43c39c: name @ 0x55c0[idx] (white), time from
            // score array @ 0x56b0[idx] (gray)
            rowy = (int)((double)(gc->_pg1[1] * -0x3c + 0xc6) + (double)iVar9 * gc->field_5530);
            gfx->rprint(rowy,iVar9 + gfx->gfield_e0,(gc->arcadenames[(iVar7 + gc->field_574c)]),0xff,0xff, 0xff);
            rowy = (int)((double)(gc->_pg1[1] * -0x3c + 0x148) + (double)iVar9 * gc->field_5530);
            gfx->rprint(rowy,iVar9 + gfx->gfield_e0,gc->converttotimer(gc->arcadetimes[(iVar7 + gc->field_574c) / 5][(iVar7 + gc->field_574c) % 5], *(helpclass *)(param_2)),0xd7,0xd7, 0xd7);
          }
          iVar7 = iVar7 + 1;
          iVar9 = iVar9 + 0x1b;
        } while (iVar7 != 5);
        if (-1 < gc->field_5748) {
          iVar3 = 0x20;
          keych = 'A';
          do {
            // disasm 0x43c508..0x43c580: A..Z picker row at y=0x14a, 26px apart
            gfx->print(iVar3,0x14a,ofToString<char>(keych),0xd7,0xd7,0xd7,0);
            keych = keych + '\x01';
            iVar3 = iVar3 + 0x1a;
          } while (keych != '[');
          iVar3 = 0x2c4;
          gfx->print(0x2c4,0x14a,std::string("_"),0xd7,0xd7,0xd7,0);
          iVar3 = gfx->design_w + -0x14;
          gfx->rprint(iVar3,0x168,std::string("DEL  END"),0xd7,0xd7,0xd7);
          // orig: goto 0x43bb2c — joins the same fall-through point below
        }
      }
      if ((gc->arcademode == (char)0x0) || (gc->field_5748 < 0)) {
        iVar3 = gfx->len((gc->levelnames[6]),1);
        gc->field_114 = iVar3 / 2 + gfx->_pad0a[50];
        iVar3 = 0;
        gfx->print(0, (gfx->design_h - gfx->gfield_6c) +
                   gc->_pg1[1] * 0xf,(gc->levelnames[6]),0xff,0xff,0xff,1);
      }
      else if (help->glow_counter % 0x20 < 0x11) {
        iVar3 = 0;
        gfx->print(0,gfx->design_h + -0x5a + gc->_pg1[1] * 0xf, std::string("CONGRATULATIONS"),0xa4,0xa4,0xa4,1);
        iVar3 = 0;
        gfx->print(0,gfx->design_h + -0x41 + gc->_pg1[1] * 0xf, std::string("ENTER YOUR NAME"),0xa4,0xa4,0xa4,1);
      }
      else {
        iVar3 = 0;
        gfx->print(0,gfx->design_h + -0x5a + gc->_pg1[1] * 0xf, std::string("CONGRATULATIONS"),0xff,0xff,0xff,1);
        iVar3 = 0;
        gfx->print(0,gfx->design_h + -0x41 + gc->_pg1[1] * 0xf, std::string("ENTER YOUR NAME"),0xff,0xff,0xff,1);
      }
      // disasm 0x43a856..0x43a903 (+black variant 0x43dd65): bottom-right prompt
      // string @0x5468
      gfx->field_29fc = (char)0x0;
      iVar3 = gfx->len((gc->levelnames[2]),1);
      gc->field_114 = iVar3 + gfx->_pad0a[40];
      if ((gc->curstage == 2) && (gc->hyperflag != (char)0x0)) {
        iVar3 = gfx->design_w - gc->field_114;
        gfx->print(iVar3,
                   gfx->gfield_134 - gc->_pg1[1] * gfx->_pad0a[45],
                   (gc->levelnames[2]),0,0,0,0);
        if (gc->arcademode != (char)0x0) {
          return;
        }
        iVar3 = gfx->gfield_130;
        gfx->print(iVar3,
                   gc->_pg1[1] * -0xf +
                   (gfx->gfield_134 - gc->field_5544),(gc->levelnames[11]),0,0,0,0) ;
      }
      else {
        iVar3 = gfx->design_w - gc->field_114;
        gfx->print(iVar3,
                   gfx->gfield_134 - gc->_pg1[1] * gfx->_pad0a[45],
                   (gc->levelnames[2]),0xff,0xff,0xff,0);
      }
    }
    else {
      uVar16 = *(unsigned int *)(&help->glow);
      if ((int)uVar16 < 0) {
        uVar16 = uVar16 + 0xf;
      }
      if ((uVar16 & 0x10) == 0) {
        gc->field_114 = 0xff;
        color1 = 0xff;
      }
      else {
        gc->field_114 = 200;
        color1 = 200;
      }
      iVar3 = 0;
      gfx->bigprint(0,gfx->gfield_d0,std::string("CONGRATULATIONS"),color1,color1,color1,1,2) ;
      if (gc->field_551c == 1) {
        color1 = gc->field_114;
        iVar3 = 0;
        gfx->print(0,gfx->gfield_d0 + gfx->gfield_d8,std::string("LEVEL COMPLETE"), color1,color1,color1,1);
        gc->field_118 =
             ((gfx->gfield_d0 + gfx->gfield_d8 + gfx->gfield_b4) -
             gfx->gfield_17c) - gfx->_pad0a[34];
        iVar3 = gc->curstage;
        if (gc->hyperflag == (char)0x0) {
          if (iVar3 == 0) {
            color1 = gc->field_114;
            iVar3 = 0;
            gfx->print(0,gc->field_118,std::string("A NEW HYPER MODE IS AVAILABLE"),color1,color1,color1, 1);
          }
          if (iVar3 == 1) {
            color1 = gc->field_114;
            gfx->print(0,gc->field_118,std::string("A NEW HYPER MODE IS AVAILABLE"),color1,color1,color1, 1);
          }
          else {
            if (iVar3 == 2) {
              color1 = gc->field_114;
              gfx->print(0,gc->field_118,std::string("A NEW HYPER MODE IS AVAILABLE"),color1,color1,color1, 1);
            }
          }
        }
        else if (iVar3 == 0) {
          color1 = gc->field_114;
          local_7c = gc->compl_a[0] + gc->compl_a[1] + gc->compl_a[2] +
                     gc->compl_b[0] + gc->compl_b[1] + gc->compl_b[2];
          gfx->print(0,gc->field_118,ofToString<int>(local_7c) + "/6 SIDES COMPLETE",color1,color1,color1,1) ;
          if (iVar3 == 1) {
            color1 = gc->field_114;
            local_7c = gc->compl_a[0] + gc->compl_a[1] + gc->compl_a[2] +
                       gc->compl_b[0] + gc->compl_b[1] + gc->compl_b[2];
            gfx->print(0,gc->field_118,ofToString<int>(local_7c) + "/6 SIDES COMPLETE",color1,color1,color1, 1);
          }
          else {
            if (iVar3 == 2) {
              color1 = gc->field_114;
              local_7c = gc->compl_a[0] + gc->compl_a[1] + gc->compl_a[2] +
                         gc->compl_b[0] + gc->compl_b[1] + gc->compl_b[2];
              gfx->print(0,gc->field_118,ofToString<int>(local_7c) + "/6 SIDES COMPLETE",color1,color1,color1, 1);
            }
          }
        }
      }
      else if (gc->field_551c == 2) {
        color1 = gc->field_114;
        gc->field_118 =
             (gfx->gfield_d0 + gfx->gfield_d8 + gfx->gfield_b4) -
             gfx->gfield_84;
        iVar3 = 0;
        gfx->bigprint(0,gc->field_118,std::string("GAME COMPLETE"),color1,color1,color1,1,2) ;
      }
      if (gc->_p_5520[0] < 0x3c) {
        return;
      }
      // bottom prompt string @0x5480 (black on stage 2, else white)
      iVar3 = gfx->len((gc->levelnames[5]),1);
      gc->field_114 = iVar3 / 2 + gfx->_pad0a[50];
      if (gc->curstage == 2) {
        gfx->print(0,gfx->gfield_dc,(gc->levelnames[5]),0,0,0,1);
      }
      else {
        gfx->print(0,gfx->gfield_dc,(gc->levelnames[5]),0xff,0xff,0xff,1);
      }
    }
  }
  // PORT: the original's manual COW-string refcount decrement + _Rep::_M_destroy
  // of the last temporary is handled automatically by C++ RAII here.
  return;
}

// PORT-only member wrapper. The match build uses the byte-exact asm stub in
// stubs_auto.cpp (gated out here); the port calls this real C++ body instead.
void gameclass::drawgui_text(graphicsclass &param_1, helpclass &param_2) {
    gameclass_drawgui_text_impl((char *)(this),
                                (char *)(&param_1),
                                (char *)(&param_2));
}
// ===== end gameclass_drawgui_text_port.inl =====
// ===== gameclass_dtor.inl (merged in place) =====
// gameclass destructor: release every non-trivial member. gameclass embeds a lot
// of state — two 500-row score arrays, the arcade leaderboard name/time arrays,
// the sin/cos lookup vectors, an online-leaderboard client (vectors/map/http),
// four XmlSettings, and the control/username/misc strings.
