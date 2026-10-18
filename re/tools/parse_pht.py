"""Extract the S2C handler table from CGameSession::InitPacketHandlerTable @0x1000229d8.

The table lives at this+0x6a8, 16 bytes per opcode (handler pointer + this-adjust).
Handlers are stored via `str xN,[base,#off]` or `stp xN,xzr,[base,#off]`, where xN was
built by `adrp`/`add` and base is x19 (this) or a this+imm register set up by
`mov wN,#imm; add xB,x0,xN` (x22=this+0xb6b8, x20=this+0xa6a8, x21=this+0x8758).

Usage: python3 -I re/tools/parse_pht.py <r2 pdr disassembly> <nm | c++filt symbols>
"""
import re, sys
dis, syms = sys.argv[1], sys.argv[2]
names = {}
for line in open(syms, errors='replace'):
    m = re.match(r'([0-9a-f]{16}) [Tt] (.*)', line)
    if m:
        names.setdefault(int(m.group(1), 16), m.group(2))

def xreg(r):
    return 'x' + r[1:] if r[:1] in 'wx' else r

regs = {'x0': ('this', 0), 'x19': ('this', 0)}  # reg -> ('this', off) | ('imm', v) | ('addr', a)
out = {}
for line in open(dis):
    m = re.match(r'\s*0x[0-9a-f]+\s+(\w+)\s+(.*)', line)
    if not m: continue
    op, args = m.group(1), [a.strip() for a in re.split(r',\s*(?![^\[]*\])', m.group(2).split(';')[0])]
    dst = xreg(args[0]) if args else None
    if op == 'mov' and len(args) == 2 and args[1].startswith('0x'):
        regs[dst] = ('imm', int(args[1], 16))
    elif op == 'mov' and len(args) == 2 and xreg(args[1]) in regs:
        regs[dst] = regs[xreg(args[1])]
    elif op == 'adrp':
        regs[dst] = ('addr', int(args[1], 16))
    elif op == 'add' and len(args) == 3:
        a, b = regs.get(xreg(args[1])), args[2]
        bv = ('imm', int(b, 16)) if b.startswith('0x') else regs.get(xreg(b))
        if a and bv and bv[0] == 'imm' and a[0] in ('this', 'addr'):
            regs[dst] = (a[0], a[1] + bv[1])
        else:
            regs.pop(dst, None)
    elif op in ('str', 'stp'):
        mm = re.match(r'\[(\w+)(?:,\s*(0x[0-9a-f]+))?\]$', args[-1])
        base = regs.get(xreg(mm.group(1))) if mm else None
        if not base or base[0] != 'this':
            continue
        off = base[1] + (int(mm.group(2), 16) if mm.group(2) else 0)
        # stp stores args[0] at off and args[1] at off+8 (the this-adjust half).
        val = regs.get(xreg(args[0]))
        if val and val[0] == 'addr':
            rel = off - 0x6a8
            if rel % 16 == 0 and rel >= 0:
                out[rel // 16] = val[1]
            else:
                print(f'warning: odd offset {off:#x} for {val[1]:#x}', file=sys.stderr)
    elif op not in ('bl', 'ret', 'ldp', 'stp', 'sub', 'movk'):
        regs.pop(dst, None)
    if op == 'bl':  # call clobbers caller-saved regs
        for r in [r for r in regs if r not in ('x19', 'x20', 'x21', 'x22')]:
            regs.pop(r)
for opc in sorted(out):
    a = out[opc]
    print(f"{opc}\t0x{opc:04x}\t{a:#x}\t{names.get(a, '?')}")
