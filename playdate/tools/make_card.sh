#!/usr/bin/env bash
# make_card.sh — build the Playdate launcher card art from REAL gameplay.
#
# The card is a 350x155 1-bit image; card-highlighted/ is an animated loop of
# the same size. Both are captured straight from the port (the exact render the
# device shows) via the headless hostpd harness, then the SUPER HEXAGON wordmark
# (Source/images/title_logo.png) is composited on top.
#
# Everything is a knob. Move the logo with GRAVITY / LOGO_DX / LOGO_DY; resize
# with LOGO_W; swap treatment with LOGO_STYLE (white | black). Push the central
# hexagon off-centre with HEX_OFF (px right of centre; 0 = centred) so the logo
# gets its own half, like the Steam header. Pick the gameplay with STAGE
# (0 Hexagon / 1 Hexagoner / 2 Hexagonest) and the window F0 / N / STEP.
#
#   tools/make_card.sh preview                 # -> tools/out/card.gif (eyeball it)
#   STAGE=2 GRAVITY=West LOGO_W=172 tools/make_card.sh preview
#   STAGE=2 F0=262 tools/make_card.sh install  # -> Source/launcher/{card.png,card-highlighted/}
#
# Run from anywhere; paths are resolved relative to this script.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
PD=$(cd "$here/.." && pwd)            # clean/playdate
CLEAN=$(cd "$PD/.." && pwd)          # clean/
LOGO_SRC="$PD/Source/images/title_logo.png"

ACTION=${1:-preview}

# --- knobs ------------------------------------------------------------------
STAGE=${STAGE:-2}                     # 0 Hexagon | 1 Hexagoner | 2 Hexagonest
F0=${F0:-262}                         # first captured frame
N=${N:-26}                            # number of loop frames
STEP=${STEP:-2}                       # frame stride
DELAY=${DELAY:-7}                     # GIF centiseconds/frame
GRAVITY=${GRAVITY:-West}              # North / NorthWest / West / Center / South ...
LOGO_DX=${LOGO_DX:-12}
LOGO_DY=${LOGO_DY:-0}
LOGO_W=${LOGO_W:-172}                 # logo width in card px
LOGO_STYLE=${LOGO_STYLE:-black}       # white (glyph+black outline) | black (glyph+white halo)
HEX_OFF=${HEX_OFF:-60}                # push hexagon this many px right of centre (0 = centred)
CARD_W=350; CARD_H=155
FILL_W=$((CARD_W + 2*HEX_OFF))        # scale wider than the card, then left-crop -> hexagon shifts right

work=$(mktemp -d); trap 'rm -rf "$work"' EXIT

# --- 1. logo treatment ------------------------------------------------------
mkblk="$work/blk.png"; magick "$LOGO_SRC" -fuzz 40% -transparent white "$mkblk"
dims=$(identify -format '%wx%h' "$mkblk")
magick "$mkblk" -alpha extract -morphology Dilate Octagon:2 "$work/dil.png"
if [ "$LOGO_STYLE" = white ]; then
  magick "$mkblk" -channel RGB -evaluate set 100% +channel "$work/glyph.png"      # white glyphs
  magick -size "$dims" xc:black "$work/dil.png" -alpha off -compose CopyOpacity -composite "$work/halo.png"
else
  cp "$mkblk" "$work/glyph.png"                                                    # black glyphs
  magick -size "$dims" xc:white "$work/dil.png" -alpha off -compose CopyOpacity -composite "$work/halo.png"
fi
logo="$work/logo.png"
magick "$work/halo.png" "$work/glyph.png" -compose over -composite -resize "${LOGO_W}x" "$logo"

# --- 2. capture gameplay (via hostpd) ---------------------------------------
ninja -C "$CLEAN" simulator playdate/tests/hostpd >/dev/null
rights=""; r=0; while [ "$r" -lt "$STAGE" ]; do rights="$rights -p R@$((120 + 30*r))"; r=$((r+1)); done
raw="$work/raw"; mkdir -p "$raw"
lastf=$((F0 + N*STEP + 20))
( cd "$PD" && PDOF_HIDE_HELPERS=1 ./tests/hostpd -T -n "$lastf" -p A@60 $rights -p A@230 \
    -p L@$((F0+30)):16 -p R@$((F0+60)):16 -o "$raw" -e 1 >/dev/null 2>&1 )

# --- 3. composite each frame: fill card width, crop centre band, overlay logo
comp() {  # $1 src.pbm  $2 out.png
  # The source frame is ALREADY 1-bit device dither; point-scaling it beats the
  # 2x2 Bayer pattern against the output grid -> moire (checkerboard, uneven
  # grays). Instead low-pass it back to grays (Gaussian resize reconstructs the
  # local dot density as a gray level), scale to FILL_W and left-crop (gravity
  # West) so the centred hexagon lands HEX_OFF px right of card centre, then
  # re-dither with the SHIM'S OWN algorithm (tools/pd_dither.py replicates
  # pdof_present()'s bayer2 matrix + plain byte compare exactly) so the card's
  # pattern matches what the device actually draws — ImageMagick's
  # `-ordered-dither o2x2` runs its map through IM7 colorspace handling and
  # comes out a visibly different density. The crisp logo composites on top
  # AFTER the dither so it stays solid.
  magick "$1" -colorspace Gray -filter Gaussian -resize "${FILL_W}x" \
         -gravity West -crop "${CARD_W}x${CARD_H}+0+0" +repage "$work/gray.png"
  "$here/pd_dither.py" "$work/gray.png" "$work/dith.png"
  magick "$work/dith.png" \
         "$logo" -gravity "$GRAVITY" -geometry "+${LOGO_DX}+${LOGO_DY}" -compose over -composite "$2"
}

case "$ACTION" in
  preview)
    out="$here/out"; mkdir -p "$out"; frames=()
    i=0; f=$F0; while [ $i -lt "$N" ]; do
      src=$(printf '%s/f%04d.pbm' "$raw" "$f"); c=$(printf '%s/c%03d.png' "$work" "$i")
      comp "$src" "$c"; frames+=("$c"); i=$((i+1)); f=$((f+STEP))
    done
    magick -delay "$DELAY" -loop 0 "${frames[@]}" "$out/card.gif"
    comp "$(printf '%s/f%04d.pbm' "$raw" "$F0")" "$out/card.png"
    echo "wrote $out/card.gif + $out/card.png  (STAGE=$STAGE GRAVITY=$GRAVITY LOGO_W=$LOGO_W)"
    ;;
  install)
    dst="$PD/Source/launcher"; hi="$dst/card-highlighted"; mkdir -p "$hi"; rm -f "$hi"/*.png
    i=0; f=$F0; while [ $i -lt "$N" ]; do
      src=$(printf '%s/f%04d.pbm' "$raw" "$f")
      comp "$src" "$(printf '%s/%d.png' "$hi" $((i+1)))"       # 1.png, 2.png, ... (Playdate loop naming)
      i=$((i+1)); f=$((f+STEP))
    done
    comp "$(printf '%s/f%04d.pbm' "$raw" "$F0")" "$dst/card.png"   # static card = first frame
    echo "installed $dst/card.png + $hi/{1..$N}.png  — rebuild with: ninja -C '$CLEAN' pdx"
    ;;
  *) echo "usage: make_card.sh [preview|install]" >&2; exit 2 ;;
esac
