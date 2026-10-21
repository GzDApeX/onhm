"""Group loot rules: the loot methods of the group settings, item rolls and the leader's allotment.

The methods (team settings, strings 0x1f4..0x1f7): 0 Free loot, 1 Loot in turn, 2 Team allotment,
3 Leader allotment [C strings, I: that the stored u32 is that index]. Items of the group's loot
quality (items col 5 >= groups.Group.loot_quality) or better follow the method; anything below it,
and the money, stays free for all (loot.py).

Wire layouts [C]:
S2C 0x0309 HandleLootRollStart @0x10004ddec: u64 corpse, u32 [U] (the loot slot here), u64 + item
    create body (slot = the loot slot; DlgLootDice::SetItem). The dice window has Want and Drop.
C2S 0x030A SendRollRequest @0x10004ad9c: u64 corpse, i32 loot slot, u8 want (DlgLootDice::onClicked;
    GiveupItems sends 0 for each item left when the window closes).
S2C 0x030B HandleRollOver @0x10004e040: u64 corpse, u32 slot (DlgLoot::SetItemStatus(.., 0)).
S2C 0x0306 HandleLeaderAllotList @0x10004db54: u64 corpse, u32 slot, u8 n, n x (u64 member guid,
    str16 name) -> DlgLootAssign, shown only while that corpse's loot window is open.
C2S 0x0307 SendAllotItemToPlayer @0x10004ac4c: u64 corpse, i32 slot, u64 member guid.
S2C 0x0308 HandleAllotItemError @0x10004ea04: str16 (shown with string 0x207d).
Results go to every player's chat as System lines in the client's own wording ("%s rolled %d
points.", strings 0x462/0x463; "%s picks up [%s].", 0x1fd).

Policy [I]: Team allotment starts a roll for every such item when a member first opens the
corpse; each player gets the dice window, party bots answer at once (Want only for gear their
class can wear at their level that beats what they wear in that slot, bot_brain.wearable), and
ROLL_SECONDS later (or when everyone answered) the highest 1..100 roll among those who wanted it
wins; nobody wanting it leaves it free for all. A bot that wins puts it on. Loot in turn gives each
corpse to the next member in join order. Leader allotment: only the leader takes such items and
picks who gets them (the dice window's player list; a bot must be able to wear it).
"""
import logging
import random

from . import bot_brain, groups as gr
from .protocol import character as ch
from .protocol import item as it
from .protocol import loot as loot_proto
from .protocol.npc import build_merchandise_item
from .protocol.packet import PacketReader, PacketWriter

log = logging.getLogger("ocserver.group_loot")

FREE, IN_TURN, TEAM, LEADER = 0, 1, 2, 3
ROLL_SECONDS = 30.0
ROLL_START, ROLL_REQUEST, ROLL_OVER = 0x0309, 0x030A, 0x030B
ALLOT_LIST, ALLOT_ITEM, ALLOT_ERROR = 0x0306, 0x0307, 0x0308


def build_roll_start(corpse, slot, entry, raw, count, prefix=None):
    return PacketWriter().u64(corpse).u32(slot).raw(build_merchandise_item(slot, entry, raw, count, prefix)).bytes()


def build_roll_over(corpse, slot):
    return PacketWriter().u64(corpse).u32(slot & 0xffffffff).bytes()


def build_allot_list(corpse, slot, members):
    w = PacketWriter().u64(corpse).u32(slot).u8(len(members))
    for guid, name in members:
        w.u64(guid).str16(name)
    return w.bytes()


def build_allot_error(text):
    return PacketWriter().str16(text).bytes()


def item_level(raw):
    return int(raw.get('15') or 0)


def bot_wants(bot, raw):
    """Want only gear the bot's class can wear at its level that beats the worn item there."""
    if not bot_brain.wearable(raw, bot.klass, bot.level):
        return False
    slot = it.equip_slot_for(raw, set())
    worn = bot.worn.get(slot)
    return worn is None or item_level(raw) > item_level(worn[1])


def bot_wear(bot, entry, raw):
    slot = it.equip_slot_for(raw, set())
    if slot is None:
        return
    bot.worn[slot] = (entry, raw)
    master = bot.master
    if master is not None and master.world_ready and bot.shown:
        master.send(0x0315, it.build_equip_appearance(bot.guid, bot.equipment()))


class Roll:
    def __init__(self, corpse, slot, entry, count, prefix, members):
        self.corpse, self.slot, self.entry, self.count, self.prefix = corpse, slot, entry, count, prefix
        self.members = {m.guid: m for m in members}
        self.wants = {}          # member guid -> bool
        self.timer = None
        self.done = False


class GroupLoot:
    """One session's side; the rolls themselves live in the shared corpse loot dict."""

    def __init__(self, session, rng=random):
        self.s = session
        self.rng = rng

    def group(self):
        return gr.Groups.of(self.s.server).group_of(ch.wire_guid(self.s.selected_guid)) \
            if self.s.selected_guid is not None else None

    def catalog(self):
        return getattr(self.s.server, 'item_catalog', {}) or {}

    def raw(self, entry):
        return (self.catalog().get(entry) or {}).get('raw') or {}

    def ruled(self, group, entry):
        return group is not None and len(group.members) > 1 and group.loot_method != FREE \
            and int(self.raw(entry).get('5') or 0) >= group.loot_quality

    # -- loot.py hooks ------------------------------------------------------------------
    def on_open(self, guid, corpse):
        group = self.group()
        loot = corpse['loot']
        if group is None or len(group.members) < 2 or loot.get('ruled'):
            return
        loot['ruled'] = True
        if group.loot_method == IN_TURN:
            order = list(group.members)
            turn = getattr(group, 'loot_turn', -1) + 1
            group.loot_turn = turn
            loot['owner'] = order[turn % len(order)]
            owner = group.members[loot['owner']]
            for m in group.members.values():
                m.system(f"{owner.name}'s turn to loot.")
        elif group.loot_method == TEAM:
            members = gr.Groups.of(self.s.server).nearby(self.s)
            loot.setdefault('rolls', {})
            counts = loot.get('counts') or [1] * len(loot['items'])
            prefixes = loot.get('prefixes') or [0] * len(loot['items'])
            for slot, entry in enumerate(loot['items']):
                if entry is not None and self.ruled(group, entry):
                    self.start_roll(guid, loot, Roll(guid, slot, entry, counts[slot], prefixes[slot], members))

    def blocks_pickup(self, guid, corpse, slot):
        """True when loot.py must not hand this item (or the money) to this hero."""
        group = self.group()
        loot = corpse['loot']
        me = ch.wire_guid(self.s.selected_guid)
        if group is None or len(group.members) < 2:
            return False
        if loot.get('owner') and loot['owner'] != me and loot['owner'] in group.members:
            self.s.party.system("It is not your turn to loot.")
            return True
        if not 0 <= slot < len(loot['items']) or loot['items'][slot] is None:
            return False
        entry = loot['items'][slot]
        roll = (loot.get('rolls') or {}).get(slot)
        if roll is not None and not roll.done:
            self.s.party.system("That item is being rolled for.")
            return True
        if group.loot_method == LEADER and self.ruled(group, entry):
            if group.leader != me:
                self.s.party.system("Only the team leader allots that item.")
                return True
            members = [(m.guid, m.name) for m in gr.Groups.of(self.s.server).nearby(self.s)]
            self.s.send(ALLOT_LIST, build_allot_list(guid, slot, members))
            return True
        return False

    # -- rolls ---------------------------------------------------------------------------
    def start_roll(self, corpse, loot, roll):
        loot['rolls'][roll.slot] = roll
        raw = self.raw(roll.entry)
        prefix = loot_prefix(self.s, roll.prefix, raw)
        for m in roll.members.values():
            if isinstance(m, gr.PlayerMember):
                m.send(ROLL_START, build_roll_start(corpse, roll.slot, roll.entry, raw, roll.count, prefix))
            else:
                roll.wants[m.guid] = bot_wants(m, raw)
        loop = getattr(self.s.server, 'loop', None)
        if loop is not None:
            roll.timer = loop.call_later(ROLL_SECONDS, self.finish, loot, roll)
        log.info('%s roll for entry %d (corpse %#x slot %d) among %s', self.s.peer, roll.entry, corpse,
                 roll.slot, [m.name for m in roll.members.values()])
        self.check(loot, roll)

    def on_roll(self, payload):
        r = PacketReader(payload)
        corpse, slot = r.u64(), r.i32()
        want = bool(r.u8()) if r.remaining() else False
        game = self.s.gameplay
        held = game.corpses.corpses.get(corpse) if game is not None else None
        roll = (held['loot'].get('rolls') or {}).get(slot) if held is not None else None
        me = ch.wire_guid(self.s.selected_guid)
        if roll is None or roll.done or me not in roll.members:
            return
        roll.wants[me] = want
        self.check(held['loot'], roll)

    def check(self, loot, roll):
        if not roll.done and all(g in roll.wants for g in roll.members):
            self.finish(loot, roll)

    def finish(self, loot, roll):
        if roll.done:
            return
        roll.done = True
        if roll.timer is not None:
            roll.timer.cancel()
        name = item_name(self.catalog(), roll.entry)
        results = [(self.rng.randint(1, 100), g) for g, w in roll.wants.items() if w and g in roll.members]
        players = [m for m in roll.members.values() if isinstance(m, gr.PlayerMember)]
        for value, g in results:
            for p in players:
                p.system(f"You rolled {value} points." if p.guid == g else f"{roll.members[g].name} rolled {value} points.")
        winner = roll.members[max(results)[1]] if results else None
        if winner is not None and not deliver(self.s.server, winner, roll.entry, roll.count, roll.prefix):
            winner = None
        if winner is not None:
            loot['items'][roll.slot] = None
        for p in players:
            p.send(ROLL_OVER, build_roll_over(roll.corpse, roll.slot))
            if winner is not None:
                p.send(loot_proto.LOOT_ITEM_REMOVE, loot_proto.build_loot_item_remove(roll.corpse, roll.slot, winner.guid))
                p.system(f"You pick up [{name}]." if p.guid == winner.guid else f"{winner.name} picks up [{name}].")
        log.info('roll for entry %d: %s -> %s', roll.entry, results, winner.name if winner else 'free for all')

    # -- leader allotment ------------------------------------------------------------------
    def on_allot(self, payload):
        r = PacketReader(payload)
        corpse, slot, target = r.u64(), r.i32(), r.u64()
        group = self.group()
        game = self.s.gameplay
        held = game.corpses._near(corpse) if game is not None else None
        if group is None or held is None or group.leader != ch.wire_guid(self.s.selected_guid):
            return
        loot = held['loot']
        member = group.members.get(target)
        if not 0 <= slot < len(loot['items']) or loot['items'][slot] is None or member is None:
            return
        entry = loot['items'][slot]
        count = (loot.get('counts') or [1] * len(loot['items']))[slot]
        prefix = (loot.get('prefixes') or [0] * len(loot['items']))[slot]
        if not deliver(self.s.server, member, entry, count, prefix):
            return self.s.send(ALLOT_ERROR, build_allot_error(member.name))
        loot['items'][slot] = None
        name = item_name(self.catalog(), entry)
        for m in group.members.values():
            m.send(loot_proto.LOOT_ITEM_REMOVE, loot_proto.build_loot_item_remove(corpse, slot, member.guid))
            m.system(f"You pick up [{name}]." if m.guid == member.guid else f"{member.name} picks up [{name}].")
        log.info('%s allotted entry %d to %s', self.s.peer, entry, member.name)


def item_name(catalog, entry):
    return (catalog.get(entry) or {}).get('name') or f'item {entry}'


def loot_prefix(session, prefix, raw):
    from . import server_tables
    return server_tables.prefix_stats(server_tables.load_server_tables(session.server), prefix, raw)


def deliver(server, member, entry, count, prefix=0):
    """Give a won item to a member: a player's bag, or a bot's gear when it can wear it."""
    raw = ((getattr(server, 'item_catalog', {}) or {}).get(entry) or {}).get('raw') or {}
    if not isinstance(member, gr.PlayerMember):
        if not hasattr(member, 'worn') or not bot_brain.wearable(raw, member.klass, member.level):
            return False
        bot_wear(member, entry, raw)
        return True
    s = member.s
    if s is None or not s.world_ready:
        return False
    try:
        item = s.db.add_item(s.selected_guid, entry, count, prefix=prefix)
    except (OverflowError, ValueError) as exc:
        log.info('%s loot delivery failed: %s', s.peer, exc)
        return False
    if not s.inventory_initialized:
        s.send(0x0ac8, s.inventory_header())
        s.inventory_initialized = True
    s.send(0x0094, it.build_item_object_create(item['guid'], entry, count, item['slot'], raw=raw,
                                               prefix=loot_prefix(s, prefix, raw)))
    return True


def of(session):
    if getattr(session, '_group_loot', None) is None or session._group_loot.s is not session:
        session._group_loot = GroupLoot(session)
    return session._group_loot


def handlers(session) -> dict:
    return {
        ROLL_REQUEST: lambda p: of(session).on_roll(p),
        ALLOT_ITEM: lambda p: of(session).on_allot(p),
    }
