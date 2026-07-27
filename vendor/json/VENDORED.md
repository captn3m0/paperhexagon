# json — vendored copy

Not a git submodule: only the subtree this build actually compiles against is
kept here, so a plain `git clone` is enough to build. Provenance:

| | |
| --- | --- |
| upstream | <https://github.com/nlohmann/json> |
| version | `v3.11.3` |
| commit | `9cca280a4d0ccf0c08f47a99aa71d1b0e52f8d03` |
| licence | MIT — see [`LICENSE.MIT`](LICENSE.MIT), reproduced verbatim |
| vendored | `single_include/` only (rest of the upstream tree omitted) |

Unmodified. To update: copy `single_include/` and the licence file from a fresh checkout of
the tag above, then bump the version/commit in this table.
