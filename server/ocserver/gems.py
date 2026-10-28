"""Gem sockets on gear: unlock, embed, remove, and combining three gems into the next tier.

[C] Every item has 3 sockets in its create body (protocol/item.py socket_fields): a state
(1 locked, 0 open, else the embedded gem's entry) and a colour 1..3 that the gem's colour
(items col 115: 1 Zircon, 2 Malachite, 3 Crystal) must match (CGemEmbed::_SendEmbed
@0x100332520). Gem level is col 114, the next tier col 116 [C data].

C2S 0x0A79 SendUnlockItemSock: u32 item slot, u32 socket (1..3)  -> S2C 0x0A7D HandleUnlockItemSock
    @0x10002a5c8: u32 1 (ok) + u32 slot + u32 socket (the socket opens), anything else "unlock error".
C2S 0x0A7A SendEmbedItemGem: u32 item slot, u32 socket, u32 gem slot -> S2C 0x0A7E
    HandleEmbedItemGem @0x10002a744: u32 4 (ok) + u32 slot + u32 socket + u32 new state (the gem),
    0x11 = "only one Legendary Unique Gem" (string 0x828), else "embed error".
C2S 0x0A7B SendRemoveItemGem: u32 item slot, u32 socket -> S2C 0x0A7F HandleRemoveItemGem
    @0x10002a8f4: u32 10 (ok) + u32 slot + u32 socket, 9 = string 0x20d8, else "remove gem error".
C2S 0x0A7C SendGemCombine: u32 gem slot, u32 [U] -> S2C 0x0A80 HandleGemCombine @0x10002aa88:
    u32 code to CGemCombined::_ShowErrMsg (0 = success [I], else failed).
Costs [C data from the client]: unlocking the n-th socket of an item takes 150 gold, then 1, then
3 Drilling Cones 10078 (DAT_100d144a8, CGemEmbed::_GetNeedUnlockToolNum); removing a gem of level
1..7 takes 1, 3, 5, 10, 20, 0, 30 Removal Pliers 10079 (DAT_100d144b4) and gives the gem back;
combining takes 3 of the same gem ("Combine 3 of the same Gems") and succeeds with 80, 40, 40, 1 %
for levels 1..4 (DAT_100d14434, CGemCombined::_SetRateLevel); the 3 gems are used either way [I].
Policy [owner, 2026-10-28]: every socket is unlocked and inlay / removal are free: gear (items
col 1 = 2/4) of quality 2 or better has 3 open sockets coloured by its entry (protocol/item.py
default_sockets, so every item body agrees; sockets saved locked earlier read as open), unlock
answers OK without a cost, removal takes no Removal Pliers (it needs a free bag slot for the gem).
The client's prices above are kept for reference only. Other items have no sockets (state 0,
colour 0: nothing fits). Embedded gems on worn gear add their stats (items col 28..45) to the
hero's (session._hero_stats); one Legendary gem (quality 6) at a time over the worn gear (0x11).
The Legendary gems' Gear Mastery procs (items col 58: "ranged attacks have a chance to trigger
Absolute Flame...") are proc spells like the set bonus procs (proc_spells -> session.gem_spells ->
spellcast.SpellCaster.procs). Party bots have no sockets, so neither gem stats nor gem procs.
"""
import json
import logging
import random

from . import economy
from .protocol.item import SOCKETS, default_sockets
from .protocol.packet import PacketReader

log = logging.getLogger("ocserver.gems")

LOCKED, OPEN = 1, 0
DRILLING_CONE, REMOVAL_PLIERS = 10078, 10079
UNLOCK_COST = ((1_500_000, None), (1, DRILLING_CONE), (3, DRILLING_CONE))   # (amount, item or money)
REMOVE_COST = (1, 3, 5, 10, 20, 0, 30)
COMBINE_RATE = (80, 40, 40, 1)
GEM_CLASS = 3
OK_UNLOCK, OK_EMBED, OK_REMOVE, OK_COMBINE, FAIL_COMBINE = 1, 4, 10, 0, 1
ERR_LEGENDARY = 0x11
LEGENDARY_QUALITY = 6
ERROR = 0                # [I] any other code shows the client's "... error %d"

TABLE = """
CREATE TABLE IF NOT EXISTS item_sockets (
    item_guid INTEGER PRIMARY KEY, sockets TEXT NOT NULL
);
"""


def ensure_table(db):
    with db._lock:
        if not getattr(db, '_gem_table', False):
            db.conn.executescript(TABLE)
            db._gem_table = True




def stored(db, item_guid):
    ensure_table(db)
    with db._lock:
        row = db.conn.execute('SELECT sockets FROM item_sockets WHERE item_guid = ?', (item_guid,)).fetchone()
    return [tuple(s) for s in json.loads(row[0])] if row else None


def save(db, item_guid, sockets):
    ensure_table(db)
    with db._lock, db.conn:
        db.conn.execute('INSERT OR REPLACE INTO item_sockets VALUES (?, ?)', (item_guid, json.dumps(sockets)))


def sockets_for(session, row):
    """The item row's 3 (state, colour) pairs, or None (the body's zeros)."""
    have = stored(session.db, row['guid'])
    if have is not None:
        return [(OPEN if state == LOCKED else state, colour) for state, colour in have]   # all unlocked
    return default_sockets(row['entry_id'], economy.raw_of(session.server, row['entry_id']))


def is_legendary(raw):
    """[C data] the Legendary Lava gems are quality 6 (items col 5); the client allows one
    "Legendary Unique Gem" (code 0x11, string 0x828)."""
    return int((raw or {}).get('5') or 0) >= LEGENDARY_QUALITY


def gem_stats(session, row):
    """(stat, value) pairs of the gems embedded in an item row (items col 28..45 like gear)."""
    from .hero_stats import ITEM_STAT_COLUMNS
    out = []
    for state, _ in sockets_for(session, row) or ():
        if state > LOCKED:
            raw = economy.raw_of(session.server, state) or {}
            for type_col, value_col in ITEM_STAT_COLUMNS:
                stat, value = int(raw.get(str(type_col)) or 0), int(raw.get(str(value_col)) or 0)
                if stat and value:
                    out.append((stat, value))
    return out


def proc_spells(session, rows, book):
    """The Gear Mastery proc spells (items col 58, aura 15: procs.py) of the gems embedded in the
    worn item `rows`: the Legendary Lava gems (one at a time, see above)."""
    out = []
    for row in rows if book is not None else ():
        for state, _ in sockets_for(session, row) or ():
            if state > LOCKED:
                spell = book.get(int((economy.raw_of(session.server, state) or {}).get('58') or 0))
                if spell is not None and any(e.aura and e.type == 15 for e in spell.effects):
                    out.append(spell)
    return out


def gem_level(raw):
    return int(raw.get('114') or 0)


class Gems:
    def __init__(self, session, rng=random):
        self.s = session
        self.rng = rng

    def row_at(self, slot):
        return next((r for r in self.s.db.list_items(self.s.selected_guid) if r['slot'] == slot), None)

    def ready(self):
        return self.s.selected_guid is not None and self.s.world_ready

    def reply(self, opcode, *words):
        self.s.send(opcode, b''.join(w.to_bytes(4, 'little') for w in words))

    def item_sockets(self, slot, socket):
        row = self.row_at(slot)
        sockets = sockets_for(self.s, row) if row is not None else None
        if sockets is None or not 1 <= socket <= SOCKETS:
            return row, None
        return row, list(sockets)

    def on_unlock(self, payload):
        if not self.ready():
            return
        r = PacketReader(payload)
        slot, socket = r.u32(), r.u32()
        row, sockets = self.item_sockets(slot, socket)
        if sockets is None:
            return self.reply(0x0A7D, ERROR)
        if sockets[socket - 1][0] != LOCKED:                          # already open: say so, harmless
            return self.reply(0x0A7D, OK_UNLOCK, slot, socket)
        sockets[socket - 1] = (OPEN, sockets[socket - 1][1])        # free (FREE policy above)
        save(self.s.db, row['guid'], sockets)
        self.reply(0x0A7D, OK_UNLOCK, slot, socket)
        log.info('%s unlocked socket %d of item %#x', self.s.peer, socket, row['guid'])

    def on_embed(self, payload):
        if not self.ready():
            return
        r = PacketReader(payload)
        slot, socket, gem_slot = r.u32(), r.u32(), r.u32()
        row, sockets = self.item_sockets(slot, socket)
        gem = self.row_at(gem_slot)
        raw = economy.raw_of(self.s.server, gem['entry_id']) if gem is not None else {}
        if (sockets is None or gem is None or sockets[socket - 1][0] != OPEN
                or int(raw.get('1') or 0) != GEM_CLASS or int(raw.get('115') or 0) != sockets[socket - 1][1]):
            return self.reply(0x0A7E, ERROR)
        if is_legendary(raw) and self.legendary_worn(row):
            return self.reply(0x0A7E, ERR_LEGENDARY)                   # "only one Legendary Unique Gem"
        if not economy.take_from_bag(self.s.db, self.s.selected_guid, gem['entry_id'], 1, self.s) \
                and not self._take_exact(gem):
            return self.reply(0x0A7E, ERROR)
        sockets[socket - 1] = (gem['entry_id'], sockets[socket - 1][1])
        save(self.s.db, row['guid'], sockets)
        self.reply(0x0A7E, OK_EMBED, slot, socket, gem['entry_id'])
        log.info('%s embedded gem %d in socket %d of item %#x', self.s.peer, gem['entry_id'], socket, row['guid'])
        self.restat(row)

    def legendary_worn(self, target):
        """A Legendary gem already sits in the worn gear (or in `target`, worn or not)."""
        from .protocol.item import EQUIP_START, EQUIP_END
        for r in self.s.db.list_items(self.s.selected_guid):
            if EQUIP_START <= r['slot'] < EQUIP_END or r['guid'] == target['guid']:
                for state, _ in sockets_for(self.s, r) or ():
                    if state > LOCKED and is_legendary(economy.raw_of(self.s.server, state)):
                        return True
        return False

    def restat(self, row):
        """Embedded gems count on worn gear (session._hero_stats): refresh after a change."""
        from .protocol.item import EQUIP_START, EQUIP_END
        if EQUIP_START <= row['slot'] < EQUIP_END:
            self.s.refresh_hero_stats()

    def _take_exact(self, gem):
        """A gem outside the bag (gem bag slots): take it from its own stack."""
        from .protocol.item import build_item_count, build_object_remove
        left = gem['count'] - 1
        with self.s.db._lock, self.s.db.conn:
            if left:
                self.s.db.conn.execute('UPDATE items SET count = ? WHERE guid = ?', (left, gem['guid']))
            else:
                self.s.db.conn.execute('DELETE FROM items WHERE guid = ?', (gem['guid'],))
        self.s.send(0x031C if left else 0x009C,
                    build_item_count(gem['slot'], gem['guid'], left) if left else build_object_remove(gem['guid']))
        return True

    def on_remove(self, payload):
        if not self.ready():
            return
        r = PacketReader(payload)
        slot, socket = r.u32(), r.u32()
        row, sockets = self.item_sockets(slot, socket)
        if sockets is None or sockets[socket - 1][0] in (LOCKED, OPEN):
            return self.reply(0x0A7F, ERROR)
        gem = sockets[socket - 1][0]
        if self.s.db.next_free_slot(self.s.selected_guid) is None:     # free; the gem needs a bag slot
            return self.reply(0x0A7F, ERROR)
        sockets[socket - 1] = (OPEN, sockets[socket - 1][1])
        save(self.s.db, row['guid'], sockets)
        economy.give(self.s, gem, 1)
        self.reply(0x0A7F, OK_REMOVE, slot, socket)
        log.info('%s removed gem %d from socket %d of item %#x', self.s.peer, gem, socket, row['guid'])
        self.restat(row)

    def on_combine(self, payload):
        if not self.ready():
            return
        r = PacketReader(payload)
        slot = r.u32()
        gem = self.row_at(slot)
        raw = economy.raw_of(self.s.server, gem['entry_id']) if gem is not None else {}
        nxt = int(raw.get('116') or 0)
        level = gem_level(raw)
        if (gem is None or int(raw.get('1') or 0) != GEM_CLASS or not nxt
                or economy.count_in_bag(self.s.db, self.s.selected_guid, gem['entry_id']) < 3
                and gem['count'] < 3):
            return self.reply(0x0A80, FAIL_COMBINE)
        if not economy.take_from_bag(self.s.db, self.s.selected_guid, gem['entry_id'], 3, self.s):
            for _ in range(3):
                self._take_exact(self.row_at(slot))
        rate = COMBINE_RATE[level - 1] if 1 <= level <= len(COMBINE_RATE) else 0
        if self.rng.random() * 100 < rate:
            economy.give(self.s, nxt, 1)
            self.reply(0x0A80, OK_COMBINE)
            log.info('%s combined 3 x %d into %d (%d%%)', self.s.peer, gem['entry_id'], nxt, rate)
        else:
            self.reply(0x0A80, FAIL_COMBINE)
            log.info('%s gem combine of %d failed (%d%%)', self.s.peer, gem['entry_id'], rate)


def of(session):
    if getattr(session, '_gems', None) is None or session._gems.s is not session:
        session._gems = Gems(session)
    return session._gems


def handlers(session) -> dict:
    return {
        0x0A79: lambda p: of(session).on_unlock(p),
        0x0A7A: lambda p: of(session).on_embed(p),
        0x0A7B: lambda p: of(session).on_remove(p),
        0x0A7C: lambda p: of(session).on_combine(p),
    }
