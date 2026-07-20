// pdof.cpp — implementation of the mini-oF shim (ofMain.h) plus the
// ofxShapeBatchRenderer / ofxXmlSettings backends, on top of the Playdate C
// API (pd->graphics for the framebuffer; no SDL).
//
// Coordinate model: the game works in its original fixed 768x480 logical
// space (ofGetWidth/Height report that), and this file owns the one
// logical->device transform, applied when triangles/text/rects are emitted.
// It's a FILL, not a letterbox: separate X/Y scale factors (400/768,
// 240/480) map the logical canvas onto the full 400x240 framebuffer with no
// offset and no black bars — the original game doesn't render bezels either
// (a real window/screen is always filled edge to edge), and Playdate's 5:3
// panel is close enough to the game's native 8:5 that the ~4% horizontal
// stretch from the mismatched aspect (Y already matches exactly) is not
// worth trading away screen real estate for via letterboxing or cropping.
// Text is NOT stretched — Playdate's system fonts are fixed bitmaps with no
// sub-pixel scaling, so pdof_font_for sizes purely off the Y (vertical)
// scale, matching how font "size" is conventionally a height measurement;
// only its queued draw position moves with the X scale.

#include "ofMain.h"
#include "ofxShapeBatchRenderer.h"
#include "ofxXmlSettings.h"
#include "pdof.h"

#include "pd_api.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <vector>

static const int LOGICAL_W = 768;
static const int LOGICAL_H = 480;

// The frame: an 8-bit grayscale framebuffer rasterized by the shim itself
// (SDL's software renderer was the device bottleneck after the dither fix),
// dithered straight onto the 1-bit LCD by pdof_present().
#define FB_W 400
#define FB_H 240
static unsigned char s_fb[FB_W * FB_H];

// The one logical->device transform: fill, not letterbox (see file header).
static const float PDOF_SCALE_X = (float)FB_W / (float)LOGICAL_W;   // 400/768
static const float PDOF_SCALE_Y = (float)FB_H / (float)LOGICAL_H;   // 240/480 = 0.5
static const float PDOF_OFFX = 0.0f;
static const float PDOF_OFFY = 0.0f;

// Device-space bounds of the logical canvas. Now the FULL framebuffer —
// the fill transform above means logical (0,0)-(768,480) maps exactly onto
// device (0,0)-(400,240), so geometry that strays past logical bounds
// (e.g. the stage-select band's intentionally-overflowing skew, meant to be
// clipped flush like desktop's exact-768-wide GL viewport does) is already
// bounded by the framebuffer clip in pdof_fill_tri with no separate window.
static const int VIEW_X0 = 0;
static const int VIEW_X1 = FB_W - 1;

static PlaydateAPI *s_pd  = 0;
static unsigned s_start_ms = 0;

// current ofSetColor / ofBackground state
static unsigned char s_col[4] = {255, 255, 255, 255};
static unsigned char s_bg[3]  = {0, 0, 0};
static bool s_bg_pending = false;   // clear deferred into the batch flush

// 1-bit tone mapping: the fork's 2x2 Bayer dither only yields ~5 tones, and
// the game's palettes separate entries by hue more than by luminance, so raw
// colours collapse into the same tone. Per frame, rank the few distinct
// colours (background + triangle colours) by luminance and spread them
// evenly across the tone range, so every palette entry lands in its own
// dither bucket. Set to 0 to pass raw colours to the dither.
#define PDOF_TONEMAP 1

// stderr dump of each frame's distinct colours + class + assigned tone
// (harness diagnosis only; stderr is invisible on device/simulator)
#ifndef PDOF_TONE_DEBUG
#define PDOF_TONE_DEBUG 0
#endif

static inline int pdof_lum(int r, int g, int b) {
    return (r * 299 + g * 587 + b * 114) / 1000;
}

// live palette tables (graphicsclass light_r/g/b); final for the frame by
// the time the batch fills (updatepal runs at the top of gamerender)
static int *s_pal_r, *s_pal_g, *s_pal_b;

void pdof_set_palette(int *r, int *g, int *b) {
    s_pal_r = r;
    s_pal_g = g;
    s_pal_b = b;
}

// Make every palette entry's RGB unique by stamping the index+1 into the
// blue channel's low nibble (a <=15/255 blue shift — invisible before the
// 1-bit quantization). +1, not the bare index: index 0 would otherwise
// stamp a no-op (clears the nibble to 0000) whenever a palette's index-0
// wedge colour already happened to be pure (0,0,0) — colliding with the
// game's OTHER convention that literal UI black (drawgui3dquad colour -1,
// hardcoded RGB 0,0,0, never touched by this stamp) means "ink", not
// "paper". That collision made e.g. the wheel-select band's solid-black
// panel get classified as paper (light grey) on any dark-themed stage,
// since it was bitwise identical to that stage's black background wedge.
// Stamping 1..10 guarantees no live palette entry can ever equal literal
// (0,0,0) again. Runs from ofBackground(), which the game calls AFTER
// updatepal()/flashlight() rewrote the tables and BEFORE any batch colour is
// read, so the perturbation always sticks for the frame being drawn.
static void pdof_uniquify_palette() {
    if (!s_pal_r)
        return;
    for (int i = 0; i < 10; i++)
        s_pal_b[i] = (s_pal_b[i] & ~0x0f) | (i + 1);
}

// Palette index of an RGB, -1 if not a palette colour (drawgui -1 black,
// literal UI colours). Unique thanks to pdof_uniquify_palette().
static int pdof_pal_index(int r, int g, int b) {
    if (!s_pal_r)
        return -1;
    for (int i = 0; i < 10; i++)
        if (s_pal_r[i] == r && s_pal_g[i] == g && s_pal_b[i] == b)
            return i;
    return -1;
}

// ------------------------------------------------------------------ text queue
// Text is drawn with pd->graphics AFTER pdof_present() (the dither pass), so
// drawString() only queues here.
struct PdofText {
    std::string txt;
    int  x, y;          // device px, top-left
    void *font;         // LCDFont*
    bool white;         // luminance of ofSetColor at draw time
    int  fontsize;      // logical size class, for texture capture
};
static std::vector<PdofText> s_textq;
static int s_last_text = -1;   // index of the most recent queue entry

// Title-screen logo bitmap (Source/images/title_logo.png, pdc-compiled):
// a 1-bit trace of the real bumpitup.ttf "SUPER HEXAGON" wordmark, since
// Playdate has no on-device TTF rasterizer. Anchor is the logical (768x480)
// top-left where the crop was taken from a verified-faithful desktop
// screenshot (menu_wheel golden, frame 20) — gfx mode 0's design_w/h
// (768x480) match this port's fixed logical canvas exactly, so the position
// is a title-screen constant, not something worth plumbing from gameclass.
static void  *s_logo_bitmap = 0;
static bool   s_logo_loaded = false;
static bool   s_logo_queued = false;
static const float LOGO_LOGICAL_X = 175.0f, LOGO_LOGICAL_Y = 125.0f;
// asset pixel size, baked in at a uniform 0.5x from the logical crop —
// drawn with drawScaledBitmap so it still fills its intended logical
// footprint (460x143) once mapped through the fill transform's per-axis
// scale, same as every other draw call.
static const int   LOGO_W = 230, LOGO_H = 72;
static const float LOGO_SRC_SCALE = 0.5f;

// Crank indicator (below), ported from CoreLibs/ui/crankIndicator.lua —
// there is no C API equivalent, it's a Lua-only CoreLibs widget. Assets are
// the stock SDK ones, unscaled ("1x": Playdate hardware has no
// display-scale concept, so the Lua code's scale-2/4/8 variants never apply
// here). Sequence, 50ms/frame: a 14-frame "Use the Crank!" bubble, then a
// 12-frame looping rotation animation drawn from a table image (cols=52
// rows=38 per cell, matching the asset's "-table-52-38" filename pdc slices
// by), then back to the text — matching the original's cadence exactly
// since it's the same asset + the same 50ms-per-frame step.
static void  *s_crank_bubble = 0;
static void  *s_crank_text   = 0;
static void  *s_crank_frames = 0;   // LCDBitmapTable*
static bool   s_crank_loaded  = false;
static bool   s_crank_queued  = false;
static int    s_crank_frame   = 0;      // 0-based, wraps at CRANK_TOTAL_FRAMES
static bool   s_marker_on     = false;  // crank-helper markers (persist across frames)
static int    s_marker_rot    = 0;      // screen angle (deg) of the solid marker
static unsigned s_crank_last_ms = 0;
static const int CRANK_TEXT_FRAMES  = 14;
static const int CRANK_ROT_FRAMES   = 12;
static const int CRANK_TOTAL_FRAMES = CRANK_TEXT_FRAMES + CRANK_ROT_FRAMES * 3;
static const int CRANK_BUBBLE_W = 88, CRANK_BUBBLE_H = 52;
static const int CRANK_TEXT_W   = 56, CRANK_TEXT_H   = 32;
static const int CRANK_FRAME_W  = 52, CRANK_FRAME_H  = 38;
static const int CRANK_TEXT_OFFSET = 76;   // horizontal centring column, unflipped/1x
static const int CRANK_Y = 210;            // indicator's vertical centre, unflipped/1x

// ---------------------------------------------------------------------- fonts
// Playdate system fonts by device pixel size. Loaded lazily on first use.
struct PdofFont { const char *path; void *font; };
static PdofFont s_fonts[] = {
    { "/System/Fonts/Roobert-10-Bold.pft",    0 },   // logical ~12  (dev ~6-8)
    { "/System/Fonts/Roobert-11-Bold.pft",    0 },   // logical ~20  (dev ~10)
    { "/System/Fonts/Roobert-20-Medium.pft",  0 },   // logical ~38  (dev ~19)
    { "/System/Fonts/Roobert-24-Medium.pft",  0 },   // logical 51+  (dev ~25+)
};

static void *pdof_font_for(int logical_px) {
    int idx;
    float dev = (float)logical_px * PDOF_SCALE_Y;
    if      (dev <= 8.0f)  idx = 0;
    else if (dev <= 14.0f) idx = 1;
    else if (dev <= 21.0f) idx = 2;
    else                   idx = 3;
    if (!s_fonts[idx].font) {
        const char *err = 0;
        s_fonts[idx].font = s_pd->graphics->loadFont(s_fonts[idx].path, &err);
        if (!s_fonts[idx].font)
            s_pd->system->logToConsole("pdof: loadFont(%s) failed: %s",
                                       s_fonts[idx].path, err ? err : "?");
    }
    return s_fonts[idx].font;
}

// ------------------------------------------------------------------- lifecycle
void pdof_init(PlaydateAPI *pd) {
    s_pd = pd;
    s_start_ms = pd->system->getCurrentTimeMilliseconds();
    srand(s_start_ms | 1u);
    s_textq.reserve(64);
}

void pdof_begin_frame() {
    s_textq.clear();
    s_last_text = -1;
    s_logo_queued = false;
    s_crank_queued = false;
}

void pdof_queue_title_logo() {
    if (!s_logo_loaded) {
        s_logo_loaded = true;
        const char *err = 0;
        s_logo_bitmap = s_pd->graphics->loadBitmap("images/title_logo", &err);
        if (!s_logo_bitmap)
            s_pd->system->logToConsole("pdof: loadBitmap(title_logo) failed: %s",
                                       err ? err : "?");
    }
    if (s_logo_bitmap)
        s_logo_queued = true;
}

// ------------------------------------------------------------ crank indicator
void pdof_queue_crank_indicator() {
    if (!s_crank_loaded) {
        s_crank_loaded = true;
        const char *err = 0;
        s_crank_bubble = s_pd->graphics->loadBitmap("images/crank-notice-bubble", &err);
        if (!s_crank_bubble)
            s_pd->system->logToConsole("pdof: loadBitmap(crank-notice-bubble) failed: %s",
                                       err ? err : "?");
        s_crank_text = s_pd->graphics->loadBitmap("images/crank-notice-text", &err);
        if (!s_crank_text)
            s_pd->system->logToConsole("pdof: loadBitmap(crank-notice-text) failed: %s",
                                       err ? err : "?");
        /* pdc strips the "-table-52-38" sizing suffix from the runtime name:
         * the source crank-frames-table-52-38.png compiles to crank-frames.pdt,
         * loaded as "crank-frames" (with the suffix it returns null and the
         * rotation frames silently never draw — only the text was showing). */
        s_crank_frames = s_pd->graphics->loadBitmapTable("images/crank-frames", &err);
        if (!s_crank_frames)
            s_pd->system->logToConsole("pdof: loadBitmapTable(crank-frames) failed: %s",
                                       err ? err : "?");
    }
    if (!s_crank_bubble)
        return;
    unsigned now = s_pd->system->getCurrentTimeMilliseconds();
    if (s_crank_last_ms == 0 || now - s_crank_last_ms > 1000) {
        s_crank_frame = 0;          // (re)start: first queue, or a >1s gap
        s_crank_last_ms = now;
    }
    while (now - s_crank_last_ms >= 50) {
        s_crank_last_ms += 50;
        s_crank_frame = (s_crank_frame + 1) % CRANK_TOTAL_FRAMES;
    }
    s_crank_queued = true;
}

void pdof_set_border_marker(int on, int marker_screen_deg) {
    s_marker_on = on != 0;
    s_marker_rot = marker_screen_deg;
}

static bool s_invert = false;    // hyper colour-reversal: flip the dithered scene
void pdof_set_invert(int on) { s_invert = on != 0; }

static bool s_ending = false;    // secret ending: raw-luminance passthrough (no paper/ink forcing)
void pdof_set_ending(int on) { s_ending = on != 0; }

// Dither the 8-bit frame straight onto the 1-bit LCD (2x2 ordered matrix,
// same thresholds the SDL fork used) and mark it dirty once.
/* Debug/capture export: the pre-dither 8-bit gray scene framebuffer.
 * tools/make_card.sh captures these REAL grays (hostpd -G) so its re-dither
 * at card scale starts from the same flat tone values the device dithers —
 * reconstructing grays from the 1-bit dump can't do that (upscaling a
 * dithered pattern leaves it oscillating, and re-thresholding beats it
 * against the new grid). */
extern "C" const unsigned char *pdof_debug_grayfb(void) { return s_fb; }

void pdof_present() {
    static const unsigned char bayer2[2][2] = {{51, 206}, {153, 102}};
    // hyper colour-reversal: flip every scene bit (HUD is drawn after, untouched)
    const uint8_t inv = s_invert ? 0xffu : 0x00u;
    uint8_t *frame = s_pd->graphics->getFrame();
    for (int y = 0; y < FB_H; y++) {
        const unsigned char *row = s_fb + y * FB_W;
        uint8_t *out = frame + y * LCD_ROWSIZE;
        const unsigned char t0 = bayer2[0][y & 1];
        const unsigned char t1 = bayer2[1][y & 1];
        // Branchless: a bare comparison is already 0/1, so shift-and-OR
        // packs the byte with no per-pixel branch (8 unpredictable
        // data-dependent branches here showed up as the single largest
        // per-frame cost under profiling — this loop runs 96000 times/frame).
        for (int bx = 0; bx < FB_W / 8; bx++) {
            const unsigned char *p = row + bx * 8;
            out[bx] = (uint8_t)(((p[0] >= t0) << 7) | ((p[1] >= t1) << 6) |
                                ((p[2] >= t0) << 5) | ((p[3] >= t1) << 4) |
                                ((p[4] >= t0) << 3) | ((p[5] >= t1) << 2) |
                                ((p[6] >= t0) << 1) | ((p[7] >= t1) << 0)) ^ inv;
        }
    }
    s_pd->graphics->markUpdatedRows(0, FB_H - 1);
}

// Flat-colour scanline fill, sampling at pixel centres (consistent rule keeps
// shared triangle edges watertight).
static void pdof_fill_tri(float x0, float y0, float x1, float y1,
                          float x2, float y2, unsigned char c) {
    float ymin = y0 < y1 ? (y0 < y2 ? y0 : y2) : (y1 < y2 ? y1 : y2);
    float ymax = y0 > y1 ? (y0 > y2 ? y0 : y2) : (y1 > y2 ? y1 : y2);
    int ya = (int)ceilf(ymin - 0.5f); if (ya < 0) ya = 0;
    int yb = (int)floorf(ymax - 0.5f); if (yb > FB_H - 1) yb = FB_H - 1;
    const float ex[3][4] = {{x0, y0, x1, y1}, {x1, y1, x2, y2}, {x2, y2, x0, y0}};
    // Per-edge dx/dy, computed once instead of once per scanline (a
    // triangle spanning N rows did up to 3N divisions — this is 3 total).
    // Division showed up as the second-largest per-frame profiling cost
    // after the dither loop above; this is the same math, just not
    // redundantly re-divided by the same (by-ay) on every row.
    float slope[3];
    for (int e = 0; e < 3; e++) {
        float dy = ex[e][3] - ex[e][1];
        slope[e] = (dy != 0.0f) ? (ex[e][2] - ex[e][0]) / dy : 0.0f;
    }
    for (int y = ya; y <= yb; y++) {
        float yc = (float)y + 0.5f;
        float xl = 1e9f, xr = -1e9f;
        for (int e = 0; e < 3; e++) {
            float ax = ex[e][0], ay = ex[e][1], by = ex[e][3];
            if ((ay <= yc && by > yc) || (by <= yc && ay > yc)) {
                float x = ax + (yc - ay) * slope[e];
                if (x < xl) xl = x;
                if (x > xr) xr = x;
            }
        }
        if (xr < xl)
            continue;
        int xa = (int)ceilf(xl - 0.5f); if (xa < VIEW_X0) xa = VIEW_X0;
        int xb2 = (int)floorf(xr - 0.5f); if (xb2 > VIEW_X1) xb2 = VIEW_X1;
        if (xb2 >= xa)
            memset(s_fb + y * FB_W + xa, c, (size_t)(xb2 - xa + 1));
    }
}

void pdof_flush_text() {
    if (s_textq.empty() && !s_logo_queued && !s_crank_queued)
        return;
    // Runs after the dither pass, so the 1-bit frame under each string is
    // known: sample it and draw white glyphs on mostly-dark ground, black on
    // mostly-light — game-supplied text colours can't be trusted onto the
    // tone-mapped scene (white hints over light paper, palette-dark values
    // over black panels were both invisible).
    uint8_t *frame = s_pd->graphics->getFrame();
    if (s_logo_queued) {
        int lx = (int)(LOGO_LOGICAL_X * PDOF_SCALE_X + PDOF_OFFX);
        int ly = (int)(LOGO_LOGICAL_Y * PDOF_SCALE_Y + PDOF_OFFY);
        // the asset is baked at a uniform 0.5x; drawScaledBitmap makes up
        // the difference to the fill transform's (possibly non-uniform)
        // per-axis scale so it still covers its intended logical footprint.
        float xscale = PDOF_SCALE_X / LOGO_SRC_SCALE;
        float yscale = PDOF_SCALE_Y / LOGO_SRC_SCALE;
        int dispW = (int)((float)LOGO_W * xscale);
        int dispH = (int)((float)LOGO_H * yscale);
        int white = 0, total = 0;
        for (int y = ly < 0 ? 0 : ly; y < ly + dispH && y < 240; y += 3)
            for (int x = lx < 0 ? 0 : lx; x < lx + dispW && x < 400; x += 3) {
                white += (frame[y * 52 + x / 8] >> (7 - (x & 7))) & 1;
                total++;
            }
        s_pd->graphics->setDrawMode(white * 3 < total ? kDrawModeFillWhite
                                                        : kDrawModeFillBlack);
        s_pd->graphics->drawScaledBitmap((LCDBitmap *)s_logo_bitmap, lx, ly,
                                         xscale, yscale);
    }
    if (s_crank_queued && s_crank_bubble) {
        // opaque black bubble underneath, white line-art on top — both
        // fully self-contained (no dithered-background sampling needed,
        // unlike text/the logo, which have to guess ink polarity).
        int bx = FB_W - CRANK_BUBBLE_W;
        int by = CRANK_Y - CRANK_BUBBLE_H / 2;
        s_pd->graphics->setDrawMode(kDrawModeCopy);
        s_pd->graphics->drawBitmap((LCDBitmap *)s_crank_bubble, bx, by, kBitmapUnflipped);
        if (s_crank_frame < CRANK_TEXT_FRAMES) {
            if (s_crank_text)
                s_pd->graphics->drawBitmap((LCDBitmap *)s_crank_text,
                    bx + (CRANK_TEXT_OFFSET - CRANK_TEXT_W) / 2,
                    by + (CRANK_BUBBLE_H - CRANK_TEXT_H) / 2, kBitmapUnflipped);
        } else if (s_crank_frames) {
            int idx = (s_crank_frame - CRANK_TEXT_FRAMES) % CRANK_ROT_FRAMES;
            LCDBitmap *frame_bmp = s_pd->graphics->getTableBitmap(
                (LCDBitmapTable *)s_crank_frames, idx);
            if (frame_bmp)
                s_pd->graphics->drawBitmap(frame_bmp,
                    bx + (CRANK_TEXT_OFFSET - CRANK_FRAME_W) / 2,
                    by + (CRANK_BUBBLE_H - CRANK_FRAME_H) / 2, kBitmapUnflipped);
        }
    }
    if (s_marker_on) {
        // Crank helpers: two triangles marking the crank's frame — the solid
        // black one at the driver-supplied screen angle (= where the player
        // sits with the crank at 0), black outline w/ white fill 180 degrees
        // opposite. Screen angle psi maps to direction (sin psi, cos psi)
        // (transformscene: screeny uses +cos), so psi=0 = bottom of screen,
        // psi=180 = top. The base rides an ELLIPSE
        // inset a constant margin from the screen rectangle (not a circle —
        // the 400x240 screen is wider than tall, and a circle bounded by the
        // height left the markers ~100px shy of the E/W edges), so they move
        // radially in and out with the angle, hugging the border all the way
        // round. Tip points MK_H inward at the centre. Drawn post-dither
        // (solid) so they read on either ground.
        const float MK_A = 184.0f;   // horizontal semi-axis (200 - 16 margin)
        const float MK_B = 104.0f;   // vertical   semi-axis (120 - 16 margin)
        const float MK_H = 16.0f, MK_HW = 9.0f;
        const float cx = FB_W / 2.0f, cy = FB_H / 2.0f;
        s_pd->graphics->setDrawMode(kDrawModeCopy);
        for (int m = 0; m < 2; m++) {
            float psi = (float)(((s_marker_rot + m * 180) % 360 + 360) % 360) *
                        (float)M_PI / 180.0f;
            // base-centre point on the inset ellipse
            float bx = cx + MK_A * sinf(psi), by = cy + MK_B * cosf(psi);
            // orient along the true radial so the tip aims at the centre
            float ux = bx - cx, uy = by - cy;
            float ul = sqrtf(ux * ux + uy * uy);
            ux /= ul; uy /= ul;                      // radial unit, outward
            float tx = -uy, ty = ux;                 // tangent unit
            // outer triangle (halo/outline): ~2px beyond the inner on all sides
            int ox1 = (int)(bx + ux * 2 + tx * (MK_HW + 2));
            int oy1 = (int)(by + uy * 2 + ty * (MK_HW + 2));
            int ox2 = (int)(bx + ux * 2 - tx * (MK_HW + 2));
            int oy2 = (int)(by + uy * 2 - ty * (MK_HW + 2));
            int otx = (int)(bx - ux * (MK_H + 2));
            int oty = (int)(by - uy * (MK_H + 2));
            // inner triangle: base chord through the ellipse point, tip inward
            int ix1 = (int)(bx + tx * MK_HW);
            int iy1 = (int)(by + ty * MK_HW);
            int ix2 = (int)(bx - tx * MK_HW);
            int iy2 = (int)(by - ty * MK_HW);
            int itx = (int)(bx - ux * MK_H);
            int ity = (int)(by - uy * MK_H);
            if (m == 0) {   // scene angle 0: white halo + solid black
                s_pd->graphics->fillTriangle(otx, oty, ox1, oy1, ox2, oy2, kColorWhite);
                s_pd->graphics->fillTriangle(itx, ity, ix1, iy1, ix2, iy2, kColorBlack);
            } else {        // scene angle 180: black outline + white fill
                s_pd->graphics->fillTriangle(otx, oty, ox1, oy1, ox2, oy2, kColorBlack);
                s_pd->graphics->fillTriangle(itx, ity, ix1, iy1, ix2, iy2, kColorWhite);
            }
        }
    }
    for (size_t i = 0; i < s_textq.size(); i++) {
        PdofText &t = s_textq[i];
        if (!t.font)
            continue;
        int wpx = s_pd->graphics->getTextWidth((LCDFont *)t.font, t.txt.c_str(),
                                               t.txt.size(), kASCIIEncoding, 0);
        int hpx = s_pd->graphics->getFontHeight((LCDFont *)t.font);
        int white = 0, total = 0;
        for (int y = t.y < 0 ? 0 : t.y; y < t.y + hpx && y < 240; y += 3)
            for (int x = t.x < 0 ? 0 : t.x; x < t.x + wpx && x < 400; x += 3) {
                white += (frame[y * 52 + x / 8] >> (7 - (x & 7))) & 1;
                total++;
            }
        // black text on grey dither reads fine (user-tested); white glyphs
        // only on clearly dark ground (solid panels)
        (void)wpx;
        t.white = white * 3 < total;
        s_pd->graphics->setFont((LCDFont *)t.font);
        s_pd->graphics->setDrawMode(t.white ? kDrawModeFillWhite : kDrawModeFillBlack);
        s_pd->graphics->drawText(t.txt.c_str(), t.txt.size(), kASCIIEncoding, t.x, t.y);
    }
    s_pd->graphics->setDrawMode(kDrawModeCopy);
    s_textq.clear();
    s_last_text = -1;
}

// ------------------------------------------------------------------- logging
void pdof_log(const std::string &msg) {
    if (s_pd)
        s_pd->system->logToConsole("%s", msg.c_str());
}

void ofLog(ofLogLevel, const char *fmt, ...) {
    if (!s_pd)
        return;
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    s_pd->system->logToConsole("%s", buf);
}

void ofLog(ofLogLevel, const std::string &msg) { pdof_log(msg); }

// ------------------------------------------------------------- batch renderer
ofxShapeBatchRenderer::ofxShapeBatchRenderer(SHAPEMODE_t, int numPerLayer, int) {
    red = green = blue = alpha = 255;
    tris.reserve((size_t)numPerLayer * 3);
}

ofxShapeBatchRenderer::~ofxShapeBatchRenderer() {}

void ofxShapeBatchRenderer::setColor(int r, int g, int b, int a) {
    red = r; green = g; blue = b; alpha = a;
}

bool ofxShapeBatchRenderer::addTriangle(ofPoint a, ofPoint b, ofPoint c, int) {
    V v;
    v.r = (unsigned char)red;
    v.g = (unsigned char)green;
    v.b = (unsigned char)blue;
    v.a = (unsigned char)alpha;
    v.x = a.x * PDOF_SCALE_X + PDOF_OFFX; v.y = a.y * PDOF_SCALE_Y + PDOF_OFFY; tris.push_back(v);
    v.x = b.x * PDOF_SCALE_X + PDOF_OFFX; v.y = b.y * PDOF_SCALE_Y + PDOF_OFFY; tris.push_back(v);
    v.x = c.x * PDOF_SCALE_X + PDOF_OFFX; v.y = c.y * PDOF_SCALE_Y + PDOF_OFFY; tris.push_back(v);
    return true;
}

void ofxShapeBatchRenderer::clear() {
    tris.clear();
}

// Distinct colours of one frame (palette entries + background); tiny.
// `first` is the index of the first batch triangle painted with the colour
// (-1 for the background clear), because the scene is painter's-ordered:
// background sector wedges are always the opening triangles.
struct PdofTone { unsigned key; int lum; int first; unsigned char out; };

static int pdof_tone_collect(PdofTone *tones, int n, int cap,
                             int r, int g, int b, int first) {
    unsigned key = ((unsigned)r << 16) | ((unsigned)g << 8) | (unsigned)b;
    for (int i = 0; i < n; i++)
        if (tones[i].key == key) {
            if (first < tones[i].first)
                tones[i].first = first;
            return n;
        }
    if (n < cap) {
        tones[n].key = key;
        tones[n].lum = pdof_lum(r, g, b);
        tones[n].first = first;
        tones[n].out = (unsigned char)tones[n].lum;
        n++;
    }
    return n;
}

static unsigned char pdof_tone_out(const PdofTone *tones, int n,
                                   int r, int g, int b) {
    unsigned key = ((unsigned)r << 16) | ((unsigned)g << 8) | (unsigned)b;
    for (int i = 0; i < n; i++)
        if (tones[i].key == key)
            return tones[i].out;
    return (unsigned char)pdof_lum(r, g, b);
}

void ofxShapeBatchRenderer::draw() {
    // consume the deferred ofBackground clear first, so the whole frame
    // (background included) goes through one consistent tone assignment
    PdofTone tones[16];
    int ntones = 0;

#if PDOF_TONEMAP
    // "Paper vs ink" by PALETTE INDEX: the game paints background wedges with
    // palette entries 0/1 (setpoint colour flag `level & 1`) and everything
    // else — walls (6/7), player, centre hexagon, menu accents — with higher
    // indices. Each distinct colour is matched against the live light_r/g/b
    // tables, which is exact where area (thick walls out-area a wedge colour)
    // and draw-order (wall colours appear early on some stages) both
    // misclassified. Polarity is FIXED, readability-first: paper is always
    // light, ink always dark — honouring dark palettes made levels 2/3
    // unreadable on the LCD.
    if (s_bg_pending)
        ntones = pdof_tone_collect(tones, ntones, 16, s_bg[0], s_bg[1], s_bg[2], -1);
    for (size_t i = 0; i < tris.size(); i += 3)
        ntones = pdof_tone_collect(tones, ntones, 16,
                                   tris[i].r, tris[i].g, tris[i].b, (int)(i / 3));
    if (ntones >= 2) {
        // sort by luminance (ascending)
        for (int i = 1; i < ntones; i++) {
            PdofTone t = tones[i];
            int j = i - 1;
            while (j >= 0 && tones[j].lum > t.lum) { tones[j + 1] = tones[j]; j--; }
            tones[j + 1] = t;
        }

        // Convergence: while the palette's colours have collapsed toward one
        // another (death white-flash, fades, mid-swap), map by RAW luminance
        // so flashes flash and fades fade; the fixed readable mapping resumes
        // once the colours separate again.
        if (!s_ending && tones[ntones - 1].lum - tones[0].lum >= 48) {
            // paper, brightest first: 255 / 176 / 128 (100%, 75%, 50% white);
            // ink: always solid black — splitting ink across dither levels
            // left walls at 25% grey whenever a darker ink was on screen.
            // Palette entry 4 is UI-only (the arrow buttons' inner panel —
            // never seen in-run on any stage): keep it white so the literal-
            // black arrowhead drawn on top of it stays visible.
            static const unsigned char paperTone[3] = {255, 176, 128};
            int pi = 0;
            for (int i = ntones - 1; i >= 0; i--) {     // luminance descending
                int r = (int)(tones[i].key >> 16) & 0xff;
                int g = (int)(tones[i].key >> 8) & 0xff;
                int b = (int)tones[i].key & 0xff;
                int idx = pdof_pal_index(r, g, b);
                if (idx == 0 || idx == 1 || idx == 8) {
                    // 8 = the third wedge shade odd side-counts need (autopal:
                    // avg of 0 and 1) — ink'ing it blacked out one pentagon
                    // sector at the 6->5 morph
                    tones[i].first = 1;                 // reuse as class
                    tones[i].out = paperTone[pi < 3 ? pi++ : 2];
                } else if (idx == 4) {
                    tones[i].first = 1;
                    tones[i].out = 255;
                } else {
                    tones[i].first = 0;
                    tones[i].out = 0;
                }
            }
        }
#if PDOF_TONE_DEBUG
        static int dbg_frame = 0;
        if ((++dbg_frame % 50) == 0) {
            fprintf(stderr, "[tones] f~%d:", dbg_frame);
            for (int i = 0; i < ntones; i++)
                fprintf(stderr, " %06x(l%d,%s->%d)", tones[i].key, tones[i].lum,
                        tones[i].first ? "P" : "I", tones[i].out);
            fprintf(stderr, "\n");
        }
#endif
    }
#endif

    if (s_bg_pending) {
        unsigned char g = pdof_tone_out(tones, ntones, s_bg[0], s_bg[1], s_bg[2]);
        memset(s_fb, g, sizeof s_fb);
        s_bg_pending = false;
    }
    for (size_t i = 0; i < tris.size(); i += 3) {
        unsigned char g = pdof_tone_out(tones, ntones,
                                        tris[i].r, tris[i].g, tris[i].b);
        pdof_fill_tri(tris[i].x, tris[i].y, tris[i + 1].x, tris[i + 1].y,
                      tris[i + 2].x, tris[i + 2].y, g);
    }
}

// ----------------------------------------------------------------------- font
void ofTrueTypeFont::loadFont(std::string, int size, bool, bool, bool, float, int) {
    sizepx = size;
    lcdfont = pdof_font_for(size);
}

float ofTrueTypeFont::stringWidth(std::string s) {
    if (!lcdfont)
        return 0;
    int px = s_pd->graphics->getTextWidth((LCDFont *)lcdfont, s.c_str(), s.size(),
                                          kASCIIEncoding, 0);
    return (float)px / PDOF_SCALE_X;
}

float ofTrueTypeFont::stringHeight(std::string) {
    if (!lcdfont)
        return 0;
    return (float)s_pd->graphics->getFontHeight((LCDFont *)lcdfont) / PDOF_SCALE_Y;
}

// Playdate-ised hint strings: the desktop keys don't exist here. Returns
// false to drop a string entirely (keys with no Playdate equivalent).
static bool pdof_remap_text(std::string &s) {
    if (s == "TAB - HIGH SCORES" || s == "ESC - QUIT" || s == "C - CLEAR RECORDS")
        return false;
    if (s == "PRESS LEFT AND RIGHT KEYS") {   // tutorial hint, first line
        s = "ROTATE THE CRANK";
        return true;
    }
    static const char *const from[] = {"SPACE", "ESC"};
    static const char *const to[]   = {"A",     "B"};
    for (int i = 0; i < 2; i++) {
        size_t pos;
        while ((pos = s.find(from[i])) != std::string::npos)
            s.replace(pos, strlen(from[i]), to[i]);
    }
    return true;
}

void ofTrueTypeFont::drawString(std::string s, float x, float y) {
    if (!pdof_remap_text(s))
        return;
    // oF draws from the baseline; pd->graphics draws from the top-left.
    PdofText t;
    t.txt  = s;
    t.font = lcdfont;
    int hpx = lcdfont ? s_pd->graphics->getFontHeight((LCDFont *)lcdfont) : 0;
    t.x = (int)(x * PDOF_SCALE_X + PDOF_OFFX);
    t.y = (int)(y * PDOF_SCALE_Y + PDOF_OFFY) - hpx;
    t.white = true;    // final colour picked at flush by sampling the dither
    t.fontsize = sizepx;
    s_textq.push_back(t);
    s_last_text = (int)s_textq.size() - 1;
}

// -------------------------------------------------------------------- texture
// See ofMain.h: a "texture" records the last string drawn before the screen
// grab, instead of pixels. Capturing also unqueues that string's on-screen
// draw (the GL build overdraws it next frame anyway).
void ofTexture::loadScreenData(int, int, int _w, int _h) {
    allocated = true;
    w = (float)_w;
    h = (float)_h;
    if (s_last_text >= 0 && s_last_text < (int)s_textq.size()) {
        txt = s_textq[(size_t)s_last_text].txt;
        fontsize = s_textq[(size_t)s_last_text].fontsize;
        s_textq.erase(s_textq.begin() + s_last_text);
        s_last_text = -1;
    }
}

void ofTexture::draw(float x, float y) {
    if (txt.empty())
        return;
    ofTrueTypeFont f;
    f.sizepx = fontsize;
    f.lcdfont = pdof_font_for(fontsize);
    // ofTexture::draw takes a top-left corner; drawString expects a baseline.
    float baseline = f.lcdfont
        ? (float)s_pd->graphics->getFontHeight((LCDFont *)f.lcdfont) / PDOF_SCALE_Y
        : 0.0f;
    f.drawString(txt, x, y + baseline);
}

// ---------------------------------------------------------------------- sound
// FilePlayer for streamed music, AudioSample+SamplePlayer for SFX. Paths come
// in as the desktop's relative asset paths ("data/sounds/begin.ogg"); strip
// the extension and let pd->file find the pdc-packed .pda next to the pdx
// layout ("data/sounds/begin").
static std::string pdof_soundpath(const std::string &p) {
    std::string s = p;
    size_t dot = s.rfind('.');
    size_t slash = s.rfind('/');
    if (dot != std::string::npos && (slash == std::string::npos || dot > slash))
        s.erase(dot);
    return s;
}

void ofSoundPlayer::loadSound(std::string path, bool stream) {
    std::string p = pdof_soundpath(path);
    if (stream) {
        FilePlayer *fp = s_pd->sound->fileplayer->newPlayer();
        if (s_pd->sound->fileplayer->loadIntoPlayer(fp, p.c_str()) == 0) {
            s_pd->system->logToConsole("pdof: music missing: %s", p.c_str());
            s_pd->sound->fileplayer->freePlayer(fp);
            return;
        }
        player = fp;
        kind = 1;
    } else {
        AudioSample *smp = s_pd->sound->sample->load(p.c_str());
        if (!smp) {
            s_pd->system->logToConsole("pdof: sfx missing: %s", p.c_str());
            return;
        }
        SamplePlayer *sp = s_pd->sound->sampleplayer->newPlayer();
        s_pd->sound->sampleplayer->setSample(sp, smp);
        sample = smp;
        player = sp;
        kind = 2;
    }
}

void ofSoundPlayer::setLoop(bool b) { looping = b; }

void ofSoundPlayer::play() {
    if (kind == 1)
        s_pd->sound->fileplayer->play((FilePlayer *)player, looping ? 0 : 1);
    else if (kind == 2)
        s_pd->sound->sampleplayer->play((SamplePlayer *)player, looping ? 0 : 1, 1.0f);
}

void ofSoundPlayer::stop() {
    if (kind == 1)
        s_pd->sound->fileplayer->stop((FilePlayer *)player);
    else if (kind == 2)
        s_pd->sound->sampleplayer->stop((SamplePlayer *)player);
}

void ofSoundPlayer::setVolume(float v) {
    if (kind == 1)
        s_pd->sound->fileplayer->setVolume((FilePlayer *)player, v, v);
    else if (kind == 2)
        s_pd->sound->sampleplayer->setVolume((SamplePlayer *)player, v, v);
}

void ofSoundPlayer::setPositionMS(int ms) {
    if (kind == 1)
        s_pd->sound->fileplayer->setOffset((FilePlayer *)player, (float)ms / 1000.0f);
    else if (kind == 2)
        s_pd->sound->sampleplayer->setOffset((SamplePlayer *)player, (float)ms / 1000.0f);
}

int ofSoundPlayer::getPositionMS() {
    if (kind == 1)
        return (int)(s_pd->sound->fileplayer->getOffset((FilePlayer *)player) * 1000.0f);
    if (kind == 2)
        return (int)(s_pd->sound->sampleplayer->getOffset((SamplePlayer *)player) * 1000.0f);
    return 0;
}

void ofSoundSetVolume(float v) {
    s_pd->sound->channel->setVolume(s_pd->sound->getDefaultChannel(), v);
}

// ----------------------------------------------------------- settings (pd->file)
// Flat key=value lines in the app's Data directory. The desktop paths arrive
// as "/settings.dat" (userpath with an empty user dir) — strip the slash.
static std::string pdof_datapath(const std::string &p) {
    return (!p.empty() && p[0] == '/') ? p.substr(1) : p;
}

bool ofxXmlSettings::loadFile(const std::string &path) {
    SDFile *f = s_pd->file->open(pdof_datapath(path).c_str(), kFileReadData);
    if (!f)
        return false;
    std::string body;
    char buf[1024];
    int n;
    while ((n = s_pd->file->read(f, buf, sizeof buf)) > 0)
        body.append(buf, (size_t)n);
    s_pd->file->close(f);

    kv.clear();
    size_t pos = 0;
    while (pos < body.size()) {
        size_t eol = body.find('\n', pos);
        if (eol == std::string::npos)
            eol = body.size();
        std::string line = body.substr(pos, eol - pos);
        pos = eol + 1;
        size_t eq = line.find('=');
        if (eq != std::string::npos && eq > 0)
            kv[line.substr(0, eq)] = line.substr(eq + 1);
    }
    return true;
}

bool ofxXmlSettings::saveFile(const std::string &path) {
    SDFile *f = s_pd->file->open(pdof_datapath(path).c_str(), kFileWrite);
    if (!f)
        return false;
    for (std::map<std::string, std::string>::iterator it = kv.begin(); it != kv.end(); ++it) {
        std::string line = it->first + "=" + it->second + "\n";
        s_pd->file->write(f, line.c_str(), (unsigned)line.size());
    }
    s_pd->file->close(f);
    return true;
}

// gameclass.cpp's score IO builds its paths with flibit's getUserDir helper;
// on Playdate the Data dir is implicit, so the "user dir" is empty.
void getUserDir(char *buf) { buf[0] = 0; }

// -------------------------------------------------------------- free functions
// oF 0.7.1 semantics: max * rand() / (RAND_MAX + 1).
float ofRandom(float max) {
    return max * (float)rand() / ((float)RAND_MAX + 1.0f);
}

float ofRandom(float min, float max) {
    return min + (max - min) * (float)rand() / ((float)RAND_MAX + 1.0f);
}

int ofToInt(const std::string &s) { return atoi(s.c_str()); }

std::vector<std::string> ofSplitString(const std::string &s, const std::string &delim) {
    std::vector<std::string> out;
    if (delim.empty()) {
        out.push_back(s);
        return out;
    }
    size_t pos = 0;
    for (;;) {
        size_t hit = s.find(delim, pos);
        if (hit == std::string::npos) {
            out.push_back(s.substr(pos));
            return out;
        }
        out.push_back(s.substr(pos, hit - pos));
        pos = hit + delim.size();
    }
}

std::string ofToDataPath(std::string path, bool) { return path; }
void ofDisableDataPath() {}

int ofGetWidth()        { return LOGICAL_W; }
int ofGetHeight()       { return LOGICAL_H; }
int ofGetScreenWidth()  { return LOGICAL_W; }
int ofGetScreenHeight() { return LOGICAL_H; }

unsigned long ofGetElapsedTimeMillis() {
    return (unsigned long)(s_pd->system->getCurrentTimeMilliseconds() - s_start_ms);
}

float ofGetElapsedTimef() {
    return (float)ofGetElapsedTimeMillis() / 1000.0f;
}

void ofBackground(int r, int g, int b, int) {
    // The game calls this right before it fills+flushes the batch, so the
    // clear can be deferred into the flush — where the background colour
    // joins the frame's tone-mapping (see ofxShapeBatchRenderer::draw).
    pdof_uniquify_palette();
    // the caller read light[0] before the perturbation; re-read it so the
    // clear matches palette index 0 exactly
    if (s_pal_r) { r = s_pal_r[0]; g = s_pal_g[0]; b = s_pal_b[0]; }
    s_bg[0] = (unsigned char)r;
    s_bg[1] = (unsigned char)g;
    s_bg[2] = (unsigned char)b;
    s_bg_pending = true;
}

void ofSetColor(int r, int g, int b, int a) {
    s_col[0] = (unsigned char)r;
    s_col[1] = (unsigned char)g;
    s_col[2] = (unsigned char)b;
    s_col[3] = (unsigned char)a;
}

void ofRect(float x, float y, float w, float h) {
    int xa = (int)(x * PDOF_SCALE_X + PDOF_OFFX);
    int ya = (int)(y * PDOF_SCALE_Y + PDOF_OFFY);
    int xb = xa + (int)(w * PDOF_SCALE_X);
    int yb = ya + (int)(h * PDOF_SCALE_Y);
    if (xa < 0) xa = 0;
    if (ya < 0) ya = 0;
    if (xb > FB_W) xb = FB_W;
    if (yb > FB_H) yb = FB_H;
    unsigned char g = (unsigned char)pdof_lum(s_col[0], s_col[1], s_col[2]);
    for (int yy = ya; yy < yb; yy++)
        memset(s_fb + yy * FB_W + xa, g, (size_t)(xb > xa ? xb - xa : 0));
}

// The desktop letterbox path never triggers here (window == logical space),
// so the matrix stack can be a stub.
void ofPushMatrix() {}
void ofPopMatrix() {}
void ofTranslate(float, float, float) {}
void ofScale(float, float, float) {}

// window/system no-ops on a fixed 400x240 LCD
void ofSetFrameRate(int) {}                 // the driver owns pacing
void ofSetVerticalSync(bool) {}
void ofSetWindowTitle(std::string) {}
void ofSetWindowPosition(int, int) {}
void ofSetEscapeQuitsApp(bool) {}
void ofToggleFullscreen() {}
void ofShowCursor() {}
void ofHideCursor() {}
void ofExit(int) {
    static bool warned;
    if (!warned && s_pd) {
        s_pd->system->logToConsole("pdof: ofExit ignored (no quit on Playdate)");
        warned = true;
    }
}
void ofLaunchBrowser(std::string url) {
    if (s_pd) s_pd->system->logToConsole("pdof: browser: %s", url.c_str());
}

// ==================================================================== keyboard
// Port of CoreLibs/keyboard.lua (playdate.keyboard). See pdof.h. Everything is
// in DEVICE space (400x240) and drawn after the dither pass, like the crank
// indicator — the keyboard is "designed to work at 1x display scale" only, and
// device space is exactly that. Sounds and the finest jiggle polish are the
// only things trimmed from the original.

static const char *const KB_SYMBOLS =
    "1234567890.,:;<=>?!'\"#$%&()*+-/|\\[]^_`{}~@";   // 42, matches upstream

enum { KBC_SYMBOLS = 0, KBC_UPPER = 1, KBC_LOWER = 2, KBC_MENU = 3 };
enum { KBM_SPACE = 0, KBM_OK = 1, KBM_DELETE = 2, KBM_CANCEL = 3 };
enum { KBA_NONE = 0, KBA_SHOW, KBA_HIDE, KBA_SEL_UP, KBA_SEL_DOWN };

static const int KB_DISPLAY_W = 400, KB_DISPLAY_H = 240;
static const int KB_ROW_H = 38;
static const int KB_COL_W[4]   = { 36, 36, 36, 50 };
static const int KB_COL_POS[4] = { 12, 48, 84, 120 };           // left margin 12
static const int KB_WIDTH = 8 + 36 * 3 + 50 + 12;               // 178
static const int KB_SEL_Y = KB_DISPLAY_H / 2 - KB_ROW_H / 2 - 2; // 99
static const size_t KB_MAX_LEN = 15;                            // matches the game's username cap

static bool s_kb_visible = false, s_kb_just_opened = false, s_kb_ok = false;
static int  s_kb_sel_col = KBC_UPPER, s_kb_last_typed_col = KBC_UPPER;
static int  s_kb_sel_idx[4] = { 0, 0, 0, KBM_OK };
static std::string s_kb_text, s_kb_original;

static int      s_kb_anim = KBA_NONE;
static unsigned s_kb_anim_start = 0, s_kb_anim_dur = 0, s_kb_anim_time = 0;
static float    s_kb_rect_x = KB_DISPLAY_W, s_kb_rect_w = 0;
static float    s_kb_sel_yoff = 0, s_kb_sel_start_y = 0;
static int      s_kb_scroll_delay = 0, s_kb_key_delay = 0;
static bool     s_kb_scrolling_v = false;
static float    s_kb_crank_accum = 0;
static int      s_kb_row_jiggle = 0, s_kb_col_jiggle = 0, s_kb_row_shift = 0;
static unsigned s_kb_last_key_ms = 0;

static bool       s_kb_loaded = false;
static LCDFont   *s_kb_font = 0;
static LCDBitmap *s_kb_menu[4] = { 0, 0, 0, 0 };

void pdof_keyboard_hide();   // defined below; kb_enter() calls it (OK/CANCEL)

static int   kb_count(int c) { return c == KBC_SYMBOLS ? 42 : c == KBC_MENU ? 4 : 26; }
static int   kb_wrap(int i, int n) { return ((i % n) + n) % n; }
static char  kb_char(int col, int idx) {
    int n = kb_count(col); idx = kb_wrap(idx, n);
    if (col == KBC_SYMBOLS) return KB_SYMBOLS[idx];
    if (col == KBC_UPPER)   return (char)('A' + idx);
    return (char)('a' + idx);
}
static float kb_ms()      { return (float)s_pd->system->getCurrentTimeMilliseconds(); }
static float kb_linear(float t, float b, float c, float d) { return c * t / d + b; }
static float kb_outback(float t, float b, float c, float d) {
    float s = 1.70158f; t = t / d - 1.0f;
    return floorf(c * (t * t * ((s + 1.0f) * t + s) + 1.0f) + b);
}

static void kb_update_anim() {
    s_kb_anim_time = (unsigned)(kb_ms() - (float)s_kb_anim_start);
    if (s_kb_anim_time >= s_kb_anim_dur) {                 // finished
        if (s_kb_anim == KBA_SHOW)      { s_kb_rect_x = KB_DISPLAY_W - KB_WIDTH; s_kb_rect_w = KB_WIDTH; }
        else if (s_kb_anim == KBA_HIDE) { s_kb_rect_x = KB_DISPLAY_W; s_kb_rect_w = 0; s_kb_visible = false; }
        else                            { s_kb_sel_yoff = 0; }
        s_kb_anim = KBA_NONE;
    } else {
        float t = (float)s_kb_anim_time, d = (float)s_kb_anim_dur;
        if (s_kb_anim == KBA_SHOW)      { s_kb_rect_x = kb_outback(t, KB_DISPLAY_W, -(float)KB_WIDTH, d); s_kb_rect_w = KB_DISPLAY_W - s_kb_rect_x; }
        else if (s_kb_anim == KBA_HIDE) { s_kb_rect_x = kb_outback(t, (float)(KB_DISPLAY_W - KB_WIDTH), (float)KB_WIDTH, d); s_kb_rect_w = KB_DISPLAY_W - s_kb_rect_x; }
        else                            { s_kb_sel_yoff = kb_linear(t, s_kb_sel_start_y, -s_kb_sel_start_y, d); }
    }
}
static void kb_start_anim(int type, unsigned dur) {
    if (s_kb_anim != KBA_NONE) { s_kb_anim_dur = s_kb_anim_time; kb_update_anim(); }
    s_kb_anim_dur = dur; s_kb_anim = type; s_kb_anim_start = (unsigned)kb_ms(); s_kb_anim_time = 0;
}

static void kb_move_sel(int count, bool shiftRow, bool down) {
    if (s_kb_anim == KBA_SHOW || s_kb_anim == KBA_HIDE) return;
    if (s_kb_sel_col == KBC_MENU) count = 1;
    if (s_kb_sel_col == KBC_MENU && !down && s_kb_sel_idx[KBC_MENU] == 0)        { s_kb_row_jiggle = 2;  return; }
    if (s_kb_sel_col == KBC_MENU &&  down && s_kb_sel_idx[KBC_MENU] == 3)        { s_kb_row_jiggle = -2; return; }
    int n = kb_count(s_kb_sel_col);
    s_kb_sel_idx[s_kb_sel_col] = kb_wrap(s_kb_sel_idx[s_kb_sel_col] + (down ? count : -count), n);
    if (s_kb_sel_col == KBC_LOWER)      s_kb_sel_idx[KBC_UPPER] = s_kb_sel_idx[KBC_LOWER];
    else if (s_kb_sel_col == KBC_UPPER) s_kb_sel_idx[KBC_LOWER] = s_kb_sel_idx[KBC_UPPER];
    s_kb_sel_yoff += (down ? 1.0f : -1.0f) * (float)(KB_ROW_H * count);
    s_kb_sel_start_y = s_kb_sel_yoff;
    kb_start_anim(down ? KBA_SEL_DOWN : KBA_SEL_UP, 150);
    if (shiftRow) s_kb_row_shift = down ? 2 : -2;
}
static void kb_select_col(int dir) {   // -1 prev, +1 next
    if (s_kb_anim == KBA_SHOW || s_kb_anim == KBA_HIDE) return;
    s_kb_sel_col = kb_wrap(s_kb_sel_col + dir, 4);
    s_kb_col_jiggle = dir > 0 ? 2 : -2;
}
static void kb_add(char c) { if (s_kb_text.size() < KB_MAX_LEN) s_kb_text.push_back(c); }
static void kb_del()       { if (!s_kb_text.empty()) s_kb_text.erase(s_kb_text.size() - 1); }
static void kb_enter() {
    if (s_kb_sel_col == KBC_MENU) {
        switch (s_kb_sel_idx[KBC_MENU]) {
        case KBM_DELETE: kb_del(); break;
        case KBM_OK:     s_kb_ok = true;  pdof_keyboard_hide(); break;
        case KBM_SPACE:  kb_add(' '); break;
        case KBM_CANCEL: s_kb_text = s_kb_original; s_kb_ok = false; pdof_keyboard_hide(); break;
        }
    } else {
        kb_add(kb_char(s_kb_sel_col, s_kb_sel_idx[s_kb_sel_col]));
        s_kb_last_typed_col = s_kb_sel_col;
    }
}

void pdof_keyboard_show(const char *text) {
    if (s_kb_visible) return;
    if (!s_kb_loaded) {
        s_kb_loaded = true;
        const char *err = 0;
        s_kb_font = s_pd->graphics->loadFont("keyboard/Roobert-24-Keyboard-Medium", &err);
        if (!s_kb_font) s_pd->system->logToConsole("pdof: kb font load failed: %s", err ? err : "?");
        const char *names[4] = { "keyboard/menu-space", "keyboard/menu-ok",
                                 "keyboard/menu-del", "keyboard/menu-cancel" };
        for (int i = 0; i < 4; i++) {
            s_kb_menu[i] = s_pd->graphics->loadBitmap(names[i], &err);
            if (!s_kb_menu[i]) s_pd->system->logToConsole("pdof: kb bitmap %s failed: %s", names[i], err ? err : "?");
        }
    }
    s_kb_just_opened = true;
    s_kb_ok = false;
    s_kb_sel_idx[KBC_MENU] = KBM_OK;
    s_kb_sel_col = s_kb_last_typed_col;
    s_kb_original = text ? text : "";
    s_kb_text = s_kb_original;
    s_kb_crank_accum = 0;
    if (s_kb_anim != KBA_NONE) { s_kb_anim_start = 0; kb_update_anim(); }
    s_kb_visible = true;
    kb_start_anim(KBA_SHOW, 220);
}
void pdof_keyboard_hide() {
    if (s_kb_visible && s_kb_anim == KBA_NONE) kb_start_anim(KBA_HIDE, 220);
}
bool        pdof_keyboard_is_visible() { return s_kb_visible; }
bool        pdof_keyboard_ok()         { return s_kb_ok; }
const char *pdof_keyboard_text()       { return s_kb_text.c_str(); }

void pdof_keyboard_update(unsigned buttons, unsigned pushed, float crank) {
    if (!s_kb_visible) return;

    // A: enter the selected key (debounced, then repeats) — mirrors upstream
    // enterNewLetterIfNecessary(), runs regardless of the just-opened frame.
    if (s_kb_anim != KBA_SHOW && s_kb_anim != KBA_HIDE) {
        unsigned now = (unsigned)kb_ms();
        if ((pushed & kButtonA) && now > s_kb_last_key_ms + 100) {
            kb_enter(); s_kb_last_key_ms = now; s_kb_key_delay = 15;      // ~0.3s @ 50Hz
        } else if (buttons & kButtonA) {
            if (s_kb_key_delay <= 0) { kb_enter(); s_kb_key_delay = 5; } else s_kb_key_delay--;
        }
    }

    if (s_kb_anim != KBA_NONE) kb_update_anim();

    // crank scrolls the current column (15 clicks / revolution), always on
    s_kb_crank_accum += crank;
    const float clickDeg = 360.0f / 15.0f;
    while (s_kb_crank_accum >  clickDeg) { kb_move_sel(1, false, true);  s_kb_crank_accum -= clickDeg; }
    while (s_kb_crank_accum < -clickDeg) { kb_move_sel(1, false, false); s_kb_crank_accum += clickDeg; }

    if (s_kb_just_opened) { s_kb_just_opened = false; return; }

    // d-pad + B, a single action per frame (mirrors checkButtonInputs())
    if (pushed & kButtonUp)          { kb_move_sel(1, true, false); s_kb_scroll_delay = 9; }
    else if (buttons & kButtonUp)    { if (s_kb_scroll_delay <= 0) { kb_move_sel(1, true, false); s_kb_scrolling_v = true; s_kb_scroll_delay = 1; } else s_kb_scroll_delay--; }
    else if (pushed & kButtonDown)   { kb_move_sel(1, true, true);  s_kb_scroll_delay = 9; }
    else if (buttons & kButtonDown)  { if (s_kb_scroll_delay <= 0) { kb_move_sel(1, true, true);  s_kb_scrolling_v = true; s_kb_scroll_delay = 1; } else s_kb_scroll_delay--; }
    else if (pushed & kButtonLeft)   { s_kb_scrolling_v = false; kb_select_col(-1); }
    else if (pushed & kButtonRight)  { s_kb_scrolling_v = false; kb_select_col(+1); }
    else if (pushed & kButtonB)      { kb_del(); s_kb_key_delay = 15; }
    else if (buttons & kButtonB)     { if (s_kb_key_delay <= 0) { kb_del(); s_kb_key_delay = 5; } else s_kb_key_delay--; }
    else                             { s_kb_scrolling_v = false; }
}

static void kb_draw_glyph(int x, int y, char c) {
    char s[2] = { c, 0 };
    s_pd->graphics->drawText(s, 1, kASCIIEncoding, x, y);
}

void pdof_keyboard_draw() {
    if (!s_kb_visible) return;   // panel/selection still draw if the font failed
    bool animating = (s_kb_anim == KBA_SHOW || s_kb_anim == KBA_HIDE);
    float progress = KB_WIDTH ? s_kb_rect_w / (float)KB_WIDTH : 1.0f;
    float colOff[4];
    for (int i = 0; i < 4; i++)
        colOff[i] = s_kb_rect_x + (animating ? KB_COL_POS[i] * progress : KB_COL_POS[i]);
    int leftX = (int)s_kb_rect_x;

    // background: black panel + 2px white left edge
    s_pd->graphics->setDrawMode(kDrawModeCopy);
    s_pd->graphics->fillRect(leftX + 2, 0, KB_DISPLAY_W - leftX, KB_DISPLAY_H, kColorBlack);
    s_pd->graphics->fillRect(leftX, 0, 2, KB_DISPLAY_H, kColorWhite);

    // selection highlight (with the little shift/jiggle offsets)
    int selX = KB_COL_POS[s_kb_sel_col] + leftX, selY = KB_SEL_Y;
    int selW = KB_COL_W[s_kb_sel_col], selH = KB_ROW_H;
    if (s_kb_anim == KBA_SEL_UP) selY += 3; else if (s_kb_anim == KBA_SEL_DOWN) selY -= 3;
    if (s_kb_row_shift > 0)  { selY += 5; s_kb_row_shift--; } else if (s_kb_row_shift < 0)  { selY -= 5; s_kb_row_shift++; }
    if (s_kb_row_jiggle > 0) { selY -= 3; selH += 2; s_kb_row_jiggle--; } else if (s_kb_row_jiggle < 0) { selY += 1; selH += 2; s_kb_row_jiggle++; }
    if (s_kb_col_jiggle > 0) { selX += 1; selW += 2; s_kb_col_jiggle--; } else if (s_kb_col_jiggle < 0) { selX -= 3; selW += 2; s_kb_col_jiggle++; }
    if (!animating)
        s_pd->graphics->fillRoundRect(selX, selY, selW, selH, 2, kColorWhite);

    s_pd->graphics->setDrawMode(kDrawModeNXOR);

    // menu column (space / OK / delete / cancel), centred on the selected icon
    {
        float yoff = (s_kb_sel_col == KBC_MENU) ? s_kb_sel_yoff : 0;
        int cx = (int)(colOff[KBC_MENU] + KB_COL_W[KBC_MENU] / 2);
        for (int j = 0; j < 4; j++) {
            if (!s_kb_menu[j]) continue;
            int gw = 0, gh = 0;
            s_pd->graphics->getBitmapData(s_kb_menu[j], &gw, &gh, 0, 0, 0);
            int cy = (int)((KB_SEL_Y + KB_ROW_H / 2) + (j - s_kb_sel_idx[KBC_MENU]) * KB_ROW_H + yoff);
            s_pd->graphics->drawBitmap(s_kb_menu[j], cx - gw / 2, cy - gh / 2, kBitmapUnflipped);
        }
    }

    // letter/symbol columns: the selected glyph in the box, then fill up & down
    if (!s_kb_font) { s_pd->graphics->setDrawMode(kDrawModeCopy); return; }
    s_pd->graphics->setFont(s_kb_font);
    for (int col = 0; col < 3; col++) {
        int x = (int)colOff[col];
        float yoff = 0;
        if (col == s_kb_sel_col ||
            (s_kb_sel_col == KBC_LOWER && col == KBC_UPPER) ||
            (s_kb_sel_col == KBC_UPPER && col == KBC_LOWER)) {
            if (!s_kb_scrolling_v) yoff = s_kb_sel_yoff;
        }
        int idx = s_kb_sel_idx[col];
        kb_draw_glyph(x, (int)(KB_SEL_Y + 4 + yoff), kb_char(col, idx));
        float y2 = KB_SEL_Y; int j = 0;
        while (y2 + KB_ROW_H + yoff > 0)              { j++; y2 -= KB_ROW_H; kb_draw_glyph(x, (int)(y2 + 4 + yoff), kb_char(col, idx - j)); }
        float y = KB_SEL_Y; j = 0;
        while (y + KB_ROW_H + yoff < KB_DISPLAY_H)    { j++; y  += KB_ROW_H; kb_draw_glyph(x, (int)(y  + 4 + yoff), kb_char(col, idx + j)); }
    }
    s_pd->graphics->setDrawMode(kDrawModeCopy);
}
