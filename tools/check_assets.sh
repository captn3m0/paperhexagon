#!/usr/bin/env bash
# check_assets.sh — verify the game's audio assets are present before building.
#
# The music tracks and sound effects are the ORIGINAL game's copyrighted audio;
# they are excluded from this source repository (see README.md > "Audio assets").
# The build never compiles them — they are loaded at runtime — so a missing file
# would otherwise surface only as a silent "no sound" at play time. This check is
# wired into the Ninja graph (gen_ninja.sh) so a build with the assets absent
# fails early and names every file you need to supply.
#
#   tools/check_assets.sh desktop    # dist/data/{music,sounds}
#   tools/check_assets.sh playdate   # playdate/Source/data/{music,sounds}
#   tools/check_assets.sh all        # both (default)
set -uo pipefail
cd "$(dirname "$0")/.."

target="${1:-all}"

sfx=(awesome begin die excellent gameover hexagon line menuchoose menuselect \
     pentagon rankup square start superhexagon triangle wonderful)
tracks=(music0 music1 music2 music3 music4 music5)

desktop=()
for t in "${tracks[@]}"; do desktop+=("dist/data/music/$t.dat"); done
for s in "${sfx[@]}";    do desktop+=("dist/data/sounds/$s.ogg"); done

playdate=()
for t in "${tracks[@]}"; do playdate+=("playdate/Source/data/music/$t.wav"); done
for s in "${sfx[@]}";    do playdate+=("playdate/Source/data/sounds/$s.wav"); done

case "$target" in
  desktop)  required=("${desktop[@]}") ;;
  playdate) required=("${playdate[@]}") ;;
  all)      required=("${desktop[@]}" "${playdate[@]}") ;;
  *) echo "check_assets: unknown target '$target' (want: desktop|playdate|all)" >&2; exit 2 ;;
esac

missing=()
for f in "${required[@]}"; do
  [ -f "$f" ] || missing+=("$f")
done

if [ "${#missing[@]}" -gt 0 ]; then
  {
    echo "=============================================================================="
    echo "BUILD BLOCKED: ${#missing[@]} audio asset(s) missing (target: $target)."
    echo
    echo "These are the original game's copyrighted music + sound effects. They are"
    echo "NOT distributed with this source. Supply your own copies at the paths below"
    echo "(see README.md > \"Audio assets\" for the expected formats):"
    echo
    for f in "${missing[@]}"; do echo "    $f"; done
    echo "=============================================================================="
  } >&2
  exit 1
fi

exit 0
