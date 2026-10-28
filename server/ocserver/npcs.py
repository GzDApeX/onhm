"""Non-hostile NPCs: spawning at shipped positions, talking (gossip) and vendors.

Wire layouts and client addresses are in protocol/npc.py and protocol/creature.py.
Classification [I data]: a creature template is an NPC when creature_proto col 11 (the
interaction flag word the client reads at creature+0x630) is non-zero, col 56 (its String_Menu
gossip text) is non-zero, or it starts/finishes a quest (creature_quest_starter/_finisher).
NPCs are sent with team 0, the hero's team, so the client cannot attack them. Templates whose
creature_proto col 6 reaction is 1 (friendly: guards, monks, horses, sailors without flags) are
ambient NPCs: spawned the same way, but interactive NPCs (flags, gossip or quests) take the
gameplay_max_npcs slots first [I policy]; town centres hold up to 94 NPC spawns within 120 units.
Gossip [I data]: creature_proto col 56 is a chat_menu id (game_data.build_npc_data): its String_Menu
text, the chat menus its link_menu=1..6 links open and the scripts its script=1..6 links run
(gossip_scripts.py: teleports, quest items, NPCs turning hostile). The client sends the
String_Menu id back with menu links but only the script number with script links
(DlgNPCChat::HyperlinkCallback @0x100281720), so the chat menu last shown is kept per NPC.
"back" and the first hello show the root menu. Without chat_menus in npcs.json (old data) a
link_menu=N leads to String_Menu id (current + N), as before.
Quest phasing: NPCs listed in the APK's creature_visibleifquest appear only in the hero's phase
(gameplay.shown, server_tables.py), re-checked on every 3 s refresh.
[C data] Vendor stock: creature_proto col 55 lists the vendor's sell-program ids
("46,138," -> creature_machant_sell_program 46 and 138); 384 of 390 vendor templates carry
valid ids there, every non-vendor has "0". Config gameplay_vendor_programs overrides it per entry.
Buy/sell prices are the client's own (protocol/npc.py buy_price/sell_price); interaction range
is local policy.
"""
import json
import logging
import math
import time
from pathlib import Path

from .protocol import character as ch
from .protocol import npc as proto
from .protocol.creature import build_creature_create
from .protocol.item import build_inventory_init, build_item_object_create, build_object_remove

log = logging.getLogger(__name__)

INTERACT_RANGE = 20.0   # [I policy] the client only sends these after its own range check
NPC_HP = 100            # [I] NPCs are not attackable; HP only fills the target frame


def load_npc_data(server):
    """npcs.json beside gameplay.json (game_data.build_npc_data), cached on the server."""
    data = getattr(server, 'npc_data', None)
    if data is None:
        path = Path(server.cfg.gameplay_data_path).with_name('npcs.json')
        data = json.loads(path.read_text()) if path.exists() else {}
        server.npc_data = data
    return data


def is_interactive(template, quest_npcs=frozenset()):
    raw = template.get('raw', {})
    return bool(int(raw.get('11', 0)) or int(raw.get('56', 0)) or template['id'] in quest_npcs)


def is_npc(template, quest_npcs=frozenset()):
    """Interactive NPCs plus friendly (col 6 == 1) ambient ones; see gameplay.reaction."""
    return is_interactive(template, quest_npcs) or int(template.get('raw', {}).get('6', 0) or 0) == 1


class Npcs:
    def __init__(self, session, data):
        self.s = session
        extra = load_npc_data(session.server)
        self.quest_npcs = frozenset(extra.get('quest_npcs', ()))
        self.menus = frozenset(extra.get('gossip_menus', ()))
        self.programs = extra.get('sell_programs', {})
        self.chats = {int(k): v for k, v in extra.get('chat_menus', {}).items()}
        self.scripts = {int(k): v for k, v in extra.get('gossip_scripts', {}).items()}
        self.hidden = {}            # guid -> monotonic time an NPC turned hostile comes back
        self.templates = {r['id']: r for r in data['creatures']
                          if is_npc(r, self.quest_npcs)}
        # quest spawns marked hostile (quests.json) are wildlife copies of an NPC: gameplay.py's
        self.spawns = [r for r in data['spawns'] if r['entry'] in self.templates and not r.get('hostile')]
        self.interactive = frozenset(e for e, r in self.templates.items()
                                     if is_interactive(r, self.quest_npcs))
        self.visible = {}

    def is_npc_template(self, template):
        return template['id'] in self.templates

    def reset(self):
        self.visible.clear()

    def refresh(self):
        pos = self.s.hero_pos
        radius = self.s.cfg.gameplay_spawn_radius
        game = getattr(self.s, 'gameplay', None)
        shown = game.shown if game is not None else (lambda entry: True)
        now = time.monotonic()
        for guid, until in list(self.hidden.items()):
            if until <= now:
                del self.hidden[guid]
        for guid, npc in list(self.visible.items()):
            if math.dist(pos, npc['pos']) > radius * 2 or not shown(npc['entry']) or guid in self.hidden:
                self.s.send(0x009c, build_object_remove(guid))
                del self.visible[guid]
        nearest = []
        for row in self.spawns:
            if row['map'] != self.s.map_id or not shown(row['entry']):
                continue
            guid = (0x40a << 32) | row['id']
            point = (row['x'], row['y'], row['z'])
            distance = math.dist(pos, point)
            if distance <= radius and guid not in self.visible and guid not in self.hidden:
                ambient = row['entry'] not in self.interactive
                nearest.append((ambient, distance, row['id'], guid, row['entry'], point))
        for ambient, _, _, guid, entry, point in sorted(nearest):
            if len(self.visible) >= self.s.cfg.gameplay_max_npcs:
                # An interactive NPC coming into range replaces the farthest ambient one.
                far = max(((math.dist(pos, n['pos']), g) for g, n in self.visible.items()
                           if n['entry'] not in self.interactive), default=None)
                if ambient or far is None:
                    break
                self.s.send(0x009c, build_object_remove(far[1]))
                del self.visible[far[1]]
            self.spawn(entry, point, guid)

    def spawn(self, entry, pos, guid):
        template = self.templates[entry]
        raw = template['raw']
        level = max(1, min(80, int(raw.get('4', 1))))
        flags = int(raw.get('11', 0))
        self.visible[guid] = dict(entry=entry, pos=pos, flags=flags, menu=int(raw.get('56', 0)))
        self.s.send(0x0094, build_creature_create(
            guid, entry, template['name_id'], self.s.map_id, pos, level, NPC_HP, team=0,
            display_id=template.get('display_id', 0), npc_flags=flags))
        return guid

    def near(self, guid):
        npc = self.visible.get(guid)
        if npc is None or not self.s.world_ready:
            return None
        if math.dist(self.s.hero_pos, npc['pos']) > INTERACT_RANGE:
            log.info('%s NPC %#x out of range', self.s.peer, guid)
            return None
        return npc

    def hide(self, guid, seconds):
        """Take an NPC out of this hero's view for a while (gossip_scripts: turned hostile)."""
        self.hidden[guid] = time.monotonic() + seconds
        if self.visible.pop(guid, None) is not None:
            self.s.send(0x009c, build_object_remove(guid))

    # -- gossip -------------------------------------------------------------
    def text(self, chat):
        """The String_Menu id chat menu `chat` shows (0: none the client has)."""
        string = self.chats[chat][0] if chat in self.chats else 0
        return string if string in self.menus else 0

    def root_menu(self, npc):
        if self.chats:
            npc['chat'] = npc['menu'] if npc['menu'] in self.chats else None
            return self.text(npc['menu'])
        return npc['menu'] if npc['menu'] in self.menus else 0

    def hello(self, guid):
        npc = self.near(guid)
        if npc is not None:
            self.s.send(0x0517, proto.build_gossip(guid, self.root_menu(npc)))

    def choose(self, guid, link, kind, menu):
        npc = self.near(guid)
        if npc is None:
            return
        chat = self.chats.get(npc.get('chat'))
        if kind == proto.GOSSIP_KIND_SCRIPT:
            from . import gossip_scripts
            script = chat[1][link - 1] if chat and 1 <= link <= len(chat[1]) else 0
            if script and gossip_scripts.run(self.s, npc, guid, script, self.scripts.get(script, {})):
                self.s.send(0x0517, proto.build_gossip(guid, 0))
                return
            if self.s.travel.gossip_script(npc, link):
                self.s.send(0x0517, proto.build_gossip(guid, 0))
                return
        if chat and kind == proto.GOSSIP_KIND_MENU and 1 <= link <= len(chat[2]) and self.text(chat[2][link - 1]):
            npc['chat'] = chat[2][link - 1]
            self.s.send(0x0517, proto.build_gossip(guid, self.text(npc['chat'])))
            return
        target = menu + link if kind == proto.GOSSIP_KIND_MENU and link > 0 and menu and not self.chats else 0
        if target not in self.menus:
            log.info('%s gossip %#x link=%d kind=%d menu=%d not modelled; closing',
                     self.s.peer, guid, link, kind, menu)
            target = 0
        self.s.send(0x0517, proto.build_gossip(guid, target))

    # -- vendors ------------------------------------------------------------
    def stock(self, npc):
        """Tabs of (entry, raw) for this vendor: config override, else creature_proto col 55."""
        catalog = getattr(self.s.server, 'item_catalog', {})
        tabs = []
        for program in self.vendor_programs(npc['entry'])[:proto.TAB_LIMIT]:
            items, seen = [], set()
            for entry in self.programs.get(str(program), []):
                if entry in catalog and entry not in seen:
                    seen.add(entry)
                    items.append((entry, catalog[entry].get('raw') or {}))
            tabs.append(items)
        return tabs

    def vendor_programs(self, entry):
        override = self.s.cfg.gameplay_vendor_programs.get(str(entry))
        if override is not None:
            return list(override)
        raw = self.templates.get(entry, {}).get('raw', {})
        return [int(p) for p in str(raw.get('55', '')).split(',') if p.strip().isdigit() and int(p) > 0]

    def open_vendor(self, guid):
        npc = self.near(guid)
        if npc is not None and npc['flags'] & proto.FLAG_VENDOR:
            self.s.send(0x0329, proto.build_merchandise(self.stock(npc)))

    def set_money(self, value):
        self.s.db.update_character(self.s.selected_guid, {'money': value})
        self.s.gm.set_fields({ch.F_MONEY: value})

    def money(self):
        return self.s.hero_fields.get(ch.F_MONEY, 0)

    def buy(self, guid, tab, slot, entry, count):
        npc = self.near(guid)
        tabs = self.stock(npc) if npc is not None and npc['flags'] & proto.FLAG_VENDOR else []
        goods = tabs[tab] if tab < len(tabs) else []
        if count != 1 or slot >= len(goods) or goods[slot][0] != entry:
            log.info('%s buy rejected: vendor %#x tab %d slot %d entry %d count %d',
                     self.s.peer, guid, tab, slot, entry, count)
            return self.s.send(0x0326, proto.build_buy_respon(proto.RESULT_FAILED))
        price = proto.buy_price(goods[slot][1], count)
        if price > self.money():
            return self.s.send(0x0326, proto.build_buy_respon(proto.RESULT_FAILED))
        try:
            item = self.s.db.add_item(self.s.selected_guid, entry, count)
        except (OverflowError, ValueError) as exc:
            log.info('%s buy failed: %s', self.s.peer, exc)
            return self.s.send(0x0326, proto.build_buy_respon(proto.RESULT_FAILED))
        self.set_money(self.money() - price)
        if not self.s.inventory_initialized:
            self.s.send(0x0ac8, self.s.inventory_header())
            self.s.inventory_initialized = True
        self.s.send(0x0094, build_item_object_create(
            item['guid'], entry, count, item['slot'], raw=goods[slot][1]))
        self.s.send(0x0326, proto.build_buy_respon(proto.RESULT_OK))
        log.info('%s bought entry %d for %d from %#x', self.s.peer, entry, price, guid)

    def sell(self, guid, slot, item_guid):
        npc = self.near(guid)
        row = next((r for r in self.s.db.list_items(self.s.selected_guid)
                    if r['guid'] == item_guid and r['slot'] == slot), None)
        raw = (getattr(self.s.server, 'item_catalog', {}).get(row['entry_id'], {}).get('raw') or {}
               if row is not None else {})
        price = proto.sell_price(raw, row['count']) if row is not None else 0
        if npc is None or not npc['flags'] & proto.FLAG_VENDOR or row is None or not price:
            log.info('%s sell rejected: vendor %#x slot %d item %#x', self.s.peer, guid, slot, item_guid)
            return self.s.send(0x0328, proto.build_sell_respon(proto.RESULT_FAILED))
        try:
            self.s.db.delete_bag_item(self.s.selected_guid, item_guid, slot, row['count'])
        except ValueError as exc:
            log.info('%s sell failed: %s', self.s.peer, exc)
            return self.s.send(0x0328, proto.build_sell_respon(proto.RESULT_FAILED))
        self.set_money(min(0xffffffff, self.money() + price))
        self.s.send(0x009c, build_object_remove(item_guid))
        self.s.send(0x0328, proto.build_sell_respon(proto.RESULT_OK))
        log.info('%s sold entry %d x%d for %d to %#x', self.s.peer, row['entry_id'],
                 row['count'], price, guid)


def handlers(session) -> dict:
    """C2S NPC requests for WorldSession's dispatch table (no-ops without gameplay)."""
    def npcs():
        game = session.gameplay
        return game.npcs if game is not None and session.selected_guid is not None else None

    def on(handle, parse):
        def handler(payload: bytes):
            args = parse(payload)
            from .bots import is_bot_guid
            if is_bot_guid(args[0]):                 # a party bot's menu (bot_menu.py)
                if handle == 'choose':
                    from .bot_menu import on_choose
                    on_choose(session, *args)
                return
            target = npcs()
            if target is not None:
                getattr(target, handle)(*args)
        return handler

    one = lambda payload: (proto.parse_guid(payload),)
    return {
        0x0516: on('hello', one),
        0x0518: on('choose', proto.parse_gossip_choose),
        0x0519: on('hello', one),
        0x0324: on('open_vendor', one),
        0x0325: on('buy', proto.parse_buy),
        0x0327: on('sell', proto.parse_sell),
    }
