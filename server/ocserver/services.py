"""Character services and daily systems: rename, appearance change, the daily login bonus, exchange
codes, VIP quests, quest sharing, aura cancel, sitting, Auto-Break Away (SOS), reporting, character
options, inspecting gear, tab-targeting. Wire: protocol/services.py (layouts and [C] addresses).

Local policy, all [I] unless noted:
  * No runes (owner decision 2026-10-21): anything the client prices in Rune Stones is paid in Hero
    Emblems (item 10946) from the bag, one emblem per rune. Rename in game (0x0057) costs
    RENAME_PRICE, an appearance change the client's own rule (ChangeOutward::RefreshCurCost
    @0x1000dd228 [C]: race changed -> race price, else gender -> gender price, else any look ->
    look price); the prices are sent in 0x0A03. Renaming from character select (0x0041) is free.
    A new name takes effect at the next login (the client says so, en.bar 0x6d4).
  * Names: 2..16 characters after trimming, no spaces, unique (characters.name is NOCASE).
  * Daily bonus: on the first world entry of a day (server local date) a hero of level 5+ gets the
    reward of their login streak (1..7, back to 1 after day 7 or a missed day) from the client's
    daily_bonus table (daily_bonus.json: day, level range and an item pool; one pool entry is
    picked per character and streak cycle so the dialog shows the same items all week), into the
    bag or, when it is full, the mailbox. 0x0A01 then fills DlgDailyBonus.
  * Exchange codes: exchange_codes.json beside gameplay.json, {"CODE": {"items": [[entry, count]],
    "money": copper, "starts": "YYYY-MM-DD", "ends": "YYYY-MM-DD"}}; once per account; the reward
    comes by mail (the client's own success text says so). Rune items are refused.
  * VIP: there is no VIP status yet (workstream 5), so the VIP quest list is empty and a reward
    request answers VIP level 0.
  * Quest sharing: the log quest goes to every other player of the group (bots can't take quests);
    each answer is checked against that player's own quest rules (quests.Quests.share_check).
  * SOS / Auto-Break Away: teleport to the nearest graveyard of the map (else the arrival point),
    once per SOS_COOLDOWN seconds.
  * Sitting (0x0500) is echoed as 0x0503 to the hero and to players on the same map.
  * Aura cancel drops a buff the hero has (its spell modifiers and the icon); periodic ticks
    already scheduled still run.
  * Reports and character options/tutorial flags are stored (character_flags) and logged; a report
    gets a GM letter back.
"""
import datetime
import json
import logging
import math
import random
import time
from pathlib import Path

from . import hero_stats
from .item_service import delete_bag_item
from .protocol import character as ch
from .protocol import services as wire
from .protocol.item import BAG_END, BAG_START, EQUIP_END, EQUIP_START, build_item_object_create
from .protocol.packet import PacketReader

log = logging.getLogger("ocserver.services")

HERO_EMBLEM = 10946
RENAME_PRICE = 10                                   # emblems [I]
RACE_PRICE, GENDER_PRICE, LOOK_PRICE = 20, 10, 5    # emblems [I]
NAME_MIN, NAME_MAX = 2, 16
SOS_COOLDOWN = 300
BONUS_MIN_LEVEL = 5
SWITCH_RANGE = 30.0
MAIL_LIFETIME = 30 * 86400
LOOK_MAX = 255

FLAGS_TABLE = """
CREATE TABLE IF NOT EXISTS character_flags (
    character_guid INTEGER NOT NULL REFERENCES characters(guid),
    key TEXT NOT NULL, value TEXT NOT NULL,
    PRIMARY KEY(character_guid, key)
);
CREATE TABLE IF NOT EXISTS account_codes (
    account_id INTEGER NOT NULL REFERENCES accounts(id),
    code TEXT NOT NULL COLLATE NOCASE, used_at INTEGER NOT NULL,
    PRIMARY KEY(account_id, code)
);
"""


def today() -> int:
    """Server-local date as an ordinal: dailies and the login bonus turn over at local midnight."""
    return datetime.date.today().toordinal()


def get_flag(db, guid, key, default=None):
    with db._lock:
        row = db.conn.execute("SELECT value FROM character_flags WHERE character_guid = ? AND key = ?",
                              (guid, key)).fetchone()
    return row[0] if row is not None else default


def set_flag(db, guid, key, value):
    with db._lock, db.conn:
        db.conn.execute("INSERT OR REPLACE INTO character_flags VALUES (?, ?, ?)", (guid, key, str(value)))


def valid_name(name):
    return NAME_MIN <= len(name) <= NAME_MAX and not any(c.isspace() for c in name)


def is_rune(catalog, entry):
    return 'rune stone' in str((catalog.get(entry) or {}).get('name', '')).lower()


# -- daily bonus data ---------------------------------------------------------------------------
def build_daily_bonus(rows):
    """daily_bonus.json from the client's daily_bonus table [C data, column meanings I]: col 3/4
    login days from/to, col 5/6 level from/to, col 7..21 "entry,count" pool ("0" = empty)."""
    out = []
    for r in rows:
        pool = []
        for c in range(7, 22):
            text = str(r.get(str(c), '0'))
            if ',' in text:
                entry, count = (int(v) for v in text.split(','))
                if entry:
                    pool.append([entry, count])
        out.append(dict(days=[r['3'], r['4']], levels=[r['5'], r['6']], pool=pool))
    return out


def load_json_beside(server, name, attr, default):
    data = getattr(server, attr, None)
    if data is None:
        path = Path(server.cfg.gameplay_data_path).with_name(name)
        data = json.loads(path.read_text()) if path.exists() else default
        setattr(server, attr, data)
    return data


def bonus_pick(rows, catalog, day, level, seed):
    """(entry, count) for login day `day` at `level`, or None."""
    for row in rows:
        if row['days'][0] <= day <= row['days'][1] and row['levels'][0] <= level <= row['levels'][1]:
            pool = [p for p in row['pool'] if not is_rune(catalog, p[0])]
            if pool:
                return tuple(random.Random(f'{seed}:{day}').choice(pool))
    return None


class Services:
    def __init__(self, session):
        self.s = session
        self.offers = {}          # quest id -> sharer wire guid (shared quests waiting for an answer)
        self.sos_ready = 0.0

    # -- helpers ------------------------------------------------------------------------------
    @property
    def hero(self):
        return ch.wire_guid(self.s.selected_guid)

    def in_world(self):
        return self.s.world_ready and self.s.selected_guid is not None

    def level(self):
        return self.s.hero_fields.get(ch.F_LEVEL, (self.s.selected_row or {'level': 1})['level'])

    def name(self):
        return self.s.selected_row['name'] if self.s.selected_row else ''

    def system(self, text):
        from .protocol import chat
        self.s.send(0x0421, chat.build_chat_message(self.hero, 'System', chat.SPEAK, text))

    def catalog(self):
        return getattr(self.s.server, 'item_catalog', {})

    def bag_rows(self, entry):
        return [r for r in self.s.db.list_items(self.s.selected_guid)
                if BAG_START <= r['slot'] < BAG_END and r['entry_id'] == entry]

    def emblems(self):
        return sum(r['count'] for r in self.bag_rows(HERO_EMBLEM))

    def pay(self, price, what):
        """Take `price` Hero Emblems from the bag; False (and a chat line) when short."""
        if price <= 0:
            return True
        have = self.emblems()
        if have < price:
            self.system(f"{what} costs {price} Hero Emblems; you have {have}.")
            return False
        left = price
        for row in sorted(self.bag_rows(HERO_EMBLEM), key=lambda r: (r['count'], r['slot'])):
            take = min(left, row['count'])
            delete_bag_item(self.s.server, self.s.db, self.s.selected_guid, row['guid'], row['slot'], take)
            left -= take
            if not left:
                break
        log.info('%s paid %d Hero Emblems for %s', self.s.peer, price, what)
        return True

    def give(self, entry, count, subject):
        """Into the bag, else by mail when the bag is full. Returns 'bag' or 'mail'."""
        try:
            item = self.s.db.add_item(self.s.selected_guid, entry, count)
        except OverflowError:
            self.mail(subject, 'Your bag was full.', [(entry, count)])
            return 'mail'
        if not self.s.inventory_initialized:
            self.s.send(0x0ac8, self.s.inventory_header())
            self.s.inventory_initialized = True
        self.s.send(0x0094, build_item_object_create(item['guid'], entry, count, item['slot'],
                                                     raw=(self.catalog().get(entry) or {}).get('raw')))
        return 'bag'

    def mail(self, subject, body, items=(), money=0, sender='GM'):
        from . import mail
        self.s.db.add_mail(self.s.selected_guid, 0, sender, subject, body, money, list(items),
                           int(time.time()) + MAIL_LIFETIME)
        mail.Mail(self.s).notify(self.s.selected_guid)

    def other_sessions(self):
        return [o for o in self.s.server.sessions
                if o is not self.s and o.world_ready and o.selected_guid is not None]

    def session_of(self, wire_guid):
        return next((o for o in self.s.server.sessions if o.world_ready and o.selected_guid is not None
                     and ch.wire_guid(o.selected_guid) == wire_guid), None)

    # -- rename -------------------------------------------------------------------------------------
    def on_rename(self, payload, paid):
        guid, name = wire.parse_guid_name(payload)
        name = name.strip()
        row = self.s.db.get_character(ch.db_guid(guid))
        account = self.s.account
        if row is None or account is None or row['account_id'] != account['id'] or row['deleted']:
            log.info('%s rename of %#x refused: not their character', self.s.peer, guid)
            self.s.send(0x0042, wire.build_u32(1))
            return
        if not valid_name(name) or self.name_taken(name, row['guid']):
            log.info('%s rename %r -> %r refused (invalid or taken)', self.s.peer, row['name'], name)
            self.s.send(0x0042, wire.build_u32(1))
            return
        if paid:
            if not (self.in_world() and row['guid'] == self.s.selected_guid) or not self.pay(RENAME_PRICE, 'A rename'):
                self.s.send(0x0042, wire.build_u32(1))
                return
        with self.s.db._lock, self.s.db.conn:
            self.s.db.conn.execute("UPDATE characters SET name = ? WHERE guid = ?", (name, row['guid']))
        log.info('%s renamed %r -> %r%s', self.s.peer, row['name'], name, ' (paid)' if paid else '')
        self.s.send(0x0042, wire.build_u32(0))

    def name_taken(self, name, own_guid):
        with self.s.db._lock:
            row = self.s.db.conn.execute("SELECT guid FROM characters WHERE name = ?", (name,)).fetchone()
        return row is not None and row[0] != own_guid

    # -- appearance -----------------------------------------------------------------------------
    def on_get_outward(self, payload):
        if self.in_world():
            self.s.send(0x0A03, wire.build_outward_info(RACE_PRICE, LOOK_PRICE, GENDER_PRICE))

    def on_change_outward(self, payload):
        if not self.in_world() or len(payload) < 32:
            return
        values = wire.parse_u32s(payload, 8)
        race, gender, looks, extra = values[0], values[1], list(values[2:7]), values[7]
        row = self.s.db.get_character(self.s.selected_guid)
        old_looks = list((row['appearance'] or b'') + bytes(5))[:5]
        if race not in ch.RACE_DISPLAY_IDS or gender not in (0, 1) or any(v > LOOK_MAX for v in looks):
            log.info('%s appearance change refused: %s', self.s.peer, values)
            self.s.send(0x0A05, wire.build_u32(wire.OW_SERVER_ERROR))
            return
        price = (RACE_PRICE if race != row['race'] else GENDER_PRICE if gender != row['gender']
                 else LOOK_PRICE if looks != old_looks else 0)
        if not self.pay(price, 'This appearance change'):
            self.s.send(0x0A05, wire.build_u32(wire.OW_PRICE_ERROR))
            return
        self.s.db.update_character(self.s.selected_guid, {'race': race, 'gender': gender,
                                                          'appearance': bytes(looks)})
        log.info('%s appearance race %d->%d gender %d->%d looks %s->%s (u32 8: %d) for %d emblems',
                 self.s.peer, row['race'], race, row['gender'], gender, old_looks, looks, extra, price)
        self.s.send(0x0A05, wire.build_u32(wire.OW_OK))

    # -- daily login bonus -----------------------------------------------------------------------
    def daily_bonus(self):
        if not self.in_world() or self.level() < BONUS_MIN_LEVEL:
            return
        db, guid, day = self.s.db, self.s.selected_guid, today()
        last = int(get_flag(db, guid, 'bonus_day', 0))
        if last == day:
            return
        streak = int(get_flag(db, guid, 'bonus_streak', 0)) % wire.BONUS_DAYS + 1 if last == day - 1 else 1
        rows = load_json_beside(self.s.server, 'daily_bonus.json', 'daily_bonus_rows', [])
        seed = f'{guid}:{day - streak + 1}'
        picks = [bonus_pick(rows, self.catalog(), d, self.level(), seed) for d in range(1, wire.BONUS_DAYS + 1)]
        set_flag(db, guid, 'bonus_day', day)
        set_flag(db, guid, 'bonus_streak', streak)
        reward = picks[streak - 1]
        where = self.give(reward[0], reward[1], 'Daily Bonus') if reward else None
        self.s.send(0x0A01, wire.build_daily_bonus(streak, [p[0] if p else 0 for p in picks]))
        log.info('%s daily bonus day %d: %s (%s)', self.s.peer, streak, reward, where)

    # -- exchange codes / VIP ---------------------------------------------------------------------
    def on_exchange_code(self, payload):
        if not self.in_world():
            return
        _, code = wire.parse_guid_name(payload)
        code = code.strip()
        codes = {k.upper(): v for k, v in load_json_beside(self.s.server, 'exchange_codes.json',
                                                            'exchange_codes', {}).items()}
        entry = codes.get(code.upper())
        stamp = datetime.date.today().isoformat()
        account = self.s.account['id']
        if entry is None:
            result = wire.CODE_UNKNOWN
        elif entry.get('starts') and stamp < entry['starts']:
            result = 2
        elif entry.get('ends') and stamp > entry['ends']:
            result = 1
        else:
            with self.s.db._lock, self.s.db.conn:
                used = self.s.db.conn.execute("SELECT 1 FROM account_codes WHERE account_id = ? AND code = ?",
                                              (account, code)).fetchone()
                if not used:
                    self.s.db.conn.execute("INSERT INTO account_codes VALUES (?, ?, ?)",
                                           (account, code.upper(), int(time.time())))
            if used:
                result = wire.CODE_USED
            else:
                items = [tuple(i) for i in entry.get('items', ()) if not is_rune(self.catalog(), i[0])]
                self.mail('Exchange code', f'Your reward for code {code.upper()}.', items, entry.get('money', 0))
                result = wire.CODE_MAILED
        log.info('%s exchange code %r -> %d', self.s.peer, code, result)
        self.s.send(0x0A5C, wire.build_u32(result))

    def on_check_vip_quests(self, payload):
        if self.in_world():
            r = PacketReader(payload)
            guid, show = r.u64(), r.u8() if r.remaining() else 1
            self.s.send(0x0ACD, wire.build_vip_quests(guid, (), show=bool(show)))

    def on_vip_quest_reward(self, payload):
        if self.in_world():
            r = PacketReader(payload)
            guid, index = r.u64(), r.u32()
            log.info('%s VIP quest reward %d: no VIP yet', self.s.peer, index)
            self.s.send(0x0ACF, wire.build_vip_quest_reward(guid, 0, 0, 1000, index))

    # -- quest sharing ------------------------------------------------------------------------------
    def on_share_quest(self, payload):
        game = self.s.gameplay
        if not self.in_world() or game is None or len(payload) < 8:
            return
        a, b = wire.parse_u32s(payload, 2)
        quests = game.quests
        quests.load()
        qid = a if a in quests.active else b if b in quests.active else None
        if qid is None:
            log.info('%s share of a quest not in the log (%d, %d)', self.s.peer, a, b)
            return
        from . import groups
        group = groups.Groups.of(self.s.server).group_of(self.hero)
        quest = quests.quests[qid]
        sent = 0
        for member in (group.members.values() if group else ()):
            other = getattr(member, 's', None)          # bots have no session: they can't take quests
            if member.guid == self.hero or other is None:
                continue
            if not other.world_ready or other.gameplay is None:
                self.s.send(0x0452, wire.build_share_msg(wire.SHARE_BUSY, member.name))
                continue
            code = other.gameplay.quests.share_check(qid)
            if code:
                self.s.send(0x0452, wire.build_share_msg(code, member.name))
                continue
            other.services.offers[qid] = self.hero
            other.send(0x045A, wire.build_quest_shared(self.hero, qid, quest['level'], self.name(), quest['title']))
            other.send(0x0452, wire.build_share_msg(wire.SHARE_INCOMING, self.name()))
            sent += 1
        self.s.send(0x0452, wire.build_share_msg(wire.SHARE_SENT))
        log.info('%s shared quest %d with %d players', self.s.peer, qid, sent)

    def on_accept_share(self, payload):
        game = self.s.gameplay
        if not self.in_world() or game is None:
            return
        sharer, qid, accepted = wire.parse_accept_share(payload)
        if self.offers.pop(qid, None) != sharer:
            log.info('%s answer to quest %d not offered by %#x', self.s.peer, qid, sharer)
            return
        other = self.session_of(sharer)
        code = game.quests.accept_shared(qid) if accepted else 0
        if code:
            self.s.send(0x0452, wire.build_share_msg(code))
        answer = wire.SHARE_REFUSED if not accepted or code else wire.SHARE_ACCEPTED
        if other is not None:
            other.send(0x0452, wire.build_share_msg(code or answer, self.name()))
        log.info('%s %s shared quest %d (code %d)', self.s.peer, 'accepted' if accepted else 'refused', qid, code)

    # -- auras / stance / targeting -------------------------------------------------------------
    def on_aura_cancel(self, payload):
        game = self.s.gameplay
        if not self.in_world() or game is None or len(payload) < 4:
            return
        spell_id = wire.parse_u32s(payload, 1)[0]
        spell = game.book.get(spell_id) if game.book else None
        game.caster.buffs.pop(spell_id, None)
        self.s.send(0x02b8, _aura_remove(self.hero, spell_id, spell.visual if spell else spell_id))
        log.info('%s cancelled aura %d', self.s.peer, spell_id)

    def on_stand_state(self, payload):
        if not self.in_world() or len(payload) < 4:
            return
        state = wire.parse_u32s(payload, 1)[0]
        body = wire.build_stand_state(self.hero, state)
        self.s.send(0x0503, body)
        for other in self.other_sessions():
            if other.map_id == self.s.map_id:
                other.send(0x0503, body)

    def on_switch_target(self, payload):
        game = self.s.gameplay
        if not self.in_world() or game is None:
            return
        here = self.s.hero_pos
        near = sorted((math.dist(here, mob['pos']), guid) for guid, mob in game.creatures.items()
                      if mob['hp'] > 0 and math.dist(here, mob['pos']) <= SWITCH_RANGE)
        if not near:
            return
        order = [guid for _, guid in near]
        pick = order[(order.index(game.target) + 1) % len(order)] if game.target in order else order[0]
        game.target = pick
        self.s.send(0x0144, wire.build_switch_target(pick))

    # -- SOS / reports / options ----------------------------------------------------------------
    def on_sos(self, payload):
        game = self.s.gameplay
        if not self.in_world() or game is None or game.combat.hero_dead:
            return
        now = time.monotonic()
        if now < self.sos_ready:
            self.s.send(0x0514, wire.build_u32(math.ceil(self.sos_ready - now)))
            return
        graves = [g for g in game.graveyards if g['map'] == self.s.map_id]
        if graves:
            g = min(graves, key=lambda g: math.dist(self.s.hero_pos, (g['x'], g['y'], g['z'])))
            pos = (g['x'], g['y'], g['z'])
        else:
            pos = self.s.spawn_pos
        self.sos_ready = now + SOS_COOLDOWN
        game.combat.teleport(pos)
        self.s.send(0x0514, wire.build_u32(SOS_COOLDOWN))
        log.info('%s Auto-Break Away to %s', self.s.peer, pos)

    def on_report(self, payload):
        if not self.in_world():
            return
        name, text = wire.parse_two_strings(payload)
        target = self.s.db.find_character(name.strip())
        if target is None:
            self.s.send(0x051E, wire.build_u32(wire.REPORT_NO_CHARACTER))
            return
        log.warning('%s REPORT by %s against %s: %s', self.s.peer, self.name(), target['name'], text)
        set_flag(self.s.db, self.s.selected_guid, f'report:{int(time.time())}', json.dumps([target['name'], text]))
        self.mail('Your report', f'Thank you. Your report about {target["name"]} has been recorded '
                  'and will be reviewed.')
        self.s.send(0x051E, wire.build_u32(wire.REPORT_OK))

    def on_option(self, payload, prefix):
        if self.s.selected_guid is None or len(payload) < 5:
            return
        key, on = wire.parse_u32s(payload, 1)[0], payload[4]
        set_flag(self.s.db, self.s.selected_guid, f'{prefix}:{key}', on)
        log.info('%s %s %d = %d', self.s.peer, prefix, key, on)

    def on_track_event(self, payload):
        try:
            log.debug('%s track event %s', self.s.peer, wire.parse_track_event(payload))
        except EOFError:
            pass

    # -- inspect --------------------------------------------------------------------------------------
    def on_check_equip(self, payload):
        if not self.in_world() or len(payload) < 8:
            return
        guid = PacketReader(payload).u64()
        detail = self.player_detail(guid) or self.bot_detail(guid)
        if detail is None:
            log.info('%s inspect of unknown %#x', self.s.peer, guid)
            return
        self.s.send(0x0509, wire.build_target_detail(guid, *detail))

    def player_detail(self, guid):
        other = self.s if guid == self.hero else self.session_of(guid)
        if other is None:
            return None
        catalog = self.catalog()
        records = [build_item_object_create(r['guid'], r['entry_id'], r['count'], r['slot'],
                                            raw=(catalog.get(r['entry_id']) or {}).get('raw'),
                                            prefix=other.item_prefix(r))
                   for r in self.s.db.list_items(other.selected_guid) if EQUIP_START <= r['slot'] < EQUIP_END]
        return records, hero_stats.pack_attributes(other._hero_stats()['attributes'])

    def bot_detail(self, guid):
        bots = getattr(self.s.server, 'bots', None)
        bot = next((b for group in (bots.by_master.values() if bots else ()) for b in group if b.guid == guid), None)
        if bot is None:
            return None
        # [I] display-only item guids for the bot's gear (bots own no item rows)
        records = [build_item_object_create((4 << 32) | (0xFFFF0000 + slot), entry, 1, slot, raw=raw)
                   for slot, (entry, raw) in sorted(bot.worn.items())]
        return records, hero_stats.pack_attributes(bot.stats['attributes'])


def _aura_remove(unit, spell_id, visual):
    from .protocol.spell import build_aura_remove
    return build_aura_remove(unit, spell_id, visual, unit)


def entered(session):
    """World-entry hook (session.on_load_map_finish): the daily login bonus."""
    services = getattr(session, 'services', None)
    if services is not None:
        services.daily_bonus()


def handlers(session) -> dict:
    svc = session.services = Services(session)
    return {
        0x0041: lambda p: svc.on_rename(p, paid=False),
        0x0057: lambda p: svc.on_rename(p, paid=True),
        0x0A02: svc.on_get_outward,
        0x0A04: svc.on_change_outward,
        0x0A06: lambda p: None,             # [C] tracking only; no S2C answer
        0x0AB0: lambda p: None,             # [C] HandleGetDailyEvent @0x10002aacc is empty
        0x0AB2: lambda p: None,             # [C] HandleGetArenaEvent @0x10002aad0 is empty
        0x0A5B: svc.on_exchange_code,
        0x0ACC: svc.on_check_vip_quests,
        0x0ACE: svc.on_vip_quest_reward,
        0x0449: svc.on_share_quest,
        0x044A: svc.on_accept_share,
        0x02B5: svc.on_aura_cancel,
        0x0500: svc.on_stand_state,
        0x050C: lambda p: svc.on_option(p, 'tutorial'),
        0x0513: svc.on_sos,
        0x051D: svc.on_report,
        0x0525: lambda p: svc.on_option(p, 'option'),
        0x0508: svc.on_check_equip,
        0x0011: svc.on_track_event,
        0x0139: svc.on_switch_target,
    }
