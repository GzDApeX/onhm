"""Festival mini-games: the events the original server ran from graphml scripts the client and the
APK never shipped. Data in festival_games.json (festival_data.py), the client's chat menus and
quests; what the scripts did is [I] unless marked.

  * Run Quickly (501, Franky in Greenmont): the daily race "Run Quickly!!" (quest 500002) is timed
    [I data: quests.tbl col 13 = 120 s]: visit Braund, Debrinia and Flying Jack (objective texts
    "visit Braund"...) and get back to Franky before the time runs out, for a card of summer
    speed certificate (quest choice). The visits are trigger objectives counted on the hello to
    those NPCs (0x0516) while the race runs. Time out: [C] 0x0459 HandleQuestFailed @0x100025828
    (u32 log slot, u32 [U] 0) marks the log entry failed and prints "<title> ..." (string 0x3f2),
    then the quest is dropped (0x044B) so it can be taken again. The log carries the timer
    (QuestLog +0x3b4 / +0xc4, Hero::UpdateQuests @0x10010d938 counts +0xc4 up once a second while
    both are non-zero) [U which one the log shows]. Franky's "I got horsewhip, saddle, halter"
    (exchange_run_quickly) trades one of each for the Run Quickly!! item (516917); the three drop
    from the creatures of APK loot features 501083/501084 while the event runs.
  * Wisdom Questions (502, Smart Emily): the quiz lives in the client's chat menus [C data]
    (500025 -> 500030 -> 500029 -> 500028, each question a <random> pick of <randomtext> blocks the
    client draws itself; link_menu=1 is the right answer, link_menu=2 the wrong one). The scripts
    on the links tell the server how it went ([C] HyperlinkCallback @0x100281720 sends the link's
    script slots first, kind 2, then the menu link, kind 1): answer_begin (854) starts it and puts
    "Erudite's Sigil" 6643 on the hero (3 h, spell col 31; the root menu shows "no more questions"
    while the hero has it: has_aura=6643), answer_close (501188) = first answer wrong,
    wisdom_answer_right1..3 (501185..501187) = 1..3 right. Reward per right answer [I]: a card of
    summer wisdom certificate (Aaron's quests 500004..500006 take 15/60/200 of them), plus an O&C
    knowledge card box (516966; its APK loot: one of 42 knowledge cards, 2 % a wisdom card).
  * Mid-Autumn quiz (507, Smart Amy, whose festival column says 514 "Test - No Use"; her chat menu
    500037 is the Mid-Autumn quiz): the same flow, sigil 516143 (1 h); only all three right
    (midautumn_quiz_win 501204) pays: a Gift bag (mid autumn) 516999 [I].
  * QiXi (503, Weave girl and Cowboy in the Under Realm): "Fight for love" 500007 "Find and escort
    weave girl to cowboy's position": her link (Qixi_quest_escort_start) makes her follow
    the hero on the navmesh; halfway a Dark Killer's Phantom (512894, "_QiXievent") jumps the hero.
    She counts the objective when she reaches the Cowboy; it fails if the hero leaves her (> 60 m,
    e.g. a teleport) or she is gone.
  * Boss Rush (504): four Gold Burning Horns (rank 4, level 70) stand at the four "creat judgement"
    script spawners (judgement_1..4 = scripts 501198..501201): two in Eternal Frostlund, two in
    the Under Realm. [I] Every full hour while the event runs the rush calls them one after the
    other: one at a time, the next a minute after the last falls (or 15 minutes after it came, if
    nobody kills it), announced to everyone in the world. Each boss drops its APK loot
    (BossEvent: summer technique certificate + 1-3 x 6199). Heroes within 150 m of the spot see it
    (one boss per hero's world, as the rest of the open world); the first kill ends the wave.
  * Exchanges: every chat-menu link that names a trade (Doom's pumpkins, the Christmas lucky
    candy, mooncakes, zongzi, anniversary medals, lucky crosses, dungeon boss cards...) takes the
    items and gives the reward [C data: the link text]. Rune-spending rewards are left out.
  * Event drops [I rates]: small pumpkins (Halloween / Post-Halloween), the Run Quickly parts and
    the Mid-Autumn letter cakes drop from the creatures of APK features 501083/501084/501098.
  * Festival boxes: using a festival box (pumpkin suits, knowledge cards, moon cakes, treasure bag,
    Duanwu weapon box) opens it into the bag by its APK loot [I: the client sends 0x031B for any
    bag item; how the original opened them is not known]. Charge (rune) boxes stay closed.
"""
import json
import logging
import math
import random
import time
from pathlib import Path

from . import festivals as fest
from .protocol import character as ch
from .protocol import npc as npc_proto
from .protocol import quest as qproto
from .protocol.item import build_object_remove

log = logging.getLogger(__name__)

RUN_QUICKLY, WISDOM, BOSS_RUSH = 501, 502, 504
GAMES = {RUN_QUICKLY: 'Run Quickly', WISDOM: 'Wisdom Questions', fest.QIXI: 'QiXi escort', BOSS_RUSH: 'Boss Rush',
         fest.MID_AUTUMN: 'Mid-Autumn quiz'}
ALIASES = {'race': RUN_QUICKLY, 'runquickly': RUN_QUICKLY, 'run': RUN_QUICKLY, 'wisdom': WISDOM, 'quiz': WISDOM,
           'wisdomquestions': WISDOM, 'qixi': fest.QIXI, 'escort': fest.QIXI, 'bossrush': BOSS_RUSH,
           'rush': BOSS_RUSH, 'boss': BOSS_RUSH, 'midautumn': fest.MID_AUTUMN, 'halloween': fest.HALLOWEEN,
           'posthalloween': fest.POST_HALLOWEEN, 'christmas': fest.CHRISTMAS_2013, 'winter': fest.WINTER_SOLSTICE}

# -- Run Quickly --------------------------------------------------------------------------------
RACE_QUEST = 500002
RACE_STOPS = (3113, 2501, 2613)            # Braund, Debrinia, Flying Jack (objective texts) [C data]
HORSEWHIP, HALTER, SADDLE, RUN_QUICKLY_ITEM = 516914, 516915, 516916, 516917
EXCHANGE_RUN_QUICKLY = 501183
# -- quizzes --------------------------------------------------------------------------------------
SMART_EMILY, SMART_AMY, AMY_ROOT = 512877, 512896, 500037
ANSWER_BEGIN, ANSWER_CLOSE = 854, 501188
RIGHT = {501185: 1, 501186: 2, 501187: 3}
MID_AUTUMN_WIN = 501204
QUIZ_SIGIL = {WISDOM: 6643, fest.MID_AUTUMN: 516143}          # spell_new rows [C data]
QUIZ_SECONDS = {WISDOM: 3 * 3600, fest.MID_AUTUMN: 3600}      # spell col 31 (10800000 / 3600000 ms)
WISDOM_CARD, KNOWLEDGE_BOX, MOON_GIFT_BAG = 516918, 516966, 516999
# -- QiXi ----------------------------------------------------------------------------------------
ESCORT_QUEST, WEAVE_GIRL, COWBOY, PHANTOM = 500007, 512880, 512881, 512894
ESCORT_SCRIPT = 501189
ESCORT_SPEED = 7.0          # [I] m/s, she runs after the hero
ESCORT_FOLLOW = 4.0         # [I] she stops this close to the hero
ESCORT_LEASH = 60.0         # [I] the escort fails when the hero is farther than this
ESCORT_ARRIVE = 8.0         # [I] she counts once this close to the Cowboy
ESCORT_TICK = 0.5
# -- Boss Rush -----------------------------------------------------------------------------------
RUSH_BOSSES = (512882, 512884, 512885, 512886)   # in the order of their judgement_1..4 spawners
RUSH_RANGE = 150.0
RUSH_GAP = 60.0             # [I] seconds between a boss falling and the next one appearing
RUSH_WAVE_LIMIT = 15 * 60.0 # [I] a boss nobody kills moves on after this
RUSH_TICK = 3.0
# -- drops and boxes -----------------------------------------------------------------------------
PUMPKIN_SMALL = 517015
DROPS = {   # item -> (festivals it drops in, chance per kill) [I]
    HORSEWHIP: ((RUN_QUICKLY,), 0.03), HALTER: ((RUN_QUICKLY,), 0.03), SADDLE: ((RUN_QUICKLY,), 0.03),
    PUMPKIN_SMALL: ((fest.HALLOWEEN, fest.POST_HALLOWEEN), 0.25),
    516995: ((fest.MID_AUTUMN, fest.POST_MID_AUTUMN), 0.03), 516996: ((fest.MID_AUTUMN, fest.POST_MID_AUTUMN), 0.03),
    516997: ((fest.MID_AUTUMN, fest.POST_MID_AUTUMN), 0.03), 516998: ((fest.MID_AUTUMN, fest.POST_MID_AUTUMN), 0.03),
}
BOXES = frozenset({516854, 516902, 516904, 516905, 516906, 516907, 516908, 516909, 516910, 516911,
                   KNOWLEDGE_BOX, MOON_GIFT_BAG, 517013, 517048})
BOX_CLASS = 5                   # items col 1: containers (gift packs, chests, dungeon reward boxes)
# [owner: no pay-to-win] boxes the original sold for real money stay closed; test items too
CLOSED_BOXES = frozenset({517007, 517012, 10027})     # First / Halloween Charge Gift Box, "test"
# [I] the Dragon Boat zongzi: no table says where they come from (their text: "Zheng Yuan in the
# Mist Trader base camp would love this"); any creature of level 15+ drops one now and then while
# the festival runs, as the other festival drops
ANY_KILL_DROPS = {10987: ((fest.DRAGON_BOAT,), 0.05, 15), 10988: ((fest.DRAGON_BOAT,), 0.05, 15),
                  10989: ((fest.DRAGON_BOAT,), 0.05, 15)}


def is_box(session, entry):
    """Festival boxes, and every other container (items col 1 == 5) with item loot rows in the
    APK tables (class gift packs, chests, Dungeon Reward boxes, the Mysterious Heart Box...), but
    not the paid Charge boxes. Before 2026-10-28 only the festival boxes opened."""
    if entry in BOXES:
        return True
    if entry in CLOSED_BOXES:
        return False
    from . import economy, server_tables
    raw = economy.raw_of(session.server, entry) or {}
    name = (getattr(session.server, 'item_catalog', {}).get(entry) or {}).get('name') or ''
    tables = server_tables.load_server_tables(session.server)
    return (int(raw.get('1') or 0) == BOX_CLASS and 'charge' not in name.lower()
            and bool(tables.get('loot', {}).get('item', {}).get(str(entry))))


def load_data(server):
    data = getattr(server, 'festival_games_data', None)
    if data is None:
        path = Path(server.cfg.gameplay_data_path).with_name('festival_games.json')
        data = json.loads(path.read_text()) if path.exists() else {}
        data.setdefault('exchanges', {})
        data.setdefault('drops', {})
        data.setdefault('timed', {})
        for feature in data['drops'].values():
            feature['_set'] = frozenset(feature['creatures'])
        server.festival_games_data = data
        prepare_quests(server)
    return data


def prepare_quests(server):
    """[I] The race visits and the escort as trigger objectives (the client draws "visit Braund
    0/1" from the objective texts the quests already have) on NPCs: `npc_triggers` makes quests.py
    mark them as creatures (0x0450 kind 0x40a), not static objects."""
    from .quests import load_quest_data
    quests = load_quest_data(server).get('quests', {})
    if str(RACE_QUEST) in quests:
        quests[str(RACE_QUEST)].update(triggers=[[e, 1] for e in RACE_STOPS], npc_triggers=True)
    if str(ESCORT_QUEST) in quests:
        quests[str(ESCORT_QUEST)].update(triggers=[[WEAVE_GIRL, 1]], npc_triggers=True)


def festival_id(name):
    key = ''.join(c for c in name.lower() if c.isalnum())
    if key.isdigit():
        return int(key)
    if key in ALIASES:
        return ALIASES[key]
    for fid, label in {**fest.NAMES, **GAMES}.items():
        if key == ''.join(c for c in label.lower() if c.isalnum()):
            return fid
    raise ValueError(f'unknown festival "{name}"')


def running(server):
    return fest.active(server)


def say(session, text):
    from .protocol import chat
    if session.selected_guid is None:
        return
    session.send(0x0421, chat.build_chat_message(ch.wire_guid(session.selected_guid), 'System', chat.SPEAK, text))


def state(session):
    st = getattr(session, 'festival_games', None)
    if st is None:
        st = session.festival_games = dict(race=None, quiz=None, escort=None, rush=None)
    return st


# -- persistence (quiz cooldowns) --------------------------------------------------------------------------
SCHEMA = """
CREATE TABLE IF NOT EXISTS character_festival_cooldowns (
    character_guid INTEGER NOT NULL,
    game INTEGER NOT NULL,
    ends REAL NOT NULL,
    PRIMARY KEY (character_guid, game)
);
"""


def _table(db):
    if not getattr(db, '_festival_games_ready', False):
        with db._lock:
            db.conn.executescript(SCHEMA)
            db.conn.commit()
        db._festival_games_ready = True


def cooldown_left(session, game):
    db = session.db
    _table(db)
    with db._lock:
        row = db.conn.execute('SELECT ends FROM character_festival_cooldowns WHERE character_guid = ? AND game = ?',
                              (session.selected_guid, game)).fetchone()
    return max(0.0, row[0] - time.time()) if row else 0.0


def set_cooldown(session, game, seconds):
    db = session.db
    _table(db)
    with db._lock:
        db.conn.execute('INSERT OR REPLACE INTO character_festival_cooldowns VALUES (?, ?, ?)',
                        (session.selected_guid, game, time.time() + seconds))
        db.conn.commit()


def clear_cooldowns(session):
    db = session.db
    _table(db)
    with db._lock:
        db.conn.execute('DELETE FROM character_festival_cooldowns WHERE character_guid = ?', (session.selected_guid,))
        db.conn.commit()


def show_sigil(session, game, seconds):
    """The quiz's "no more questions" aura on the hero (the root menu's has_aura condition)."""
    from .protocol import spell as wire
    spell_id = QUIZ_SIGIL[game]
    book = getattr(session.gameplay, 'book', None)
    spell = book.get(spell_id) if book is not None else None
    ms = int(seconds * 1000)
    hero = ch.wire_guid(session.selected_guid)
    session.send(0x02b6, wire.build_aura_add(hero, hero, spell_id, getattr(spell, 'visual', 0) or 0, ms,
                                             QUIZ_SECONDS[game] * 1000, True))


# -- items ---------------------------------------------------------------------------------------
def item_name(session, entry):
    return ((getattr(session.server, 'item_catalog', {}) or {}).get(entry) or {}).get('name', f'item {entry}')


def give(session, items, reason):
    from . import economy
    got = []
    for entry, count in items:
        left = economy.give(session, entry, count)
        if left:
            log.info('%s %s: %d x %d did not fit in the bag', session.peer, reason, left, entry)
            count -= left
        if count <= 0:
            continue
        got.append(f'{count} x {item_name(session, entry)}' if count > 1 else item_name(session, entry))
    if session.gameplay is not None:
        session.gameplay.quests.sync_items()
    return got


def exchange(session, costs, gives, reason):
    """Take costs, give gives (all or nothing). True when traded."""
    from . import economy
    guid = session.selected_guid
    short = [(e, n) for e, n in costs if economy.count_in_bag(session.db, guid, e) < n]
    if short:
        say(session, 'You need ' + ', '.join(f'{n} x {item_name(session, e)}' for e, n in costs) + '.')
        return False
    for entry, count in costs:
        economy.take_from_bag(session.db, guid, entry, count, session)
    got = give(session, gives, reason)
    say(session, f"You received {', '.join(got)}.")
    log.info('%s exchange %s: %s -> %s', session.peer, reason, costs, gives)
    return True


# -- Run Quickly ------------------------------------------------------------------------------------
def race_limit(session, qid):
    return int(load_data(session.server)['timed'].get(str(qid), 0))


def race_started(session, qid):
    """After the accept (whose log already carries the timer: on_add sets quests.timers first)."""
    limit = race_limit(session, qid)
    if not limit:
        return
    quests = session.gameplay.quests
    start = quests.timers.setdefault(qid, (limit, time.monotonic()))[1]
    state(session)['race'] = dict(qid=qid, start=start)
    session.server.loop.call_later(limit, race_timeout, session, qid, start)
    say(session, f'Go! You have {limit} seconds: Braund, Debrinia, Flying Jack, then back to Franky.')
    log.info('%s race %d started (%d s)', session.peer, qid, limit)


def race_timeout(session, qid, start):
    st = state(session)
    if getattr(session, 'closed', False) or not st['race'] or st['race']['start'] != start:
        return
    fail_race(session, qid, 'Too late! Franky shakes his head. Try again.')


def fail_race(session, qid, text):
    st = state(session)
    st['race'] = None
    game = session.gameplay
    quests = game.quests
    quests.timers.pop(qid, None)
    st_q = quests.active.get(qid)
    if st_q is None:
        return
    session.send(0x0459, qproto.build_quest_failed(st_q['slot']))
    quests.destroy(st_q['slot'], qid)
    say(session, text)
    log.info('%s race %d failed', session.peer, qid)


def race_visit(session, npc_entry):
    st = state(session)
    race = st['race']
    quests = session.gameplay.quests
    if not race or race['qid'] not in quests.active or npc_entry not in RACE_STOPS:
        return False
    for i, goal in quests.goals_of(race['qid'], qproto.GOAL_TRIGGER):
        if goal[1] == npc_entry and quests.count(race['qid'], i):
            left = race['start'] + quests.timers.get(race['qid'], (0, 0))[0] - time.monotonic()
            say(session, f'Checkpoint! {max(0, int(left))} seconds left.')
            return True
    return False


def race_finished(session, qid):
    st = state(session)
    if st['race'] and st['race']['qid'] == qid:
        st['race'] = None
        session.gameplay.quests.timers.pop(qid, None)


# -- quizzes -------------------------------------------------------------------------------------
def quiz_begin(session, npc, guid, game):
    st = state(session)
    left = cooldown_left(session, game)
    if left > 0:
        say(session, f'There are no more questions for you right now, try again in {int(left // 60) + 1} minutes.')
        npc['blocked'] = True            # the client's menu link that follows gets the dialog closed
        show_sigil(session, game, left)
        session.send(0x0517, npc_proto.build_gossip(guid, 0))
        return True
    set_cooldown(session, game, QUIZ_SECONDS[game])
    show_sigil(session, game, QUIZ_SECONDS[game])
    st['quiz'] = dict(game=game, npc=guid)
    log.info('%s quiz %d started at %#x', session.peer, game, guid)
    return True


def quiz_end(session, guid, right=0, win=False):
    st = state(session)
    quiz = st['quiz']
    st['quiz'] = None
    if not quiz or quiz['npc'] != guid:
        log.info('%s quiz result without a quiz at %#x', session.peer, guid)
        return True
    if quiz['game'] == WISDOM and right:
        got = give(session, [(WISDOM_CARD, right), (KNOWLEDGE_BOX, 1)], 'Wisdom Questions')
        say(session, f"{right} right answer{'s' if right > 1 else ''}! You received {', '.join(got)}.")
    elif quiz['game'] == fest.MID_AUTUMN and win:
        got = give(session, [(MOON_GIFT_BAG, 1)], 'Mid-Autumn quiz')
        say(session, f"All right! You received {', '.join(got)}.")
    log.info('%s quiz %d ended: %d right, win %s', session.peer, quiz['game'], right, win)
    return True


# -- QiXi escort ---------------------------------------------------------------------------------
def escort_start(session, npc, guid):
    game = session.gameplay
    quests = game.quests
    st = state(session)
    if ESCORT_QUEST not in quests.active or quests.complete(ESCORT_QUEST) or st['escort']:
        return False
    cowboy = next((r for r in game.npcs.spawns if r['entry'] == COWBOY and r['map'] == session.map_id), None)
    if cowboy is None:
        return False
    dest = (cowboy['x'], cowboy['y'], cowboy['z'])
    game.npcs.hide(guid, 600)
    mob_guid = game.add_creature(WEAVE_GIRL, npc['pos'], replace_farthest=True)
    mob = game.creatures[mob_guid]
    mob['npc'] = mob['passive'] = True
    st['escort'] = dict(guid=mob_guid, npc=guid, dest=dest, last=time.monotonic(), path=[npc['pos']],
                        goal=None, start_left=math.dist(npc['pos'], dest), phantom=False)
    say(session, 'Weave girl follows you. Take her to the Cowboy and keep her safe!')
    session.server.loop.call_later(ESCORT_TICK, escort_tick, session)
    log.info('%s escort started (%.0f m to go)', session.peer, st['escort']['start_left'])
    return True


def escort_step(game, esc, mob, hero, now):
    """Move her along her path toward the hero; a new path when the hero moved on. Her position."""
    from . import navmesh
    dt, esc['last'] = now - esc['last'], now
    if math.dist(mob['pos'], hero) <= ESCORT_FOLLOW:
        esc['path'], esc['goal'] = [mob['pos']], None
        return mob['pos']
    if esc['goal'] is None or math.dist(esc['goal'], hero) > ESCORT_FOLLOW / 2:
        esc['goal'] = hero
        esc['path'] = game.combat._path(mob, hero)[:16]
        game.combat._send_path(esc['guid'], esc['path'], ESCORT_SPEED)
    pos, esc['path'] = navmesh.walk(esc['path'], ESCORT_SPEED * dt)
    return pos


def escort_tick(session):
    st = state(session)
    esc = st['escort']
    game = session.gameplay
    if esc is None or getattr(session, 'closed', False) or game is None:
        return
    mob = game.creatures.get(esc['guid'])
    if mob is None or mob['hp'] <= 0 or not session.world_ready:
        return escort_end(session, False, 'Weave girl is gone. Talk to her again to retry.')
    if math.dist(session.hero_pos, mob['pos']) > ESCORT_LEASH:
        return escort_end(session, False, 'You left Weave girl behind. Talk to her again to retry.')
    pos = mob['pos'] = mob['home'] = escort_step(game, esc, mob, session.hero_pos, time.monotonic())
    left = math.dist(pos, esc['dest'])
    if not esc['phantom'] and left <= esc['start_left'] / 2:
        esc['phantom'] = True
        try:
            ph = game.add_creature(PHANTOM, (pos[0] + 4, pos[1], pos[2] + 4), replace_farthest=True)
            game.combat.aggro(ph)
            say(session, "A Dark Killer's Phantom blocks the way!")
        except ValueError:
            pass
    if left <= ESCORT_ARRIVE:
        quests = game.quests
        for i, goal in quests.goals_of(ESCORT_QUEST, qproto.GOAL_TRIGGER):
            quests.count(ESCORT_QUEST, i)
        return escort_end(session, True, 'Weave girl and the Cowboy meet again. Talk to the Cowboy.')
    session.server.loop.call_later(ESCORT_TICK, escort_tick, session)


def escort_end(session, ok, text):
    st = state(session)
    esc, st['escort'] = st['escort'], None
    game = session.gameplay
    if esc and game is not None:
        if game.creatures.pop(esc['guid'], None) is not None:
            session.send(0x009c, build_object_remove(esc['guid']))
        game.npcs.hidden.pop(esc['npc'], None)
    say(session, text)
    log.info('%s escort %s', session.peer, 'arrived' if ok else 'failed')


# -- Boss Rush -----------------------------------------------------------------------------------
class Rush:
    """Server-wide: which Gold Burning Horn is up; each hero near its spot gets it in its world."""

    def __init__(self, server):
        self.server = server
        self.spots = []
        data = getattr(server, 'gameplay_data', None) or {}
        rows = {r['entry']: r for r in data.get('spawns', ()) if r['entry'] in RUSH_BOSSES}
        for entry in RUSH_BOSSES:
            r = rows.get(entry)
            if r is not None:
                self.spots.append(dict(entry=entry, map=r['map'], pos=(r['x'], r['y'], r['z'])))
        self.wave = None            # index into spots while a rush runs
        self.up_at = None           # monotonic time the current wave's boss appears
        self.since = None           # monotonic time it appeared
        self.copies = {}            # id(session) -> (session, guid)
        self.next_hour = None
        self.timer = None

    @classmethod
    def of(cls, server):
        r = getattr(server, 'festival_rush', None)
        if r is None:
            r = server.festival_rush = cls(server)
        return r

    def ensure_ticking(self):
        loop = getattr(self.server, 'loop', None)
        if self.timer is None and loop is not None:
            self.timer = loop.call_later(RUSH_TICK, self.tick)

    def zone(self, spot):
        return {23: 'Eternal Frostlund', 6: 'the Under Realm'}.get(spot['map'], f"map {spot['map']}")

    def announce(self, text):
        for s in list(self.server.sessions):
            if s.world_ready and s.selected_guid is not None and not getattr(s, 'closed', False):
                say(s, text)

    def start(self):
        if not self.spots:
            return False
        self.clear_copies()
        self.wave, self.up_at, self.since = 0, time.monotonic(), None
        self.announce(f'Boss Rush! A Gold Burning Horn appears in {self.zone(self.spots[0])}.')
        log.info('boss rush started')
        self.ensure_ticking()
        return True

    def stop(self):
        self.clear_copies()
        self.wave = self.up_at = self.since = None

    def clear_copies(self):
        for s, guid in list(self.copies.values()):
            g = getattr(s, 'gameplay', None)
            if g is not None and g.creatures.pop(guid, None) is not None and not getattr(s, 'closed', False):
                s.send(0x009c, build_object_remove(guid))
        self.copies = {}

    def tick(self):
        self.timer = None
        try:
            self._tick()
        except Exception:
            log.exception('boss rush tick')
        self.ensure_ticking()

    def _tick(self):
        now = time.monotonic()
        if BOSS_RUSH not in running(self.server):
            if self.wave is not None:
                self.stop()
            self.next_hour = None
            return
        if self.wave is None:
            hour = int(time.time() // 3600)
            if self.next_hour is None:
                self.next_hour = hour + 1
            if hour >= self.next_hour:
                self.next_hour = hour + 1
                self.start()
            return
        if self.up_at is not None and now < self.up_at:
            return
        if self.since is None:
            self.since = now
        elif now - self.since > RUSH_WAVE_LIMIT:
            self.advance(None)
            return
        spot = self.spots[self.wave]
        for s in list(self.server.sessions):
            if id(s) in self.copies or not s.world_ready or getattr(s, 'closed', False):
                continue
            g = s.gameplay
            if g is None or s.map_id != spot['map'] or math.dist(s.hero_pos, spot['pos']) > RUSH_RANGE:
                continue
            guid = g.add_creature(spot['entry'], spot['pos'], replace_farthest=True)
            g.creatures[guid]['rush'] = self.wave
            self.copies[id(s)] = (s, guid)

    def killed(self, session, mob):
        if self.wave is None or mob.get('rush') != self.wave:
            return
        self.copies.pop(id(session), None)
        self.advance(session)

    def advance(self, killer):
        self.clear_copies()
        done = self.spots[self.wave]
        who = f' by {killer.selected_row["name"]}' if killer is not None and killer.selected_row else ''
        self.wave += 1
        if self.wave >= len(self.spots):
            self.announce(f'Boss Rush is over: the last Gold Burning Horn fell{who}. The next rush starts on the hour.')
            self.stop()
            return
        self.up_at, self.since = time.monotonic() + (RUSH_GAP if killer is not None else 0), None
        nxt = self.spots[self.wave]
        head = f'The Gold Burning Horn in {self.zone(done)} fell{who}.' if killer is not None else \
            f'The Gold Burning Horn in {self.zone(done)} left.'
        self.announce(f'{head} The next one appears in {self.zone(nxt)}'
                      + (' in a minute.' if killer is not None else ' now.'))


def held_entries():
    """Creatures the games place themselves (kept out of the festival spawn lists)."""
    return frozenset(RUSH_BOSSES)


# -- drops and boxes -----------------------------------------------------------------------------
def event_drops(session, mob, rng=random):
    """[(entry, 1)] extra items a kill drops for the events running now."""
    data = load_data(session.server)
    on = running(session.server)
    entry, level = mob.get('entry'), mob.get('level', 1)
    out = []
    for feature in data['drops'].values():
        low, high = feature['levels']
        if entry not in feature['_set']:
            continue
        if (low or high) and not low <= level <= high:
            continue
        for item in feature['items']:
            rule = DROPS.get(item)
            if rule and any(f in on for f in rule[0]) and rng.random() < rule[1] and item not in [e for e, _ in out]:
                out.append((item, 1))
    for item, (festivals, chance, min_level) in ANY_KILL_DROPS.items():
        if level >= min_level and any(f in on for f in festivals) and rng.random() < chance:
            out.append((item, 1))
    return out


def add_drops(session, corpse, mob):
    if not corpse:
        return
    from .protocol import loot as lproto
    loot = corpse.get('loot') or {}
    extra = event_drops(session, mob)
    for entry, count in extra:
        if len(loot.get('items', ())) >= lproto.MAX_ITEMS:
            break
        loot['items'].append(entry)
        loot['counts'].append(count)
        loot.setdefault('prefixes', []).append(0)
    if extra:
        log.info('%s event drops %s', session.peer, extra)


def open_box(session, row):
    from . import economy, server_tables
    entry = row['entry_id']
    tables = server_tables.load_server_tables(session.server)
    features = [tables['loot_features'].get(str(f)) for f in tables.get('loot', {}).get('item', {}).get(str(entry), ())]
    features = [f for f in features if f]
    if not is_box(session, entry) or not features:
        return False
    catalog = getattr(session.server, 'item_catalog', {}) or {}
    items = []
    for feature in features:
        items += [(e, c) for e, c in server_tables.roll_feature(feature, random) if not catalog or e in catalog]
    if not economy.take_from_bag(session.db, session.selected_guid, entry, 1, session):
        return False
    got = give(session, items, item_name(session, entry))
    say(session, f"You open {item_name(session, entry)}: {', '.join(got) or 'nothing inside'}.")
    log.info('%s opened box %d: %s', session.peer, entry, items)
    return True


# -- wiring --------------------------------------------------------------------------------------
def on_script(session, npc, guid, script):
    """A chat link's script. True when handled here (the original gossip path is skipped)."""
    data = load_data(session.server)
    if script == ANSWER_BEGIN:
        return quiz_begin(session, npc, guid, WISDOM)
    if script == ('mid', 'begin'):
        return quiz_begin(session, npc, guid, fest.MID_AUTUMN)
    if script == ANSWER_CLOSE:
        return quiz_end(session, guid)
    if script in RIGHT:
        return quiz_end(session, guid, right=RIGHT[script])
    if script == MID_AUTUMN_WIN:
        return quiz_end(session, guid, win=True)
    if script == EXCHANGE_RUN_QUICKLY:
        exchange(session, [(HORSEWHIP, 1), (HALTER, 1), (SADDLE, 1)], [(RUN_QUICKLY_ITEM, 1)], 'Run Quickly')
        session.send(0x0517, npc_proto.build_gossip(guid, 0))
        npc['blocked'] = True
        return True
    if script == ESCORT_SCRIPT:
        if escort_start(session, npc, guid):
            session.send(0x0517, npc_proto.build_gossip(guid, 0))
            return True
        return False
    trade = data['exchanges'].get(str(script))
    if trade:
        exchange(session, [tuple(p) for p in trade['costs']], [tuple(p) for p in trade['gives']], trade['name'])
        session.send(0x0517, npc_proto.build_gossip(guid, 0))
        return True
    return False


def wire(session):
    """Wrap this hero's NPC talk, quest accept/turn-in and corpses (called once per session)."""
    game = session.gameplay
    if game is None or getattr(game, '_festival_games', False):
        return
    game._festival_games = True
    load_data(session.server)
    npcs, quests, corpses = game.npcs, game.quests, game.corpses
    choose, hello = npcs.choose, npcs.hello

    def on_choose(guid, link, kind, menu):
        npc = npcs.near(guid)
        if npc is not None:
            if kind == npc_proto.GOSSIP_KIND_MENU and npc.pop('blocked', False):
                session.send(0x0517, npc_proto.build_gossip(guid, 0))
                return
            if kind == npc_proto.GOSSIP_KIND_SCRIPT:
                chat = npcs.chats.get(npc.get('chat'))
                script = chat[1][link - 1] if chat and 1 <= link <= len(chat[1]) else 0
                if npc['entry'] == SMART_AMY and npc.get('chat') == AMY_ROOT and link == 1:
                    script = ('mid', 'begin')       # her menu reuses a test script slot [I]
                if script and on_script(session, npc, guid, script):
                    return
        choose(guid, link, kind, menu)

    def on_hello(guid):
        hello(guid)
        npc = npcs.near(guid)
        if npc is not None:
            race_visit(session, npc['entry'])
    npcs.choose, npcs.hello = on_choose, on_hello

    add, finish = quests._add, quests.finish

    def on_add(qid, guid):
        if race_limit(session, qid):
            quests.timers[qid] = (race_limit(session, qid), time.monotonic())
        add(qid, guid)
        if qid in quests.active:
            race_started(session, qid)
        else:
            quests.timers.pop(qid, None)

    def on_finish(guid, qid, choice):
        finish(guid, qid, choice)
        if qid not in quests.active:
            race_finished(session, qid)
    quests._add, quests.finish = on_add, on_finish

    on_kill = corpses.on_kill

    def killed(guid, mob, lifetime=None):
        corpse = on_kill(guid, mob, lifetime)
        if mob.get('rush') is not None:
            Rush.of(session.server).killed(session, mob)
        add_drops(session, corpse, mob)
        return corpse
    corpses.on_kill = killed


def entered(session):
    """World entry: a race running across a relog is lost; quiz sigils come back."""
    game = session.gameplay
    if game is None or session.selected_guid is None:
        return
    wire(session)
    quests = game.quests
    quests.load()
    st = state(session)
    for qid in [int(q) for q in load_data(session.server)['timed']]:
        if qid in quests.active and not st['race']:
            fail_race(session, qid, 'Your race ran out while you were away.')
    for g in QUIZ_SIGIL:
        left = cooldown_left(session, g)
        if left > 0:
            show_sigil(session, g, left)
    Rush.of(session.server).ensure_ticking()


def use_item(session, row):
    """0x031B hook: festival boxes. True when handled."""
    return row is not None and is_box(session, row['entry_id']) and open_box(session, row)


def cmd(session, args, t):
    """.festival start|stop <name> / games / rush / reset"""
    server = session.server
    sub = args[0].lower()
    if sub == 'games':
        on = running(server)
        rush = Rush.of(server)
        lines = [f"{fid} {name}: {'on' if fid in on else 'off'}" for fid, name in GAMES.items()]
        if rush.wave is not None:
            lines.append(f'Boss Rush wave {rush.wave + 1}/{len(rush.spots)}')
        return session.gm.reply('Festival games: ' + '; '.join(lines) + '.', t)
    if sub == 'reset':
        clear_cooldowns(session)
        return session.gm.reply('Quiz cooldowns cleared.', t)
    if sub == 'rush':
        fest.overrides(server)[BOSS_RUSH] = True
        ok = Rush.of(server).start()
        return session.gm.reply('Boss Rush started.' if ok else 'No Boss Rush spots in the data.', t)
    if sub in ('start', 'stop'):
        if len(args) < 2:
            raise ValueError('usage: .festival start|stop <name or id>')
        fid = festival_id(' '.join(args[1:]))
        fest.overrides(server)[fid] = sub == 'start'
        fest.refresh_all(server)
        if fid == BOSS_RUSH:
            Rush.of(server).start() if sub == 'start' else Rush.of(server).stop()
        return session.gm.reply(f"{fest.NAMES.get(fid, GAMES.get(fid, fid))} {'started' if sub == 'start' else 'stopped'}.", t)
    raise ValueError('usage: .festival [on|off <id>] [start|stop <name>] [games] [rush] [reset]')
