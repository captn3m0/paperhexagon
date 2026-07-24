#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.9"
# dependencies = ["numpy", "matplotlib"]
# ///
"""Overlay shipped songdata vs gen_songdata.py output, one panel per track."""
import re, subprocess, sys
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

SR, FPS, HOP = 44100, 60, 44100 // 60
MUSIC = sys.argv[1] if len(sys.argv) > 1 else "../superhexagon/game/data/music"
OUT = sys.argv[2] if len(sys.argv) > 2 else "tools/songdata_compare.png"

C_ORIG, C_GEN = "#0072B2", "#E69F00"      # Okabe-Ito blue / orange (CVD-safe pair)

txt = open("src/game/songdata.h").read()
def shipped(i):
    m = re.search(rf"songdata{i}\[\]\s*=\s*(.*?);", txt, re.S)
    return np.array([int(x) for x in re.findall(r"-?\d+", m.group(1))], float)

def decode(path):
    raw = subprocess.run(["ffmpeg", "-v", "quiet", "-i", path, "-ac", "1",
                          "-ar", str(SR), "-f", "f32le", "-"], capture_output=True).stdout
    y = np.frombuffer(raw, dtype=np.float32).astype(np.float64)
    pk = np.abs(y).max()
    return y / pk if pk > 0 else y

def envelope(path, smooth=3, scale=177.0, offset=13.0, gate=0.010):
    y = decode(path)
    n = len(y) // HOP
    rms = np.sqrt((y[:n * HOP].reshape(n, HOP) ** 2).mean(1))
    rms = np.convolve(rms, np.ones(smooth) / smooth, "same")
    v = scale * rms + offset
    v[rms < gate] = 0.0
    return np.clip(np.rint(v), 0, 100)

def triangle(n, lo=30, hi=60):
    up = np.arange(lo, hi + 1)
    tri = np.concatenate([up, up[-2:0:-1]])
    return np.tile(tri, n // len(tri) + 1)[:n].astype(float)

def align(sd, g):
    def onset(v):
        i = np.where(v > 0.05 * v.max())[0]
        return i[0] if len(i) else 0
    base = onset(sd) - onset(g)
    best = (-9, 0)
    for d in range(-15, 16):
        s = base + d
        gg = np.concatenate([np.zeros(s), g]) if s > 0 else g[-s:] if s < 0 else g
        n = min(len(sd), len(gg))
        if n < 500:
            continue
        c = np.corrcoef(sd[:n] - sd[:n].mean(), gg[:n] - gg[:n].mean())[0, 1]
        if c > best[0]:
            best = (c, s)
    corr, s = best
    gg = np.concatenate([np.zeros(s), g]) if s > 0 else g[-s:] if s < 0 else g
    return gg, corr

# per track: (source, label)
TRACKS = [
    (0, None,               "Track 0  —  music0.dat is a 1.0 s stub (no source for songdata0)"),
    (1, f"{MUSIC}/music1.dat", "Track 1  (music1.dat, main game track)"),
    (2, f"{MUSIC}/music2.dat", "Track 2  (music2.dat, stage-2: game scales x0.6 then /3)"),
    (3, f"{MUSIC}/music3.dat", "Track 3  (music3.dat, main game track)"),
    (4, "triangle",           "Track 4  (synthetic triangle 30-60, hyper/bonus)"),
    (5, f"{MUSIC}/music3.dat", "Track 5  (songdata5 was computed from music3, NOT music5 — corr 0.81 vs 0.26)"),
]

fig, axes = plt.subplots(6, 1, figsize=(13, 16))
disp = 18   # display smoothing (~0.3s) so the envelope SHAPE reads (the game's
            # zoom eases toward the target, so the felt pulse is smoothed anyway)
def sm(v):
    return np.convolve(v, np.ones(disp) / disp, "same")
handles = None
for ax, (i, src, label) in zip(axes, TRACKS):
    sd = shipped(i)
    t_sd = np.arange(len(sd)) / FPS
    h1, = ax.plot(t_sd, sm(sd), color=C_ORIG, lw=1.4, alpha=0.95)
    corr = None
    if src == "triangle":
        g = triangle(len(sd)); corr = np.corrcoef(sd, g)[0, 1]
        h2, = ax.plot(np.arange(len(g)) / FPS, sm(g), color=C_GEN, lw=1.4, alpha=0.85)
    elif src is None:
        h2 = h1
    else:
        g, corr = align(sd, envelope(src))
        n = min(len(sd), len(g))
        h2, = ax.plot(np.arange(n) / FPS, sm(g[:n]), color=C_GEN, lw=1.4, alpha=0.85)
    handles = (h1, h2)
    ax.set_title(label, loc="left", fontsize=10.5, color="#222", pad=6)
    if corr is not None:
        ax.text(0.995, 0.93, f"correlation  {corr:.3f}", transform=ax.transAxes,
                ha="right", va="top", fontsize=10.5, color="#333",
                bbox=dict(boxstyle="round,pad=0.3", fc="white", ec="#ddd", alpha=0.9))
    ax.set_ylim(-4, 104)
    ax.set_xlim(0, max(len(sd) / FPS, 1))
    ax.set_ylabel("zoom pulse (0-100)", fontsize=8.5, color="#555")
    ax.grid(True, color="#ececec", lw=0.6)
    ax.set_axisbelow(True)
    for s in ("top", "right"):
        ax.spines[s].set_visible(False)
    for s in ("left", "bottom"):
        ax.spines[s].set_color("#cccccc")
    ax.tick_params(colors="#888", labelsize=8)
axes[-1].set_xlabel("time (seconds)", fontsize=9.5, color="#555")
fig.text(0.012, 0.982, "songdata.h beat/zoom envelope — original vs regenerated from audio",
         fontsize=13.5, ha="left", weight="bold", color="#111")
fig.text(0.012, 0.965, f"per-frame value 0-100; envelope smoothed ~{disp/FPS:.1f}s for "
         "readability; generated is time-aligned to the original",
         fontsize=9.5, ha="left", color="#777")
fig.legend(handles, ["original (shipped songdata.h)", "generated (gen_songdata.py from audio)"],
           loc="upper center", fontsize=10.5, ncol=2, framealpha=0.95,
           bbox_to_anchor=(0.5, 0.955))
fig.subplots_adjust(left=0.06, right=0.99, top=0.925, bottom=0.045, hspace=0.42)
fig.savefig(OUT, dpi=130, facecolor="white")
print("wrote", OUT)
