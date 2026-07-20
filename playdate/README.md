# Super Hexagon PD — Playdate build

Super Hexagon running on a **Playdate**, built with `pdc`. The game logic is
the verified-faithful `clean/` port compiled unmodified; rendering, sound,
input and persistence go straight through the Playdate C API. (Earlier
iterations rendered through the
[moocow1452/SDL `playdate-support`](https://github.com/moocow1452/SDL/tree/playdate-support)
fork in `../../sdl-playdate`; SDL's software rasterizer was the device
bottleneck and is no longer in the build — see "Rendering".)

## Architecture: the `clean/` game, relinked

This build compiles the game logic from `../src/game` **unmodified** —
waves, levels, collision, palettes, menus, music timing are the verified
faithful port, verbatim. That works because `clean/` funnels every draw
through one thin interface:

    graphicsclass::draw3dtriangle()  ->  batch->setColor(r,g,b,a)
                                         batch->addTriangle(v0,v1,v2)

so none of openFrameworks' GL backend is actually needed. What replaces oF is
`shim/` — a mini-oF (~45 symbols, surveyed from the game sources):

| shim file | replaces | with |
| --- | --- | --- |
| `ofxShapeBatchRenderer.{h,cpp in pdof.cpp}` | the GL batch addon | flat-triangle scanline rasterizer into an 8-bit framebuffer; `pdof_present()` dithers it onto the 1-bit LCD (2x2 Bayer) |
| `ofMain.h` + `pdof.cpp` | oF types/glue | `ofPoint/ofRectangle`, time, log, `ofRandom` (oF 0.7.1 semantics), matrix/window no-ops |
| `ofTrueTypeFont` | FreeType fonts | Playdate system fonts, drawn with `pd->graphics` **after** the dither pass; metrics converted back to logical units; hint strings remapped (SPACE→A, ESC→B, key-less hints dropped); glyph colour picked by **sampling the dithered frame** under each string |
| `ofTexture` | GL screen-grab text cache | records the last *string* drawn instead of pixels (the live HUD path never draws textures — `flag14845` is never set) |
| `ofSoundPlayer` | FMOD/oF sound | `pd->sound` FilePlayer (music) / SamplePlayer (SFX) |
| `ofxXmlSettings` | tinyxml settings | flat `key=value` store through `pd->file` → best times/settings persist in the app's Data dir |

**Playdate policy (driver-enforced, game code untouched):** the settings
screen (menu 4) and username entry (menu 9) bounce back to the title — the
system menu owns volume and there are no leaderboards; arcade mode stays
off; `initcredits()` is called at boot (a desktop scope-cut left the credits
vector empty, and the credits screen crashes dereferencing it).

**Simplified title screen:** the desktop title has a 3-item cursor (START
GAME / OPTIONS / CREDITS) with arrow buttons either side and a "PRESS SPACE
TO SELECT" hint underneath. OPTIONS was already gone (no settings screen);
this port also drops CREDITS from the cursor (`gameclass_drawgui_text.cpp`,
guarded), the arrow buttons (`gameclass_drawgui_shapes.cpp`, both the title
and the redundant shapes-side copy of the tutorial hint's arrows — see
below), and the select hint text, leaving a single-item START GAME "menu"
— `apply_menu_policy` (`main_pd.cpp`) forces the cursor row to 0
unconditionally now that there's nothing to cycle between. Credits itself
is unchanged (still the desktop's `field_53f8==1` screen) but reachable
only from the **system menu** ("Credits" item, `on_credits_menu` in
`main_pd.cpp`) — it jumps straight into it, but only when not mid-run
(`curstage<0`), so opening the system menu during actual gameplay can't
yank the player out of a stage.

**Crank indicator (tutorial):** the desktop tutorial's "move around the
hexagon" hint shows arrow-button graphics next to the on-screen text
("PRESS LEFT AND RIGHT KEYS" / "ROTATE THE CRANK" here, via the existing
text remap). Those arrows only ever mean "use the steering control," which
on Playdate is the crank, so this port draws the SDK's standard "Use the
Crank" indicator there instead (`pdof_queue_crank_indicator()` in
`pdof.cpp`) — there's no C API for it (`playdate.ui.crankIndicator` is a
Lua-only CoreLibs widget), so it's a direct port of
`CoreLibs/ui/crankIndicator.lua`'s bubble+text+12-frame-rotation animation
and timing (50ms/frame, textcount 14, matching the stock assets, copied
into `Source/images/` from the SDK's `CoreLibs/assets/crank/` — the "1x"
variants only, since Playdate hardware has no display-scale concept the
Lua code's 2x/4x/8x branches key off).

**On-screen keyboard (username entry):** shown once on **first launch** (when
the saved name is still the seeded default `PLAYER`) to enter a username, and
reopenable anytime from the **"Edit Name" system-menu item**. Like the crank
indicator, `playdate.keyboard` is a CoreLibs Lua module with no C API — and
this is a pure-C game with no Lua VM — so it's a faithful C port of
`CoreLibs/keyboard.lua` in `pdof.cpp` (`pdof_keyboard_show/update/draw/…`): four
columns (symbols / UPPER / lower / menu[space, OK, delete, cancel]), slides in
from the right with the outBack ease, per-column vertical scroll, d-pad + crank
(15 clicks/rev) + A(enter)/B(delete). The keyboard font + 4 menu icons are
copied into `Source/keyboard/` from `CoreLibs/assets/keyboard/`. While it's up
it owns input and freezes the game; OK commits the name to `gc.sc.username` and
`savesettings()`. Sounds and the finest jiggle polish are the only omissions.
Rendering is device-space (drawn after the dither pass), so it only works at 1x
scale — which is exactly what device space is. `hostpd` serves a returning-player
settings file under `-T` so the first-launch keyboard doesn't freeze the gate.

**Title-screen logo** (`Source/images/title_logo.png`, drawn via
`pdof_queue_title_logo()`): the real bumpitup.ttf "SUPER HEXAGON" wordmark,
traced to a static 1-bit bitmap — Playdate has no on-device TTF rasterizer,
so the two `bigprint()` calls that draw it are guarded out under
`PLAYAGON_PLAYDATE` in `gameclass_drawgui_text.cpp`. The source trace was a
`glReadPixels` screenshot of the desktop port's own title screen (`clean/`'s
`menu_wheel` golden, frame 20 — a verified-faithful render, so the shape is
the authentic font, not an approximation), cropped to the logical (768x480)
rect `(175,125)–(635,268)`, downsampled 2:1 and thresholded to bilevel. Drawn
at flush time (same as text) with the background-sampled white/black ink
pick, at a hardcoded device position — title-screen gfx mode is always 768x480
mode 0 on this port, so the position is a constant, not something worth
plumbing from `gameclass`.

The driver `src/main_pd.cpp` replaces oF's app runner: it owns the boot/run
loop, maps d-pad/crank to the oF key events `superhex::generickeypoll` expects
(A=confirm, B=back, crank=steer), runs game logic at a fixed **60Hz** on the
50Hz display via an accumulator (the game is one-tick-per-frame at 60fps), and
allocates the `superhex` object with **calloc + placement-new** — the game
leaves POD fields to the allocator and garbage there flips real state (the
touch-UI flag froze the run timer before this was zeroed).

**Crank steering — two modes**, toggled from the system menu ("Absolute
Crank", off by default): **relative** (default) accumulates
`getCrankChange()` degrees and taps LEFT/RIGHT one `field_2890`-sized step
(7°, the player's own per-tick turn rate) at a time as the accumulator
crosses that threshold, calibrated so a 180° physical turn is a 180° player
turn, with a 90°-of-backlog accumulator so fast flicks land in full across
the next few ticks. **Absolute** instead reads `getCrankAngle()` (0-360,
clockwise) once per display frame and treats it as a literal target for
`gc->start_val_a` (the authoritative, collision-vetted current player angle
— `superhex_gamelogic.cpp` commits `start_val_b`, gameinput's per-tick
scratch/output, into it after wall-block checks), tapping one step per tick
toward the target with a half-step deadzone so it settles instead of
jittering. This removes the relative scheme's lag entirely — the player
angle always chases wherever the crank *currently* points, rather than
integrating a stream of deltas — which is what makes fine corrections on
fast levels possible; it does still get collision-blocked exactly like a
real player when a wall is in the way. **Non-obvious sign**: the game's own
convention is that RIGHT (`assigned[3]`) *decreases* `start_val_a` and LEFT
(`assigned[2]`) *increases* it (`superhex_gameinput.cpp`) — the
background/world angle this drives rotates opposite to the player's own
on-screen motion — so absolute mode's seek taps LEFT to close a *positive*
delta, not RIGHT; get this backwards and the seek drives confidently away
from the target (found by comparing `tests/hostpd -c ANGLE` convergence
traces against the source, not by inspection). Absolute mode is inert on the
curstage `-2` LINE/TRIANGLE/.../HEXAGON mode-select wheel specifically — that
screen has its own separate debounced LEFT/RIGHT handler and never updates
`start_val_a`, so seeking toward it there would spam taps every tick; every
other screen (title's decorative background spin, in-run steering) does
drive it. The crank-angle-zero-to-game-angle-zero correspondence (target =
crank angle, no offset) is a first guess, unverified on hardware — feel is
the acceptance test for this feature, not the host harness (which only
proves the seek math converges, via `tests/hostpd -c ANGLE
PDOF_FORCE_ABSOLUTE_CRANK=1`, since its fake system-menu stub can't be
clicked).

**1-bit tone mapping** (`PDOF_TONEMAP` in `pdof.cpp`, default on): the 2x2
Bayer dither yields only ~5 tones and the game's palettes separate entries by
hue more than luminance, so raw colours collapse into the same dither tone.
The mapping is **paper vs ink by palette index**: the game paints background
wedges with palette entries 0/1 (`setpoint` flag `level & 1`) and everything
else — walls (6/7), player, centre hexagon, menu accents — with higher
indices. The shim holds pointers to the live `light_r/g/b` tables and, from
`ofBackground()` (which runs after `updatepal()` and before any batch colour
is read), stamps each entry's index into its blue LSBs so every index has a
unique RGB — several original palettes reuse one RGB for a wedge AND the
walls, which no colour-only heuristic can split (area failed: thick walls
out-area a wedge; draw order failed: wall colours appear early on some
stages). Polarity is fixed, readability-first: paper is always light
(255/176), ink always solid black — honouring dark palettes made levels 2/3
unreadable. While a frame's colours converge (death white-flash, fades,
palette swaps) the mapper falls back to raw luminance so flashes/fades
render, then snaps back. `PDOF_TONE_DEBUG=1` dumps each frame's distinct
colours/classes to stderr under the harness.

The per-index stamp is `index+1`, not the bare index: index 0 stamping a
bare 0 into the blue LSBs is a no-op whenever that stage's index-0 wedge
colour already happened to be pure `(0,0,0)` — which collided with the
game's *other* black convention, `drawgui3dquad`'s literal colour `-1`
(hardcoded RGB `(0,0,0)`, used all over the menu/HUD system for solid-black
panels and borders, never touched by this stamp). The collision misclassified
those panels as paper (light grey) on any dark-themed stage/screen — this was
the actual cause of two visual bugs reported against the stage-select wheel:
the band behind the difficulty name looked like a skewed trapezium instead of
a straight rectangle (see below), and the level-name text's sampled ink
colour flip-flopped black/white in rhythm with the glow-pulse animation (the
pulse nudges the scene's colour spread across the convergence threshold
above, and only the *fallback* raw-luminance path got `(0,0,0)` right).
Stamping `1..10` guarantees no live palette entry can ever equal literal
`(0,0,0)` again, fixing both from the one root cause.

**Logical-viewport clipping** (`VIEW_X0`/`VIEW_X1` in `pdof.cpp`): desktop's
GL viewport is exactly 768x480 (the logical canvas), so any geometry that
strays past logical bounds — like the stage-select band's quad, whose
skewed side edges are *meant* to fall off both edges of the screen so only
its flat top/bottom edges show, rendering a rectangle — gets hard-clipped
there for free. Before the fill transform below existed, the 400x240
Playdate framebuffer had 8px of letterbox margin on each side beyond the
384px-wide logical canvas the game actually drew into, and the rasterizer
clipped to the *full* framebuffer regardless, letting such geometry bleed
into that margin asymmetrically (flush at the top, 8px wider at the bottom)
— visibly skewed instead of clipped flush like the desktop viewport. Now
that the logical canvas fills the framebuffer exactly (no margin), this is
moot in practice, but the clip stays parameterized to the logical window's
device bounds rather than hardcoded `0`/`FB_W-1`, in case that ever changes
again.

**Timing**: logic runs at a fixed 60Hz via an accumulator that catches up
with up to 6 ticks per display frame and keeps its debt (capped at 250ms) —
so the game clock stays real-time even when the device drops frames. A
corner FPS counter (`PDOF_SHOW_FPS` in `main_pd.cpp`) is on while device
performance is being tuned.

**Coordinates / no bezels**: the game renders in its original fixed 768x480
logical space; the shim applies the single logical→device transform when
emitting vertices/text. `ofGetWidth/Height` report 768x480, so the game
never knows. That transform is a **fill**, not a letterbox: separate X/Y
scale factors (`400/768`, `240/480` — `PDOF_SCALE_X`/`PDOF_SCALE_Y` in
`pdof.cpp`) map the logical canvas onto the full 400x240 panel with no
offset and no black bars, matching the original (a real window is always
filled edge to edge; the original never renders bezels). Playdate's 5:3
panel is close enough to the game's native 8:5 that this is a ~4%
horizontal stretch — Y already matches exactly (`240/480 = 0.5`, same as
the old uniform scale) — traded deliberately against letterboxing (bars) or
cropping (losing HUD content pinned near the top/bottom edges, e.g. the
arrow buttons). Text isn't stretched: Playdate's system fonts are fixed
bitmaps with no sub-pixel scaling, so font *size* selection
(`pdof_font_for`) uses only the Y scale (a conventional height measurement);
only each string's queued draw position moves with the X scale. The title
logo bitmap (baked at a uniform 0.5x) is drawn with `drawScaledBitmap` to
make up the difference to the possibly-non-uniform fill scale.

## Build

The Playdate build is part of `clean/`'s Ninja graph — `playdate/` was folded
into `clean/` (see `clean/MERGE_PLAN.md`), so there is no standalone build here
any more. Run Ninja from `clean/`:

```sh
export PLAYDATE_SDK_PATH=/opt/playdate-sdk   # if not already set

cd clean
ninja pdx        # compile both game binaries and package dist/Playagon.pdx
ninja pdcheck    # headless smoke gate (no simulator/GUI — see below)
ninja simulator  # just Source/pdex.so   (sim binary alone)
ninja device     # just Source/pdex.elf  (ARM device binary alone)
```

A bare `ninja` builds **only** the desktop port (`dist/superhexagon`); the
Playdate targets are opt-in, so a desktop-only checkout needs neither the SDK
nor the ARM cross toolchain. `gen_ninja.sh` detects both and degrades
gracefully: no SDK → desktop rules only; SDK but no `arm-none-eabi-*` →
`simulator`/`pdcheck` are emitted but `device`/`pdx` are skipped.

A thin `playdate/Makefile` remains for convenience only: `make` forwards to
`ninja -C .. pdx`, and `make run` builds then launches the pdx in the Simulator:

```sh
cd playdate && make run
```

`ninja pdx` produces `dist/Playagon.pdx` containing:

* `pdex.bin` — the ARM device binary (Cortex-M7 hard-float),
* `pdex.so`  — the simulator binary (native),
* `data/`    — music (6 tracks) and SFX (16) as ADPCM `.pda`.

Toolchain: `arm-none-eabi-gcc/g++` (device), `gcc/g++` (simulator), the Playdate
SDK (`pdc` + `PlaydateSimulator`), and `ffmpeg` only if you re-convert audio.
(The old one-time `make sdl` CMake step is gone — the shim rasterizes directly,
so the `../../sdl-playdate` fork is no longer linked; see "Rendering".)

### Device C++ notes (`ninja device`)

* `-fno-exceptions -fno-rtti -fno-strict-aliasing -std=gnu++14` (mirrors
  `clean/gen_ninja.sh` where it matters; the game code throws nothing).
* newlib malloc → `pd->system->realloc` comes from the SDK's `setup.c`
  (`_malloc_r/_realloc_r/_free_r`).
* Global C++ ctors: `main_pd.cpp` walks `__init_array_start..end` (collected
  by the SDK's `link_map.ld`) on `kEventInit`, after `pd` is set.
* `__dso_handle`/`_fini`/`_init` are defined as inert stubs; `--defsym
  __exidx_start/end=0` gives libstdc++'s unwinder an empty exception table
  (any internal throw aborts, which is correct here).
* `__aeabi_atexit`/`__cxa_atexit`/`atexit` are **no-ops**: the global ctors
  register more than newlib's 32 built-in atexit slots, and slot 33 grows the
  list on the heap — which the real device poisons with `0xAA` (the simulator
  hands out zeroed pages), crashing inside `__register_exitproc` at boot.
  The app never exits, so dtor registration is refused wholesale.
* **.bss is materialized as zero-filled file contents** (`objcopy
  --set-section-flags .bss=alloc,load,contents,data`, the
  `postprocess_pd_device` rule in `gen_ninja.sh`). The
  loader allocates the image from the poisoned device heap and — on firmware
  3.1.0-beta.7 at least — did NOT zero the 1.1MB bss tail: boot crashed on
  poison in end-of-bss newlib globals (`__atexit`, then `environ` during
  libstdc++'s `GLIBCXX_TUNABLES` getenv). With the zeros in-file, the plain
  image copy delivers zeroed statics on any firmware; compression eats them
  (pdex.bin grew 3KB). Two traps: an entry-shim `memset(__bss_start__…)`
  does NOT work (pdc drops relocations against linker-script symbols), and
  renaming the section segfaults pdc — it must stay `.bss` by name (pdc then
  double-counts it as heap padding, ~1.1MB, harmless).
* Device crash logs: `pc − 0x90000000` → `arm-none-eabi-addr2line -e
  build/pdex.elf`. A fault address derived from `0xAAAAAAAA` means an
  uninitialized-memory read that the (zero-filling) simulator can't show.

### Audio assets

`Source/data/{music,sounds}/*.wav` are IMA-ADPCM 44.1kHz conversions of the
game's OGGs (`ffmpeg -acodec adpcm_ima_wav`); `pdc` packs them as `.pda` and
the shim strips the `.ogg`/`.dat` extensions when loading. Music streams via
FilePlayer (looped, with the original's random replay start offsets); SFX are
RAM samples.

## Headless smoke harness (`ninja pdcheck`)

`tests/hostpd.c` dlopens `Source/pdex.so` with a **fake PlaydateAPI** (fake
clock, scripted buttons, framebuffer capture) and runs scripted frames — no
simulator, no GUI. `ninja pdcheck` (from `clean/`) compiles it and runs
`tests/pdcheck.sh`, which asserts the game actually plays (timer ticking by
frame 300, a death recorded):

```sh
cd clean && ninja pdcheck      # boots the game, plays a scripted run, asserts
                               # the timer ticks and death fires
# or drive hostpd directly (from playdate/, so Source/pdex.so resolves):
cd playdate
./tests/hostpd -T -n 700 -p A@60 -p A@180 -p L@260:60 -e 100 -o tests/out
magick tests/out/f0300.pbm f0300.png    # 1-bit LCD frames as images
```

* `-p X@F[:HOLD]` presses button X (A/B/L/R/U/D) at frame F for HOLD frames.
* `-T` serves a fake save with `tutorialflag=1`: **fresh saves faithfully
  enter the first-run tutorial** (no timer, no waves, hint arrows) — that's
  original behaviour, not a bug.
* `-w F` raises SIGTRAP at frame F with `watch_addr` set, for planting gdb
  hardware watchpoints (this is how the calloc-garbage bug was found).
* `-c ANGLE` fakes a fixed `getCrankAngle()`; combine with env
  `PDOF_FORCE_ABSOLUTE_CRANK=1` to seed absolute-crank mode (the fake system
  menu can't be clicked) and confirm the player-angle seek actually
  converges toward `ANGLE` via `pdof_debug_crank`.
* `pdof_debug_state/state2/crank` in `main_pd.cpp` expose curstage/menu/
  timer/enemies/death, the tick-gate fields, and crank-steering state
  (mode/player angle/step/raw crank angle) to the harness.

Fonts are fake in the harness (fixed metrics, no glyph output), so text only
shows in the real simulator. Sounds report "missing" — also real-sim-only.

## History: the SDL fork (no longer used)

Earlier iterations rendered through the moocow1452/SDL `playdate-support` fork
(`../../sdl-playdate`): geometry went to `SDL_RenderGeometry` on a software
renderer, and the fork's video driver dithered the surface onto the 1-bit LCD.
The seed of that build — a hand-transcribed C game loop drawing directly with
SDL — lived in `src/main.c`.

That whole path is **gone**. The shim now rasterizes *and* dithers directly
through `pd->graphics` (see the shim table above and "Performance"), so no SDL
is compiled or linked and the fork is not a dependency. The dither performance
work that once lived in the fork's `SDL_playdate_framebuffer.c` (RGB565 surface,
tight integer dither loop, linear BT.601 luma) now lives in `pdof_present()`;
input was, and still is, read straight from `pd->system` rather than through
SDL's joystick layer.

## Performance

Profiled with `gprof` (`-pg`), against a **statically-linked** variant of
`tests/hostpd` — the normal harness `dlopen()`s `Source/pdex.so`, but code
loaded that way never accumulates gprof samples (a known Linux `-pg`
limitation: the mcount hooks don't wire up across a `dlopen()`ed shared
object), so profiling needs the game code linked directly into the test
binary instead. This variant isn't part of the build (assembled by hand:
compile `tests/hostpd.c` as C++, hide `pd_api.h`'s un-`extern "C"`
`eventHandler` declaration the same way `main_pd.cpp` does, declare +
call the real one instead of `dlsym`-ing it) — worth doing again by hand if
performance work continues, not worth maintaining as a standing target.

A 500,000-frame headless run (real gameplay: title → wheel → stage 0,
waves spawning, collision live) put **~94% of all time in two functions**,
game logic barely registering by comparison:

| function | share |
| --- | --- |
| `pdof_present()` (2x2 Bayer dither, 96,000 pixel tests/frame) | ~54% |
| `ofxShapeBatchRenderer::draw()` (triangle scanline fill + tone mapping) | ~40% |
| everything else (`transformscene`, `gamelogic`, `gameinput`, ...) | ~2% |

Two changes followed directly from that, both behaviour-preserving (same
math, different order of operations — `hostcheck` and the `clean/` desktop
gate are unaffected since the desktop never touches this file):

- **`pdof_present()`**: the 8-branch per-byte dither test
  (`if (p[i] >= t) byte |= mask;` ×8) became a branchless shift-and-OR
  (`(p[i] >= t) << bit`, comparison results are already 0/1). Data-dependent
  branches here are about as unpredictable as branches get (whether a given
  pixel dithers on/off has no real pattern), so this was the single biggest
  lever available.
- **`pdof_fill_tri()`**: each of a triangle's 3 edges computed its
  `dx/dy` slope fresh on *every scanline* it covered
  (`(yc-ay)*(bx-ax)/(by-ay)`, one division per edge per row) — hoisted to
  once per triangle (once per edge, 3 total), reusing the precomputed slope
  for every row. Large background wedges span most of the 240-row screen,
  so this cuts a lot of redundant division.

Measured on the static-link harness (500k frames, wall clock, no `-pg`):

| build | time | vs. baseline |
| --- | --- | --- |
| baseline (`-O2`, pre-fix) | 81.2s | — |
| loop fixes above (`-O2`) | 74.2s | −8.7% |
| loop fixes + **`-O3`** | 45.7s | **−43.7%** |

`-O3` alone (once the loops were in a shape it could work with) was the
single largest lever — almost certainly auto-vectorization the tighter
`-O2` doesn't attempt on these tight pixel/scanline loops. Both `CXX_GAME_FLAGS`
(sim + device) and `DEV_CFLAGS` now build at `-O3`; `pdex.bin` is 299KB
post-`pdc` (was ~289KB), so the usual `-O3` code-size cost isn't a real
concern against a multi-MB flash budget. `hostcheck` passes unchanged at
`-O3`.

These numbers are from the **host x86 build** driving the exact same C++
source the device compiles — relative hot-spot ranking should hold on
Cortex-M7 (same algorithms, same asymptotic shape), but absolute timings
don't transfer 1:1 to a 168MHz in-order-ish ARM core. Device FPS
(`PDOF_SHOW_FPS`) with these changes hasn't been re-measured on real
hardware yet — do that before further micro-optimizing.

## Status / known gaps

* Verified headless: menu → mode wheel → stage 0 run with real waves,
  timer, collision death, game-over → restart. Music/SFX/text need the real
  simulator (`make run`) for eyes/ears validation.
* **Device binary under Cranked** (the ARM Playdate emulator in `../Cranked`;
  build needs Boost headers + `-Wno-error`): the full C++ init runs on the
  emulated Cortex-M7 — global ctors, malloc→`pd->realloc`, game-object
  construction, settings/audio/font loading, complete `setup()` — then the
  first present faults inside the dither loop (`pdof_present`) on a pointer no
  guest region owns. The identical code path runs clean every frame in the
  sim build (hostpd), and Cranked's log bridge visibly garbles guest varargs
  (`%p` prints 64-bit host-style values), so this looks like emulator
  fidelity, not game code. Validate the present path on real hardware.
* HUD/menu text uses Playdate system fonts (Roobert), not the game's
  bumpitup.ttf, so box widths differ slightly from the original — except the
  title-screen "SUPER HEXAGON" wordmark, which is the real font (a static
  bitmap trace; see "Title-screen logo" above).
* Online leaderboards are inert (as on the desktop port).
* First run is the faithful tutorial; finish it once (or seed
  `suphex.dat`) for normal runs.
