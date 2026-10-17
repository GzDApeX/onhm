import re,sys
# Parse INetPacket field reads in order for a Handle* function dump from lin.sh.
# Tracks the data-pointer register (loaded from [pkt,0x10]); classifies each read off it.
L=open(sys.argv[1]).read().splitlines()
pkt=None
for l in L[:16]:
    m=re.search(r'\bmov (x\d+), x1\b',l)
    if m: pkt=m.group(1); break
pkt=pkt or 'x1'
data=set(); fields=[]
for l in L:
    m=re.search(rf'\bldr (x\d+), \[{pkt}, 0x10\]',l)
    if m: data.add(m.group(1))
    r=re.search(r'\b(ldrsh|ldrsb|ldrh|ldrb|ldr)\s+([wsxd]\d+), \[(x\d+), (x\d+)\]',l)
    if r and (r.group(3) in data or r.group(4) in data):
        op,dst=r.group(1),r.group(2)
        w='f32' if dst.startswith('s') else 'u64' if (op=='ldr' and dst.startswith('x')) else 'u32' if op=='ldr' else 'u16' if op in('ldrh','ldrsh') else 'u8'
        fields.append(w)
    if 'append_char_const__unsigned_long' in l: fields.append('STR')
    sub=re.search(r'bl .*method\.(\w+\.LoadFrom\w+)',l)
    if sub: fields.append('>>'+sub.group(1))
print(f"pkt={pkt}  {len(fields)} reads: " + ', '.join(fields))
