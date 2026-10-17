"""Repackage build/ipa -> ~/Downloads/testing.ipa using Python's zipfile so that
non-ASCII filenames (e.g. the 'world_split/pirate_island - 副本/...' resource) carry
the ZIP UTF-8 flag (bit 0x800), exactly as the ORIGINAL IPA did.

macOS Info-ZIP ('/usr/bin/zip') omits that flag, which mangles the name on
extraction; the on-device resource installer (FUN_100bfb470) then can't find the
file and bails with reason `base_resources_required` ("缺少完整资源...").

ZIP_STORED (no compression) keeps this fast for the ~3.4GB payload. Python's
zipfile sets the UTF-8 flag automatically whenever a name isn't pure ASCII.

Usage: python3 -I scripts/repackage_utf8.py
"""
import os
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "build/ipa"                      # contains Payload/...
# Optional output path: python3 -I scripts/repackage_utf8.py ~/Downloads/testing-<ip>.ipa
IPA = Path(sys.argv[1]).expanduser() if len(sys.argv) > 1 else Path.home() / "Downloads/testing.ipa"

payload = SRC / "Payload"
assert payload.is_dir(), f"missing {payload}"

# collect files deterministically
files = []
for dirpath, dirnames, filenames in os.walk(payload):
    dirnames.sort()
    for fn in sorted(filenames):
        full = Path(dirpath) / fn
        if full.is_symlink() or not full.is_file():
            continue
        # Drop the redundant compressed packs: the on-device installer reads the
        # plain res.bin/model.bin when present and only falls back to *.onhmlzma
        # when a plain file is missing (single xref: FUN_100bfb470 fallback).
        # Keeping them would push the archive past 4GB and force zip64.
        if fn.endswith(".onhmlzma"):
            print(f"  skip (redundant): {full.relative_to(SRC)}")
            continue
        files.append(full)

print(f"files to pack: {len(files)}")
if IPA.exists():
    os.remove(IPA)

total = 0
with zipfile.ZipFile(IPA, "w", compression=zipfile.ZIP_STORED, allowZip64=True) as z:
    for full in files:
        arc = str(full.relative_to(SRC))          # "Payload/ONHMClient.app/..."
        z.write(full, arcname=arc)
        total += full.stat().st_size

print(f"DONE: {IPA} ({IPA.stat().st_size} bytes, {total} bytes of content)")
