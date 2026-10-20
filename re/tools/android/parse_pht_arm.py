"""Extract the S2C handler table from the 2.5.1 Android libgame.so (32-bit ARM).

CGameSession::InitPacketHandlerTable @0x56aa48 clears this+0x330 .. +0x8b50 (8 bytes per
opcode: handler pointer + this-adjust) and stores each handler, loaded from the GOT
(`ldr rX,[pc,#lit]` + `ldr rX,[pc,rX]`), with `str rX,[rB,#imm]` / `str rX,[rB,rI]` /
`stmib`, where rB is this or this+imm (`add rB,r5,#imm`, `add rB,r5,rI` after movw/movt).
This simulates just those instructions over the straight-line body.
GOT slots resolve through the dynamic relocations (R_ARM_RELATIVE: the in-place word;
R_ARM_GLOB_DAT/ABS32: the named symbol's address).

Usage: python3 -I parse_pht_arm.py <libgame.so>   -> TSV: dec hex handler symbol
Needs objdump and nm (macOS/LLVM).
"""
import re
import struct
import subprocess
import sys

TABLE = 0x330          # first entry offset from this
# code ranges: the body branches over its literal pool (0x56ba5c..0x56bb08) and continues
RANGES = [(0x56aa48, 0x56ba5c), (0x56bb08, 0x56bdc0)]


def main(so, ranges=RANGES):
    data = open(so, "rb").read()
    phoff, phnum = struct.unpack_from("<I", data, 0x1c)[0], struct.unpack_from("<H", data, 0x2c)[0]
    segs = [struct.unpack_from("<8I", data, phoff + 32 * i) for i in range(phnum)]
    segs = [(va, off, fsz) for t, off, va, _pa, fsz, _m, _f, _a in segs if t == 1]

    def word(va):
        for sva, off, fsz in segs:
            if sva <= va < sva + fsz:
                return struct.unpack_from("<I", data, off + va - sva)[0]
        raise KeyError(hex(va))

    syms, demangled = {}, {}
    for line in subprocess.run(["nm", "-D", so], capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) == 3:
            syms[p[2]] = int(p[0], 16)
    for line in subprocess.run(["nm", "-D", "-C", so], capture_output=True, text=True).stdout.splitlines():
        m = re.match(r"([0-9a-f]{8}) [TtWw] (.*)", line)
        if m:
            demangled.setdefault(int(m.group(1), 16), m.group(2))
    relocs = {}
    for line in subprocess.run(["objdump", "-R", so], capture_output=True, text=True).stdout.splitlines():
        m = re.match(r"([0-9a-f]{8}) (R_ARM_\w+)\s+(\S+)", line)
        if m:
            relocs[int(m.group(1), 16)] = (m.group(2), m.group(3))

    def got(va):
        kind, sym = relocs.get(va, ("R_ARM_RELATIVE", "*ABS*"))
        return word(va) if kind == "R_ARM_RELATIVE" else syms.get(sym, 0)

    dis = "".join(subprocess.run(["objdump", "-d", "--no-show-raw-insn", f"--start-address={a:#x}",
                                  f"--stop-address={b:#x}", so], capture_output=True, text=True).stdout
                  for a, b in ranges)
    R = r"(r\d+|lr|ip|sb|sl|fp)"
    regs = {"r5": ("this", 0), "r0": ("this", 0)}
    lit = {}
    table = {}

    def store(val, base, off):
        b = regs.get(base)
        if not b or b[0] != "this" or not isinstance(val, tuple) or val[0] != "fn":
            return
        pos = ((b[1] + off) & 0xFFFFFFFF) - TABLE   # movw/movt build negative offsets
        if pos >= 0 and pos % 8 == 0:
            table[pos // 8] = val[1]

    for line in dis.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+(\w+)\s+(.*)", line)
        if not m:
            continue
        pc, op, args = int(m.group(1), 16), m.group(2), m.group(3).split("@")[0].strip()
        if op == "mov" and (mm := re.fullmatch(rf"{R}, #(-?0x[0-9a-f]+|-?\d+)", args)):
            regs[mm.group(1)] = ("imm", int(mm.group(2), 0))
        elif op == "mov" and (mm := re.fullmatch(rf"{R}, {R}", args)):
            regs[mm.group(1)] = regs.get(mm.group(2))
        elif op == "movw" and (mm := re.fullmatch(rf"{R}, #(0x[0-9a-f]+|\d+)", args)):
            regs[mm.group(1)] = ("imm", int(mm.group(2), 0))
        elif op == "movt" and (mm := re.fullmatch(rf"{R}, #(0x[0-9a-f]+|\d+)", args)):
            lo = regs.get(mm.group(1), ("imm", 0))[1] & 0xFFFF
            regs[mm.group(1)] = ("imm", (int(mm.group(2), 0) << 16) | lo)
        elif op == "add" and (mm := re.fullmatch(rf"{R}, {R}, #(0x[0-9a-f]+|\d+)", args)):
            s = regs.get(mm.group(2))
            regs[mm.group(1)] = (s[0], s[1] + int(mm.group(3), 0)) if s and s[0] in ("this", "imm") else None
        elif op == "add" and (mm := re.fullmatch(rf"{R}, {R}, {R}", args)):
            a, b = regs.get(mm.group(2)), regs.get(mm.group(3))
            if a and b and a[0] == "this" and b[0] == "imm":
                regs[mm.group(1)] = ("this", a[1] + b[1])
            elif a and b and b[0] == "this" and a[0] == "imm":
                regs[mm.group(1)] = ("this", a[1] + b[1])
            else:
                regs[mm.group(1)] = None
        elif op == "ldr" and (mm := re.fullmatch(rf"{R}, \[pc, #(-?0x[0-9a-f]+|-?\d+)\]", args)):
            regs[mm.group(1)] = ("lit", word(pc + 8 + int(mm.group(2), 0)))
        elif op == "ldr" and (mm := re.fullmatch(rf"{R}, \[pc, {R}\]", args)):
            s = regs.get(mm.group(2))
            regs[mm.group(1)] = ("fn", got((s[1] + pc + 8) & 0xFFFFFFFF)) if s and s[0] == "lit" else None
        elif op == "str" and (mm := re.fullmatch(rf"{R}, \[{R}(?:, #(-?0x[0-9a-f]+|-?\d+))?\](!?)", args)):
            off = int(mm.group(3) or "0", 0)
            store(regs.get(mm.group(1)), mm.group(2), off)
            if mm.group(4):   # pre-indexed writeback: base += off
                b = regs.get(mm.group(2))
                regs[mm.group(2)] = (b[0], (b[1] + off) & 0xFFFFFFFF) if b else None
        elif op == "str" and (mm := re.fullmatch(rf"{R}, \[{R}, {R}\](!?)", args)):
            idx = regs.get(mm.group(3))
            if idx and idx[0] == "imm":
                store(regs.get(mm.group(1)), mm.group(2), idx[1])
                if mm.group(4):
                    b = regs.get(mm.group(2))
                    regs[mm.group(2)] = (b[0], (b[1] + idx[1]) & 0xFFFFFFFF) if b else None
        elif op == "stmib" and (mm := re.fullmatch(rf"{R}, \{{(.*)\}}", args)):
            for i, r in enumerate(x.strip() for x in mm.group(2).split(",")):
                store(regs.get(r), mm.group(1), 4 * (i + 1))
        elif op in ("bl", "b", "push", "pop") or op.startswith("str"):
            pass
        else:
            mm = re.match(rf"{R}", args)
            if mm:
                regs[mm.group(1)] = None
    for opc in sorted(table):
        a = table[opc]
        print(f"{opc}\t0x{opc:04x}\t{a:#x}\t{demangled.get(a, '?')}")


if __name__ == "__main__":
    main(sys.argv[1])
