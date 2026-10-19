#!/usr/bin/env python3
"""Decode the Android libgame.so packet tables and compare them with our iOS-derived opcodes.py.

  python3 -I scripts/apk_opcodes.py <libgame.so>            S2C diff + C2S check (summary)
  python3 -I scripts/apk_opcodes.py <libgame.so> --dump     every S2C opcode -> handler

S2C: CGameSession::InitPacketHandlerTable (32-bit ARM) fills 8-byte pointer-to-member entries at
this+0x330, index = opcode. The handler addresses are loaded PC-relative from the GOT; the GOT
words are R_ARM_RELATIVE, so the file already holds the target address. This walks the
disassembly and tracks the registers that hold table pointers and handler addresses.
C2S: each CGameSession::Send* must contain our opcode as an immediate.
Static only: objdump reads the file, nothing from the APK runs.
"""
import argparse
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'server'))
from ocserver.protocol.opcodes import C2S, S2C  # noqa: E402

TABLE_BASE = 0x330
REG = r'(?:r\d+|lr|ip)'


def segments(data):
    """PT_LOAD (vaddr, offset, filesz) of a 32-bit little-endian ELF."""
    phoff, = struct.unpack_from('<I', data, 0x1c)
    phentsize, phnum = struct.unpack_from('<HH', data, 0x2a)
    out = []
    for i in range(phnum):
        p_type, off, vaddr, _, filesz = struct.unpack_from('<5I', data, phoff + i * phentsize)
        if p_type == 1:
            out.append((vaddr, off, filesz))
    return out


def symbols(lib):
    """Defined .text symbols: address -> (mangled, demangled, size)."""
    rows = []
    for line in subprocess.run(['objdump', '-T', lib], capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) >= 6 and p[3] == '.text':
            rows.append((int(p[0], 16), p[-1], int(p[4], 16)))
    dem = subprocess.run(['c++filt'], input='\n'.join(r[1] for r in rows), capture_output=True,
                         text=True).stdout.split('\n')
    return {a: (m, d, s) for (a, m, s), d in zip(rows, dem)}


def disasm(lib, start, size):
    return subprocess.run(['objdump', '-d', '--triple=armv7-linux-androideabi', f'--start-address={start:#x}',
                           f'--stop-address={start + size:#x}', lib], capture_output=True, text=True).stdout


def decode_s2c(lib, data, syms):
    segs = segments(data)

    def word(va):
        for vaddr, off, filesz in segs:
            if vaddr <= va < vaddr + filesz:
                return struct.unpack_from('<I', data, off + va - vaddr)[0]
        raise KeyError(va)

    start, (_, _, size) = next((a, v) for a, v in syms.items()
                               if v[0] == '_ZN12CGameSession22InitPacketHandlerTableEv')
    regs, ptr, out = {}, {'r5': 0}, {}  # r5 = this

    def val(x):
        return int(x.lstrip('#'), 0) if x.startswith('#') else regs[x]

    def store(reg, off):
        off &= 0xffffffff
        if reg in regs and regs[reg] in syms and (off - TABLE_BASE) % 8 == 0:
            out[(off - TABLE_BASE) // 8] = syms[regs[reg]][1]

    for line in disasm(lib, start, size).splitlines():
        m = re.match(r'\s*([0-9a-f]+):\s+[0-9a-f]+\s+(\w+)\s+(.*)', line)
        if not m:
            continue
        pc, op, args = int(m.group(1), 16), m.group(2), m.group(3).split('@')[0].strip()
        a = [x.strip() for x in re.split(r',(?![^\[{]*[\]}])', args)]
        try:
            if op == 'stmib':
                for i, r in enumerate(x.strip() for x in args.split('{')[1].rstrip('}').split(',')):
                    store(r, ptr[a[0]] + 4 * (i + 1))
                continue
            if op == 'str':
                mm = re.fullmatch(rf'\[({REG})(?:, (#?-?(?:0x[0-9a-f]+|\d+|{REG})))?\](!?)', a[1])
                if mm and mm.group(1) in ptr:
                    off = ptr[mm.group(1)] + (val(mm.group(2)) if mm.group(2) else 0)
                    store(a[0], off)
                    if mm.group(3):
                        ptr[mm.group(1)] = off
                continue
            dst = a[0]
            if op == 'add' and len(a) == 3 and a[1] in ptr:
                ptr[dst] = ptr[a[1]] + val(a[2])
                continue
            if op == 'mov' and a[1] in ptr:
                ptr[dst] = ptr[a[1]]
                continue
            if dst in ptr and dst != 'r5':
                ptr.pop(dst)
            if op == 'ldr' and re.fullmatch(r'\[pc, #-?(0x[0-9a-f]+|\d+)\]', a[1]):
                regs[dst] = word(pc + 8 + int(a[1][5:-1].lstrip('#'), 0))
            elif op == 'ldr' and re.fullmatch(rf'\[pc, {REG}\]', a[1]):
                regs[dst] = word(pc + 8 + regs[a[1][5:-1]])
            elif op == 'movw' or (op == 'mov' and a[1].startswith('#')):
                regs[dst] = int(a[1].lstrip('#'), 0)
            elif op == 'movt':
                regs[dst] = (regs.get(dst, 0) & 0xffff) | (int(a[1].lstrip('#'), 0) << 16)
            elif op == 'add' and len(a) == 3:
                regs[dst] = val(a[1]) + val(a[2])
            elif op == 'mov' and a[1] in regs:
                regs[dst] = regs[a[1]]
            else:
                regs.pop(dst, None)
        except (KeyError, ValueError, IndexError):
            regs.pop(a[0] if a else None, None)
    return {k: (re.search(r'::Handle(\w+)\(', v) or re.search(r'(.*)', v)).group(1) for k, v in out.items()}


def check_c2s(lib, syms):
    senders = {}
    for addr, (mangled, _, size) in syms.items():
        m = re.match(r'_ZN12CGameSession(\d+)(\w+)', mangled)
        if m:
            senders.setdefault(m.group(2)[:int(m.group(1))], []).append((addr, size))
    found, missing, absent = 0, [], []
    for op, names in sorted(C2S.items()):
        for name in names.split('/'):
            if name not in senders:
                absent.append(name)
                continue
            imms = set()
            for addr, size in senders[name]:
                imms |= {int(x, 0) for x in re.findall(r'\t(?:movw?|orr|add)\s+r\d+, (?:r\d+, )?#(0x[0-9a-f]+|\d+)',
                                                       disasm(lib, addr, size))}
            if op in imms:
                found += 1
            else:
                missing.append(f'{name} {op:#06x}')
    return found, missing, absent


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('lib')
    p.add_argument('--dump', action='store_true')
    a = p.parse_args()
    data = Path(a.lib).read_bytes()
    syms = symbols(a.lib)
    apk = decode_s2c(a.lib, data, syms)
    if a.dump:
        for k in sorted(apk):
            print(f'{k:#06x}\t{apk[k]}')
        return
    same = sum(1 for k in apk if S2C.get(k) == apk[k])
    print(f'S2C: libgame {len(apk)} handlers, opcodes.py {len(S2C)}, same opcode and name {same}')
    for k in sorted(set(apk) | set(S2C)):
        if apk.get(k) != S2C.get(k):
            print(f'  {k:#06x}  APK {apk.get(k) or "-":32} iOS {S2C.get(k) or "-"}')
    found, missing, absent = check_c2s(a.lib, syms)
    print(f'C2S: opcode found in the APK sender {found}, not found {len(missing)} {missing}, '
          f'no such sender in the APK {len(absent)} {absent}')


if __name__ == '__main__':
    main()
