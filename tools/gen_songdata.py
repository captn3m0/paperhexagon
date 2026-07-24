#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.9"
# dependencies = ["numpy"]
# ///
"""gen_songdata.py — regenerate src/game/songdata.h beat/zoom data from audio.

Each songdataN[] array is a per-frame (1/60 s) camera "beat breathing" envelope,
one integer 0..100 per game jiffy. superhex_gamelogic reads musicbuf[jiffy] each
frame and the camera zoom target = |value * 0.5| (|value/3| on stage 2), so a
high value on a beat = a big zoom-out pulse that then decays. See
musicclass::loadsongdata + superhex_gamelogic.cpp (~L512).

The shipped arrays are, to ~0.8 correlation, a per-frame RMS loudness envelope of
each track, lightly smoothed and mapped LINEARLY to 0..100 with a FIXED scale
(value = 177*rms + 13, on peak-normalized audio). The scale is deliberately fixed
(not per-song max-normalized): the quieter early-level track pulses gently while
the louder later-level tracks saturate at 100 — the game's harder-levels-hit-
harder design. Verified against the shipped data (byte-identical to the GOG
originals in ../superhexagon/game/data/music/):

    uv run tools/gen_songdata.py --verify dist/data/music/music1.dat 1

Every array is a plain 0..100 envelope — including songdata2. loadsongdata then
scales track 2's values by 0.6, and superhex_gamelogic divides stage-2 zoom by 3
(vs *0.5 elsewhere), so stage 2 pulses subtler; during pulse cooldowns stage 2
uses a fixed 60/20 pulse instead. (Constants 0.6/0.5/3.0/60 all verified against
orig.x86_64 @0x461635/0x45c61a/0x45d1bc/0x45caf6.) Nothing special to do here —
generate songdata2 like any other track; the game applies the stage-2 scaling.

Deps: ffmpeg on PATH + numpy (auto-installed by `uv run`; no librosa — its numba
pin won't build on py3.13). Run every example below with `uv run`.

Usage:
    # one track's CSV to stdout (paste into songdata.h):
    uv run tools/gen_songdata.py track.wav
    # check how well it reproduces a shipped track:
    uv run tools/gen_songdata.py --verify dist/data/music/music1.dat 1
    # a synthetic triangle track (like the shipped songdata4, hyper/bonus):
    uv run tools/gen_songdata.py --triangle
    # suggest replay-start offsets (ms) for musicclass::play's t1/t2/t3 tables:
    uv run tools/gen_songdata.py --starts track.wav
    # assemble a whole songdata.h from up to 6 inputs (use ''/'triangle' slots):
    uv run tools/gen_songdata.py --header m0.ogg m1.ogg ... > src/game/songdata.h
"""
import argparse, subprocess, sys
import numpy as np

SR = 44100
FPS = 60
HOP = SR // FPS                    # 735 samples per game jiffy

# Envelope -> value mapping, fitted to reproduce the shipped tracks on
# peak-normalized audio (music1/3/5, ~0.8 temporal correlation).
DEF_SCALE = 177.0                  # rms -> value slope
DEF_OFFSET = 13.0                  # quiet-but-playing floor (matches songdata1's 15)
DEF_SMOOTH = 3                     # moving-average window (frames); the shipped
                                   # data has ~3-frame runs (some tracks are 30fps
                                   # doubled — a 3-frame smooth reproduces the feel)
DEF_GATE = 0.010                   # rms below this (of full scale) -> 0 (silence)


def decode_mono(path):
    """ffmpeg-decode any audio to mono float32 @ 44100, peak-normalized to 0 dBFS.

    Peak-normalization puts an arbitrary master on the same footing as the
    shipped tracks (all ~0 dBFS peak); it preserves each song's own dynamics and
    relative loudness, so the fixed scale transfers."""
    raw = subprocess.run(
        ["ffmpeg", "-v", "quiet", "-i", path, "-ac", "1", "-ar", str(SR),
         "-f", "f32le", "-"], capture_output=True).stdout
    if not raw:
        sys.exit(f"gen_songdata: ffmpeg produced no audio for {path!r}")
    y = np.frombuffer(raw, dtype=np.float32).astype(np.float64)
    pk = np.abs(y).max()
    return y / pk if pk > 0 else y


def envelope(y, smooth=DEF_SMOOTH):
    n = len(y) // HOP
    rms = np.sqrt((y[:n * HOP].reshape(n, HOP) ** 2).mean(1))
    if smooth > 1:
        rms = np.convolve(rms, np.ones(smooth) / smooth, "same")
    return rms


def to_values(rms, scale=DEF_SCALE, offset=DEF_OFFSET, gate=DEF_GATE):
    v = scale * rms + offset
    v[rms < gate] = 0.0            # intro/outro silence -> 0
    return np.clip(np.rint(v), 0, 100).astype(int)


# --------------------------------------------------------------------------
# Alternative envelope methods. `rms` (the default above) matches the shipped
# game data best (~0.8 corr, validated); the others trade exactness for a
# different feel on NEW release audio. All return an rms-scaled envelope that
# to_values() maps to 0..100, so --scale/--offset/--auto-gain still apply.
# --------------------------------------------------------------------------
def _flux(y):
    """Spectral-flux onset strength per game frame (sum of positive bin deltas)."""
    NFFT = 2048
    nfr = (len(y) - NFFT) // HOP + 1
    idx = np.arange(NFFT)[None, :] + HOP * np.arange(nfr)[:, None]
    mag = np.abs(np.fft.rfft(y[idx] * np.hanning(NFFT), axis=1))
    d = np.diff(mag, axis=0); d[d < 0] = 0
    f = np.zeros(nfr); f[1:] = d.sum(1)
    return f


def envelope_punch(y, smooth=DEF_SMOOTH, k=0.9):
    """RMS energy multiplicatively lifted at onsets -> beats hit harder. Good for
    punchy/percussive tracks whose kicks the plain RMS window averages out."""
    r = envelope(y, smooth); f = _flux(y)
    n = min(len(r), len(f)); r, f = r[:n], f[:n]
    fn = f / (np.percentile(f, 99) + 1e-9)          # onset in ~[0,1]
    return r * (1.0 + k * np.clip(fn, 0, 1.5))


def envelope_beat(y, smooth=DEF_SMOOTH, decay=0.86):
    """Beat-synchronous: estimate tempo (onset autocorrelation), lock phase, then
    place an attack-decay pulse on every beat scaled by that beat's energy. The
    cleanest, most 'intentional' pulse — the zoom snaps exactly on the beat."""
    r = envelope(y, smooth); f = _flux(y)
    n = min(len(r), len(f)); r, f = r[:n], f[:n]
    o = f - f.mean()
    ac = np.correlate(o, o, "full")[len(o) - 1:]
    lags = np.arange(20, 61)                         # 60..180 BPM at 60 fps
    period = int(lags[np.argmax(ac[20:61])])
    off = max(range(period), key=lambda p: f[p::period].sum())  # phase
    env = np.zeros(len(r))
    pulse = decay ** np.arange(period)               # one beat's decay shape
    for bt in range(off, len(r), period):
        amp = r[max(bt - 1, 0):bt + 2].max()         # energy at the beat
        seg = min(period, len(env) - bt)
        env[bt:bt + seg] = np.maximum(env[bt:bt + seg], amp * pulse[:seg])
    return env


def auto_scale(rms):
    """Adaptive gain: map THIS track's own loudness spread to a good pulse range
    (median->~30, loud->~92) instead of the fixed Chipzel-calibrated 177/13. Makes
    any master pulse well; trades away the game's cross-track 'louder track = more
    zoom' design, so it is opt-in (--auto-gain)."""
    active = rms[rms > np.percentile(rms, 25)]
    lo, hi = np.percentile(active, 8), np.percentile(active, 98)
    scale = 80.0 / (hi - lo + 1e-9)                  # lo->12, hi->92
    return scale, 12.0 - scale * lo


ENVELOPES = {"rms": envelope, "punch": envelope_punch, "beat": envelope_beat}


def analyze(path, method="rms", auto_gain=False, smooth=DEF_SMOOTH,
            scale=DEF_SCALE, offset=DEF_OFFSET, gate=DEF_GATE):
    env = ENVELOPES[method](decode_mono(path), smooth)
    if auto_gain:
        scale, offset = auto_scale(env)
    return to_values(env, scale=scale, offset=offset, gate=gate)


def suggest_starts(path, n=6):
    """Suggest candidate replay-start offsets (ms) for the t1/t2/t3 tables in
    musicclass::play. On death the track restarts from a random one of these, so
    they should be musical section/phrase entries a little into the song.

    The shipped tables were HAND-PICKED by ear (they don't sit on automatic
    structural boundaries), so this returns a ranked MENU to audition — snapped
    to a strong onset near each structural boundary — not a final answer.
    Returns list of (ms, strength)."""
    y = decode_mono(path)
    dur = len(y) / SR
    # coarse log-band spectrogram @ 0.25 s for structure
    hop, nfft = SR // 4, 8192
    nfr = (len(y) - nfft) // hop + 1
    idx = np.arange(nfft)[None, :] + hop * np.arange(nfr)[:, None]
    mag = np.abs(np.fft.rfft(y[idx] * np.hanning(nfft), axis=1))
    edges = np.logspace(np.log10(30), np.log10(SR / 2), 25)
    fb = np.linspace(0, SR / 2, mag.shape[1])
    B = np.log1p(np.stack([mag[:, (fb >= edges[i]) & (fb < edges[i + 1])].sum(1)
                           for i in range(len(edges) - 1)], 1))
    B /= (np.linalg.norm(B, axis=1, keepdims=True) + 1e-9)
    # checkerboard novelty on the self-similarity matrix
    S = B @ B.T
    L = 16
    kk = np.outer(np.sign(np.arange(2 * L) - L + 0.5), np.sign(np.arange(2 * L) - L + 0.5))
    nov = np.zeros(len(B))
    for m in range(L, len(B) - L):
        nov[m] = (S[m - L:m + L, m - L:m + L] * kk).sum()
    nov[nov < 0] = 0
    # onset envelope @ 60 fps to snap candidates onto a transient
    e = envelope(y, smooth=1)
    flux = np.diff(e, prepend=e[0]); flux[flux < 0] = 0
    cands = []
    for m in range(2, len(nov) - 2):
        t = m * hop / SR
        if not (0.08 * dur < t < 0.85 * dur):     # skip intro/outro
            continue
        if nov[m] > 0.2 and nov[m] == max(nov[m - 2:m + 3]):
            f = int(t * FPS)
            lo, hi = max(0, f - 12), min(len(flux), f + 12)   # snap to nearby onset
            snap = lo + int(np.argmax(flux[lo:hi]))
            cands.append((int(snap / FPS * 1000), float(nov[m])))
    cands.sort(key=lambda x: -x[1])
    # de-dup within 3 s
    out = []
    for ms, s in cands:
        if all(abs(ms - o) > 3000 for o, _ in out):
            out.append((ms, s))
    return sorted(out[:n])


def triangle(seconds=162.0, lo=30, hi=60):
    """The shipped songdata4 is a synthetic triangle 30..60..30 stepping 1/frame
    (1 s period) — a constant 'breathing' zoom, not beat-derived. Reproduce it."""
    n = int(round(seconds * FPS))
    up = np.arange(lo, hi + 1)
    tri = np.concatenate([up, up[-2:0:-1]])   # lo..hi..lo+1, period 2*(hi-lo)
    return np.tile(tri, n // len(tri) + 1)[:n].astype(int)


def csv(values):
    return ", ".join(str(int(v)) for v in values)


def emit_array(idx, values):
    return f"static const char songdata{idx}[] =\n    \"{csv(values)}\";\n"


def _kw(args):
    return dict(method=args.method, auto_gain=args.auto_gain, smooth=args.smooth,
                scale=args.scale, offset=args.offset, gate=args.gate)


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("audio", nargs="*", help="audio file(s)")
    ap.add_argument("--triangle", action="store_true", help="emit a synthetic triangle track")
    ap.add_argument("--header", action="store_true",
                    help="assemble a full songdata.h from the inputs (use 'triangle' as a slot)")
    ap.add_argument("--seconds", type=float, default=162.0, help="triangle length")
    ap.add_argument("--scale", type=float, default=DEF_SCALE)
    ap.add_argument("--offset", type=float, default=DEF_OFFSET)
    ap.add_argument("--smooth", type=int, default=DEF_SMOOTH)
    ap.add_argument("--gate", type=float, default=DEF_GATE)
    ap.add_argument("--method", choices=("rms", "punch", "beat"), default="rms",
                    help="rms = shipped-game envelope (default); punch = onset-boosted "
                         "beats; beat = tempo-locked pulses")
    ap.add_argument("--auto-gain", action="store_true",
                    help="calibrate the 0..100 scale to THIS track's loudness "
                         "(robust for arbitrary masters; drops cross-track loudness design)")
    ap.add_argument("--verify", nargs=2, metavar=("AUDIO", "TRACKIDX"),
                    help="compare generated values against the shipped songdata<IDX>")
    ap.add_argument("--starts", metavar="AUDIO",
                    help="suggest replay-start offsets (ms) for musicclass::play")
    args = ap.parse_args()

    if args.starts:
        s = suggest_starts(args.starts)
        sys.stderr.write("# audition these and keep the ones that enter cleanly "
                         "(the originals were hand-picked):\n")
        print("{ " + ", ".join(str(ms) for ms, _ in s) + " }")
        return
    if args.verify:
        verify(args.verify[0], int(args.verify[1]), args)
        return
    if args.triangle and not args.audio:
        print(csv(triangle(args.seconds)))
        return
    if args.header:
        parts = []
        for i, a in enumerate(args.audio):
            if a in ("triangle", "--triangle"):
                parts.append(emit_array(i, triangle(args.seconds)))
            elif a in ("", "-", "silence"):
                parts.append(emit_array(i, [0]))
            else:
                parts.append(emit_array(i, analyze(a, **_kw(args))))
        ptr = ", ".join(f"songdata{i}" for i in range(len(parts)))
        sys.stdout.write(
            "// Per-track beat/zoom envelope (per 1/60 s frame, 0..100).\n"
            "// Regenerate with tools/gen_songdata.py --header ...\n"
            "#ifndef PLAYAGON_SONGDATA_H\n#define PLAYAGON_SONGDATA_H\n\n"
            + "\n".join(parts)
            + f"\nstatic const char *const songdata[{len(parts)}] = {{{ptr}}};\n"
            + "\n#endif  // PLAYAGON_SONGDATA_H\n")
        return
    if not args.audio:
        ap.error("give an audio file, --triangle, or --header ...")
    for a in args.audio:
        vals = analyze(a, **_kw(args))
        sys.stderr.write(f"# {a}: {len(vals)} frames (~{len(vals)/FPS:.1f}s), "
                         f"median={int(np.median(vals))} max={int(vals.max())}\n")
        print(csv(vals))


def verify(audio, idx, args):
    import re
    txt = open("src/game/songdata.h").read()
    m = re.search(rf"songdata{idx}\[\]\s*=\s*(.*?);", txt, re.S)
    sd = np.array([int(x) for x in re.findall(r"-?\d+", m.group(1))], float)
    gen = analyze(audio, **_kw(args)).astype(float)

    def onset(v):
        i = np.where(v > 0.05 * v.max())[0]
        return i[0] if len(i) else 0
    base = onset(sd) - onset(gen)
    best = -9
    for d in range(-15, 16):
        s = base + d
        g = np.concatenate([np.zeros(s), gen]) if s > 0 else gen[-s:] if s < 0 else gen
        n = min(len(sd), len(g))
        if n < 1000:
            continue
        best = max(best, np.corrcoef(sd[:n] - sd[:n].mean(), g[:n] - g[:n].mean())[0, 1])
    pct = lambda v: [int(np.percentile(v, p)) for p in (25, 50, 75, 95, 99)]
    print(f"track {idx}: temporal corr = {best:.3f}")
    print(f"  shipped   p25/50/75/95/99 = {pct(sd)}  max={int(sd.max())}")
    print(f"  generated p25/50/75/95/99 = {pct(gen)}  max={int(gen.max())}")


if __name__ == "__main__":
    main()
