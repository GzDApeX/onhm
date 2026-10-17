"""Decompress the bundled .onhmlzma (XZ) resource packs into plain res.bin/model.bin and
repackage the IPA, so the client finds res/res.bin directly (no on-device unpack needed).

The .onhmlzma files are standard XZ wrapping a ZIP pack that CPackReader reads.
Usage: python3 -I scripts/embed_resources.py
"""
import lzma
import os
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RES = ROOT / "build/ipa/Payload/ONHMClient.app/ONHMAssets/res"
IPA = Path.home() / "Downloads/testing.ipa"

for src, dst in [("res.bin.onhmlzma", "res.bin"), ("model.bin.onhmlzma", "model.bin")]:
    s, d = RES / src, RES / dst
    if not s.exists():
        print(f"skip {src} (already processed?)")
        continue
    print(f"decompressing {src} -> {dst} ...")
    with lzma.open(s) as fi, open(d, "wb") as fo:
        shutil.copyfileobj(fi, fo, length=16 * 1024 * 1024)
    os.remove(s)                      # drop the compressed copy to keep the IPA size down
    print(f"  {dst}: {d.stat().st_size} bytes (removed {src})")

print("repackaging IPA ...")
if IPA.exists():
    os.remove(IPA)
subprocess.run(["zip", "-r", "-q", "-X", str(IPA), "Payload"],
               cwd=str(ROOT / "build/ipa"), check=True)
print(f"DONE: {IPA} ({IPA.stat().st_size} bytes)")
