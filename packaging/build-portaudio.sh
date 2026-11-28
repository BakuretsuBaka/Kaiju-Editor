#!/bin/bash
# macOS only: builds PortAudio (MIT) for the app's minimum system version into the folder given as $1.
set -euo pipefail
PREFIX=$(mkdir -p "$1" && cd "$1" && pwd)
ARCHIVE=pa_stable_v190700_20210406.tgz
WORK=$(mktemp -d)
cd "$WORK"
curl -sSfL "https://files.portaudio.com/archives/$ARCHIVE" -o "$ARCHIVE"
echo "47efbf42c77c19a05d22e627d42873e991ec0c1357219c0d74ce6a2948cb2def  $ARCHIVE" | shasum -a 256 -c -
tar -xzf "$ARCHIVE"
cd portaudio
./configure --disable-mac-universal --prefix="$PREFIX" CFLAGS="-O2 -arch $(uname -m) -mmacosx-version-min=12.0" >/dev/null
make -j4 >/dev/null
make install >/dev/null
cp LICENSE.txt "$PREFIX/portaudio-LICENSE.txt"
