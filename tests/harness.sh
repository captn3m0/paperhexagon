#!/usr/bin/env bash
# harness.sh — headless / stateless golden-trace harness for the clean port.
#
# Runs dist/superhexagon under a PRIVATE headless weston compositor (no visible
# window on your desktop), with determinized RNG/time/input and a fresh XDG
# fixture (stateless), and captures/compares per-frame state traces.
#
#   ./harness.sh capture [input...]   # (re)write golden/<input>.jsonl.zst
#   ./harness.sh verify  [input...]   # run each input, diff vs golden (nonzero on divergence)
#   ./harness.sh selfcheck [input]    # run one input twice, diff the two (determinism check)
#
# Default input set = every tests/inputs/*.json EXCEPT autoplay_* (bot-driven
# level runs, named explicitly). Inputs run in PARALLEL (JOBS at a time) under
# one shared compositor; per-frame state is frame-derived, so contention can't
# change a trace. Env: FRAMES (default 900), SEED (default 0xC0FFEE),
# FAKE_TIMER (default 0), AUTOPILOT (1 = bot steers a scripted input),
# AUTO_FRAMES (frames for autoplay_* inputs, default 1500 -- past the first
# side-morph, where the walls-vanish bug used to strike), FAST (default 1 =
# uncap the 60fps frame governor; state is frame-derived so only wall time
# changes -- proven by MATCH against 60fps-captured goldens), JOBS (default 4).
# The bot itself lives in trace_common.js. Needs: weston, Xwayland, frida, zstd.
#
# Diagnostic-only env (all force the capture into tests/scratch/ -- the extra
# trace fields would pollute a committed golden):
#   SHOTS="f1,f2,..."   dump rendered PPM frames (glReadPixels) into shots/
#   DUMP_WAVES=1        log every generatewave() call's exact spawns/rng/seed
#   DEBUG_GEOM=1        per-vertex geometry DIAG hooks + geom window capture (slow)
#   FORCE_WAVE=<param> [FORCE_WAVE_COUNT=n] [FORCE_WAVE_FRAME=f]
#                       directly invoke generatewave(param) via NativeFunction,
#                       for wave IDs normal play never naturally reaches
#   FORCE_MORPH=<f>     force the hexagon->pentagon side-change at frame f
#   FORCE_BEST=<ticks>  seed besttimes[0] once play starts (exercises the
#                       "BEST: m:ss" HUD branch and the record-beaten flash)
#   LOG_SPAWNS=1        log every spawnwall(side,dist,width,kind)
#   LOG_HUD=1           log drawguipoly/drawline args + batch-renderer
#                       add/drop counts + a gametext[] content probe
#   FAKE_TIMER=<ticks>  jump the run timer once (rank/win thresholds); also
#                       routed to scratch since the jump changes the trace
set -euo pipefail
cd "$(dirname "$0")"
TESTS=$PWD
DIST=$TESTS/../dist
FRAMES=${FRAMES:-900}
SEED=${SEED:-12648430}
FAKE_TIMER=${FAKE_TIMER:-0}
AUTOPILOT=${AUTOPILOT:-0}       # 1 = bot steers the run to keep the player alive
FAST=${FAST:-1}                 # 1 = uncap the 60fps governor (state is frame-derived)
JOBS=${JOBS:-4}                 # parallel game instances
: "${XDG_RUNTIME_DIR:=/run/user/$(id -u)}"
export XDG_RUNTIME_DIR

command -v weston >/dev/null || { echo "need weston"; exit 3; }
command -v frida  >/dev/null || { echo "need frida";  exit 3; }
command -v zstd   >/dev/null || { echo "need zstd";   exit 3; }
[ -x "$DIST/superhexagon" ] || { echo "build first: ninja (no dist/superhexagon)"; exit 3; }

RUN=$(mktemp -d)
SOCK="wl-harness-$$"
WPID=""
cleanup() { [ -n "$WPID" ] && kill "$WPID" 2>/dev/null || true;
            [ "${KEEPRUN:-0}" = 1 ] && { echo "[harness] KEEPRUN: $RUN"; return; }
            rm -rf "$RUN"; }
trap cleanup EXIT

start_weston() {
    weston --backend=headless --xwayland --socket="$SOCK" \
           --width=768 --height=480 >"$RUN/weston.log" 2>&1 &
    WPID=$!
    for _ in $(seq 1 60); do
        DISP=$(grep -oE 'listening on display :[0-9]+' "$RUN/weston.log" 2>/dev/null \
               | grep -oE ':[0-9]+$' | head -1 || true)
        [ -n "${DISP:-}" ] && [ -S "$XDG_RUNTIME_DIR/$SOCK" ] && return 0
        kill -0 "$WPID" 2>/dev/null || { echo "weston died:"; cat "$RUN/weston.log"; exit 4; }
        sleep 0.2
    done
    echo "weston: no XWayland display after 12s"; cat "$RUN/weston.log"; exit 4
}

# Per-build DWARF layout: resolve trace fields by MEMBER NAME so the golden
# survives layout/ABI changes. Cached on (binary, gen_layout.py) hash — a gdb
# dump costs ~2s and the binary rarely changes between harness invocations.
gen_layout() {
    local stamp="$TESTS/.trace_layout.stamp" cur
    cur=$(sha256sum "$DIST/superhexagon" "$TESTS/gen_layout.py" | sha256sum | cut -d' ' -f1)
    [ -f "$TESTS/trace_layout.js" ] && [ "$(cat "$stamp" 2>/dev/null)" = "$cur" ] && return 0
    uv run --no-project python3 "$TESTS/gen_layout.py" "$DIST/superhexagon" \
        || { echo "gen_layout.py failed (need gdb + DWARF in dist/superhexagon)"; exit 3; }
    echo "$cur" >"$stamp"
}

# golden_path <name>: committed goldens are zstd-compressed; fall back to a
# legacy uncompressed .jsonl if no .zst exists yet.
golden_path() {
    if [ -f "$TESTS/golden/$1.jsonl.zst" ] || [ ! -f "$TESTS/golden/$1.jsonl" ]
    then echo "$TESTS/golden/$1.jsonl.zst"
    else echo "$TESTS/golden/$1.jsonl"; fi
}

# run_one <input-name> <job-dir> <out.jsonl>
# One full determinized game run: private job dir (xdg fixture copy, config,
# loader, logs), shared compositor. Inputs named autoplay_* drive the bot
# (trace_common.js autopilot) instead of a fixed script and run for AUTO_FRAMES
# (a level is ~1 minute), so the harness can reach and hold mid-run states no
# scripted death sequence gets to. Everything else honours FRAMES + AUTOPILOT.
run_one() {
    local name=$1 job=$2 out=$3
    [ -f "$TESTS/inputs/$name.json" ] || { echo "no input: $name"; return 3; }
    mkdir -p "$job"; cp -r "$TESTS/fixture/xdg" "$job/xdg"             # stateless
    local ap frames
    case "$name" in
        autoplay*) ap=true; frames=${AUTO_FRAMES:-1500} ;;
        *)         ap=$([ "$AUTOPILOT" = 1 ] && echo true || echo false); frames=$FRAMES ;;
    esac
    local shots=""; [ -n "${SHOTS:-}" ] && shots=",\"shots\":[$SHOTS]"
    local dw=""; [ "${DUMP_WAVES:-0}" = 1 ] && dw=',"dump_waves":true'
    local dg=""; [ "${DEBUG_GEOM:-0}" = 1 ] && dg=',"debug_geom":true'
    local fw=""; [ -n "${FORCE_WAVE:-}" ] && fw=",\"force_wave\":{\"param\":$FORCE_WAVE,\"count\":${FORCE_WAVE_COUNT:-50},\"at_frame\":${FORCE_WAVE_FRAME:-30}}"
    local fm=""; [ -n "${FORCE_MORPH:-}" ] && fm=",\"force_morph\":$FORCE_MORPH"
    local fp=""; [ -n "${FORCE_PAL:-}" ] && fp=",\"force_pal\":{\"val\":$FORCE_PAL,\"at_frame\":${FORCE_PAL_FRAME:-100}}"
    local lsp=""; [ "${LOG_SPAWNS:-0}" = 1 ] && lsp=',"log_spawns":true'
    [ "${LOG_HUD:-0}" = 1 ] && lsp="$lsp"',"log_hud":true'
    [ -n "${FORCE_BEST:-}" ] && lsp="$lsp,\"force_best\":$FORCE_BEST"
    cat > "$job/config.json" <<EOF
{"out":"$out","frames":$frames,"rng_seed":$SEED,"fake_timer":$FAKE_TIMER,"fast":$([ "$FAST" = 1 ] && echo true || echo false),"autopilot":$ap$shots$dw$dg$fw$fm$fp$lsp,"input":$(cat "$TESTS/inputs/$name.json")}
EOF
    cat > "$job/loader.js" <<EOF
globalThis.TRACE_DEF = { side: 'port', root: '$job' };
(0, eval)(File.readAllText('$TESTS/trace_layout.js'));
(0, eval)(File.readAllText('$TESTS/trace_common.js'));
EOF
    rm -f "$out"
    ( cd "$DIST" && timeout $((frames / 2 + 60)) \
        env DISPLAY="$DISP" WAYLAND_DISPLAY="$SOCK" XDG_RUNTIME_DIR="$XDG_RUNTIME_DIR" \
            XDG_DATA_HOME="$job/xdg" \
            frida -q --runtime=v8 -t $((frames / 2 + 50)) -f ./superhexagon -l "$job/loader.js" \
            >"$job/frida.log" 2>&1 ) || true
    if [ -n "${SHOTS:-}" ]; then
        mkdir -p "$TESTS/shots"
        for s in "$job"/shot_*.ppm; do [ -e "$s" ] && cp "$s" "$TESTS/shots/${name}_$(basename "$s")"; done
    fi
    grep -q '"t":"end"' "$out" 2>/dev/null \
        || { echo "    capture FAILED ($name) — no end marker"; tail -3 "$job/frida.log"; return 5; }
}

# job_<mode> <name>: the full per-input pipeline. Runs in the background —
# everything printed goes to $RUN/<name>/log, echoed in input order afterward;
# exit status lands in $RUN/<name>/rc.
job_capture() {
    local n=$1 job=$RUN/$n
    run_one "$n" "$job" "$job/cap.jsonl" || return
    zstd -q -f "$job/cap.jsonl" -o "$GOLDDIR/$n.jsonl.zst"
    if [ "$GOLDDIR" = "$TESTS/golden" ]; then
        rm -f "$TESTS/golden/$n.jsonl"   # supersede any legacy uncompressed golden
    fi
    echo "    -> ${GOLDDIR#"$TESTS"/}/$n.jsonl.zst ($(grep -c '"t":"frame"' "$job/cap.jsonl") frames)"
}
job_verify() {
    local n=$1 job=$RUN/$n g
    g=$(golden_path "$n")
    [ -f "$g" ] || { echo "[verify] $n: no golden (run capture)"; return 1; }
    run_one "$n" "$job" "$job/cur.jsonl" || return
    uv run --no-project python3 "$TESTS/verify.py" "$g" "$job/cur.jsonl" \
        --noise "$TESTS/noise.txt" --label "[verify] $n: "
}
job_selfcheck() {
    local n=$1 job=$RUN/$n
    run_one "$n" "$job/a" "$job/a.jsonl" && run_one "$n" "$job/b" "$job/b.jsonl" || return
    uv run --no-project python3 "$TESTS/verify.py" "$job/a.jsonl" "$job/b.jsonl" \
        --noise "$TESTS/noise.txt" --label "[selfcheck] $n: "
}

# Default input set excludes autoplay_* (long bot runs); name them explicitly to
# capture/verify, e.g. `harness.sh verify autoplay_stage0`.
inputs() {
    if [ $# -gt 0 ]; then printf '%s\n' "$@";
    else for f in "$TESTS"/inputs/*.json; do
             case "$(basename "$f" .json)" in autoplay*) ;; *) basename "$f" .json ;; esac
         done; fi
}

mode=${1:-verify}; shift || true
case "$mode" in capture|verify|selfcheck) ;; *)
    echo "usage: harness.sh {capture|verify|selfcheck} [input...]"; exit 2 ;;
esac

# Diagnostics change the trace shape — never let them overwrite a committed golden.
GOLDDIR=$TESTS/golden
if [ -n "${SHOTS:-}${FORCE_WAVE:-}${FORCE_MORPH:-}${FORCE_PAL:-}" ] || [ "${DUMP_WAVES:-0}" = 1 ] || [ "${DEBUG_GEOM:-0}" = 1 ] || [ "${LOG_SPAWNS:-0}" = 1 ] || [ "${LOG_HUD:-0}" = 1 ] || [ -n "${FORCE_BEST:-}" ] || [ "${FAKE_TIMER:-0}" != 0 ]; then
    GOLDDIR=$TESTS/scratch
    [ "$mode" = capture ] && echo "[harness] diagnostics active — capture goes to tests/scratch/, goldens untouched"
fi
mkdir -p "$GOLDDIR"

gen_layout
start_weston
echo "[harness] headless weston up: DISPLAY=$DISP WAYLAND_DISPLAY=$SOCK  (${FRAMES} frames, seed $SEED, jobs $JOBS)"

# Fan out: JOBS inputs at a time, logs replayed in input order once all finish.
# (wait on the job pids explicitly — a bare `wait` would also wait for weston,
# which never exits.)
names=(); pids=()
while IFS= read -r n; do names+=("$n"); done < <(inputs "$@")
running=0
for n in "${names[@]}"; do
    if [ "$running" -ge "$JOBS" ]; then wait -n || true; running=$((running - 1)); fi
    mkdir -p "$RUN/$n"
    { "job_$mode" "$n" >"$RUN/$n/log" 2>&1; echo $? >"$RUN/$n/rc"; } &
    pids+=($!)
    running=$((running + 1))
done
for p in "${pids[@]}"; do wait "$p" 2>/dev/null || true; done

rc=0
for n in "${names[@]}"; do
    [ "$mode" = capture ] && echo "[capture] $n"
    cat "$RUN/$n/log"
    [ "$(cat "$RUN/$n/rc" 2>/dev/null || echo 1)" = 0 ] || rc=1
done
exit $rc
