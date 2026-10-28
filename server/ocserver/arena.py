"""The arena: queue, the enter confirm, matches against bot teams, ratings and the top lists.
Packet layouts and client evidence: protocol/pvp.py; fighters and hostility: pvp.py.

Flow [C packets, I rules]:
  * 0x081C join (type 0 = 2 v 2, 1 = 3 v 3, 2 = 4 v 4) -> 0x081D ok, the client shows "In arena
    queue...". QUEUE_SECONDS later a match is made: 0x0824 EnterMapConfirm, which the client
    answers by itself with 0x0812 (ready). 0x081E quits the queue (0x081F).
  * Teams: the player and their party bots; the arena type is the minimum team size, filled with
    temporary bots (they leave after the match, like dungeon auto bots). The other team is the
    same number of server bots (ArenaBot: other side's races, the same classes, the player's
    level), so a solo player can play arena. One player per match; groups with other players
    are refused for now.
  * The player is moved to one of ARENA_MAPS (map_info col 2 = 3 with no creature spawns) at the
    red start (staticobject 141, col 10 = 1), the bots at the blue start (staticobject 142);
    0x0821 lists both teams, 0x0823 counts COUNTDOWN seconds down, then "Battle start!" and the
    other team turns hostile. Bots fight with pvp.step; party bots help as against creatures.
  * A team loses when all its members are down or its player is (bots stop when their master
    dies); after MATCH_SECONDS the team with more HP left (as a share of max) wins. 0x0820 shows
    the result (winners first), then the client sends 0x0814 (after its result window, or "Give
    up" during the fight: a loss) and the player returns where they queued (logging out inside
    also saves that point). The dead player is alive again on return.
  * Ratings [I]: Elo with K = 32 against the other team's average rating (bots are rated like
    the player), stored per character and arena type with wins / draws / losses; arena points:
    POINTS_WIN / POINTS_LOSS per match. The Arena (8) and Arena Point (5) weekly tournaments
    count arena kills and points (leaderboard.py).
"""
import logging
import random
import time

from . import bots as bt
from . import instances as ins
from . import leaderboard
from . import pvp
from .protocol import character as ch
from .protocol import pvp as wire

log = logging.getLogger(__name__)

QUEUE_SECONDS = 3.0
CONFIRM_SECONDS = 30
COUNTDOWN = 10
MATCH_SECONDS = 300
LEAVE_AFTER = 45.0          # the client gives up after its 30 s result window; then we move it
ENTER_TIMEOUT = 60.0
TICK = 0.5
K = 32
START_RATING = 1500
POINTS_WIN, POINTS_LOSS = 15, 5
POINTS_CAP = 1500           # [I] shown as "Points cap"
# [C data] map_info col 2 == 3 and staticobject_spawns 141 / 142 (team 1 / 2 start, col 10).
# Rings 27 and 28 have scripted level-70 creatures, so matches use these three.
ARENA_MAPS = {
    10: ('Eristar Ruin', (-24.1, -17.3, 127.8), (-23.5, -17.3, 202.7)),
    11: ('Street', (159.9, 0.0, 120.0), (159.5, 0.0, 208.7)),
    12: ('Westwood', (67.9, -38.0, 5.9), (4.6, -38.0, 56.9)),
}
SIDES = ({0, 1}, {2, 3}, {7})

SCHEMA = """
CREATE TABLE IF NOT EXISTS arena_ratings (
    character_guid INTEGER NOT NULL REFERENCES characters(guid),
    arena_type INTEGER NOT NULL,
    rating INTEGER NOT NULL DEFAULT 1500,
    wins INTEGER NOT NULL DEFAULT 0, draws INTEGER NOT NULL DEFAULT 0, losses INTEGER NOT NULL DEFAULT 0,
    PRIMARY KEY(character_guid, arena_type)
);
CREATE TABLE IF NOT EXISTS arena_points (
    character_guid INTEGER PRIMARY KEY REFERENCES characters(guid),
    points INTEGER NOT NULL DEFAULT 0
);
"""


# -- storage -------------------------------------------------------------------------------------
def ensure(db):
    if not getattr(db, '_arena_ready', False):
        with db._lock:
            db.conn.executescript(SCHEMA)
            db.conn.commit()
        db._arena_ready = True


def standing(db, guid, arena_type):
    ensure(db)
    with db._lock:
        row = db.conn.execute("SELECT rating, wins, draws, losses FROM arena_ratings WHERE character_guid = ? "
                              "AND arena_type = ?", (guid, arena_type)).fetchone()
    return dict(row) if row else dict(rating=START_RATING, wins=0, draws=0, losses=0)


def record(db, guid, arena_type, change, outcome):
    """outcome: 'wins' / 'draws' / 'losses'."""
    ensure(db)
    with db._lock:
        db.conn.execute("INSERT OR IGNORE INTO arena_ratings (character_guid, arena_type, rating) VALUES (?, ?, ?)",
                        (guid, arena_type, START_RATING))
        db.conn.execute(f"UPDATE arena_ratings SET rating = MAX(0, rating + ?), {outcome} = {outcome} + 1 "
                        "WHERE character_guid = ? AND arena_type = ?", (change, guid, arena_type))
        db.conn.commit()


def points(db, guid):
    ensure(db)
    with db._lock:
        row = db.conn.execute("SELECT points FROM arena_points WHERE character_guid = ?", (guid,)).fetchone()
    return row[0] if row else 0


def add_points(db, guid, amount):
    ensure(db)
    with db._lock:
        db.conn.execute("INSERT OR IGNORE INTO arena_points VALUES (?, 0)", (guid,))
        db.conn.execute("UPDATE arena_points SET points = MIN(?, points + ?) WHERE character_guid = ?",
                        (POINTS_CAP, amount, guid))
        db.conn.commit()


def ranked(db, arena_type):
    """[(character row fields + standing)] best first, for characters that played this type."""
    ensure(db)
    with db._lock:
        return db.conn.execute(
            "SELECT c.guid, c.name, c.class, c.level, r.rating, r.wins, r.draws, r.losses FROM arena_ratings r "
            "JOIN characters c ON c.guid = r.character_guid WHERE r.arena_type = ? AND c.deleted = 0 "
            "ORDER BY r.rating DESC, r.wins DESC, c.guid", (arena_type,)).fetchall()


def to_record(row, arena_type, rank):
    return wire.Record(ch.wire_guid(row['guid']), row['name'], row['class'], arena_type, rank, row['level'],
                       row['rating'], row['wins'], row['draws'], row['losses'])


def records_for(db, character_guid, types=(0, 1, 2)):
    out = []
    row = db.get_character(character_guid)
    if row is None:
        return out
    for t in types:
        table = ranked(db, t)
        rank = next((i for i, r in enumerate(table) if r['guid'] == character_guid), len(table))
        st = standing(db, character_guid, t)
        out.append(wire.Record(ch.wire_guid(character_guid), row['name'], row['class'], t, rank, row['level'],
                               st['rating'], st['wins'], st['draws'], st['losses']))
    return out


def elo(rating, other, score):
    expected = 1 / (1 + 10 ** ((other - rating) / 400))
    return round(K * (score - expected))


# -- arena bots ----------------------------------------------------------------------------------
class ArenaBot(bt.Bot):
    """An opponent: a bots.Bot outside any group, ticked by its match."""

    def __init__(self, master, serial, klass, level, rng):
        super().__init__(master, serial, klass, '', level)
        side = next((s for s in SIDES if master.selected_row['race'] in s), {0, 1})
        others = sorted(set().union(*SIDES[:2]) - side) or [0, 1]
        self.race, self.gender = rng.choice(others), rng.randint(0, 1)
        self.looks = tuple(rng.randint(lo, hi) for lo, hi in bt.LOOKS)
        self.setup(level)
        self.name = rng.choice(bt.NAMES.get((self.race, self.gender), ('Gladiator',)))

    @property
    def online(self):
        return self.master is not None and self.master.world_ready


# -- a match ---------------------------------------------------------------------------------------
class Match(pvp.Fight):
    serial = 0

    def __init__(self, arenas, session, arena_type, rng=random):
        super().__init__(arenas.server)
        Match.serial += 1
        self.id = Match.serial
        self.arenas = arenas
        self.s = session
        self.me = pvp.hero_guid(session)
        self.type = arena_type
        self.rng = rng
        self.map_id = rng.choice(sorted(ARENA_MAPS))
        self.state = 'confirm'
        self.timer = None
        self.deadline = time.monotonic() + CONFIRM_SECONDS
        self.inst = None
        self.enemies = []
        self.started_at = None
        self.auto_off_before = False

    def later(self, delay, fn):
        if self.timer is not None:
            self.timer.cancel()
        self.timer = self.server.loop.call_later(delay, fn)

    # -- confirm and travel ---------------------------------------------------------------------
    def offer(self):
        self.s.send(wire.ARENA_ENTER_CONFIRM, wire.build_enter_confirm(self.type, self.id, CONFIRM_SECONDS))
        self.later(CONFIRM_SECONDS, self.confirm_timeout)

    def confirm_timeout(self):
        self.timer = None
        if self.state == 'confirm':
            self.cancel()

    def enter(self):
        s = self.s
        size = wire.TYPES[self.type]
        registry = bt.Bots.of(self.server)
        me = self.me
        self.auto_off_before = me in registry.auto_off
        registry.auto_off.add(me)               # no dungeon auto-fill on the arena "instance"
        mine = [b for b in registry.mine(s)]
        try:
            want = bt.party_for(s.selected_row['class'], [b.klass for b in mine])
            while len(mine) < size - 1:
                klass = want.pop(0) if want else self.rng.choice(bt.DPS)
                bot = registry.add(s, klass)
                bot.auto = True                 # leaves again once the player is back outside
                mine.append(bot)
        except ValueError as e:
            log.info('%s arena: %s', s.peer, e)
            return self.cancel()
        name, red, blue = ARENA_MAPS[self.map_id]
        inst = getattr(s, 'instance', None)
        parent, outside = ((inst.dungeon.parent, inst.dungeon.outside) if inst is not None
                           else (s.map_id, tuple(s.hero_pos)))
        ins.Instances._serial += 1
        dungeon = ins.Dungeon(self.map_id, name, 1, parent, red, outside, portal=False)
        self.inst = ins.Instance(ins.Instances._serial, dungeon, ('arena', self.id))
        self.state = 'entering'
        self.deadline = time.monotonic() + ENTER_TIMEOUT
        ins.Instances.of(self.server).transfer(s, self.map_id, red, self.inst)
        log.info('%s arena %d: %s %dv%d', s.peer, self.id, name, size, size)
        self.later(TICK, self.wait_arrival)

    def wait_arrival(self):
        self.timer = None
        s = self.s
        if not self.alive_session():
            return self.cleanup()
        if s.world_ready and s.instance is self.inst and s.map_id == self.map_id:
            return self.setup()
        if time.monotonic() > self.deadline:
            return self.leave()
        self.later(TICK, self.wait_arrival)

    def alive_session(self):
        return self.s.selected_guid is not None and self.s in getattr(self.server, 'sessions', {self.s})

    # -- the fight ------------------------------------------------------------------------------
    def setup(self):
        s = self.s
        registry = bt.Bots.of(self.server)
        self.add(pvp.HeroFighter(s), 1)
        allies = [b for b in registry.mine(s)]
        for b in allies:
            self.add(pvp.BotFighter(b), 1)
        _, red, blue = ARENA_MAPS[self.map_id]
        level = s.hero_fields.get(ch.F_LEVEL, s.selected_row['level'])
        classes = [s.selected_row['class']] + [b.klass for b in allies]
        for i, klass in enumerate(classes):
            registry.serial += 1
            bot = ArenaBot(s, registry.serial, klass, level, self.rng)
            bot.pos = (blue[0] + 2.5 * (i - (len(classes) - 1) / 2), blue[1], blue[2])
            bot.show()
            self.enemies.append(self.add(pvp.BotFighter(bot), 2))
            self.arenas.by_guid[bot.guid] = self
        team = lambda t: [wire.Member(f.guid, f.name, f.klass, f.level) for f in self.fighters if f.team == t]
        s.send(wire.ARENA_INFO, wire.build_arena_info(wire.MODE_FIGHTING, team(1), team(2)))
        self.state = 'countdown'
        self.count = COUNTDOWN
        self.countdown()

    def countdown(self):
        self.timer = None
        if not self.alive_session() or not self.s.world_ready:
            return self.cleanup()
        self.s.send(wire.ARENA_COUNTDOWN, wire.build_countdown(self.count))
        if self.count > 0:
            self.count -= 1
            return self.later(1.0, self.countdown)
        self.state = 'fight'
        self.started_at = time.monotonic()
        self.next_notice = self.started_at
        self.make_hostile()
        self.tick()

    def tick(self):
        self.timer = None
        if self.over:
            return
        if not self.alive_session() or not self.s.world_ready or self.s.map_id != self.map_id:
            return self.cleanup()
        now = time.monotonic()
        if now >= self.next_notice:
            left = max(0, int(MATCH_SECONDS - (now - self.started_at)))
            self.s.send(wire.ARENA_COUNTDOWN, wire.build_countdown(left, start=False))
            self.next_notice = now + 60
        for f in self.enemies:
            if f.alive:
                pvp.step(self, f, self.rng)
        loser = self.losing_team()
        if loser is None and now - self.started_at >= MATCH_SECONDS:
            loser = min((1, 2), key=self.hp_share)
        if loser is not None:
            return self.finish(winner=3 - loser)
        self.later(TICK, self.tick)

    def hp_share(self, team):
        members = [f for f in self.fighters if f.team == team]
        return sum(f.hp / f.max_hp for f in members if f.alive) / max(1, len(members))

    def losing_team(self):
        for team in (1, 2):
            members = [f for f in self.fighters if f.team == team]
            humans = [f for f in members if f.human]
            if not any(f.alive for f in members) or (humans and not any(f.alive for f in humans)):
                return team
        return None

    def finish(self, winner):
        self.over = True
        self.state = 'done'
        db, me = self.server.db, self.s.selected_guid
        hero = next(f for f in self.fighters if f.human)
        now = time.monotonic()
        mine = standing(db, me, self.type)['rating']
        won = hero.team == winner
        change = elo(mine, mine, 1.0 if won else 0.0)       # bots are rated like the player
        gained = POINTS_WIN if won else POINTS_LOSS
        record(db, me, self.type, change, 'wins' if won else 'losses')
        add_points(db, me, gained)
        leaderboard.add(db, leaderboard.ARENA, me, hero.kills)
        leaderboard.add(db, leaderboard.ARENA_POINT, me, gained)
        results = []
        for f in sorted(self.fighters, key=lambda f: f.team != winner):
            alive_for = (f.died_at or now) - self.started_at
            results.append(wire.Result(f.guid, f.klass, f.team, f.damage, f.healing, f.kills, int(alive_for),
                                       gained if f is hero else 0, change if f is hero else 0,
                                       mine + change if f.human else mine))
        self.make_friendly()
        self.s.send(wire.ARENA_RESULT, wire.build_result(results))
        game = self.s.gameplay
        if game is not None and getattr(game, 'quests', None) is not None:
            from .quests import EVENT_ARENA
            game.quests.on_event(EVENT_ARENA)              # "Complete 4 arena matches, win or lose"
        log.info('%s arena %d: team %d won, rating %+d, %d points', self.s.peer, self.id, winner, change, gained)
        self.later(LEAVE_AFTER, self.leave)

    # -- leaving --------------------------------------------------------------------------------
    def give_up(self):
        if self.state == 'fight' and not self.over:
            self.finish(winner=2)
        self.leave()

    def leave(self):
        """Back where the player queued (0x0815 resets the client's arena state)."""
        self.timer and self.timer.cancel()
        self.timer = None
        s = self.s
        if self.alive_session() and s.instance is self.inst and self.inst is not None:
            for f in self.enemies:
                f.bot.hide()
            ins.Instances.of(self.server).leave(s)
        if self.alive_session():
            s.send(wire.ARENA_ABORT, b'')
        self.cleanup()

    def cancel(self):
        if self.alive_session():
            self.s.send(wire.ARENA_ABORT, b'')
        self.cleanup()

    def cleanup(self):
        if self.timer is not None:
            self.timer.cancel()
            self.timer = None
        self.over = True
        self.make_friendly()
        if self.state != 'confirm' and not self.auto_off_before:
            bt.Bots.of(self.server).auto_off.discard(self.me)
        self.state = 'closed'
        self.arenas.forget(self)

    def mode(self):
        return {'confirm': wire.MODE_ENTERING, 'entering': wire.MODE_ENTERING}.get(self.state, wire.MODE_FIGHTING)


class Arenas:
    """Server-wide: the queue and the running matches."""

    def __init__(self, server):
        self.server = server
        self.queue = {}             # hero wire guid -> (session, type, monotonic joined, timer)
        self.by_guid = {}           # fighter guid -> Match

    @staticmethod
    def of(server):
        a = getattr(server, 'arenas', None)
        if a is None:
            a = server.arenas = Arenas(server)
        return a

    def busy(self, guid):
        return guid in self.queue or guid in self.by_guid

    def match_of(self, session):
        return self.by_guid.get(pvp.hero_guid(session))

    def join(self, session, arena_type):
        me = pvp.hero_guid(session)
        from .groups import Groups
        group = Groups.of(self.server).group_of(me)
        others = [m for m in group.members.values() if m.guid != me and not bt.is_bot_guid(m.guid)] if group else []
        if (arena_type not in wire.TYPES or self.busy(me) or pvp.Duels.of(self.server).busy(me) or others
                or (group is not None and group.leader != me)):
            session.send(wire.ARENA_JOIN, wire.build_join(arena_type, wire.ERR_JOIN))
            return False
        timer = self.server.loop.call_later(QUEUE_SECONDS, self.pop, me)
        self.queue[me] = (session, arena_type, time.monotonic(), timer)
        session.send(wire.ARENA_JOIN, wire.build_join(arena_type))
        log.info('%s joined the %dv%d arena queue', session.peer, wire.TYPES[arena_type], wire.TYPES[arena_type])
        return True

    def quit(self, session, arena_type):
        me = pvp.hero_guid(session)
        queued = self.queue.pop(me, None)
        match = self.by_guid.get(me)
        if queued is not None:
            queued[3].cancel()
        elif match is not None and match.state == 'confirm':
            match.cleanup()
        else:
            session.send(wire.ARENA_QUIT, wire.build_quit(arena_type, wire.ERR_QUIT))
            return False
        session.send(wire.ARENA_QUIT, wire.build_quit(arena_type))
        return True

    def pop(self, guid):
        entry = self.queue.pop(guid, None)
        if entry is None:
            return None
        session, arena_type, _, _ = entry
        if session.selected_guid is None or not session.world_ready:
            return None
        match = Match(self, session, arena_type)
        self.by_guid[guid] = match
        match.offer()
        return match

    def ready(self, session, arena_type, accepted, match_id):
        match = self.match_of(session)
        if match is None or match.id != match_id or match.state != 'confirm':
            return False
        if not accepted:
            match.cancel()
            return False
        match.enter()
        return True

    def abort(self, session):
        match = self.match_of(session)
        if match is not None:
            match.give_up()

    def forget(self, match):
        for guid, m in list(self.by_guid.items()):
            if m is match:
                del self.by_guid[guid]

    def player_data(self, session, guid):
        me = pvp.hero_guid(session)
        if guid != me:
            return wire.build_player_data(guid, wire.MODE_NONE)       # [I] other players: nothing yet
        db = self.server.db
        queued = self.queue.get(me)
        match = self.by_guid.get(me)
        if queued is not None:
            mode, arena_type, seconds = wire.MODE_QUEUED, queued[1], int(time.monotonic() - queued[2])
        elif match is not None:
            mode, arena_type, seconds = match.mode(), match.type, 0
        else:
            mode, arena_type, seconds = wire.MODE_NONE, 0, 0
        return wire.build_player_data(me, mode, arena_type, seconds, records_for(db, session.selected_guid),
                                      points(db, session.selected_guid), POINTS_CAP)

    def top_list(self, arena_type, start, count):
        table = ranked(self.server.db, arena_type)
        count = max(0, min(count, 50))
        rows = [to_record(r, arena_type, start + i) for i, r in enumerate(table[start:start + count])]
        return wire.build_top_list(arena_type, len(table), start, rows)

    def search(self, name, jump):
        db = self.server.db
        row = db.find_character(name) if name else None
        if row is None or row['deleted']:
            return wire.build_search(jump, [])
        return wire.build_search(jump, records_for(db, row['guid'], (0, 2)))


def handlers(session) -> dict:
    def in_world(fn):
        def run(payload):
            if session.world_ready and session.selected_guid is not None:
                fn(payload)
        return run

    arenas = Arenas.of(session.server)

    def on_join(payload):
        arenas.join(session, wire.parse_arena_type(payload))

    def on_quit(payload):
        arenas.quit(session, wire.parse_arena_type(payload))

    def on_ready(payload):
        arenas.ready(session, *wire.parse_ready(payload))

    def on_abort(payload):
        arenas.abort(session)

    def on_player_data(payload):
        session.send(wire.ARENA_PLAYER_DATA, arenas.player_data(session, wire.parse_guid(payload)))

    def on_top_list(payload):
        session.send(wire.ARENA_TOP_LIST, arenas.top_list(*wire.parse_top_list(payload)))

    def on_search(payload):
        session.send(wire.ARENA_SEARCH, arenas.search(*wire.parse_search(payload)))

    def on_release_soul(payload):
        # [I] a player who died in the arena stays down until the match is over
        match = arenas.match_of(session)
        if match is not None and match.state in ('fight', 'done'):
            return
        session.on_release_soul(payload)

    return {wire.C_ARENA_JOIN: in_world(on_join), wire.C_ARENA_QUIT: in_world(on_quit),
            wire.C_ARENA_READY: in_world(on_ready), wire.C_ARENA_ABORT: in_world(on_abort),
            wire.C_ARENA_PLAYER_DATA: in_world(on_player_data), wire.C_ARENA_TOP_LIST: in_world(on_top_list),
            wire.C_ARENA_SEARCH: in_world(on_search), 0x0501: on_release_soul}
