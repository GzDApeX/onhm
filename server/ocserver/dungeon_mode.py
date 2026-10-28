"""Dungeon difficulty (normal / legend), dungeon-finder rewards, today's finished dungeons and the
teleporter permission request.

Wire [C] (decompiles in re/data/dec):
  C2S 0x0690 SendDungeonMode @0x10005b8c4: u8 legend (Hero::SetLegendDungeon, DlgTeamSetting).
  S2C 0x0691 HandleSetDungeonModeResp @0x1000618a0: u8 mode, u32 error. 0 = ok,
      DlgTeamSetting::SetDungeonMode(mode); else the switch flips back and GetErrorMessage(error).
  S2C 0x0692 HandleDungeonMode @0x100061964: u8 mode (the group's difficulty, no reply).
  C2S 0x0A0F SendRandDungeonGetRewardInfo @0x10003b578: u32 DungeonSpecificMap (index into the
      18-entry table, dungeon_queue.TABLE).
  S2C 0x0A10 CRandDungeon::LoadSpecDunRewardInfoFromPacket @0x100391570: i32 that index, u32
      reward A (entry +0x18), u32 reward B (+0x1c). FUN_100392e20 shows A as "%d <string 0x6fd>"
      and B as gold/silver/copper (B / 10000, B % 10000 / 100, B % 100).
  C2S 0x0AC6 SendGetPlayerTodayCompleteDun @0x10004536c: u64 hero guid (after S2C 0x0AC5).
  S2C 0x0AC7 CDailyDungeon::LoadCompleteDunFromPacket @0x1002f0f68: until the end
      { u32 dungeon id, u32 (skipped) }, each marks that dungeon done today.
  C2S 0x0510 SendTeleportRequest @0x10005b60c: u64 NPC guid (DlgNPCChat::SetChat).
  S2C 0x0511 HandleTeleportPermission @0x100060608: u8 allowed, u64 NPC guid; allowed and the
      same NPC -> DlgNPCChat::DealTeleport opens DlgAreaMap::ShowMapTeleport.
  C2S 0x050D SendActiveTrigger @0x100062570 has no caller in the client: accepted and ignored
      (the server watches positions for triggers, travel.py).

Policy [I]:
  - The mode belongs to the group (or the hero when alone), as the instance does. Any member may
    switch it; the other members get 0x0692. The mode is fixed when an instance is created: an
    empty instance of the other mode is reset on the next entry, one with players in keeps its
    mode.
  - Legend applies to the dungeons with a legend entry in the queue table, at that entry's level
    (60, or 70 for the Mechanical ones). Below it the hero gets the normal dungeon and a notice.
    Legend creatures take the stats of their legend twin [C data]: creature_proto has a second
    template with the same name at the legend level for 114 of the 132 hostile templates spawned
    in the legend dungeons (map 22's other 10 are level 60 already) (Knahswahs' level-20 Bone Golem 800 HP / 13-16 is 6856 HP / 525-630 at 60, the
    Executioner 2500 HP / 45-56 is 100,000 / 2600-2700; the 70 dungeons' trash and bosses have
    70-73 twins). The twin gives level, HP, swing damage and attack time; the creature keeps its
    own entry, so the client draws it as before. Creatures without one (triggers, summons) are
    raised to the legend level (60 or 70, legend_levels; damage along combat.damage_curve, XP by
    level) with HP scaled by the median creature HP of that level over that of their own [I].
    Their loot (loot.py) still rolls their own rows at their own level, plus
    the APK's legend rows ("Level 60/70(legend)", bosses "Boss all Legend" and the killer's
    class "BOSS ... Legend").
  - A dungeon is finished when every boss (creature_proto col 3 in BOSS_RANKS) spawned on its map
    is dead in the instance, or, for the dungeons with a script (dungeon_scripts.py), when its
    final boss dies (the spawn table also holds friendly boss-rank story NPCs and both of the
    Ziggurat's random-door bosses). Then every hero inside records it for today (UTC, in memory), legend
    runs count on the Dungeon leaderboard, and heroes who came from the queue get its reward.
  - Queue rewards: the client's dungeon_reward table (dungeon_rewards.json: XP, copper and a
    reward box per dungeon and mode), the numbers the finder panel shows [C data].
"""
import json
import logging
import statistics
import struct
import time
from pathlib import Path

from .protocol import character as ch

log = logging.getLogger(__name__)

C_MODE, MODE_RESP, MODE = 0x0690, 0x0691, 0x0692
C_REWARD_INFO, REWARD_INFO = 0x0A0F, 0x0A10
C_TODAY, TODAY = 0x0AC6, 0x0AC7
C_TELEPORT, TELEPORT = 0x0510, 0x0511
C_ACTIVE_TRIGGER = 0x050D
DAY = 24 * 3600


def build_mode_resp(mode, error=0):
    return struct.pack('<BI', int(bool(mode)), error)


def build_mode(mode):
    return struct.pack('<B', int(bool(mode)))


def build_reward_info(index, xp, copper):
    return struct.pack('<iII', index, xp, copper)


def build_today(map_ids):
    return b''.join(struct.pack('<II', m, 0) for m in sorted(map_ids))


def build_teleport(allowed, npc):
    return struct.pack('<BQ', int(bool(allowed)), npc)


def legend_levels():
    """map id -> its legend content level: the queue table's legend entries (60 or 70,
    dungeon_queue.legend_level), and HIGH_LEGEND for the other dungeons with a legend row in
    dungeon_reward (Sky-Summit, the Flame dungeons: walk-in only)."""
    from .dungeon_queue import HIGH_LEGEND, TABLE, is_legend, legend_level
    levels = {}
    if REWARDS.exists():
        levels = {r['map']: HIGH_LEGEND for r in json.loads(REWARDS.read_text()) if r['legend']}
    levels.update({TABLE[i][0]: legend_level(i) for i in range(len(TABLE)) if is_legend(i)})
    return levels


def today(now=None):
    return int((now if now is not None else time.time()) // DAY)


class DungeonModes:
    """Server-wide: the chosen mode per group/hero, boss lists, today's finished dungeons."""

    def __init__(self, server):
        self.server = server
        self.modes = {}          # Instances.key(...) -> bool
        self.done = {}           # (character guid, day) -> set of map ids
        self._bosses = {}        # map id -> set of boss entries
        self._hp = None          # level -> median HP of normal creatures
        self._by_name = None     # creature name -> hostile/passive templates (legend twins)

    @staticmethod
    def of(server):
        modes = getattr(server, 'dungeon_modes', None)
        if modes is None:
            modes = server.dungeon_modes = DungeonModes(server)
        return modes

    def data(self):
        return getattr(self.server, 'gameplay_data', None) or {}

    def bosses(self, map_id):
        if map_id not in self._bosses:
            from .creature_spell_data import BOSS_RANKS
            data = self.data()
            templates = {c['id']: c for c in data.get('creatures', ())}
            self._bosses[map_id] = {
                s['entry'] for s in data.get('spawns', ())
                if s.get('map') == map_id and s['entry'] in templates
                and int((templates[s['entry']].get('raw') or {}).get('3', 0) or 0) in BOSS_RANKS}
        return self._bosses[map_id]

    def median_hp(self, level):
        if self._hp is None:
            by_level = {}
            for c in self.data().get('creatures', ()):
                raw = c.get('raw') or {}
                if int(raw.get('3', 0) or 0) == 0 and int(raw.get('7', 0) or 0) > 0:
                    by_level.setdefault(int(raw.get('4', 1) or 1), []).append(int(raw['7']))
            self._hp = {lvl: statistics.median(v) for lvl, v in by_level.items()}
        if not self._hp:
            return 0
        near = min(self._hp, key=lambda lvl: abs(lvl - level))
        return self._hp[near]

    def twin(self, template, legend_level):
        """The legend twin of `template` for a dungeon of `legend_level`: a hostile/passive
        template with the same name, a higher level within 3 of the legend level, the same rank
        preferred (Kha-Anata also has 10-HP rank-0 phase markers), then the nearest level."""
        if self._by_name is None:
            self._by_name = {}
            for c in self.data().get('creatures', ()):
                raw = c.get('raw') or {}
                if c.get('name') and int(raw.get('6', 0) or 0) in (0, 2):
                    self._by_name.setdefault(c['name'], []).append(c)
        raw = (template or {}).get('raw') or {}
        level, rank = int(raw.get('4', 1) or 1), int(raw.get('3', 0) or 0)
        found = [c for c in self._by_name.get((template or {}).get('name'), ())
                 if c.get('id') != template.get('id') and level < int(c['raw'].get('4', 1) or 1)
                 and abs(int(c['raw'].get('4', 1) or 1) - legend_level) <= 3]
        if not found:
            return None
        return min(found, key=lambda c: (int(c['raw'].get('3', 0) or 0) != rank,
                                         abs(int(c['raw'].get('4', 1) or 1) - legend_level), c.get('id', 0)))

    def scale(self, level, hp, legend_level):
        """A legend creature's (level, hp)."""
        if level >= legend_level:
            return level, hp
        old, new = self.median_hp(level), self.median_hp(legend_level)
        factor = new / old if old and new > old else 1.0
        return legend_level, round(hp * factor)

    def finished(self, guid, now=None):
        return self.done.get((guid, today(now)), set())


def key(session):
    from .instances import Instances
    return Instances.key(session)


def chosen(session):
    """The mode: the group's while grouped, else the character's own (stored, so it survives a
    relog or a server restart)."""
    k = mode_key(session)
    modes = DungeonModes.of(session.server).modes
    if k not in modes and k[0] == 'hero':
        modes[k] = bool(stored(session)[0])
    return modes.get(k, False)


def wanted(session, dungeon):
    """True when this entry should make a legend instance (mode on, dungeon and level allow)."""
    if not chosen(session):
        return False
    need = legend_levels().get(dungeon.map_id)
    if not need:
        session.party.system(f"{dungeon.name} has no legend mode: entering the normal dungeon.")
        return False
    level = session.hero_fields.get(ch.F_LEVEL, 1)
    if level < need:
        session.party.system(f"Legend {dungeon.name} needs level {need}: entering the normal dungeon.")
        return False
    return True


MAX_EXHAUSTION = 100            # [I] a day's legend runs: 4 at LEGEND_EXHAUSTION each
LEGEND_EXHAUSTION = 25


SCHEMA = """
CREATE TABLE IF NOT EXISTS character_dungeon (
    character_guid INTEGER PRIMARY KEY REFERENCES characters(guid),
    legend INTEGER NOT NULL DEFAULT 0,
    day INTEGER NOT NULL DEFAULT 0,
    exhaustion INTEGER NOT NULL DEFAULT 0
);
"""


def stored(session):
    """(legend, day, exhaustion) kept for the character across logins and server restarts."""
    db = session.db
    if not getattr(db, '_dungeon_ready', False):
        with db._lock:
            db.conn.executescript(SCHEMA)
            db.conn.commit()
        db._dungeon_ready = True
    with db._lock:
        row = db.conn.execute("SELECT legend, day, exhaustion FROM character_dungeon WHERE character_guid = ?",
                              (session.selected_guid,)).fetchone()
    return tuple(row) if row else (0, 0, 0)


def store(session, **values):
    legend, day, exhaustion = stored(session)
    legend = int(values.get('legend', legend))
    day = values.get('day', day)
    exhaustion = values.get('exhaustion', exhaustion)
    with session.db._lock:
        session.db.conn.execute("INSERT OR REPLACE INTO character_dungeon VALUES (?, ?, ?, ?)",
                                (session.selected_guid, legend, day, exhaustion))
        session.db.conn.commit()


def exhaustion_used(session):
    legend, day, used = stored(session)
    return used if day == today() else 0


def exhaustion_fields(session):
    """Hero fields 72/73 (character.F_EXHAUSTION / F_MAX_EXHAUSTION): exhaustion used today
    (UTC, stored per character) out of MAX_EXHAUSTION. Without a max the client never lets a
    legend queue start."""
    return {ch.F_EXHAUSTION: min(exhaustion_used(session), MAX_EXHAUSTION), ch.F_MAX_EXHAUSTION: MAX_EXHAUSTION}


def tire(session, amount=LEGEND_EXHAUSTION):
    store(session, day=today(), exhaustion=min(MAX_EXHAUSTION, exhaustion_used(session) + amount))
    session.gm.set_fields(exhaustion_fields(session))


def mode_key(session):
    """The mode is kept per group while grouped, else per character (it survives a relog)."""
    k = key(session)
    return k if k[0] == 'group' else ('hero', session.selected_guid)


def entered(session):
    """World entry: tell the client the dungeon mode (0x0692, DlgTeamSetting), and after a
    queued run (dungeon_queue.on_confirm sets queue_run) a quiet queue-quit reply: the client
    stays in its "in a dungeon group" state 3 until 0x0A0E (or a disconnect) resets it to 0, and
    the dungeon finder is greyed out until then [C: CRandDungeon::SetState callers,
    CRandDungeonDlg::ChangeMap]."""
    loop = getattr(session.server, 'loop', None)
    if loop is not None:
        loop.call_later(ENTRY_DELAY, after_entry, session)


ENTRY_DELAY = 1.0           # after the entry burst (0x0056 FirstPushToWorld ends it)


def after_entry(session):
    if not session.world_ready or session.selected_guid is None:
        return
    session.send(MODE, build_mode(chosen(session)))
    if getattr(session, 'queue_run', False) and getattr(session, 'instance', None) is None:
        from .dungeon_queue import QUIT_RESP, build_quit_resp
        session.queue_run = False
        session.send(QUIT_RESP, build_quit_resp(2))


def set_mode(session, legend):
    from .groups import Groups
    DungeonModes.of(session.server).modes[mode_key(session)] = bool(legend)
    store(session, legend=bool(legend))
    group = Groups.of(session.server).group_of(ch.wire_guid(session.selected_guid))
    if group is not None:
        me = ch.wire_guid(session.selected_guid)
        for guid, member in group.members.items():
            if guid != me:
                member.send(MODE, build_mode(legend))
    log.info('%s dungeon mode -> %s', session.peer, 'legend' if legend else 'normal')


def legend_tier(session):
    """The legend level (60/70) of the instance the hero is in, or 0 outside legend."""
    inst = getattr(session, 'instance', None)
    if inst is None or not getattr(inst, 'legend', False):
        return 0
    return legend_levels().get(inst.dungeon.map_id, 0)


def legend_twin(session, template):
    """add_creature hook: the legend twin template (DungeonModes.twin) in a legend instance."""
    inst = getattr(session, 'instance', None)
    if inst is None or not getattr(inst, 'legend', False):
        return None
    need = legend_levels().get(inst.dungeon.map_id)
    return DungeonModes.of(session.server).twin(template, need) if need else None


def creature_stats(session, level, hp):
    """add_creature hook: legend instances raise their creatures."""
    inst = getattr(session, 'instance', None)
    if inst is None or not getattr(inst, 'legend', False):
        return level, hp
    need = legend_levels().get(inst.dungeon.map_id)
    if not need:
        return level, hp
    return DungeonModes.of(session.server).scale(level, hp, need)


REWARDS = Path(__file__).resolve().parents[1] / 'data' / 'catalog' / 'dungeon_rewards.json'


def reward_rows(server):
    """(map id, legend) -> dungeon_reward row (game_data.build_dungeon_rewards)."""
    rows = getattr(server, 'dungeon_rewards', None)
    if rows is None:
        raw = json.loads(REWARDS.read_text()) if REWARDS.exists() else []
        rows = server.dungeon_rewards = {(r['map'], bool(r['legend'])): r for r in raw}
    return rows


def reward(session, spec):
    """The queue entry's dungeon_reward row (xp, copper, item), or None."""
    from .dungeon_queue import TABLE, is_legend
    if not 0 <= spec < len(TABLE):
        return None
    return reward_rows(session.server).get((TABLE[spec][0], is_legend(spec)))


def rewards(session, spec):
    """(xp, copper) for a queue entry: what the client's finder panel shows (dungeon_reward)."""
    row = reward(session, spec)
    return (row['xp'], row['copper']) if row else (0, 0)


def on_kill(session, mob):
    """gameplay kill hook: the last boss of an instance finishes the dungeon."""
    inst = getattr(session, 'instance', None)
    if inst is None:
        return
    from .dungeon_scripts import final_bosses
    final = final_bosses(inst.dungeon.map_id)          # scripted dungeons: their last boss
    if final is not None:
        if mob.get('entry') in final:
            finish_instance(inst)
        return
    bosses = DungeonModes.of(session.server).bosses(inst.dungeon.map_id)
    if mob.get('entry') not in bosses:
        return
    killed = getattr(inst, 'bosses_killed', None)
    if killed is None:
        killed = inst.bosses_killed = set()
    killed.add(mob['entry'])
    if killed < bosses:
        return
    finish_instance(inst)


def finish_instance(inst):
    """Every hero inside gets the clear (a scripted dungeon: its final boss died)."""
    if getattr(inst, 'finished', False):
        return
    inst.finished = True
    legend = getattr(inst, 'legend', False)
    log.info('instance %d of %s finished%s', inst.id, inst.dungeon.name, ' (legend)' if legend else '')
    for s in list(inst.players):
        finish(s, inst.dungeon, legend)


def finish(session, dungeon, legend):
    modes = DungeonModes.of(session.server)
    guid = session.selected_guid
    modes.done.setdefault((guid, today()), set()).add(dungeon.map_id)
    session.party.system(f"{dungeon.name} cleared{' (legend)' if legend else ''}!")
    if legend:
        tire(session)                                   # one of today's legend runs used
        from .quests import EVENT_LEGEND_FINAL, LATEST_LEGEND
        if dungeon.map_id in LATEST_LEGEND and session.gameplay is not None:
            session.gameplay.quests.on_event(EVENT_LEGEND_FINAL)    # quest 400002
        from . import leaderboard
        try:
            leaderboard.add(session.db, leaderboard.DUNGEON, guid, 1)
        except Exception:
            log.exception('leaderboard')
    queued = getattr(session, 'queued_spec', None)
    session.queued_spec = None
    if queued is None or session.gameplay is None:
        return
    from .dungeon_queue import TABLE
    if TABLE[queued][0] != dungeon.map_id:
        return
    row = reward(session, queued) or dict(xp=0, copper=0, item=0)
    xp, copper = row['xp'], row['copper']
    session.gameplay.grant_xp(xp, f'dungeon finder: {dungeon.name}')
    session.gameplay.npcs.set_money(session.gameplay.npcs.money() + copper)
    catalog = getattr(session.server, 'item_catalog', {})
    box = ''
    if row.get('item') in catalog:
        from .item_service import spawn_item
        status, _ = spawn_item(session.server, session.db, catalog, session.selected_row['name'], row['item'], 1)
        box = f" and {catalog[row['item']].get('name', 'a reward box')}" if status == 200 else ''
    session.party.system(f"Dungeon finder reward: {xp} XP, {copper // 10000}g "
                         f"{copper % 10000 // 100}s {copper % 100}c{box}.")


def handlers(session) -> dict:
    def in_world(fn):
        def run(payload):
            if session.world_ready and session.selected_guid is not None:
                fn(payload)
        return run

    def mode(payload):
        legend = bool(payload[:1] and payload[0])
        set_mode(session, legend)
        session.send(MODE_RESP, build_mode_resp(legend))

    def reward_info(payload):
        if len(payload) < 4:
            return
        spec = struct.unpack_from('<i', payload)[0]
        xp, copper = rewards(session, spec)
        session.send(REWARD_INFO, build_reward_info(spec, xp, copper))

    def today_done(payload):
        session.send(TODAY, build_today(DungeonModes.of(session.server).finished(session.selected_guid)))

    def teleport(payload):
        npc = struct.unpack_from('<Q', payload)[0] if len(payload) >= 8 else 0
        allowed = session.travel.teleporter_near()
        session.send(TELEPORT, build_teleport(allowed, npc))

    def active_trigger(payload):
        log.debug('%s active trigger %s (ignored)', session.peer, payload.hex())

    return {C_MODE: in_world(mode), C_REWARD_INFO: in_world(reward_info), C_TODAY: in_world(today_done),
            C_TELEPORT: in_world(teleport), C_ACTIVE_TRIGGER: active_trigger}
