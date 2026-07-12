#!/usr/bin/env bash
# build_poco.sh — build Poco 1.4.3p1 Foundation + Net from vendored source.
#
# This is the ONE prerequisite step before `ninja`. It compiles the exact Poco
# version that ships with openFrameworks 0.7.x (POCO_VERSION 0x01040300) from the
# source vendored in vendor/poco/, and installs two static archives:
#
#   prebuilt/poco/lib/libPocoFoundation.a   (file/thread/time/exception — used at runtime)
#   prebuilt/poco/lib/libPocoNet.a          (HTTP — only on the scope-cut network path)
#
# Poco's build is a ./configure && make (it drives its own bundled pcre/zlib and
# the module include graph), which is exactly the kind of thing that does NOT
# belong in a Ninja graph — so it lives here, run once. Its output is a link
# input to build.ninja.
#
# Why from source (not the .a bundled in the OF tree): the OF tree's Poco .a are
# 2012 pre-C++11-ABI builds with old-model TLS; they crash the linked binary
# before main and their std::string symbols don't resolve against our objects.
#
# ABI: modern (default _GLIBCXX_USE_CXX11_ABI=1) to match build.ninja's game/OF
# objects. The game classes are now fully by-member (no raw-offset code assuming
# the old 8-byte COW std::string), so the whole tree uses the modern ABI.
# -std=gnu++03: Poco 1.4 uses dynamic exception specs (throw(...)), removed in
# C++17; the CXX11 std::string ABI is independent of the -std level.
set -euo pipefail
cd "$(dirname "$0")"

POCO=vendor/poco
OUT=$PWD/prebuilt/poco
JOBS=${JOBS:-$(nproc)}

# Only Foundation + Net are needed (Util/XML/Data/Crypto/… are unused: OF 0.7.1
# does XML via tinyxml, and the game uses no Poco::Util/XML symbols).
( cd "$POCO"
  ./configure --no-tests --no-samples --static \
      --omit=Data,Crypto,NetSSL_OpenSSL,Zip,PageCompiler,Util,XML \
      --prefix="$OUT" >/dev/null
  make -s -j"$JOBS" libexecs \
      CXXFLAGS="-std=gnu++03 -O2 -w -fpermissive -DHAVE_MEMMOVE" \
      CFLAGS="-std=gnu89 -O2 -w -DHAVE_MEMMOVE"
)

mkdir -p "$OUT/lib"
cp "$POCO"/lib/Linux/x86_64/libPocoFoundation.a "$OUT/lib/"
cp "$POCO"/lib/Linux/x86_64/libPocoNet.a        "$OUT/lib/"

# Drop the debug (…d.a) variants and the in-place object tree — keep the source
# checkout lean. (Re-running this script recompiles from source as needed.)
rm -f "$POCO"/lib/Linux/x86_64/libPoco*d.a
rm -rf "$POCO"/Foundation/obj "$POCO"/Net/obj "$POCO"/Foundation/.dep "$POCO"/Net/.dep

echo "installed:"
ls -l "$OUT/lib"
