"""Bag and bank sizes, bag upgrades and the bag's auto-sort.

[C] ItemStorage keeps four capacities (LoadFromCreatePacket @0x100121498 reads them from 0x0AC8:
+0xef8 bag, +0xefc gem bag, +0xf00 bank, +0xf04 gem bank) and FindFreeInventorySubSlot
@0x100120dd0 places items from the base slot table @0x100d101bc: bag 21, gem bag 243, bank 142,
gem bank 364. The bag UI shows capacity / 12 pages, so the old fixed 120 slots made 10 pages.

[C data] storage_upgrade (storage_upgrade.json, game_data.build_storage_upgrades): col1 storage
type (0 bag, 1 bank), col2 which of its two kinds (0 items, 1 gems), col7 size before, col3 size
after, col4 currency (5 = runes: paid in Hero Emblems, see HERO_EMBLEM; else money), col5 price. The smallest "before" per kind is the
start size: bag 12, gem bag 12, bank 24, gem bank 24 [I: that start sizes are the first rows].
[C] DlgStorageBox::DoUpgradeStorage @0x1002ce9f0 sends 0x0310 (CGameSession::SendItemStorageUpgrade
@0x10004afd8): u32 col1, u32 col2, u32 col3. HandleItemStorageUpgradeResp @0x10004fce0 reads
u32 type, u32 kind, u32 new capacity and shows "bag/bank expanded".

Sort: C2S 0x032A SendItemStorageSortItems (u8, 1 from the bag's sort button); S2C 0x032B
HandleItemStorageSortItems @0x10004fbb8 (u8: bit 0 ends the sort animation). The server reorders
the bag with 0x0314 swaps (HandleItemSwapSlot), one per move.
"""
import json
import logging
import struct
from pathlib import Path

from .protocol import character as ch
from .protocol.item import BAG_START, BAG_END, build_item_swap_slot

log = logging.getLogger(__name__)

BAG, BANK = 0, 1
KIND_NAMES = ('bag', 'gem_bag', 'bank', 'gem_bank')
GEM_CURRENCY = 5                       # [C data] storage_upgrade col 4: priced in runes
# Owner rule (2026-10-20): no pay-to-win, no runes. Rune prices are paid in Hero Emblems
# (item 10946), one emblem per rune [I].
HERO_EMBLEM = 10946
BAG_SLOTS = BAG_END - BAG_START        # 120: the bag slot range the client accepts [C] IsBagSlot
STEP = 6                               # [C data] every bag upgrade adds 6 slots
SORT_DONE = 0x032B

STORAGE_TABLE = """
CREATE TABLE IF NOT EXISTS character_storage (
    character_guid INTEGER PRIMARY KEY REFERENCES characters(guid),
    bag INTEGER NOT NULL, gem_bag INTEGER NOT NULL, bank INTEGER NOT NULL, gem_bank INTEGER NOT NULL
);
"""


def load_upgrades(server):
    rows = getattr(server, 'storage_upgrades', None)
    if rows is None:
        path = Path(server.cfg.gameplay_data_path).with_name('storage_upgrade.json')
        rows = json.loads(path.read_text()) if path.exists() else []
        server.storage_upgrades = rows
    return rows


def start_sizes(upgrades):
    """(bag, gem bag, bank, gem bank) start sizes: the smallest size each kind upgrades from."""
    out = [12, 12, 24, 24]                                  # [C data] when the table is absent
    for i in range(4):
        froms = [r['from'] for r in upgrades if (r['type'], r['kind']) == divmod(i, 2)]
        if froms:
            out[i] = min(froms)
    return out


def sizes(db, server, character_guid):
    """The character's four capacities. First use stores the start sizes, with the bag grown
    (in upgrade steps) to cover every item already in it, so nothing gets hidden."""
    with db._lock:
        row = db.conn.execute("SELECT bag, gem_bag, bank, gem_bank FROM character_storage "
                              "WHERE character_guid = ?", (character_guid,)).fetchone()
        if row is not None:
            return list(row)
        out = start_sizes(load_upgrades(server))
        used = [r['slot'] - BAG_START for r in db.list_items(character_guid)
                if BAG_START <= r['slot'] < BAG_END]
        if used:
            need = max(used) + 1
            while out[0] < need:
                out[0] += STEP
        out[0] = min(out[0], BAG_SLOTS)
        db.conn.execute("INSERT INTO character_storage VALUES (?, ?, ?, ?, ?)", (character_guid, *out))
        db.conn.commit()
        return out


def set_size(db, character_guid, index, value):
    with db._lock:
        db.conn.execute(f"UPDATE character_storage SET {KIND_NAMES[index]} = ? WHERE character_guid = ?",
                        (value, character_guid))
        db.conn.commit()


def parse_upgrade(payload):
    """0x0310: u32 storage type (0 bag, 1 bank), u32 kind (0 items, 1 gems), u32 size wanted."""
    return struct.unpack_from('<III', payload)


def build_upgrade_resp(storage_type, kind, capacity):
    return struct.pack('<III', storage_type, kind, capacity)


def sort_key(row, raw):
    """[I] by item class, subclass, quality (high first), entry, then bigger stacks first."""
    return (int(raw.get('1') or 0), int(raw.get('2') or 0), -int(raw.get('5') or 0), row['entry_id'], -row['count'])


class Storage:
    def __init__(self, session):
        self.s = session

    def sizes(self):
        return sizes(self.s.db, self.s.server, self.s.selected_guid)

    def on_upgrade(self, payload):
        if self.s.selected_guid is None:
            return
        storage_type, kind, wanted = parse_upgrade(payload)
        index = storage_type * 2 + kind
        if storage_type not in (BAG, BANK) or kind not in (0, 1):
            return
        current = self.sizes()[index]
        row = next((r for r in load_upgrades(self.s.server) if (r['type'], r['kind'], r['from'], r['to'])
                    == (storage_type, kind, current, wanted)), None)
        if row is None or (index == 0 and wanted > BAG_SLOTS):
            log.info('%s storage upgrade %s %d -> %d refused (no such step)', self.s.peer,
                     KIND_NAMES[index], current, wanted)
            return
        if self.s.gameplay is None:
            return
        if row['currency'] == GEM_CURRENCY:
            have = sum(r['count'] for r in self.s.db.list_items(self.s.selected_guid)
                       if r['entry_id'] == HERO_EMBLEM and BAG_START <= r['slot'] < BAG_END)
            if have < row['price']:
                log.info('%s storage upgrade %s: %d emblems < %d', self.s.peer, KIND_NAMES[index], have, row['price'])
                return
            self.s.gameplay.quests._take_items({HERO_EMBLEM: row['price']})
            set_size(self.s.db, self.s.selected_guid, index, wanted)
            self.s.send(0x0311, build_upgrade_resp(storage_type, kind, wanted))
            log.info('%s %s %d -> %d for %d Hero Emblems', self.s.peer, KIND_NAMES[index], current, wanted, row['price'])
            return
        money = self.s.gameplay.npcs.money()
        if money < row['price']:
            log.info('%s storage upgrade %s: %d money < %d', self.s.peer, KIND_NAMES[index], money, row['price'])
            return
        self.s.gameplay.npcs.set_money(money - row['price'])
        set_size(self.s.db, self.s.selected_guid, index, wanted)
        self.s.send(0x0311, build_upgrade_resp(storage_type, kind, wanted))
        log.info('%s %s %d -> %d for %d money', self.s.peer, KIND_NAMES[index], current, wanted, row['price'])

    def on_sort(self, payload):
        """Pack the bag from slot 21 in sort_key order, sending one 0x0314 per swap."""
        if self.s.selected_guid is None or not self.s.world_ready:
            return
        catalog = getattr(self.s.server, 'item_catalog', {})
        bag = [r for r in self.s.db.list_items(self.s.selected_guid) if BAG_START <= r['slot'] < BAG_END]
        order = sorted(bag, key=lambda r: sort_key(r, (catalog.get(r['entry_id']) or {}).get('raw') or {}))
        at = {r['slot']: r['guid'] for r in bag}                 # slot -> guid as the client sees it
        where = {g: s for s, g in at.items()}
        moves = 0
        for i, row in enumerate(order):
            dst, src = BAG_START + i, where[row['guid']]
            if src == dst:
                continue
            other = at.get(dst)
            self.s.db.move_item(self.s.selected_guid, row['guid'], dst)
            self.s.send(0x0314, build_item_swap_slot(row['guid'], src, other or 0, dst))
            at[dst], where[row['guid']] = row['guid'], dst
            if other:
                at[src], where[other] = other, src
            else:
                del at[src]
            moves += 1
        self.s.send(SORT_DONE, b'\x01')
        log.info('%s sorted the bag: %d items, %d moves', self.s.peer, len(order), moves)
