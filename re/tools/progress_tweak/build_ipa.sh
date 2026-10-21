#!/bin/sh
# Builds a testing IPA with the first-launch progress bar from an earlier unpacked build.
#   sh re/tools/progress_tweak/build_ipa.sh build/v0.4 build/v0.5 ../ipas/testing_v0.5.ipa testing_v0.5
# Copies <from> to <to> (APFS clone), adds Frameworks/ONHMProgress.dylib and its LC_LOAD_DYLIB,
# sets CFBundleDisplayName (CFBundleVersion stays), ad-hoc signs the dylib then the app, zips it
# stored and sets the ZIP UTF-8 flags (scripts/fix_ipa_utf8.py). Run from the repo root.
set -e
FROM="$1"; TO="$2"; IPA="$3"; NAME="$4"
[ -n "$NAME" ] || { echo "usage: build_ipa.sh <from build dir> <to build dir> <out.ipa> <display name>"; exit 2; }
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../../.." && pwd)"
APP="$TO/Payload/ONHMClient.app"

rm -rf "$TO"
mkdir -p "$TO"
cp -Rc "$FROM/Payload" "$TO/" 2>/dev/null || cp -R "$FROM/Payload" "$TO/"

/usr/libexec/PlistBuddy -c "Set :CFBundleDisplayName $NAME" "$APP/Info.plist"
/usr/libexec/PlistBuddy -c "Set :CFBundleShortVersionString ${NAME#testing_v}" "$APP/Info.plist"

mkdir -p "$APP/Frameworks"
sh "$HERE/build.sh" "$APP/Frameworks"
python3 -I "$ROOT/re/tools/insert_load_dylib.py" "$APP/ONHMClient" @executable_path/Frameworks/ONHMProgress.dylib

codesign -f -s - "$APP/Frameworks/ONHMProgress.dylib"
codesign -f -s - "$APP"
codesign -v --strict --deep "$APP"
echo "signature ok"

rm -f "$IPA" "$IPA.tmp"
IPA_ABS="$(cd "$(dirname "$IPA")" && pwd)/$(basename "$IPA")"
(cd "$TO" && zip -q -0 -r "$IPA_ABS.tmp" Payload)
python3 -I "$ROOT/scripts/fix_ipa_utf8.py" "$IPA_ABS.tmp" "$IPA_ABS"
rm -f "$IPA_ABS.tmp"
ls -l "$IPA_ABS"
