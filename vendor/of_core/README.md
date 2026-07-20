# vendor/of_core — vendored C libraries

`of_core` holds the two third-party C libraries that openFrameworks bundles but
does not expose as a submodule-able upstream. They are OF-patched forks with no
clean upstream tag to pin against, so they are **vendored (copied)** here rather
than added as git submodules (unlike json / utfcpp / pugixml / ofxShapeBatchRenderer,
which are submodules — see the top-level README "Dependencies").

| library | path | licence | upstream |
| --- | --- | --- | --- |
| KISS FFT | `libs/kiss`  | BSD-3-Clause                      | https://github.com/mborgerding/kissfft |
| libtess2 | `libs/tess2` | SGI Free Software License B v2.0  | https://github.com/memononen/libtess2  |

Full licence text: [`libs/kiss/LICENSE`](libs/kiss/LICENSE) and
[`libs/tess2/LICENSE`](libs/tess2/LICENSE). Each library's source files also carry
the licence in their file headers.
