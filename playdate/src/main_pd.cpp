/* Super Hexagon (playagon) — Playdate driver for the relinked clean/ game.
 *
 * This replaces the hand-transcribed seed loop (src/main.c, kept for
 * reference): the actual game — waves, levels, collision, palette, HUD — is
 * clean/src/game compiled UNMODIFIED against the mini-oF shim in ../shim.
 * (playdate/ now lives inside clean/, so that is ../../src/game and ../shim.)
 * This file owns what openFrameworks' app runner owned on the desktop:
 *
 *   - the update callback: button/crank -> synthesized oF key events (crank
 *     degrees are consumed per LOGIC TICK for fine steering),
 *     fixed 60Hz logic ticks (the game is one-tick-per-frame at 60fps),
 *   - frame flow: superhex::draw() fills the shim's batch, which rasterizes
 *     into an 8-bit framebuffer; pdof_present() dithers it onto the LCD and
 *     pd->graphics text goes on top. (SDL is no longer in the frame path —
 *     its software rasterizer was the device bottleneck.)
 *   - Playdate policy: no settings screen (the system menu owns volume), no
 *     username entry, no arcade mode; credits are restored (initcredits was
 *     a desktop scope-cut and the credits page crashes on the empty vector).
 */

/* pd_api.h declares eventHandler without an extern "C" guard, so in a C++ TU
 * the declaration (and thus our definition) would get name-mangled and the
 * simulator's dlsym("eventHandler") would miss it. Rename the header's
 * declaration out of the way and define the real, unmangled one below. */
#define eventHandler eventHandler_cpp_decl_unused
#include <math.h>
#include "pd_api.h"
#undef eventHandler

#include "ofMain.h"
#include "pdof.h"
#include "superhex.h"

#include <new>
#include <cstdlib>

#ifndef TARGET_SIMULATOR   /* device build (the sim build defines TARGET_SIMULATOR) */
/* Bare-metal C++ runtime glue. The SDK's setup.c already routes newlib's
 * _malloc_r/_realloc_r/_free_r to pd->system->realloc; what's left is running
 * the global constructors (std::string statics, the ios_base::Init instances
 * the game TUs' <iostream> includes emit, ...). link_map.ld collects
 * .init_array and provides the bounds. */
extern "C" void (*__init_array_start[])(void);
extern "C" void (*__init_array_end[])(void);
static void pd_run_ctors(void) {
    for (void (**p)(void) = __init_array_start; p < __init_array_end; ++p)
        (*p)();
}

/* Loose ends libstdc++/newlib expect from a hosted runtime: the atexit DSO
 * handle for static dtor registration, and the fini shim __libc_fini_array
 * jumps through (the device app never exits, both are inert). */
extern "C" {
void *__dso_handle __attribute__((visibility("hidden"))) = 0;
void _fini(void) {}
void _init(void) {}

/* Global-dtor registration is a device crash, not a nicety: the ctors
 * register far more than newlib's 32 built-in atexit slots, and slot 33
 * makes __register_exitproc grow its list on the HEAP — which the Playdate
 * device poisons with 0xAA (the simulator hands out zeroed pages, hiding
 * it). Crash log: pc in __register_exitproc, bfar 0xaaaaa2ae. The app can
 * never exit, so no dtor will ever run — refuse the registrations. */
int __aeabi_atexit(void *, void (*)(void *), void *) { return 0; }
int __cxa_atexit(void (*)(void *), void *, void *) { return 0; }
int atexit(void (*)(void)) { return 0; }
}
#endif

/* Kept exported: historical fork link target, and a stable symbol. */
extern "C" PlaydateAPI *pd;
PlaydateAPI *pd = NULL;

/* oF (GLUT) keycodes as superhex::generickeypoll reads them */
#define OFK_LEFT   356
#define OFK_UP     357
#define OFK_RIGHT  358
#define OFK_DOWN   359
#define OFK_RETURN 13
#define OFK_ESC    27

/* Crank steering, calibrated 1:1 — the player moves 7 degrees per held
 * logic tick in-run (gameclass rotate_speed), so consuming 7 crank degrees
 * per steer-tick makes a 180-degree crank turn a 180-degree player turn.
 * The accumulator holds a quarter-turn of backlog so fast flicks deliver
 * their full rotation across the following ticks. */
#define CRANK_DEG_PER_TICK 7.0f
#define CRANK_ACC_MAX      90.0f

/* corner FPS counter while device performance is being tuned */
#define PDOF_SHOW_FPS 1

static superhex *app;

static bool  vkey[512];
static float logic_acc_ms;
static unsigned last_ms;

/* Crank is the sole steering aid (the old system-menu "Absolute Crank" toggle
 * was removed). The crank's rotational DELTA drives the steering: each
 * CRANK_DEG_PER_TICK of accumulated crank motion emits one left/right tap, so
 * turning the crank rotates the player by a matching amount (1:1). A held crank
 * emits no taps and holds your position among the walls — the scene's own spin
 * (graphicsclass scene_rotation) is cosmetic and never moves you relative to the gaps
 * (collision reads start_val_a, the world angle, not the on-screen angle). All
 * steering goes through the normal input path (assigned[2]/[3] -> start_val_b ->
 * the collision-vetted start_val_a — see superhex_gamelogic.cpp). */
static float last_crank_angle_dbg;   /* harness oracle only, see pdof_debug_crank */
static float crank_acc;              /* crank backlog (deg accumulated, not yet
                                        drained into taps); file-scope so the
                                        crank-helper anchor can compensate it */

/* "Crank Helper" system-menu toggle: shows/hides the two orbiting scene-angle
 * markers (0 solid / 180 outlined) the shim draws during live level play.
 * The value is POLLED from the menu item every frame — callback-only tracking
 * left a stale "on" state behind whenever the callback's timing was missed
 * (first-launch toggle didn't take until re-toggled from the pause menu), and
 * a level-start read alone would miss mid-run toggles. Polling is safe in the
 * headless harness too: tests/hostpd.c's fake stores each item's creation
 * value, so the default (on) reads back correctly there. */
static PDMenuItem *crank_helper_item;
static int crank_helper_on = 1;   /* fallback if the item failed to create */

static void set_key(int code, bool down) {
    if (vkey[code] == down)
        return;
    vkey[code] = down;
    if (down)
        app->keyPressed(code);
    else
        app->keyReleased(code);
}

/* Playdate policy, applied after logic: bounce out of screens that make no
 * sense here. Menu 4 = settings (the system menu owns volume; the rest is
 * desktop config), menu 9 = username entry (no leaderboards). Arcade mode
 * stays off. Credits (menu 1) is still the same screen as the desktop, just
 * no longer reachable by cycling the title row — see credits_menu_item. */
static void apply_menu_policy(void) {
    int menu = app->_gc.menu_id;
    if (menu == 4 || menu == 9) {
        app->_gc.menu_id = 0;      /* back to the title menu */
        app->_gc.menu_row = 0;      /* row reset */
        app->_gc.await_key_release = 1;        /* swallow held keys until release */
    }
    /* Title cycles START GAME <-> CREDITS (the input layer skips the OPTIONS
     * row on Playdate); no row clamp, so CREDITS stays reachable. */
    app->_gc.arcademode = 0;
}

static int update(void *) {
    PDButtons cur = (PDButtons)0, pushed = (PDButtons)0;
    pd->system->getButtonState(&cur, &pushed, NULL);

    /* Accumulate the crank's rotational delta into a backlog (clamped to a
     * quarter-turn); the tick loop drains it into left/right taps at
     * CRANK_DEG_PER_TICK each, so a fast flick still delivers its full rotation
     * across the following ticks. */
    last_crank_angle_dbg = pd->system->getCrankAngle();   /* harness oracle only */
    float crank_change = pd->system->getCrankChange();

    /* First-launch username entry via the on-screen keyboard (a C port of
     * CoreLibs/keyboard.lua — see pdof.cpp). Shown once, when the name is still
     * the seeded default "PLAYER". While it's up it OWNS input and freezes the
     * game (the title/menu underneath stops advancing); on OK the entered name
     * is committed to gc.sc.username and persisted to settings.dat. */
    static bool kb_checked = false, kb_was_up = false;
    if (!kb_checked) {
        kb_checked = true;
        if (app->_gc.sc.username == "PLAYER")
            pdof_keyboard_show(app->_gc.sc.username.c_str());
    }
    if (pdof_keyboard_is_visible()) {
        pdof_keyboard_update((unsigned)cur, (unsigned)pushed, crank_change);
        pdof_begin_frame();
        app->draw();                  /* redraw the frozen frame underneath */
        pdof_present();
        pdof_flush_text();
        pdof_keyboard_draw();         /* overlay, on top of the dither */
        last_ms = pd->system->getCurrentTimeMilliseconds();  /* pause the game */
        logic_acc_ms = 0;             /* clock: no catch-up burst on resume */
        kb_was_up = true;
        return 1;
    }
    if (kb_was_up) {                  /* keyboard just finished closing */
        kb_was_up = false;
        if (pdof_keyboard_ok()) {
            std::string name = pdof_keyboard_text();
            if (!name.empty()) { app->_gc.sc.username = name; app->_gc.savesettings(); }
        }
    }

    crank_acc += crank_change;
    if (crank_acc >  CRANK_ACC_MAX) crank_acc =  CRANK_ACC_MAX;
    if (crank_acc < -CRANK_ACC_MAX) crank_acc = -CRANK_ACC_MAX;

    bool dleft  = (cur & kButtonLeft)  != 0;
    bool dright = (cur & kButtonRight) != 0;
    set_key(OFK_UP,     (cur & kButtonUp)   != 0);
    set_key(OFK_DOWN,   (cur & kButtonDown) != 0);
    set_key(OFK_RETURN, (cur & kButtonA)    != 0);
    set_key(OFK_ESC,    (cur & kButtonB)    != 0);

    /* fixed 60Hz logic on a 50Hz display */
    unsigned now = pd->system->getCurrentTimeMilliseconds();
    if (last_ms == 0)
        last_ms = now;
    logic_acc_ms += (float)(now - last_ms);
    last_ms = now;

    /* Logic must stay real-time even when rendering can't: catch up with up
     * to 6 ticks per display frame (a logic tick is cheap next to a render),
     * and KEEP the remaining debt — a cap-and-drop makes the game clock run
     * slow whenever the device drops frames. The debt cap only bounds the
     * burst after a long stall (menus/loads). Crank degrees are consumed
     * inside the tick loop so steering stays fine-grained at any FPS. */
    static unsigned last_steer_ms;
    static int last_steer_dir;
    int ticks = 0;
    while (logic_acc_ms >= 1000.0f / 60.0f && ticks < 6) {
        bool cl = false, cr = false;
        /* Drain one CRANK_DEG_PER_TICK of crank backlog into a single left or
         * right tap this tick. Direction: a positive crank change taps RIGHT —
         * swap the two branches below if it steers the wrong way on hardware. */
        if (crank_acc <= -CRANK_DEG_PER_TICK) { cl = true; crank_acc += CRANK_DEG_PER_TICK; }
        else if (crank_acc >= CRANK_DEG_PER_TICK) { cr = true; crank_acc -= CRANK_DEG_PER_TICK; }
        if (cl || cr) { last_steer_ms = now; last_steer_dir = cl ? -1 : 1; }
        set_key(OFK_LEFT,  dleft  || cl);
        set_key(OFK_RIGHT, dright || cr);
        app->update();
        apply_menu_policy();
        logic_acc_ms -= 1000.0f / 60.0f;
        ticks++;
    }
    if (ticks == 0) {               /* no tick this frame: still honour d-pad */
        set_key(OFK_LEFT,  dleft);
        set_key(OFK_RIGHT, dright);
    }
    if (logic_acc_ms > 250.0f)
        logic_acc_ms = 250.0f;

    /* The on-screen arrow buttons light from assigned[2]/[3], which crank
     * steering only pulses for single ticks — flickery. Latch the arrow of
     * the most recent crank direction for a beat so it reads as held. */
    if (last_steer_ms && now - last_steer_ms < 150)
        app->_gc.assigned[last_steer_dir < 0 ? 2 : 3] = 1;

    /* harness-only: PDOF_FORCE_PAL=<idx> applies graphicsclass::changepal(idx)
     * once (at frame 250) AND forces hyperflag, to eyeball the hyper invert
     * palettes + the 1-bit reversal below without reaching an unlocked hyper stage. */
    { static int fp_val = -2;
      if (fp_val == -2) { const char *e = getenv("PDOF_FORCE_PAL"); fp_val = e ? atoi(e) : -1; }
      static int fp_cnt = 0;
      if (fp_val >= 0 && ++fp_cnt == 250) app->_gfx.changepal(fp_val); }

    /* harness-only: PDOF_FORCE_SECRET=1 drops into the secret ending at frame 250. */
    { static int se_on = -2;
      if (se_on == -2) { const char *e = getenv("PDOF_FORCE_SECRET"); se_on = e ? atoi(e) : 0; }
      static int se_cnt = 0;
      if (se_on && ++se_cnt == 250) { app->_gc.special_screen = 3; app->_gc.secretending(app->_gfx, app->_music); } }

    /* Hyper colour-reversal on the 1-bit LCD: the palette inversions (changepal
     * 6/7 at 60s+ in hyper) push the background wedges brighter than the walls;
     * the tone mapper would normalise that away, so detect that luminance flip
     * and reverse the whole scene black<->white. Normal stages keep bg darker
     * than the walls, so this only fires on the reversal. */
    {
        bool inv = false, ending_bw = false;
        if (app->_gc.curstage >= 0) {
            const int *lr = app->_gfx.light_r, *lg = app->_gfx.light_g, *lb = app->_gfx.light_b;
            int bg   = (lr[0] * 299 + lg[0] * 587 + lb[0] * 114) / 1000;   // background wedge
            int wall = (lr[6] * 299 + lg[6] * 587 + lb[6] * 114) / 1000;   // wall
            if (app->_gc.curstage == 4) {
                /* Secret ending: raw B/W passthrough ONLY for the black/white
                 * palette (0x1e: near-black bg, bright walls). The color-cycle
                 * palettes keep the normal tone mapper — that's the palette
                 * rendering being validated. */
                ending_bw = bg < 40 && wall > 150;
            } else {
                inv = bg > wall + 24;                                      // hyper reversal
            }
            if (getenv("PDOF_DEBUG_INV")) {
                static int dc = 0;
                if ((++dc % 30) == 0)
                    pd->system->logToConsole("bg=%d wall=%d cs=%d -> inv=%d bw=%d",
                                             bg, wall, app->_gc.curstage, inv, ending_bw);
            }
        }
        pdof_set_invert(inv);
        pdof_set_ending(ending_bw);
    }

    /* Crank-helper markers: during a LIVE level run — stages 0..2 with the
     * run active (start_pulse==0) — INCLUDING the first-run tutorial (it
     * idles at the steer prompt with curstage=0/pulse=0; it's exactly where
     * crank guidance matters). Excludes the title (curstage -1), wheel (-2),
     * secret ending / GAME COMPLETE (curstage 4), and the death/results
     * panels (start_pulse > 0). Also hidden while the crank is DOCKED — they
     * are a crank reference, and d-pad players don't need them. The markers
     * orbit with the scene rotation. */
    {
        if (crank_helper_item)
            crank_helper_on = pd->system->getMenuItemValue(crank_helper_item);
        int in_level = app->_gc.curstage >= 0 && app->_gc.curstage <= 2 &&
                       app->_gc.start_pulse == 0;
        int crank_out = !pd->system->isCrankDocked();
        int active = crank_helper_on && in_level && crank_out;
        /* PDOF_HIDE_HELPERS: capture tools (make_card.sh) suppress the
         * helpers so they can't sweep into launcher art. getenv is a no-op
         * NULL on device (newlib stub). */
        if (getenv("PDOF_HIDE_HELPERS"))
            active = 0;
        /* The helpers are WORLD landmarks: they mark the crank-0 spot as a
         * scene angle and rotate with the background (scene_rotation) ONLY.
         * `target` is the live crank<->world correspondence, BACKLOG-
         * COMPENSATED so ordinary cranking at any speed leaves it constant:
         * turning the crank moves crank_angle and crank_acc together, and
         * each drained tap moves crank_acc and start_val_a together
         * (positive crank taps RIGHT = lowers start_val_a; if the drain's
         * branches are ever swapped for hardware, negate the crank terms
         * here too). The target genuinely shifts only when crank degrees
         * are lost or the player moves without the crank: a wall-block
         * rejecting a tap, the CRANK_ACC_MAX clamp on a fast spin, or
         * d-pad steering. The anchor is latched on the rising edge of the
         * helpers activating (any starting crank orientation works) and
         * stays FROZEN while within one tap (9 deg) of the target — no
         * flutter from tap quantization. Past that it GLIDES at 1.5 deg
         * per frame until realigned (hysteresis: converge under 1 deg,
         * then freeze), so cranking against a wall re-syncs smoothly
         * instead of leaving the helpers misaligned; nothing ever jumps. */
        static float helper_anchor;
        static int helper_was_active, helper_resync;
        float target = fmodf((float)app->_gc.start_val_a - crank_acc +
                             pd->system->getCrankAngle(), 360.0f);
        if (target < 0.0f) target += 360.0f;
        if (active && !helper_was_active) {
            helper_anchor = target;
            helper_resync = 0;
        } else if (active) {
            float err = target - helper_anchor;
            if (err > 180.0f)  err -= 360.0f;
            if (err < -180.0f) err += 360.0f;
            if (!helper_resync && (err > 9.0f || err < -9.0f))
                helper_resync = 1;
            if (helper_resync) {
                float step = err;
                if (step >  1.5f) step =  1.5f;
                if (step < -1.5f) step = -1.5f;
                helper_anchor += step;
                if (helper_anchor >= 360.0f) helper_anchor -= 360.0f;
                if (helper_anchor < 0.0f)    helper_anchor += 360.0f;
                if (err > -1.0f && err < 1.0f) helper_resync = 0;
            }
        }
        helper_was_active = active;
        pdof_set_border_marker(active,
                               app->_gc.scene_rotation +
                               (int)(helper_anchor + 0.5f));
    }

    pdof_begin_frame();
    app->draw();                  /* gamerender: batch -> shim framebuffer */
    pdof_present();               /* dither onto the 1-bit LCD */
    pdof_flush_text();            /* HUD/menu text on top of the dither */

#if PDOF_SHOW_FPS
    pd->system->drawFPS(0, 228);
#endif
    return 1;
}

/* State oracle for the headless harness (tests/hostpd.c): peek at the live
 * game state without exposing layout knowledge outside this TU. */
extern "C" void pdof_debug_state(int *curstage, int *menu, int *current_time,
                                 int *enemy_count, int *start_pulse, int *dead) {
    if (!app) return;
    if (curstage)     *curstage     = app->_gc.curstage;
    if (menu)         *menu         = app->_gc.menu_id;
    if (current_time) *current_time = app->_gc.current_time;
    if (enemy_count)  *enemy_count  = app->_gc.enemy_count;
    if (start_pulse)  *start_pulse  = app->_gc.start_pulse;
    if (dead)         *dead         = app->_gc.wall_contact;   /* death signature */
}

/* raw address of the tick-gate byte, for harness-side watchpoints */
extern "C" void *pdof_debug_addr(void) {
    return app ? (void *)&app->_gc.tutorial_active : 0;
}

/* second oracle window: the in-run tick gate (superhex_gamelogic.cpp:61) */
extern "C" void pdof_debug_state2(int *touchui, int *win_state, int *camera,
                                  int *wave_delay, int *f38, int *collide) {
    if (!app) return;
    if (touchui)    *touchui    = app->_gc.tutorial_active;
    if (win_state)  *win_state  = app->_gc.win_state;
    if (camera)     *camera     = app->_gc.start_camera;
    if (wave_delay) *wave_delay = app->_gc.wave_delay;
    if (f38)        *f38        = app->_gc.field_38;
    if (collide)    *collide    = app->_gc.check_collisions_flag;
}

/* third oracle window: crank-steering state, for the absolute-mode
 * convergence test (tests/hostpd -c ANGLE) */
extern "C" void pdof_debug_crank(int *absolute, int *player_angle, int *step,
                                 int *crank_angle_raw) {
    if (!app) return;
    if (absolute)        *absolute        = 0;   /* absolute mode removed; delta-only now */
    if (player_angle)    *player_angle    = app->_gc.start_val_a;
    if (step)            *step            = app->_gc.rotate_speed;
    if (crank_angle_raw) *crank_angle_raw = (int)last_crank_angle_dbg;
}

/* System-menu "Edit Name": reopen the on-screen keyboard on the current
 * username. Fires from the OS menu callback; the keyboard takes over input on
 * the next update() (which commits the result on OK, exactly like first-launch). */
static void on_edit_name(void *) {
    if (app && !pdof_keyboard_is_visible())
        pdof_keyboard_show(app->_gc.sc.username.c_str());
}

#ifdef _WINDLL
__declspec(dllexport)
#endif
extern "C" int eventHandler(PlaydateAPI *playdate, PDSystemEvent event, uint32_t arg) {
    (void)arg;
    if (event == kEventInit) {
        pd = playdate;

#ifndef TARGET_SIMULATOR   /* device build (the sim build defines TARGET_SIMULATOR) */
        pd_run_ctors();   /* after pd is set: ctors may allocate via pd->realloc */
#endif

        pdof_init(pd);   /* before the game ctors: they read settings */

        /* The game leaves many POD/pad fields to the allocator: the desktop
         * port gets them zeroed for free (fresh pages / flibit's calloc — see
         * the "calloc zero-init, not memset" trap). Plain `new` here handed it
         * heap garbage, which e.g. flipped tutorial_active (touch-UI mode) on and
         * froze the run timer. Zero the storage, then placement-new. */
        void *mem = calloc(1, sizeof(superhex));
        app = new (mem) superhex();
        app->setup();
        /* live palette tables for the shim's paper/ink classification */
        pdof_set_palette(app->_gfx.light_r, app->_gfx.light_g, app->_gfx.light_b);
        /* the desktop build scope-cut the ctor's initcredits() call; the
         * credits page dereferences the empty vector and crashes */
        if (app->_gc.credits.empty())
            app->_gc.initcredits();
        pd->system->logToConsole("playagon: clean/ game up (logical 768x480 -> 400x240)");

        /* Credits is back on the title screen; the secret-ending shortcut is
         * removed (reachable only by winning). Crank Helper toggle + an
         * "Edit Name" item that reopens the on-screen keyboard (so the name is
         * changeable after the first-launch prompt) stay in the system menu. */
        crank_helper_item = pd->system->addCheckmarkMenuItem(
            "Crank Helper", crank_helper_on, NULL, NULL);
        pd->system->addMenuItem("Edit Name", on_edit_name, NULL);

        pd->display->setRefreshRate(50.0f);
        pd->system->setUpdateCallback(update, NULL);
    } else if (event == kEventTerminate) {
        if (app) {
            app->exit();
            app->~superhex();   /* placement-new'd into calloc'd storage */
            free(app);
            app = NULL;
        }
    }
    return 0;
}
