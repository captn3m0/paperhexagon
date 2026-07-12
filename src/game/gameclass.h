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

#include <string>

class musicclass;
class graphicsclass;
class helpclass;

class gameclass {
public:
    char _p0[0x8];
    union {                               // 0x8
        int    state8;
        double pts8[1];                   // geometry buffer base (indexed dynamically)
    };
    char _p1a[0xe4 - 0x10];
    int  start_pulse;                     // 0xe4  (start() sets 50)
    char _p1b[0xf0 - 0xe8];
    int  start_camera;                    // 0xf0  (start() sets 320)
    char _p1c[0xfc - 0xf4];
    int  start_divisor;                   // 0xfc  (180 / this)
    char _p1d0[0x2860 - 0x100];
    int  enemy_count;                     // 0x2860
    int  next_level_time;                 // 0x2864
    int  wave_delay;                      // 0x2868
    int  waves_generated;                 // 0x286c
    char _p1d1[0x2874 - 0x2870];
    int  wave_kind_flag;                  // 0x2874
    char _p1d2[0x2884 - 0x2878];
    int  start_val_a;                     // 0x2884
    int  start_val_b;                     // 0x2888
    char _p1e[0x2898 - 0x288c];
    int  check_collisions_flag;           // 0x2898  (start() sets 1)
    char _p1f[0x28a0 - 0x289c];
    int  besttimes[6];                    // 0x28a0
    int  current_time;                    // 0x28b8
    char _pa[0x28c8 - 0x28bc];
    int  damage_flash_timer;              // 0x28c8
    int  levelup_flag;                    // 0x28cc  (levelup sets 90)
    int  pulse_decay_timer;               // 0x28d0
    int  cur_stage_num;                   // 0x28d4  (levelup sets the stage)
    char _pb[0x28e4 - 0x28d8];
    int  wave_pattern_seed;               // 0x28e4
    char _pc[0x5388 - 0x28e8];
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
    char _pd2[0x53bc - 0x53b8];
    int  curstage;                        // 0x53bc
    int  rotation;                        // 0x53c0
    char _pe[0x53c8 - 0x53c4];
    int  compl_a[3];                      // 0x53c8, 0x53cc, 0x53d0
    char _pf[0x53e0 - 0x53d4];
    int  compl_b[3];                      // 0x53e0, 0x53e4, 0x53e8
    char _pg[0x5410 - 0x53ec];
    char hyperflag;                       // 0x5410
    char _ph[0x5430 - 0x5411];
    int  levelthresh[6];                  // 0x5430..0x5444 (per-stage time
                                          // thresholds; declared at true size —
                                          // [1]-array dynamic indexing is UB
                                          // host g++ may exploit, see PTS8)
    char _pi[0x5448 - 0x5448];
    int  bar_start;                       // 0x5448
    int  bar_end;                         // 0x544c
    int  bar_cur;                         // 0x5450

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

#endif  // PLAYAGON_GAMECLASS_H
