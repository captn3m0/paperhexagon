# SIMPLIFY.md — remove the decomp scaffolding from this tree

Executable brief, written 2026-07-12 for a fresh session. Work **only inside
this directory** (`/home/nemo/projects/personal/playagon/clean`). Read
`README.md` first — it describes the tree, the Ninja build, and the two
load-bearing compiler flags.

## Goal (user decision)

This tree should read like a normal openFrameworks-era game source port:
plain C++ headers and `.cpp` files that `#include "ofMain.h"` (and the addon
headers) directly, compiled and linked against the vendored OF source — with
**no decomp-era gating**. The `decomp/` sibling keeps all the byte-matching
scaffolding; none of it belongs here. Concretely: after this work,
`grep -rn "USE_REAL_OF\|PORT_TEXT_WIP\|of_compat\|oframeworks" src/ gen_ninja.sh build.ninja`
must return nothing.

## Hard constraints

- **Behavior must not change.** This is a mechanical de-scaffolding pass, not
  a refactor. The verification gate below must pass.
- **Keep** `-fno-strict-aliasing` (see README "About the code" — removing it
  silently corrupts the game). NOTE: this doc predates the ABI switch — the
  `-D_GLIBCXX_USE_CXX11_ABI=0` flag it originally also required has since been
  RETIRED; the tree is on the modern `std::string` ABI now.
- **Keep raw-offset member access** (`*(int*)(self + 0xNNN)`) and the
  offset-documentation comments. Converting offsets to named members is a
  separate future project, not this one.
- **Do not touch `../decomp/`** — its byte-matching build depends on the
  gated forms of the shared sources. This tree has its own copies; edit only
  here.
- **Do not "improve" game logic.** Oddities like the double
  `seekangle(0x2d)` are faithful to the original binary. Leave them.
- Any game run: `timeout 15 ...`, and clean up with
  `pkill -f 'dist/superhexagon'` **in a separate shell call** afterwards.

## The scaffolding inventory (verified 2026-07-12)

| item | where | what to do |
|------|-------|------------|
| `src/game/of_compat.h` | included by every game TU | delete; consumers include `"ofMain.h"`, `"ofxXmlSettings.h"`, `"ofxHttpUtils.h"`, `"ofxShapeBatchRenderer.h"` directly (only the TUs that actually use each addon need its header). The `void getUserDir(char*);` declaration it carries must move to the files that call it (or a tiny new `src/game/getuserdir.h`). |
| `src/game/oframeworks.h` | the byte-match mock; only reachable via of_compat's `#else` | delete |
| `#ifdef/#ifndef USE_REAL_OF` | `gameclass.cpp` (4 sites, incl. the `PTS8` macro pair at lines ~40-42), `superhex.h` (3), `scoreclass.cpp` (2), `gameclass_ctor.inl` (1), `gameclass_dtor.inl` (1), `stubs_auto.cpp` (2) | resolve each: **keep the `USE_REAL_OF` branch**, delete the mock branch and the conditional. For `PTS8`, keep the explicit-offset form (`*(double*)((char*)this + 0x8 + (long)(k)*8)`) — the `pts8[k]` array form is byte-match-only UB. |
| `#ifdef PORT_TEXT_WIP` | `gameclass.cpp:~1422` (includes `gameclass_drawgui_text_port.inl`, else empty stub) and `superhex.cpp:~296` | make the real-text branch unconditional; delete the empty `drawgui_text` fallback and both conditionals |
| `src/game/stubs_auto.cpp` | whole body is `#ifndef USE_REAL_OF` → compiles to nothing here | delete the file (it is a compile edge in `build.ninja` — regenerate) |
| `src/port/addon_stubs.cpp` | not in the build graph; kept "for reference" | delete (the reference copy lives in `decomp/`) |
| `src/port/freeimage_stubs.c` | **the live FreeImage mock — IS linked** | keep |
| `gen_ninja.sh` line ~69 | `DEFS="-DUSE_REAL_OF -DPORT_TEXT_WIP -DOF_SOUND_PLAYER_OPENAL -DOF_SOUNDSTREAM_PORTAUDIO -D_GLIBCXX_USE_CXX11_ABI=0"` | drop `-DUSE_REAL_OF -DPORT_TEXT_WIP`; keep the other three |
| comments referencing `match.py` / dockcc / byte-matching / "the port build" vs "the match build" | scattered in `src/game/*.{h,cpp,inl}` headers | light touch: where a comment describes a *gate that no longer exists*, delete or reword it; keep offset/layout/provenance comments — they are load-bearing documentation |

Also update `README.md` after the work: the "About the code" bullet about
`addon_stubs.cpp` and any mention of `USE_REAL_OF`/of_compat must go; the
"Translation units" and directory-layout sections must list the final file
set.

## Order of work

1. `gameclass.cpp` PTS8 + its other `USE_REAL_OF` sites; build after each TU.
2. `superhex.h`, `scoreclass.cpp`, the two `.inl` sites, `PORT_TEXT_WIP`.
3. Replace `of_compat.h` includes across all TUs; delete `of_compat.h`,
   `oframeworks.h`, `stubs_auto.cpp`, `addon_stubs.cpp`.
4. Edit `gen_ninja.sh` (DEFS + nothing else), run `./gen_ninja.sh`, `ninja`.
5. README updates.
6. Full verification (below).

`ninja` after every step — the tree must never stay broken across steps.

## Verification gate (run all of it)

1. **Build from scratch:** `ninja -t clean && ./gen_ninja.sh && ninja` —
   links `dist/superhexagon` with zero new warnings-as-errors.
2. **Smoke:** `cd dist && timeout 15 ./superhexagon` — window opens, title
   hexagon spins, HUD text renders; Space starts a run; music + "begin"
   voice play at run start. Then, in a separate shell call:
   `pkill -f 'dist/superhexagon' ; true`.
3. **Oracle certification (the strong gate).** The decomp tree's
   differential oracle can trace this binary against the original GOG
   binary. It hardcodes the port binary path, so temporarily install ours:
   ```sh
   cd ../decomp
   cp build/port/superhexagon build/port/superhexagon.bak
   cp ../clean/dist/superhexagon build/port/superhexagon
   NOISE=$(grep -v '^#' tools/noise_port_draw.txt | grep -v '^$' | sed 's/^/--ignore /' | tr '\n' ' ')
   for i in start_and_die steer_and_die death_restart; do
     timeout 240 tools/diffbehavior.py run --frames 900 --input tools/inputs/$i.json $NOISE | tail -1
   done
   timeout 240 tools/diffbehavior.py run --frames 900 --input tools/inputs/stage3_start.json $NOISE | grep -E "DIVERGENCE|MATCH"
   mv build/port/superhexagon.bak build/port/superhexagon
   ```
   Expected: `MATCH through frame 899` for the first three;
   `FIRST DIVERGENCE at frame 364` for stage3_start (that one is a
   documented by-design palette-fade cosmetic — frame 364 exactly, not
   earlier). **Any earlier divergence means the simplification changed
   behavior — bisect your edits, do not adjust the noise list.**
4. **Grep gate:**
   `grep -rn "USE_REAL_OF\|PORT_TEXT_WIP\|of_compat\|oframeworks" src/ gen_ninja.sh build.ninja` → empty.

## Background you may need

- The `.inl` files are textual includes compiled inside their parent class
  `.cpp` — never rename them to `.cpp` (README explains).
- `dist/` must contain `data/` + `SuperHexagon.png` when running; both are
  already there.
- Poco is gone: it was OF 0.7's file/thread/time + HTTP/leaderboard path, all
  removed with the OF-nightly upgrade. Nothing links it; the old `prebuilt/poco/`
  static libs have been deleted.
- This tree is not a git repository; there is nothing to commit. Leave the
  working tree tidy (no editor backups, no stray objects).
