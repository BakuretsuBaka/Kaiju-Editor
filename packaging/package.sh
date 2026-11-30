#!/bin/bash
# Builds Kaiju Editor for the current system and writes the download files to dist/.
#   packaging/package.sh <version>
# QMAKE      path of qmake (default: qmake6 or qmake on PATH)
# DEPS       folder holding kame-tools (and on macOS PortAudio); built there if missing
# QMAKE_ARGS extra qmake arguments
set -euo pipefail
VERSION=$1
ROOT=$(cd "$(dirname "$0")/.." && pwd)
QMAKE=${QMAKE:-$(command -v qmake6 || command -v qmake)}
DEPS=${DEPS:-$ROOT/build-deps}
BUILD=${BUILD:-$ROOT/build-release}
DIST=$ROOT/dist
mkdir -p "$DEPS" "$DIST"
rm -rf "$BUILD" && mkdir -p "$BUILD"
JOBS=$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 4)
ARCH=$(uname -m)
case "$ARCH" in aarch64|arm64) ARCH=arm64 ;; esac

[ -x "$DEPS/kame-tools" ] || [ -x "$DEPS/kame-tools.exe" ] || bash "$ROOT/packaging/build-kame-tools.sh" "$DEPS"

licenses() {
    mkdir -p "$1"
    cp "$ROOT/LICENSE.txt" "$1/Kaiju-Editor-LICENSE.txt"
    cp "$DEPS/kame-tools-LICENSE.txt" "$1/"
    cp "$ROOT/packaging/THIRD-PARTY.txt" "$1/"
}

case "$(uname -s)" in
Darwin)
    export MACOSX_DEPLOYMENT_TARGET=12.0
    [ -f "$DEPS/lib/libportaudio.a" ] || bash "$ROOT/packaging/build-portaudio.sh" "$DEPS"
    cd "$BUILD"
    # Keep local folder names out of the program.
    MAP="-ffile-prefix-map=$ROOT=. -ffile-prefix-map=$DEPS=deps"
    "$QMAKE" "$ROOT/kaiju-editor.pro" CONFIG+=release CONFIG+=sdk_no_version_check LIBS+=-L"$DEPS/lib" INCLUDEPATH+="$DEPS/include" \
        QMAKE_CXXFLAGS+="$MAP" QMAKE_CFLAGS+="$MAP" ${QMAKE_ARGS:-}
    # Newer Apple SDKs dropped the AGL framework that Qt still lists.
    [ -d "$(xcrun --sdk macosx --show-sdk-path)/System/Library/Frameworks/AGL.framework" ] || sed -i '' 's/-framework AGL//g' Makefile
    make -j"$JOBS"
    APP="$BUILD/Kaiju Editor.app"
    mv build/kaiju-editor.app "$APP"
    cp "$DEPS/kame-tools" "$APP/Contents/MacOS/"
    licenses "$APP/Contents/Resources/licenses"
    "$(dirname "$QMAKE")/macdeployqt" "$APP" -executable="$APP/Contents/MacOS/kame-tools"
    # Drop search paths that point at the build machine, and debug symbol names.
    find "$APP/Contents/MacOS" "$APP/Contents/Frameworks" "$APP/Contents/PlugIns" -type f | while read -r file; do
        file "$file" | grep -q Mach-O || continue
        otool -l "$file" | awk '/LC_RPATH/ {r=1} r && $1=="path" {print $2; r=0}' | sort -u | while read -r path; do
            case "$path" in /*) install_name_tool -delete_rpath "$path" "$file" 2>/dev/null || true ;; esac
        done
    done
    strip -S -x "$APP/Contents/MacOS/kaiju-editor" "$APP/Contents/MacOS/kame-tools" "$APP/Contents/Frameworks/"libportaudio*.dylib 2>/dev/null || true
    codesign --force --deep --sign - "$APP"
    codesign --verify --deep --strict "$APP"
    STAGE=$BUILD/dmg
    mkdir -p "$STAGE"
    cp -R "$APP" "$STAGE/"
    ln -s /Applications "$STAGE/Applications"
    rm -f "$DIST/Kaiju-Editor-$VERSION-macOS-$ARCH.dmg"
    # On build servers hdiutil now and then finds the volume busy, so it gets a few tries.
    for attempt in 1 2 3 4 5; do
        hdiutil create -quiet -volname "Kaiju Editor" -srcfolder "$STAGE" -fs HFS+ -format UDZO "$DIST/Kaiju-Editor-$VERSION-macOS-$ARCH.dmg" && break
        [ "$attempt" -lt 5 ] || { echo "error: the disk image could not be created"; exit 1; }
        sleep 15
    done
    ;;
Linux)
    cd "$BUILD"
    "$QMAKE" "$ROOT/kaiju-editor.pro" CONFIG+=release ${QMAKE_ARGS:-}
    make -j"$JOBS"
    QTDIR=$("$QMAKE" -query QT_INSTALL_PREFIX)
    NAME=Kaiju-Editor-$VERSION-linux-$ARCH
    OUT=$BUILD/$NAME
    mkdir -p "$OUT/bin" "$OUT/lib" "$OUT/plugins"
    cp build/kaiju-editor "$DEPS/kame-tools" "$OUT/bin/"
    for plugin in platforms imageformats tls xcbglintegrations platforminputcontexts platformthemes wayland-shell-integration wayland-graphics-integration-client wayland-decoration-client; do
        [ -d "$QTDIR/plugins/$plugin" ] && cp -R "$QTDIR/plugins/$plugin" "$OUT/plugins/"
    done
    # Qt and PortAudio travel with the app; the C library, graphics and sound drivers come from the system.
    { echo "$OUT/bin/kaiju-editor"; find "$OUT/plugins" -name '*.so'; } | while read -r file; do
        LD_LIBRARY_PATH="$QTDIR/lib" ldd "$file" | awk '$3 ~ /^\// {print $3}'
    done | sort -u | while read -r lib; do
        case "$lib" in
            "$QTDIR"/*|*/libportaudio*|*/libjack*|*/libxcb-*|*/libxkbcommon*) cp -L "$lib" "$OUT/lib/" ;;
        esac
    done
    printf '[Paths]\nPrefix = ..\n' > "$OUT/bin/qt.conf"
    cat > "$OUT/kaiju-editor" <<'LAUNCH'
#!/bin/sh
here=$(dirname "$(readlink -f "$0")")
LD_LIBRARY_PATH="$here/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" exec "$here/bin/kaiju-editor" "$@"
LAUNCH
    chmod +x "$OUT/kaiju-editor"
    cp "$ROOT/kaiju-editor.desktop" "$ROOT/resources/icons/icon-256x256.png" "$OUT/"
    licenses "$OUT/licenses"
    strip "$OUT/bin/kaiju-editor" "$OUT/bin/kame-tools"
    tar -C "$BUILD" -czf "$DIST/$NAME.tar.gz" "$NAME"
    ;;
MINGW*|MSYS*)
    case "${MSYSTEM:-}" in CLANGARM64) ARCH=arm64 ;; *) ARCH=x86_64 ;; esac
    cd "$BUILD"
    "$QMAKE" "$(cygpath -m "$ROOT")/kaiju-editor.pro" CONFIG+=release CONFIG-=debug_and_release ${QMAKE_ARGS:-}
    echo "== compiling"
    mingw32-make -j"$JOBS"
    NAME=Kaiju-Editor-$VERSION-windows-$ARCH
    OUT=$BUILD/$NAME
    mkdir -p "$OUT"
    cp build/kaiju-editor.exe "$DEPS/kame-tools.exe" "$OUT/"
    # These tools have been seen to hang on build servers, so each has a time limit and a few
    # tries, and says what failed.
    limited() {
        local attempt
        for attempt in 1 2 3; do
            timeout -k 10 180 "$@" && return 0
            [ $? = 124 ] || return 1
            echo "error: timed out (attempt $attempt): $1" >&2
        done
        return 1
    }
    echo "== windeployqt"
    limited "$(command -v windeployqt6 || command -v windeployqt)" --release --no-translations "$OUT/kaiju-editor.exe"
    # windeployqt copies Qt itself; add the other libraries from the toolchain until nothing is missing.
    # ldd runs each file to find its libraries, so it is asked about one file at a time.
    echo "== collecting libraries"
    # Each file is asked once: later passes only look at the libraries the earlier ones added.
    declare -A scanned=()
    while :; do
        added=0
        while IFS= read -r file; do
            [ -z "${scanned[$file]:-}" ] || continue
            scanned[$file]=1
            echo "ldd $(basename "$file")"
            found=
            for attempt in 1 2 3; do
                if found=$(timeout -k 5 60 ldd "$file" 2>/dev/null); then break; fi
                # Giving up quietly would leave a library out of the package.
                [ "$attempt" -lt 3 ] || { echo "error: ldd failed for $(basename "$file")"; exit 1; }
            done
            for dll in $(echo "$found" | awk '{print $3}' | grep -i "^$MINGW_PREFIX/" || true); do
                [ -f "$OUT/$(basename "$dll")" ] || { cp "$dll" "$OUT/"; added=1; }
            done
        done < <(find "$OUT" -name '*.exe' -o -name '*.dll')
        [ "$added" = 1 ] || break
    done
    echo "== portable zip"
    licenses "$OUT/licenses"
    (cd "$BUILD" && zip -qr "$DIST/$NAME-portable.zip" "$NAME")
    echo "== installer"
    ISCC="/c/Program Files (x86)/Inno Setup 6/ISCC.exe"
    MSYS2_ARG_CONV_EXCL='*' limited "$ISCC" /Q "/DVersion=$VERSION" "/DArch=$ARCH" "/DSource=$(cygpath -w "$OUT")" "/DOutput=$(cygpath -w "$DIST")" "$(cygpath -w "$ROOT/packaging/windows.iss")"
    ;;
*)
    echo "Unsupported system"; exit 1 ;;
esac
ls -l "$DIST"
