#!/usr/bin/env bash
# gen_ninja.sh — regenerate the Ninja build graph for the Super Hexagon port.
#
# This is a self-contained copy of the port build: it compiles the decompiled
# game (src/game) and the openFrameworks core (nightly, pinned as the
# vendor/openFrameworks git submodule + patches/openframeworks.patch) from
# source and links a runnable executable into dist/paperhexagon.
#
# Ninja cannot glob, so the build edges are enumerated by this shell script
# (find + printf) — the ONLY scripting in the pipeline; it is bash, not python.
# The emitted build.ninja invokes only g++ / gcc / ld. Re-run this ONLY when the
# *set* of source files changes; editing a source or header does not need it
# (Ninja tracks those itself via gcc -MMD depfiles).
#
#   ./gen_ninja.sh          # -> build.ninja
#   ninja                   # compile + link -> dist/paperhexagon
#
# Run everything from THIS directory (paths below are relative to it).
set -euo pipefail
cd "$(dirname "$0")"

# OFSUB is the openFrameworks source, pinned as a git submodule at the OF nightly
# commit (vendor/openFrameworks, sparse-checked-out to libs/openFrameworks +
# addons/ofxXmlSettings). Our only local change to it — three streaming-audio
# thread-safety fixes — lives in patches/openframeworks.patch and is applied to the
# submodule working tree by the `apply_patch` ninja rule below (never committed
# into the submodule). External deps are git submodules too: nlohmann/json,
# nemtrif/utfcpp, zeux/pugixml (header-only, byte-identical to upstream tags) and
# danoli3/ofxShapeBatchRenderer (pinned at Zach Gage's v1.0, the OF-0.7-era
# revision the game was built against — compiled unmodified, see OFSBR_PRELUDE).
# glm comes from the system (-I/usr/include/glm).
# OFROOT (vendor/of_core/libs) now holds only kiss + tess2 — OF-patched forks of
# kissfft/libtess2 with no clean upstream commit to submodule against, so they
# stay vendored. (freetype = system; Poco/SDL2/glew/lodepng removed w/ OF-nightly.)
OFSUB=vendor/openFrameworks
OFROOT=vendor/of_core
OF=$OFSUB/libs/openFrameworks
OF_PATCH=patches/openframeworks.patch
OF_PATCH_STAMP=obj/.of_patched.stamp
# ofxShapeBatchRenderer submodule, pinned to upstream v1.0 (2011) and compiled
# as-is. Its one modern-toolchain snag — bare `cerr`/`endl`, legal back when
# ofMain.h did `using namespace std;` — is handled by injecting a prelude header
# into that TU only (-include), so the checkout stays pristine.
OFSBR_SUB=vendor/addons/ofxShapeBatchRenderer
OFSBR_PRELUDE=src/port/sbr_std_compat.h

# --- source list ------------------------------------------------------------

GAME_TUS="deviceclass enemyclass gameclass gameclass_generatewave gameclass_drawgui_shapes gameclass_drawgui_text graphicsclass graphicsclass_initgfx helpclass superhex_gamelogic superhex_gameinput \
          highscoreclass musicclass scoreclass superhex"

# OF core minus video/ (gstreamer 0.10 API) and communication/ (serial), and
# minus the non-desktop / other-backend TUs (Qt/DirectShow/RtAudio/Fmod/
# Quicktime/EGL/MediaFoundation/Xml). The GLFW window IS compiled — it is OF's
# stock desktop backend, driven from src/port/main.cpp.
OF_SRCS=$(find "$OF/3d" "$OF/app" "$OF/events" "$OF/gl" "$OF/graphics" \
               "$OF/math" "$OF/sound" "$OF/types" "$OF/utils" \
               -name '*.cpp' ! -name 'ofQt*' ! -name 'ofDirectShow*' \
               ! -name 'ofRtAudio*' ! -name 'ofFmod*' ! -name 'ofQuicktime*' \
               ! -name 'ofAppEGLWindow*' \
               ! -name 'ofXml*' ! -name 'ofMediaFoundation*' ! -name 'ofSoundStream*' | LC_ALL=C sort)

# C++ translation units (the `cxx` rule).
CXX_SRCS="$OF_SRCS"
for tu in $GAME_TUS; do CXX_SRCS="src/game/$tu.cpp $CXX_SRCS"; done
CXX_SRCS="$CXX_SRCS
 $OFSUB/addons/ofxXmlSettings/src/ofxXmlSettings.cpp
 $OFSUB/addons/ofxXmlSettings/libs/tinyxml.cpp
 $OFSUB/addons/ofxXmlSettings/libs/tinyxmlerror.cpp
 $OFSUB/addons/ofxXmlSettings/libs/tinyxmlparser.cpp
 src/port/main.cpp
 vendor/addons/ofxShapeBatchRenderer/ofxShapeBatchRenderer.cpp
 src/port/getUserDir.cpp
 $OF/video/ofGstUtils.cpp"

# C translation units (the `cc` rule): kiss_fft + the tess2 tessellator, plus
# the FreeImage mock. FreeImage is only reached by ofImage (image loading /
# window icon); the game renders GL primitives + freetype text and never loads
# an image at runtime (precache is scope-cut), so we compile no-op FreeImage_*
# stubs instead of linking the 6.7 MB library — matching the shipped game, whose
# ldd pulls no image library at all.
CC_SRCS="$OFROOT/libs/kiss/src/kiss_fft.c $OFROOT/libs/kiss/src/kiss_fftr.c \
 src/port/freeimage_stubs.c"
for c in "$OFROOT"/libs/tess2/Sources/*.c; do CC_SRCS="$CC_SRCS $c"; done

# --- flags ------------------------------------------------------------------
#
# Modern std::string ABI (host default, SSO/32-byte): the game classes are now
#   fully by-member with no raw-offset code assuming the old 8-byte COW string,
#   so the whole tree (game + OF-from-source) uses the modern ABI.
# -fno-strict-aliasing was DROPPED from the desktop cxxflags: the whole tree
#   builds + passes the golden gate (13/13) as strict-aliasing at -O1. Caveat:
#   ~67 self-relative type puns remain (3 char-buffer _tail views + 64 member/pad
#   casts) — defined at -O1 but technically UB, so clean them (memcpy / __may_alias__)
#   before enabling -O2 or UBSAN. The PLAYDATE build keeps -fno-strict-aliasing:
#   it compiles at -O3, where the aliasing optimiser is aggressive enough for
#   those puns to actually miscompile (PD_GAME_CXXFLAGS below).
# The four -DJPEG_* defines that used to live here are gone. They existed because
# the old vendored FreeImage 3.15.3 header predates JPEG_GREYSCALE, which
# ofImage.cpp references — so the build invented one. The invented value (0x0001)
# was wrong twice over: it is JPEG_FAST's bit, and upstream's JPEG_GREYSCALE is
# 0x0010. -DJPEG_ACCURATE=0 likewise overrode the real 0x0002 with a no-op.
# vendor/freeimage is now the submodule apothecary itself uses (3.19.11), which
# defines all four correctly, so the overrides are not just redundant but
# actively wrong — GCC reported them as macro redefinitions.
DEFS="-DOF_SOUND_PLAYER_OPENAL"

# Warnings. The global cxxflags keep -w because we compile openFrameworks from
# source and its headers alone emit hundreds of -Wunused-parameter /
# -Wdeprecated-copy; drowning our own code in that is why -w was there.
# Instead WARN is attached per-edge to OUR translation units only (src/game,
# playdate/shim) — see the cxx loops below.
#
# WARN_ERR: classes that are always a real bug in this tree and currently sit
#   at zero, so they are hard errors — a decompiled port must never silently
#   grow a missing return or a use-before-init.
# WARN_ON:  classes that carry real signal but are judgement calls; warn only.
# Deliberately NOT enabled: -Wunused-parameter (the Ghidra `param_N` signatures
#   legitimately ignore arguments) and -Wdeprecated-declarations (13 hits, all
#   upstream OF API churn we track separately, not defects here).
WARN_ERR="-Werror=return-type -Werror=uninitialized -Werror=parentheses \
-Werror=sequence-point -Werror=address -Werror=nonnull \
-Werror=sizeof-pointer-memaccess -Werror=memset-transposed-args \
-Werror=logical-not-parentheses -Werror=bool-compare -Werror=tautological-compare \
-Werror=array-bounds -Werror=dangling-else -Werror=format"
WARN_ON="-Wreorder -Wunused-variable -Wunused-but-set-variable \
-Wmisleading-indentation -Wswitch"
WARN="$WARN_ERR $WARN_ON"

# freetype headers come from the system (-lfreetype is the system lib; the
# matching freetype2 headers are added via pkg-config in HOST_PKGCFG below). The
# FreeImage header comes from the vendor/freeimage clone (Source/). glm, utf8,
# json, pugixml are header-only deps the OF repo does not itself commit, kept
# vendored under vendor/of_core/libs.
OF_INC="-Isrc/game -I$OF -I$OF/3d -I$OF/app -I$OF/communication -I$OF/events \
 -I$OF/gl -I$OF/graphics -I$OF/math -I$OF/sound -I$OF/types -I$OF/utils \
 -I$OF/video -Ivendor/json/single_include -Ivendor/utfcpp/source -Ivendor/pugixml/src \
 -Ivendor/freeimage/Source -I$OFROOT/libs/kiss/include \
 -I$OFROOT/libs/kiss/src -I$OFROOT/libs/tess2/include \
 -I$OFSUB/addons/ofxXmlSettings/src -I$OFSUB/addons/ofxXmlSettings/libs \
 -Ivendor/addons/ofxShapeBatchRenderer"

C_INC="-I$OFROOT/libs/kiss/include -I$OFROOT/libs/kiss/src \
 -Ivendor/freeimage/Source -I$OFROOT/libs/tess2/include \
 -I$OFROOT/libs/tess2/Sources"

# cairo + gstreamer headers come from the HOST (ofMain.h pulls video headers);
# gstreamer is header-only here (the video/ .cpp TUs are not compiled).
HOST_PKGCFG=$(pkg-config --cflags freetype2 cairo gstreamer-1.0 gstreamer-app-1.0 \
              gstreamer-video-1.0 2>/dev/null || pkg-config --cflags freetype2 cairo)

# Poco is gone: it was OF 0.7's file/thread/time + HTTP/leaderboard path. The
# networking is removed and modern OF uses std::filesystem/std::thread, so no
# Poco is built or linked. FreeImage is NOT linked either — it is mocked
# (src/port/freeimage_stubs.c, compiled above), so there is no image library.
SYSLIBS="-lGL -lGLU -lGLEW -lopenal -lsndfile -lcairo \
 -lfreetype -lfontconfig -lglfw -lX11 -lXrandr -lXi -lXcursor -lXinerama \
 -luriparser -lcurl -lssl -lcrypto $(pkg-config --libs gstreamer-1.0 gstreamer-app-1.0 gstreamer-video-1.0) \
 -lpthread -ldl -lm"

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
# no arm-none-eabi cross toolchain -> the sim rules are emitted but the device
# build and the `pdx` target are skipped.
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
# dist/paperhexagon bit-identical to before the Playdate guards existed.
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
 -Wl,-Map=obj-pd-device/pdex.map,--cref,--gc-sections,--no-warn-mismatch,--emit-relocs,--no-warn-rwx-segments"
# The two Playdate-only TUs (mini-oF shim + driver); the 15 game TUs are GAME_TUS.
PD_EXTRA_TUS="$PD_SRC/main_pd.cpp $PD_SHIM/pdof.cpp"

# --- emit build.ninja -------------------------------------------------------
mkdir -p obj dist .ninja
[ "$PD_HAVE_SDK" = 1 ] && mkdir -p obj-pd-sim
[ "$PD_HAVE_SDK" = 1 ] && [ "$PD_HAVE_ARM" = 1 ] && mkdir -p obj-pd-device
{
  printf '# GENERATED by gen_ninja.sh — do not edit; edit the generator.\n'
  printf '# Run from this directory:  ninja        (-> dist/paperhexagon)\n'
  printf 'ninja_required_version = 1.10\n'
  printf 'builddir = .ninja\n\n'

  printf 'warnflags = %s\n' "$WARN"
  printf 'cxxflags = -O1 -g -w -std=gnu++17 %s %s %s %s\n' \
         "$SAN" "$DEFS" "$OF_INC" "$HOST_PKGCFG"
  printf 'cflags = -O1 -g -w %s %s\n\n' "$SAN" "$C_INC"

  # Compile rules with gcc-style depfiles: precise incremental rebuilds on any
  # header edit.
  printf 'rule cxx\n  command = g++ -MMD -MF $out.d $cxxflags -c $in -o $out\n'
  printf '  description = CXX $in\n  depfile = $out.d\n  deps = gcc\n\n'
  printf 'rule cc\n  command = gcc -MMD -MF $out.d $cflags -c $in -o $out\n'
  printf '  description = CC $in\n  depfile = $out.d\n  deps = gcc\n\n'

  # Apply our local changes to a pinned submodule's working tree before anything
  # under it is compiled. Idempotent: it first `git checkout`s the submodule back
  # to its pinned pristine state, then re-applies the patch, so editing the .patch
  # reruns cleanly and re-touches the affected source (its mtime bump drives the
  # dependent object rebuild). The stamp is an order-only prerequisite of the
  # matching compile edges below.
  printf 'rule apply_patch\n'
  printf '  command = /bin/git -C $dir checkout -- . && /bin/git -C $dir apply --whitespace=nowarn "$$(pwd)/$patch" && touch $out\n'
  printf '  description = PATCH $dir ($patch)\n\n'
  printf 'build %s: apply_patch %s\n  dir = %s\n  patch = %s\n\n' "$OF_PATCH_STAMP" "$OF_PATCH" "$OFSUB" "$OF_PATCH"

  printf 'rule link\n  command = g++ %s %s -o $out $in %s\n' "$SAN" "$LDFLAGS" "$SYSLIBS"
  printf '  description = LINK $out\n\n'

  # Audio-asset guard. The copyrighted music + SFX are NOT distributed with the
  # source (see README "Audio assets"); they are loaded at runtime, so the
  # compiler never sees them. This makes a build with them absent fail early,
  # naming every missing file, instead of a silent "no sound" at play time.
  printf 'rule check_assets\n  command = tools/check_assets.sh $target && touch $out\n'
  printf '  description = CHECK-ASSETS $target\n  pool = console\n\n'
  # `.ninja/always` is an input-less phony: whatever lists it re-checks every build.
  printf 'build .ninja/always: phony\n'
  printf 'build .ninja/assets-desktop.stamp: check_assets .ninja/always\n  target = desktop\n\n'

  # Order-only dep on a patch stamp for sources inside a patched submodule, so the
  # patch is applied before they compile. Non-submodule TUs skip it.
  patchdep() { case "$1" in "$OFSUB"/*) echo " || $OF_PATCH_STAMP";; esac; }
  objs=''
  for src in $CXX_SRCS; do
    b=$(basename "$src" .cpp); obj="obj/$b.o"
    printf 'build %s: cxx %s%s\n' "$obj" "$src" "$(patchdep "$src")"
    # ofxShapeBatchRenderer v1.0 predates OF dropping `using namespace std;`
    # from its headers: give that TU (and only it) the compat prelude.
    # Our own TUs get $warnflags; vendored ones stay under the global -w.
    case "$src" in
      "$OFSBR_SUB"/*) printf '  cxxflags = $cxxflags -include %s\n' "$OFSBR_PRELUDE";;
      src/*|playdate/*) printf '  cxxflags = $cxxflags $warnflags\n';;
    esac
    objs="$objs $obj"
  done
  for src in $CC_SRCS; do
    b=$(basename "$src" .c); obj="obj/$b.o"
    printf 'build %s: cc %s%s\n' "$obj" "$src" "$(patchdep "$src")"
    objs="$objs $obj"
  done
  printf '\n'

  # Link edge: all objects -> executable (system libs come from the `link` rule).
  printf 'build dist/paperhexagon: link%s\n\n' "$objs"
  printf 'build port: phony dist/paperhexagon .ninja/assets-desktop.stamp\n'

  # --- Playdate rules + edges (only when the toolchains are present) ---------
  if [ "$PD_HAVE_SDK" = 1 ]; then
    printf '\n# ===== Playdate targets (SDK: %s) =====\n' "$PD_SDK"

    # Simulator (.so) + headless gate — need only the SDK, not the cross tools.
    # every TU in the Playdate builds is ours (shim + GAME_TUS), so the
    # warnings go straight into the flag set rather than per-edge.
    printf 'pd_simflags = %s %s %s\n' "$PD_GAME_CXXFLAGS" "$PD_SIM_FLAGS" "$WARN"
    printf 'rule cxx_pd_sim\n  command = g++ -MMD -MF $out.d -fPIC $pd_simflags -c $in -o $out\n'
    printf '  description = CXX(pd-sim) $in\n  depfile = $out.d\n  deps = gcc\n'
    printf 'rule link_pd_sim\n  command = g++ -shared -fPIC -o $out $in -lm\n'
    printf '  description = LINK(pd-sim) $out\n'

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
    printf 'build simulator: phony %s/pdex.so\n' "$PD_SOURCE"

    # Device (ARM) build + pdx packaging — need the arm-none-eabi cross toolchain.
    if [ "$PD_HAVE_ARM" = 1 ]; then
      printf 'pd_devflags = %s %s %s\n' "$PD_GAME_CXXFLAGS" "$PD_DEV_FLAGS" "$WARN"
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
      # setup.c (C): the SDK's own buildsupport/setup.c, unmodified — routes
      # newlib malloc to pd->realloc. Compiled straight from the SDK install
      # rather than a local fork (see playdate/src/pd_syscalls.c for why the
      # actual .bss-zeroing story lives entirely in postprocess_pd_device now).
      printf 'build obj-pd-device/setup.o: cc_pd_device %s/buildsupport/setup.c\n' "$PD_CAPI"
      dev_objs="$dev_objs obj-pd-device/setup.o"
      # pd_syscalls.c (C): the handful of newlib syscall stubs setup.c doesn't
      # provide — see that file's header comment for exactly why each is needed.
      printf 'build obj-pd-device/pd_syscalls.o: cc_pd_device %s/pd_syscalls.c\n' "$PD_SRC"
      dev_objs="$dev_objs obj-pd-device/pd_syscalls.o"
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
      printf 'build .ninja/assets-playdate.stamp: check_assets .ninja/always\n  target = playdate\n'
      printf 'build pdx: phony dist/Playagon.pdx .ninja/assets-playdate.stamp\n'
    else
      printf '# arm-none-eabi cross toolchain not found: device build + `pdx` target skipped.\n'
      printf '#   (`ninja simulator` still works with the SDK alone.)\n'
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
    echo "  Playdate: enabled (ninja pdx | simulator | device)"
  else
    echo "  Playdate: sim only — arm-none-eabi not found (ninja simulator; no pdx/device)" >&2
  fi
else
  echo "  Playdate: disabled — SDK not found at $PD_SDK (desktop targets only)" >&2
fi
