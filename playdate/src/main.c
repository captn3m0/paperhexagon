/* Super Hexagon (playagon) — Playdate seed build on the moocow1452 SDL2.30
 * playdate-support fork.
 *
 * This is NOT the clean/ port (that stack is OpenGL + openFrameworks and can
 * never fit a 1-bit 400x240 MCU); it is the game's core loop rebuilt on the
 * SDL playdate backend: rotating six-sector tunnel, closing walls lifted from
 * the real stage-0 wave patterns (cf. clean/src/game/gameclass_generatewave.cpp
 * wave_100/wave_200), d-pad + crank steering, collision -> game over ->
 * restart, survival timer with best time.
 *
 * SDL surface path: RGB888 window surface + software renderer +
 * SDL_RenderGeometry; the fork's video driver bayer-dithers the surface onto
 * the 1-bit LCD on every SDL_UpdateWindowSurface. The crank is read straight
 * from the Playdate API (the fork's joystick driver exposes buttons only),
 * and the HUD text is drawn with pd->graphics after the SDL present so it
 * lands on top of the dithered frame.
 */

#include <stdint.h>
#include <stdio.h>
#include <math.h>

#include "pd_api.h"

#define SDL_MAIN_HANDLED 1
#include "SDL.h"

/* The fork's video/framebuffer driver links against this exact global. */
PlaydateAPI *pd = NULL;

#define SCREEN_W  400
#define SCREEN_H  240
#define CX        200.0f
#define CY        120.0f
#define SIDES     6
#define SECTOR    (360.0f / SIDES)
#define MAXWALLS  48
#define HEX_R     18.0f   /* centre hexagon radius */
#define PLAYER_R  30.0f   /* player orbit radius */
#define SPAWN_R   300.0f  /* walls enter just past the screen corners */

typedef struct { int sector; float dist, width; int active; } Wall;

static SDL_Window   *win;
static SDL_Renderer *ren;

static Wall  walls[MAXWALLS];
static float world_rot;      /* global tunnel rotation, degrees */
static float spin;           /* rotation speed, flips over time */
static float player_a;       /* player angle, degrees */
static float wall_speed;
static int   wave_delay;
static int   frames;         /* frames survived this run */
static int   best_frames;
static int   dead;           /* >0: game-over countdown/freeze */
static unsigned rngstate;

static unsigned prand(void) {
    rngstate = rngstate * 1664525u + 1013904223u;
    return rngstate >> 16;
}

static void spawn(int sector, float dist, float width) {
    for (int i = 0; i < MAXWALLS; i++) {
        if (!walls[i].active) {
            walls[i].sector = sector % SIDES;
            walls[i].dist   = dist;
            walls[i].width  = width;
            walls[i].active = 1;
            return;
        }
    }
}

/* Stage-0 wave patterns, transcribed from the port's generatewave:
 * wave_200's ring variants (one ring at one radius, 1-2 openings) and
 * wave_100's staggered double ring. Distances scale ~1/16 of the game's
 * track units (4000 -> 250). */
static void spawn_wave(void) {
    int v = (int)(prand() % 8u);
    int s = (int)(prand() % SIDES);
    const float W = 14.0f;         /* standard wall thickness */
    switch (v) {
    case 0: case 1:                /* ring, alternating gaps (wave_200 v0-6) */
        spawn(s, SPAWN_R, W); spawn(s + 2, SPAWN_R, W); spawn(s + 4, SPAWN_R, W);
        wave_delay = 55;
        break;
    case 2:                        /* five-of-six ring (wave_200 v9/v10) */
        for (int k = 1; k < SIDES; k++) spawn(s + k, SPAWN_R, W);
        wave_delay = 70;
        break;
    case 3:                        /* four-of-six ring (wave_200 v7/v8) */
        spawn(s, SPAWN_R, W); spawn(s + 1, SPAWN_R, W);
        spawn(s + 2, SPAWN_R, W); spawn(s + 4, SPAWN_R, W);
        wave_delay = 65;
        break;
    case 4:                        /* staggered double ring (wave_100) */
        spawn(s, SPAWN_R, W); spawn(s + 2, SPAWN_R, W); spawn(s + 4, SPAWN_R, W);
        spawn(s + 3, SPAWN_R + 62, W); spawn(s + 1, SPAWN_R + 62, W);
        wave_delay = 85;
        break;
    case 5:                        /* opposed pillars (wave_202 v0) */
        spawn(s, SPAWN_R, W); spawn(s, SPAWN_R + 26, W);
        spawn(s + 3, SPAWN_R, W); spawn(s + 3, SPAWN_R + 26, W);
        wave_delay = 60;
        break;
    case 6:                        /* thick half ring */
        spawn(s, SPAWN_R, W * 2); spawn(s + 1, SPAWN_R, W * 2);
        spawn(s + 2, SPAWN_R, W * 2);
        wave_delay = 75;
        break;
    default:                       /* tunnel: same gap three rings deep */
        for (int ring = 0; ring < 3; ring++)
            for (int k = 1; k < SIDES; k++)
                spawn(s + k, SPAWN_R + ring * 55.0f, W);
        wave_delay = 120;
        break;
    }
}

static void reset_run(void) {
    for (int i = 0; i < MAXWALLS; i++) walls[i].active = 0;
    world_rot  = 0.0f;
    spin       = 1.1f;
    player_a   = 90.0f;
    wall_speed = 1.7f;
    wave_delay = 30;
    frames     = 0;
    dead       = 0;
}

/* --- rendering ------------------------------------------------------- */

static SDL_Vertex vtx(float x, float y, Uint8 lum) {
    SDL_Vertex v;
    v.position.x = x; v.position.y = y;
    v.color.r = lum; v.color.g = lum; v.color.b = lum; v.color.a = 255;
    v.tex_coord.x = 0; v.tex_coord.y = 0;
    return v;
}

static void arc_point(float ang_deg, float r, float *x, float *y) {
    float a = (ang_deg + world_rot) * (float)M_PI / 180.0f;
    *x = CX + cosf(a) * r;
    *y = CY - sinf(a) * r;          /* screen y grows downward */
}

/* filled annular sector [r0,r1] over one SIDES-th of the circle */
static void draw_sector(int sector, float r0, float r1, Uint8 lum) {
    float a0 = sector * SECTOR, a1 = (sector + 1) * SECTOR;
    SDL_Vertex v[4];
    float x, y;
    arc_point(a0, r0, &x, &y); v[0] = vtx(x, y, lum);
    arc_point(a1, r0, &x, &y); v[1] = vtx(x, y, lum);
    arc_point(a1, r1, &x, &y); v[2] = vtx(x, y, lum);
    arc_point(a0, r1, &x, &y); v[3] = vtx(x, y, lum);
    const int idx[6] = { 0, 1, 2, 0, 2, 3 };
    SDL_RenderGeometry(ren, NULL, v, 4, idx, 6);
}

static void render_frame(void) {
    /* background: alternating sector shades (the dither turns these into the
     * game's signature two-tone pinwheel) */
    Uint8 bgA = dead ? 40  : 235;
    Uint8 bgB = dead ? 90  : 175;
    for (int s = 0; s < SIDES; s++)
        draw_sector(s, 0.0f, SPAWN_R + 130.0f, (s & 1) ? bgA : bgB);

    /* walls */
    Uint8 ink = dead ? 255 : 0;
    for (int i = 0; i < MAXWALLS; i++) {
        if (!walls[i].active) continue;
        float r0 = walls[i].dist, r1 = walls[i].dist + walls[i].width;
        if (r1 <= HEX_R) continue;
        if (r0 < HEX_R) r0 = HEX_R;
        draw_sector(walls[i].sector, r0, r1, ink);
    }

    /* centre hexagon ring */
    for (int s = 0; s < SIDES; s++)
        draw_sector(s, HEX_R, HEX_R + 3.0f, ink);

    /* player triangle */
    {
        SDL_Vertex v[3];
        float x, y;
        arc_point(player_a, PLAYER_R + 7.0f, &x, &y);      v[0] = vtx(x, y, ink);
        arc_point(player_a - 5.0f, PLAYER_R, &x, &y);      v[1] = vtx(x, y, ink);
        arc_point(player_a + 5.0f, PLAYER_R, &x, &y);      v[2] = vtx(x, y, ink);
        const int idx[3] = { 0, 1, 2 };
        SDL_RenderGeometry(ren, NULL, v, 3, idx, 3);
    }
}

/* --- per-frame update (Playdate drives the loop) ---------------------- */

static int update(void *ud) {
    (void)ud;

    SDL_PumpEvents();

    /* Input comes straight from the Playdate API. The fork's SDL joystick
     * backend predates SDL's modern instance-id device model, so we read the
     * d-pad/A and the crank directly rather than through SDL_INIT_JOYSTICK. */
    PDButtons cur = 0;
    pd->system->getButtonState(&cur, NULL, NULL);
    int left  = (cur & kButtonLeft)  != 0;
    int right = (cur & kButtonRight) != 0;
    int abtn  = (cur & kButtonA)     != 0;
    float crank = pd->system->getCrankChange();

    if (!dead) {
        if (left)  player_a += 5.0f;
        if (right) player_a -= 5.0f;
        player_a -= crank;          /* crank clockwise = clockwise */

        world_rot += spin;
        if ((frames % 600) == 599) spin = -spin;   /* flip like the game */

        /* walls march in */
        for (int i = 0; i < MAXWALLS; i++) {
            if (!walls[i].active) continue;
            walls[i].dist -= wall_speed;
            if (walls[i].dist + walls[i].width <= HEX_R)
                walls[i].active = 0;
        }
        if (--wave_delay <= 0) spawn_wave();

        /* collision at the player's orbit */
        {
            float pa = fmodf(player_a, 360.0f);
            if (pa < 0) pa += 360.0f;
            int psec = (int)(pa / SECTOR) % SIDES;
            for (int i = 0; i < MAXWALLS; i++) {
                if (!walls[i].active || walls[i].sector != psec) continue;
                if (walls[i].dist < PLAYER_R + 6.0f &&
                    walls[i].dist + walls[i].width > PLAYER_R - 1.0f) {
                    dead = 1;
                    if (frames > best_frames) best_frames = frames;
                }
            }
        }

        frames++;
        if ((frames % 500) == 0 && wall_speed < 3.4f) wall_speed += 0.25f;
    } else if (abtn) {
        reset_run();
    }

    render_frame();
    SDL_RenderPresent(ren);
    SDL_UpdateWindowSurface(win);   /* dither onto the 1-bit LCD */

    /* HUD on top of the dithered frame, via the native API */
    {
        char buf[64];
        int n;
        if (!dead)
            n = snprintf(buf, sizeof buf, "TIME %d.%02d",
                         frames / 50, (frames % 50) * 2);
        else
            n = snprintf(buf, sizeof buf, "GAME OVER - BEST %d.%02d - A TO RETRY",
                         best_frames / 50, (best_frames % 50) * 2);
        pd->graphics->fillRect(0, 0, 400, 18, kColorWhite);
        pd->graphics->drawText(buf, (size_t)n, kASCIIEncoding, 4, 2);
    }
    return 1;                       /* we drew; flush the display */
}

/* --- Playdate entry ---------------------------------------------------- */

#ifdef _WINDLL
__declspec(dllexport)
#endif
int eventHandler(PlaydateAPI *playdate, PDSystemEvent event, uint32_t arg) {
    (void)arg;
    if (event == kEventInit) {
        pd = playdate;
        rngstate = pd->system->getCurrentTimeMilliseconds() | 1u;

        SDL_SetMainReady();
        if (SDL_Init(SDL_INIT_VIDEO) != 0) {
            pd->system->error("SDL_Init: %s", SDL_GetError());
            return 0;
        }
        win = SDL_CreateWindow("superhexagon", 0, 0, SCREEN_W, SCREEN_H, 0);
        if (!win) { pd->system->error("SDL_CreateWindow: %s", SDL_GetError()); return 0; }
        ren = SDL_CreateSoftwareRenderer(SDL_GetWindowSurface(win));
        if (!ren) { pd->system->error("SDL_CreateSoftwareRenderer: %s", SDL_GetError()); return 0; }
        pd->system->logToConsole("playagon: SDL playdate backend up (%dx%d)", SCREEN_W, SCREEN_H);

        best_frames = 0;
        reset_run();

        pd->display->setRefreshRate(50.0f);
        pd->system->setUpdateCallback(update, NULL);
    } else if (event == kEventTerminate) {
        SDL_Quit();
    }
    return 0;
}
