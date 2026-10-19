#!/usr/bin/env python3
"""Decompile client functions with a cache, so each one costs one Ghidra run ever.

  python3 scripts/decompile.py 'CGameSession::SendUseItem' 0x1001e22b4 'DlgBusinessSkills::onSpell'
  python3 scripts/decompile.py --find UseItem          list matching symbols, no decompiling

A name matches the demangled symbol exactly or as a prefix (`Class::Method` matches every
overload; `DlgBusinessSkills::` a whole class, at most --max functions). Results are cached in
re/data/dec/<entry address>.c (committed, so later sessions and accounts read them for free);
only uncached functions go to one headless Ghidra run (~2 min) on a scratch copy of
re/ghidra_proj kept in $ONHM_GHIDRA_SCRATCH (default /tmp/onhm_ghidra), made once.
Output: each function's C on stdout, cached or new.
"""
import argparse
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BIN = ROOT / 're/bin/ONHMClient'
CACHE = ROOT / 're/data/dec'
SCRATCH = Path(os.environ.get('ONHM_GHIDRA_SCRATCH', '/tmp/onhm_ghidra'))
GHIDRA = Path(os.environ.get('GHIDRA_HOME', ROOT.parent / 'tools/ghidra_12.1.4_PUBLIC'))
JAVA_HOME = os.environ.get('JAVA_HOME', '/opt/homebrew/opt/openjdk@21')
HEADER = re.compile(r'^// ==== (.+?) @ ([0-9a-f]+) ====$', re.M)


def symbols():
    """[(addr, demangled name)] for text symbols, cached beside the scratch project."""
    path = SCRATCH / 'symbols.txt'
    if not path.exists() or path.stat().st_mtime < BIN.stat().st_mtime:
        SCRATCH.mkdir(parents=True, exist_ok=True)
        out = subprocess.run(['nm', '-C', str(BIN)], capture_output=True, text=True, check=True).stdout
        path.write_text(out)
    syms = []
    for line in path.read_text().splitlines():
        m = re.match(r'([0-9a-f]{8,}) [Tt] (.+)', line)
        if m:
            syms.append((int(m.group(1), 16), m.group(2)))
    return syms


def resolve(arg, syms, limit):
    if re.fullmatch(r'(0x)?[0-9a-fA-F]{6,}', arg):
        return [(int(arg, 16), arg)]
    hits = [(a, n) for a, n in syms if n == arg or n.startswith(arg + '(') or (arg.endswith('::') and n.startswith(arg))]
    if not hits:
        sys.exit(f'no symbol matches {arg!r}; try --find')
    if len(hits) > limit:
        print(f'# {arg}: {len(hits)} matches, decompiling the first {limit} (--max)', file=sys.stderr)
    return hits[:limit]


def cached(addr):
    path = CACHE / f'{addr:x}.c'
    return path.read_text() if path.exists() else None


def lock():
    """mkdir lock so two sessions don't open the scratch project at once."""
    d = SCRATCH / '.lock'
    for _ in range(600):
        try:
            d.mkdir(parents=True)
            return d
        except FileExistsError:
            if time.time() - d.stat().st_mtime > 900:      # stale (crashed run)
                d.rmdir()
                continue
            time.sleep(1)
    sys.exit(f'{d} held for 10 minutes; remove it if no Ghidra run is going')


def ghidra(addrs):
    held = lock()
    try:
        proj = SCRATCH / 'ghidra_proj'
        if not proj.exists():
            print('# copying re/ghidra_proj to the scratch dir (once)', file=sys.stderr)
            shutil.copytree(ROOT / 're/ghidra_proj', proj)
        with tempfile.NamedTemporaryFile(suffix='.c', delete=False) as tmp:
            out = Path(tmp.name)
        cmd = [str(GHIDRA / 'support/analyzeHeadless'), str(proj), 'onhm', '-process', 'ONHMClient',
               '-noanalysis', '-readOnly', '-scriptPath', str(ROOT / 're'),
               '-postScript', 'DecompileTargets.java', str(out)] + [f'0x{a:x}' for a in addrs]
        print(f'# Ghidra: decompiling {len(addrs)} function(s), ~2 min', file=sys.stderr)
        log = subprocess.run(cmd, capture_output=True, text=True, env={**os.environ, 'JAVA_HOME': JAVA_HOME})
        text = out.read_text() if out.exists() else ''
        if not text:
            sys.exit('Ghidra produced nothing:\n' + log.stdout[-2000:] + log.stderr[-2000:])
        return text
    finally:
        held.rmdir()


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('targets', nargs='*', help='addresses (0x...) or demangled names / prefixes')
    p.add_argument('--find', help='list symbols containing this text')
    p.add_argument('--max', type=int, default=12, help='max functions per name (default 12)')
    a = p.parse_args()
    syms = symbols()
    if a.find:
        for addr, name in syms:
            if a.find.lower() in name.lower():
                print(f'0x{addr:x} {name}')
        return
    wanted = [hit for t in a.targets for hit in resolve(t, syms, a.max)]
    missing = sorted({addr for addr, _ in wanted if cached(addr) is None})
    if missing:
        CACHE.mkdir(parents=True, exist_ok=True)
        text = ghidra(missing)
        heads = list(HEADER.finditer(text))
        bodies = {}
        for i, m in enumerate(heads):
            end = heads[i + 1].start() if i + 1 < len(heads) else len(text)
            bodies[int(m.group(2), 16)] = text[m.start():end].rstrip() + '\n'
        for entry, body in bodies.items():
            (CACHE / f'{entry:x}.c').write_text(body)
        # An address inside a function: cache it under the requested address too.
        for addr in missing:
            if addr not in bodies:
                entry = max((e for e in bodies if e <= addr), default=None)
                if entry is not None:
                    (CACHE / f'{addr:x}.c').write_text(bodies[entry])
    for addr, _ in dict.fromkeys(wanted):
        print(cached(addr) or f'// 0x{addr:x}: no function\n')


if __name__ == '__main__':
    main()
