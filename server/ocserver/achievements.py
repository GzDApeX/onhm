"""Achievements: progress, completion, the achievement window and rewards.

Data: achievements.json (content_data.py from the client's `achievement` table, 187 rows).
The rows use ten criterion types (achievement_type ids, [C data] designer notes):
  1 kill creature (target 1 = creature entry, 0 any)     2 kill player (race, class, gender)
  6 achievement (target 1 = achievement id)              10 equip item (target 1 = item)
  11 own item (target 1 = item)                          21 be killed (race, class, gender)
  26 skill (target 1 = a spell the hero has learned)     28 quests (target 1 zone, 2 quest; all 0)
  29 daily quests                                        30 player level (count = level)

Wire [C]:
  C2S 0x0898 SendGetAchievement @0x10003a3f4 (u64 hero guid; DlgAchievement::Init / Show).
  S2C 0x0899 HandleGetAchievement @0x100028be4: u64 player guid, then the player's vfunc +0x378
      Player::LoadAchievement @0x100135b10: u32 count, then per achievement u32 id (rows missing
      from the client table are skipped with nothing more read), u8 completed (+0x194), ten u32
      progress counters (+0x16c.., one per criterion; Achievement::UpdateProcess compares them to
      the required counts at +0xbc).
  S2C 0x0897 HandleAchievement @0x100028b0c: u64 (skipped), u32 id -> DlgAchievementHint::
      AddAchievement(int) @0x1001b3f1c, the "achievement earned" toast. 0x0896 (same handler)
      only skips its fields and is not sent.
Rewards [I data]: money (col 76), the item (col 74 x col 77; mailed when the bag is full) and
the title (col 85, titles.py: 0x089E notice + the title list).

Policy [I]: progress is server side. Kill counters (creatures by entry, players by race/class/
gender from duels and arena fights, deaths there) are stored; the other types are read from the
hero's state (level, equipment and bags, learned spells, completed quests; daily turn-ins are
counted from now on). Races/genders in targets are the table's 1-based ids (our race + 1, gender
+ 1). Progress is re-checked shortly after kills, level-ups, item and spell changes, quest
turn-ins and world entry; heroes get the achievements they already qualify for at their next
login (with rewards).
"""
import json
import logging
import struct
import time
from pathlib import Path

from .protocol import character as ch

log = logging.getLogger(__name__)

CATALOG = Path(__file__).resolve().parents[1] / 'data' / 'catalog' / 'achievements.json'
GET, LIST, EARNED = 0x0898, 0x0899, 0x0897
KILL_CREATURE, KILL_PLAYER, ACHIEVEMENT, EQUIP, OWN = 1, 2, 6, 10, 11
KILLED, SKILL, QUESTS, DAILIES, LEVEL = 21, 26, 28, 29, 30
COUNTED = {KILL_CREATURE, KILL_PLAYER, KILLED, QUESTS, DAILIES}
PROGRESS_SLOTS = 10
CHECK_DELAY = 2.0                # [I] batches a burst of kills / item moves into one check
WATCH_S2C = {0x00a1, 0x0257, 0x031c}                  # XP/level, spell learned, stack grew
WATCH_C2S = {0x0319, 0x0313}                             # equip, move items

TABLES = """
CREATE TABLE IF NOT EXISTS character_achievements (
    character_guid INTEGER NOT NULL,
    achievement_id INTEGER NOT NULL,
    completed_at   INTEGER NOT NULL,
    PRIMARY KEY (character_guid, achievement_id)
);
CREATE TABLE IF NOT EXISTS character_achievement_counters (
    character_guid INTEGER NOT NULL,
    kind           INTEGER NOT NULL,
    key            TEXT NOT NULL,
    count          INTEGER NOT NULL,
    PRIMARY KEY (character_guid, kind, key)
);
"""


def load(server=None):
    data = getattr(server, 'achievement_data', None) if server is not None else None
    if data is None:
        rows = json.loads(CATALOG.read_text()) if CATALOG.exists() else []
        data = {r['id']: r for r in rows}
        if server is not None:
            server.achievement_data = data
    return data


def _ready(db):
    if not getattr(db, '_achievement_tables', False):
        with db._lock:
            db.conn.executescript(TABLES)
        db._achievement_tables = True


def completed(db, guid):
    _ready(db)
    with db._lock:
        return {r[0] for r in db.conn.execute(
            'SELECT achievement_id FROM character_achievements WHERE character_guid = ?', (guid,))}


def counters(db, guid):
    """{kind: {key: count}}"""
    _ready(db)
    out = {}
    with db._lock:
        for kind, key, count in db.conn.execute(
                'SELECT kind, key, count FROM character_achievement_counters WHERE character_guid = ?', (guid,)):
            out.setdefault(kind, {})[key] = count
    return out


def count(db, guid, kind, key, n=1):
    _ready(db)
    with db._lock, db.conn:
        db.conn.execute('INSERT INTO character_achievement_counters VALUES (?, ?, ?, ?) '
                        'ON CONFLICT(character_guid, kind, key) DO UPDATE SET count = count + ?',
                        (guid, kind, str(key), n, n))


def person_key(race, klass, gender):
    """Targets name races 1 human .. 8 mendel and genders 1 male / 2 female (ours are 0-based)."""
    return f'{race + 1}:{klass}:{gender + 1}'


def build_list(wire_guid, rows):
    """rows: [(id, completed, [progress...])]"""
    out = [struct.pack('<QI', wire_guid, len(rows))]
    for aid, done, progress in rows:
        values = (list(progress) + [0] * PROGRESS_SLOTS)[:PROGRESS_SLOTS]
        out.append(struct.pack('<IB10I', aid, 1 if done else 0, *values))
    return b''.join(out)


def build_earned(wire_guid, aid):
    return struct.pack('<QI', wire_guid, aid)


class State:
    """What the criteria read about one hero."""

    def __init__(self, session, done):
        s = session
        guid = s.selected_guid
        self.done = done
        row = s.selected_row
        self.level = s.hero_fields.get(ch.F_LEVEL, row['level'] if row else 1)
        rows = s.db.list_items(guid)
        from .protocol.item import EQUIP_END
        self.equipped = {r['entry_id'] for r in rows if r['slot'] < EQUIP_END}
        self.owned = {}
        for r in rows:
            self.owned[r['entry_id']] = self.owned.get(r['entry_id'], 0) + r['count']
        game = s.gameplay
        self.spells = set(s.db.character_spells(guid, row['class'] if row else 0))
        if game is not None:
            self.spells |= set(game.known)
        self.quests = len(game.quests.done_quests()) if game is not None else 0
        self.counters = counters(s.db, guid)

    def progress(self, criterion):
        kind, targets, need = criterion['type'], criterion['targets'], criterion['count']
        t1 = targets[0]
        c = self.counters.get(kind, {})
        if kind == KILL_CREATURE:
            have = c.get(str(t1), 0) if t1 else sum(c.values())
        elif kind in (KILL_PLAYER, KILLED):
            have = sum(n for key, n in c.items()
                       if all(want == 0 or str(want) == got for want, got in zip(targets, key.split(':'))))
        elif kind == ACHIEVEMENT:
            have = 1 if t1 in self.done else 0
        elif kind == EQUIP:
            have = 1 if t1 in self.equipped else 0
        elif kind == OWN:
            have = self.owned.get(t1, 0)
        elif kind == SKILL:
            have = 1 if t1 in self.spells else 0
        elif kind == QUESTS:
            have = max(self.quests, sum(c.values()))
        elif kind == DAILIES:
            have = sum(c.values())
        elif kind == LEVEL:
            have = self.level
        else:
            have = 0                                            # types no row uses
        return min(have, need)


class Achievements:
    def __init__(self, session):
        self.s = session
        self.data = load(session.server)
        self.timer = None

    def wire(self):
        return ch.wire_guid(self.s.selected_guid)

    def in_world(self):
        return self.s.world_ready and self.s.selected_guid is not None

    # -- progress -----------------------------------------------------------------------------
    def rows(self):
        done = completed(self.s.db, self.s.selected_guid)
        state = State(self.s, done)
        return [(aid, aid in done, [state.progress(c) for c in a['criteria']])
                for aid, a in sorted(self.data.items())]

    def check(self):
        """Complete every achievement whose criteria are all met (repeats for type 6 chains)."""
        self.timer = None
        if not self.in_world():
            return []
        guid = self.s.selected_guid
        done = completed(self.s.db, guid)
        state = State(self.s, done)
        earned = []
        while True:
            new = [aid for aid, a in sorted(self.data.items()) if aid not in done and a['criteria']
                   and all(state.progress(c) >= c['count'] for c in a['criteria'])]
            if not new:
                break
            for aid in new:
                done.add(aid)
                earned.append(aid)
        for aid in earned:
            self.complete(aid)
        return earned

    def schedule(self):
        if self.timer is None and self.in_world():
            self.timer = self.s.server.loop.call_later(CHECK_DELAY, self.check)

    def complete(self, aid):
        a = self.data[aid]
        _ready(self.s.db)
        with self.s.db._lock, self.s.db.conn:
            self.s.db.conn.execute('INSERT OR IGNORE INTO character_achievements VALUES (?, ?, ?)',
                                   (self.s.selected_guid, aid, int(time.time())))
        self.s.send(EARNED, build_earned(self.wire(), aid))
        self.s.party.system(f"Achievement earned: {a['name'] or aid}.")
        self.reward(a)
        log.info('%s achievement %d %s', self.s.peer, aid, a['name'])

    def reward(self, a):
        game = self.s.gameplay
        if a['money'] and game is not None:
            game.npcs.set_money(min(0xffffffff, game.npcs.money() + a['money']))
        if a['item'] and a['item'] in getattr(self.s.server, 'item_catalog', {a['item']: None}):
            from .services import Services
            svc = getattr(self.s, 'services', None) or Services(self.s)
            svc.give(a['item'], a['item_count'], f"Achievement: {a['name']}")
        if a['title']:
            from . import titles
            titles.of(self.s).give(a['title'])

    # -- events -------------------------------------------------------------------------------
    def counted(self, kind, key, n=1):
        if self.s.selected_guid is None:
            return
        count(self.s.db, self.s.selected_guid, kind, key, n)
        self.schedule()

    def on_get(self, payload):
        if self.in_world():
            self.s.send(LIST, build_list(self.wire(), self.rows()))


def of(session):
    a = getattr(session, '_achievements', None)
    if a is None:
        a = session._achievements = Achievements(session)
    return a


def _victim_key(fighter):
    s = getattr(fighter, 's', None)
    if s is not None and s.selected_row:
        r = s.selected_row
        return person_key(r['race'], r['class'], r['gender'])
    bot = getattr(fighter, 'bot', None)
    if bot is not None:
        return person_key(getattr(bot, 'race', 0), getattr(bot, 'klass', 0), getattr(bot, 'gender', 0))
    return None


def _hook_pvp():
    """Count player kills and deaths in duels and arena fights (pvp.Fight.down)."""
    from . import pvp
    if getattr(pvp.Fight, '_achievements_hooked', False):
        return
    down = pvp.Fight.down

    def counted_down(self, victim, killer):
        try:
            for fighter, kind, other in ((killer, KILL_PLAYER, victim), (victim, KILLED, killer)):
                s = getattr(fighter, 's', None)
                key = _victim_key(other) if other is not None else None
                if s is not None and key is not None and getattr(fighter, 'human', False):
                    of(s).counted(kind, key)
        except Exception:                                       # never break a fight
            log.exception('achievement pvp count')
        return down(self, victim, killer)
    pvp.Fight.down = counted_down
    pvp.Fight._achievements_hooked = True


def handlers(session, current) -> dict:
    """Adds 0x0898 (replacing menu_replies' empty list); wraps Gameplay.award_kill, session.send
    (re-check after level, item, spell and quest packets) and a few C2S item handlers."""
    ach = of(session)
    _hook_pvp()
    game = session.gameplay
    if game is not None:
        award = game.award_kill

        def award_kill(mob, *args, **kwargs):
            result = award(mob, *args, **kwargs)
            ach.counted(KILL_CREATURE, mob.get('entry', 0))
            return result
        game.award_kill = award_kill
    send = session.send

    def sending(opcode, payload=b''):
        send(opcode, payload)
        if opcode == 0x0458 and len(payload) >= 4 and session.selected_guid is not None:
            qid = struct.unpack_from('<I', payload)[0]
            ach.counted(QUESTS, 'turned_in')
            g = session.gameplay
            if g is not None and g.quests.flags(qid) & 2:          # quests.DAILY
                ach.counted(DAILIES, 'turned_in')
        elif opcode in WATCH_S2C:
            ach.schedule()
    session.send = sending
    close = session.close

    def closing():
        if ach.timer is not None:
            ach.timer.cancel()
            ach.timer = None
        close()
    session.close = closing

    def then_check(fn):
        def run(payload):
            fn(payload)
            ach.schedule()
        return run

    out = {op: then_check(current[op]) for op in WATCH_C2S if op in current}
    out[0x004E] = then_check(current[0x004E])                   # world entry: catch up
    out[GET] = ach.on_get
    return out
