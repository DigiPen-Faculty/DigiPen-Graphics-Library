#!/bin/bash
#--------------------------------------------------------------------------------------------------
# Builds the macOS release of DGL (Apple silicon only): build/package/DGL-macOS.zip
#
# Needs the same setup as the CMake build, see README.md. Run it with: ./package_macos.sh
#--------------------------------------------------------------------------------------------------

set -euo pipefail
cd "$(dirname "$0")"

if [[ "$(uname -sm)" != "Darwin arm64" ]]; then
    echo "error: this must be run on a Mac with Apple silicon" >&2
    exit 1
fi
if [[ -z "${VCPKG_ROOT:-}" ]]; then
    echo "error: set the VCPKG_ROOT environment variable to your vcpkg folder" >&2
    exit 1
fi

OUT="$PWD/build/package"
LIB="$OUT/DGL/lib/macos"
rm -rf "$OUT/DGL" "$OUT/DGL-macOS.zip"

for CONFIG in Release Debug; do
    cmake -S . -B "$OUT/$CONFIG" -DCMAKE_BUILD_TYPE=$CONFIG -DCMAKE_OSX_ARCHITECTURES=arm64
    cmake --build "$OUT/$CONFIG" --config $CONFIG --target DGL --parallel
    cmake --install "$OUT/$CONFIG" --config $CONFIG --prefix "$OUT/DGL"
done

# Make sure the libraries will work on other computers
for FILE in "$LIB/libDGL.dylib" "$LIB/libDGL_d.dylib"; do
    codesign --verify "$FILE"
    PATHS="$(otool -l "$FILE" | awk '/LC_RPATH/ { found = 1 } found && $1 == "path" { print $2; found = 0 }')"
    if [[ "$PATHS" != $'@loader_path\n/usr/local/lib' ]]; then
        echo "error: $FILE has unexpected library search paths:" >&2
        echo "$PATHS" >&2
        exit 1
    fi
    # Everything except DGL itself and Vulkan should be part of macOS
    OTHER="$(otool -L "$FILE" | tail -n +2 | awk '{ print $1 }' |
        grep -vE '^(/usr/lib/|/System/Library/|@rpath/libDGL(_d)?\.dylib$|@rpath/libvulkan\.1\.dylib$)' || true)"
    if [[ -n "$OTHER" ]]; then
        echo "error: $FILE needs libraries that aren't in the package:" >&2
        echo "$OTHER" >&2
        exit 1
    fi
done

(cd "$OUT" && zip -qrX DGL-macOS.zip DGL)
echo "Created $OUT/DGL-macOS.zip"
