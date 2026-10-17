import re, subprocess, sys
S = sys.argv[1]
syms = [l.split(' ', 2) for l in open(f'{S}/syms_sorted.txt')]
addrs = [int(a, 16) for a, _, _ in syms]
targets = [(int(a,16), n.strip()) for a, _, n in syms if re.search(r'(CGameSession::Send|GameSessionSend|CGameSession::Sent|CGameSession::Request|CGameSession::Refresh)', n)]
cmds = []
for a, n in targets:
    i = addrs.index(a); ln = addrs[i+1] - a
    cmds.append(f'?e MARK{a:#x}'); cmds.append(f'pD {ln} @ {a:#x}')
script = f'{S}/send.r2'
open(script, 'w').write('\n'.join(cmds) + '\n')
out = subprocess.run(['r2','-q','-e','scr.color=0','-e','asm.bytes=false','-e','bin.demangle=true','-e','asm.lines=false','-e','asm.xrefs=false','-i',script, f'{S}/bin/ONHMClient'], capture_output=True, text=True).stdout
cur = None; res = {}
namemap = dict(targets)
prev = None
for line in out.splitlines():
    if line.startswith('MARK'):
        cur = namemap[int(line[4:],16)]; res[cur] = []; prev = None; continue
    m = re.match(r'\s*0x[0-9a-f]+\s+(\w+)\s+(.*)', line)
    if not m or cur is None: continue
    op, rest = m.groups()
    mm = re.match(r'(w\d+), (0x[0-9a-f]+|\d+)\b', rest)
    if op == 'mov' and mm: prev = (mm.group(1), int(mm.group(2), 0)); continue
    ms = re.match(r'(w\d+), \[sp, (0x[0-9a-f]+)\]', rest)
    if op == 'strh' and ms and prev and ms.group(1) == prev[0]:
        res[cur].append((prev[1], int(ms.group(2), 16)))
    prev = None if op != 'mov' else prev
for n, v in res.items():
    short = re.sub(r'std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> ?>', 'string', n)
    print(f"{','.join(hex(o) for o,_ in v) or '?'}\t{short}")
