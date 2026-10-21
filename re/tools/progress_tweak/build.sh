#!/bin/sh
# Builds ONHMProgress.dylib (arm64, iOS 15+) into the given directory.
set -e
cd "$(dirname "$0")"
OUT="$(cd "${1:?usage: build.sh <outdir>}" && pwd)"
export DEVELOPER_DIR="${DEVELOPER_DIR:-/Applications/Xcode.app/Contents/Developer}"
SDK="$(xcrun --sdk iphoneos --show-sdk-path)"
xcrun --sdk iphoneos clang -arch arm64 -isysroot "$SDK" -miphoneos-version-min=15.0 \
    -dynamiclib -fobjc-arc -O2 -Wall \
    -install_name @executable_path/Frameworks/ONHMProgress.dylib \
    -framework UIKit -framework Foundation -framework CoreGraphics \
    ONHMProgress.m fishhook/fishhook.c -o "$OUT/ONHMProgress.dylib"
echo "built $OUT/ONHMProgress.dylib"
