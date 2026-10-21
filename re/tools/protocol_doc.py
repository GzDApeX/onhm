"""Generate docs/PROTOCOL.md: one entry per client opcode, with layout notes and live server status.

Inputs:
  re/data/opcodes_s2c.tsv     S2C handlers (InitPacketHandlerTable)
  re/data/c2s_senders.tsv     every C2S sender: opcodes, address, symbol, callers (Ghidra xrefs)
  re/data/protocol_notes.md   hand-written layouts and meaning, keyed "## C <sender>" / "## S 0xNNNN"
  server/ocserver             handled C2S = WorldSession.handlers; sent S2C = opcode literals/constants
                              passed to send/reply calls (comments and docstrings ignored)

Usage: python3 re/tools/protocol_doc.py            (rewrites docs/PROTOCOL.md; rerun after server changes)
"""
import io
import re
import sys
import tokenize
from pathlib import Path
from types import SimpleNamespace

ROOT = Path(__file__).resolve().parents[2]
SERVER = ROOT / 'server/ocserver'

AREAS = [  # (first opcode, title)
    (0x0000, 'Login, account, characters, purchases'),
    (0x0090, 'Objects, attributes, emotes'),
    (0x0130, 'Combat and targeting'),
    (0x0190, 'Duels'),
    (0x0220, 'Movement, transport'),
    (0x0240, 'Spells, talents, auras'),
    (0x0300, 'Loot, items, vendors, bank'),
    (0x0400, 'Team (party)'),
    (0x0420, 'Chat'),
    (0x0440, 'Quests'),
    (0x0500, 'Death, mail, gossip, social, teleport'),
    (0x0680, 'Trade, dungeons, summons'),
    (0x0800, 'Auction house'),
    (0x0812, 'Arena'),
    (0x0856, 'Guilds, channels, lotto, achievements, titles'),
    (0x0900, 'Mounts'),
    (0x0A00, 'Daily bonus, appearance, dungeon finder'),
    (0x0A14, 'SNS, misc services'),
    (0x0A70, 'Leaderboards, gems'),
    (0x0AA0, 'Black market, events, VIP'),
    (0x0AE0, 'Air autorun, chat mute, talents'),
    (0x0B00, 'Runtime samples, personal loot, talent presets'),
]


def area_of(op):
    title = AREAS[0][1]
    for start, t in AREAS:
        if op >= start:
            title = t
    return title


def load_notes():
    notes, key = {}, None
    for line in (ROOT / 're/data/protocol_notes.md').read_text().splitlines():
        if line.startswith('#') and not line.startswith('## '):
            key = None
            continue
        m = re.match(r'## ([CS]) (\S+)', line)
        if m:
            key = (m.group(1), m.group(2) if m.group(1) == 'C' else int(m.group(2), 16))
            notes[key] = {}
            continue
        m = re.match(r'(\w+):\s?(.*)', line)
        if key and m:
            notes[key][m.group(1)] = m.group(2)
        elif key and line.strip() and notes[key]:
            last = list(notes[key])[-1]
            notes[key][last] += ' ' + line.strip()
    return notes


def handled_c2s():
    """{opcode: 'module.py'} from a WorldSession's handler table."""
    sys.path.insert(0, str(ROOT / 'server'))
    import inspect
    from ocserver.config import Config
    from ocserver.db import Database
    from ocserver.session import WorldSession
    world = SimpleNamespace(loop=None, sessions=set(), cfg=Config(capture_dir='/tmp/onhm_protocol_doc'),
                            db=Database(':memory:'))
    s = WorldSession(world, io.BytesIO(), 'protocol-doc:1')
    out = {}
    for op, fn in s.handlers.items():
        src = inspect.getsource(fn)
        m = re.search(r'self\.(\w+)\.on_\w+', src) if fn.__name__ == '<lambda>' else None
        mod = inspect.getmodule(fn).__name__.split('.')[-1]
        if m:
            mod = {'dungeon_queue': 'dungeon_queue', 'storage': 'storage'}.get(m.group(1), m.group(1))
        out[op] = mod + '.py'
    return out


CALL = re.compile(r'\b(\w*send\w*|\w*reply\w*|\w*broadcast\w*|encode_s2c|\w*_to\w*|record)\s*\(', re.I)


def code_text(text):
    """Source with comments and docstrings blanked (line structure kept)."""
    lines = [list(l) for l in text.splitlines()]
    try:
        toks = list(tokenize.generate_tokens(io.StringIO(text).readline))
    except tokenize.TokenError:
        return text
    prev = None
    for t in toks:
        if t.type == tokenize.COMMENT or (t.type == tokenize.STRING and prev in (
                None, tokenize.NEWLINE, tokenize.INDENT, tokenize.DEDENT, tokenize.NL)):
            (sr, sc), (er, ec) = t.start, t.end
            for r in range(sr, er + 1):
                row = lines[r - 1]
                for i in range(sc if r == sr else 0, min(ec if r == er else len(row), len(row))):
                    row[i] = ' '
        if t.type not in (tokenize.NL, tokenize.COMMENT):
            prev = t.type
    return '\n'.join(''.join(r) for r in lines)


def sent_s2c(s2c_ops):
    """{opcode: {files}} for S2C opcodes the server emits. Opcodes are written with four hex
    digits in the server code (0x0A0B); shorter literals are field values, not opcodes."""
    texts = {p: code_text(p.read_text()) for p in sorted(SERVER.rglob('*.py')) if p.name != 'opcodes.py'}
    hits = {}
    for p, text in texts.items():
        rel = str(p.relative_to(SERVER))
        for l in text.splitlines():
            if CALL.search(l) or re.search(r'^\s*0[xX][0-9a-fA-F]+\s*:', l) or re.search(r'\bopcode\s*=', l):
                for v in re.findall(r'\b0[xX][0-9a-fA-F]{4}\b', l):
                    if int(v, 16) in s2c_ops:
                        hits.setdefault(int(v, 16), set()).add(rel)
        for m in re.finditer(r'^\s*([A-Z_][A-Z0-9_]*(?:\s*,\s*[A-Z_][A-Z0-9_]*)*)\s*=\s*(\([^)]*\)|[^\n]+)', text, re.M):
            names = [n.strip() for n in m.group(1).split(',')]
            for n, v in zip(names, re.findall(r'\b0[xX][0-9a-fA-F]{4}\b', m.group(2))):
                v = int(v, 16)
                if v not in s2c_ops:
                    continue
                for q, other in texts.items():
                    body = re.sub(r'\b%s\s*(,\s*[A-Z_0-9]+\s*)*=' % n, '', other) if q == p else other
                    if re.search(r'\b%s\b' % n, body):
                        hits.setdefault(v, set()).add(rel)
                        break
    return hits


def mentions():
    """{opcode: [files]} for server modules and docs that mention an opcode (code or docstrings)."""
    found = {}
    files = sorted(SERVER.rglob('*.py')) + [ROOT / 'PROTOCOL.md', ROOT / 'docs/GAMEPLAY.md', ROOT / 'docs/ITEM_PACKET.md']
    for p in files:
        if p.name == 'opcodes.py' or not p.exists():
            continue
        rel = str(p.relative_to(ROOT)).replace('server/ocserver/', '')
        for v in set(re.findall(r'\b0[xX]0([0-9a-fA-F]{3})\b', p.read_text())):
            found.setdefault(int(v, 16), []).append(rel)
    return found


def server_layouts():
    """{opcode: (file, text)}: the comment/docstring paragraph in server/ocserver that starts at a
    mention of the opcode (the server builders and parsers document their layouts there).
    Mentions in code are skipped; protocol/ modules win over the rest."""
    found = {}
    files = sorted(SERVER.rglob('*.py'), key=lambda p: (p.parent.name != 'protocol', str(p)))
    for p in files:
        if p.name == 'opcodes.py':
            continue
        raw = p.read_text()
        lines, code = raw.splitlines(), code_text(raw).splitlines()
        for i, line in enumerate(lines):
            for m in re.finditer(r'\b0[xX]0([0-9a-fA-F]{3})\b', line):
                op = int(m.group(1), 16)
                if op in found or i >= len(code) or code[i][m.start():m.end()].strip():
                    continue
                if re.sub(r'#|\"\"\"|\[[CIU]\]|\b(S2C|C2S)\b|\s', '', line[:m.start()]):
                    continue                        # mentioned mid-sentence, not a layout line
                text = [line[m.start():].strip().strip('"').strip()]
                for nxt in lines[i + 1:i + 8]:
                    s = nxt.strip()
                    if (not s or s.startswith('"""') or s.endswith('"""') and len(s) < 4
                            or re.match(r'(#\s*)?(S2C|C2S|0[xX]0[0-9a-fA-F]{3})\b', s)
                            or not (s.startswith('#') or not code[lines.index(nxt, i + 1)].strip())):
                        break
                    text.append(s.lstrip('#').strip().strip('"'))
                body = re.sub(r'\s+', ' ', ' '.join(text))
                if re.search(r'\b(u8|u16|u32|u64|i32|f32|str16|empty|no payload|nothing)\b', body):
                    found[op] = (str(p.relative_to(SERVER)), body[:600])
    return found


def short(sym):
    return re.sub(r'\(.*', '', sym).replace('CGameSession::', '')


def main():
    notes = load_notes()
    s2c = []
    for line in (ROOT / 're/data/opcodes_s2c.tsv').read_text().splitlines():
        d, _h, addr, sym = line.split('\t')
        s2c.append((int(d), int(addr, 16), sym))
    s2c_ops = {op for op, _, _ in s2c}
    senders = []
    for line in (ROOT / 're/data/c2s_senders.tsv').read_text().splitlines():
        if line.startswith('#'):
            continue
        ops, addr, sym, callers = (line.split('\t') + [''])[:4]
        opl = [int(o, 16) for o in ops.split(',')] if ops != '?' else []
        senders.append((opl, int(addr, 16), sym, callers))
    handled = handled_c2s()
    sent = sent_s2c(s2c_ops)
    seen_in = mentions()
    srv_doc = server_layouts()

    entries = []   # (op, dir, sort, text)
    used_notes = set()
    for opl, addr, sym, callers in senders:
        name = short(sym)
        note = notes.get(('C', name), {})
        used_notes.add(('C', name))
        for op in (opl or [None]):
            if op is None:
                status = note.get('status') or 'not a world packet'
            elif note.get('status'):
                status = note['status']
            elif op in handled:
                status = 'handled (%s)' % handled[op] + (', canned reply' if handled[op] == 'menu_replies.py' else '')
            else:
                status = '**not handled**'
            head = ('0x%04X' % op) if op is not None else '—'
            lines = ['#### %s C→S %s' % (head, name),
                     '`%s` @0x%x · server: %s' % (sym, addr, status)]
            if len(opl) > 1:
                lines[-1] += ' · sends %s' % ', '.join('0x%04X' % o for o in opl)
            lines.append('- Payload: %s' % (note.get('layout') or '[U] not yet documented'))
            if note.get('drives'):
                lines.append('- Drives: %s' % note['drives'])
            if callers:
                lines.append('- Called from: %s' % callers)
            if note.get('note'):
                lines.append('- Note: %s' % note['note'])
            if op is not None and seen_in.get(op):
                lines.append('- See also: %s' % ', '.join('`%s`' % f for f in seen_in[op]))
            entries.append((op if op is not None else 0x10000, 0, name, '\n'.join(lines)))
    for op, addr, sym in s2c:
        note = notes.get(('S', op), {})
        used_notes.add(('S', op))
        files = sorted(sent.get(op, ()))
        status = note.get('status') or ('sent (%s)' % ', '.join(files) if files else '**not sent**')
        m = re.search(r'::Handle(\w+)\(', sym)
        name = m.group(1) if m else short(sym)
        lines = ['#### 0x%04X S→C %s' % (op, name),
                 '`%s` @0x%x · server: %s' % (short(sym) if '::' not in sym else sym.split('(')[0], addr, status),
                 '- Payload: %s' % (note.get('layout') or (
                     'from the server code (`%s`): %s' % srv_doc[op] if op in srv_doc and files else
                     '[U] not yet documented'))]
        if note.get('drives'):
            lines.append('- Drives: %s' % note['drives'])
        if note.get('note'):
            lines.append('- Note: %s' % note['note'])
        if seen_in.get(op):
            lines.append('- See also: %s' % ', '.join('`%s`' % f for f in seen_in[op]))
        entries.append((op, 1, name, '\n'.join(lines)))
    entries.sort(key=lambda e: (e[0], e[1], e[2]))

    n_c2s = sum(1 for e in entries if e[1] == 0 and e[0] < 0x10000)
    n_c2s_handled = sum(1 for e in entries if e[1] == 0 and 'server: handled' in e[3])
    n_s2c = sum(1 for e in entries if e[1] == 1)
    n_s2c_sent = sum(1 for e in entries if e[1] == 1 and 'server: sent' in e[3])
    n_doc = sum(1 for e in entries if '[U] not yet documented' not in e[3])
    out = [HEADER.format(n_c2s=n_c2s, n_c2s_handled=n_c2s_handled, n_s2c=n_s2c, n_s2c_sent=n_s2c_sent,
                         n_doc=n_doc, n_all=len(entries))]
    area = None
    for op, _d, _n, text in entries:
        a = area_of(op) if op < 0x10000 else 'Senders without a world opcode (web/lobby)'
        if a != area:
            out.append('\n## %s\n' % a)
            area = a
        out.append(text + '\n')
    unused = sorted(k for k in notes if k not in used_notes)
    if unused:
        print('notes without an entry:', unused, file=sys.stderr)
    (ROOT / 'docs/PROTOCOL.md').write_text('\n'.join(out))
    print('docs/PROTOCOL.md: %d entries, %d documented' % (len(entries), n_doc))


HEADER = """# Client protocol reference (every opcode)

Generated by `python3 re/tools/protocol_doc.py` from the client's send/handler tables, the
decompile cache (`re/data/dec/<address>.c`), the hand-written notes in `re/data/protocol_notes.md`
and the live server code. **Edit the notes, not this file**, and rerun the script after server
changes so the status column stays true. Framing, checksums and the login/world-entry layouts in
detail: [../PROTOCOL.md](../PROTOCOL.md); item records: [ITEM_PACKET.md](ITEM_PACKET.md).

Conventions: little-endian; `str16` = u16 byte length + bytes, no terminator; `guid` = u64;
`[C]` read from the decompiled client, `[I]` inferred, `[U]` unknown. Field names come from the
client's parameter/variable use; where a payload is read by a helper (e.g. `CArena::Load...`)
the helper's address is given. S2C "server: sent" means the opcode appears in a send/reply call or
constant in `server/ocserver` (it may still be a fixed/canned payload); C2S "handled" means
`WorldSession.handlers` has the opcode.

Coverage: {n_c2s} C→S send paths ({n_c2s_handled} handled by the server), {n_s2c} S→C handlers
({n_s2c_sent} sent by the server); {n_doc}/{n_all} entries have a documented payload.
"""

if __name__ == '__main__':
    main()
