#!/usr/bin/env bash
# rmworktree.sh <name> — remove an experiment worktree (keeps the branch exp/<name>
# so its commits can still be merged). Add --branch to also delete the branch.
set -euo pipefail
cd "$(dirname "$0")/.."
NAME=${1:?usage: rmworktree.sh <name> [--branch]}
WT=$PWD/../wt/$NAME
# drop the symlinked deps first so nothing dereferences into the main checkout
rm -f "$WT/prebuilt" "$WT/vendor/freeimage" 2>/dev/null || true
git worktree remove --force "$WT" 2>/dev/null || rm -rf "$WT"
git worktree prune
[ "${2:-}" = "--branch" ] && git branch -D "exp/$NAME" 2>/dev/null || true
echo "removed $WT"
