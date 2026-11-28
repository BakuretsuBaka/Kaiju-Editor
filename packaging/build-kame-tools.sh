#!/bin/bash
# Builds the theme exporter kame-tools (MIT) from a pinned commit into the folder given as $1.
set -euo pipefail
OUT=$(mkdir -p "$1" && cd "$1" && pwd)
COMMIT=a1fe47cc247973828b494bad940008527b6a0c96
WORK=$OUT/kame-tools-src
rm -rf "$WORK"
git clone -q https://gitlab.com/beelzy/kame-tools.git "$WORK"
cd "$WORK"
git checkout -q "$COMMIT"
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
$CXX obj/*.o $LINK -o "$OUT/kame-tools"
cp LICENSE.txt "$OUT/kame-tools-LICENSE.txt"
