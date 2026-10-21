"""Talent presets: eight named talent layouts per hero, saved and applied from the Talent window.

Wire [C] (layouts from the client's own builder and validator):
  C2S 0x0B20 CGameSession::RequestTalentPreset @0x10006b0b0, body by FUN_10006b270: u8 1, u8 op,
      u32 seq (session+0x40c + 1), u64 session key (0 for op 0), u8 page, u8 name length, name.
      ops: 0 open the session, 1 list (DlgTalent::RequestPresetListIfNeeded), 2 save page + name
      (DlgTalent::SavePreset), 3 apply page (DlgTalent::ApplyPreset), 4 [I] clear a page. Pages are
      1..8 for ops 2..4 and 0 for 0/1; names (FUN_10006dbe0) are 1..32 bytes of UTF-8, at most 8
      characters, no controls or spaces.
  S2C 0x0B21 HandleTalentPreset @0x10006c098, checked by FUN_10006c1e0 (40..328 bytes, else
      dropped): u8 1, u8 op, u32 seq echo (0 = unsolicited), u64 session key (non-zero), u32 the
      hero guid's low word (must match), u32 server seq (the client keeps the larger), u8 page,
      u8 status (2 done, 1 pending), u8 a, u8 b, u32 result, u32 0, u32 mask, u8 popcount(mask),
      u8 entry count, then entries (u8 page 1..8, u8 1 for pages 1..4 else 2, u8 has name, u8 name
      length, name). A done reply's result must be the op's code from the table @0x100d09958
      (op 0 -> 7, 1 -> 5, 2 -> 2, 3 -> 0, 4 -> 1) with a = 1 only for op 3 and b = 2 for ops 2/3;
      op 1 lists all 8 pages, op 2 returns its one page with the name; errors use result >= 1000
      with no entries and a = b = 0 (or a = 2, b = 3 for op 3); other a/b pairs are dropped.
  The client may only send requests once an unsolicited op-0 reply (seq 0, result 7) with its guid
  arrived (session+0x42a), so one is pushed at world entry; it answers with op 0, then op 1 when
  the Talent window opens (FUN_10006c818 keeps the session key and the page names).
Policy [I]: a page stores the talent ranks at save time; applying resets the talents and learns
the saved ones in tier order as far as the hero's points and the tree rules allow, then sends
0x0296 (the full talent block) and the points. Not stored for party bots (heroes only).
"""
import json
import logging
import random
import struct

from .protocol import character as ch

log = logging.getLogger(__name__)

REQUEST, REPLY = 0x0B20, 0x0B21
OP_OPEN, OP_LIST, OP_SAVE, OP_APPLY, OP_CLEAR = 0, 1, 2, 3, 4
RESULT = {OP_OPEN: 7, OP_LIST: 5, OP_SAVE: 2, OP_APPLY: 0, OP_CLEAR: 1}
DONE = 2
ERROR = 1001
PAGES = 8
HELLO_DELAY = 3.0               # [I] after the entry burst; any time before the Talent window works

TABLES = """
CREATE TABLE IF NOT EXISTS talent_presets (
    character_guid INTEGER NOT NULL,
    page           INTEGER NOT NULL,
    name           TEXT NOT NULL,
    talents        TEXT NOT NULL,
    PRIMARY KEY (character_guid, page)
);
"""


def _ready(db):
    if not getattr(db, '_preset_tables', False):
        with db._lock:
            db.conn.executescript(TABLES)
        db._preset_tables = True


def presets(db, guid):
    """{page: (name, {talent: rank})}"""
    _ready(db)
    with db._lock:
        return {p: (n, {int(k): v for k, v in json.loads(t).items()}) for p, n, t in db.conn.execute(
            'SELECT page, name, talents FROM talent_presets WHERE character_guid = ?', (guid,))}


def save(db, guid, page, name, talents):
    _ready(db)
    with db._lock, db.conn:
        db.conn.execute('INSERT OR REPLACE INTO talent_presets VALUES (?, ?, ?, ?)',
                        (guid, page, name, json.dumps({str(k): v for k, v in talents.items()})))


def clear(db, guid, page):
    _ready(db)
    with db._lock, db.conn:
        db.conn.execute('DELETE FROM talent_presets WHERE character_guid = ? AND page = ?', (guid, page))


def valid_name(name):
    """FUN_10006dbe0: 1..32 bytes, at most 8 characters, no control, space or separator characters."""
    raw = name.encode('utf-8')
    return (0 < len(raw) <= 32 and len(name) <= 8
            and all(ord(c) >= 0x20 and not 0x7f <= ord(c) <= 0x9f and not c.isspace()
                    and c not in '​‌‍‎‏    　 '
                    for c in name))


def parse_request(payload):
    """-> (op, seq, key, page, name) or None."""
    if len(payload) >= 2 and payload[0] != 1 and len(payload) >= 4 and payload[2] == 1:
        payload = payload[2:]                     # [U] tolerate a u16 length prefix
    if len(payload) < 16 or payload[0] != 1:
        return None
    op, seq, key, page, n = struct.unpack_from('<BIQBB', payload, 1)
    name = payload[16:16 + n].decode('utf-8', 'replace')
    return op, seq, key, page, name


def build_reply(op, seq, key, hero_low, server_seq, page=0, status=DONE, a=0, b=0, result=None,
                entries=()):
    """entries: [(page, name or '')]"""
    result = RESULT[op] if result is None else result
    out = [struct.pack('<BBIQIIBBBBIIIBB', 1, op, seq, key, hero_low, server_seq, page, status, a, b,
                       result, 0, 0, 0, len(entries))]
    for p, name in entries:
        raw = name.encode('utf-8')
        out.append(struct.pack('<BBBB', p, 1 if p <= 4 else 2, 1 if raw else 0, len(raw)) + raw)
    return b''.join(out)


class TalentPresets:
    def __init__(self, session):
        self.s = session
        self.key = 0
        self.seq = 0
        self.timer = None

    def hero_low(self):
        return ch.wire_guid(self.s.selected_guid) & 0xffffffff

    def talents(self):
        game = self.s.gameplay
        return game.talents if game is not None and game.book else None

    def reply(self, op, seq, **kw):
        self.seq = max(self.seq, seq)
        self.s.send(REPLY, build_reply(op, seq, self.key, self.hero_low(), self.seq, **kw))

    def error(self, op, seq, page):
        self.reply(op, seq, page=page, result=ERROR)

    def hello(self):
        """Unsolicited op-0 reply that lets the client start (session+0x42a)."""
        if self.s.selected_guid is None:
            return
        self.key = self.key or random.getrandbits(63) | 1
        self.s.send(REPLY, build_reply(OP_OPEN, 0, self.key, self.hero_low(), self.seq))

    def delayed_hello(self):
        self.timer = None
        if self.s.world_ready:
            self.hello()

    def entries(self):
        stored = presets(self.s.db, self.s.selected_guid)
        return [(p, stored[p][0] if p in stored else '') for p in range(1, PAGES + 1)]

    def on_request(self, payload):
        req = parse_request(payload)
        if req is None or self.s.selected_guid is None or not self.s.world_ready:
            return
        op, seq, key, page, name = req
        log.info('%s talent preset op %d page %d %r', self.s.peer, op, page, name)
        if op == OP_OPEN:
            self.key = self.key or random.getrandbits(63) | 1
            return self.reply(op, seq)
        if key != self.key or op not in RESULT:
            return self.reply(OP_OPEN if op not in RESULT else op, seq, page=page, result=0x4c0)  # session reset
        if op == OP_LIST:
            return self.reply(op, seq, entries=self.entries())
        if not 1 <= page <= PAGES:
            return self.error(op, seq, page)
        guid = self.s.selected_guid
        t = self.talents()
        if op == OP_SAVE:
            if t is None or not valid_name(name):
                return self.error(op, seq, page)
            save(self.s.db, guid, page, name, dict(t.learned))
            return self.reply(op, seq, page=page, b=2, entries=[(page, name)])
        if op == OP_CLEAR:
            clear(self.s.db, guid, page)
            return self.reply(op, seq, page=page)
        stored = presets(self.s.db, guid).get(page)
        if t is None or stored is None:
            return self.error(op, seq, page)
        self.apply(t, stored[1])
        self.reply(op, seq, page=page, a=1, b=2)

    def apply(self, t, layout):
        """Reset, then learn the saved ranks in passes (tiers need points in their tree first)."""
        t.learned.clear()
        self.s.db.reset_character_talents(self.s.selected_guid)
        pending = dict(layout)
        progress = True
        while pending and progress:
            progress = False
            for talent, rank in sorted(pending.items(), key=lambda kv: t.book.talents.get(kv[0], {}).get('req', 0)):
                if t.check(talent, rank) is None:
                    t.learned[talent] = rank
                    self.s.db.set_character_talent(self.s.selected_guid, talent, rank)
                    del pending[talent]
                    progress = True
        self.s.send(0x0296, t.block())
        t.send_points()
        t.g.refresh_kit()
        if pending:
            log.info('%s preset talents not learned: %s', self.s.peer, pending)


def of(session):
    p = getattr(session, '_talent_presets', None)
    if p is None:
        p = session._talent_presets = TalentPresets(session)
    return p


def handlers(session, current) -> dict:
    """C2S 0x0B20; wraps 0x004E to push the opening reply after world entry."""
    prev_004e = current[0x004E]
    presets_ = of(session)

    def on_map_loaded(payload):
        prev_004e(payload)
        if session.world_ready:
            if presets_.timer is not None:
                presets_.timer.cancel()
            presets_.timer = session.server.loop.call_later(HELLO_DELAY, presets_.delayed_hello)
    close = session.close

    def closing():
        if presets_.timer is not None:
            presets_.timer.cancel()
        close()
    session.close = closing
    return {REQUEST: presets_.on_request, 0x004E: on_map_loaded}
