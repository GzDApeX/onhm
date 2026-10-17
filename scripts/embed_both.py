"""Build an IPA that has BOTH the decompressed res.bin/model.bin (satisfies the 17-file
required-resources check in ONHMPrepareNativeRuntime) AND the original compressed .onhmlzma
(in case the on-device unpack step still reads them). Repackages ~/Downloads/testing.ipa.

Usage: python3 -I scripts/embed_both.py
"""
import os
import subprocess
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RES = ROOT / "build/ipa/Payload/ONHMClient.app/ONHMAssets/res"
ORIG = Path.home() / "Downloads/ONHM-2.2.2-production-Full.ipa"
IPA = Path.home() / "Downloads/testing.ipa"

# restore the two .onhmlzma from the original IPA (they were removed by embed_resources.py)
members = {
    "Payload/ONHMClient.app/ONHMAssets/res/res.bin.onhmlzma": RES / "res.bin.onhmlzma",
    "Payload/ONHMClient.app/ONHMAssets/res/model.bin.onhmlzma": RES / "model.bin.onhmlzma",
}
with zipfile.ZipFile(ORIG) as z:
    for name, dst in members.items():
        if dst.exists():
            print(f"already present: {dst.name}")
            continue
        print(f"restoring {dst.name} from original IPA ...")
        with z.open(name) as src, open(dst, "wb") as out:
            while True:
                b = src.read(16 * 1024 * 1024)
                if not b:
                    break
                out.write(b)
        print(f"  {dst.name}: {dst.stat().st_size} bytes")

print("res dir contents:")
for p in sorted(RES.iterdir()):
    print(f"  {p.stat().st_size:>12} {p.name}")

print("repackaging IPA ...")
if IPA.exists():
    os.remove(IPA)
subprocess.run(["zip", "-r", "-q", "-X", str(IPA), "Payload"],
               cwd=str(ROOT / "build/ipa"), check=True)
print(f"DONE: {IPA} ({IPA.stat().st_size} bytes)")
