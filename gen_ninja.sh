#!/usr/bin/env bash
# gen_ninja.sh — regenerate the Ninja build graph for the Super Hexagon port.
#
# This is a self-contained copy of the port build: it compiles the decompiled
# game (src/game) and the vendored openFrameworks 0.7.1 core (vendor/) from
# source and links a runnable executable into dist/superhexagon.
#
# Ninja cannot glob, so the build edges are enumerated by this shell script
# (find + printf) — the ONLY scripting in the pipeline; it is bash, not python.
# The emitted build.ninja invokes only g++ / gcc / ld. Re-run this ONLY when the
# *set* of source files changes; editing a source or header does not need it
# (Ninja tracks those itself via gcc -MMD depfiles).
#
#   ./gen_ninja.sh          # -> build.ninja
#   ninja                   # compile + link -> dist/superhexagon
#
# Run everything from THIS directory (paths below are relative to it).
set -euo pipefail
cd "$(dirname "$0")"

OFROOT=vendor/of_core
OF=$OFROOT/libs/openFrameworks

# --- source list ------------------------------------------------------------

GAME_TUS="deviceclass enemyclass gameclass gameclass_generatewave gameclass_drawgui_shapes gameclass_drawgui_text graphicsclass graphicsclass_initgfx helpclass superhex_gamelogic superhex_gameinput \
          highscoreclass musicclass scoreclass superhex"

# OF core minus video/ (gstreamer 0.10 API) and communication/ (serial), and
# minus the other-backend TUs (Qt/DirectShow/RtAudio/Fmod/Quicktime/EGL).
OF_SRCS=$(find "$OF/3d" "$OF/app" "$OF/events" "$OF/gl" "$OF/graphics" \
               "$OF/math" "$OF/sound" "$OF/types" "$OF/utils" \
               -name '*.cpp' ! -name 'ofQt*' ! -name 'ofDirectShow*' \
               ! -name 'ofRtAudio*' ! -name 'ofFmod*' ! -name 'ofQuicktime*' \
               ! -name 'ofAppEGLWindow*' | LC_ALL=C sort)

# C++ translation units (the `cxx` rule).
CXX_SRCS="$OF_SRCS"
for tu in $GAME_TUS; do CXX_SRCS="src/game/$tu.cpp $CXX_SRCS"; done
CXX_SRCS="$CXX_SRCS
 $OFROOT/addons/ofxXmlSettings/src/ofxXmlSettings.cpp
 $OFROOT/addons/ofxXmlSettings/libs/tinyxml.cpp
 $OFROOT/addons/ofxXmlSettings/libs/tinyxmlerror.cpp
 $OFROOT/addons/ofxXmlSettings/libs/tinyxmlparser.cpp
 src/port/main.cpp
 vendor/addons/ofxShapeBatchRenderer/ofxShapeBatchRenderer.cpp
 vendor/addons/ofxHttpUtils/src/ofxHttpUtils.cpp
 src/port/getUserDir.cpp"

# C translation units (the `cc` rule): kiss_fft + the tess2 tessellator, plus
# the FreeImage mock. FreeImage is only reached by ofImage (image loading /
# window icon); the game renders GL primitives + freetype text and never loads
# an image at runtime (precache is scope-cut), so we compile no-op FreeImage_*
# stubs instead of linking the 6.7 MB library — matching the shipped game, whose
# ldd pulls no image library at all.
CC_SRCS="$OFROOT/libs/kiss/src/kiss_fft.c $OFROOT/libs/kiss/src/kiss_fftr.c \
 src/port/freeimage_stubs.c vendor/lodepng/lodepng.c"
for c in "$OFROOT"/libs/tess2/Sources/*.c; do CC_SRCS="$CC_SRCS $c"; done

# --- flags ------------------------------------------------------------------
#
# Modern std::string ABI (host default, SSO/32-byte): the game classes are now
#   fully by-member with no raw-offset code assuming the old 8-byte COW string,
#   so the whole tree (game + OF-from-source + Poco) uses the modern ABI.
# -fno-strict-aliasing : a few self-relative type puns remain (POD _tail views,
#   vector data-pointer reads, a char view of an int); kept until those are
#   cleaned, then dropped for UBSAN.
DEFS="-DOF_SOUND_PLAYER_OPENAL \
 -DOF_SOUNDSTREAM_PORTAUDIO"

# The Poco include is OF's bundled Poco 1.4.3 header tree (-I .../poco/include):
# it is the exact version OF 0.7.1 targets. Poco 1.4.5 (the oldest upstream git
# tag) is NOT usable — OF's own ofEvent<void> forces Poco::AbstractEvent<void>,
# which 1.4.3 instantiates but 1.4.5 rejects under modern GCC ("forming reference
# to void"). The FreeImage header comes from the vendor/freeimage clone (Source/).
OF_INC="-Isrc/game -I$OF -I$OF/3d -I$OF/app -I$OF/communication -I$OF/events \
 -I$OF/gl -I$OF/graphics -I$OF/math -I$OF/sound -I$OF/types -I$OF/utils \
 -I$OF/video -I$OFROOT/libs/poco/include -I$OFROOT/libs/freetype/include \
 -I$OFROOT/libs/freetype/include/freetype2 -I$OFROOT/libs/glew/include \
 -Ivendor/freeimage/Source -I$OFROOT/libs/kiss/include \
 -I$OFROOT/libs/kiss/src -I$OFROOT/libs/tess2/include \
 -I$OFROOT/addons/ofxXmlSettings/src -I$OFROOT/addons/ofxXmlSettings/libs \
 -Ivendor/addons/ofxHttpUtils/src \
 -Ivendor/addons/ofxShapeBatchRenderer"

C_INC="-I$OFROOT/libs/kiss/include -I$OFROOT/libs/kiss/src \
 -Ivendor/freeimage/Source -I$OFROOT/libs/tess2/include \
 -I$OFROOT/libs/tess2/Sources"

# cairo + gstreamer headers come from the HOST (ofMain.h pulls video headers);
# gstreamer is header-only here (the video/ .cpp TUs are not compiled).
HOST_PKGCFG=$(pkg-config --cflags cairo gstreamer-1.0 gstreamer-app-1.0 \
              gstreamer-video-1.0 2>/dev/null || pkg-config --cflags cairo)

# SDL2 headers for the windowing backend (ofAppGlutWindow.cpp is flibit's SDL2
# reimplementation). -I/usr/include/SDL2 so <SDL.h> resolves.
SDL_CFLAGS=$(pkg-config --cflags sdl2)

# Poco Foundation + Net static libs, built from source by ./build_poco.sh (run
# it once before ninja). Only these two are needed: Foundation is the runtime
# file/thread/time path; Net is the scope-cut HTTP path. Util/XML are unused
# (OF 0.7.1 does XML via tinyxml). FreeImage is NOT linked — it is mocked
# (src/port/freeimage_stubs.c, compiled above), so there is no image library.
POCO="prebuilt/poco/lib/libPocoNet.a prebuilt/poco/lib/libPocoFoundation.a"
SYSLIBS="-lGL -lGLU -lSDL2 -lGLEW -lopenal -lsndfile -lportaudio -lcairo \
 -lfreetype -lpthread -ldl -lm"

# Linker: bfd (the default GNU ld). NOT mold/gold — on GCC 16.1.1 (gcc/libstdc++
# pkgrel -3, 2026-07-12) mold and gold lay out the static-init (.init_array) such
# that libstdc++'s std::ios_base_library_init() dereferences a null wide-stream
# buffer and SIGSEGVs before main(). bfd and lld both link a working binary; bfd
# is the always-present default, so we pin it. (lld is a faster drop-in if
# available: -fuse-ld=lld.)
LDFLAGS="-no-pie -fuse-ld=bfd"

# Sanitizer toggle (off by default). Build a checked binary with e.g.
#   SAN='-fsanitize=undefined' ./gen_ninja.sh && ninja
# Added to both compile and link. UBSAN/ASAN give a much stronger correctness
# signal than the golden anchor once the layout/ABI hacks are gone.
SAN="${SAN:-}"

# --- emit build.ninja -------------------------------------------------------
mkdir -p obj dist .ninja
{
  printf '# GENERATED by gen_ninja.sh — do not edit; edit the generator.\n'
  printf '# Run from this directory:  ninja        (-> dist/superhexagon)\n'
  printf 'ninja_required_version = 1.10\n'
  printf 'builddir = .ninja\n\n'

  printf 'cxxflags = -O1 -g -w -fpermissive -fno-strict-aliasing -std=gnu++14 %s %s %s %s %s\n' \
         "$SAN" "$DEFS" "$OF_INC" "$HOST_PKGCFG" "$SDL_CFLAGS"
  printf 'cflags = -O1 -g -w %s %s\n\n' "$SAN" "$C_INC"

  # Compile rules with gcc-style depfiles: precise incremental rebuilds on any
  # header edit.
  printf 'rule cxx\n  command = g++ -MMD -MF $out.d $cxxflags -c $in -o $out\n'
  printf '  description = CXX $in\n  depfile = $out.d\n  deps = gcc\n\n'
  printf 'rule cc\n  command = gcc -MMD -MF $out.d $cflags -c $in -o $out\n'
  printf '  description = CC $in\n  depfile = $out.d\n  deps = gcc\n\n'

  printf 'rule link\n  command = g++ %s %s -o $out $in %s\n' "$SAN" "$LDFLAGS" "$SYSLIBS"
  printf '  description = LINK $out\n\n'

  # `ninja test` — headless regression gate (see tests/README.md): the per-frame
  # state goldens (harness) + the wave-table goldens (waves). console pool so
  # progress streams; both depend on the linked binary.
  printf 'rule harness\n  command = tests/harness.sh $mode\n'
  printf '  description = HARNESS $mode\n  pool = console\n\n'
  printf 'rule waves\n  command = tests/waves.sh $mode\n'
  printf '  description = WAVES $mode\n  pool = console\n\n'

  objs=''
  for src in $CXX_SRCS; do
    b=$(basename "$src" .cpp); obj="obj/$b.o"
    printf 'build %s: cxx %s\n' "$obj" "$src"
    objs="$objs $obj"
  done
  for src in $CC_SRCS; do
    b=$(basename "$src" .c); obj="obj/$b.o"
    printf 'build %s: cc %s\n' "$obj" "$src"
    objs="$objs $obj"
  done
  printf '\n'

  # Link edge: objects first, then Poco Foundation+Net (static-lib order).
  printf 'build dist/superhexagon: link%s %s\n\n' "$objs" "$POCO"
  printf 'build port: phony dist/superhexagon\n'
  printf 'build frametest: harness | dist/superhexagon\n  mode = verify\n'
  printf 'build wavetest: waves | dist/superhexagon\n  mode = verify\n'
  printf 'build test: phony frametest wavetest\n'
  printf 'build golden: harness | dist/superhexagon\n  mode = capture\n'
  printf 'build wavegolden: waves | dist/superhexagon\n  mode = capture\n'
  printf 'default port\n'
} > build.ninja

echo "wrote build.ninja ($(grep -c '^build .*: cxx\|^build .*: cc' build.ninja) compile edges)"
