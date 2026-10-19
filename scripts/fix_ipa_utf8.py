"""Rewrite an existing IPA so non-ASCII filenames carry the ZIP UTF-8 flag (bit 0x800).

An IPA zipped with macOS Info-ZIP (`/usr/bin/zip`) or Finder stores the UTF-8 bytes of
'world_split/pirate_island - 副本/...' without the flag. PlayCover extracts it fine, but the
iPhone's installer reads the name as CP437, the resource installer (FUN_100bfb470) can't find
the file and the app stops at startup with the unpack error (`base_resources_required`).
See scripts/repackage_utf8.py for packing from build/ipa; this one fixes an already-built
(e.g. signed) IPA in place of re-signing it. Contents, order, permissions and the code
signature are unchanged; entries are written ZIP_STORED, like the original.

Usage: python3 -I scripts/fix_ipa_utf8.py <in.ipa> <out.ipa>
"""
import shutil
import sys
import zipfile

src, dst = sys.argv[1], sys.argv[2]
fixed = 0
with zipfile.ZipFile(src) as zin, zipfile.ZipFile(dst, "w", zipfile.ZIP_STORED, allowZip64=True) as zout:
    for info in zin.infolist():
        name = info.filename
        if not info.flag_bits & 0x800:
            raw = info.orig_filename.encode("cp437")
            try:
                utf = raw.decode("utf-8")
            except UnicodeDecodeError:
                utf = name
            if utf != name:
                fixed += 1
            name = utf
        out = zipfile.ZipInfo(name, info.date_time)
        out.external_attr = info.external_attr
        out.create_system = info.create_system
        out.compress_type = zipfile.ZIP_STORED
        if info.is_dir():
            zout.writestr(out, b"")
            continue
        out.file_size = info.file_size
        with zin.open(info) as fi, zout.open(out, "w", force_zip64=info.file_size > 0x7FFFFFFF) as fo:
            shutil.copyfileobj(fi, fo, 1 << 20)
print(f"wrote {dst}: {fixed} names re-flagged as UTF-8")
with zipfile.ZipFile(dst) as z:
    bad = [i.filename for i in z.infolist() if not i.filename.isascii() and not i.flag_bits & 0x800]
    assert not bad, bad
