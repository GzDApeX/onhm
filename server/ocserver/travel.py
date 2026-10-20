"""Travel: area triggers (portals and dungeon entrances), teleporter NPCs and summoning stones.

Data: travel.json beside gameplay.json (game_data.build_travel, column meanings there), else the
copy in server/data/catalog. Spots are teleport_spot rows; triggers are the type-102 static
objects that move the hero (radius from staticobject_spawns col 15); stones are the type-105
summoning stones.

Area triggers [C data positions, I behaviour]: the client neither shows nor reports them
(SendActiveTrigger @0x100062570 has no callers; their displays are empty models), so the server
watches the hero's position: stepping inside a trigger's radius (on the ground plane, and within
Y_SLACK or the radius vertically) moves the hero to the trigger's spot. A trigger only fires on
the way in: a hero who arrives, logs in or teleports inside one has to step out first. A spot on
a dungeon map enters that dungeon's instance (instances.py, level-gated by map_info col 4); one
on the dungeon's own map moves the hero inside the instance; one elsewhere leaves it. Dungeons
with no entrance trigger (Eidolon's Horizon, Pirate Island) get one of ENTRANCE_RADIUS on their
outside point [I].

Teleporters [C]: tapping a creature with flag 0x2000000 (creature+0x630) opens the area map in
teleport mode (Hero::StartInteractive @0x1001126f8 -> DlgAreaMap::ShowMapTeleport() @0x1001be548).
DlgAreaMap::Init @0x1001b5db4 gives each zone the bus stop inside it (teleport_spot col 7 == 0);
tapping a zone sends C2S 0x022F SentBusTeleport (u32 stop of the hero's zone, u32 stop of the
tapped zone; DlgAreaMap::onClicked @0x1001bb464). The server answers S2C 0x0230 BusTeleportCost
(u32 from, u32 to, u32 copper; HandleBusTeleportCost @0x1000627ec ->
DlgAreaMap::ShowTeleportCostMsg @0x1001bbf54: "Are you sure you want to go to %s?\\n It will cost
you %s.", string 0x550, with the zone of `to`). Yes sends C2S 0x0231 SentBusTeleportConfirmed
(u32 from, u32 to; MsgCallbackTeleportQuestion @0x1001bc3e8), and the server charges and moves
the hero. The price is the cheapest t_bus_route path [I: legs summed]; with a t_bus_route col 4
item (7559 One-Month Teleport Pass) in the bag it is free [I]. The server checks that a
teleporter NPC stands within reach [I].

Gossip teleports [C]: a menu link "link_menu=-1,...,script=N" sends 0x0518 with kind 2 and link N
(DlgNPCChat::HyperlinkCallback @0x100281720). The scripts are the server's; GOSSIP_SCRIPTS says
where the teleporters' ones go [I: by the link text]. (The old "teleport=N,topzone=..." tags,
0x0510/0x0511, are only on SandBox map 9 NPCs and are not served.)

Summoning stones [C]: tapping a type-105 static object opens DlgSummon (StartInteractive,
`== 0x69`) listing the team; "summon" casts the stone's spell (proto col 12) at a member, or at
0 for everyone (DlgSummon::DoSummon @0x1002f03f8 -> C2S 0x0247). Each member gets S2C 0x068B
SummonRequest (str16 caster name, u32 map, f32 x, y, z; HandleSummonRequest @0x1000610d4 ->
"%s summons you to %s." 0x5e3) and answers C2S 0x068C (u8 accept; SendSummonRequestAccept
@0x10005b7d8). The caster's dialog is told through S2C 0x068D SummonFailed (u64 caster,
str16 caster name, u64 target, str16 target name, u32 code; HandleSummonFailed @0x100061450):
0 answered, 0xa003 refused ("Summon Refused"), 0xa017 too low a level (0x5ea / 0x5eb).
The level is the spell's effect col 11. An accepted summon puts the member beside the stone [I].
"""
import heapq
import json
import logging
import math
import time
from pathlib import Path

from .protocol import character as ch, spell as wire, staticobject as so
from .protocol.packet import PacketReader, PacketWriter

log = logging.getLogger("ocserver.travel")

C_BUS_REQUEST, S_BUS_COST, C_BUS_CONFIRM = 0x022F, 0x0230, 0x0231
S_SUMMON_REQUEST, C_SUMMON_ACCEPT, S_SUMMON_RESULT = 0x068B, 0x068C, 0x068D
SUMMON_OK, SUMMON_REFUSED, SUMMON_LEVEL = 0, 0xA003, 0xA017
STONE_TYPE = 105                 # [C] static object type 0x69: DlgSummon
FLAG_TELEPORTER = 0x2000000      # [C] creature+0x630 bit 25 -> ShowMapTeleport
ARRIVAL_CLEAR = 20.0             # [I] face away from a trigger this close to the arrival point
TELEPORTER_REACH = 15.0          # [I] the NPC must be this close when a teleport is asked/paid
STONE_REACH = 10.0               # [I] the caster must stand this close to the stone
SUMMON_SECONDS = 120.0           # [I] how long a summon request stays valid
Y_SLACK = 10.0                   # [I] vertical tolerance of a trigger (terrain vs data height)
ENTRANCE_RADIUS = 4.0            # [I] the made-up entrances of dungeons without a trigger
STONE_GUID_BASE = 0x400000       # stone guids: static_guid(base + spawn id), clear of gathering's
DEFAULT_PATH = Path(__file__).resolve().parents[1] / 'data' / 'catalog' / 'travel.json'
EMPTY = dict(spots={}, routes=[], pass_items=[], triggers=[], stones=[], dungeon_levels={})

# Gossip "script=N" links of the teleporter NPCs that use gossip instead of the area map, to the
# teleport_spot each one names [I: by the link text].
GOSSIP_SCRIPTS = {
    1879: {1: 4, 2: 5, 3: 21},   # Orc Teleporter (West Land): Tear Coast / Swamp of Wyrms / Great Desert
}


def load(server):
    data = getattr(server, 'travel_data', None)
    if data is None:
        path = Path(server.cfg.gameplay_data_path).with_name('travel.json')
        if not path.exists():
            path = DEFAULT_PATH
        data = dict(EMPTY)
        if path.exists():
            data.update(json.loads(path.read_text()))
        else:
            log.info('%s missing: no area triggers, teleporters or stones', path)
        data = server.travel_data = TravelData(data)
    return data


class TravelData:
    def __init__(self, raw):
        from .instances import DUNGEONS
        self.spots = {int(k): v for k, v in raw['spots'].items()}
        self.passes = frozenset(raw['pass_items'])
        self.graph = {}
        for a, b, cost in raw['routes']:
            self.graph.setdefault(a, []).append((b, cost))
            self.graph.setdefault(b, []).append((a, cost))
        self.triggers = {}
        for t in raw['triggers']:
            self.triggers.setdefault(t['map'], []).append(t)
        # Dungeons whose only way in is not a trigger get one on their outside point [I].
        entered = {self.spots[t['spot']]['map'] for t in raw['triggers']
                   if t['spot'] in self.spots and self.spots[t['spot']]['map'] != t['map']}
        for d in DUNGEONS.values():
            if d.portal and d.map_id not in entered:
                self.triggers.setdefault(d.parent, []).append(
                    dict(id=-d.map_id, name=f'entrance of {d.name}', map=d.parent, pos=list(d.outside),
                         radius=ENTRANCE_RADIUS, spot=None, dungeon=d.map_id))
        self.stones = {}
        for s in raw['stones']:
            self.stones.setdefault(s['map'], []).append(s)
        self.summon_spells = frozenset(s['spell'] for s in raw['stones'])

    def route_cost(self, start, goal):
        """Cheapest price from bus stop `start` to `goal` (None: no route) [I]."""
        if start == goal:
            return 0
        best, queue = {start: 0}, [(0, start)]
        while queue:
            cost, node = heapq.heappop(queue)
            if node == goal:
                return cost
            if cost > best.get(node, math.inf):
                continue
            for nxt, leg in self.graph.get(node, ()):
                if cost + leg < best.get(nxt, math.inf):
                    best[nxt] = cost + leg
                    heapq.heappush(queue, (cost + leg, nxt))
        return None

    def find_spot(self, text):
        text = text.strip().lower()
        if text.lstrip('-').isdigit():
            return int(text) if int(text) in self.spots else None
        hits = sorted(i for i, s in self.spots.items() if text in s['name'].lower())
        return hits[0] if hits else None


def inside(trigger, pos):
    tx, ty, tz = trigger['pos']
    r = trigger['radius']
    return math.hypot(pos[0] - tx, pos[2] - tz) <= r and abs(pos[1] - ty) <= max(r, Y_SLACK)


class Travel:
    """Per-session travel state."""

    def __init__(self, session):
        self.s = session
        self.within = set()          # ids of the triggers the hero is standing in
        self.stones_shown = {}       # guid -> stone row
        self.summon = None           # pending request: dict(map, pos, caster, name, until)
        self.arrival_facing = None   # facing for the next hero create (away_from_trigger)

    @property
    def data(self):
        return load(self.s.server)

    def reset(self):
        self.stones_shown.clear()

    # -- area triggers ----------------------------------------------------------------
    def triggers_here(self):
        return [t for t in self.data.triggers.get(self.s.map_id, ()) if inside(t, self.s.hero_pos)]

    def arrived(self):
        """After entering a map or a teleport: triggers under the hero don't fire."""
        self.within = {t['id'] for t in self.triggers_here()}

    def moved(self):
        if not self.s.world_ready or self.s.selected_guid is None:
            return
        here = self.triggers_here()
        new = [t for t in here if t['id'] not in self.within]
        self.within = {t['id'] for t in here}
        if new and not self.dead():
            self.fire(new[0])

    def away_from_trigger(self, map_id, pos):
        """[I] A unit vector from the nearest trigger within ARRIVAL_CLEAR of `pos` towards `pos`.
        The hero is always created facing +z, and some arrival spots sit just outside the way
        back (Knahswahs Jail 14: 7.5 m from exit 2821, radius 6, straight ahead along +z), so
        the first step forward left the dungeon again (seen in the client, 2026-10-20)."""
        near = [(math.hypot(pos[0] - t['pos'][0], pos[2] - t['pos'][2]), t)
                for t in self.data.triggers.get(map_id, ())]
        near = [(d, t) for d, t in near if 0 < d <= ARRIVAL_CLEAR]
        if not near:
            return None
        d, t = min(near, key=lambda dt: dt[0])
        return ((pos[0] - t['pos'][0]) / d, 0.0, (pos[2] - t['pos'][2]) / d)

    def take_arrival_facing(self):
        facing, self.arrival_facing = self.arrival_facing, None
        return facing or (0.0, 0.0, 1.0)

    def dead(self):
        game = self.s.gameplay
        return bool(game and game.combat.hero_dead)

    def fire(self, trigger):
        log.info('%s walked into %s (%s)', self.s.peer, trigger['name'], trigger['id'])
        if trigger.get('dungeon'):
            from .instances import DUNGEONS
            d = DUNGEONS[trigger['dungeon']]
            return self.go(d.map_id, d.inside)
        spot = self.data.spots.get(trigger['spot'])
        if spot is not None:
            return self.go(spot['map'], tuple(spot['pos']))
        return False

    # -- moving ---------------------------------------------------------------------------
    def go(self, map_id, pos):
        """Move the hero: into a dungeon (its instance), inside one, out of one, or across the
        open world. False if refused (level gate)."""
        from .instances import DUNGEONS, Instances
        s = self.s
        registry = Instances.of(s.server)
        inst = getattr(s, 'instance', None)
        self.arrival_facing = self.away_from_trigger(map_id, pos)
        dungeon = DUNGEONS.get(map_id)
        if inst is not None and inst.dungeon.map_id == map_id:
            return self.local(pos)
        if dungeon is not None:
            level = s.hero_fields.get(ch.F_LEVEL, 1)
            if level < dungeon.min_level:
                s.party.system(f"You must be level {dungeon.min_level} to enter {dungeon.name}.")
                return False
            registry.enter(s, dungeon, pos)
            return True
        if inst is not None:
            registry.leave(s, map_id, pos)
            return True
        if map_id == s.map_id:
            return self.local(pos)
        registry.transfer(s, map_id, pos)
        return True

    def local(self, pos):
        game = self.s.gameplay
        if game is None:
            return False
        game.combat.teleport(pos)
        self.arrived()
        return True

    def go_spot(self, spot_id):
        spot = self.data.spots.get(spot_id)
        return spot is not None and self.go(spot['map'], tuple(spot['pos']))

    # -- teleporters (bus) -------------------------------------------------------------------
    def teleporter_near(self):
        game = self.s.gameplay
        if game is None:
            return False
        return any(npc['flags'] & FLAG_TELEPORTER and math.dist(self.s.hero_pos, npc['pos']) <= TELEPORTER_REACH
                   for npc in game.npcs.visible.values())

    def bus_start(self, stop):
        """The client's stop for the hero's zone, else the nearest stop on this map [I]."""
        spot = self.data.spots.get(stop)
        if spot is not None and spot['bus']:
            return stop
        stops = [(math.dist(self.s.hero_pos, sp['pos']), i) for i, sp in self.data.spots.items()
                 if sp['bus'] and sp['map'] == self.s.map_id]
        return min(stops)[1] if stops else None

    def price(self, stop, goal):
        start = self.bus_start(stop)
        if start is None or goal not in self.data.spots or not self.data.spots[goal]['bus']:
            return start, None
        cost = self.data.route_cost(start, goal)
        if cost and self.has_pass():
            cost = 0
        return start, cost

    def has_pass(self):
        return bool(self.data.passes) and any(
            i['entry_id'] in self.data.passes for i in self.s.db.list_items(self.s.selected_guid))

    def on_bus_request(self, payload):
        r = PacketReader(payload)
        stop, goal = r.u32(), r.u32()
        if not self.teleporter_near():
            log.info('%s bus %d -> %d without a teleporter in reach', self.s.peer, stop, goal)
            return
        start, cost = self.price(stop, goal)
        if cost is None:
            self.s.party.system("You cannot teleport there from here.")
            return
        log.info('%s bus %s -> %d costs %d', self.s.peer, start, goal, cost)
        self.s.send(S_BUS_COST, PacketWriter().u32(stop).u32(goal).u32(cost).bytes())

    def on_bus_confirm(self, payload):
        r = PacketReader(payload)
        stop, goal = r.u32(), r.u32()
        if not self.teleporter_near() or self.dead():
            return
        start, cost = self.price(stop, goal)
        if cost is None:
            self.s.party.system("You cannot teleport there from here.")
            return
        money = self.s.hero_fields.get(ch.F_MONEY, 0)
        if money < cost:
            self.s.party.system("Not enough money.")
            return
        if cost:
            self.s.db.update_character(self.s.selected_guid, {'money': money - cost})
            self.s.selected_row = self.s.db.get_character(self.s.selected_guid) or self.s.selected_row
            self.s.gm.set_fields({ch.F_MONEY: money - cost})
        spot = self.data.spots[goal]
        log.info('%s bus %s -> %d (%s) paid %d', self.s.peer, start, goal, spot['name'], cost)
        self.go(spot['map'], tuple(spot['pos']))

    # -- gossip scripts --------------------------------------------------------------------------
    def gossip_script(self, npc, link):
        spot = GOSSIP_SCRIPTS.get(npc['entry'], {}).get(link)
        if spot is None:
            return False
        log.info('%s gossip teleport %d script %d -> spot %d', self.s.peer, npc['entry'], link, spot)
        self.go_spot(spot)
        return True

    # -- summoning stones ----------------------------------------------------------------------
    def refresh(self):
        """Show the stones within spawn radius (they are static objects the server creates)."""
        pos, radius = self.s.hero_pos, self.s.cfg.gameplay_spawn_radius
        for guid, stone in list(self.stones_shown.items()):
            if stone['map'] != self.s.map_id or math.dist(pos, stone['pos']) > radius * 2:
                self.s.send(0x009c, PacketWriter().u64(guid).bytes())
                del self.stones_shown[guid]
        for stone in self.data.stones.get(self.s.map_id, ()):
            guid = so.static_guid(STONE_GUID_BASE + stone['id'])
            if guid not in self.stones_shown and math.dist(pos, stone['pos']) <= radius:
                self.stones_shown[guid] = stone
                self.s.send(0x0094, so.build_static_object_create(
                    guid, stone['proto'], stone['display'], self.s.map_id, tuple(stone['pos']),
                    STONE_TYPE, stone['spell'], range_cm=stone['range_cm'], physics=True))

    def is_summon(self, entry):
        return entry in self.data.summon_spells

    def cast_summon(self, entry, target):
        """The stone's spell from DlgSummon: summon one member (target) or all (0)."""
        from .groups import Groups
        s = self.s
        stone = next((st for st in self.stones_shown.values() if st['spell'] == entry
                      and math.dist(s.hero_pos, st['pos']) <= STONE_REACH), None)
        if stone is None:
            return s.gameplay.fail(entry, wire.OUT_OF_RANGE)
        me = ch.wire_guid(s.selected_guid)
        group = Groups.of(s.server).group_of(me)
        if group is None:
            s.party.system("You are not in a team.")
            return s.gameplay.fail(entry, wire.NEED_TARGET)
        members = [m for g, m in group.members.items() if g != me and (not target or g == target)]
        hero = me
        s.send(0x024a, wire.build_spell_start(hero, entry, 0, 0, target, stone['pos']))
        s.send(0x024b, wire.build_spell_go(hero, entry, 0, target or hero, stone['pos']))
        name = s.selected_row['name']
        for m in members:
            other = getattr(m, 's', None)
            if not m.online or other is None:
                continue
            level = other.hero_fields.get(ch.F_LEVEL, 1)
            if level < stone['level']:
                self.summon_result(other, SUMMON_LEVEL)
                continue
            pos = tuple(stone['pos'])
            other.travel.summon = dict(map=stone['map'], pos=pos, caster=me, name=name,
                                       until=time.monotonic() + SUMMON_SECONDS)
            other.send(S_SUMMON_REQUEST, PacketWriter().str16(name).u32(stone['map'])
                       .f32(pos[0]).f32(pos[1]).f32(pos[2]).bytes())
            log.info('%s summons %s to %s', s.peer, m.name, stone['name'])
        return True

    def summon_result(self, target_session, code):
        """0x068D to the caster and the target: the target answered (code 0) or failed."""
        pending = target_session.travel.summon or {}
        caster_guid = pending.get('caster', ch.wire_guid(self.s.selected_guid))
        caster = next((o for o in self.s.server.sessions if o.selected_guid is not None
                       and ch.wire_guid(o.selected_guid) == caster_guid), self.s)
        target_guid = ch.wire_guid(target_session.selected_guid)
        body = (PacketWriter().u64(caster_guid).str16(caster.selected_row['name'])
                .u64(target_guid).str16(target_session.selected_row['name']).u32(code).bytes())
        caster.send(S_SUMMON_RESULT, body)
        if target_session is not caster:
            target_session.send(S_SUMMON_RESULT, body)

    def on_summon_accept(self, payload):
        pending, self.summon = self.summon, None
        if not pending or time.monotonic() > pending['until']:
            return
        accept = bool(payload[:1] and payload[0])
        self.summon = pending                       # summon_result reads the caster from it
        self.summon_result(self.s, SUMMON_OK if accept else SUMMON_REFUSED)
        self.summon = None
        if accept and not self.dead():
            pos = pending['pos']
            self.go(pending['map'], (pos[0] + 1.5, pos[1], pos[2]))     # beside the stone [I]


def handlers(session) -> dict:
    def in_world(fn):
        def run(payload):
            if session.world_ready and session.selected_guid is not None:
                fn(payload)
        return run
    t = session.travel
    return {C_BUS_REQUEST: in_world(t.on_bus_request), C_BUS_CONFIRM: in_world(t.on_bus_confirm),
            C_SUMMON_ACCEPT: in_world(t.on_summon_accept)}
