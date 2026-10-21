"""Player-vs-player fights: duels, the shared fighter model the arena (arena.py) builds on, and the
PvP-zone flag. Packet layouts and client evidence: protocol/pvp.py.

Fighters [I policy]: every unit in a fight is a Fighter: the hero of a session (HeroFighter) or a
server bot (BotFighter around a bots.Bot: a party bot or an arena bot). Hits on a fighter go
through Fight.damage, which updates its HP on every human's client (0x009E) and shows the number
(0x0256).

How a hero hits another player [C hostility, I plumbing]: the client lets the hero attack a
Player whose team (Unit+0x3b8) differs from its own (Unit::CanAttack), so every enemy fighter's
team is set to HOSTILE_TEAM on that hero's client with 0x009B ChangeFaction for the fight, and
back to 0 afterwards. Duels also set update field 0x43 bit 8 on both, which Hero::IsHostile reads
together with the duel opponent from 0x019C. On the server, each enemy is put into the hero's
creature list as a Proxy, so targeting, spells (spellcast.py), ranges and party bots work
unchanged; Gameplay.hit hands a hit on a proxy to the fight instead of the creature code, and the
creature AI skips proxies. Proxies with ai 'chase' are what party bots help against (arena);
a duel opponent has ai 'duel', so party bots stay out of duels.

Bot fighting (step) [I]: a bot fights the nearest living enemy with its spellbook (bot_brain.py:
strongest ready single-target spell, walks into range first), and a healer (monk) heals the
weakest ally under MEDIUM first. It runs a tick's distance at a time (advance). Without spell data it uses its class's first kit spell
(bots.ROUTINES). Every hit between fighters lands at PVP_DAMAGE of its creature value, so fights last a few
exchanges.

Duels [C packets, I rules]:
  * The hero targets a Player and asks (0x0196). A party bot of the hero accepts after
    BOT_ANSWER seconds; another player gets the question (0x0197) and answers (0x0198); a refusal
    is told to the asker (0x0199).
  * Accepted: both get 0x019A with the duel flag between them; DUEL_SECONDS later 0x019C starts
    it (field 0x43 bit 8 + hostile team on both clients).
  * Nobody dies in a duel: the loser stops at 1 HP. Then 0x019D ends it and 0x01A1 tells both
    "<winner> just defeated <loser> in a duel!". Leaving the duel area (the client's 0x019F),
    leaving the map or logging out loses; a duel lasts at most DUEL_LIMIT seconds (then the one
    with more HP left wins).
  * Duels are refused while either side is in another fight (duel or arena).
PvP zones: 0x01A2 records the flag on the session (`pvp_zone`); nothing else uses it yet.
"""
import logging
import math
import random
import time

from . import bots as bt
from .protocol import character as ch, pvp as wire, world
from .protocol import spell as sp
from .protocol.combat import UNIT_DEAD, build_creature_move, build_unit_dead

log = logging.getLogger(__name__)

HOSTILE_TEAM = 5            # [I] any team >= 4 other than the hero's 0 (Hero::IsHostile)
BOT_ANSWER = 1.0            # [I] seconds before a party bot accepts a duel
DUEL_LIMIT = 180.0          # [I] seconds
TICK = 0.5
MEDIUM = bt.MEDIUM
PVP_DAMAGE = 0.5            # [I] share of a hit's damage that lands on a player or bot fighter


def hero_guid(session):
    return ch.wire_guid(session.selected_guid)


def _sees(viewer, session):
    from .visibility import Visibility
    return Visibility.of(session.server).sees(viewer, session)


# -- fighters ----------------------------------------------------------------------------------
class Fighter:
    team = 0
    human = False

    def __init__(self):
        self.damage = self.healing = self.kills = 0
        self.died_at = None


class HeroFighter(Fighter):
    human = True

    def __init__(self, session):
        super().__init__()
        self.s = session
        # kept: the session forgets its hero on logout while the fight still ends with it
        self.guid, self.name = hero_guid(session), session.selected_row['name']
        self.klass, self._level = session.selected_row['class'], session.selected_row['level']

    @property
    def level(self):
        return self.s.hero_fields.get(ch.F_LEVEL, self._level)

    @property
    def pos(self):
        return self.s.hero_pos

    @property
    def hp(self):
        return self.s.hero_fields.get(ch.F_HP, 0)

    @property
    def max_hp(self):
        return max(1, self.s.hero_fields.get(ch.F_MAX_HP, 1))

    @property
    def online(self):
        return self.s.world_ready and self.s.selected_guid is not None and hero_guid(self.s) == self.guid

    @property
    def alive(self):
        game = self.s.gameplay
        return self.online and self.hp > 0 and not (game is not None and game.combat.hero_dead)

    def set_hp(self, hp, viewers):
        hp = max(0, min(self.max_hp, hp))
        self.s.gm.set_fields({ch.F_HP: hp})          # players who see the hero get it (visibility.py)
        for v in viewers:
            if v is not self.s and not _sees(v, self.s):
                v.send(0x009e, world.build_value_update(self.guid, {ch.F_HP: hp}))

    def die(self, killer, viewers):
        game = self.s.gameplay
        if game is not None:
            game.combat.hero_died(killer)
        for v in viewers:
            if v is not self.s and not (game is not None and _sees(v, self.s)):
                v.send(UNIT_DEAD, build_unit_dead(self.guid, self.pos))


class BotFighter(Fighter):
    def __init__(self, bot):
        super().__init__()
        self.bot = bot

    guid = property(lambda self: self.bot.guid)
    name = property(lambda self: self.bot.name)
    klass = property(lambda self: self.bot.klass)
    level = property(lambda self: self.bot.level)
    pos = property(lambda self: self.bot.pos)
    hp = property(lambda self: self.bot.hp)
    max_hp = property(lambda self: self.bot.max_hp)
    alive = property(lambda self: self.bot.alive)
    online = property(lambda self: self.bot.online)

    def set_hp(self, hp, viewers):
        self.bot.set_hp(hp)                 # tells its master

    def die(self, killer, viewers):
        self.bot.die(killer)


class Proxy(dict):
    """A hostile player in a hero's creature list (see the module text): position, HP and level
    are read from the fighter."""
    LIVE = {'pos', 'hp', 'max_hp', 'level'}

    def __init__(self, fighter, ai):
        super().__init__(pvp=fighter, entry=0, name=fighter.name, ai=ai, passive=True, home=fighter.pos)

    def __getitem__(self, key):
        if key in self.LIVE:
            return getattr(dict.__getitem__(self, 'pvp'), key)
        return dict.__getitem__(self, key)


def struck(session, proxy, entry, amount, result, attacker):
    """Gameplay.hit hook: the hero (or one of its party bots) hit a hostile player."""
    fighter = dict.__getitem__(proxy, 'pvp')
    fight = getattr(fighter, 'fight', None)
    if fight is not None:
        fight.damage(attacker or hero_guid(session), fighter, entry, amount, result)


# -- a fight -----------------------------------------------------------------------------------
class Fight:
    """Two sides of fighters. Subclasses decide what a downed fighter means (`floor`, `down`)."""
    floor = 0               # HP a fighter stops at (duels: 1)
    ai = 'chase'

    def __init__(self, server):
        self.server = server
        self.fighters = []
        self.over = False
        self.hostile_on = False

    def add(self, fighter, team):
        fighter.team = team
        fighter.fight = self
        self.fighters.append(fighter)
        return fighter

    def humans(self):
        return [f for f in self.fighters if f.human]

    def viewers(self):
        return [f.s for f in self.humans() if f.online]

    def find(self, guid):
        return next((f for f in self.fighters if f.guid == guid), None)

    def foes(self, me):
        return [f for f in self.fighters if f.team != me.team and f.alive]

    def allies(self, me):
        return [f for f in self.fighters if f.team == me.team and f.alive]

    def send(self, opcode, payload):
        for s in self.viewers():
            s.send(opcode, payload)

    # -- hostility on the clients -------------------------------------------------------------
    def make_hostile(self):
        """Every human sees the other side as hostile (team + creature-list proxy)."""
        self.hostile_on = True
        for me in self.humans():
            game = me.s.gameplay
            for f in self.fighters:
                if f.team != me.team:
                    me.s.send(wire.CHANGE_FACTION, wire.build_change_faction(f.guid, HOSTILE_TEAM))
                    if game is not None:
                        game.creatures[f.guid] = Proxy(f, self.ai)

    def make_friendly(self):
        if not self.hostile_on:
            return
        self.hostile_on = False
        for me in self.humans():
            game = me.s.gameplay
            for f in self.fighters:
                if f.team != me.team and me.online:
                    me.s.send(wire.CHANGE_FACTION, wire.build_change_faction(f.guid, 0))
                if game is not None and isinstance(game.creatures.get(f.guid), Proxy):
                    del game.creatures[f.guid]
                    if game.target == f.guid:
                        game.target = 0

    def unproxy(self, fighter):
        for s in self.viewers():
            game = s.gameplay
            if game is not None and isinstance(game.creatures.get(fighter.guid), Proxy):
                del game.creatures[fighter.guid]

    # -- hits ---------------------------------------------------------------------------------
    def damage(self, attacker, victim, entry, amount, result=sp.DAMAGE_HIT):
        if self.over or not victim.alive or amount <= 0:
            return 0
        amount = min(max(1, round(amount * PVP_DAMAGE)), victim.hp - self.floor)
        if amount <= 0:
            return 0
        for s in self.viewers():
            s.send(0x0256, sp.build_spell_damage_log(attacker, victim.guid, entry, result, amount, hero_guid(s)))
        source = self.find(attacker)
        if source is not None:
            source.damage += amount
        victim.set_hp(victim.hp - amount, self.viewers())
        if victim.hp <= self.floor:
            if source is not None:
                source.kills += 1
            self.down(victim, source)
        return amount

    def heal(self, healer, target, entry, amount):
        if self.over or not target.alive:
            return 0
        amount = min(amount, target.max_hp - target.hp)
        if amount <= 0:
            return 0
        for s in self.viewers():
            s.send(0x0256, sp.build_spell_damage_log(healer, target.guid, entry, sp.DAMAGE_HEAL, amount, hero_guid(s)))
        source = self.find(healer)
        if source is not None:
            source.healing += amount
        target.set_hp(target.hp + amount, self.viewers())
        return amount

    def down(self, victim, killer):
        victim.died_at = time.monotonic()
        self.unproxy(victim)
        victim.die(killer.guid if killer else 0, self.viewers())


# -- bots in a fight -----------------------------------------------------------------------------
def bot_cast(bot, entry, cast_ms, visual, speed, target, point, done):
    """Show a bot's cast to its master and run `done()` when it lands (bots.Bot.cast_spell needs a
    creature target; this one does not)."""
    s = bot.master
    loop = s.server.loop
    s.send(0x024a, sp.build_spell_start(bot.guid, entry, cast_ms, visual, target, point))
    bot.casting = True

    def complete():
        bot.casting = False
        if not bot.alive or not bot.online:
            return
        s.send(0x024b, sp.build_spell_go(bot.guid, entry, visual, target, point, speed))
        delay = math.dist(bot.pos, point) / speed if speed > 0 else 0
        loop.call_later(min(delay, 3.0), done) if delay > 0 else done()
    loop.call_later(cast_ms / 1000, complete) if cast_ms else complete()


def step(fight, me, rng=random):
    """One combat decision for a bot fighter (see the module text). True when it acted."""
    bot = me.bot
    now = time.monotonic()
    if not me.alive or bot.casting or now < bot.ready_at or fight.over:
        return False
    book = bot.book
    if me.klass == bt.HEALER:
        hurt = [a for a in fight.allies(me) if a.hp < MEDIUM * a.max_hp]
        heal = next((h for h in book['heal'] + book['group_heal'] if bot.ready(h, now)), None) if book['heal'] or book['group_heal'] else None
        if hurt:
            weakest = min(hurt, key=lambda a: a.hp / a.max_hp)
            if heal is not None:
                return _cast_book(fight, bot, heal, weakest, rng, friendly=True)
            if not any(book.values()) and bt.ROUTINES[bt.HEALER][2]:
                return _cast_simple(fight, bot, bt.ROUTINES[bt.HEALER][2], weakest, bt.RANGED, friendly=True)
    foes = fight.foes(me)
    if not foes:
        return False
    target = min(foes, key=lambda f: math.dist(f.pos, me.pos))
    spell = next((x for x in book['single'] if bot.ready(x, now)), None)
    if spell is not None:
        return _cast_book(fight, bot, spell, target, rng)
    if any(book.values()):
        return True                          # all on cooldown: wait
    attack, reach, _ = bt.ROUTINES.get(me.klass, bt.ROUTINES[1])
    return _cast_simple(fight, bot, attack, target, reach)


def advance(bot, goal, short=0.0, dt=TICK):
    """Run towards `goal` for one tick (bots.Bot.walk jumps the server position to the goal at
    once, which lets others hit a bot that is still running on the client)."""
    d = math.dist(bot.pos, goal)
    if d <= short:
        return
    speed = bot.master.cfg.run_speed
    k = min(d - short, speed * dt * 1.2) / d
    dest = tuple(p + (g - p) * k for p, g in zip(bot.pos, goal))
    bot.master.send(0x0096, build_creature_move(bot.guid, bot.pos, dest, speed))
    bot.pos = dest


def _in_reach(bot, target, reach):
    if math.dist(bot.pos, target.pos) > reach:
        advance(bot, target.pos, reach * 0.8)
        return False
    return True


def _cast_book(fight, bot, spell, target, rng, friendly=False):
    if not _in_reach(bot, target, bot.reach(spell)):
        return True
    amount = bot.roll(spell, rng)
    bot.cooldowns[spell.id] = time.monotonic() + spell.cooldown / 1000
    bot.ready_at = time.monotonic() + max(spell.gcd, 1000) / 1000 + max(0, spell.cast) / 1000
    act = fight.heal if friendly else fight.damage
    bot_cast(bot, spell.id, max(0, min(5000, spell.cast)), spell.visual, spell.speed, target.guid, target.pos,
             lambda: act(bot.guid, target, spell.id, amount))
    return True


def _cast_simple(fight, bot, entry, target, reach, friendly=False):
    if not _in_reach(bot, target, reach):
        return True
    cast_ms, visual, speed = bot.spell(entry) if bot.master.gameplay is not None else (0, 0, 0.0)
    amount = (10 + 3 * bot.level) if friendly else (8 + 2 * bot.level)
    bot.ready_at = time.monotonic() + bt.GLOBAL_COOLDOWN + cast_ms / 1000
    act = fight.heal if friendly else fight.damage
    bot_cast(bot, entry, cast_ms, visual, speed, target.guid, target.pos, lambda: act(bot.guid, target, entry, amount))
    return True


# -- duels -------------------------------------------------------------------------------------
class Duel(Fight):
    floor = 1
    ai = 'duel'

    def __init__(self, server, asker, other):
        super().__init__(server)
        self.asker = self.add(asker, 1)
        self.other = self.add(other, 2)
        self.started = False
        self.flag = tuple((a + b) / 2 for a, b in zip(asker.pos, other.pos))
        self.timer = None
        self.ends_at = None

    def loop(self):
        return self.server.loop

    def accept(self):
        """Both see the flag and the 5 s countdown; then the duel starts."""
        for f in self.humans():
            accepter = f.guid if f is self.other else self.other.guid
            f.s.send(wire.DUEL_ACCEPTED, wire.build_duel_accepted(accepter, self.flag))
        self.timer = self.loop().call_later(wire.DUEL_SECONDS, self.start)
        log.info('duel %s vs %s accepted', self.asker.name, self.other.name)

    def start(self):
        self.timer = None
        if self.over:
            return
        if not (self.asker.online and self.other.online):
            return self.cancel()
        self.started = True
        self.ends_at = time.monotonic() + DUEL_LIMIT
        flags = {f.guid: wire.DUEL_FLAG for f in self.fighters}
        for me in self.humans():
            for guid, value in flags.items():
                me.s.send(0x009e, world.build_value_update(guid, {wire.F_PVP_FLAGS: value}))
            opponent = self.other if me is self.asker else self.asker
            me.s.send(wire.DUEL_START, wire.build_guid(opponent.guid))
        self.make_hostile()
        for f in self.fighters:
            if isinstance(f, BotFighter):
                f.bot.pvp = self
        self.timer = self.loop().call_later(TICK, self.tick)
        log.info('duel %s vs %s started', self.asker.name, self.other.name)

    def tick(self):
        self.timer = None
        if self.over:
            return
        for f in self.fighters:
            if not f.online or (f.human and f.s.map_id != self.map_id(f)):
                return self.end(winner=self.opponent(f), loser=f)
        if time.monotonic() >= self.ends_at:
            a, b = self.asker, self.other
            return self.end(*((a, b) if a.hp / a.max_hp >= b.hp / b.max_hp else (b, a)))
        self.timer = self.loop().call_later(TICK, self.tick)

    def map_id(self, f):
        if not hasattr(self, '_maps'):
            self._maps = {x.guid: x.s.map_id for x in self.humans()}
        return self._maps.get(f.guid)

    def opponent(self, f):
        return self.other if f is self.asker else self.asker

    def drive(self, bot):
        """bots.Bot.tick hook while a party bot duels its master."""
        me = self.find(bot.guid)
        if me is not None and self.started and not self.over:
            step(self, me)

    def down(self, victim, killer):
        self.end(winner=self.opponent(victim), loser=victim)

    def forfeit(self, fighter):
        if self.started:
            self.end(winner=self.opponent(fighter), loser=fighter)
        else:
            self.cancel()

    def cancel(self):
        if self.over:
            return
        self._close()
        self.send(wire.DUEL_CANCELED, b'')
        log.info('duel %s vs %s canceled', self.asker.name, self.other.name)

    def end(self, winner, loser):
        if self.over:
            return
        self._close()
        self.send(wire.DUEL_END, b'')
        self.send(wire.DUEL_DEFEATED_NAMES, wire.build_duel_defeated_names(winner.name, loser.name))
        log.info('duel: %s defeated %s', winner.name, loser.name)

    def _close(self):
        self.over = True
        if self.timer is not None:
            self.timer.cancel()
            self.timer = None
        if self.started:
            for me in self.humans():
                if me.online:
                    for f in self.fighters:
                        me.s.send(0x009e, world.build_value_update(f.guid, {wire.F_PVP_FLAGS: 0}))
        self.make_friendly()
        for f in self.fighters:
            if isinstance(f, BotFighter):
                f.bot.pvp = None
                f.bot.casting = False
        Duels.of(self.server).forget(self)


class Duels:
    """Server-wide: pending requests and running duels."""

    def __init__(self, server):
        self.server = server
        self.pending = {}           # target wire guid -> asker session
        self.by_guid = {}           # fighter guid -> Duel

    @staticmethod
    def of(server):
        d = getattr(server, 'duels', None)
        if d is None:
            d = server.duels = Duels(server)
        return d

    def busy(self, guid):
        from .arena import Arenas
        return guid in self.by_guid or Arenas.of(self.server).busy(guid)

    def session_of(self, guid):
        return next((s for s in list(getattr(self.server, 'sessions', ())) if s.selected_guid is not None
                     and s.world_ready and hero_guid(s) == guid), None)

    def request(self, session, target):
        me = hero_guid(session)
        bot = next((b for b in bt.Bots.of(self.server).mine(session) if b.guid == target), None)
        other = self.session_of(target)
        if (target == me or self.busy(me) or self.busy(target)
                or (bot is None and (other is None or other.map_id != session.map_id))
                or (bot is not None and not bot.alive)):
            session.send(wire.DUEL_REFUSED, wire.build_guid(target))
            return False
        if bot is not None:
            duel = self.begin(HeroFighter(session), BotFighter(bot))
            self.server.loop.call_later(BOT_ANSWER, lambda: duel.over or duel.accept())
            return True
        self.pending[target] = session
        other.send(wire.DUEL_REQUEST, wire.build_guid(me))
        log.info('%s asks %s to duel', session.peer, other.peer)
        return True

    def answer(self, session, asker_guid, accepted):
        me = hero_guid(session)
        asker = self.pending.pop(me, None)
        if asker is None or hero_guid(asker) != asker_guid or not asker.world_ready:
            return False
        if not accepted or self.busy(me) or self.busy(asker_guid):
            asker.send(wire.DUEL_REFUSED, wire.build_guid(me))
            return False
        self.begin(HeroFighter(asker), HeroFighter(session)).accept()
        return True

    def begin(self, a, b):
        duel = Duel(self.server, a, b)
        for f in duel.fighters:
            self.by_guid[f.guid] = duel
        return duel

    def forget(self, duel):
        for f in duel.fighters:
            if self.by_guid.get(f.guid) is duel:
                del self.by_guid[f.guid]

    def of_session(self, session):
        return self.by_guid.get(hero_guid(session))


def handlers(session) -> dict:
    def in_world(fn):
        def run(payload):
            if session.world_ready and session.selected_guid is not None:
                fn(payload)
        return run

    duels = Duels.of(session.server)

    def on_request(payload):
        duels.request(session, wire.parse_guid(payload))

    def on_answer(payload):
        guid, accepted, _answered = wire.parse_duel_answer(payload)
        duels.answer(session, guid, accepted)

    def on_out_of_range(payload):
        duel = duels.of_session(session)
        if duel is not None:
            duel.forfeit(duel.find(hero_guid(session)))

    def on_pvp_zone(payload):
        entered, zone = wire.parse_pvp_zone(payload)
        session.pvp_zone = zone if entered else None
        log.info('%s %s PvP zone %d', session.peer, 'entered' if entered else 'left', zone)

    return {wire.C_DUEL_REQUEST: in_world(on_request), wire.C_DUEL_ANSWER: in_world(on_answer),
            wire.C_DUEL_OUT_OF_RANGE: in_world(on_out_of_range), wire.C_PVP_ZONE: in_world(on_pvp_zone)}
