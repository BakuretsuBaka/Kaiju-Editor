#!/bin/bash
# Builds the theme exporter kame-tools (MIT) from a pinned commit into the folder given as $1.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
OUT=$(mkdir -p "$1" && cd "$1" && pwd)
COMMIT=a1fe47cc247973828b494bad940008527b6a0c96
WORK=$OUT/kame-tools-src
rm -rf "$WORK"
git -c core.autocrlf=false clone -q https://gitlab.com/beelzy/kame-tools.git "$WORK"
cd "$WORK"
git checkout -q "$COMMIT"
# Unpacking themes from the web must not trust the file: see the patch for details.
git apply "$HERE/kame-tools/hardening.patch"
# kame-tools bundles stb_image 2.25 (2020); 2.30 (nothings/stb 013ac3be) fixes known decoding bugs.
cp "$HERE/kame-tools/stb_image.h" source/pc/stb_image.h
IFS=. read -r MAJOR MINOR MICRO <<<"$(git describe --tags --abbrev=0 | tr -d v)"

# The sources are compiled directly: upstream's Makefile does not know every platform built here.
case "$(uname -s)" in
    Darwin) CC=clang; CXX=clang++; LINK="" ;;
    MINGW*|MSYS*) CC=${CC:-cc}; CXX=${CXX:-c++}; LINK="-static" ;;
    *) CC=gcc; CXX=g++; LINK="" ;;
esac
FLAGS="-O2 -Wno-unused-function -DVERSION_MAJOR=${MAJOR:-0} -DVERSION_MINOR=${MINOR:-0} -DVERSION_MICRO=${MICRO:-0} -Iinclude"
for dir in $(find source -type d); do FLAGS="$FLAGS -I$dir"; done
mkdir -p obj
for file in $(find source -name '*.c' -o -name '*.cpp'); do
    object=obj/$(echo "$file" | tr / _).o
    case "$file" in
        *.c) $CC $FLAGS -w -c "$file" -o "$object" ;;
        *) $CXX $FLAGS -w -c "$file" -o "$object" ;;
    esac
done
# On Windows the tool would otherwise fail to open files whose path has characters outside
# the system's code page ("can't fopen"). This manifest makes it use UTF-8.
case "$(uname -s)" in
    MINGW*|MSYS*)
        cat > utf8.manifest <<'MANIFEST'
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
  <application xmlns="urn:schemas-microsoft-com:asm.v3">
    <windowsSettings>
      <activeCodePage xmlns="http://schemas.microsoft.com/SMI/2019/WindowsSettings">UTF-8</activeCodePage>
    </windowsSettings>
  </application>
</assembly>
MANIFEST
        echo '1 24 "utf8.manifest"' > utf8.rc
        windres utf8.rc -O coff -o obj/utf8.res.o
        ;;
esac
$CXX obj/*.o $LINK -o "$OUT/kame-tools"
cp LICENSE.txt "$OUT/kame-tools-LICENSE.txt"
