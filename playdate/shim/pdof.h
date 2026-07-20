// Driver-facing interface of the mini-oF shim (pdof.cpp). The driver
// (src/main_pd.cpp) owns the Playdate callbacks; the shim owns the
// logical->device transform, the text queue, fonts, sound and settings IO.
#pragma once

struct PlaydateAPI;

// Must be called before any game object is constructed (the gameclass ctor
// already reads settings through pd->file).
void pdof_init(PlaydateAPI *pd);

// Reset per-frame state (text queue). The framebuffer clear is deferred into
// the batch flush, where the background colour joins the tone mapping.
void pdof_begin_frame();

// Dither the shim's 8-bit framebuffer onto the 1-bit LCD (the SDL software
// renderer is no longer in the frame path — the shim rasterizes directly).
void pdof_present();

// Draw all queued text via pd->graphics — call AFTER pdof_present()
// so the glyphs land on top of the dithered frame.
void pdof_flush_text();

// Queue the title-screen "SUPER HEXAGON" wordmark for this frame: a static
// 1-bit bitmap traced from the real bumpitup.ttf rendering (Playdate has no
// on-device TTF rasterizer), positioned to match the desktop layout exactly.
// Drawn at flush time alongside the text queue, same background-sampled ink
// polarity. Playdate-only; called from the PLAYAGON_PLAYDATE guard in
// gameclass_drawgui_text.cpp in place of the two bigprint() calls.
void pdof_queue_title_logo();

// Queue the Playdate SDK's standard "Use the Crank" indicator (bubble +
// looping rotation animation, ported from CoreLibs/ui/crankIndicator.lua —
// there is no C API equivalent) for this frame, bottom-right corner. Used in
// place of the desktop's left/right arrow-button hint during the tutorial's
// steering prompt (the only thing those arrows ever indicate is the
// movement control, which is the crank here). Playdate-only.
void pdof_queue_crank_indicator();

// Show/hide the crank-helper markers: two small triangles fixed in the WORLD
// that rotate with the background — the solid black one marks the crank-0
// spot (a scene angle the driver latches when the helpers activate), the
// black-outline/white-fill one rides 180 degrees opposite.
// `marker_screen_deg` is the solid marker's screen angle in degrees (the
// driver passes scene_rotation + latched anchor); screen angle psi maps to
// direction (sin psi, cos psi), i.e. psi=0 is the bottom of the screen and
// psi=180 the top. The driver gates `on` to live level play (including the
// first-run tutorial) with the crank undocked. Playdate-only.
void pdof_set_border_marker(int on, int marker_screen_deg);

// Hyper-mode colour reversal: flip the dithered SCENE black<->white (HUD/text,
// drawn after, stay normal). The 1-bit tone mapper otherwise normalises the
// hyper palette inversions to the same paper/ink look, so they're invisible on
// the LCD; the driver sets this on when it detects the reversed palette (the
// background wedges gone brighter than the walls, hyper-only). Playdate-only.
void pdof_set_invert(int on);

// Secret ending (stage 4): its palette (0x1e) is already luminance-correct —
// pure black background, white walls/hexagon — so bypass the readability-first
// paper/ink forcing (which would invert it) and pass RAW luminance to the
// dither. Set on while curstage==4. Playdate-only.
void pdof_set_ending(int on);

// Hand the shim the game's live palette tables (graphicsclass light_r/g/b,
// 10 ints each). The tone mapper classifies triangle colours by palette
// index: 0/1 = background wedges (paper), everything else = foreground (ink).
// The shim perturbs the blue LSBs per index (invisible pre-dither) so every
// index has a unique RGB — several original palettes reuse one RGB for both
// a wedge and the walls, which no colour-only classifier can split.
void pdof_set_palette(int *r, int *g, int *b);

// ---------------------------------------------------------------- keyboard
// On-screen keyboard for username entry: a C port of CoreLibs/keyboard.lua
// (there is no C API for playdate.keyboard, and this is a pure-C game with no
// Lua VM, so it is reimplemented here — like the crank indicator above). Four
// columns (symbols / UPPER / lower / menu[space,OK,delete,cancel]); it slides
// in from the right, d-pad or crank scroll the current column, left/right
// switch columns, A enters, B deletes. Drawn in device space AFTER the dither
// pass. Playdate-only.
//   show(text)  opens with `text` as the initial value.
//   update()    runs one frame of input+animation (buttons = current mask,
//               pushed = just-pressed mask, crank = getCrankChange this frame).
//   draw()      draws the overlay (call after pdof_flush_text).
//   is_visible() stays true through the closing slide; when it drops to false,
//   ok() reports whether OK (vs CANCEL/back) closed it and text() is the value.
void        pdof_keyboard_show(const char *text);
void        pdof_keyboard_update(unsigned buttons, unsigned pushed, float crank);
void        pdof_keyboard_draw();
bool        pdof_keyboard_is_visible();
bool        pdof_keyboard_ok();
const char *pdof_keyboard_text();
