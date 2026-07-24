#!/usr/bin/env bash
# mkworktree.sh <name> — create a ready-to-build ISOLATED git worktree for a
# parallel experiment, on branch exp/<name>. Wires in the gitignored build deps
# (Poco static libs + FreeImage header) as symlinks to the main checkout, and
# seeds obj/ + .ninja/ as hardlinks so `ninja` in the worktree is incremental
# (only the edited TU rebuilds). Prints the worktree path.
#
#   tests/mkworktree.sh graphicsclass      # -> ../wt/graphicsclass  (branch exp/graphicsclass)
#   tests/rmworktree.sh graphicsclass      # tear down
set -euo pipefail
cd "$(dirname "$0")/.."                      # clean/ (main checkout)
MAIN=$PWD
NAME=${1:?usage: mkworktree.sh <name>}
WT=$MAIN/../wt/$NAME

[ -e "$WT" ] && { echo "exists: $WT"; exit 1; }
mkdir -p "$MAIN/../wt"
git worktree add -q -b "exp/$NAME" "$WT" HEAD

# gitignored deps -> symlink to the main checkout (read-only shared)
ln -s "$MAIN/prebuilt" "$WT/prebuilt"
ln -s "$MAIN/vendor/freeimage" "$WT/vendor/freeimage"
# seed build cache as REAL copies (separate inodes — a hardlink would let the
# worktree's rebuild corrupt main's objects in place). obj/ holds OF-core objects
# that must NOT be recompiled from scratch on a broken toolchain day; sharing them
# keeps worktree builds incremental (only the edited game TU + relink).
cp -r "$MAIN/obj"    "$WT/obj"
cp -r "$MAIN/.ninja" "$WT/.ninja"
cp "$MAIN/dist/paperhexagon" "$WT/dist/paperhexagon"
# make the cache newer than the just-checked-out sources so ninja stays incremental
find "$WT/obj" "$WT/.ninja" "$WT/dist/paperhexagon" -exec touch {} +

echo "$WT"
