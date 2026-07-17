#!/usr/bin/env bash
# pdcheck.sh — headless smoke gate for the Playdate simulator binary.
#
# Ported verbatim from the old playdate/Makefile `hostcheck` target (the merge
# into clean/'s ninja build retired that Makefile). Boots Source/pdex.so under
# the fake PlaydateAPI in tests/hostpd.c, drives a scripted run, and asserts the
# game actually PLAYS: the timer is ticking by frame 300 and a death is recorded.
#
# Run by `ninja pdcheck` (from clean/); also runnable directly. hostpd dlopens
# "Source/pdex.so" and reads "Source/data/*" by relative path, so we cd into
# playdate/ first — this works no matter where the caller invoked us from.
set -euo pipefail
cd "$(dirname "$0")/.."          # -> playdate/

log=$(./tests/hostpd -T -n 700 -p A@60 -p A@180 -p L@260:60 -p R@420:60 -e 0 2>&1 \
      | grep '\[state\]' || true)
printf '%s\n' "$log" | tail -3

if grep -qE 'f=300 .*time=[1-9][0-9]*' <<<"$log" && grep -qE 'dead=1' <<<"$log"; then
  echo "pdcheck OK (run ticked + death fired)"
else
  echo "pdcheck FAILED"; exit 1
fi
