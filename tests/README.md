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
tests/harness.sh capture   [input...]   # (re)write golden/<input>.jsonl
tests/harness.sh verify    [input...]   # run each input, diff vs golden — nonzero exit on any divergence
tests/harness.sh selfcheck [input...]   # run one input twice, diff the two (determinism check)
```
Default input set = every `tests/inputs/*.json`. Env knobs: `FRAMES` (default
900), `SEED` (default `0xC0FFEE`), `FAKE_TIMER` (default 0).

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

## Files

| file | role |
|---|---|
| `harness.sh` | the runner (compositor lifecycle + capture/verify/selfcheck) |
| `trace_common.js` | Frida determinism + per-frame state snapshot (resolves the port by **symbol name**, reads state by offset — valid on any build of `src/`) |
| `verify.py` | self-contained trace comparator (frame-by-frame, noise-ignored) |
| `noise.txt` | fields legitimately non-deterministic (draw output, heap pointers) |
| `inputs/*.json` | scripted input event lists `[{f,ev,key}]` |
| `fixture/xdg/` | pinned XDG profile (the "stateless" seed) |
| `golden/*.jsonl` | committed reference traces |

## Golden certification (one-time)

The committed golden was proven faithful to the shipped GOG binary via the
`decomp/` differential oracle, run headless: `start_and_die` **MATCH through
frame 899**, `stage3_start` diverges at **frame 364** (the by-design palette-fade
cosmetic, documented in `noise.txt`). After that certification the original
binary and `decomp/` are no longer part of the gate.

## Status: milestone M1

The trace/determinism layer still rides on **Frida**. The end state (**M2**) is
to move `--seed` / `--fake-timer` / `--replay` / `--record` **into the binary**
(it already has `--fake-timer`), dropping Frida so the gate is just *build → run
headless → diff golden*.
