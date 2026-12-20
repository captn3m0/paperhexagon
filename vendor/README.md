# vendor/ — third-party code

Everything the build compiles or includes that this project did not write. Two
kinds live here, and the difference is deliberate:

- **submodule** — fetched by `git submodule update --init`. Used where the
  dependency is large, or where redistributing the source is better avoided.
- **vendored** — a subtree committed directly into this repo, so a plain
  `git clone` builds with no submodule step. Used for the small header-only
  deps, where a whole submodule is disproportionate. Each carries its upstream
  licence verbatim plus a `VENDORED.md` recording the exact upstream commit.

Nothing here is modified, with one deliberate exception (the openFrameworks
patch, applied to the submodule worktree at build time — see
`patches/openframeworks.patch` and HACKING.md).

| path | kind | upstream | version | licence | licence text |
| --- | --- | --- | --- | --- | --- |
| `openFrameworks/` | submodule | [openframeworks/openFrameworks](https://github.com/openframeworks/openFrameworks) | nightly `a17d468` | MIT | `LICENSE.md` |
| `freeimage/` | submodule | [danoli3/FreeImage](https://github.com/danoli3/FreeImage) | `3.19.11` (`625117b`) | FreeImage Public License 1.0 / GPLv2 / GPLv3 | `license-fi.txt`, `license-gplv2.txt`, `license-gplv3.txt` |
| `addons/ofxShapeBatchRenderer/` | submodule | [danoli3/ofxShapeBatchRenderer](https://github.com/danoli3/ofxShapeBatchRenderer) | `71c2144` (master; originally v1.0, 2011, Zach Gage) | MIT | in the source file headers (upstream ships no separate file) |
| `json/` | vendored | [nlohmann/json](https://github.com/nlohmann/json) | `v3.12.0` | MIT | `LICENSE.MIT` |
| `pugixml/` | vendored | [zeux/pugixml](https://github.com/zeux/pugixml) | `v1.16` | MIT | `LICENSE.md` |
| `utfcpp/` | vendored | [nemtrif/utfcpp](https://github.com/nemtrif/utfcpp) | `v5.0.1` | Boost Software License 1.0 | `LICENSE` |
| `of_core/libs/kiss/` | vendored | KISS FFT (OF-patched fork) | — | BSD-3-Clause | `LICENSE` |
| `of_core/libs/tess2/` | vendored | [memononen/libtess2](https://github.com/memononen/libtess2) (OF-patched fork) | — | SGI-B-2.0 | `LICENSE` |

## Notes

**FreeImage is header-only here and is *not* linked.** Only
`Source/FreeImage.h` is used; `src/port/freeimage_stubs.c` supplies no-op
`FreeImage_*` symbols, because the game loads no images at runtime. That is why
the GPL/FIPL licensing of the FreeImage *implementation* does not reach the
binary — and why it stays a submodule rather than being vendored.

**Why `danoli3/FreeImage`.** FreeImage has no upstream git repository at all
(its SourceForge project exposes only CVS and SVN), and openFrameworks ships no
copy of the header — it pulls FreeImage as a prebuilt release artifact. This
fork is the source openFrameworks' own `apothecary` builds from, pinned to the
same tag, so the header matches what OF is built against.

**Updating a vendored dep:** copy the subtree named in its `VENDORED.md` plus
the licence file from a fresh checkout of the new tag, then bump the version and
commit in that table. Do not edit the files in place.
