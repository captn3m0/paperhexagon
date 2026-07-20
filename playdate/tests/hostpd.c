/* hostpd.c — headless smoke harness for the Playdate build.
 *
 * dlopens Source/pdex.so with a fake PlaydateAPI that implements just the
 * slots the game + shim touch (system time/buttons, graphics
 * getFrame/markUpdatedRows, file, sound stubs, fonts as fixed-metric fakes),
 * runs a scripted number of update() frames, and dumps the 1-bit LCD
 * framebuffer to PBM files so rendering can be verified without the real
 * simulator. Fonts return fake metrics and drawText is a no-op, so text does
 * NOT appear in dumps — geometry only.
 *
 * Build+run:  make hostcheck   (see Makefile; writes tests/out/f*.pbm)
 * Input script: -p A@60 -p A@180 presses A for 4 frames at those frames.
 * -c ANGLE fakes a fixed crank angle (getCrankAngle); combine with env
 * PDOF_FORCE_ABSOLUTE_CRANK=1 to seed absolute-crank mode without a real
 * system menu click (the fake menu stub can't be interacted with) — used to
 * verify the player-angle seek converges toward ANGLE (pdof_debug_crank).
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include <dlfcn.h>
#include <signal.h>

/* gdb hook: at -w FRAME the harness stores the watch target here and raises
 * SIGTRAP so a batch gdb script can plant a hardware watchpoint. */
volatile void *watch_addr = 0;
static int watch_frame = 0;

#include "pd_api.h"

#define ROWSIZE 52
#define ROWS    240
#define COLS    400

static uint8_t framebuf[ROWSIZE * ROWS];
static unsigned fake_ms = 1000;
static PDButtons cur_buttons = 0;
static int (*update_cb)(void *) = NULL;
static void *update_ud = NULL;

/* ------------------------------------------------------------------ system */
static void sys_log(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    fprintf(stderr, "[pd] "); vfprintf(stderr, fmt, ap); fprintf(stderr, "\n");
    va_end(ap);
}
static void sys_error(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    fprintf(stderr, "[pd ERROR] "); vfprintf(stderr, fmt, ap); fprintf(stderr, "\n");
    va_end(ap);
    exit(2);
}
static void *sys_realloc(void *p, size_t s) {
    if (s == 0) { free(p); return NULL; }
    return realloc(p, s);
}
static unsigned sys_ms(void) { return fake_ms; }
static void sys_buttons(PDButtons *c, PDButtons *pushed, PDButtons *released) {
    if (c) *c = cur_buttons;
    if (pushed) *pushed = 0;
    if (released) *released = 0;
}
static float sys_crank(void) { return 0.0f; }
static int sys_crank_docked(void) { return 0; }   /* undocked */
static float fake_crank_angle = 0.0f;   /* -c ANGLE */
static float sys_crank_angle(void) { return fake_crank_angle; }
static void sys_setcb(PDCallbackFunction *cb, void *ud) { update_cb = cb; update_ud = ud; }
static void sys_drawFPS(int x, int y) { (void)x; (void)y; }
/* fake checkmark menu items: store each item's creation value so a driver
 * that POLLS getMenuItemValue (the crank-helper toggle does, every frame)
 * sees the intended default — callbacks never fire in the harness. Sentinels
 * are 1-based indexes into the value table; plain addMenuItem items reuse
 * the 0x1 sentinel but nothing ever reads a value from those. */
static int fake_menu_vals[8];
static int fake_menu_count;
static PDMenuItem *sys_addCheckmarkMenuItem(const char *title, int value,
        PDMenuItemCallbackFunction *cb, void *ud) {
    (void)title; (void)cb; (void)ud;
    int idx = fake_menu_count < 8 ? fake_menu_count++ : 7;
    fake_menu_vals[idx] = value;
    return (PDMenuItem *)(intptr_t)(idx + 1);
}
static int sys_getMenuItemValue(PDMenuItem *item) {
    int idx = (int)(intptr_t)item - 1;
    return (idx >= 0 && idx < 8) ? fake_menu_vals[idx] : 0;
}
static PDMenuItem *sys_addMenuItem(const char *title, PDMenuItemCallbackFunction *cb, void *ud) {
    (void)title; (void)cb; (void)ud;
    return (PDMenuItem *)0x1;
}

/* ---------------------------------------------------------------- graphics */
static uint8_t *gfx_getFrame(void) { return framebuf; }
static void gfx_markRows(int start, int end) { (void)start; (void)end; }

/* fake font: fixed 6px advance, 10px height */
static LCDFont *gfx_loadFont(const char *path, const char **err) {
    (void)path; (void)err;
    return (LCDFont *)0x1;
}
static void gfx_setFont(LCDFont *f) { (void)f; }
static LCDBitmapDrawMode gfx_setDrawMode(LCDBitmapDrawMode m) { (void)m; return m; }
static int gfx_getTextWidth(LCDFont *f, const void *s, size_t len, PDStringEncoding e, int t) {
    (void)f; (void)s; (void)e; (void)t;
    return (int)len * 6;
}
static uint8_t gfx_getFontHeight(LCDFont *f) { (void)f; return 10; }
static int gfx_drawText(const void *s, size_t len, PDStringEncoding e, int x, int y) {
    (void)s; (void)len; (void)e; (void)x; (void)y;
    return 0;
}
static void gfx_fillRect(int x, int y, int w, int h, LCDColor c) {
    (void)x; (void)y; (void)w; (void)h; (void)c;
}
/* Real fill so the crank-helper markers (drawn via fillTriangle post-dither)
 * appear in the PBM dumps. framebuf bit convention matches the shim's text
 * ground-sampling read: bit set = white, MSB = leftmost pixel. */
static void px_set(int x, int y, int white) {
    if (x < 0 || x >= COLS || y < 0 || y >= ROWS) return;
    uint8_t *b = &framebuf[y * ROWSIZE + (x >> 3)];
    uint8_t m = (uint8_t)(0x80u >> (x & 7));
    if (white) *b |= m; else *b &= (uint8_t)~m;
}
static void gfx_fillTriangle(int x1, int y1, int x2, int y2, int x3, int y3, LCDColor c) {
    int minx = x1 < x2 ? (x1 < x3 ? x1 : x3) : (x2 < x3 ? x2 : x3);
    int maxx = x1 > x2 ? (x1 > x3 ? x1 : x3) : (x2 > x3 ? x2 : x3);
    int miny = y1 < y2 ? (y1 < y3 ? y1 : y3) : (y2 < y3 ? y2 : y3);
    int maxy = y1 > y2 ? (y1 > y3 ? y1 : y3) : (y2 > y3 ? y2 : y3);
    long area = (long)(x2 - x1) * (y3 - y1) - (long)(y2 - y1) * (x3 - x1);
    if (area == 0) return;
    int white = (c == (LCDColor)kColorWhite);
    for (int y = miny; y <= maxy; y++)
        for (int x = minx; x <= maxx; x++) {
            long e1 = (long)(x2 - x1) * (y - y1) - (long)(y2 - y1) * (x - x1);
            long e2 = (long)(x3 - x2) * (y - y2) - (long)(y3 - y2) * (x - x2);
            long e3 = (long)(x1 - x3) * (y - y3) - (long)(y1 - y3) * (x - x3);
            if (area > 0 ? (e1 >= 0 && e2 >= 0 && e3 >= 0)
                         : (e1 <= 0 && e2 <= 0 && e3 <= 0))
                px_set(x, y, white);
        }
}
static void gfx_clear(LCDColor c) { (void)c; }
/* fake bitmap: same non-null-sentinel trick as gfx_loadFont; drawBitmap is a
 * no-op (dumps stay geometry-only, same as text). */
static LCDBitmap *gfx_loadBitmap(const char *path, const char **err) {
    (void)path; (void)err;
    return (LCDBitmap *)0x1;
}
static void gfx_drawBitmap(LCDBitmap *b, int x, int y, LCDBitmapFlip f) {
    (void)b; (void)x; (void)y; (void)f;
}
static void gfx_drawScaledBitmap(LCDBitmap *b, int x, int y, float xs, float ys) {
    (void)b; (void)x; (void)y; (void)xs; (void)ys;
}
static LCDBitmapTable *gfx_loadBitmapTable(const char *path, const char **err) {
    (void)path; (void)err;
    return (LCDBitmapTable *)0x1;
}
static LCDBitmap *gfx_getTableBitmap(LCDBitmapTable *t, int idx) {
    (void)t; (void)idx;
    return (LCDBitmap *)0x1;
}
/* used only by the on-screen keyboard overlay (pdof_keyboard_draw) */
static void gfx_fillRoundRect(int x, int y, int w, int h, int r, LCDColor c) {
    (void)r; gfx_fillRect(x, y, w, h, c);
}
static void gfx_getBitmapData(LCDBitmap *b, int *w, int *h, int *rb,
                              uint8_t **mask, uint8_t **data) {
    (void)b;
    if (w) *w = 30; if (h) *h = 30; if (rb) *rb = 4;
    if (mask) *mask = 0; if (data) *data = 0;
}

/* -------------------------------------------------------------------- file */
/* -T serves a fake existing save so the game skips the first-run tutorial
 * (fresh saves faithfully enter tutorial mode: no timer, no waves). */
static int seed_tutorial = 0;
struct memfile { const char *data; size_t len, pos; };
static struct memfile mf_scores = { "VARIABLES:tutorialflag=1\n", 0, 0 };
/* A returning-player settings file (the seeded defaults, but username=TESTER)
 * so the first-launch on-screen keyboard (opens when username=="PLAYER") does
 * NOT take over and freeze the headless run. Served under -T, like the save. */
static struct memfile mf_settings = {
    "SETTINGS:fullscreen=1\nSETTINGS:soundenabled=1\nSETTINGS:vsync=1\n"
    "SETTINGS:vcrash=1\nSETTINGS:scale=1\nSETTINGS:arcademode=0\n"
    "SETTINGS:firstlaunchflag=0\nSETTINGS:username=TESTER\n"
    "SETTINGS:usejoypad=1\nSETTINGS:profile=1\nSETTINGS:left=b4\n"
    "SETTINGS:right=b5\nSETTINGS:confirm=b0\nSETTINGS:back=b1\n"
    "SETTINGS:scores=b6\nSETTINGS:up=p0\nSETTINGS:down=p1\n", 0, 0 };

static SDFile *file_open(const char *name, FileOptions mode) {
    if (seed_tutorial && mode == kFileReadData && strstr(name, "suphex")) {
        mf_scores.len = strlen(mf_scores.data);
        mf_scores.pos = 0;
        return (SDFile *)&mf_scores;
    }
    if (seed_tutorial && mode == kFileReadData && strstr(name, "settings")) {
        mf_settings.len = strlen(mf_settings.data);
        mf_settings.pos = 0;
        return (SDFile *)&mf_settings;
    }
    (void)mode;
    return NULL;   /* nothing else persisted: game falls back to defaults */
}
static int file_close(SDFile *f) { (void)f; return 0; }
static int file_read(SDFile *f, void *buf, unsigned int len) {
    struct memfile *m = (f == (SDFile *)&mf_scores)   ? &mf_scores
                      : (f == (SDFile *)&mf_settings) ? &mf_settings : 0;
    if (m) {
        size_t left = m->len - m->pos;
        size_t n = len < left ? len : left;
        memcpy(buf, m->data + m->pos, n);
        m->pos += n;
        return (int)n;
    }
    (void)buf; (void)len;
    return -1;
}
static int file_write(SDFile *f, const void *buf, unsigned int len) { (void)f; (void)buf; (void)len; return (int)len; }
static int file_seek(SDFile *f, int pos, int whence) { (void)f; (void)pos; (void)whence; return -1; }
static int file_stat(const char *path, FileStat *st) { (void)path; (void)st; return -1; }

/* ------------------------------------------------------------------- sound */
static FilePlayer *fp_new(void) { return (FilePlayer *)calloc(1, 16); }
static void fp_free(FilePlayer *p) { free(p); }
static int fp_load(FilePlayer *p, const char *path) { (void)p; (void)path; return 0; } /* "missing" */
static int fp_play(FilePlayer *p, int repeat) { (void)p; (void)repeat; return 1; }
static void fp_stop(FilePlayer *p) { (void)p; }
static void fp_setVolume(FilePlayer *p, float l, float r) { (void)p; (void)l; (void)r; }
static void fp_setOffset(FilePlayer *p, float o) { (void)p; (void)o; }
static float fp_getOffset(FilePlayer *p) { (void)p; return 0; }

static AudioSample *smp_load(const char *path) { (void)path; return NULL; } /* "missing" */

static SamplePlayer *sp_new(void) { return (SamplePlayer *)calloc(1, 16); }
static void sp_setSample(SamplePlayer *p, AudioSample *s) { (void)p; (void)s; }
static int sp_play(SamplePlayer *p, int repeat, float rate) { (void)p; (void)repeat; (void)rate; return 1; }
static void sp_stop(SamplePlayer *p) { (void)p; }
static void sp_setVolume(SamplePlayer *p, float l, float r) { (void)p; (void)l; (void)r; }
static void sp_setOffset(SamplePlayer *p, float o) { (void)p; (void)o; }
static float sp_getOffset(SamplePlayer *p) { (void)p; return 0; }

static SoundChannel *snd_defchan(void) { return (SoundChannel *)0x1; }
static void chan_setVolume(SoundChannel *c, float v) { (void)c; (void)v; }

/* ----------------------------------------------------------------- display */
static void disp_setRefreshRate(float r) { (void)r; }
static int disp_getWidth(void) { return COLS; }
static int disp_getHeight(void) { return ROWS; }

/* ------------------------------------------------------------------- dumps */
static void dump_pbm(const char *path) {
    FILE *f = fopen(path, "wb");
    if (!f) { perror(path); return; }
    fprintf(f, "P4\n%d %d\n", COLS, ROWS);
    /* playdate: bit set = white; PBM: bit set = black -> invert */
    for (int y = 0; y < ROWS; y++) {
        uint8_t row[50];
        for (int i = 0; i < 50; i++)
            row[i] = (uint8_t)~framebuf[y * ROWSIZE + i];
        fwrite(row, 1, 50, f);
    }
    fclose(f);
    fprintf(stderr, "[hostpd] wrote %s\n", path);
}

/* -G: also dump the shim's pre-dither gray scene (pdof_debug_grayfb) as PGM —
 * real tone values for the card pipeline instead of 1-bit reconstruction. */
static void dump_pgm(const char *path, const unsigned char *gray) {
    FILE *f = fopen(path, "wb");
    if (!f) { perror(path); return; }
    fprintf(f, "P5\n%d %d\n255\n", COLS, ROWS);
    fwrite(gray, 1, (size_t)COLS * ROWS, f);
    fclose(f);
    fprintf(stderr, "[hostpd] wrote %s\n", path);
}

int main(int argc, char **argv) {
    int frames = 360;
    struct press { PDButtons btn; int at, hold; } presses[32];
    int press_n = 0;
    const char *outdir = "tests/out";
    int dump_every = 60;
    int dump_gray = 0;

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-n") && i + 1 < argc) frames = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-T")) seed_tutorial = 1;
        else if (!strcmp(argv[i], "-p") && i + 1 < argc) {
            const char *a = argv[++i];         /* "A@60" or "L@100:50" */
            if (press_n < 32 && a[1] == '@') {
                PDButtons b = a[0] == 'A' ? kButtonA
                            : a[0] == 'B' ? kButtonB
                            : a[0] == 'L' ? kButtonLeft
                            : a[0] == 'R' ? kButtonRight
                            : a[0] == 'U' ? kButtonUp
                            : kButtonDown;
                int at = atoi(a + 2);
                const char *colon = strchr(a, ':');
                presses[press_n].btn = b;
                presses[press_n].at = at;
                presses[press_n].hold = colon ? atoi(colon + 1) : 4;
                press_n++;
            }
        }
        else if (!strcmp(argv[i], "-o") && i + 1 < argc) outdir = argv[++i];
        else if (!strcmp(argv[i], "-e") && i + 1 < argc) dump_every = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-G")) dump_gray = 1;
        else if (!strcmp(argv[i], "-w") && i + 1 < argc) watch_frame = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-c") && i + 1 < argc) fake_crank_angle = (float)atof(argv[++i]);
    }

    void *so = dlopen("Source/pdex.so", RTLD_NOW);
    if (!so) { fprintf(stderr, "dlopen: %s\n", dlerror()); return 1; }
    int (*evh)(PlaydateAPI *, PDSystemEvent, uint32_t) =
        (int (*)(PlaydateAPI *, PDSystemEvent, uint32_t))dlsym(so, "eventHandler");
    if (!evh) { fprintf(stderr, "no eventHandler: %s\n", dlerror()); return 1; }

    /* ---- assemble the fake API (only the slots that are actually called) */
    static struct playdate_sys sys;
    sys.realloc = sys_realloc;
    sys.logToConsole = sys_log;
    sys.error = sys_error;
    sys.getCurrentTimeMilliseconds = sys_ms;
    sys.getButtonState = sys_buttons;
    sys.getCrankChange = sys_crank;
    sys.getCrankAngle = sys_crank_angle;
    sys.isCrankDocked = sys_crank_docked;   /* undocked: crank helpers visible */
    sys.addCheckmarkMenuItem = sys_addCheckmarkMenuItem;
    sys.addMenuItem = sys_addMenuItem;
    sys.getMenuItemValue = sys_getMenuItemValue;
    sys.setUpdateCallback = sys_setcb;
    sys.drawFPS = sys_drawFPS;

    static struct playdate_graphics gfx;
    gfx.getFrame = gfx_getFrame;
    gfx.markUpdatedRows = gfx_markRows;
    gfx.loadFont = gfx_loadFont;
    gfx.setFont = gfx_setFont;
    gfx.setDrawMode = gfx_setDrawMode;
    gfx.getTextWidth = gfx_getTextWidth;
    gfx.getFontHeight = gfx_getFontHeight;
    gfx.drawText = gfx_drawText;
    gfx.fillRect = gfx_fillRect;
    gfx.fillRoundRect = gfx_fillRoundRect;
    gfx.getBitmapData = gfx_getBitmapData;
    gfx.fillTriangle = gfx_fillTriangle;
    gfx.clear = gfx_clear;
    gfx.loadBitmap = gfx_loadBitmap;
    gfx.drawBitmap = gfx_drawBitmap;
    gfx.drawScaledBitmap = gfx_drawScaledBitmap;
    gfx.loadBitmapTable = gfx_loadBitmapTable;
    gfx.getTableBitmap = gfx_getTableBitmap;

    static struct playdate_file file;
    file.open = file_open;
    file.close = file_close;
    file.read = file_read;
    file.write = file_write;
    file.seek = file_seek;
    file.stat = file_stat;

    static struct playdate_sound_fileplayer fp;
    fp.newPlayer = fp_new;
    fp.freePlayer = fp_free;
    fp.loadIntoPlayer = fp_load;
    fp.play = fp_play;
    fp.stop = fp_stop;
    fp.setVolume = fp_setVolume;
    fp.setOffset = fp_setOffset;
    fp.getOffset = fp_getOffset;

    static struct playdate_sound_sample smp;
    smp.load = smp_load;

    static struct playdate_sound_sampleplayer sp;
    sp.newPlayer = sp_new;
    sp.setSample = sp_setSample;
    sp.play = sp_play;
    sp.stop = sp_stop;
    sp.setVolume = sp_setVolume;
    sp.setOffset = sp_setOffset;
    sp.getOffset = sp_getOffset;

    static struct playdate_sound_channel chan;
    chan.setVolume = chan_setVolume;

    static struct playdate_sound snd;
    snd.fileplayer = &fp;
    snd.sample = &smp;
    snd.sampleplayer = &sp;
    snd.channel = &chan;
    snd.getDefaultChannel = snd_defchan;

    static struct playdate_display disp;
    disp.setRefreshRate = disp_setRefreshRate;
    disp.getWidth = disp_getWidth;
    disp.getHeight = disp_getHeight;

    static PlaydateAPI api;
    api.system = &sys;
    api.graphics = &gfx;
    api.file = &file;
    api.sound = &snd;
    api.display = &disp;

    char cmd[256];
    snprintf(cmd, sizeof cmd, "mkdir -p %s", outdir);
    if (system(cmd) != 0) return 1;

    fprintf(stderr, "[hostpd] init\n");
    evh(&api, kEventInit, 0);
    if (!update_cb) { fprintf(stderr, "no update callback registered\n"); return 1; }

    void (*dbg)(int *, int *, int *, int *, int *, int *) =
        (void (*)(int *, int *, int *, int *, int *, int *))dlsym(so, "pdof_debug_state");

    void *(*dbg_addr)(void) = (void *(*)(void))dlsym(so, "pdof_debug_addr");

    const unsigned char *(*grayfb)(void) =
        (const unsigned char *(*)(void))dlsym(so, "pdof_debug_grayfb");
    if (dump_gray && !grayfb)
        fprintf(stderr, "[hostpd] -G: no pdof_debug_grayfb in pdex.so\n");

    for (int f = 1; f <= frames; f++) {
        if (watch_frame && f == watch_frame && dbg_addr) {
            watch_addr = dbg_addr();
            fprintf(stderr, "[hostpd] watch target %p at f=%d\n", (void *)watch_addr, f);
            raise(SIGTRAP);
        }
        cur_buttons = 0;
        for (int i = 0; i < press_n; i++)
            if (f >= presses[i].at && f < presses[i].at + presses[i].hold)
                cur_buttons |= presses[i].btn;
        /* Default: 50Hz display clock (real Playdate). FRAME60 advances a true
         * 60Hz clock so the 60Hz logic runs exactly one tick per rendered frame
         * — needed when capturing frame-indexed sequences (e.g. the ending) so a
         * dumped frame N corresponds to gamelogic tick N. */
        if (getenv("FRAME60")) { static float fk = 1000.0f; fk += 1000.0f / 60.0f; fake_ms = (unsigned)fk; }
        else fake_ms += 20;   /* 50Hz display clock */
        update_cb(update_ud);
        if (dbg && (f % 50) == 0) {
            int cs = -99, menu = -99, t = -99, ec = -99, pulse = -99, dead = -99;
            dbg(&cs, &menu, &t, &ec, &pulse, &dead);
            fprintf(stderr, "[state] f=%d curstage=%d menu=%d time=%d enemies=%d pulse=%d dead=%d",
                    f, cs, menu, t, ec, pulse, dead);
            void (*dbg2)(int *, int *, int *, int *, int *, int *) =
                (void (*)(int *, int *, int *, int *, int *, int *))dlsym(so, "pdof_debug_state2");
            if (dbg2) {
                int touch = -99, win = -99, cam = -99, wd = -99, f38 = -99, col = -99;
                dbg2(&touch, &win, &cam, &wd, &f38, &col);
                fprintf(stderr, " | touch=%d win=%d cam=%d wavedelay=%d f38=%d col=%d",
                        touch, win, cam, wd, f38, col);
            }
            void (*dbg3)(int *, int *, int *, int *) =
                (void (*)(int *, int *, int *, int *))dlsym(so, "pdof_debug_crank");
            if (dbg3) {
                int abs_ = -99, ang = -99, step = -99, craw = -99;
                dbg3(&abs_, &ang, &step, &craw);
                fprintf(stderr, " | crank_abs=%d player_angle=%d step=%d crank_raw=%d",
                        abs_, ang, step, craw);
            }
            fprintf(stderr, "\n");
        }
        if (dump_every > 0 && (f % dump_every) == 0) {
            char path[512];
            snprintf(path, sizeof path, "%s/f%04d.pbm", outdir, f);
            dump_pbm(path);
            if (dump_gray && grayfb) {
                snprintf(path, sizeof path, "%s/g%04d.pgm", outdir, f);
                dump_pgm(path, grayfb());
            }
        }
    }
    fprintf(stderr, "[hostpd] done (%d frames)\n", frames);
    return 0;
}
