# Super Hexagon — clean source port (Ninja build)

A self-contained, from-source build of the **Super Hexagon** built against OpenFrameworks 0.12.1-nightly.
It is not byte-identical to the original binary, but is behaviour-matching.

See <https://captnemo.in/superhexagon/> for the blog post.

## Quick start

```sh
cd clean
git submodule update --init          # ONE-TIME: fetch the pinned openFrameworks nightly
ninja                                # compile + link -> dist/superhexagon
cd dist
./superhexagon
```

`git submodule update --init` fetches `vendor/openFrameworks` (shallow + sparse,
~5 MB) at the pinned nightly commit; `ninja` then applies our one local OF change
(`patches/openframeworks.patch`) to it automatically and builds. `build.ninja` is
already generated and checked in, so you do **not** normally run `gen_ninja.sh`.
The binary must run from a directory that contains `data/`; `dist/` already holds
the font. The **music and sound assets are not distributed** with this source —
see [Audio assets](#audio-assets) below (the build fails early if they are absent).

### Playdate build

The same `ninja` graph also builds the **Playdate** port from the same
`src/game/*.cpp` (compiled against the mini-oF shim in `playdate/shim` instead
of openFrameworks — see `playdate/README.md`):

```sh
ninja pdx        # -> dist/Playagon.pdx  (sim pdex.so + ARM device pdex.elf, via pdc)
ninja pdcheck    # headless smoke gate for the sim binary (no GUI)
```

These targets are **opt-in**: a bare `ninja` builds only `dist/superhexagon`, and
`gen_ninja.sh` emits the Playdate rules only when the Playdate SDK (and, for the
device build, the `arm-none-eabi-*` cross toolchain) are present — so a
desktop-only checkout is unaffected. `-DPLAYAGON_PLAYDATE` is confined to the
Playdate compile edges, keeping `dist/superhexagon` unaffected by the Playdate port.

## Audio assets

Chipzel's amazing music is not distributed with this repo. Supply your own copies at these paths:

| build | music tracks | sound effects |
| --- | --- | --- |
| desktop  | `dist/data/music/music0.dat` … `music5.dat`             | `dist/data/sounds/*.ogg` |
| Playdate | `playdate/Source/data/music/music0.wav` … `music5.wav` | `playdate/Source/data/sounds/*.wav` |

- **Sound effects** (16 per build, same base names): `awesome begin die excellent
  gameover hexagon line menuchoose menuselect pentagon rankup square start
  superhexagon triangle wonderful`.
- **Formats.** Desktop tracks are the game's own `.dat` beat/stream container and
  desktop SFX are Ogg Vorbis; Playdate audio is 16-bit PCM WAV (`pdc` converts it
  to `.pda` when packaging the `.pdx`).

The build **checks for these files and fails early**, naming every one that is
missing — `tools/check_assets.sh`, wired into `ninja` (desktop) and `ninja pdx`
(Playdate) — so a build without them stops with a clear message instead of a
silent "no sound" at play time. The paths above are gitignored, so your local
copies never re-enter the repo.

## Requirements

**Build tools**

- `git` (for the openFrameworks submodule; the build re-applies our OF patch via `git`)
- `ninja` (≥ 1.10)
- `g++` / `gcc` with C++17 support (any modern GCC or Clang)
- `pkg-config`

The linker is GNU `bfd` (the default). It is pinned in `gen_ninja.sh`
(`-fuse-ld=bfd`) because `mold`/`gold` mis-order the static initialisers on the
current GCC and crash before `main`; `lld` also works if you prefer it.

**Host development libraries.** These are the game's system-level dependencies —
link inputs plus the headers `ofMain.h` pulls in. The list below is exactly the
binary's `DT_NEEDED` set (`objdump -p dist/superhexagon | grep NEEDED`, or
`ldd dist/superhexagon`); each row names the Arch package that provides it.

| purpose | libraries (Arch package) |
| --- | --- |
| OpenGL + loader | `libGL`, `libGLU` (`mesa`, `glu`) · `libGLEW` (`glew`) |
| windowing (GLFW → X11) | `libglfw` (`glfw`) · `libX11` `libXrandr` `libXi` `libXcursor` `libXinerama` |
| audio | `libopenal` (`openal`) · `libsndfile` |
| text / vector | `libcairo` · `libfreetype` (`freetype2`) · `libfontconfig` |
| URL loader (OF `ofURLFileLoader`) | `libcurl` · `libssl` `libcrypto` (`openssl`) · `liburiparser` |
| video (linked by OF core) | `libgstreamer-1.0` `-base` `-app` `-video` (`gstreamer`, `gst-plugins-base`) |
| math (headers only) | `glm` (system, `/usr/include/glm`) |

`libpthread`, `libdl`, `libm`, `libstdc++`, `libgcc_s` come with the toolchain /
glibc; `libglib-2.0` / `libgobject-2.0` arrive transitively with gstreamer and
cairo. Build-time header lookups go through `pkg-config` (`freetype2`, `cairo`,
`gstreamer-1.0`/`-app`/`-video`).

On Arch, one line installs the build tools and every library above:

```sh
pacman -S git ninja base-devel pkgconf \
  mesa glu glew glfw glm \
  openal libsndfile cairo freetype2 fontconfig \
  curl openssl uriparser \
  libx11 libxrandr libxi libxcursor libxinerama \
  gstreamer gst-plugins-base
```

gstreamer **is** linked (OF's core references it) even though the game compiles
no `video/*.cpp` and grabs no video — its four `libgst*` objects show up in
`ldd`. `libportaudio` is **not** used: sound goes through OpenAL
(`-DOF_SOUND_PLAYER_OPENAL`), so portaudio was dropped with the OF-nightly upgrade.

## Provenance

Reconstructed from the **GOG Linux build of Super Hexagon** (Terry Cavanagh),
originally built with GCC 4.7.2 against a private openFrameworks 0.7.x fork and
packaged by flibitijibibo. This port recompiles the decompiled game against
**stock openFrameworks (nightly)** on a modern host toolchain, with FreeImage
mocked and networking removed. See the `decomp/` project (`README.md`, `PLAN.md`,
`NEXT.md`, `PORT.md`, `DELINK.md`) for the full decompilation history and
methodology.
