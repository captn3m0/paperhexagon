#!/usr/bin/env bash
# harness.sh — headless / stateless golden-trace harness for the clean port.
#
# Runs dist/superhexagon under a PRIVATE headless weston compositor (no visible
# window on your desktop), with determinized RNG/time/input and a fresh XDG
# fixture (stateless), and captures/compares per-frame state traces.
#
#   ./harness.sh capture [input...]   # (re)write golden/<input>.jsonl
#   ./harness.sh verify  [input...]   # run each input, diff vs golden (nonzero on divergence)
#   ./harness.sh selfcheck [input]    # run one input twice, diff the two (determinism check)
#
# Default input set = every tests/inputs/*.json. Env: FRAMES (default 900),
# SEED (default 0xC0FFEE), FAKE_TIMER (default 0). Needs: weston, Xwayland, frida.
set -euo pipefail
cd "$(dirname "$0")"
TESTS=$PWD
DIST=$TESTS/../dist
FRAMES=${FRAMES:-900}
SEED=${SEED:-12648430}
FAKE_TIMER=${FAKE_TIMER:-0}
: "${XDG_RUNTIME_DIR:=/run/user/$(id -u)}"
export XDG_RUNTIME_DIR

command -v weston >/dev/null || { echo "need weston"; exit 3; }
command -v frida  >/dev/null || { echo "need frida";  exit 3; }
[ -x "$DIST/superhexagon" ] || { echo "build first: ninja (no dist/superhexagon)"; exit 3; }

RUN=$(mktemp -d)
SOCK="wl-harness-$$"
WPID=""
cleanup() { [ -n "$WPID" ] && kill "$WPID" 2>/dev/null || true; rm -rf "$RUN"; }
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
# survives layout/ABI changes. Regenerated from THIS binary before every run.
gen_layout() {
    uv run --no-project python3 "$TESTS/gen_layout.py" "$DIST/superhexagon" \
        || { echo "gen_layout.py failed (need gdb + DWARF in dist/superhexagon)"; exit 3; }
}

# Frida loader: point the (copied) trace machinery at our run dir.
mk_loader() {
    cat > "$RUN/loader.js" <<EOF
globalThis.TRACE_DEF = { side: 'port', root: '$RUN' };
(0, eval)(File.readAllText('$TESTS/trace_layout.js'));
(0, eval)(File.readAllText('$TESTS/trace_common.js'));
EOF
}

# capture_one <input-name> <out.jsonl>
capture_one() {
    local name=$1 out=$2
    [ -f "$TESTS/inputs/$name.json" ] || { echo "no input: $name"; return 3; }
    rm -rf "$RUN/xdg"; cp -r "$TESTS/fixture/xdg" "$RUN/xdg"          # stateless
    cat > "$RUN/config.json" <<EOF
{"out":"$out","frames":$FRAMES,"rng_seed":$SEED,"fake_timer":$FAKE_TIMER,"input":$(cat "$TESTS/inputs/$name.json")}
EOF
    rm -f "$out"
    ( cd "$DIST" && timeout $((FRAMES / 2 + 60)) \
        env DISPLAY="$DISP" WAYLAND_DISPLAY="$SOCK" XDG_RUNTIME_DIR="$XDG_RUNTIME_DIR" \
            XDG_DATA_HOME="$RUN/xdg" \
            frida -q -t $((FRAMES / 2 + 50)) -f ./superhexagon -l "$RUN/loader.js" \
            >"$RUN/frida.log" 2>&1 ) || true
    grep -q '"t":"end"' "$out" 2>/dev/null \
        || { echo "    capture FAILED ($name) — no end marker"; tail -3 "$RUN/frida.log"; return 5; }
}

inputs() {
    if [ $# -gt 0 ]; then printf '%s\n' "$@";
    else for f in "$TESTS"/inputs/*.json; do basename "$f" .json; done; fi
}

mode=${1:-verify}; shift || true
gen_layout
mk_loader
start_weston
echo "[harness] headless weston up: DISPLAY=$DISP WAYLAND_DISPLAY=$SOCK  (${FRAMES} frames, seed $SEED)"
rc=0

case "$mode" in
  capture)
    mkdir -p "$TESTS/golden"
    for n in $(inputs "$@"); do
        echo "[capture] $n"
        capture_one "$n" "$TESTS/golden/$n.jsonl" && \
            echo "    -> golden/$n.jsonl ($(grep -c '"t":"frame"' "$TESTS/golden/$n.jsonl") frames)" || rc=1
    done ;;
  verify)
    for n in $(inputs "$@"); do
        [ -f "$TESTS/golden/$n.jsonl" ] || { echo "[verify] $n: no golden (run capture)"; rc=1; continue; }
        capture_one "$n" "$RUN/cur.jsonl" || { rc=1; continue; }
        uv run --no-project python3 "$TESTS/verify.py" "$TESTS/golden/$n.jsonl" \
            "$RUN/cur.jsonl" --noise "$TESTS/noise.txt" --label "[verify] $n: " || rc=1
    done ;;
  selfcheck)
    for n in $(inputs "$@"); do
        capture_one "$n" "$RUN/a.jsonl" && capture_one "$n" "$RUN/b.jsonl" || { rc=1; continue; }
        uv run --no-project python3 "$TESTS/verify.py" "$RUN/a.jsonl" \
            "$RUN/b.jsonl" --noise "$TESTS/noise.txt" --label "[selfcheck] $n: " || rc=1
    done ;;
  *) echo "usage: harness.sh {capture|verify|selfcheck} [input...]"; exit 2 ;;
esac

exit $rc
