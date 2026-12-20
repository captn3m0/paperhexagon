# json — vendored copy

Not a git submodule: only the subtree this build actually compiles against is
kept here, so a plain `git clone` is enough to build. Provenance:

| | |
| --- | --- |
| upstream | <https://github.com/nlohmann/json> |
| version | `v3.12.0` |
| commit | `55f93686c01528224f448c19128836e7df245f72` |
| licence | MIT — see [`LICENSE.MIT`](LICENSE.MIT), reproduced verbatim |
| vendored | `single_include/` only (rest of the upstream tree omitted) |

Unmodified. To update: copy `single_include/` and the licence file from a fresh checkout of
the tag above, then bump the version/commit in this table.
