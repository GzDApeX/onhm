"""Giving gear to party bots through the client's own trade window, and bots wearing it.

Client side [C] (DlgTrade, trade.py has the wire layouts): portrait -> Trade sends 0x0687 kind 1
with the target's guid. S2C 0x0685 status 2 (HandlePlayerTradeStatus @0x100071c3c) only stores
the partner guid at hero+0x8920/+0x8998 and shows DlgTrade; DlgTrade::UpdateItem @0x100316018 takes
the partner's name with ObjectMgr::GetUnit(hero+0x8998), which finds a party bot (a Player), so
the window opens with the bot as the other side without any request/accept round. The hero then
fills its six slots (0x0688), locks (0x0687 kind 4) or closes (kind 5) as with a player.

Policy [I]:
  * Trade on one of your bots opens the trade window with it at once (the bot needs no asking).
    Closing the window without ever putting an item in opens the bot's orders menu instead
    (bot_menu.ORDERS), so the orders the Trade button used to open stay one tap away.
  * Every change of the hero's offer is checked: each item must be wearable by the bot (class
    mask col 13, required level col 16/15 against the bot's level, armour type for the class as
    bot_brain.ARMOUR, an equipment item at all), at most one item per equipment slot (two rings
    and two trinkets fit), and not clearly worse than the bot's own pick for that slot (its
    bot_brain.best_gear choice scores more than CLEARLY x the item's gear_score). The bot says
    why in party chat and stays unlocked when something doesn't fit; when all fits it shows the
    pieces of your earlier gifts it will hand back on its side of the window and locks.
    Money is refused (bots don't need it). Any quality is taken (also Legendary: it's yours).
  * Hero locks too -> the items leave the bag (their rows are deleted; their guids, random
    prefixes and the gems in item_sockets are kept in bot_gear), the bot wears them, the given
    pieces they replace come back to the bag with the same guid (or by mail when the bag is full;
    mail keeps only entry and count). A two-hander frees the off hand and an off-hand item frees
    a two-handed main hand (as session._hands_free); given pieces pushed out that way come back too.
  * Given gear sticks: rows per master and bot name (bot_gear), and the bot's name, race, gender
    and looks (bot_keep), so adding a bot of the same class again (by hand, `.bot party`, or a
    dungeon's auto fill) brings back the same bot wearing the same gifts (Bots.add). Bots are
    rebuilt on every login and level change (Bot.setup -> dress): a given piece is worn unless
    the bot is below its level there (a lower dungeon) or its auto pick has become clearly
    better (it stays stored and comes back to the bag on reset).
  * Take back: Invite on the bot -> its class menu -> its own class ("already a mage") hands
    back every given piece and goes back to its own gear; `.bot gear <name> reset` does the same
    (also for a bot not in the group). `.bot gear [name]` lists the given pieces.
Random prefix stats of given items count for the bot's stats; gems don't (bots have no sockets).
"""
import json
import logging

from . import bot_brain as brain
from . import server_tables
from .protocol import character as ch, world
from .protocol import chat
from .protocol import item as it

log = logging.getLogger(__name__)

CLEARLY = 1.25          # the auto pick wins a slot when it scores this much more [I]
WINDOW = 6
S_OPEN, S_LOCK, S_FAILED, S_DONE = 2, 4, 6, 7
REQUEST, CONFIRM, CANCEL = 1, 4, 5

SCHEMA = """
CREATE TABLE IF NOT EXISTS bot_keep (
    master_guid INTEGER NOT NULL REFERENCES characters(guid),
    name TEXT NOT NULL, class INTEGER NOT NULL, race INTEGER NOT NULL, gender INTEGER NOT NULL,
    looks TEXT NOT NULL,
    PRIMARY KEY (master_guid, name)
);
CREATE TABLE IF NOT EXISTS bot_gear (
    master_guid INTEGER NOT NULL REFERENCES characters(guid),
    name TEXT NOT NULL, slot INTEGER NOT NULL,
    item_guid INTEGER NOT NULL, entry INTEGER NOT NULL, prefix INTEGER NOT NULL DEFAULT 0,
    PRIMARY KEY (master_guid, name, slot)
);
"""


# -- storage ----------------------------------------------------------------------------------
def _table(db):
    if not getattr(db, '_bot_gear_ready', False):
        with db._lock:
            db.conn.executescript(SCHEMA)
            db.conn.commit()
        db._bot_gear_ready = True


def given(db, master_guid, name):
    """slot -> row (item_guid, entry, prefix) of what the master gave the bot `name`."""
    _table(db)
    with db._lock:
        rows = db.conn.execute('SELECT * FROM bot_gear WHERE master_guid = ? AND name = ? COLLATE NOCASE',
                               (master_guid, name)).fetchall()
    return {r['slot']: r for r in rows}


def kept(db, master_guid):
    """bot_keep rows of the master's bots that hold gifts."""
    _table(db)
    with db._lock:
        return db.conn.execute('SELECT k.* FROM bot_keep k WHERE master_guid = ? AND EXISTS (SELECT 1 FROM '
                               'bot_gear g WHERE g.master_guid = k.master_guid AND g.name = k.name)',
                               (master_guid,)).fetchall()


def remembered(db, master_guid, klass, taken):
    """A bot of `klass` that holds the master's gifts and is not in the group (lowercase `taken`
    names): its bot_keep row, or None."""
    return next((r for r in kept(db, master_guid) if r['class'] == klass and r['name'].lower() not in taken), None)


def adopt(bot, row):
    """Make a new bot the remembered one (Bots.add)."""
    bot.name, bot.race, bot.gender = row['name'], row['race'], row['gender']
    bot.looks = tuple(json.loads(row['looks']))


def _remember(db, master_guid, bot):
    db.conn.execute('INSERT OR REPLACE INTO bot_keep VALUES (?, ?, ?, ?, ?, ?)',
                    (master_guid, bot.name, bot.klass, bot.race, bot.gender, json.dumps(list(bot.looks))))


# -- what a bot can wear ----------------------------------------------------------------------
def catalog_of(server):
    return getattr(server, 'item_catalog', {}) or {}


def raw_of(server, entry):
    return (catalog_of(server).get(entry) or {}).get('raw') or {}


def name_of(server, entry):
    return (catalog_of(server).get(entry) or {}).get('name') or f'item {entry}'


def why_not(raw, klass, level):
    """None when a bot of `klass` at `level` can wear the item, else what it says about it."""
    if not it.can_equip(raw) or not it.valid_slots(raw):
        return "I can't wear that"
    mask = int(raw.get('13', 0) or 0)
    if mask and not mask >> klass & 1:
        return "that isn't made for my class"
    if int(raw.get('1', 0) or 0) == 4 and int(raw.get('2', 0) or 0) not in brain.ARMOUR.get(klass, {0}):
        return "I can't wear that kind of armour"
    if int(raw.get('1', 0) or 0) not in (2, 4):
        return "I can't wear that"
    required = int(raw.get('16', 0) or 0) or min(brain.LEVEL_CAP, int(raw.get('15', 0) or 0))
    if required > level:
        return f'I need level {required} for that'
    return None


def clearly_worse(raw, auto_raw, klass):
    return auto_raw is not None and brain.gear_score(auto_raw, klass) > CLEARLY * max(1.0, brain.gear_score(raw, klass))


def prefix_pairs(server, prefix, raw):
    if not prefix:
        return []
    stats = server_tables.prefix_stats(server_tables.load_server_tables(server), prefix, raw)
    return list(stats[1]) if stats else []


def dress(bot, auto):
    """Bot.setup: (slot -> (entry, raw) worn, prefix stat pairs): the bot's auto pick `auto` with
    the master's gifts over it (the module docstring)."""
    master = bot.master
    if master is None or master.selected_guid is None or not bot.name:
        return auto, []
    gifts = given(master.db, master.selected_guid, bot.name)
    if not gifts:
        return auto, []
    server = master.server
    worn, extra, mine = dict(auto), [], set()
    for slot, g in sorted(gifts.items()):
        raw = raw_of(server, g['entry'])
        if why_not(raw, bot.klass, bot.level) or clearly_worse(raw, (auto.get(slot) or (0, None))[1], bot.klass):
            continue
        worn[slot] = (g['entry'], raw)
        mine.add(slot)
        extra += prefix_pairs(server, g['prefix'], raw)
    main = worn.get(it.MAIN_HAND_SLOT)
    if main is not None and it.is_two_handed(main[1]) and it.OFF_HAND_SLOT in worn:
        if it.MAIN_HAND_SLOT in mine or it.OFF_HAND_SLOT not in mine:
            worn.pop(it.OFF_HAND_SLOT)
        else:                                # a given off hand: a one-hander from the auto picks
            one = brain.best_one_hand(catalog_of(server), bot.klass, bot.level)
            if one is None:
                worn.pop(it.MAIN_HAND_SLOT)
            else:
                worn[it.MAIN_HAND_SLOT] = one
    return worn, extra


def plan(bot, rows):
    """What a trade of bag `rows` to the bot does: ([(row, slot)] placed, [gift rows] handed
    back, [(row, reason)] refused)."""
    server = bot.master.server
    gifts = dict(given(bot.master.db, bot.master.selected_guid, bot.name))
    auto = getattr(bot, 'auto_worn', {}) or {}
    placed, back, refused, used = [], [], [], set()

    def score(slot):
        w = bot.worn.get(slot)
        return brain.gear_score(w[1], bot.klass) if w else -1.0

    for row in rows:
        raw = raw_of(server, row['entry_id'])
        reason = why_not(raw, bot.klass, bot.level)
        slots = [s for s in sorted(it.valid_slots(raw)) if s not in used]
        if reason is None and not slots:
            reason = 'one item for each slot, please'
        if reason is None:
            if it.MAIN_HAND_SLOT in slots and it.OFF_HAND_SLOT in slots:   # a one-hand weapon: main hand first
                slots = [it.MAIN_HAND_SLOT]
            # a slot without a gift first, then the one whose piece is worst
            slot = min(slots, key=lambda s: (s in gifts, score(s)))
            if clearly_worse(raw, (auto.get(slot) or (0, None))[1], bot.klass):
                reason = 'what I wear there is much better'
        if reason is not None:
            refused.append((row, reason))
            continue
        used.add(slot)
        placed.append((row, slot))
        if slot in gifts:
            back.append(gifts.pop(slot))
        if slot == it.MAIN_HAND_SLOT and it.is_two_handed(raw) and it.OFF_HAND_SLOT in gifts:
            back.append(gifts.pop(it.OFF_HAND_SLOT))
        if slot == it.OFF_HAND_SLOT and it.MAIN_HAND_SLOT in gifts and it.MAIN_HAND_SLOT not in used \
                and it.is_two_handed(raw_of(server, gifts[it.MAIN_HAND_SLOT]['entry'])):
            back.append(gifts.pop(it.MAIN_HAND_SLOT))
    if any(s == it.MAIN_HAND_SLOT and it.is_two_handed(raw_of(server, r['entry_id'])) for r, s in placed) \
            and it.OFF_HAND_SLOT in used:
        row = next(r for r, s in placed if s == it.OFF_HAND_SLOT)
        placed = [(r, s) for r, s in placed if r is not row]
        refused.append((row, 'not with a two-handed weapon'))
    return placed, back, refused


# -- handing items to the master ----------------------------------------------------------------
def hand_back(session, gifts, why):
    """Put given pieces (bot_gear rows, already deleted) back in the master's bag with their own
    guid, or mail them when the bag is full. Returns [(row, bag slot or None)]."""
    db, out = session.db, []
    for g in gifts:
        slot = db.next_free_slot(session.selected_guid)
        if slot is not None:
            with db._lock, db.conn:
                db.conn.execute('INSERT INTO items (guid, character_guid, entry_id, count, slot, created_at, prefix) '
                                'VALUES (?, ?, ?, 1, ?, strftime(\'%s\', \'now\'), ?)',
                                (g['item_guid'], session.selected_guid, g['entry'], slot, g['prefix']))
            raw = raw_of(session.server, g['entry'])
            row = db.conn.execute('SELECT * FROM items WHERE guid = ?', (g['item_guid'],)).fetchone()
            session.send(0x0094, it.build_item_object_create(g['item_guid'], g['entry'], 1, slot, raw=raw or None,
                                                             prefix=session.item_prefix(row)))
        else:
            from . import auction
            auction.send_letter(session.server, db, session.selected_guid, 'Your gear',
                                f'{why} Your bag was full, so here it is.', items=[(g['entry'], 1)])
        out.append((g, slot))
    return out


def regear(bot):
    """Rebuild the bot after a gear change: stats, set bonuses, look; keeps its HP/mana share and
    running buffs."""
    hp, mana = bot.hp / max(1, bot.max_hp), bot.mana / max(1, bot.max_mana)
    buffs, stacks, alive = bot.buffs, bot.stacks, bot.alive
    bot.setup(bot.level)
    bot.buffs, bot.stacks = buffs, stacks
    bot.restat()
    bot.hp = max(1, round(hp * bot.max_hp)) if alive else 0
    bot.mana = mana * bot.max_mana
    master = bot.master
    if master is not None and master.world_ready and bot.shown:
        master.send(0x0315, it.build_equip_appearance(bot.guid, bot.equipment()))
        master.send(0x009e, world.build_value_update(bot.guid, {
            ch.F_MAX_HP: bot.max_hp, ch.F_HP: bot.hp,
            ch.F_MAX_RESOURCE: bot.max_mana, ch.F_RESOURCE: int(bot.mana)}))


def say(bot, text):
    master = bot.master
    if master is not None and master.world_ready:
        master.send(0x0421, chat.build_chat_message(bot.guid, bot.name, chat.TEAM, text))


def reset(session, name):
    """Take every gift back from the bot `name` (in the group or not). Returns a line."""
    _table(session.db)
    db, me = session.db, session.selected_guid
    gifts = list(given(db, me, name).values())
    if not gifts:
        return f'{name.capitalize()} wears none of your gear.'
    with db._lock, db.conn:
        db.conn.execute('DELETE FROM bot_gear WHERE master_guid = ? AND name = ? COLLATE NOCASE', (me, name))
    back = hand_back(session, gifts, f'{name.capitalize()} gave back your gear.')
    from . import bots as bt
    bot = next((b for b in bt.Bots.of(session.server).mine(session) if b.name.lower() == name.lower()), None)
    if bot is not None:
        regear(bot)
    mailed = sum(1 for _g, slot in back if slot is None)
    log.info('%s took back %d items from bot %s', session.peer, len(gifts), name)
    who = bot.name if bot is not None else gifts[0]['name']
    return (f'{who} gave back {len(gifts)} item(s)'
            + (f' ({mailed} by mail: your bag is full)' if mailed else '') + ' and wears its own gear again.')


def describe(session, name=None):
    """`.bot gear [name]` lines."""
    _table(session.db)
    from . import bots as bt
    present = {b.name.lower(): b for b in bt.Bots.of(session.server).mine(session)}
    names = [r['name'] for r in kept(session.db, session.selected_guid)]
    names += [b.name for b in present.values() if b.name not in names]
    if name is not None:
        names = [n for n in names if n.lower() == name.lower()]
    lines = []
    for n in names:
        gifts = given(session.db, session.selected_guid, n)
        bot = present.get(n.lower())
        parts = []
        for slot, g in sorted(gifts.items()):
            worn = bot is not None and bot.worn.get(slot, (0,))[0] == g['entry']
            parts.append(name_of(session.server, g['entry']) + ('' if worn or bot is None else ' (not worn now)'))
        lines.append(f"{n}{'' if bot else ' (not in your group)'}: " + (', '.join(parts) or 'its own gear'))
    return lines or ['No bot wears your gear. Trade with a bot to give it some.']


# -- the trade window -------------------------------------------------------------------------
class BotTrade:
    def __init__(self, bot):
        self.bot = bot
        self.slots = [-1] * WINDOW
        self.ready = False          # the bot's lock
        self.touched = False        # an item was ever put in


def status(guid, code, extra=None):
    from .trade import build_status
    return build_status(guid, code, extra)


def open_trade(session, bot):
    session.bot_trade = BotTrade(bot)
    session.send(0x0685, status(bot.guid, S_OPEN))
    log.info('%s trade window with bot %s', session.peer, bot.name)


def current(session, guid):
    t = getattr(session, 'bot_trade', None)
    return t if t is not None and t.bot.guid == guid else None


def on_status(session, partner, action, flag):
    """0x0687 for a bot trade (trade.py asks first): True when handled here."""
    from . import bot_menu
    if action == REQUEST:
        bot = bot_menu.my_bot(session, partner)
        if bot is None:
            return False
        open_trade(session, bot)
        return True
    t = current(session, partner)
    if t is None:
        return False
    if action == CANCEL:
        session.bot_trade = None
        if not t.touched and t.bot in _mine(session):
            bot_menu.open_menu(session, t.bot, bot_menu.ORDERS)
    elif action == CONFIRM and flag and t.ready:
        session.bot_trade = None
        execute(session, t)
    return True


def _mine(session):
    from . import bots as bt
    return bt.Bots.of(session.server).mine(session)


def on_update(session, payload):
    """0x0688 for a bot trade: True when handled here."""
    from .trade import parse_update, build_offer
    partner, money, slots = parse_update(payload)
    t = current(session, partner)
    if t is None:
        return False
    bot = t.bot
    rows = {r['slot']: r for r in session.db.list_items(session.selected_guid)}
    t.slots = [s if it.BAG_START <= s < it.BAG_END and s in rows and s not in slots[:i] else -1
               for i, s in enumerate(slots)]
    offered = [rows[s] for s in t.slots if s >= 0]
    t.touched = t.touched or bool(offered)
    t.ready = False
    if money:
        say(bot, "Keep your money, I only need gear.")
    elif offered:
        placed, back, refused = plan(bot, offered)
        for row, reason in refused:
            say(bot, f"{name_of(session.server, row['entry_id'])}: {reason}.")
        t.ready = not refused
        if t.ready:
            shown = [(i, it.build_item_object_create(g['item_guid'], g['entry'], 1, it.BAG_START + i,
                                                     raw=raw_of(session.server, g['entry']) or None))
                     for i, g in enumerate(back[:WINDOW])]
            session.send(0x0686, build_offer(bot.guid, 0, shown))
    if not t.ready:
        session.send(0x0686, build_offer(bot.guid, 0, []))
    session.send(0x0685, status(bot.guid, S_LOCK, t.ready))
    return True


def execute(session, t):
    bot, db, me = t.bot, session.db, session.selected_guid
    rows = {r['slot']: r for r in db.list_items(me)}
    offered = [rows[s] for s in t.slots if s >= 0 and s in rows]
    placed, back, refused = (plan(bot, offered) if bot in _mine(session) and offered
                             else ([], [], [(None, 'gone')]))
    if refused or not placed:
        session.send(0x0685, status(bot.guid, S_FAILED, 0))
        return log.info('%s trade with bot %s failed', session.peer, bot.name)
    _table(db)
    with db._lock, db.conn:
        for row, slot in placed:
            db.conn.execute('DELETE FROM items WHERE guid = ? AND character_guid = ?', (row['guid'], me))
        for g in back:
            db.conn.execute('DELETE FROM bot_gear WHERE master_guid = ? AND name = ? AND slot = ?',
                            (me, g['name'], g['slot']))
        for row, slot in placed:
            db.conn.execute('INSERT OR REPLACE INTO bot_gear VALUES (?, ?, ?, ?, ?, ?)',
                            (me, bot.name, slot, row['guid'], row['entry_id'],
                             row['prefix'] if 'prefix' in row.keys() else 0))
        _remember(db, me, bot)
    for row, _slot in placed:
        session.send(0x009C, it.build_object_remove(row['guid']))
    hand_back(session, back, f'{bot.name} handed back what your new gear replaced.')
    session.send(0x0685, status(bot.guid, S_DONE))
    regear(bot)
    worn = [name_of(session.server, r['entry_id']) for r, s in placed if bot.worn.get(s, (0,))[0] == r['entry_id']]
    say(bot, f"Thanks! I'm wearing {', '.join(worn)} now." if worn else 'Thanks, I keep it for later.')
    log.info('%s gave bot %s %s (back: %s)', session.peer, bot.name,
             [r['entry_id'] for r, _ in placed], [g['entry'] for g in back])
