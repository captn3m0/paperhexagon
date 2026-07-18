// gameclass::drawgui_shapes — HUD/menu shape geometry, split out of gameclass.cpp
// (large function). The static _impl does the work; the method wrapper forwards.
#include "gameclass.h"
#include "ofMain.h"
#include "graphicsclass.h"
#include "helpclass.h"
#include "ofxShapeBatchRenderer.h"
#include <cmath>
#include <cstring>
#include <string>
// Static char*-forwarders (self is passed as char*), duplicated here for this
// TU; each just calls the matching gameclass method (linked from gameclass.cpp).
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


// ===== end gameclass_controls.inl =====
// ===== gameclass_drawgui_shapes.inl (merged in place) =====

static void gameclass_drawgui_shapes_impl(char *self, char *param_1, char *param_2)

// NB this is a dense cascade of per-menu-state button/HUD layout branches; most
// of the scalar temporaries below (iVar2/iVar3/iVar5/iVar6/iVar12, pgVar8) are
// reused by Ghidra for unrelated quantities (screen width, string lengths, x/y
// coordinates, mode selectors, ...) in different branches, so they are left as
// Ghidra named them rather than given one misleading name; text_w and highlight
// have a single stable role throughout and are renamed accordingly. __n,
// pvVar1, pvVar11, bVar14, local_58, and ppvVar7 are Ghidra decompilation
// artifacts that are written (if at all) but never read anywhere in this
// function; local_5c is likewise write-only. All are left untouched.
{
    gameclass *gc = (gameclass *)self;
    graphicsclass *gfx = (graphicsclass *)param_1;
    helpclass *help = (helpclass *)param_2;
  size_t __n;
  void *pvVar1;
  int iVar2;
  int iVar3;
  int text_w;      // label width from ->len(), stored to self+0x118
  int iVar5;
  int iVar6;
  void **ppvVar7;
  char *pgVar8;
  void *pvVar11;
  int iVar12;
  bool bVar14;
  int highlight;   // drawskewpoly_center_button color/highlight flag (-1 or 0)
  int local_5c;
  long local_58 [2];
  void *local_48 [3];

  iVar2 = gc->field_5418 + gc->field_5420 + gc->field_541c;
  gc->field_5424 = 0;
  gc->field_5428 = iVar2;
  if ((gc->start_pulse < 2) || (gc->start_camera < 300)) {
    iVar12 = gc->curstage;
    if (iVar12 < 0) {
      if (iVar12 != -2) {
        gc->field_5424 = iVar2;
        return;
      }
#ifndef PLAYAGON_PLAYDATE   /* no high-scores key on Playdate: no hint plate */
      if (gc->arcademode == (char)0x0) {
        iVar2 = gfx->gfield_6c;
        iVar12 = gc->field_5544;
        iVar3 = gfx->len((gc->levelnames[11]),1);
        pgVar8 = param_1;
        drawskewpoly_center_button
                  (self,param_1,-0x1e,-5 - gc->field_5544,
                   iVar3 + gfx->gfield_130 + 0x14 + gfx->gfield_144,
                   iVar2 - iVar12,-1);
      }
#endif
      drawleftbutton(self,param_1,0x50,gfx->design_h - gfx->gfield_7c,
                     (bool)gc->assigned[2]);
      drawrightbutton(self,param_1,(gfx->design_w + -0x50) - gfx->gfield_70,
                      gfx->design_h - gfx->gfield_7c,(bool)gc->assigned[3]);
      iVar2 = gfx->design_w;
      iVar12 = gfx->gfield_6c;
      iVar3 = gfx->len((gc->levelnames[0]),1);
      pgVar8 = param_1;
      drawskewpoly_center_button
                (self,param_1,((iVar2 - iVar3) + -0x14) - gfx->gfield_144,0,iVar2 + 0x1e,
                 iVar12,-1);
      // NB despite the name, this is NOT a colour: drawskewpoly_center's
      // fill is hardcoded to -1 (solid black) internally regardless of this
      // argument — it only scales the quad's skew (field_5530 * wheelband).
      // A prior Playdate guard here flipped it to -1 believing it picked
      // the fill colour; it actually just flipped which side the skew
      // leans, and (see below) that happened to make the band's natural
      // (unclipped) width narrower than the visible canvas, so it stopped
      // getting flush-clipped to a rectangle like the desktop viewport does
      // — rendering as a visibly tapered trapezoid instead. Keep the
      // original value.
      const int wheelband = 1;
      iVar2 = gc->_pg1[0];
      gc->field_118 = 0;
      if (iVar2 == 0) {
        drawskewpoly_center(self,param_1,0,gfx->gfield_74,gfx->design_w,
                            gfx->gfield_78,wheelband);
      }
      else if (iVar2 == 5) {
        gfx->field_29fc = (char)0x1;
        drawskewpoly_center(self,param_1,0,gfx->gfield_74,gfx->design_w,
                            gfx->gfield_78,wheelband);
        gfx->field_29fc = (char)0x0;
      }
      else {
        if (iVar2 != 4) {
          if ((iVar2 == 3) && (gc->compl_a[0] == 1)) {
            drawskewpoly_center(self,param_1,0,gfx->gfield_74,gfx->design_w,
            gfx->gfield_78,wheelband);
            iVar2 = gfx->gfield_6c;
            iVar12 = gfx->gfield_74;
            iVar3 = gfx->design_w;
            iVar5 = gfx->len(std::string("HYPER MODE"),1);
            drawskewpoly_left(self,param_1,(iVar3 - iVar5) + -0x23,iVar12 + -0xf,iVar3,
            iVar2 + 0x4b);
          }
          else if ((iVar2 == 2) && (gc->compl_a[1] == 1)) {
            gfx->field_29fc = (char)0x1;
            drawskewpoly_center(self,param_1,0,gfx->gfield_74,gfx->design_w,
            gfx->gfield_78,wheelband);
            iVar2 = gfx->gfield_6c;
            iVar12 = gfx->gfield_74;
            gfx->field_29fc = (char)0x0;
            iVar3 = gfx->design_w;
            iVar5 = gfx->len(std::string("HYPER MODE"),1);
            drawskewpoly_left(self,param_1,(iVar3 - iVar5) + -0x23,iVar12 + -0xf,iVar3,
            iVar2 + 0x4b);
          }
          else if ((iVar2 == 1) && (gc->compl_a[2] == 1)) {
            drawskewpoly_center(self,param_1,0,gfx->gfield_74,gfx->design_w,
            gfx->gfield_78,wheelband);
            iVar2 = gfx->gfield_6c;
            iVar12 = gfx->gfield_74;
            iVar3 = gfx->design_w;
            iVar5 = gfx->len(std::string("HYPER MODE"),1);
            pgVar8 = param_1;
            drawskewpoly_left(self,param_1,(iVar3 - iVar5) + -0x23,iVar12 + -0xf,iVar3,iVar2 + 0x4b)
            ;
          }
          else {
            drawskewpoly_center(self,param_1,0,gfx->gfield_74,gfx->design_w,
            gfx->gfield_78,wheelband);
            gc->field_118 = 1;
            iVar2 = gc->field_5428;
            gc->field_5424 = iVar2;
            return;
          }
        }
        else {
          drawskewpoly_center(self,param_1,0,gfx->gfield_74,gfx->design_w,
          gfx->gfield_78,wheelband);
          iVar2 = help->glow_counter - help->glow_counter % 0x10;
          if (iVar2 < 0) {
          iVar2 = iVar2 + 0xf;
          }
          gc->cursector = iVar2 >> 4;
        }
      }
      if (gc->field_118 == 0) {
        iVar2 = gfx->len((gc->levelnames[1]),1);
        gc->cursector = iVar2 / 2 + 0x28;
        iVar3 = gfx->center_x;
        iVar5 = gc->cursector;
        highlight = -1;
        iVar2 = gfx->gfield_78 + 0xf;
        iVar12 = gfx->gfield_78 + 0x14 + gfx->gfield_6c;
        iVar6 = iVar3 - iVar5;
        drawskewpoly_center_button(self,param_1,iVar6,iVar2,iVar3 + iVar5,iVar12,highlight);
        iVar2 = gc->field_5428;
        gc->field_5424 = iVar2;
        return;
      }
      iVar2 = gc->field_5428;
      gc->field_5424 = iVar2;
      return;
    }
    if (gc->tutorial_active != (char)0x0) {
      if (gc->tutorial_phase == 1) {
        iVar2 = gfx->len((gc->levelnames[4]),1);
        gc->cursector = iVar2 / 2 + 0x14;
        drawskewpoly_center(self,param_1,gfx->center_x - gc->cursector,
                            gc->_pg1[1] * -8 + 0x19,
                            gfx->center_x + gc->cursector,
                            gc->_pg1[1] * -8 + 0x10 + gfx->_pad0a_138[0],1);
      }
#ifndef PLAYAGON_PLAYDATE
      /* the crank indicator that replaces these on Playdate is drawn once,
       * from the matching branch in gameclass_drawgui_text.cpp — this
       * shapes-side call is otherwise redundant with it (both halves of
       * the original draw the tutorial hint's arrow buttons every frame). */
      drawleftbutton(self,param_1,0x50,gfx->design_h - gfx->gfield_7c,
                     (bool)gc->assigned[2]);
      drawrightbutton(self,param_1,(gfx->design_w + -0x50) - gfx->gfield_70,
                      gfx->design_h - gfx->gfield_7c,(bool)gc->assigned[3]);
#endif
      iVar2 = gc->field_5428;
      gc->field_5424 = iVar2;
      return;
    }
    if (gc->levelup_flag < 1) {
      if (gc->damage_flash_timer < 1) {
        if (gc->cur_stage_num < 5) {
          iVar2 = gc->level_progress + 6;
          gc->_p_110[0] = iVar2;
        }
        // NB besttimes[] via the member, not the original-layout raw offset
        // 0x28a0 — the modern-ABI port shifted it (besttimes is at gc+0x2990
        // here); the raw read returned an unrelated field.
        else if (gc->current_time ==
                 gc->besttimes[gc->curstage + (gc->hyperflag != (char)0x0 ? 3 : 0)]) {
          gc->_p_110[0] = 2;
          gc->bar_start = 0;
          iVar2 = 2;
          gc->bar_end = gc->current_time;
        }
        else {
          iVar2 = gfx->hudint1;
          gc->_p_110[0] = 3;
          if (iVar2 == 3) {
            iVar2 = 3;
          }
          else {
            // "BEST: <time>" — re-render the cached texture only when it changes
            std::string best = std::string("BEST: ") +
                gc->getbest(*(helpclass *)(param_2));
            std::string &cached = gfx->gametext[3];
            if (best != cached) {
              gfx->flag14844 = (char)0x0;
              cached = best;
            }
            iVar2 = gc->_p_110[0];
          }
        }
        text_w = gfx->len((gfx->gametext[iVar2]),1);
        gc->field_118 = text_w;
        drawguipoly(self,param_1,
                    gfx->_pad0a[60] + gc->field_118 + gfx->_pad0a[53] +
                    gc->pulse_decay_timer,0,
                    gc->field_118 + gfx->_pad0a[60] + gc->pulse_decay_timer,
                    gfx->_pad0a[32] + gfx->gfield_6c,0,
                    gfx->_pad0a[32] + gfx->gfield_6c,0,0);
        iVar2 = (gfx->gfield_6c - gfx->_pad0a[33]) + gfx->gfield_118;
#ifndef PLAYAGON_PLAYDATE   /* rank progress bar: unreadable at 1-bit, dropped */
        drawline(self,param_1,gfx->_pad0a[48],iVar2,
                 (gc->field_118 + gfx->_pad0a[48]) - gfx->_pad0a[32],
                 iVar2,1);
#endif
        iVar2 = gfx->_pad0a[32];
        iVar12 = gfx->_pad0a[48];
        iVar3 = gfx->gfield_6c;
        iVar5 = gfx->_pad0a[33];
        gc->bar_cur = gc->current_time;
        iVar3 = (iVar3 - iVar5) + gfx->gfield_118;
#ifndef PLAYAGON_PLAYDATE   /* rank progress bar: unreadable at 1-bit, dropped */
        drawline(self,param_1,iVar12,iVar3,
                 (int)((float)iVar12 +
                      (float)(gc->field_118 - iVar2) *
                      ((float)(gc->current_time - gc->bar_start) /
                      (float)(gc->bar_end - gc->bar_start))),iVar3,7);
#endif
      }
      else {
        iVar2 = gfx->len((gfx->gametext[2]),2);
        gc->field_118 = iVar2 + gfx->_pad0a[60];
        drawguipoly(self,param_1,gfx->_pad0a[53] + gc->field_118,0,
                    gc->field_118,gfx->gfield_b4,0,gfx->gfield_b4,0,0);
      }
    }
    else {
      iVar2 = gc->cur_stage_num;
      gc->cursector = 0;
      if (iVar2 == 1) {
        iVar2 = gfx->len(std::string("LINE"),2);
        gc->cursector = iVar2 + gfx->_pad0a[60];
        iVar2 = gc->cur_stage_num;
      }
      if (iVar2 == 2) {
        iVar2 = gfx->len(std::string("TRIANGLE"),2);
        gc->cursector = iVar2 + gfx->_pad0a[60];
        iVar2 = gc->cur_stage_num;
      }
      if (iVar2 == 3) {
        iVar2 = gfx->len(std::string("SQUARE"),2);
        gc->cursector = iVar2 + gfx->_pad0a[60];
        iVar2 = gc->cur_stage_num;
      }
      if (iVar2 == 4) {
        iVar2 = gfx->len(std::string("PENTAGON"),2);
        gc->cursector = iVar2 + gfx->_pad0a[60];
        iVar2 = gc->cur_stage_num;
      }
      if (iVar2 == 5) {
        iVar2 = gfx->len(std::string("HEXAGON"),2);
        iVar2 = gfx->_pad0a[60] + iVar2;
        gc->cursector = iVar2;
      }
      else {
        iVar2 = gc->cursector;
      }
      drawguipoly(self,param_1,gfx->_pad0a[53] + iVar2,0,iVar2,gfx->gfield_cc,0,
                  gfx->gfield_cc,0,0);
      gc->levelup_flag = gc->levelup_flag + -1;
    }
    ppvVar7 = local_48;
    local_5c = ((gc->current_time / 0x3c) * 0x3c) / 0x3c;
    (gc->str_108) = ofToString(((gc->current_time / 0x3c) * 0x3c) / 0x3c);
    iVar2 = (int)(long)(gc->str_108).length();
    if ((long)gfx->timer_val != (long)(gc->str_108).length()) {
      gfx->timer_val = iVar2;
      gfx->hudint2 = 0xffffffff;
    }
    iVar12 = gfx->gfield_6c;
    iVar2 = (iVar2 + -1) * gfx->gfield_c0;
    gc->cursector = iVar2;
    if (gc->hyperflag == (char)0x0) {
      iVar3 = gfx->design_w;
      iVar6 = iVar3 - gfx->gfield_a8;
      iVar5 = iVar3 - gfx->gfield_9c;
    }
    else {
      iVar3 = gfx->design_w;
      iVar6 = iVar3 - gfx->gfield_ac;
      iVar5 = iVar3 - gfx->gfield_a0;
    }
    drawguipoly(self,param_1,iVar5 - iVar2,0,iVar6 - iVar2,iVar12 + 2,iVar3,iVar12 + 2,iVar3,0);
    iVar2 = gfx->design_w;
    drawguipoly(self,param_1,(iVar2 - gfx->gfield_98) - gc->cursector,0,
                (iVar2 - gfx->gfield_a4) - gc->cursector,
                gfx->gfield_b4 + 2,iVar2,gfx->gfield_b4 + 2,iVar2,0);
    iVar2 = gc->field_5428;
    gc->field_5424 = iVar2;
    return;
  }
  iVar12 = gc->curstage;
  if (iVar12 == -1) {
    iVar12 = gc->menu_id;
    if (iVar12 == 0) {
      if (gc->field_c1b4 == 1) {
        iVar2 = gfx->gfield_6c;
        iVar12 = gc->field_5544;
        iVar3 = gfx->len(std::string("ACHIEVEMENTS"),1);
        pgVar8 = param_1;
        drawskewpoly_center_button
                  (self,param_1,-0x1e,-5 - gc->field_5544,
                   iVar3 + gfx->gfield_130 + 0x14 + gfx->gfield_144,
                   iVar2 - iVar12,-1);
      }
#ifndef PLAYAGON_PLAYDATE   /* no username on Playdate (no leaderboards) */
      iVar2 = gfx->gfield_6c;
      std::string uname = "USERNAME: " + gc->sc.username;
      iVar12 = gfx->len(uname,1);
      pgVar8 = param_1;
      drawskewpoly_center_button
                (self,param_1,-0x1e,-5 - gc->field_5544,
                 iVar12 + gfx->gfield_130 + 0x14,iVar2,-1);
#endif
      if (gc->field_c1b4 == 1) {
        iVar2 = gfx->len((gc->levelnames[1]),1);
        gc->cursector = iVar2 / 2 + 0x14;
        drawskewpoly_center_button
                  (self,param_1,gfx->center_x - gc->cursector,
                   gfx->gfield_110 + -5,gfx->center_x + gc->cursector,
                   gfx->gfield_6c + gfx->gfield_110,-1);
      }
      else if (gc->field_c1b4 == 0) {
        iVar2 = gfx->len(std::string("STAGE SELECT XX"),1);
        gc->cursector = iVar2 / 2 + 0x14;
        drawskewpoly_center_button
                  (self,param_1,gfx->center_x - gc->cursector,
                   gfx->gfield_110 + 0x1e,gfx->center_x + gc->cursector,
                   gfx->gfield_6c + gfx->gfield_110 + 0x28,-1);
#ifndef PLAYAGON_PLAYDATE   /* title-screen simplification: no arrows */
        drawleftbutton(self,param_1,0x50,gfx->design_h - gfx->gfield_7c,
                       (bool)gc->assigned[2]);
        drawrightbutton(self,param_1,(gfx->design_w + -0x50) - gfx->gfield_70,
                        gfx->design_h - gfx->gfield_7c,(bool)gc->assigned[3]);
#endif
      }
#ifndef PLAYAGON_PLAYDATE   /* no quit key on Playdate: drop the hint plate */
      iVar2 = gfx->design_w;
      iVar12 = gfx->gfield_6c;
      iVar3 = gfx->len((gc->levelnames[7]),1);
      drawskewpoly_center_button
                (self,param_1,((iVar2 - iVar3) + -0x14) - gfx->gfield_144,0,iVar2 + 0x1e,
                 iVar12,-1);
#endif
    }
    else if (iVar12 == 1) {
      if (gc->field_c1b4 == 1) {
        iVar2 = gfx->gfield_6c;
        iVar12 = gfx->len((gc->levelnames[10]),1);
        pgVar8 = param_1;
        drawskewpoly_center_button
                  (self,param_1,-0x1e,-5,iVar12 + 0x19 + gfx->gfield_144,iVar2,-1);
      }
      drawleftbutton(self,param_1,0x50,gfx->design_h - gfx->gfield_7c,
                     (bool)gc->assigned[2]);
      drawrightbutton(self,param_1,(gfx->design_w + -0x50) - gfx->gfield_70,
                      gfx->design_h - gfx->gfield_7c,(bool)gc->assigned[3]);
      iVar2 = gfx->design_w;
      iVar12 = gfx->gfield_6c;
      iVar3 = gfx->len((gc->levelnames[0]),1);
      drawskewpoly_center_button
                (self,param_1,((iVar2 - iVar3) + -0x14) - gfx->gfield_144,0,iVar2 + 0x1e,
                 iVar12,-1);
    }
    else {
      if (iVar12 == 2) {
        iVar2 = gfx->design_w;
        iVar12 = gfx->gfield_6c;
        iVar3 = gfx->len((gc->levelnames[8]),1);
        pgVar8 = param_1;
        drawskewpoly_center_button
                  (self,param_1,((iVar2 - iVar3) + -0x14) - gfx->gfield_144,0,iVar2 + 0x1e
                   ,iVar12,-1);
        iVar2 = gfx->len((gc->levelnames[9]),1);
        gc->cursector = iVar2 / 2 + 0x14;
        iVar3 = gfx->center_x;
        iVar5 = gc->cursector;
        highlight = -1;
        iVar2 = gfx->gfield_dc + -5;
        iVar12 = gfx->gfield_6c + gfx->gfield_dc;
        iVar6 = iVar3 - iVar5;
        drawskewpoly_center_button(self,param_1,iVar6,iVar2,iVar3 + iVar5,iVar12,highlight);
        iVar2 = gc->field_5428;
        gc->field_5424 = iVar2;
        return;
      }
      if (iVar12 == 3) {
        if ((gc->flag_9a90 != (char)0x0) && (gc->field_c1b4 == 1)) {
          iVar2 = gfx->gfield_6c;
          iVar12 = gfx->len(std::string("FAVOURITE"),1);
          drawskewpoly_center_button
                    (self,param_1,-0x1e,-5,iVar12 + 0x19 + gfx->gfield_144,iVar2,-1);
        }
        iVar2 = gfx->design_w;
        iVar12 = gfx->gfield_6c;
        iVar3 = gfx->len((gc->levelnames[8]),1);
        drawskewpoly_center_button
                  (self,param_1,((iVar2 - iVar3) + -0x14) - gfx->gfield_144,0,iVar2 + 0x1e
                   ,iVar12,-1);
      }
      else {
        if (iVar12 == 4) {
          iVar2 = gfx->design_w;
          iVar12 = gfx->gfield_6c;
          iVar3 = gfx->len((gc->levelnames[0]),1);
          pgVar8 = param_1;
          drawskewpoly_center_button
                    (self,param_1,((iVar2 - iVar3) + -0x14) - gfx->gfield_144,0,
                     iVar2 + 0x1e,iVar12,-1);
          iVar2 = gfx->len(std::string("CHANGE TO FULLSCREEN"),1);
          gc->cursector = iVar2 / 2 + 0x14;
          iVar3 = gfx->center_x;
          iVar5 = gc->cursector;
          highlight = 0;
          iVar2 = gc->menu_row * 0x28 + 0xb1;
          iVar6 = iVar3 - iVar5;
          iVar12 = gc->menu_row * 0x28 + 0xb1 + gfx->gfield_6c;
          drawskewpoly_center_button(self,param_1,iVar6,iVar2,iVar3 + iVar5,iVar12,highlight);
          iVar2 = gc->field_5428;
          gc->field_5424 = iVar2;
          return;
        }
        if (iVar12 == 5) {
          iVar2 = gfx->design_w;
          iVar12 = gfx->gfield_6c;
          iVar3 = gfx->len((gc->levelnames[0]),1);
          pgVar8 = param_1;
          drawskewpoly_center_button
                    (self,param_1,((iVar2 - iVar3) + -0x14) - gfx->gfield_144,0,
                     iVar2 + 0x1e,iVar12,-1);
          iVar2 = 0;
          if (gc->field_550c != (char)0x0) {
            iVar2 = gfx->_pad0a[180];
          }
          drawlevel(self,param_1,gfx->_pad0a[1625],iVar2 + gfx->_pad0a[294],5,
                    (gc->scene_rotation * 2) % 0x168,gfx->_pad0a[45]);
          iVar2 = gc->field_5428;
          gc->field_5424 = iVar2;
          return;
        }
        if (iVar12 == 6) {
          iVar2 = gfx->design_w;
          iVar12 = gfx->gfield_6c;
          iVar3 = gfx->len((gc->levelnames[0]),1);
          drawskewpoly_center_button
                    (self,param_1,((iVar2 - iVar3) + -0x14) - gfx->gfield_144,0,
                     iVar2 + 0x1e,iVar12,-1);
        }
        else {
          if (iVar12 != 7) {
            if (iVar12 != 8) {
              if (iVar12 != 9) {
                gc->field_5424 = iVar2;
                return;
              }
              drawskewpoly_left(self,param_1,-0x1e,0x145,gfx->design_w + 0x1e,
                                gfx->gfield_6c + 0x14a);
              iVar2 = gfx->gfield_6c;
              iVar12 = gfx->design_w;
              iVar3 = gfx->len(std::string("DEL  END"),1);
              pgVar8 = param_1;
              drawskewpoly_left(self,param_1,(iVar12 + -0x23) - iVar3,iVar2 + 0x14a,iVar12 + 0x1e,
                                iVar2 * 2 + 0x14a);
              iVar2 = gc->field_5744;
              if (iVar2 < 0x1b) {
                iVar2 = iVar2 * 0x1a;
                if (help->glow_counter % 0x20 < 0x11) {
                  drawbox(self,param_1,iVar2 + 0x1e,0x14a,iVar2 + 0x34,0x163,6,2);
                  iVar2 = gc->field_5428;
                }
                else {
                  drawbox(self,param_1,iVar2 + 0x1c,0x148,iVar2 + 0x36,0x165,6,2);
                  iVar2 = gc->field_5428;
                }
                gc->field_5424 = iVar2;
                return;
              }
              if (iVar2 == 0x1b) {
                if (help->glow_counter % 0x20 < 0x11) {
                  drawbox(self,param_1,0x271,0x168,0x2ad,0x181,6,2);
                  iVar2 = gc->field_5428;
                }
                else {
                  drawbox(self,param_1,0x26f,0x166,0x2af,0x183,6,2);
                  iVar2 = gc->field_5428;
                }
                gc->field_5424 = iVar2;
                return;
              }
              if (iVar2 == 0x1c) {
                if (help->glow_counter % 0x20 < 0x11) {
                  drawbox(self,param_1,0x2b5,0x168,0x2f1,0x181,6,2);
                  iVar2 = gc->field_5428;
                }
                else {
                  drawbox(self,param_1,0x2b3,0x166,0x2f3,0x183,6,2);
                  iVar2 = gc->field_5428;
                }
                gc->field_5424 = iVar2;
                return;
              }
              iVar2 = gc->field_5428;
              gc->field_5424 = iVar2;
              return;
            }
            iVar2 = gfx->design_w;
            iVar12 = gfx->gfield_6c;
            iVar3 = gfx->len((gc->levelnames[0]),1);
            drawskewpoly_center_button
                      (self,param_1,((iVar2 - iVar3) + -0x14) - gfx->gfield_144,0,
                       iVar2 + 0x1e,iVar12,-1);
            iVar2 = gfx->len(std::string("CHANGE TO FULLSCREEN"),1);
            gc->cursector = iVar2 / 2 + 0x14;
            iVar3 = gfx->center_x;
            iVar5 = gc->cursector;
            highlight = 0;
            iVar2 = gc->menu_row * 0x28 + 0x6b;
            iVar6 = iVar3 - iVar5;
            iVar12 = gc->menu_row * 0x28 + 0x6b + gfx->gfield_6c;
            drawskewpoly_center_button(self,param_1,iVar6,iVar2,iVar3 + iVar5,iVar12,highlight);
            iVar2 = gc->field_5428;
            gc->field_5424 = iVar2;
            return;
          }
          iVar2 = gfx->design_w;
          iVar12 = gfx->gfield_6c;
          iVar3 = gfx->len((gc->levelnames[0]),1);
          drawskewpoly_center_button
                    (self,param_1,((iVar2 - iVar3) + -0x14) - gfx->gfield_144,0,
                     iVar2 + 0x1e,iVar12,-1);
        }
      }
    }
    iVar2 = gc->field_5428;
    gc->field_5424 = iVar2;
    return;
  }
  if (iVar12 < 0) {
    gc->field_5424 = iVar2;
    return;
  }
  if (0 < gc->special_screen) {
    drawskewpoly_left(self,param_1,0,gfx->gfield_d0 + -5,gfx->design_w,
                      gfx->gfield_d4 + gfx->gfield_6c);
    if (0x3b < gc->_p_5520[0]) {
      iVar2 = gfx->len((gc->levelnames[5]),1);
      gc->cursector = iVar2 / 2 + 0x14;
      iVar3 = gfx->center_x;
      iVar5 = gc->cursector;
      highlight = -1;
      iVar12 = gfx->gfield_6c + gfx->gfield_dc;
      iVar6 = iVar3 - iVar5;
      iVar2 = gfx->gfield_dc + -5;
      drawskewpoly_center_button(self,param_1,iVar6,iVar2,iVar3 + iVar5,iVar12,highlight);
      iVar2 = gc->field_5428;
      gc->field_5424 = iVar2;
      return;
    }
    iVar2 = gc->field_5428;
    gc->field_5424 = iVar2;
    return;
  }
#ifndef PLAYAGON_PLAYDATE   /* no high-scores key on Playdate: no hint plate */
  if (gc->arcademode == (char)0x0) {
    iVar2 = gc->_pg1[1];
    iVar12 = gfx->gfield_6c;
    iVar3 = gc->field_5544;
    iVar5 = gfx->len((gc->levelnames[11]),1);
    pgVar8 = param_1;
    drawskewpoly_center_button
              (self,param_1,-gfx->_pad0a[60],
               gc->_pg1[1] * -0xf + (-5 - gc->field_5544),
               iVar5 + gfx->gfield_130 + 0x14 + gfx->gfield_144,
               iVar2 * -0xf + (iVar12 - iVar3),-1);
    iVar12 = gc->curstage;
  }
#else
  iVar12 = gc->curstage;   /* the guarded block reloaded this for the check below */
#endif
  if (iVar12 == 1) {
    gfx->field_29fc = (char)0x1;
  }
  drawskewpoly_left(self,param_1,
                    gc->_pg1[1] * gfx->_pad0a[90] +
                    (((gfx->design_w - gfx->gfield_f8) - gfx->_pad0a[362]) -
                    gfx->_pad0a[35]),gfx->gfield_e0 - gfx->_pad0a[35],
                    gfx->design_w,gfx->gfield_e0 + gfx->gfield_6c);
  local_5c = ((gc->current_time / 0x3c) * 0x3c) / 0x3c;
  (gc->str_108) = ofToString(((gc->current_time / 0x3c) * 0x3c) / 0x3c);
  drawskewpoly_left(self,param_1,
                    gc->_pg1[1] * gfx->_pad0a[90] +
                    ((((gfx->design_w - gfx->gfield_104) - gfx->_pad0a[119]) -
                     gfx->_pad0a[35]) -
                    (int)(long)(gc->str_108).length() * gfx->gfield_c0
                    ),gfx->gfield_e0 - gfx->_pad0a[35],gfx->design_w,
                    gfx->gfield_e0 + gfx->gfield_d8);
  if ((gc->arcademode == (char)0x0) || (gc->field_5748 < 0)) {
    iVar2 = gfx->gfield_e8;
    iVar12 = gfx->design_w;
    iVar3 = gfx->_pad0a[35];
    // besttimes[] via the member (see the layout note at the top-left HUD box).
    if (gc->current_time ==
        gc->besttimes[gc->curstage + (gc->hyperflag != (char)0x0 ? 3 : 0)]) {
      drawskewpoly_left(self,param_1,
                        gc->_pg1[1] * 0x3c +
                        (((iVar12 - gfx->gfield_f8) - gfx->_pad0a[330]) - iVar3),
                        iVar2 - iVar3,iVar12,iVar2 + gfx->gfield_6c);
    }
    else {
      drawskewpoly_left(self,param_1,
                        gc->_pg1[1] * 0x3c +
                        (((iVar12 - gfx->gfield_f8) - gfx->_pad0a[330]) - iVar3),
                        iVar2 - iVar3,iVar12,iVar2 + gfx->gfield_6c);
      // Box width tracks the BEST time's digit count (binary 0x437080 reads
      // besttimes[curstage + hyper*3] into the ofToString) — a Ghidra misread
      // had current_time here, so the box came out sized for the LAST run's
      // digits and a longer best overflowed it.
      local_5c = ((gc->besttimes[gc->curstage + (gc->hyperflag != (char)0x0 ? 3 : 0)]
                   / 0x3c) * 0x3c) / 0x3c;
      (gc->str_108) = ofToString(local_5c);
      drawskewpoly_left(self,param_1,
                        gc->_pg1[1] * gfx->_pad0a[90] +
                        ((((gfx->design_w - gfx->gfield_104) - gfx->_pad0a[89]
                          ) - gfx->_pad0a[35]) -
                        (int)(long)(gc->str_108).length() *
                        gfx->gfield_c0),
                        gfx->gfield_e8 - gfx->_pad0a[35],gfx->design_w,
                        gfx->gfield_e8 + gfx->gfield_d8);
    }
  }
  else {
    drawskewpoly_left(self,param_1,
                      (gfx->design_w - gfx->gfield_f8) + -0x131 +
                      gc->_pg1[1] * 0x3c,
                      gfx->gfield_e8 - gfx->_pad0a[35],gfx->design_w,
                      gfx->gfield_e8 + gfx->gfield_6c);
  }
  drawskewpoly_left(self,param_1,gc->_pg1[1] * -0x3c,
                    gfx->gfield_e0 - gfx->_pad0a[35],
                    (gfx->_pad0a[370] + gfx->gfield_f8) -
                    gfx->_pad0a[90] * gc->_pg1[1],gfx->gfield_e4);
  if (gc->arcademode == (char)0x0) {
    iVar2 = gc->cur_stage_num;
    if (5 < iVar2) {
      iVar2 = gfx->_pad0a[35];
    }
    drawlevel(self,param_1,
              ((gc->cursector + gc->field_118 + gfx->_pad0a[103]) -
              gc->_pg1[1] * gfx->_pad0a[90]) + gfx->gfield_fc +
              gfx->gfield_11c + gfx->gfield_120,gfx->gfield_f0,iVar2,
              gc->scene_rotation,gfx->gfield_f4);
    iVar2 = gfx->len((gc->levelnames[6]),1);
    gc->cursector = iVar2 / 2 + 0x14;
    drawskewpoly_center(self,param_1,gfx->center_x - gc->cursector,
                        ((gfx->design_h - gfx->gfield_6c) -
                        gfx->gfield_100) + gc->_pg1[1] * 0xf,
                        gfx->center_x + gc->cursector,
                        gfx->design_h + gc->_pg1[1] * 0xf,1);
  }
  else {
    drawskewpoly_left(self,param_1,gc->_pg1[1] * -0x3c,gfx->gfield_e0 + -0x4b,
                      gc->_pg1[1] * -0x3c + 0x1b8 + gfx->gfield_f8,
                      gfx->gfield_e0 + -0x14);
    if (-1 < gc->field_5748) {
      drawskewpoly_left(self,param_1,-0x1e,0x145,gfx->design_w + 0x1e,
                        gfx->gfield_6c + 0x14a);
      iVar2 = gfx->gfield_6c;
      iVar12 = gfx->design_w;
      iVar3 = gfx->len(std::string("DEL  END"),1);
      pgVar8 = param_1;
      drawskewpoly_left(self,param_1,(iVar12 + -0x23) - iVar3,iVar2 + 0x14a,iVar12 + 0x1e,
                        iVar2 * 2 + 0x14a);
      iVar2 = gc->field_5744;
      if (iVar2 < 0x1b) {
        iVar2 = iVar2 * 0x1a;
        if (help->glow_counter % 0x20 < 0x11) {
          drawbox(self,param_1,iVar2 + 0x1e,0x14a,iVar2 + 0x34,0x163,6,2);
        }
        else {
          drawbox(self,param_1,iVar2 + 0x1c,0x148,iVar2 + 0x36,0x165,6,2);
        }
      }
      else if (iVar2 == 0x1b) {
        if (help->glow_counter % 0x20 < 0x11) {
          drawbox(self,param_1,0x271,0x168,0x2ad,0x181,6,2);
        }
        else {
          drawbox(self,param_1,0x26f,0x166,0x2af,0x183,6,2);
        }
      }
      else if (iVar2 == 0x1c) {
        if (help->glow_counter % 0x20 < 0x11) {
          drawbox(self,param_1,0x2b5,0x168,0x2f1,0x181,6,2);
        }
        else {
          drawbox(self,param_1,0x2b3,0x166,0x2f3,0x183,6,2);
        }
      }
    }
    if ((gc->arcademode == (char)0x0) || (gc->field_5748 < 0)) {
      iVar2 = gfx->len((gc->levelnames[6]),1);
      gc->cursector = iVar2 / 2 + 0x14;
      drawskewpoly_center(self,param_1,gfx->center_x - gc->cursector,
      ((gfx->design_h - gfx->gfield_6c) -
      gfx->gfield_100) + gc->_pg1[1] * 0xf,
      gfx->center_x + gc->cursector,
      gfx->design_h + gc->_pg1[1] * 0xf,1);
    }
    else {
      drawskewpoly_center(self,param_1,gfx->center_x + -0x96,
      gfx->design_h + -0x5f + gc->_pg1[1] * 0xf,
      gfx->center_x + 0x96,
      gfx->design_h + -0x23 + gc->_pg1[1] * 0xf,1);
    }
  }
  gfx->field_29fc = (char)0x0;
  iVar2 = gfx->len((gc->levelnames[2]),1);
  gc->cursector = iVar2 + gfx->_pad0a[40];
  drawskewpoly_center_button
            (self,param_1,
             ((gfx->design_w - gc->cursector) - gfx->gfield_144) -
             gfx->gfield_178,gc->_pg1[1] * -0xf,gfx->design_w + 0x28,
             gfx->gfield_6c + gc->_pg1[1] * -0xf,-1);
  iVar2 = gc->field_5428;
  gc->field_5424 = iVar2;
  return;
}

void gameclass::drawgui_shapes(graphicsclass &param_1, helpclass &param_2) {
    gameclass_drawgui_shapes_impl((char *)(this), (char *)(&param_1), (char *)(&param_2));
}
