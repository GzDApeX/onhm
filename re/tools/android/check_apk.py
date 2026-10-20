"""Static checks on a built ONHM Android APK.

- classes.dex holds the game's Java layer (Game, GameApplication), not the OnDev shell
- no shell payload/stubs left, the manifest no longer names an appComponentFactory
- conf.bin's game.conf / game_w.conf list only <host> (no third-party servers)
- big assets are stored uncompressed (libgame.so reads them straight from the APK)
- libgame.so is byte-identical to the source APK's (sha256 printed)

Usage: python3 -I check_apk.py <apk> <host>
"""
import hashlib
import io
import re
import sys
import zipfile

sys.path.insert(0, __import__("os").path.dirname(__file__))  # -I leaves the script dir out
from patch_manifest import element_attributes


def main(apk, host):
    z = zipfile.ZipFile(apk)
    names = set(z.namelist())
    errors = []
    dex = z.read("classes.dex")
    if b"Lcom/gameloft/android/GAND/GloftCOMMON/Game;" not in dex:
        errors.append("classes.dex is not the game's dex")
    if b"Lon/dev/shell/" in dex:
        errors.append("classes.dex is still the OnDev shell")
    if any(n.startswith("assets/ondev/") or "jiagu" in n for n in names):
        errors.append("shell payload or Jiagu stubs still present")
    if "appComponentFactory" in element_attributes(z.read("AndroidManifest.xml"), "application"):
        errors.append("manifest still sets appComponentFactory")
    conf = zipfile.ZipFile(io.BytesIO(z.read("assets/ocdata/conf.bin")))
    for name in ("game.conf", "game_w.conf"):
        text = conf.read(name).decode()
        hosts = set(re.findall(r"^\s*server\d+\s*=\s*([^:\s]+):", text, re.M | re.I))
        hosts |= set(re.findall(r"UC_HOST\s*=\s*https?://([^:/\s]+)", text))
        if hosts != {host}:
            errors.append(f"{name} lists {sorted(hosts)}")
    for info in z.infolist():
        if info.filename.startswith("assets/ocdata/") and info.filename.endswith(".bin") \
                and info.compress_type != zipfile.ZIP_STORED:
            errors.append(f"{info.filename} is compressed")
    lib = z.read("lib/armeabi-v7a/libgame.so")
    print("libgame.so sha256", hashlib.sha256(lib).hexdigest())
    print(f"{len(names)} entries")
    if errors:
        raise SystemExit("FAIL: " + "; ".join(errors))
    print("OK")


if __name__ == "__main__":
    main(*sys.argv[1:3])
