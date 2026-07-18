#!/usr/bin/env -S uv run --script
# /// script
# dependencies = ["pillow", "numpy"]
# ///
"""pd_dither.py IN OUT [IN OUT ...] — apply the SHIM'S exact 1-bit dither.

Replicates pdof_present() (playdate/shim/pdof.cpp) byte for byte: threshold
matrix bayer2[x&1][y&1] = {{51,206},{153,102}}, pixel white iff gray >= t,
phase anchored at (0,0). No colorspace conversion, no gamma — a plain byte
compare, exactly like the device path. ImageMagick's `-ordered-dither o2x2`
is NOT this: IM7 runs its threshold map through its own colorspace handling,
so the dot density of mid-grays comes out visibly different from the game.
"""
import sys
import numpy as np
from PIL import Image

if len(sys.argv) < 3 or len(sys.argv) % 2 == 0:
    sys.exit("usage: pd_dither.py IN OUT [IN OUT ...]")

# thr[y & 1][x & 1] == bayer2[x & 1][y & 1] from pdof.cpp
thr_cell = np.array([[51, 153],    # y even: x even, x odd
                     [206, 102]],  # y odd:  x even, x odd
                    dtype=np.uint8)

for src, dst in zip(sys.argv[1::2], sys.argv[2::2]):
    im = np.asarray(Image.open(src).convert("L"), dtype=np.uint8)
    h, w = im.shape
    thr = np.tile(thr_cell, ((h + 1) // 2, (w + 1) // 2))[:h, :w]
    out = np.where(im >= thr, 255, 0).astype(np.uint8)
    Image.fromarray(out, "L").save(dst)
