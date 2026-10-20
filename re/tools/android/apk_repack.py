"""Rewrite an APK entry by entry: replace some entries, drop others, keep the rest unchanged.

Every kept entry keeps its name, order, timestamp and compression (stored stays stored:
libgame.so reads assets/ocdata/*.bin straight out of the APK). The old signature (META-INF)
is always dropped. Run zipalign and apksigner on the result.

Usage: python3 -I apk_repack.py <in.apk> <out.apk> [name=path ...] [-name-or-prefix* ...]
  name=path   replace (or add) entry `name` with the bytes of file `path`
  -prefix*    drop entries starting with prefix;  -name  drop that exact entry
"""
import shutil
import sys
import zipfile


# Python switches to ZIP64 records past 2 GB; the original APK (3.2 GB) is plain 32-bit ZIP
# and zipalign/older Android installers don't take ZIP64, so allow 32-bit fields up to 4 GB.
zipfile.ZIP64_LIMIT = 0xFFFFFFFE


def main(src, dst, *ops):
    repl = dict(op.split("=", 1) for op in ops if "=" in op and not op.startswith("-"))
    drops = [op[1:] for op in ops if op.startswith("-")]

    def dropped(name):
        if name.startswith("META-INF/") and (name.endswith((".SF", ".RSA", ".DSA", ".EC"))
                                             or name == "META-INF/MANIFEST.MF"):
            return True
        return any(name.startswith(d[:-1]) if d.endswith("*") else name == d for d in drops)

    seen = set()
    with zipfile.ZipFile(src) as zin, zipfile.ZipFile(dst, "w", allowZip64=False) as zout:
        for info in zin.infolist():
            if dropped(info.filename):
                continue
            out = zipfile.ZipInfo(info.filename, info.date_time)
            out.compress_type = info.compress_type
            out.external_attr = info.external_attr
            if info.filename in repl:
                seen.add(info.filename)
                with open(repl[info.filename], "rb") as f:
                    zout.writestr(out, f.read())
                continue
            with zin.open(info) as fi, zout.open(out, "w") as fo:
                shutil.copyfileobj(fi, fo, 1 << 20)
        for name, path in repl.items():
            if name not in seen:
                zout.write(path, name, compress_type=zipfile.ZIP_DEFLATED)


if __name__ == "__main__":
    main(*sys.argv[1:])
