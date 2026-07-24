#!/usr/bin/env bash
# waves.sh — wave-table regression for the clean port's gameclass::generatewave.
#
# generatewave dispatches to 33 gameclass::wave_<id>() members; most wave IDs are
# never reached by the frame-state goldens (they only occur at higher stages), so
# they are locked here instead. This force-invokes every wave id N times with a
# PINNED RNG stream (force_wave.reseed in trace_common.js) so the resolved seed —
# and therefore the exact spawn table each wave emits — is reproducible across
# process launches. The committed golden is the reference from then on.
#
#   ./waves.sh capture   # (re)write golden/waves.jsonl.zst
#   ./waves.sh verify    # re-run, diff vs golden (nonzero exit on any change)
#
# A failure means a wave_<id>() spawn list / delay / enemy_count changed. This is
# a much stronger gate for the wave code than the frame goldens (which exercise
# only the stage-0 base wave in real play). Needs: weston, Xwayland, frida, zstd.
set -euo pipefail
cd "$(dirname "$0")"
TESTS=$PWD
DIST=$TESTS/../dist
SEED=${SEED:-12648430}
COUNT=${WAVE_COUNT:-32}        # force-calls (pinned seeds) per wave id — enough to
                               # sweep every variant of the widest wave (200 has 11)
WAVES=0,100,101,102,103,104,105,106,107,108,109,112,120,123,125,200,201,300,301,302,400,401,402,403,406,407,500,501,502,600,601,1000,1001
GOLD=$TESTS/golden/waves.jsonl.zst
: "${XDG_RUNTIME_DIR:=/run/user/$(id -u)}"; export XDG_RUNTIME_DIR

command -v weston >/dev/null || { echo "need weston"; exit 3; }
command -v frida  >/dev/null || { echo "need frida";  exit 3; }
command -v zstd   >/dev/null || { echo "need zstd";   exit 3; }
[ -x "$DIST/paperhexagon" ] || { echo "build first: ninja"; exit 3; }

mode=${1:-verify}
case "$mode" in capture|verify) ;; *) echo "usage: waves.sh {capture|verify}"; exit 2 ;; esac

RUN=$(mktemp -d); SOCK="wl-waves-$$"; WPID=""
cleanup() { [ -n "$WPID" ] && kill "$WPID" 2>/dev/null || true; rm -rf "$RUN"; }
trap cleanup EXIT

# --- private headless compositor (same recipe as harness.sh) ---
weston --backend=headless --xwayland --socket="$SOCK" --width=768 --height=480 \
       >"$RUN/weston.log" 2>&1 & WPID=$!
DISP=""
for _ in $(seq 1 60); do
    DISP=$(grep -oE 'listening on display :[0-9]+' "$RUN/weston.log" 2>/dev/null | grep -oE ':[0-9]+$' | head -1 || true)
    [ -n "$DISP" ] && [ -S "$XDG_RUNTIME_DIR/$SOCK" ] && break
    kill -0 "$WPID" 2>/dev/null || { echo "weston died:"; cat "$RUN/weston.log"; exit 4; }
    sleep 0.2
done
[ -n "$DISP" ] || { echo "weston: no display"; cat "$RUN/weston.log"; exit 4; }

# per-build DWARF member layout (same cache harness.sh uses)
stamp="$TESTS/.trace_layout.stamp"
cur=$(sha256sum "$DIST/paperhexagon" "$TESTS/gen_layout.py" | sha256sum | cut -d' ' -f1)
if [ ! -f "$TESTS/trace_layout.js" ] || [ "$(cat "$stamp" 2>/dev/null)" != "$cur" ]; then
    uv run --no-project python3 "$TESTS/gen_layout.py" "$DIST/paperhexagon"; echo "$cur" >"$stamp"
fi

# --- one determinized run that force-calls every wave, reseeded ---
cp -r "$TESTS/fixture/xdg" "$RUN/xdg"
params=$(printf '%s' "$WAVES" | tr ',' ' ' | sed 's/ /,/g')
cat > "$RUN/config.json" <<EOF
{"out":"$RUN/waves.jsonl","frames":60,"rng_seed":$SEED,"fake_timer":0,"fast":true,"autopilot":false,
 "force_wave":{"params":[$params],"count":$COUNT,"at_frame":30,"reseed":true},"input":[]}
EOF
cat > "$RUN/loader.js" <<EOF
globalThis.TRACE_DEF = { side: 'port', root: '$RUN' };
(0, eval)(File.readAllText('$TESTS/trace_layout.js'));
(0, eval)(File.readAllText('$TESTS/trace_common.js'));
EOF
( cd "$DIST" && timeout 120 env DISPLAY="$DISP" WAYLAND_DISPLAY="$SOCK" \
        XDG_RUNTIME_DIR="$XDG_RUNTIME_DIR" XDG_DATA_HOME="$RUN/xdg" \
        frida -q --runtime=v8 -t 90 -f ./paperhexagon -l "$RUN/loader.js" \
        >"$RUN/frida.log" 2>&1 ) || true
grep -q '"t":"end"' "$RUN/waves.jsonl" 2>/dev/null \
    || { echo "capture FAILED — no end marker"; tail -5 "$RUN/frida.log"; exit 5; }

# keep only the force_wave records, in a stable order (param, seed, spawns)
grep '"t":"force_wave"' "$RUN/waves.jsonl" \
    | uv run --no-project python3 -c '
import sys, json
rows = [json.loads(l) for l in sys.stdin]
for r in rows: r.pop("i", None); r.pop("rng", None)   # launch-order/rng noise
rows.sort(key=lambda r: (r["param"], r.get("seed") if r.get("seed") is not None else -1, json.dumps(r["spawns"])))
seen=set(); uniq=[]
for r in rows:                                        # collapse duplicate (param,seed) samples
    k=(r["param"], r.get("seed"), json.dumps(r["spawns"]), json.dumps(r.get("delta")))
    if k in seen: continue
    seen.add(k); uniq.append(r)
for r in uniq: print(json.dumps(r, sort_keys=True))
' > "$RUN/waves.sorted.jsonl"

n=$(wc -l < "$RUN/waves.sorted.jsonl")
ids=$(grep -oE '"param": [0-9]+' "$RUN/waves.sorted.jsonl" | grep -oE '[0-9]+' | sort -un | wc -l)
[ "$ids" -eq 33 ] || { echo "expected 33 wave ids, got $ids"; exit 5; }

if [ "$mode" = capture ]; then
    zstd -q -f "$RUN/waves.sorted.jsonl" -o "$GOLD"
    echo "[waves] captured $n unique (wave,seed) rows over 33 ids -> ${GOLD#"$TESTS"/}"
else
    [ -f "$GOLD" ] || { echo "[waves] no golden (run: waves.sh capture)"; exit 1; }
    zstd -dqc "$GOLD" > "$RUN/golden.jsonl"
    if diff -u "$RUN/golden.jsonl" "$RUN/waves.sorted.jsonl" > "$RUN/diff.txt"; then
        echo "[waves] MATCH — 33 wave ids, $n unique (wave,seed) rows identical to golden"
    else
        echo "[waves] DIVERGENCE from golden:"; head -40 "$RUN/diff.txt"; exit 1
    fi
fi
