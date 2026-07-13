# tests/ — headless, stateless golden-trace harness

The regression gate for the clean port. It runs `dist/superhexagon` under a
**private headless [weston](https://gitlab.freedesktop.org/wayland/weston)
compositor** (no window appears on your desktop), with determinized RNG / time /
input over a **fresh XDG fixture** (nothing persists between runs), captures a
per-frame **state trace**, and diffs it against a committed **golden** trace.

It needs **no original binary** — the golden was certified faithful to the
shipped game once (see below), and is the reference from then on.

```sh
cd clean
ninja                       # build dist/superhexagon
./tests/harness.sh verify   # headless: run every input, diff vs golden  (or: ninja test)
```

## Usage

```sh
tests/harness.sh capture   [input...]   # (re)write golden/<input>.jsonl.zst
tests/harness.sh verify    [input...]   # run each input, diff vs golden — nonzero exit on any divergence
tests/harness.sh selfcheck [input...]   # run one input twice, diff the two (determinism check)
```
Default input set = every `tests/inputs/*.json` **except** `autoplay_*` (long
bot-driven runs — name them explicitly to capture/verify, e.g.
`harness.sh verify autoplay_stage0`). Env knobs: `FRAMES` (default 900), `SEED`
(default `0xC0FFEE`), `FAKE_TIMER` (default 0), `JOBS` (default 4 — inputs run
in parallel under one compositor), `FAST` (default 1 — uncaps the 60 fps frame
governor; state is a function of the frame index alone, so only wall time
changes; `FAST=0` restores real-time pacing).

The full 5-input gate takes ~25 s (was ~110 s at real-time 60 fps with
per-member trace reads). Goldens are zstd-compressed (~330 KB total for 6
traces, was 82 MB).

### Renaming traced members

The golden's keys carry the member names current at capture time. When a
`field_XXXX` gets a real name, add a line to `renames.txt`
(`gc.field_5598 = gc.splash_fade_active`) and update the same name in
`gen_layout.py`'s `WINDOWS_BY_NAME`/`CTL_MEMBERS`/`DRAW_NOISE` — no recapture
needed. `verify.py` FAILS (`COVERAGE LOSS`) if a golden field vanishes from the
current trace (a rename without a map entry), so renames can't silently shrink
the gate.

### Autopilot (rollout bot)

`AUTOPILOT=1` makes the bot steer any input instead of a fixed key script
(receding-horizon: simulates LEFT/RIGHT/coast, commits to beat rotating gaps).
`autoplay_*` inputs always run it, for `AUTO_FRAMES` frames (default 1500).
Useful for reaching states a short scripted death sequence never gets to:

```sh
AUTO_FRAMES=3600 tests/harness.sh verify autoplay_stage0   # ~1 min of live stage-0 play
```

### Diagnostics: SHOTS, DUMP_WAVES, DEBUG_GEOM, FORCE_WAVE

These add extra fields to the trace for investigating a specific bug — not
part of the regular gate. When any of them is set, `capture` writes to
`tests/scratch/` instead of `tests/golden/`, so a diagnostic run can never
clobber a committed golden.

- **`DEBUG_GEOM=1`** — capture the draw-scratch geometry windows
  (`geom_x/y/z`, `screenx` — 8.4 KB/frame, always noise-masked) and enable the
  per-vertex `setpoint`/`compose3dframe` console hooks. Off by default: the
  setpoint attach fires per drawn vertex and dominates the frame budget.

- **`SHOTS="f1,f2,..."`** — dump rendered frames (via `glReadPixels`) as PPM
  files into `tests/shots/` at the given frame numbers. For render-only bugs
  the frame-state oracle can't see (it only compares CPU game state, not
  pixels) — e.g. the walls-vanish bug left state healthy but culled every wall
  at render time.
- **`DUMP_WAVES=1`** — hooks `gameclass::generatewave` and logs
  `{t:"wave",param,spawns:[[field0,dist,width],...],rng,seed,delta}` per call:
  the exact obstacles it just activated, the `ofRandom` call count, the
  resolved `wave_pattern_seed`, and which `ctl` fields changed. Ground truth
  for decoding a wave pattern from its source instead of guessing.
- **`FORCE_WAVE=<param> [FORCE_WAVE_COUNT=n] [FORCE_WAVE_FRAME=f]`** — directly
  invokes `generatewave(param)` via a raw `NativeFunction` call, `count` times
  in a row (each on a freshly-zeroed `enemies[]`), instead of waiting for
  normal gameplay to select that wave ID. Some wave IDs are **never** chosen by
  the level's own wave-sequencing logic within reachable play (no amount of
  survival time reaches them) — this is the only way to get ground truth for
  those. Combine with `DUMP_WAVES`-style records (emitted automatically as
  `{t:"force_wave",...}`) to decode the pattern. **Caveat:** repeated
  force-calls within one process do not reliably reproduce the same RNG
  sequence across *separate* process launches (a Frida limitation with
  `Interceptor.replace` nested inside a directly-invoked `NativeFunction` —
  confirmed by instrumenting the LCG state directly). Use it to validate a
  *shape/formula* (does this call's resolved `seed` correctly predict this
  call's spawn pattern, checked across many samples from one process) — not
  for byte-exact cross-binary comparison. For that, fall back to real
  gameplay swap-and-diff (capture from binary A, swap in binary B, verify), or
  a **single** force-call per process launch (that reproduces correctly).

```sh
FORCE_WAVE=113 FORCE_WAVE_COUNT=50 FRAMES=60 tests/harness.sh capture start_and_die
```

Requires `weston`, `Xwayland`, `frida` on `PATH`. The game is OF 0.7.1 →
GLUT/X11, so weston runs XWayland; a fixed **768×480** headless output matches the
game's window (`ofSetupOpenGL(768,480)`).

## How it's headless / stateless / self-contained

- **Headless** — a throwaway `weston --backend=headless --xwayland` on a private
  socket + `$XDG_RUNTIME_DIR`; the game renders to an offscreen XWayland display.
  Torn down (whole process group) on exit via `trap`. Nothing touches your
  session. *(Because the trace records CPU-computed game state, not pixels,
  offscreen software rendering is behaviorally identical to a visible window.)*
- **Stateless** — `fixture/xdg/` (game-written defaults + `username=AAA` +
  `tutorialflag=1`) is copied to a scratch `XDG_DATA_HOME` per run and deleted
  after, so frame-0 state is identical every time.
- **Deterministic** — `trace_common.js` (Frida) seeds the RNG, fakes the timer,
  and injects the scripted input, then snapshots state at each `update()` exit.
  Fields in `noise.txt` (draw-derived values + process-unique heap pointers) are
  ignored by `verify.py`.
- **Behavior-masked, not byte-masked, for `enemies[]`** — the snapshot zeroes
  the leftover `field0`/`distance`/`width`/`kind` bytes of every **inactive**
  slot before hashing. Some decompiled wave-spawn code writes those fields to
  a slot without ever setting its `active` flag (a dead write — the "spawn"
  never renders or collides); the old byte-exact hash treated that leftover
  as real state and flagged correct rewrites as divergences. Only the active
  set and active walls' fields are behavior-relevant.

## Files

| file | role |
|---|---|
| `harness.sh` | the runner (compositor lifecycle + parallel capture/verify/selfcheck) |
| `trace_common.js` | Frida determinism + per-frame state snapshot (resolves the port by **symbol name**, reads state by offset — valid on any build of `src/`) |
| `verify.py` | self-contained trace comparator (frame-by-frame, noise-ignored, rename-aware, fails on coverage loss) |
| `renames.txt` | member renames since the goldens were captured (`old = new`) |
| `noise.txt` | fields legitimately non-deterministic (draw output, heap pointers) |
| `inputs/*.json` | scripted input event lists `[{f,ev,key}]` |
| `fixture/xdg/` | pinned XDG profile (the "stateless" seed) |
| `golden/*.jsonl.zst` | committed reference traces (zstd) |

## Golden certification (one-time)

The committed golden was proven faithful to the shipped GOG binary via the
`decomp/` differential oracle, run headless: `start_and_die` **MATCH through
frame 899**, `stage3_start` diverges at **frame 364** (the by-design palette-fade
cosmetic, documented in `noise.txt`). After that certification the original
binary and `decomp/` are no longer part of the gate.

Format re-freezes (e.g. dropping the diag geometry windows, zstd) preserve the
chain: the build is first verified MATCH against the previous goldens, then the
same build recaptures them — same certified behavior, new container.

## Status: milestone M1

The trace/determinism layer still rides on **Frida**. The end state (**M2**) is
to move `--seed` / `--fake-timer` / `--replay` / `--record` **into the binary**
(it already has `--fake-timer`), dropping Frida so the gate is just *build → run
headless → diff golden*.
