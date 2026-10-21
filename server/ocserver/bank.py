"""The bank (and gem bank), moving items in and out of it, splitting stacks, and the item-info
query. Bank sizes and upgrades are storage.py's (character_storage). Wire layouts are [C]:

C2S 0x030D SendItemStorageOpenBank @0x10004c8f0: u64 banker guid (Hero::StartInteractive
    @0x1001126f8, an NPC of interaction type 9).
S2C 0x030E HandleItemStorageBank -> ItemStorage::LoadFromBankPacket @0x1001216fc: u32 bank size,
    u32 gem bank size, u32 n, n x (u64 guid, Item::LoadFromCreatePacket body); an item goes to its
    body's slot unless that slot is taken.
S2C 0x030F HandleItemStorageBankOpenClose @0x10004fc5c: u8 bit 0 opens (1) / closes the bank.
C2S 0x0313 SendSwapItem (bank slots 142..242, gem bag 243..363, gem bank 364..464 as well as the
    bag, protocol/item.py); answered 0x0314 like a bag move.
C2S 0x0322 SendSplitItem @0x10004c9dc: i32 source slot, u64 item guid, u32 count, i32 destination
    (DlgStorageBox::DoSplit @0x1002cebfc picks a free bag or bank slot itself). Answered 0x031C
    (what stays) and 0x0094 (the new stack).
C2S 0x0316 SendQueryItemProto @0x10004b124: u32 entry, u32 [U], u32 dialog (0x2b goods
    description, 0x1c item info); sent only for an entry missing from the client's own table.
S2C 0x0317 HandleQueryItemProtoRespon @0x10004e474: u32 dialog, u64 [U] (stored as the dialog's
    item guid for 0x1c); the dialog then reads its own table again, so there is nothing more the
    server can send: the reply only closes the request [I].
Policy [I]: the bank opens at any NPC within interaction range (npcs.near; the client only sends
0x030D from a banker); the gem bag and gem bank take only gems (items col 1 = 3), the bank anything.
"""
import logging
import time

from .protocol.item import (BAG_END, BAG_START, BANK_START, EQUIP_END, GEM_BAG_START, GEM_BANK_START,
                            SLOT_LIMIT, build_item_count, build_item_object_create, build_item_swap_slot,
                            parse_swap_item)
from .protocol.packet import PacketReader, PacketWriter

log = logging.getLogger("ocserver.bank")

GEM_CLASS = 3            # [C data] items col 1 of every Zircon/Malachite/Crystal


def area(slot):
    """'equip', 'bag', 'bank', 'gem_bag', 'gem_bank' or None."""
    if 0 <= slot < EQUIP_END:
        return 'equip'
    if BAG_START <= slot < BAG_END:
        return 'bag'
    if BANK_START <= slot < GEM_BAG_START:
        return 'bank'
    if GEM_BAG_START <= slot < GEM_BANK_START:
        return 'gem_bag'
    if GEM_BANK_START <= slot < SLOT_LIMIT:
        return 'gem_bank'
    return None


AREA_START = {'bag': BAG_START, 'bank': BANK_START, 'gem_bag': GEM_BAG_START, 'gem_bank': GEM_BANK_START}
AREA_SIZE_INDEX = {'bag': 0, 'gem_bag': 1, 'bank': 2, 'gem_bank': 3}


def within_capacity(slot, sizes):
    a = area(slot)
    if a not in AREA_START:
        return False
    return slot - AREA_START[a] < sizes[AREA_SIZE_INDEX[a]]


def build_bank(sizes, items):
    """items: [(guid, body bytes without the guid)]"""
    w = PacketWriter().u32(sizes[2]).u32(sizes[3]).u32(len(items))
    for guid, body in items:
        w.u64(guid).raw(body)
    return w.bytes()


def add_item_at(db, character_guid, entry, count, slot, prefix=0):
    """db.add_item, but into a given free slot."""
    with db._lock:
        try:
            db.conn.execute('BEGIN IMMEDIATE')
            if db.conn.execute('SELECT 1 FROM items WHERE character_guid = ? AND slot = ?',
                               (character_guid, slot)).fetchone():
                raise ValueError('slot taken')
            serial = db.conn.execute('SELECT value FROM item_serial WHERE id = 1').fetchone()[0] + 1
            guid = (4 << 32) | serial
            db.conn.execute('UPDATE item_serial SET value = ? WHERE id = 1', (serial,))
            db.conn.execute('INSERT INTO items (guid, character_guid, entry_id, count, slot, created_at, prefix) '
                            'VALUES (?, ?, ?, ?, ?, ?, ?)',
                            (guid, character_guid, entry, count, slot, int(time.time()), int(prefix)))
            db.conn.commit()
        except Exception:
            db.conn.rollback()
            raise
        return db.conn.execute('SELECT * FROM items WHERE guid = ?', (guid,)).fetchone()


def set_count(db, item_guid, count):
    with db._lock, db.conn:
        db.conn.execute('UPDATE items SET count = ? WHERE guid = ?', (count, item_guid))


class Bank:
    def __init__(self, session):
        self.s = session
        self.banker = 0

    def raw(self, entry):
        return (getattr(self.s.server, 'item_catalog', {}).get(entry) or {}).get('raw') or {}

    def body(self, row):
        from . import gems
        packet = build_item_object_create(row['guid'], row['entry_id'], row['count'], row['slot'],
                                          raw=self.raw(row['entry_id']), prefix=self.s.item_prefix(row),
                                          sockets=gems.sockets_for(self.s, row))
        return packet[8:]

    def near_banker(self, guid):
        game = self.s.gameplay
        return game is not None and game.npcs.near(guid) is not None

    def on_open(self, payload):
        if self.s.selected_guid is None or not self.s.world_ready:
            return
        guid = PacketReader(payload).u64()
        if self.s.gameplay is not None and not self.near_banker(guid):
            log.info('%s bank open refused: %#x is not a nearby NPC', self.s.peer, guid)
            return
        self.banker = guid
        sizes = self.s.storage.sizes()
        rows = [r for r in self.s.db.list_items(self.s.selected_guid) if area(r['slot']) in ('bank', 'gem_bank')]
        self.s.send(0x030E, build_bank(sizes, [(r['guid'], self.body(r)) for r in rows]))
        self.s.send(0x030F, b'\x01')
        log.info('%s opened the bank at %#x: %d items, sizes %s', self.s.peer, guid, len(rows), sizes[2:])

    def fits(self, row, slot):
        a = area(slot)
        if a in ('gem_bag', 'gem_bank'):
            return int(self.raw(row['entry_id']).get('1') or 0) == GEM_CLASS
        return True

    def on_swap(self, payload, fallback):
        """Bank / gem slots here; plain bag and equipment moves stay the session's."""
        if self.s.selected_guid is None:
            return
        src, dst = parse_swap_item(payload)
        if area(src) in ('bag', 'equip', None) and area(dst) in ('bag', 'equip', None):
            return fallback(payload)
        rows = {r['slot']: r for r in self.s.db.list_items(self.s.selected_guid)}
        row, other = rows.get(src), rows.get(dst)
        sizes = self.s.storage.sizes()
        if (row is None or area(src) == 'equip' or area(dst) == 'equip' or not within_capacity(dst, sizes)
                or not self.fits(row, dst) or (other is not None and not self.fits(other, src))):
            log.info('%s bank move %d -> %d refused', self.s.peer, src, dst)
            return
        self.s.db.move_item(self.s.selected_guid, row['guid'], dst)
        self.s.send(0x0314, build_item_swap_slot(row['guid'], src, other['guid'] if other else 0, dst))
        log.info('%s moved item %#x %d -> %d', self.s.peer, row['guid'], src, dst)

    def on_split(self, payload):
        if self.s.selected_guid is None or not self.s.world_ready:
            return
        r = PacketReader(payload)
        src, guid, count, dst = r.i32(), r.u64(), r.u32(), r.i32()
        rows = {x['slot']: x for x in self.s.db.list_items(self.s.selected_guid)}
        row = rows.get(src)
        if (row is None or row['guid'] != guid or not 0 < count < row['count'] or dst in rows
                or area(dst) not in AREA_START or area(src) not in AREA_START
                or not within_capacity(dst, self.s.storage.sizes()) or not self.fits(row, dst)):
            log.info('%s split refused: slot %d item %#x count %d -> %d', self.s.peer, src, guid, count, dst)
            return
        prefix = row['prefix'] if 'prefix' in row.keys() else 0
        try:
            new = add_item_at(self.s.db, self.s.selected_guid, row['entry_id'], count, dst, prefix)
        except ValueError as exc:
            return log.info('%s split failed: %s', self.s.peer, exc)
        set_count(self.s.db, guid, row['count'] - count)
        self.s.send(0x031C, build_item_count(src, guid, row['count'] - count))
        self.s.send(0x0094, build_item_object_create(new['guid'], new['entry_id'], count, dst,
                                                     raw=self.raw(new['entry_id']), prefix=self.s.item_prefix(new)))
        log.info('%s split %d of item %#x (slot %d) into slot %d', self.s.peer, count, guid, src, dst)

    def on_query_proto(self, payload):
        r = PacketReader(payload)
        entry, _extra, dialog = r.u32(), r.u32(), r.u32()
        self.s.send(0x0317, PacketWriter().u32(dialog).u64(0).bytes())
        log.info('%s item proto query for entry %d (dialog %#x): not in the client table', self.s.peer,
                 entry, dialog)


def of(session):
    if getattr(session, '_bank', None) is None or session._bank.s is not session:
        session._bank = Bank(session)
    return session._bank


def handlers(session, previous) -> dict:
    swap = previous.get(0x0313)
    return {
        0x030D: lambda p: of(session).on_open(p),
        0x0313: lambda p: of(session).on_swap(p, swap),
        0x0322: lambda p: of(session).on_split(p),
        0x0316: lambda p: of(session).on_query_proto(p),
    }
