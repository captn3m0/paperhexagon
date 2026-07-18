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

# Secret-ending exact-replay diagnostic (off by default). The shipped ending
# generates itself; this compiles in the ENDING_REPLAY=<file> injector used for a
# frame-identical colour-vs-1-bit side-by-side (see superhex.cpp). Build it with:
#   ENDING_REPLAY_TOOL=1 ./gen_ninja.sh && ninja
ENDING_REPLAY_DEF=""
[ -n "${ENDING_REPLAY_TOOL:-}" ] && ENDING_REPLAY_DEF="-DPLAYAGON_ENDING_REPLAY"

# --- Playdate target (optional) ---------------------------------------------
#
# Compiles the SAME 15 game TUs (GAME_TUS) a second and third way — against the
# mini-oF shim in playdate/shim instead of real openFrameworks — to build the
# Playdate simulator (.so) and device (ARM .bin) binaries, packaged into
# Playagon.pdx by pdc. Sources, flags and the load-bearing device post-process
# (strip + .bss-flag objcopy; the empty --defsym unwind table for a
# -fno-exceptions image) are ported VERBATIM from the retired playdate/Makefile;
# see playdate/README.md for why each is needed.
#
# Degrades gracefully so clean/'s desktop-only workflow never breaks for someone
# without the toolchains: no SDK -> only the desktop rules are emitted; SDK but
# no arm-none-eabi cross toolchain -> the sim + headless gate (`pdcheck`) are
# emitted but the device build and the `pdx` target are skipped.
PD_ROOT=playdate
PD_SHIM=$PD_ROOT/shim
PD_SRC=$PD_ROOT/src
PD_SOURCE=$PD_ROOT/Source           # pdc input tree: pdex.so/.elf land here; data/, images/ already live here
PD_SDK="${PLAYDATE_SDK_PATH:-/opt/playdate-sdk}"
PD_CAPI="$PD_SDK/C_API"
PD_HAVE_SDK=0; [ -x "$PD_SDK/bin/pdc" ] && [ -d "$PD_CAPI" ] && PD_HAVE_SDK=1
PD_HAVE_ARM=0; command -v arm-none-eabi-g++ >/dev/null 2>&1 \
            && command -v arm-none-eabi-gcc >/dev/null 2>&1 && PD_HAVE_ARM=1

# Shared C++ flags for BOTH sim and device (Makefile CXX_GAME_FLAGS, with the two
# -I paths retargeted now that playdate/ lives inside clean/). -DPLAYAGON_PLAYDATE
# lives ONLY here: it must never reach the desktop `cxx` rule, which is what keeps
# dist/superhexagon bit-identical to before the Playdate guards existed.
PD_GAME_CXXFLAGS="-std=gnu++14 -O3 -g -w -fno-exceptions -fno-rtti \
 -fno-strict-aliasing -DPLAYAGON_PLAYDATE -I$PD_SHIM -Isrc/game"
# Simulator: native shared object, dlopen'd by PlaydateSimulator / the hostpd gate.
PD_SIM_FLAGS="-DPLAYDATE=1 -DTARGET_SIMULATOR=1 -DTARGET_EXTENSION=1 -I$PD_CAPI"
# Device: bare-metal cortex-m7, flags mirror the SDK's common.mk.
PD_MCFLAGS="-mthumb -mcpu=cortex-m7 -mfloat-abi=hard -mfpu=fpv5-sp-d16 -D__FPU_USED=1"
PD_DEV_FLAGS="$PD_MCFLAGS -O3 -falign-functions=16 -fomit-frame-pointer -gdwarf-2 \
 -Wall -Wno-unused -mword-relocations -fno-common -ffunction-sections -fdata-sections \
 -DPLAYDATE=1 -DTARGET_PLAYDATE=1 -DTARGET_EXTENSION=1 -I$PD_CAPI"
# --defsym __exidx_*: link_map.ld collects no .ARM.exidx, but libstdc++'s unwinder
# (pulled in by its internal throw sites; game code is -fno-exceptions) wants the
# table bounds — an empty table makes any unwind abort, the right answer here.
PD_DEV_LDFLAGS="-nostartfiles $PD_MCFLAGS -T$PD_CAPI/buildsupport/link_map.ld \
 -Wl,--defsym=__exidx_start=0,--defsym=__exidx_end=0 \
 -Wl,-Map=obj-pd-device/pdex.map,--cref,--gc-sections,--no-warn-mismatch,--emit-relocs"
# The two Playdate-only TUs (mini-oF shim + driver); the 15 game TUs are GAME_TUS.
PD_EXTRA_TUS="$PD_SRC/main_pd.cpp $PD_SHIM/pdof.cpp"

# --- emit build.ninja -------------------------------------------------------
mkdir -p obj dist .ninja
[ "$PD_HAVE_SDK" = 1 ] && mkdir -p obj-pd-sim
[ "$PD_HAVE_SDK" = 1 ] && [ "$PD_HAVE_ARM" = 1 ] && mkdir -p obj-pd-device
{
  printf '# GENERATED by gen_ninja.sh — do not edit; edit the generator.\n'
  printf '# Run from this directory:  ninja        (-> dist/superhexagon)\n'
  printf 'ninja_required_version = 1.10\n'
  printf 'builddir = .ninja\n\n'

  printf 'cxxflags = -O1 -g -w -fpermissive -fno-strict-aliasing -std=gnu++14 %s %s %s %s %s %s\n' \
         "$SAN" "$ENDING_REPLAY_DEF" "$DEFS" "$OF_INC" "$HOST_PKGCFG" "$SDL_CFLAGS"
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

  # --- Playdate rules + edges (only when the toolchains are present) ---------
  if [ "$PD_HAVE_SDK" = 1 ]; then
    printf '\n# ===== Playdate targets (SDK: %s) =====\n' "$PD_SDK"

    # Simulator (.so) + headless gate — need only the SDK, not the cross tools.
    printf 'pd_simflags = %s %s\n' "$PD_GAME_CXXFLAGS" "$PD_SIM_FLAGS"
    printf 'rule cxx_pd_sim\n  command = g++ -MMD -MF $out.d -fPIC $pd_simflags -c $in -o $out\n'
    printf '  description = CXX(pd-sim) $in\n  depfile = $out.d\n  deps = gcc\n'
    printf 'rule link_pd_sim\n  command = g++ -shared -fPIC -o $out $in -lm\n'
    printf '  description = LINK(pd-sim) $out\n'
    printf 'rule cc_hostpd\n  command = gcc -O1 -g -DTARGET_SIMULATOR=1 -DTARGET_EXTENSION=1 -I%s $in -ldl -o $out\n' "$PD_CAPI"
    printf '  description = CC(hostpd) $in\n'
    printf 'rule pd_hostcheck\n  command = %s/tests/pdcheck.sh\n' "$PD_ROOT"
    printf '  description = PDCHECK\n  pool = console\n'

    sim_objs=''
    for src in $PD_EXTRA_TUS; do
      b=$(basename "$src" .cpp); o="obj-pd-sim/$b.o"
      printf 'build %s: cxx_pd_sim %s\n' "$o" "$src"; sim_objs="$sim_objs $o"
    done
    for tu in $GAME_TUS; do
      o="obj-pd-sim/$tu.o"
      printf 'build %s: cxx_pd_sim src/game/%s.cpp\n' "$o" "$tu"; sim_objs="$sim_objs $o"
    done
    printf 'build %s/pdex.so: link_pd_sim%s\n' "$PD_SOURCE" "$sim_objs"
    printf 'build %s/tests/hostpd: cc_hostpd %s/tests/hostpd.c\n' "$PD_ROOT" "$PD_ROOT"
    printf 'build simulator: phony %s/pdex.so\n' "$PD_SOURCE"
    printf 'build pdcheck: pd_hostcheck %s/tests/hostpd | %s/pdex.so\n' "$PD_ROOT" "$PD_SOURCE"

    # Device (ARM) build + pdx packaging — need the arm-none-eabi cross toolchain.
    if [ "$PD_HAVE_ARM" = 1 ]; then
      printf 'pd_devflags = %s %s\n' "$PD_GAME_CXXFLAGS" "$PD_DEV_FLAGS"
      printf 'pd_devcflags = %s\n' "$PD_DEV_FLAGS"
      printf 'pd_ldflags = %s\n' "$PD_DEV_LDFLAGS"
      printf 'rule cxx_pd_device\n  command = arm-none-eabi-g++ -MMD -MF $out.d $pd_devflags -c $in -o $out\n'
      printf '  description = CXX(pd-dev) $in\n  depfile = $out.d\n  deps = gcc\n'
      printf 'rule cc_pd_device\n  command = arm-none-eabi-gcc -MMD -MF $out.d $pd_devcflags -c $in -o $out\n'
      printf '  description = CC(pd-dev) $in\n  depfile = $out.d\n  deps = gcc\n'
      printf 'rule link_pd_device\n  command = arm-none-eabi-g++ $pd_ldflags -o $out $in -lm\n'
      printf '  description = LINK(pd-dev) $out\n'
      # strip + the .bss=alloc,load,contents,data objcopy: the device loader hands
      # the image poisoned, non-zeroed .bss; forcing the section to be loaded with
      # (zero) contents is the fix — see playdate/README.md "Device C++ notes".
      printf 'rule postprocess_pd_device\n  command = arm-none-eabi-strip --strip-unneeded -R .comment -g $in -o $in.s && arm-none-eabi-objcopy --set-section-flags .bss=alloc,load,contents,data $in.s $out\n'
      printf '  description = STRIP+OBJCOPY $out\n'
      printf 'rule pdc\n  command = %s/bin/pdc -sdkpath %s $srcdir $out\n' "$PD_SDK" "$PD_SDK"
      printf '  description = PDC $out\n'

      dev_objs=''
      for src in $PD_EXTRA_TUS; do
        b=$(basename "$src" .cpp); o="obj-pd-device/$b.o"
        printf 'build %s: cxx_pd_device %s\n' "$o" "$src"; dev_objs="$dev_objs $o"
      done
      for tu in $GAME_TUS; do
        o="obj-pd-device/$tu.o"
        printf 'build %s: cxx_pd_device src/game/%s.cpp\n' "$o" "$tu"; dev_objs="$dev_objs $o"
      done
      # pd_setup.c (C): routes newlib malloc to pd->realloc and zeroes .bss at entry.
      printf 'build obj-pd-device/pd_setup.o: cc_pd_device %s/pd_setup.c\n' "$PD_SRC"
      dev_objs="$dev_objs obj-pd-device/pd_setup.o"
      printf 'build obj-pd-device/pdex.elf: link_pd_device%s\n' "$dev_objs"
      printf 'build %s/pdex.elf: postprocess_pd_device obj-pd-device/pdex.elf\n' "$PD_SOURCE"
      printf 'build device: phony %s/pdex.elf\n' "$PD_SOURCE"

      # pdc reads the whole Source/ tree; declare every input it consumes
      # (data/, images/, launcher/ card art, pdxinfo metadata) as implicit deps
      # so any asset/metadata change repackages the pdx (ninja can't glob). The
      # two binaries are explicit deps already; exclude them + any stale pdex.bin.
      pd_assets=$(find "$PD_SOURCE" -type f \
                  ! -name 'pdex.so' ! -name 'pdex.elf' ! -name 'pdex.bin' \
                  2>/dev/null | LC_ALL=C sort | tr '\n' ' ')
      printf 'build dist/Playagon.pdx: pdc %s/pdex.so %s/pdex.elf | %s\n' "$PD_SOURCE" "$PD_SOURCE" "$pd_assets"
      printf '  srcdir = %s\n' "$PD_SOURCE"
      printf 'build pdx: phony dist/Playagon.pdx\n'
    else
      printf '# arm-none-eabi cross toolchain not found: device build + `pdx` target skipped.\n'
      printf '#   (`ninja simulator` and `ninja pdcheck` still work with the SDK alone.)\n'
    fi
  else
    printf '\n# Playdate SDK not found (looked for %s/bin/pdc): Playdate targets skipped.\n' "$PD_SDK"
    printf '#   Set PLAYDATE_SDK_PATH and re-run ./gen_ninja.sh to enable `ninja pdx`.\n'
  fi

  printf 'default port\n'
} > build.ninja

echo "wrote build.ninja ($(grep -c '^build .*: cxx\|^build .*: cc' build.ninja) compile edges)"
if [ "$PD_HAVE_SDK" = 1 ]; then
  if [ "$PD_HAVE_ARM" = 1 ]; then
    echo "  Playdate: enabled (ninja pdx | simulator | device | pdcheck)"
  else
    echo "  Playdate: sim only — arm-none-eabi not found (ninja simulator | pdcheck; no pdx/device)" >&2
  fi
else
  echo "  Playdate: disabled — SDK not found at $PD_SDK (desktop targets only)" >&2
fi
