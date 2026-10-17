import re, sys
dis, syms = sys.argv[1], sys.argv[2]
names = {}
for line in open(syms, errors='replace'):
    m = re.match(r'([0-9a-f]{16}) [Tt] (.*)', line)
    if m:
        names.setdefault(int(m.group(1), 16), m.group(2))
regs = {'x19': 0}
x8 = None
out = []
for line in open(dis):
    m = re.match(r'\s*0x[0-9a-f]+\s+(\w+)\s+(.*)', line)
    if not m: continue
    op, args = m.group(1), [a.strip() for a in re.split(r',\s*(?![^\[]*\])', m.group(2).split(';')[0])]
    if op == 'mov' and args[0].startswith('w8') and args[1].startswith('0x'):
        imm = int(args[1], 16); x8 = ('imm', imm)
    elif op == 'add' and args[0] in ('x22','x20','x21','x23','x24','x25','x26','x27','x28') and args[1] == 'x0' and args[2] == 'x8':
        regs[args[0]] = x8[1]
    elif op == 'add' and args[0] in ('x22','x20','x21','x23','x24','x25','x26','x27','x28') and args[1] in ('x0','x19') and args[2].startswith('0x'):
        regs[args[0]] = int(args[2], 16)
    elif op == 'adrp' and args[0] == 'x8':
        x8 = ('addr', int(args[1], 16))
    elif op == 'add' and args[0] == 'x8' and args[1] == 'x8' and args[2].startswith('0x') and x8 and x8[0]=='addr':
        x8 = ('addr', x8[1] + int(args[2], 16))
    elif op == 'str' and args[0] == 'x8':
        mm = re.match(r'\[(\w+)(?:,\s*(0x[0-9a-f]+))?\]', args[1])
        if mm and mm.group(1) in regs and x8 and x8[0]=='addr':
            off = regs[mm.group(1)] + (int(mm.group(2),16) if mm.group(2) else 0)
            rel = off - 0x6a8
            if rel % 16 == 0:
                out.append((rel//16, x8[1], names.get(x8[1], '?')))
            else:
                out.append((None, x8[1], f'odd-offset {off:#x}'))
for opc, a, n in sorted(out, key=lambda t: (t[0] is None, t[0] or 0)):
    print(f"{opc if opc is not None else '-'}\t0x{opc if opc is not None else 0:04x}\t{a:#x}\t{n}")
