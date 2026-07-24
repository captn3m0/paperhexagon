# NEXT.md — name the raw-offset members, one class at a time

Follow-on to `SIMPLIFY.md` (done). That pass removed the decomp-era scaffolding;
this one converts the reconstructed **raw-offset member access**
(`*(int*)((char*)this + 0xNNN)`, `reinterpret_cast<X*>(self + 0xNNN)`, and the
`char _padN[...]` blobs in the headers) into **named struct members**, so the
tree reads like ordinary game source. Behavior must stay byte-identical; the
decomp differential oracle is the proof after every class.

## North-star goal (user, 2026): **no `reinterpret_cast` in `src/`** — ACHIEVED ✅

`grep -rn reinterpret_cast src/` == 0 (was 1960). Full gate green: scratch
rebuild (81 edges), oracle MATCH-900 on start/steer/death + stage3 divergence at
frame 364 (documented cosmetic). Keeps `-D_GLIBCXX_USE_CXX11_ABI=0` +
`-fno-strict-aliasing`.

**Caveat — not all "proper named members" yet.** Most of the tree got real
named members (superhex sub-objects, all of gameclass's own fields, musicclass,
scoreclass, graphicsclass front region, etc.). But SIX Ghidra `_impl(char*self,
char*param_1,...)` free-function files still use raw-offset **C-casts**
(`*(int*)(self+off)`), not members, because the typed-member refactor CRASHES on
them (drawgui frame-561, unresolved): gameclass_drawgui_text_port.inl,
gameclass_drawgui_shapes.inl, graphicsclass_compose3dframe.inl,
graphicsclass_compose3dframe_ending.inl, graphicsclass_setpal.inl,
graphicsclass_draw3dscene_ending.inl. Also C-cast (base pointers of giant/
intricate bodies): generatewave, transformscene, gameclass_ctor's ~178 POD
inits, initgfx, setwindowsize. FUTURE WORK: debug the drawgui typed-member crash
(gdb/ASAN at frame 561 with the start_and_die input), then convert these to
named members. Tooling: scratchpad/ff.py (type-aware free-fn converter).

## Goto/label elimination in gameclass.cpp — 559 → 28 labels (95%), all certified

User goal (2026-07-12): **"remove all labels in this file"** (`src/game/gameclass.cpp`).
The Ghidra output was `goto`/`LAB_xxxxxxxx:` spaghetti — 560 labels / 623 gotos,
543 labels in the ~15,900-line `generatewave`. Every removal is oracle-gated
(MATCH-900 on start/steer/death + stage3 f364) and the patch tooling asserts
whole-file `{`==`}` balance.

Done (each a separate commit):
- **507** dominant "exit-block skip" gotos in generatewave — `if(COND) goto L;`
  (last-in-block) skipping a short extension to a fwd single-source label →
  `if(!(COND)){ extension }`, label removed. Mechanical, provably per-shape
  (scratchpad/degoto.py). 558 → 51.
- **transformscene** fall-into-shared-else → `if/else-if/else`.
- **LAB_0041a550** (42 gotos) = the generatewave epilogue (`wave_delay` scale +
  return); inlined the 2-line return-slice at each site.
- Iterative **return/goto-terminated slice inliner** (scratchpad/degoto3.py) —
  collapsed trampolines + chains (drawgui exit chain, shared tails). ~11 labels.
- One generatewave **shared-addenemy-tail cluster** node-split into its 3 remote
  callers (mutual-exclusivity of `param_1` cases makes duplication exact).
- drawgui restructures: hyper-mode chain (LAB_004379af), interleaved P/Q pair,
  menu skips (b63a/b5a2/439406/bee2/aab9/965a).

**Remaining 3** (was 28; the generatewave web — ~25 labels — was fully
eliminated 2026-07-14, see the session section at the bottom):
- **3 in drawgui_text**: the difficulty-menu best-time display
  (LAB_0043aef7 / joined_r0x0043da3a / LAB_00439a18) — per-difficulty
  `if(hyper){TOP;goto}else BEST;goto` merges.

Two ways to finish these (both bigger than the mechanical pass): **(a)
node-splitting** — duplicate each shared tail into its callers (structure-
preserving, provably correct via case mutual-exclusivity, but code-duplicating
and intricate per-web); or **(b)** for the generatewave web specifically,
convert the inlined slot-allocs to real `gameclass::addenemy(...)` calls (there
is a real `addenemy` at gameclass.cpp; generatewave currently calls it 0 times —
everything is inlined). (b) is the clean end-state but a **semantic** refactor
far larger than "remove labels", so left as a decision. Note one non-`LAB_`
label form remains: `joined_r0x0043da3a` (grep must include `joined_`/`switchD_`/
`code_r0x`).

## Why this is safe here

The real openFrameworks / STL type sizes match the strides the reconstruction
assumed (verified with a compile probe, host GCC, old ABI):

| type | sizeof | | type | sizeof |
|------|--------|-|------|--------|
| `std::string` (COW, `_GLIBCXX_USE_CXX11_ABI=0`) | 0x8 | | `ofTrueTypeFont` | 0x168 |
| `std::vector<T>` | 0x18 | | `ofTexture` | 0x50 |
| `ofSoundPlayer` | 0x18 | | `ofRectangle` | 0x30 |
| `ofxXmlSettings` | 0x88 | | `ofxHttpUtils` | 0x208 (520) |

So named members land at the same offsets the raw casts used — as long as
`-D_GLIBCXX_USE_CXX11_ABI=0` stays. `graphicsclass.h` already proves the pattern
(named `ofTrueTypeFont`/`ofTexture`/`ofRectangle` members, gate-green).

## Method (per class — never skip an assertion or the gate)

1. In the `.h`, replace each `char _padN[N]` region with named members whose
   types sum to exactly `N` bytes; keep every later member at its current offset.
2. **Prove the layout** with compile-time assertions after the class body:
   ```cpp
   #include <cstddef>
   static_assert(offsetof(cls, member) == 0xNNN, "member");   // one per member
   static_assert(sizeof(cls) == 0xTOTAL, "cls size");
   ```
   A build that compiles means every offset held. (`offsetof` on these
   non-standard-layout classes is a GCC extension; it compiles here under `-w`.)
3. Non-trivial members (`std::string`/`vector`, `ofSoundPlayer`, `ofTexture`,
   `ofxXmlSettings`…) that the reconstructed ctor **placement-new'd by hand**
   become real members constructed **implicitly** — delete the manual
   `new (self + 0xNN) T()` from the ctor and let member-init do it (declaration
   order == offset order), exactly like `graphicsclass_ctordtor.inl`. Mind the
   matching dtor: check how the owner (`superhex::~superhex`, `gameclass` dtor)
   destroys the sub-object so you don't double-destroy or newly-destroy.
4. Rewrite the raw accesses in the `.cpp`/**all** its `.inl` fragments to the
   named members. `&arr[i]` is identical address arithmetic to
   `self + 0xBASE + i*stride`, so pointer-style calls become `arr[i].method()`.
5. **Keep raw** the genuinely-unnameable spots: arrays indexed dynamically far
   past their declared bound (gameclass `PTS8` geometry buffer, the `[1]`-sized
   arrays walked out of range) — naming them reintroduces the array-bound UB the
   port build fixed. Leave them as explicit offset arithmetic + a comment.
6. `ninja` after each class (tree never stays broken), then run the gate.

## Hard constraints (from SIMPLIFY.md — unchanged)

- Behavior must not change; `sizeof` and every offset stay byte-exact.
- KEEP `-fno-strict-aliasing`. (The old `-D_GLIBCXX_USE_CXX11_ABI=0`
  requirement was RETIRED — the whole tree, incl. Poco, is on the modern
  32-byte `std::string` ABI now. The layout table below reflects the old ABI
  and is historical.)
- Don't "improve" game logic; faithful oddities stay.
- Don't touch `../decomp/` except the temporary binary swap during the gate.

## Verification gate (run after EACH class)

```sh
cd /home/nemo/projects/personal/playagon/clean
ninja -t clean && ./gen_ninja.sh && ninja        # links clean, 81 edges
cd ../decomp
export DISPLAY=:0
cp build/port/superhexagon build/port/superhexagon.bak
trap 'mv -f build/port/superhexagon.bak build/port/superhexagon' EXIT
cp ../clean/dist/paperhexagon build/port/superhexagon
NOISE=$(grep -v '^#' tools/noise_port_draw.txt | grep -v '^$' | sed 's/^/--ignore /' | tr '\n' ' ')
for i in start_and_die steer_and_die death_restart; do
  timeout 140 tools/diffbehavior.py run --frames 900 --input tools/inputs/$i.json $NOISE 2>&1 | tail -1
done
timeout 140 tools/diffbehavior.py run --frames 900 --input tools/inputs/stage3_start.json $NOISE 2>&1 | grep -E "DIVERGENCE|MATCH"
```
Expected: **MATCH through frame 899** for the first three; **FIRST DIVERGENCE at
frame 364** for `stage3_start` (documented by-design palette-fade cosmetic —
364 exactly, never earlier). Any earlier divergence = a rename shifted a field:
bisect your edits, do NOT touch the noise list.

Notes: sound is dead in the dev environment (no JACK) — a bare `./paperhexagon`
aborts on portaudio; that is not a regression and the oracle run is unaffected.

## Checklist (smallest → largest)

- [x] `deviceclass` — already fully named (0 raw offsets)
- [x] `enemyclass` — already fully named
- [x] `highscoreclass` — already fully named
- [x] `helpclass` — already fully named
- [x] `musicclass` — named `beatdata`/`music[6]`/`effects[16]`/`loadedsong`/
      `curtrack`/`fadein`/`replaycount`/`effectsmuted`; manual placement-new
      dropped (implicit construction); offset+size static_asserts prove layout
      (`sizeof==0x1d708`). Gate: MATCH-900 ×3, stage3 f364. (superhex dtor
      comment updated — it still deliberately skips musicclass's implicit dtor.)
- [x] `scoreclass` — named `boardA/boardB[500]` (via `struct row{name;score;
      extra}` ctor = "ERROR"/0/0), `ofxXmlSettings xml`, response strings,
      form_action/name + form_names/values vectors + form_map, POD flags/
      counters; ctor collapsed to POD resets, dtor empty (implicit). Offset+size
      asserts (`sizeof==0x4160`; caught two missed pad regions @0x3fb1/0x3fbc).
      **DONE, 0 casts.** The scope-cut HTTP puns (`_httpslot`: real ofxHttpUtils
      0x208 ≠ original 0x190 slot; form-as-`ofxHttpForm`) are un-modelable by a
      rename, so they use `static_cast<T*>(static_cast<void*>(p))` (identical
      semantics, no reinterpret_cast keyword). Gate: MATCH-900 ×3, stage3 f364.
### Session update (1960 -> 660)

DONE this track: musicclass, scoreclass, **superhex** (typed sub-object members
_gc/_gfx/_music/_help/_device — the memset-then-construct was redundant, oracle-
proven), graphicsclass.cpp + text/topleft/ctordtor/updategraphicsmode, all of
gameclass (ctor/dtor/scoreio/xmlscores/controls/gameclass.cpp/generatewave/small
helpers). All five sub-object classes are size-matched typed members.

TOOLING: scratchpad/ff.py is the TYPE-AWARE free-function converter (only maps
`*(T*)(var+off)` -> `var->member` when T matches the member's declared type,
else a C-cast that preserves the pun; handles hex+decimal literals + dynamic
array indices + `reinterpret_cast<CLASS*>(var)->`). shx2.py did superhex.

**WARNING — drawgui crash (unsolved):** converting gameclass_drawgui_shapes.inl
(the `_impl(char*self,char*param_1,char*param_2)` free fn) via ff.py + signature
retype + `drawX(self,param_1,..)`->`self->drawX(*param_1,..)` + drop dead
`pgVar8` COMPILES and MATCHES frames 0..560, then the port CRASHES at frame 561
(a gameover/menu path first hit there) — steer/death crash at 462. Type-
awareness did NOT fix it, so it is a subtler mis-conversion (a wrong offset->
member, a C-cast fallback with a bad address, or a helper-call arg). Reverted.
Before retrying the drawgui clusters (text_port 407 + shapes 49), find the
frame-561 crash: bisect the file (convert half), or gdb the port at that frame.

- [ ] `graphicsclass` — free-fn clusters (compose3dframe 36, _ending 20, setpal 4,
      draw3dscene_ending 2) same char*self pattern (same crash risk); method
      files precache 11 / initgfx 2 / setwindowsize 2 are safer. gameclass_ctor
      (2), transformscene (2), drawshims (2, retire once both drawgui done).
- [ ] `graphicsclass` (old note) — DO NEXT, and it's the prerequisite for the drawgui
      clusters. Header sizeof MATCHES (0x14848) and ~68 members named, but it is
      INCOMPLETE: gameclass's drawgui + graphicsclass's own code read many
      unnamed offsets (0x6c, 0x70-0x7c, 0xb4, 0xdc-0xf8, 0x110/0x130/0x144,
      0x204/0x210/0x274/0x2ec, gametext@0x143a0, ...). Complete the header
      (name them + asserts) THEN the free-function clusters can use members.
      SCOPE: ~150 unnamed offsets, almost all in the FRONT region 0x0..0x2140
      (only winw/winh/sx..oy/transformflag/fontsizes named there; the 0x2888+
      palette/vertex region is already named). Heavily used: 0x124 (x103),
      0x120, 0xf0, 0xfc, 0xec, 0x114/0x118. Same magnitude as gameclass's front
      half — name them in graphicsclass.h with offsetof asserts + sizeof==0x14848
      (already holds), gate. scratchpad/gfxoff.py lists the accessed-but-unnamed
      offsets. Then graphicsclass.cpp is done (0 casts already) and the .inl
      free-fns + drawgui clusters + superhex become convertible.
      Tooling: scratchpad/typed.py converts a free function's body given
      var:class args (self:gameclass param_1:graphicsclass param_2:helpclass) —
      literal-offset accesses -> `var->member` (named) or `*(T*)((char*)var+off)`
      (unnamed, C-cast, hook-compliant), and `reinterpret_cast<CLASS*>(var)->` ->
      `var->`. Caveats it does NOT yet handle: change the fn signature to typed
      pointers + fix the caller (drops its casts) + convert helper calls
      `drawX(self,param_1,..)` -> `self->drawX(*param_1,..)` (retire drawshims.inl
      GC/GX macros) + dynamic array indexes like gametext[iVar2]. Gate each file.
- [~] `gameclass` — the keystone, IN PROGRESS. Header COMPLETE to
      `sizeof==0xc1c0` (back half + scoreclass `sc` + front-half config/control/
      geometry all named, offsetof-asserted). DONE files (0 casts): ctor, dtor,
      scoreio, xmlscores, controls, **gameclass.cpp** (scalars scripted, arrays/
      union/initfov/sc by hand — mind the `&scalar`-indexed landmine: make it a
      real array member, e.g. lastflags[300], never `(&field)[i]`).
      Conversion tooling: scratchpad/conv2.py builds an offset->member map from
      gameclass.h (scalars + 1-D arrays) and rewrites `*reinterpret_cast<T*>(
      self|this + 0xNNN)` -> member. Works only where the base is `this`/a
      `char* self = (char*)this` local.
      REMAINING files, and a STRUCTURAL WALL: gameclass_drawgui_text_port.inl
      (407) and gameclass_drawgui_shapes.inl (49) are NOT methods — they are
      `static gameclass_drawgui_*_impl(char *self, char *param_1, char *param_2)`
      free functions using C-casts (`*(int*)(self+off)`, don't count) + a few
      reinterpret_casts. To name members: change the signature to typed pointers
      (`gameclass*, graphicsclass*, helpclass*`), convert ALL accesses (C-casts
      too, since `self+off` then rescales), and drop the caller's 3 casts. Same
      free-function pattern in 5 graphicsclass .inls (compose3dframe[_ending],
      text, setpal, draw3dscene_ending). Also still raw: generatewave/
      transformscene/drawshims/winlevel/switchtonormalmode/scoretext/initcredits
      (small) + the ctor's last 2. PTS8 stays a C-cast (not counted).
- [ ] `helpclass` — already mostly named but header `sizeof==0x40` vs reserved
      0x48 (8 bytes short — one missing member/pad). Small fix; needed before
      superhex can type its `help` sub-object.
- [ ] `superhex` — DO LAST (blocked). 737 casts, but **702 reach into the
      gameclass region** (superhex reads gameclass fields by raw offset) and can
      only be named once gameclass's header is complete. Sub-object sizeof check:
      graphicsclass/musicclass/deviceclass MATCH (nameable as typed members now);
      gameclass (0x5458≠0xc1c0) + helpclass (0x40≠0x48) must be completed first.
      Then: name all 5 sub-objects (drop the manual placement-new, mind ctor
      order + the two ofBaseApp vptrs @0x0/0x8), name the POD tail
      (`mouseX/Y`, `int[100]@0x3e930`, `double@0x3ecc8`). Header is one
      `char _m[0x3ecd8-0x18]` blob today.

Keep this file's checkboxes current as classes land.

## Session 2026-07-13 (harness + generatewave groundwork)

**Harness is now cheap:** full 5-input gate ~25 s (was ~110 s), goldens 332 KB
zstd (was 82 MB). Frame governor uncapped (FAST=1), parallel inputs (JOBS=4),
V8 runtime, batched snapshot reads, gen_layout cached. See tests/README.md.

**Member renames no longer need a golden recapture:** add a line to
`tests/renames.txt` (`gc.old = gc.new`) + update the same name in
`gen_layout.py` lists. `verify.py` FAILS on coverage loss, so a forgotten map
entry is caught, not silently un-gated. First use: `field_5598/559c` →
`splash_fade_active/timer`. **This unblocks the semantic-naming pass over the
~555 remaining `field_XXXX` names.**

**generatewave:** all 87 hex literals decimalized (IDs/distances/widths/delays
read as game values). Branch analysis (goto/label extents per wave ID): 23
wave branches are goto-free and extractable verbatim as `gameclass::wave_<id>()`
members (~530 lines: 0,100..108,123,300,301,400,401,403,407,500,502,601,1000);
the other ~7,000 lines are welded to the 25-label shared slot-allocator web —
the real fix remains option (b) above (turn the inlined slot-search into real
`addenemy()` calls, wave by wave), now much cheaper to gate per step.

## Session 2026-07-13/14 — wave extraction + option (b) underway

**DONE (4 commits, each full-gate green: 5-input MATCH-900 + autoplay
MATCH-1500):**
- `c08ddc1` — the 19 goto-free `== N` branches extracted verbatim as
  `gameclass::wave_<id>()` members (0,100-103,105,106,108,123,300,301,400,
  401,403,407,500,502,601,1000). Fall-through bodies (100-family) keep falling
  to their shared epilogue; returning bodies get `wave_N(); return;` sites.
- `8d98602` — waves **104** (dispatched as `param_1 < 105`, why the `== N`
  scan missed it) and **107** (fall-through after `!= 107`) rewritten from
  ~490 lines of inlined slot-allocs to 15 addenemy / 10 spawnwall calls.
- `55b2919` — **option (b) opener:** welded waves **302** (triangle-stage
  sibling of 301, 6 gotos into shared tails) + **402** (RNG-free marker wave
  with a *dead-write* oddity: 5th spawn never activates but its slot-search
  grows enemy_count — kept, commented). First web GC: goto-only tail
  LAB_0042b2b0/0042b284/0042bc1a + the dead label-carrier body deleted.
- `89aa449` — welded wave **201** (6 variants incl. duplicate v2/v4 rings and
  a re-seeded v5; exited through THREE deduplicated joins). LAB_0041b383 +
  width-200 join GC'd. **The whole 200-region is now goto-free.**

**COMPLETE 2026-07-14 — generatewave is 100% goto/label-free.** Second half
of the session (8 more commits, bf82037..3e87662): waves 501+600+1001
(cluster C), 406 (partial-join cascade), 112 (reverse spiral, cluster D
source), the cluster-D GC that **exposed wave 109** (it has no param check —
it's the fall-through of the 110-family else, hidden inside what looked like
a dead carrier; the brace-balance assert caught it), 109 (110's mirror,
cluster E), 125 (self-contained), 120 (cluster F), and finally 200 (the
11-variant stage-0 base set, cluster G, three deduplicated completions).

**generatewave.cpp: 7933 → 1184 lines, 0 gotos, 0 labels, 33
`gameclass::wave_<id>()` members.** The dispatch tree is now calls only.
Every conversion was certified: FORCE_WAVE formula fit on the OLD binary
first (proves the goto-web decode), same fit on the NEW binary, full 6-golden
gate. Remaining gotos in src/ are elsewhere: superhex_gamelogic.cpp's named
labels (tick_check2 etc., its own track) and drawgui_text's 3 menu labels
(see the "Remaining 28" section above — now "Remaining 3").

## Session 2026-07-18 — main-loop readability (superhex_gamelogic/gameinput)

**gamelogic() and gameinput() are now 100% goto/label-free** (were ~114
sites), 8 gated commits 799d937..06ed685:
- The three per-stage wave pickers (s0_/s1_/s2_ webs, ~78 gotos) are
  structured decision trees keyed on the wave count; shared spawn tails are
  direct generatewave calls, 50/50 pairs via `generate_either()`. NEW GATE
  COVERAGE was added first: `stage2_start` (default set) + `autoplay_stage1`/
  `autoplay_stage2` goldens (AUTO_FRAMES=3600 bot runs, tick depth ~40) —
  before that NOTHING exercised the Hexagoner picker.
- tick_dispatch/tick_check2/tick_decay collapsed: death zeroes the tick
  scale itself, every check2 bypass has scale>=8, so `tickscale < 2` is the
  single march-vs-pullback predicate.
- Decompiler locals renamed (iVar1 was pulse/distNow/flashPhase/palFlag/
  stage), all value literals decimal (3600/7200/10801 marks etc.).
- **17 main-loop fields named** (wall_contact, morph_state, wave_cycle_step,
  level_progress, menu_id, menu_row, pause_pending, cursector,
  scene_rotation, rotate_speed, rotate_dir, tutorial_active/phase/tick,
  special_screen, whiteout_timer, await_key_release); 14 traced ones mapped
  in renames.txt. field_118 deliberately NOT renamed (drawgui_text also
  writes it as a colour slot). ~65 field_XXXX left in gameclass.h.

**Traps hit (do not repeat):**
- A plain `tests/harness.sh capture` OVERWRITES committed goldens — only
  diagnostic-env runs redirect to scratch/. Restore via git checkout.
- Member renames must ALSO update `tests/trace_common.js`: the autopilot
  and force_wave read members BY NAME (apRead/LAY.ctl); a stale name
  silently falls back to a default — caught only because autoplay_stage2's
  golden diverged at the bot's steering (f480), not by verify.py's
  coverage-loss check (renames.txt only covers trace keys).
- gameinput's wheel-confirm assigns the LOCAL `state` (0/1/2); the pulse
  gate must force state back to -2 to skip the always-returning rotation
  block, else the same-frame wheel->run transition fires a frame late.

Remaining goto webs in src/: graphicsclass.cpp compose3dframe[_ending]
(LAB_0044* — draw-side, next candidate) and drawgui_text's 3 menu labels.

**The proven per-wave recipe (kept for reference — the generatewave pass is
done; reuse it if another Ghidra-web file needs the same treatment):**
1. Decode the wave's spawn list from source (each inlined slot-search +
   field writes == one spawnwall/addenemy; gotos land in shared tails that
   finish the last spawn — trace which join writes which field0/width/delay).
2. `FORCE_WAVE=<id> FORCE_WAVE_COUNT=40 FRAMES=180 tests/harness.sh capture
   start_and_die` on the OLD binary; validate every record against the
   closed-form formula (scratchpad fwcheck.py pattern: spawns as a function
   of the recorded resolved seed; support multi-candidate for variant waves).
   This proves the decode INCLUDING the goto-web paths before touching code.
3. Rewrite as `wave_<id>()` (spawnwall for direct distances, addenemy where
   the wave's own body already used base-relative), replace body with
   `wave_<id>(); return;`, declare in gameclass.h.
4. Delete tails/labels that lost their last goto source (assert brace balance
   and grep the label names — deleted-label references in comments are fine).
5. Rebuild, re-run FORCE_WAVE (40 samples) on the NEW binary, then the full
   gate. Commit per wave/cluster.

Gotchas learned: the resolved seed under FORCE_WAVE is launch-nondeterministic
(Frida) even for a single call — never byte-compare one record across
binaries; compare seed-RELATIVE shapes (RNG-free waves like 402 CAN be
byte-compared). `delta` only lists fields that changed that call. Ghidra
splits one wave across partial joins at different dedup granularity (201 used
three), and duplicate variants are real (201 v2 == v4).

## Session 2026-07-18 — constructor modernization (readability)

User goal: **"more readable / more human instead of looking decompiled — use
new constructors from C++."** All class ctors converted from decompiled
assignment bodies to modern C++ idioms. Two gated commits:

- **Small classes → member-initializer lists** (`enemyclass`, `musicclass`,
  `scoreclass`, `graphicsclass`). The `graphicsclass` ctor's raw
  `((char*)this)[0x29fc]=0` write is now the named member `field_29fc`;
  `scoreclass`'s `flags[]` uses brace-init `flags{0,0,1,1}`; `enemyclass`'s
  `0xa0`/`0xf` obstacle defaults decimalized to `160`/`15` (+ header comments).
  `fadein`/`_pad3[0]` left exactly as the original ctor had them.
- **`gameclass` ctor de-decompiled** (body kept — 178 fields, many set from XML
  or twice, so a member-init list doesn't fit): dropped the `char*self /
  gameclass*gc` aliasing + `gc->` prefix, deleted the 9 redundant raw
  `*(unsigned long*)(&vec)=0` writes (no-ops on empty vectors), converted the 4
  `*(unsigned long*)(&field)=0` double zero-writes to named assignments, dropped
  the `sinv`/`cosv` aliases. No offset/order/value changed.

Both certified: frame-state MATCH-900 (13 inputs) + autoplay MATCH-1500
(stage0/1/2) + wave-table (33 ids, 309 rows). FUTURE (not done, larger/riskier):
fold `gameclass`'s pure-constant defaults into header default-member-initializers
so the ctor body shrinks to just the sin/cos build + XML load.

## Session 2026-07-19 — remove all networking code

User goal: **"remove all networking code"** (and, initially, "implement the
arcade leaderboard" — retracted: *"nvm, i haven't tested arcade mode"*, so the
local arcade tables were left untouched). Re-baselining goldens was authorized
but proved unnecessary — the networking was dead code.

Removed end-to-end (commit): the online Scoreoid leaderboard path, which was
never functional here (placeholder api_key/game_id, an unconstructed HTTP client
in `_httpslot`).
- **scoreclass**: deleted `reportScore`/`getleaderboard`/`processleaderboards`/
  `newResponse`/`init` (the async HTTP methods), the Scoreoid credentials, the
  `ofxHttpUtils` include, and the `ofxHttpResponse` fwd decl. KEPT: `username`,
  the empty platform-hook stubs, `getleaderboardname`/`reportAchievement`/
  `resetleaderboards`, and every data member (`boardA/boardB/form_*/_httpslot/
  response*`) as inert local data at fixed offsets — so the layout AND the
  leaderboard-display UI are undisturbed (no cascade, no assert churn).
- **gameclass**: deleted `doscorereport()` (dead; only called `reportScore`).
- **ofURLFileLoader** (vendored OF): neutered the Poco::Net transfer path (empty
  factory ctor, `handleRequest` returns a failed response), keeping every symbol
  so `ofImage`'s `ofLoadImage(url)` still links.
- **build**: dropped `ofxHttpUtils.cpp` + its `-I` and `libPocoNet` from
  gen_ninja.sh/build.ninja; `build_poco.sh` now builds Foundation only. The
  desktop binary links ZERO network code (no ofxHttpUtils, no Poco::Net) — the
  link succeeding without libPocoNet is the proof the severance is complete.
- **playdate**: removed the now-unused `shim/ofxHttpUtils.h` (nothing includes
  it); clean pd-sim rebuild confirms.

Gate: byte-identical, no re-baseline — frame-state MATCH-900 (13 inputs),
autoplay MATCH-1500 (stage0/1/2), waves 33/309. Playdate sim rebuilds clean
from the shared `src/game`.

**Known cosmetic remnant (left by design):** the online-leaderboard screen still
draws the faithful game string "FETCHING DATA FROM SCOREOID"
(`gameclass_drawgui_text.cpp`) — it's on the untested arcade/leaderboard UI the
user asked me not to touch, and no golden reaches it. `scoreclass`'s inert HTTP
data members could be removed later, but that cascades the gameclass/superhex
layout + offset asserts (the trace is DWARF-name-based, so it's a re-baseline,
not a behavior change) and would require reworking that display — deferred.

## Session 2026-07-19 (b) — dependency upgrade audit

Goal: **"upgrade all dependencies including OF to their latest version."**
Outcome: the one safely-upgradeable vendored dep was bumped; the rest are
either already latest or structurally pinned. Web-checked latest versions
(Jul 2026): openFrameworks 0.12.1, Poco 1.15.3, lodepng 20260119.

**Upgraded (committed, gate-green):**
- **lodepng 20111210 → 20260119** — standalone single-file PNG decoder, used
  only for the SDL window icon. Call site moved from the old CamelCase
  `LodePNG_decode24_file` to the current lowercase `lodepng_decode24_file`.

**Already latest (system-provided — not vendored, updated via the OS):**
- SDL2 (sdl2-compat 2.32), GLEW 2.3.1, OpenAL 1.25.2, libsndfile 1.2.2,
  PortAudio 19.7.0, cairo 1.18.4, freetype 2.14.3. The build links the host's
  copies via pkg-config, so these track the system and need no repo change.

**CANNOT be upgraded without discarding the project (structural pins):**
- **openFrameworks 0.7.4 → 0.12.1 is a full rewrite, not a bump.** This tree is
  a *faithful binary reconstruction* of the 2012 GOG build, which was compiled
  against OF 0.7.x. The reconstructed game classes **embed OF types at fixed
  byte offsets/strides**, asserted at compile time:
  `graphicsclass` has `ofTrueTypeFont fonts[5]` @0x2170 stride **0x168**,
  `ofTexture texts[30]` @0x12460 stride **0x50**, `ofRectangle rect` @0x147f0
  (**0x30**), `sizeof(graphicsclass)==0x14848`; `musicclass` has
  `ofSoundPlayer music[6]/effects[16]` stride **0x18**; `gameclass`/`scoreclass`
  embed `ofxXmlSettings` (**0x88**). OF 0.12's versions of every one of these is
  a different size (harfbuzz `ofTrueTypeFont`, programmable-pipeline
  `ofTexture`, a different sound backend), so **every `sizeof`/`offsetof` assert
  fails and every embedded sub-object + raw-offset access lands on garbage.**
  Upstream also removed the ground this port stands on: **OF 0.8** replaced the
  fixed-function pipeline (the game draws immediate-mode) with the programmable
  renderer; **OF 0.9** removed GLUT (the SDL `ofAppGlutWindow` backend is a
  0.7-era GLUT drop-in) **and removed Poco** and changed the renderer/event
  APIs; **ofxXmlSettings** was replaced by `ofXml` (pugixml). Porting to 0.12 =
  re-deriving the whole reconstruction against a new ABI, which also **voids the
  behavioural oracle** (the goldens were certified against OF-0.7.1 behaviour).
  That is a separate, non-faithful modern rewrite — explicitly out of scope for
  a dependency bump, and it would delete the project's reason to exist.
- **Poco 1.4.3 → 1.15.3** is pinned by OF: the compile uses OF's bundled 1.4.3
  headers, even 1.4.5 fails (`ofEvent<void>`→`AbstractEvent<void>` "forming
  reference to void"; see README), and 1.15 needs C++20 + a different API.
- **OF-bundled tess2 / kiss_fft / tinyxml** ride with OF 0.7.1; independently
  bumping them diverges from the pinned distribution and risks silent draw/audio
  behaviour changes the state oracle can't fully see (tessellation and FFT are
  render/audio-side). Left pinned. **FreeImage** is a mocked header pinned to
  what OF 0.7.1's `ofImage.cpp` expects — bumping it risks a compile break for
  zero runtime gain (image loading is stubbed).

Bottom line: every dependency that *can* move without breaking the faithful
reconstruction is at its latest; OF and Poco are load-bearing at the 0.7.x ABI
and cannot be upgraded in-place. A modern-OF port would be a new project.

## Session 2026-07-19 (c) — modern-OF upgrade STARTED (branch of-upgrade)

User decision: **stop being byte-faithful; upgrade OF to latest, release by
release.** Plan: (1) remove fixed byte offsets so classes use natural compiler
layout, (2) bump OF 0.7.4 -> 0.8 -> 0.9 -> ... -> 0.12.1 one release at a time.

- Tag **`faithful-of0.7.1`** snapshots the byte-faithful main before this work.
- All upgrade work is on branch **`of-upgrade`**.
- The behavioural oracle is **layout-independent** (trace reads members by DWARF
  name via trace_layout.js), so it stays a regression guard while offsets move.
  Sanity loop: `tests/harness.sh verify start_and_die` (~7s); full `ninja test`
  (~36s) before each commit. (Harness speed: parallelism already saturated at
  JOBS=4 on 8 cores; per-frame cost is the Frida snapshot, not draw() — skipping
  draw() gave nothing.)

**Fixed-offset removal — done (each gated, committed):**
- `helpclass` — dropped trailing `_pad_3c` (layout probe; proved superhex
  sub-object offsets can shift with the gate green).
- `scoreclass` — dropped 4 alignment pads + the dead `_httpslot` blob (networking
  reserved space, referenced only in comments).
- `musicclass` — `_pad1` was NOT dead: it is the tail of the per-jiffy beat
  buffer. Folded it into `musicbuf` at its true size `int[30000]`
  (byte-identical, no overflow). Lesson: audio-path pads are gate-BLIND (music
  is muted), so verify buffer bounds by hand before touching them.
- `deviceclass` — no pads; only stale offset comments removed.

**REASSESSMENT — the "drawgui blocker" does NOT exist (stale docs).** The
`_impl(char*self,...)` free-functions (`gameclass_drawgui_{text,shapes}.cpp`,
`graphicsclass` compose3dframe[_ending]/setpal/draw3dscene_ending) were
converted to named members by a later session (the WARNING above is obsolete):
their bodies open with `gameclass *gc=(gameclass*)self;` etc. and use
`gc->field_5418`, `gfx->start_r[i]` — no raw `self+0xNNN` accesses remain (a
grep for genuine base+offset code accesses finds NONE; the `0xNNN` hits are all
in comments). The only raw offsets left in `src/game` are `superhex._tail+off`,
which are self-relative to a POD blob AFTER all the OF sub-objects — OF-size
independent.

**Consequence: the game code is already OF-layout-agnostic.** Because every OF
sub-object (`fonts[5]`, `texts[30]`, `ofxXmlSettings`, `ofSoundPlayer[]`) is
reached by NAMED member, changing its size just makes the compiler recompute the
offsets; nothing breaks. The `char _padN[]` blobs are therefore **cosmetic
leftover reserved space, NOT an OF blocker** — removing them is optional
readability cleanup (dead ones: gfx `_pad9`/`_pad10`/`_pad1`; live ones like
`_pad0a`(243 reads)/`_pad3`/`_pad0a_138` hold unmodelled front-region state and
need modelling, but they're all OF-independent). Verified no fixed-offset
landmines: no placement-new at offsets, no memcpy/sizeof assumptions, no
reinterpret_cast, no raw `(T*)(base+off)` in game code.

**So the OF bump is an API-migration problem, not a layout problem.** The game's
OF API surface is small and mostly version-stable: `ofRandom`(100), `ofToString`
/`ofToInt`/`ofSplitString`, `ofSetColor`/`ofRect`/`ofTranslate`/`ofScale`/
`ofPush|PopMatrix`/`ofBackground`, `ofSoundPlayer`/`ofSoundSetVolume`,
`ofSetVerticalSync`/`ofToggleFullscreen`/`ofGet{Width,Height}`/`ofSetFrameRate`,
`ofTrueTypeFont`/`ofTexture`/`ofRectangle`/`ofPoint`/`ofVec3f`, `ofBaseApp`.
The migration effort is concentrated in the framework edges, per release:
1. **Windowing** — the custom SDL `ofAppGlutWindow` implements OF 0.7's window
   interface; OF 0.9 removed GLUT and moved to GLFW. Rework it (or a fresh SDL
   window) against the new `ofAppBaseWindow` interface.
2. **Renderer** — OF 0.8 fixed→programmable pipeline; the game draws via
   `ofRect`/matrix stack + the custom `ofxShapeBatchRenderer` (raw GL). Adapt the
   batch renderer to a GL3+ context.
3. **Poco drop** — OF 0.9 removed Poco from core (std thread/filesystem). Our
   build's remaining Poco Foundation use goes away — aligns with the networking
   removal. No more `build_poco.sh`.
4. **ofxXmlSettings** — still an addon in 0.12, or migrate the scores/settings IO
   to `ofXml` (pugixml).
5. **Build** — re-derive the compiled OF subset from the target release's source
   tree in `gen_ninja.sh`.
Do it release-by-release (0.7.4→0.8.4→0.9.8→0.10→0.11→0.12.1), gating behaviour
(the DWARF-name oracle still works) at each hop.

**Also latest / already done:** lodepng 20111210 -> 20260119; host libs (SDL2/
GLEW/OpenAL/sndfile/portaudio/cairo/freetype) are system-provided at current
versions; Poco stays 1.4.3 only until OF 0.9 (which drops Poco entirely).

## Session 2026-07-19 (d) — OF 0.7.4->0.8.4 first-hop delta (source in hand)

Sparse-cloned OF 0.8.4 `libs/openFrameworks` and diffed it against our vendored
0.7.4 subset. Findings (this is the concrete migration spec for hop 1):

- **GLUT still exists in 0.8.4** (removed only in 0.9), so our custom SDL
  `ofAppGlutWindow` can keep conforming to the same class — the windowing rework
  is deferred to the 0.9 hop.
- **The game's graphics APIs are all still present** in 0.8.4 `ofGraphics.h`
  (`ofRect`/`ofSetColor`/`ofTranslate`/`ofScale`/`ofPushMatrix`/`ofBackground`),
  so game-code rendering calls compile unchanged. Fixed-function renderer is
  still the default (ofGLProgrammableRenderer is opt-in until later releases).
- **Scope of the swap: ~67 of ~75 sampled core files changed** — effectively
  replace the whole `vendor/of_core/libs/openFrameworks` with 0.8.4.
- **Files removed/renamed in 0.8.4 (fix the build list):** `types/ofPoint.cpp`
  (ofPoint is header-only/typedef now — drop the TU), `sound/ofPASoundStream.*`
  (portaudio backend renamed), `sound/ofBaseSoundStream.cpp` +
  `sound/ofBaseSoundPlayer.cpp` (moved/inlined).
- **New files available:** `ofAppGLFWWindow`, `ofAppEGLWindow`, `ofAppNoWindow`,
  `ofGLProgrammableRenderer`, `ofGLUtils`, `ofIcon.h`.
- **`ofBaseApp`** gained `ofEventArgs`/`ofKeyEventArgs`/`ofMouseEventArgs`
  overloads but KEPT the old `setup()/keyPressed(int)/...` signatures superhex
  overrides — compatible.
- **`ofAppBaseWindow`** moved the frame-timing virtuals
  (`getFrameNum/getFrameRate/getLastFrameTime/setFrameRate`) out and added
  context accessors (`getX11Display/getGLXContext/...`, all with defaults) +
  `setVerticalSync`/`windowShouldClose`. Our SDL window must drop the moved
  overrides and (optionally) add `setVerticalSync`.

**Execution plan for hop 1 (break-fix-restore, one focused session):** swap the
core tree to 0.8.4, refit `gen_ninja.sh`'s TU list (drop ofPoint.cpp, fix the
sound TUs, add ofGLUtils if needed), adapt `ofAppGlutWindow.cpp` (SDL) to the
0.8.4 `ofAppBaseWindow` interface + frame-timing move, then iterate compile
errors to green and gate. Poco stays until the 0.9 hop. This is a whole-core
swap: the build is red mid-hop (no partial gate) until it links again.

## Session 2026-07-19 (e) — HOP 1 DONE: OF 0.7.4 -> 0.8.4 (gate green) ✅

The full OF core is swapped to 0.8.4; the port compiles, links, runs, and is
behaviour-identical (13 inputs MATCH-900 + waves 33/309, ZERO golden changes).
Commit `21a9583`. **This validates the whole approach: named-member layout is OF-
version-agnostic, and the DWARF-name oracle gates behaviour across the ABI change
for free.** Branch is GREEN at 0.8.4.

**The proven per-hop recipe (reuse for 0.9/0.10/0.11/0.12):**
1. Sparse-clone the target release's `libs/openFrameworks`; `cp -r` it over
   `vendor/of_core/libs/openFrameworks`; `git checkout` our 2 custom files
   (SDL `ofAppGlutWindow.{h,cpp}`, neutered `ofURLFileLoader.cpp`).
2. Remove stale files (in ours, not in target) — they pollute the tree.
3. `./gen_ninja.sh` (the find auto-adds new TUs; add `! -name` excludes for
   backend TUs we don't want — GLFW/EGL/RtAudio/Fmod/ofXml/…).
4. Iterate: compile errors -> link errors -> runtime -> gate. Fixes are
   mechanical (modern-GCC strictness casts, new pure virtuals as inline no-ops,
   new FreeImage/lib stubs, missing -l libs, repoint default window to SDL).

**Remaining hops to 0.12.1 (4 left):**
- **0.8.4 -> 0.9.8 (NEXT, the big one):** OF 0.9 REMOVES GLUT (our SDL window
  must conform to the new `ofAppBaseWindow`/GLFW-era interface — bigger window
  rework than 0.8), REMOVES Poco (ofThread/ofFileUtils/ofUtils go std-based →
  drop `build_poco.sh` + libPocoFoundation entirely), and pushes the
  programmable renderer. Expect the renderer + `ofxShapeBatchRenderer` (raw GL)
  to need real work here.
- 0.9.8 -> 0.10.1 -> 0.11.2 -> 0.12.1: progressively C++11/14/17, ofXml/pugixml,
  more API renames. Smaller than the 0.9 cliff.

Gate each hop with the existing harness (it re-reads DWARF layout per build).

## Session 2026-07-19 (f) — HOP 2 (0.8.4 -> 0.9.6) assessed

Sparse-cloned OF 0.9.x (tag 0.9.8 resolves to ofConstants 0.9.6). Two findings
that reshape the hop:
- **GOOD: Poco is NOT fully removed in 0.9.6** — ofThread.h still uses Poco (36
  refs); ofFileUtils no longer (0). So keep libPocoFoundation for this hop (the
  full Poco drop lands later, ~0.10/0.11). ofAppGlutWindow.{h,cpp} also still
  ship in 0.9.6 (GLUT removed later), so the class name survives.
- **HARD: the window architecture changed.** 0.9's `ofAppBaseWindow` is built
  around `ofMainLoop` and adds pure virtuals our SDL window must implement:
  `events()` -> `ofCoreEvents&`, `renderer()` -> `shared_ptr<ofBaseRenderer>&`,
  `setup(ofWindowSettings&)` (+ GL/GLES variants), `update()`, `draw()`. Our SDL
  `ofAppGlutWindow` (0.7/0.8 `setupOpenGL`+`runAppViaInfiniteLoop` model) needs a
  real rework: own an `ofCoreEvents` + a renderer, and be driven by `ofMainLoop`
  instead of its own loop. Cleanest path: start from 0.9.6's stock
  `ofAppGlutWindow` (which implements the new interface) and swap its GLUT
  internals for SDL (as flibit originally did for 0.7) — a focused window-rework
  session, not a mechanical hop.

Branch remains GREEN at 0.8.4 (hop 1). Hop 2's window rework is the next focused
piece; everything else in the recipe (compile/link stubs, gate) is unchanged.

## Session 2026-07-19 (g) — STRATEGY PIVOT: jump straight to 0.12.1 (skip 0.9-0.11)

Attempted hop 2 (0.8.4 -> 0.9.6) and hit a hard wall, then investigated the
whole ladder. The incremental plan is the WRONG path; go direct to the target.

**Why incremental fails (evidence):**
- OF **0.9/0.10/0.11 all depend on boost::filesystem** for ofFileUtils. OF bundles
  boost **1.58 headers** but ships prebuilt boost libs ONLY for osx/ios/android/
  emscripten — **no linux64 lib**. The host has boost **1.91** (lib only, no
  headers) — an ABI mismatch (1.58 headers vs 1.91 lib won't link). So each of
  0.9/0.10/0.11 needs boost 1.58 sourced+built (or ofFileUtils patched to
  std::filesystem). Pure throwaway pain — those versions aren't the goal.
- 0.9.6 also brings: stock GLUT window on the new `ofAppBaseWindow` interface
  (fine, GLUT is installed), a Poco::Net+SSL `ofURLFileLoader` (must re-neuter),
  and the RtAudio sound backend (ofPASoundStream gone).

**Why 0.12.1 direct is better:**
- **0.12.1 dropped boost entirely** — `ofFileUtils` uses `of::filesystem`
  (std::filesystem, needs C++17). NO boost wall.
- The window rework is **unavoidable at 0.12 regardless of path** (0.12 removed
  GLUT; only GLFW/EGL/NoWindow remain, and GLFW is NOT installed here). So the
  one genuinely-hard piece — reworking our **SDL** `ofAppGlutWindow` to the new
  `ofAppBaseWindow` interface (`events()` -> ofCoreEvents&, `renderer()` ->
  shared_ptr<ofBaseRenderer>&, `setup(ofGLWindowSettings&)`, driven by
  ofMainLoop) — is done ONCE against the final API instead of re-touched each hop.

**Revised plan for reaching 0.12.1 (one big migration, next session):**
1. Swap core to 0.12.1 (recipe as before); bump the build to `-std=gnu++17`.
2. **Rework the SDL window** to 0.12's ofAppBaseWindow (own an ofCoreEvents + a
   renderer; be driven by ofMainLoop). Reference 0.12's stock ofAppGLFWWindow for
   the interface, keep SDL_CreateWindow/GL-context/event-poll internals. This is
   the crux.
3. Drop Poco entirely (0.12 is Poco-free — retire build_poco.sh + libPocoFoundation
   + the PriorityStrategy<void> patch).
4. Adapt: ofxXmlSettings (0.12 has ofXml/pugixml; keep the addon if it still
   builds, else migrate the 3 XML call-sites), the ofxShapeBatchRenderer raw-GL
   to a 3.2+ core context, and the usual link stubs (FreeImage, fontconfig).
5. Gate with the harness (DWARF-name oracle) once it links + runs.

**State:** branch is GREEN at 0.8.4 (hop 1, commit 21a9583). The 0.9.6 swap was
reverted (boost dead-end). lodepng latest; host libs current; playdate compiles.

## Session 2026-07-19 (h) — GOAL REACHED: openFrameworks 0.12.1 (LATEST) ✅

Commit `9f4870e`. The port compiles, links, and RUNS against OF **0.12.1** — the
latest release. Went direct 0.8.4 -> 0.12.1 (the 0.9-0.11 boost::filesystem wall
made incremental pointless; 0.12 uses std::filesystem). **No upstream patches** —
all fixes are build-config or our own src/ (per user).

What made it work: C++17; Poco fully dropped (0.12 is Poco-free); vendored the
header-only deps OF fetches externally (GLM, utf8cpp, nlohmann/json, pugixml);
system deps glfw 3.4 (GLUT gone at 0.12) + uriparser + system GLEW 2.3.1 (GL4.3
debug syms) + curl + gstreamer + X11; main.cpp on the 0.12 window API; unused
framework backends excluded via gen_ninja (ofXml/ofMediaFoundation/ofSoundStream/
RtAudio). All dependencies are now at their latest: OF 0.12.1, lodepng 20260119,
host libs current.

**Deferred (not blocking the upgrade):**
- The behavioural harness (tests/) hooks 0.8-era `ofAppGlutWindow` symbols +
  the old idle_cb loop; 0.12 uses GLFW + ofMainLoop. Update trace_common.js to
  hook the 0.12 update/loop path (and force GLFW's X11 backend:
  WAYLAND_DISPLAY unset) before it can gate 0.12 behaviour. Until then, 0.12 is
  verified by hand-run, not the golden oracle.
- Runtime GLFW picks Wayland if WAYLAND_DISPLAY is set (fails headless); the
  desktop run and harness must unset it to force X11.
- SDL window backend retired in favour of stock GLFW (the shipped game linked
  SDL2; if SDL fidelity matters, rebuild an SDL ofAppBaseWindow for 0.12 later).

## Deferred feature ideas (Playdate)

- **Crank steering: true 1:1 option.** Today `main_pd.cpp` drains a fixed
  `CRANK_DEG_PER_TICK = 7` per tap, which is exact 1:1 only while the game's own
  per-tick turn is 7° (the standard stages). On the fastest stages the game bumps
  `rotate_speed` to 9, so the fixed-7 threshold over-gears the player 9/7≈1.28×
  (a built-in speed *assist*); the ending drops it to 4 but that's a camera pan,
  not steered. Making the drain threshold the live `app->_gc.rotate_speed`
  (guarded > 0, else 7) gives exact crank-angle = player-angle on every stage, at
  the cost of removing that hard-stage assist (you must crank ~28% faster to keep
  up when walls are quickest). Genuine feel trade-off, not a pure win — wire it as
  a system-menu toggle ("1:1 Crank") so it can be A/B'd on hardware, since the
  host harness can prove the seek math but not feel. (Discussed 2026-07.)
