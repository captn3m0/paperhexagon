# MERGE_PLAN.md — fold `playdate/` into `clean/` as a ninja-buildable port target

Status: **EXECUTED** (tag `merge-playdate-ninja`, from `pre-merge-playdate`).
`playdate/` now lives at `clean/playdate/` and builds via `ninja pdx` /
`simulator` / `device` / `pdcheck`; the old Makefile is a thin `ninja -C ..`
wrapper. Verified: desktop gate 12/12 frame-state + 33 wave MATCH, `pdcheck OK`,
and the sim/device binaries are functionally identical to the old Makefile's
(every one of 3052 device symbols byte-identical in size; section sizes match).

Decisions taken on the four open questions below: (1) default `ninja` =
desktop-only; (2) `playdate/` tracked in `clean/`'s git, build outputs
gitignored; (3) target names `pdx`/`simulator`/`device`/`pdcheck`; (4) asset
tree tracked via `find`-based order-only prerequisites (auto-repack on change).

The rest of this file is the original plan, kept as the design record. Read
`clean/README.md` and `playdate/README.md` for the as-built docs.

## Goal

One `ninja` invocation from `clean/` builds **both**:
- `dist/superhexagon` — the existing desktop port (unchanged).
- `Playagon.pdx` — the Playdate build (sim `.so` + device `.bin`, packaged by
  `pdc`), currently built by a hand-written `Makefile` inside `playdate/`.

`playdate/`'s own `Makefile` goes away (or becomes a thin wrapper); `clean/`
becomes the one place `ninja` is run from for either target.

## Why this is safe to attempt

The two ports already share the load-bearing part on purpose:
`playdate/src/main_pd.cpp` compiles **15 unmodified files** from
`clean/src/game/*.cpp` against a mini-oF shim (`playdate/shim/`) instead of
real openFrameworks. The only source-level difference between "this file
compiled for desktop" and "this file compiled for Playdate" is the
`-DPLAYAGON_PLAYDATE` define, which gates a handful of `#ifdef` blocks
already proven not to change desktop behavior (`clean/`'s regression gate —
see Verification below — passes with the guards compiled in *or* out).
Nothing about the merge should touch game logic; it is purely a build-system
change.

## Current state — two independent builds

### `clean/` (desktop), today
- `gen_ninja.sh` is a bash generator (not hand-written) that `find`s the
  source set and **prints** a `build.ninja` — re-run only when the file set
  changes, not on every edit (ninja's own depfiles handle that).
- One `cxx` rule (`g++ -MMD ... -c $in -o $out`), one `cc` rule (`gcc`), one
  `link` rule (`g++ ... -o $out $in $SYSLIBS`), each fed by flag strings
  built up over ~15 shell variables (`DEFS`, `OF_INC`, `SYSLIBS`, ...).
- Compiles: 15 `src/game/*.cpp` game classes (unmodified, no `#define`) +
  the vendored openFrameworks 0.7.1 core (`vendor/of_core/`, minus
  video/serial/other-backend TUs) + a few addons + `src/port/main.cpp`.
  Object files land at `obj/<basename>.o` — **flat, no subdirectory**, so
  two different source files that happen to share a basename would
  collide. Doesn't happen today because the source set is one flat list.
- Also generates `harness`/`waves` test rules (`ninja test`, `ninja golden`)
  that shell out to `tests/harness.sh` / `tests/waves.sh`.

### `playdate/`, today
- A conventional (non-generated) `Makefile`. Three real targets that matter:
  - `Source/pdex.so` — the **simulator** binary: `g++ -shared -fPIC` (host
    compiler, but a *shared library*, not an executable — loaded by
    `PlaydateSimulator` via `dlopen`/`dlsym("eventHandler")`).
  - `Source/pdex.elf` → `Source/pdex.bin` — the **device** binary:
    `arm-none-eabi-g++`/`gcc`, bare-metal flags (`-fno-exceptions
    -fno-rtti -mthumb -mcpu=cortex-m7 ...`), a custom linker script
    (`$(SDK)/C_API/buildsupport/link_map.ld`), then `arm-none-eabi-strip`
    + `arm-none-eabi-objcopy --set-section-flags .bss=alloc,load,contents,data`
    (device-only .bss-zeroing fix — see `playdate/README.md`, "Device C++
    notes").
  - `Playagon.pdx` — `pdc -sdkpath $(SDK) Source Playagon.pdx`, packaging
    the **whole** `Source/` tree (binaries + `Source/data/` audio +
    `Source/images/`), depends on both binaries above.
  - Both binaries compile the **same** `$(GAME_CPP)` file list: `src/main_pd.cpp`
    + `shim/pdof.cpp` + the 15 `clean/src/game/*.cpp` files (exact same 15
    as the desktop `GAME_TUS` list in `gen_ninja.sh` — verified by direct
    comparison while writing this plan), compiled with
    `-DPLAYAGON_PLAYDATE -Ishim -I../clean/src/game`, once per target with
    different toolchains/flags.
  - `tests/hostpd` — a *third*, unrelated compile: plain `gcc` compiles
    `tests/hostpd.c` (the headless fake-PlaydateAPI harness — see
    `playdate/README.md` "Headless smoke harness") linked with `-ldl`.
    `hostcheck` runs it against `Source/pdex.so` and asserts on its stdout.
- **The `sdl:` target (and everything CMake/`sdl-playdate`-related) is
  DEAD CODE** — confirmed while writing this plan: `Source/pdex.so` and
  `Source/pdex.elf`'s actual recipes don't reference `$(SIMLIB)`/`$(DEVLIB)`
  or link `-lSDL2` at all (a comment at Makefile:79-80 says so explicitly —
  "the sdl-playdate fork is no longer in the frame path"). **Drop the whole
  `sdl`/CMake section on merge**; don't port it. This alone removes the
  `cmake` dependency and the one-time `make sdl` step from the README.

## Non-goals

- No game-logic changes. If a gate fails after the merge, the bug is in the
  ninja rules, not the code — fix the build, don't touch `src/game/`.
- Not migrating `playdate/`'s asset pipeline semantics (ogg→pda conversion
  is `pdc`'s job already, not reimplemented in ninja) — ninja only needs to
  get the two binaries built and hand the `Source/` tree to `pdc`.
- Not resolving `clean/NEXT.md`'s own in-flight work (raw-offset member
  naming, etc.) — orthogonal, don't let this plan block or get blocked by it.

## Target end state

```
clean/
├── gen_ninja.sh          # extended: emits desktop rules (unchanged) AND
│                         # playdate sim/device/pdc/hostpd rules
├── build.ninja           # GENERATED, now has both target families
├── src/
│   ├── game/*.cpp        # unchanged — shared by both ports, untouched
│   └── port/             # desktop-only driver (unchanged)
├── obj/                  # desktop objects (unchanged, flat)
├── obj-pd-sim/           # NEW — playdate sim objects (own dir: same
│                         # source basenames, different flags, must not
│                         # collide with obj/ or obj-pd-device/)
├── obj-pd-device/        # NEW — playdate device objects
├── dist/superhexagon     # unchanged
└── playdate/             # MOVED from ../playdate/ (sibling → subdir)
    ├── src/main_pd.cpp, src/pd_setup.c
    ├── shim/*
    ├── tests/hostpd.c
    └── Source/            # pdc input tree: pdex.so, pdex.bin land here;
                            # data/, images/ already live here
```

Two new top-level ninja targets (names to bikeshed with the user, these are
placeholders): `ninja pdx` (→ `Playagon.pdx`) and `ninja pdcheck` (→
runs `tests/hostpd`, mirrors today's `hostcheck`). `ninja` with no
argument should very likely keep building **only** `dist/superhexagon`
(today's `default port` line) — building the Playdate target by default
would slow down every desktop-only `ninja` invocation and requires the SDK
+ arm-none-eabi toolchain to be present, which desktop-only contributors
may not have. Confirm this default with the user; it's the one part of
"target end state" this plan is deliberately not deciding unilaterally.

## Migration steps

1. **Move `playdate/` into `clean/playdate/`** (`git mv` if/when `playdate/`
   is ever version-controlled — today it isn't, see Gotchas). Fix the one
   relative path this breaks: `CLEANSRC = ../clean/src/game` in the old
   Makefile becomes `../src/game` (one level shallower now that `playdate/`
   is *inside* `clean/`, not beside it). Audit `playdate/shim/*.cpp`,
   `playdate/src/main_pd.cpp`, `playdate/tests/hostpd.c`, and
   `playdate/README.md` for any other `../clean` or `../../playdate`-style
   relative paths and fix each.

2. **Extend `gen_ninja.sh`**, don't write a second generator. Add:
   - A `PD_SDK` variable (`${PLAYDATE_SDK_PATH:-/opt/playdate-sdk}`, matching
     the old Makefile's default) and an existence check — if the SDK isn't
     found, still emit the desktop rules and *skip* the Playdate rules with
     a warning, so `clean/`'s existing desktop-only workflow never breaks
     for someone without the SDK installed. (Decide with the user whether
     "skip silently" or "hard error" is preferred — leaning skip, since
     today's desktop contributors have no reason to have the SDK.)
   - Three new flag-string blocks mirroring `DEV_CFLAGS`/`SIM_DEFS`/
     `CXX_GAME_FLAGS` from the old Makefile verbatim — copy the exact
     flags, don't re-derive them from first principles, they're tuned
     (see especially the `--defsym` unwind-table trick and the `.bss`
     objcopy step, both load-bearing per `playdate/README.md`'s device
     notes).
   - New ninja `rule`s: `cxx_pd_sim` (host g++, sim flags/defines),
     `cxx_pd_device` (arm-none-eabi-g++), `cc_pd_device` (arm-none-eabi-gcc,
     for `src/pd_setup.c`), `link_pd_sim` (`g++ -shared -fPIC ...`),
     `link_pd_device` (arm-none-eabi-g++ with the custom linker script),
     a `postprocess_pd_device` rule (strip + objcopy, 2 commands — either
     one ninja rule with both commands chained with `&&`, or two rules in
     series), and a `pdc` rule (`pdc -sdkpath $SDK Source $out`).
   - New `build` edges: for each of the 15 shared `src/game/*.cpp` (plus
     `playdate/src/main_pd.cpp` and `playdate/shim/pdof.cpp`), one edge
     into `obj-pd-sim/<basename>.o` (rule `cxx_pd_sim`) and one into
     `obj-pd-device/<basename>.o` (rule `cxx_pd_device`) — **both must
     exist**; this is the crux of "compile the same 15 files three ways"
     (desktop/`obj/`, sim/`obj-pd-sim/`, device/`obj-pd-device/`) that
     ninja handles natively as long as the output paths don't collide.
   - The `pdc` edge's dependency needs to cover the *whole* `Source/` tree
     (data/images, not just the two binaries) — ninja doesn't glob, so
     either declare `Source/data/**` and `Source/images/**` as explicit
     order-only prerequisites (`build Playagon.pdx: pdc Source/pdex.so
     Source/pdex.bin || <every data/image file, found by the same `find`
     pattern gen_ninja.sh already uses for other file lists>`), or accept
     that asset changes need a manual `ninja pdx` re-run (asset files
     change far less often than source, so this may be an acceptable
     simplification — flag it as a decision for the user rather than
     over-engineering it).

3. **Port `tests/hostpd`** as its own tiny rule (`cc_hostpd` or reuse `cc`
   with different flags) + a `pdcheck` rule that shells out to run it and
   grep its output, mirroring the old `hostcheck` Makefile target
   (Makefile:157-163) almost verbatim — this part is a direct, low-risk
   port since it's just "compile one file with gcc, then run a test
   script."

4. **Drop the `sdl`/CMake section** entirely (see "dead code" note above)
   — do not port it. Delete the corresponding paragraph from
   `playdate/README.md`'s prerequisites/build sections once the merge
   lands, and drop the `cmake`/`sdl-playdate` mentions from the top-level
   build instructions.

5. **Update both READMEs.** `playdate/README.md`'s "## Build" section is
   entirely Makefile-centric (`make sdl && make`, `make run`,
   `make hostcheck`) and needs rewriting for `ninja <target>` from
   `clean/`. `clean/README.md` should gain a short pointer to the Playdate
   target (it currently only documents the desktop build).

## Verification (must pass before calling this done)

Run **both** existing gates, unmodified, after the merge — they're the
proof nothing regressed:
- `cd clean && ninja && tests/harness.sh verify` — desktop, expect 12/12
  `MATCH` (current baseline; see recent session history in
  `MEMORY.md`/`playagon-playdate-relink.md` if available for the exact
  count, it changes as goldens are added).
- `ninja pdx && ninja pdcheck` (or whatever the final target names are) —
  Playdate, expect `hostcheck OK (run ticked + death fired)`, same
  assertion the old `make hostcheck` made.
- Byte-for-byte sanity check worth doing once: `Playagon.pdx` built via the
  new ninja rules vs. one last build via the *old* Makefile (before
  deleting it) should produce identical `pdex.so`/`pdex.bin` — diff them.
  This catches silent flag drift during the port far more reliably than
  "it built and hostcheck passed."

## Gotchas / risks (learned the hard way this session and prior ones —
## don't re-discover these)

- **`playdate/` has no git repo today** (`git status` inside it fails with
  "not a git repository"); `clean/` does. Check with the user whether they
  want `playdate/` brought under `clean/`'s existing git history as part of
  this move (a `git add` after the `mv`) or kept/gitignored separately —
  don't assume either way.
- **Object file collisions**: `gen_ninja.sh` today uses bare
  `obj/$(basename).o` paths. The three-way compile (desktop/sim/device) of
  the same 15 filenames makes per-target object directories (`obj/`,
  `obj-pd-sim/`, `obj-pd-device/`) a *hard requirement*, not a style
  choice — get this wrong and ninja will either error on conflicting
  outputs or silently use the wrong flags' object for a link.
- **Device build needs `arm-none-eabi-gcc`/`g++` present** — like the SDK
  check in step 2, decide (with the user) whether `gen_ninja.sh` should
  degrade gracefully (desktop + sim only) when the cross-toolchain is
  missing, same reasoning as the SDK check.
- **`-DPLAYAGON_PLAYDATE` must NOT leak into the desktop compile edges** —
  it's what keeps `dist/superhexagon` byte-for-byte identical to before the
  Playdate guards existed. Double check the generated `build.ninja` after
  first-run: grep it for `PLAYAGON_PLAYDATE` and confirm it appears **only**
  in the `obj-pd-sim/`/`obj-pd-device/` edges.
- **The `.bss`-zeroing `objcopy` step is load-bearing, not cosmetic** — a
  real device-boot crash (poisoned heap, see `playdate/README.md`'s device
  notes) was traced to skipping equivalent behavior. Don't "simplify" it
  away while porting the recipe.
- **`--defsym __exidx_start=0,__exidx_end=0`** in the device link step is
  similarly load-bearing (empty unwind table for a `-fno-exceptions`
  program) — copy the whole `DEV_LDFLAGS` string as-is.
- Two files were left **intentionally uncommitted** in `clean/` as of this
  plan being written (`src/game/gameclass_drawgui_shapes.cpp`,
  `src/game/gameclass_drawgui_text.cpp` — unrelated Playdate UI work, ask
  before committing). Don't assume `git status` being non-clean in
  `clean/` at the start of this task means something is broken.
- `clean/`'s desktop gate takes real wall-clock time (headless weston +
  frida, ~seconds per golden) — don't run it in a tight loop while
  iterating on ninja rules; iterate on `ninja pdx`/`ninja pdcheck` (much
  faster, no compositor) until that's solid, then do a final full
  `tests/harness.sh verify` pass.

## Open questions for the user (don't guess — ask)

1. Default `ninja` target: desktop-only (current behavior, recommended) or
   build everything?
2. Should `playdate/` join `clean/`'s git repo in this same change, stay
   ungitignored-but-untracked, or get its own repo?
3. Exact names for the new top-level targets (`pdx`/`pdcheck` used above
   are placeholders).
4. Is the asset-tree dependency simplification in step 2 (manual re-run on
   asset changes, not auto-tracked by ninja) acceptable, or does it need
   full `find`-based tracking like the source lists get?
