// Reconstructed declaration of Super Hexagon's `gameclass`.
//
// Field offsets come from the disassembly (cross-checked against ../SuperHexagonRE).
// Members are placed with explicit padding (offset arithmetic in the array sizes)
// so each lands at its exact offset; the harness diff catches mistakes. Arrays
// declared [1] are indexed dynamically well past their nominal size (codegen only
// depends on base offset + index). No vtable modelled yet.
//
// IMPORTANT (see README "Matching lessons"): match whole translation units
// together — GCC derives caller stack realignment from the *real* same-TU callee.
#ifndef PLAYAGON_GAMECLASS_H
#define PLAYAGON_GAMECLASS_H

#include <cstddef>
#include <string>
#include <vector>
#include "ofxXmlSettings.h"
#include "scoreclass.h"
#include "enemyclass.h"

class musicclass;
class graphicsclass;
class helpclass;

class gameclass {
public:
    int _p0[(0x8)/4];
    union {                               // 0x8
        struct {
            int state8;                   // 0x8
            int soundenabled;             // 0xc
        };
        double pts8[1];                   // geometry buffer base (indexed dynamically)
    };
    char _p_10[0x14 - 0x10];              // 0x10
    char fullscreen;                      // 0x14
    char _p_15[7];
    int field_1c;
    int field_20;
    char _p_24[1];
    char assigned[8];                     // 0x25  per-control "bound" flags (0x2a unused)
    char field_2d;
    char _p_2e[2];
    int field_30;
    unsigned char field_34;               // 0x34
    char _p_35[0x38 - 0x35];              // 0x35
    int  field_38;                        // 0x38
    char _p_3c[0x40 - 0x3c];              // 0x3c
    std::string controlnames[7];          // 0x40  up,down,left,right,confirm,back,scores
    int  joyidx[7];                       // 0x78  parsed joypad indices (same order)
    int  profile;                         // 0x94
    char usejoypad;                       // 0x98
    char field_99;
    char _p_9a[2];
    int field_9c;
    int field_a0;
    int field_a4;
    char field_a8;
    char field_a9;
    char _p_aa[2];
    int field_ac;
    std::string str_b0;                   // 0xb0
    int _p_b8[(0xc8 - 0xb8)/4];              // 0xb8
    int  field_c8;                        // 0xc8  (secretending/visualeffects timer)
    char _p_cc[0xd0 - 0xcc];              // 0xcc
    std::string str_d0;                   // 0xd0
    char field_d8;
    char _p_d9[7];
    int field_e0;
    int  start_pulse;                     // 0xe4  (start() sets 50)
    char _p1b[0xec - 0xe8];               // 0xe8
    int  field_ec;                        // 0xec
    int  start_camera;                    // 0xf0  (start() sets 320)
    int _p1c[(0xfc - 0xf4)/4];
    int  start_divisor;                   // 0xfc  (180 / this)
    int _p_100[(0x108 - 0x100)/4];           // 0x100
    std::string str_108;                  // 0x108
    int _p_110[(0x114 - 0x110)/4];           // 0x110
    int  field_114;                       // 0x114
    int  field_118;                       // 0x118
    int _p_11c[(0x120 - 0x11c)/4];           // 0x11c
    int  field_120;                       // 0x120
    int  field_124;                       // 0x124
    int _p_128[(0x12c - 0x128)/4];           // 0x128
    int  field_12c;                       // 0x12c
    int  field_130;                       // 0x130
    int  field_134;                       // 0x134
    double field_138;                     // 0x138
    int  field_140;                       // 0x140
    int _p_144[(0x14c - 0x144)/4];           // 0x144
    int  field_14c;                       // 0x14c
    enemyclass enemies[500];              // 0x150  (stride 0x14 -> 0x2860)
    int  enemy_count;                     // 0x2860
    int  next_level_time;                 // 0x2864
    int  wave_delay;                      // 0x2868
    int  waves_generated;                 // 0x286c
    int _p1d1[(0x2874 - 0x2870)/4];
    int  wave_kind_flag;                  // 0x2874
    int  field_2878;                      // 0x2878
    int _p1d2[(0x2884 - 0x287c)/4];          // 0x287c
    int  start_val_a;                     // 0x2884
    int  start_val_b;                     // 0x2888
    int _p1e[(0x2890 - 0x288c)/4];           // 0x288c
    int  field_2890;                      // 0x2890
    int  field_2894;                      // 0x2894
    int  check_collisions_flag;           // 0x2898  (start() sets 1)
    int _p1f[(0x28a0 - 0x289c)/4];
    int  besttimes[6];                    // 0x28a0
    int  current_time;                    // 0x28b8
    int  field_28bc;                      // 0x28bc
    int  field_28c0;                      // 0x28c0
    int _pa[(0x28c8 - 0x28c4)/4];            // 0x28c4
    int  damage_flash_timer;              // 0x28c8
    int  levelup_flag;                    // 0x28cc  (levelup sets 90)
    int  pulse_decay_timer;               // 0x28d0
    int  cur_stage_num;                   // 0x28d4  (levelup sets the stage)
    int  field_28d8;                      // 0x28d8
    int  field_28dc;                      // 0x28dc
    char _pb[0x28e4 - 0x28e0];            // 0x28e0
    int  wave_pattern_seed;               // 0x28e4
    unsigned long _pc0[(0x2928 - 0x28e8)/8];           // 0x28e8
    double geom_x[300];                   // 0x2928  transformed vertex X buffer
    double geom_y[300];                   // 0x3288  transformed vertex Y buffer
    double geom_z[300];                   // 0x3be8  transformed vertex Z buffer
    int    lastflags[300];                // 0x4548  per-vertex "last" flag (setpoint)
    int    screenx[300];                  // 0x49f8  transformscene: per-point screen-space x
    int    screeny[300];                  // 0x4ea8  transformscene: per-point screen-space y
    double field_5358;                    // 0x5358  projection scratch
    double field_5360;                    // 0x5360  camz / -fov
    int    field_5368;                    // 0x5368
    int    field_536c;                    // 0x536c
    double field_5370;                    // 0x5370
    double field_5378;                    // 0x5378
    double field_5380;                    // 0x5380
    int  seekangle_cur;                   // 0x5388
    int  visual_override_value;           // 0x538c
    int  visual_pulse_state;              // 0x5390
    int  visual_pulse_value;              // 0x5394
    int  visual_pulse_trigger;            // 0x5398
    int  visual_sweep_state;              // 0x539c
    int  visual_sweep_value;              // 0x53a0
    int  visual_sweep_timer;              // 0x53a4
    int  rotation_effect_state;           // 0x53a8
    int  rotation_effect_timer;           // 0x53ac
    int  stage_transition_state;          // 0x53b0
    int  pulse_cooldown;                  // 0x53b4
    int _pd2[(0x53bc - 0x53b8)/4];
    int  curstage;                        // 0x53bc
    int  rotation;                        // 0x53c0
    int _pe[(0x53c8 - 0x53c4)/4];
    int  compl_a[3];                      // 0x53c8, 0x53cc, 0x53d0
    char _pf[0x53e0 - 0x53d4];
    int  compl_b[3];                      // 0x53e0, 0x53e4, 0x53e8
    char _pg[0x53f8 - 0x53ec];            // 0x53ec
    int  field_53f8;                      // 0x53f8  (-1-menu sub-state)
    int _pg1[(0x5404 - 0x53fc)/4];           // 0x53fc
    int  field_5404;                      // 0x5404
    int  field_5408;                      // 0x5408
    int  field_540c;                      // 0x540c
    char hyperflag;                       // 0x5410
    char _ph[0x5414 - 0x5411];            // 0x5411
    int  field_5414;                      // 0x5414
    int  field_5418;                      // 0x5418  wave render bases
    int  field_541c;                      // 0x541c
    int  field_5420;                      // 0x5420
    int  field_5424;                      // 0x5424
    int  field_5428;                      // 0x5428
    int  field_542c;                      // 0x542c
    int  levelthresh[6];                  // 0x5430..0x5444 (per-stage time
                                          // thresholds; declared at true size —
                                          // [1]-array dynamic indexing is UB
                                          // host g++ may exploit, see PTS8)
    char _pi[0x5448 - 0x5448];
    int  bar_start;                       // 0x5448
    int  bar_end;                         // 0x544c
    int  bar_cur;                         // 0x5450
    char _p_5454[0x5458 - 0x5454];
    std::string levelnames[20];           // 0x5458  level/menu name strings
    int _p_54f8[(0x54fc - 0x54f8)/4];
    int  graphicsmode;                    // 0x54fc  (initfov: mode select)
    int  camdepth;                        // 0x5500  (initfov: camera depth)
    int _p_5504[(0x5508 - 0x5504)/4];
    int  field_5508;                      // 0x5508  (initfov mode-6 factor)
    char field_550c;                      // 0x550c  (initfov mode-6 flag)
    char field_550d;
    char _p_550e[2];
    int field_5510;
    int field_5514;
    int  tutorialflag;                    // 0x5518  (VARIABLES:tutorialflag)
    int  field_551c;                      // 0x551c
    int _p_5520[(0x5524 - 0x5520)/4];        // 0x5520
    int  field_5524;                      // 0x5524
    int _p_5528[(0x5530 - 0x5528)/4];
    double field_5530;                    // 0x5530
    int field_5538;
    char field_553c;
    char _p_553d[3];
    int field_5540;
    int field_5544;
    char _p_5548[8];
    std::vector<std::string> credits;     // 0x5550  credits list
    int  field_5568;                      // 0x5568
    unsigned char field_556c;             // 0x556c
    char _p_556d[0x5570 - 0x556d];
    int  field_5570;                      // 0x5570
    int  field_5574;                      // 0x5574
    int  field_5578;                      // 0x5578
    int  field_557c;                      // 0x557c
    int  field_5580;                      // 0x5580
    char _p_5584[0x5588 - 0x5584];
    double projsx;                        // 0x5588  (initfov projection scale)
    double projsy;                        // 0x5590
    char field_5598;
    char _p_5599[3];
    int field_559c;
    int field_55a0;
    int field_55a4;
    int field_55a8;
    int field_55ac;
    int  field_55b0;                      // 0x55b0
    int  field_55b4;                      // 0x55b4
    int _p_55b8[(0x55bc - 0x55b8)/4];
    int  field_55bc;                      // 0x55bc
    std::string arcadenames[30];          // 0x55c0  arcade leaderboard names
    int  arcadetimes[6][5];               // 0x56b0  (row stride 0x14 -> 0x5728)
    int  arcade_besttimes[6];             // 0x5728
    char arcademode;                      // 0x5740
    char _p_5741[0x5744 - 0x5741];
    int  field_5744;                      // 0x5744
    int  field_5748;                      // 0x5748
    int  field_574c;                      // 0x574c
    std::string field_5750;               // 0x5750
    int _p_5758[(0x5760 - 0x5758)/4];
    scoreclass sc;                        // 0x5760  (embedded scoreclass, 0x4160)
    std::vector<double> sintable;         // 0x98c0  per-degree sin table
    std::vector<double> costable;         // 0x98d8  per-degree cos table
    ofxXmlSettings xml98f0;               // 0x98f0
    ofxXmlSettings xml9978;               // 0x9978
    ofxXmlSettings xml9a00;               // 0x9a00
    std::string field_9a88;               // 0x9a88
    char flag_9a90;                       // 0x9a90
    char _p_9a91[0xc1a4 - 0x9a91];        // (interior offsets named as files convert)
    int  field_c1a4;                      // 0xc1a4
    int  field_c1a8;                      // 0xc1a8
    int field_c1ac;
    char field_c1b0;
    char _p_c1b1[3];
    int field_c1b4;
    int field_c1b8;
    char _p_c1bc[4];

    int   converttohundreth(int n);
    void  updatestate(musicclass&);
    void  start(musicclass&);
    void  initfov();
    void  doscorereport();
    void  nullotisrotate();
    int   completedstages();
    int   lastunlocked();
    void  switchtoarcademode();
    std::string getlevel(int rank);
    std::string rankuptime(int rank);
    int   getnextlevelatrank(int rank);
    void  getnextlevelnum();
    int   getnextlevel_split();
    int   getnextlevel_seconds();
    void  setrank(int);
    void  secretending(graphicsclass&, musicclass&);
    void  restart();
    void  restarthyper();
    void  changetostage(int, graphicsclass&, musicclass&);
    void  stageselect();
    void  setbesttime(int t);
    int   getbesttime_stage();
    void  checkhighscore();
    std::string stagename(int);
    int   sec(int n);
    void  levelup(int stage);
    float barprogress();
    void  generatewave(int);
    void  translatepoint(int i, double dx, double dy, double dz);
    void  setpoint(int i, double d1, double d2, double d3, int last);
    void  drawgui3dquad(graphicsclass&, double, double, double, double,
                        double, double, double, double, int);
    void  drawrealline(graphicsclass&, int, int, int, int, int, int, int, int, int);
    void  drawlevel(graphicsclass&, int, int, int, int, int);
    void  drawguipoly(graphicsclass&, int, int, int, int, int, int, int, int);
    void  drawline(graphicsclass&, int, int, int, int, int);
    void  addenemy(int, int, int, int);
    void  clearenemies();
    void  resetwaves();
    void  updatevisualeffects(helpclass&);
    void  seekangle(int target);
    void  otisrotate();
    void  drawleftbutton(graphicsclass&, int, int, bool);
    void  drawrightbutton(graphicsclass&, int, int, bool);
    void  drawbox(graphicsclass&, int, int, int, int, int, int);
    void  rotatepointx(int i, int a);
    void  rotatepointy(int i, int a);
    void  rotatepointz(int i, int a);
    void  transformscene(graphicsclass&);
    void  drawskewpoly_left(graphicsclass&, int, int, int, int);
    void  drawskewpoly_left_border(graphicsclass&, int, int, int, int);
    void  drawskewpoly_right(graphicsclass&, int, int, int, int);
    void  drawskewpoly_right_border(graphicsclass&, int, int, int, int);
    void  drawskewpoly_center(graphicsclass&, int, int, int, int, int);
    void  drawskewpoly_center_button(graphicsclass&, int, int, int, int, int);
    void  drawskewpoly_center_border(graphicsclass&, int, int, int, int, int);
    void  cleanup();
    void  initcredits();
    gameclass();
    ~gameclass();
    void  drawgui_shapes(graphicsclass&, helpclass&);
    void  drawgui_text(graphicsclass&, helpclass&);
    void  winlevel();
    void  switchtonormalmode();
    std::string converttotimer(int t, helpclass&);
    std::string getcurrent(helpclass&);
    std::string getbest(helpclass&);
    std::string getbestmenu(int stage, helpclass&);
    std::string getnextlevel(helpclass&);
    void  gotourl(std::string url);
    void  savescore();
    int   readgamescores();
    void  writegamescores();
    int   readarcadescores();
    void  writearcadescores();
    int   readsettings();
    void  writesettings();
    void  loadgamescores();
    void  loadarcadescores();
    void  savesettings();
    void  savearcadescores();
    void  assigncontrol(int which, std::string val);
    void  process_customjoypad(int);
    void  clearscore();
    std::string getcontrolname(std::string code);
};

// layout proof
static_assert(offsetof(gameclass, soundenabled)    == 0xc,    "soundenabled");
static_assert(offsetof(gameclass, fullscreen)      == 0x14,   "fullscreen");
static_assert(offsetof(gameclass, assigned)        == 0x25,   "assigned");
static_assert(offsetof(gameclass, controlnames)    == 0x40,   "controlnames");
static_assert(offsetof(gameclass, joyidx)          == 0x78,   "joyidx");
static_assert(offsetof(gameclass, profile)         == 0x94,   "profile");
static_assert(offsetof(gameclass, usejoypad)       == 0x98,   "usejoypad");
static_assert(offsetof(gameclass, str_b0)          == 0xb0,   "str_b0");
static_assert(offsetof(gameclass, str_d0)          == 0xd0,   "str_d0");
static_assert(offsetof(gameclass, str_108)         == 0x108,  "str_108");
static_assert(offsetof(gameclass, tutorialflag)    == 0x5518, "tutorialflag");
static_assert(offsetof(gameclass, arcadetimes)     == 0x56b0, "arcadetimes");
static_assert(offsetof(gameclass, arcademode)      == 0x5740, "arcademode");
static_assert(offsetof(gameclass, enemies)         == 0x150,  "enemies");
static_assert(sizeof(enemyclass) == 0x14, "enemyclass size");
static_assert(offsetof(gameclass, geom_x)          == 0x2928, "geom_x");
static_assert(offsetof(gameclass, geom_y)          == 0x3288, "geom_y");
static_assert(offsetof(gameclass, geom_z)          == 0x3be8, "geom_z");
static_assert(offsetof(gameclass, lastflags)       == 0x4548, "lastflags");
static_assert(offsetof(gameclass, field_5414)      == 0x5414, "field_5414");
static_assert(offsetof(gameclass, levelnames)      == 0x5458, "levelnames");
static_assert(offsetof(gameclass, graphicsmode)    == 0x54fc, "graphicsmode");
static_assert(offsetof(gameclass, camdepth)        == 0x5500, "camdepth");
static_assert(offsetof(gameclass, credits)         == 0x5550, "credits");
static_assert(offsetof(gameclass, projsx)          == 0x5588, "projsx");
static_assert(offsetof(gameclass, arcadenames)     == 0x55c0, "arcadenames");
static_assert(offsetof(gameclass, arcade_besttimes)== 0x5728, "arcade_besttimes");
static_assert(offsetof(gameclass, field_5750)      == 0x5750, "field_5750");
static_assert(offsetof(gameclass, sc)              == 0x5760, "sc");
static_assert(offsetof(gameclass, sintable)        == 0x98c0, "sintable");
static_assert(offsetof(gameclass, costable)        == 0x98d8, "costable");
static_assert(offsetof(gameclass, xml98f0)         == 0x98f0, "xml98f0");
static_assert(offsetof(gameclass, xml9978)         == 0x9978, "xml9978");
static_assert(offsetof(gameclass, xml9a00)         == 0x9a00, "xml9a00");
static_assert(offsetof(gameclass, field_9a88)      == 0x9a88, "field_9a88");
static_assert(offsetof(gameclass, field_c1a4)      == 0xc1a4, "field_c1a4");
static_assert(sizeof(gameclass) == 0xc1c0, "gameclass size");

#endif  // PLAYAGON_GAMECLASS_H
