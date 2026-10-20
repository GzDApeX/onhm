#!/bin/sh
# Build the ONHM Android client from the 2.5.1 APK (see docs/ANDROID.md).
#
#   sh scripts/build_android.sh [host] [out.apk]
#     host     server address (default 192.168.0.26; world 7011, web 8080)
#     out.apk  default ../ipas/onhm-android-v0.1.apk
#   Env: APK=<source apk> (default ~/Downloads/混沌与秩序70级2.5.1.apk)
#        WORK=<scratch dir> (default ../android-work/build; wiped each run)
#        SDK=<android sdk>  (default /opt/homebrew/share/android-commandlinetools)
#        KS=<keystore>      (default ../android-work/onhm-debug.keystore, created on first run)
#
# Steps: decrypt the OnDev shell's real dex (re/tools/android/ondev_unpack.py) -> drop the
# shell's appComponentFactory from the binary manifest (patch_manifest.py) -> retarget
# conf.bin's server list (retarget_conf.py) -> rewrite the APK with those three entries
# replaced, the shell payload and Jiagu stubs dropped, everything else byte-identical
# (apk_repack.py; no apktool rebuild: the APK's resources don't survive aapt2) -> zipalign ->
# apksigner (v1+v2+v3) with a local debug key -> static checks (check_apk.py).
# Nothing from the APK is executed; only data is parsed.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
HOST=${1:-192.168.0.26}
OUT=${2:-$ROOT/../ipas/onhm-android-v0.1.apk}
APK=${APK:-$HOME/Downloads/混沌与秩序70级2.5.1.apk}
WORK=${WORK:-$ROOT/../android-work/build}
SDK=${SDK:-/opt/homebrew/share/android-commandlinetools}
BT=$(ls -d "$SDK"/build-tools/* | sort -V | tail -1)
KS=${KS:-$ROOT/../android-work/onhm-debug.keystore}
TOOLS=$ROOT/re/tools/android
export JAVA_HOME=${JAVA_HOME:-/opt/homebrew/opt/openjdk@21}
export PATH="$JAVA_HOME/bin:$PATH"

rm -rf "$WORK" && mkdir -p "$WORK/in"
cd "$WORK"
echo "== extract the small entries"
unzip -q "$APK" assets/ondev/k assets/ondev/p META-INF/CERT.RSA AndroidManifest.xml \
    assets/ocdata/conf.bin assets/ocdata/conf.bin.prerelease -d in

echo "== decrypt the shell's dex"
python3 -I "$TOOLS/ondev_unpack.py" in/assets/ondev/k in/assets/ondev/p in/META-INF/CERT.RSA dex
python3 -I "$TOOLS/patch_manifest.py" in/AndroidManifest.xml AndroidManifest.xml

echo "== retarget conf.bin -> $HOST"
python3 -I "$TOOLS/retarget_conf.py" in/assets/ocdata/conf.bin conf.bin "$HOST" >/dev/null
python3 -I "$TOOLS/retarget_conf.py" in/assets/ocdata/conf.bin.prerelease conf.bin.prerelease "$HOST" >/dev/null

echo "== repack"
python3 -I "$TOOLS/apk_repack.py" "$APK" unsigned.apk \
    classes.dex=dex/classes.dex AndroidManifest.xml=AndroidManifest.xml \
    assets/ocdata/conf.bin=conf.bin assets/ocdata/conf.bin.prerelease=conf.bin.prerelease \
    '-assets/ondev/*' -assets/.jgapp '-assets/libjiagu*' -assets/libjgcxi_a64.so
"$BT/zipalign" -f -p 4 unsigned.apk aligned.apk
rm unsigned.apk
if [ ! -f "$KS" ]; then
    keytool -genkeypair -keystore "$KS" -storepass onhmdebug -keypass onhmdebug -alias onhm \
        -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=ONHM debug" >/dev/null 2>&1
fi
mkdir -p "$(dirname "$OUT")"
"$BT/apksigner" sign --ks "$KS" --ks-pass pass:onhmdebug --ks-key-alias onhm \
    --out "$OUT" aligned.apk
rm aligned.apk
"$BT/zipalign" -c -p 4 "$OUT"
"$BT/apksigner" verify -v "$OUT" | grep -E 'Verifies|scheme'
python3 -I "$TOOLS/check_apk.py" "$OUT" "$HOST"
ls -l "$OUT"
