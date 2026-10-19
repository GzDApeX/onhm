"""Dungeon instances and map changes.

Map change [C shapes, sequence I]: the server sends 0x0050 CharacterLeaveMapResp (u64 guid,
u32 map; HandleCharacterLeaveMapResp @0x10001fb78 deletes every object and closes the UI),
then 0x004D CharacterLoadMap with the new map and position (HandleCharacterLoadMap @0x10001f734
loads the map when it differs from the current one; for the same map in game it answers 0x004E
at once). The client answers 0x004E LoadMapFinish when loaded and the session enters the map
exactly as at login (hero ObjectCreate, bag, spells, creatures), so the creature set is rebuilt
for the new map.

The instance id is the u64 after the map in the hero's LocatableObject create block (+0x108,
LocatableObject::LoadFromCreatePacket @0x100122cc4); party members carry theirs in the team
member state, and the minimap only draws mates whose instance matches (MapIndicator::
DrawTeamMemberInMiniMap @0x1003551c0) [C]. Open-world maps use 0.

Dungeons [C data] map_info: col 2 = 2 and col 3 = 4 (dungeon, four players), col 4 the minimum
level, col 5-7 the position inside, col 8-10 the position outside on the parent map col 11.
Positions are snapped to the designer's teleport_spot rows (col 2 map, col 3-5 x/y/z, col 6
facing) within 15 m when one exists (map_info leaves y at 0 or off the ground for some), see
DUNGEONS below. The client has no portal/area-trigger data or packet for these (SendActiveTrigger
@0x100062570 has no callers; teleport_spot is only drawn by DlgAreaMap::Init @0x1001b5db4), so
the entrances are server policy [I]: walking within PORTAL_RADIUS of a dungeon's outside point
enters it, and walking back to the arrival point inside leaves it. A portal only fires once the
hero has been more than ARM_DISTANCE away from it (so arriving on one does not bounce back).

Instances [I]: a group's members share one instance per dungeon (keyed by the group, or the
hero when alone). Each instance has its own creature set: creatures killed in it stay dead for
everyone in it until it resets. An instance resets (is dropped) once nobody has been inside
for EMPTY_SECONDS. Leaving returns the hero to the dungeon's outside point; logging out inside
saves that point too. 0x0689 SendResetInstance (DlgTeamSetting::CallbackDungeonReset) resets
the caller's empty instances now; 0x068A ResetDungeonRespon is u32 code, u8 ok (ok 0 shows
GetErrorMessage(code), HandleResetDungeonRespon @0x100061314) [C].
"""
import logging
import math
from dataclasses import dataclass, field

from .protocol import character as ch
from .protocol.packet import PacketWriter

log = logging.getLogger("ocserver.instances")

LEAVE_MAP_RESP, LOAD_MAP = 0x0050, 0x004D
C_RESET_INSTANCE, RESET_RESP = 0x0689, 0x068A
PORTAL_RADIUS = 4.0
ARM_DISTANCE = 8.0
EMPTY_SECONDS = 60.0


@dataclass(frozen=True)
class Dungeon:
    map_id: int
    name: str
    min_level: int
    parent: int
    inside: tuple           # arrival point (x, y, z) on map_id
    outside: tuple          # entrance / exit point on the parent map
    portal: bool = True     # reachable by walking into the entrance (not only by GM command)


# [C data] map_info + teleport_spot (spot ids in the comments). [I] where noted.
DUNGEONS = {d.map_id: d for d in (
    # 46 Dungeon_knahswahs; outside: map_info col 8-10 with y from jail_stone (spawn 2819) [I].
    Dungeon(14, "Knahswahs Jail", 10, 1, (-682.0, 10.0, -2098.0), (-2658.0, 39.2, -570.0)),
    Dungeon(15, "Swamp Eye", 20, 1, (-220.0, 40.0, 215.0), (-883.0, -6.0, -1916.0)),     # 43 / 44
    # Same entrance as 15 (the legend version); GM command only [I].
    Dungeon(16, "Swamp Eye Legend", 60, 1, (-220.0, 40.0, 215.0), (-883.0, -6.0, -1916.0), portal=False),
    Dungeon(17, "Eristar Temple", 30, 4, (-127.0, -12.0, 160.0), (2022.0, 72.0, -1522.0)),   # 48 / 49
    Dungeon(18, "Sailen: The Lower City", 40, 4, (1515.0, 5.0, -1163.0), (1187.0, 15.0, -154.0)),  # 53/54
    Dungeon(19, "Sailen: The Palace", 45, 4, (1408.0, 5.0, -1205.0), (1202.0, 7.6, -134.0)),  # 60 / 61
    Dungeon(22, "Eidolon's Horizon", 50, 4, (-156.0, 51.0, 1590.0), (-247.0, 50.0, 1525.0)),  # 76 / 77
    Dungeon(25, "Mechanical Pyramid", 52, 6, (-860.0, 66.5, -813.2), (265.0, 67.0, 948.0)),   # 114/115
    Dungeon(26, "Mechanical Dungeon", 56, 6, (-681.0, 34.0, -547.0), (384.0, 72.0, 952.0)),   # 117/116
    Dungeon(29, "The Insane In Arcadian Forest", 63, 1, (-642.0, 0.0, 37.0), (-584.0, 5.0, 106.0)),  # 120/121
    Dungeon(32, "Crazy of Sky-Summit", 61, 13, (181.0, 170.0, -140.0), (-192.0, 30.0, 144.0)),  # 126/125
    Dungeon(33, "Flame: Fate of Collapse", 61, 13, (-246.0, -10.0, 147.0), (-208.0, -5.0, 69.0)),  # 129/130
    Dungeon(34, "Flame: Khalin's Rebirth", 62, 1, (290.0, 38.0, 810.0), (-1562.7, 4.1, 287.5)),  # 132/133
    # map_info has no inside point; 505000 Pirate_island_map_to_dungeon / 505001 back.
    Dungeon(100, "Pirate Island", 8, 1, (-1974.0, 0.9, -697.4), (-2268.5, 4.1, 32.8)),
)}


@dataclass
class Instance:
    id: int
    dungeon: Dungeon
    key: tuple              # (map_id, owner) as in Instances.live
    players: set = field(default_factory=set)      # sessions inside
    dead: set = field(default_factory=set)         # creature guids killed in this instance
    empty_timer: object = None


class Instances:
    """Server-wide registry of live instances."""
    _serial = 0

    def __init__(self, server):
        self.server = server
        self.live = {}          # (map_id, key) -> Instance

    @staticmethod
    def of(server):
        inst = getattr(server, "instances", None)
        if inst is None:
            inst = server.instances = Instances(server)
        return inst

    @staticmethod
    def key(session):
        from .groups import Groups
        group = Groups.of(session.server).group_of(ch.wire_guid(session.selected_guid))
        return ("group", group.id) if group else ("hero", session.selected_guid)

    def instance_for(self, session, dungeon):
        k = (dungeon.map_id, self.key(session))
        inst = self.live.get(k)
        if inst is None:
            Instances._serial += 1
            inst = self.live[k] = Instance(Instances._serial, dungeon, k)
            log.info("instance %d of %s created for %s", inst.id, dungeon.name, k[1])
        return inst

    # -- moving between maps -----------------------------------------------------
    def transfer(self, session, map_id, pos, instance=None):
        """Send the hero to another map (or another copy of the same one)."""
        old = getattr(session, "instance", None)
        if old is not None and old is not instance:
            self._left(old, session)
        guid = ch.wire_guid(session.selected_guid)
        session.send(LEAVE_MAP_RESP, PacketWriter().u64(guid).u32(session.map_id or 0).bytes())
        session.save_character()
        # Re-entry builds the hero from the row (level, XP, money changed since login).
        session.selected_row = session.db.get_character(session.selected_guid) or session.selected_row
        if session.gameplay:
            session.gameplay.reset()
        session.world_ready = session.inventory_initialized = False
        session.instance = instance
        if instance is not None:
            instance.players.add(session)
            if instance.empty_timer:
                instance.empty_timer.cancel()
                instance.empty_timer = None
        session.map_id = map_id
        session.spawn_pos = session.hero_pos = tuple(pos)
        session.portal_armed = False
        session.send(LOAD_MAP, PacketWriter().u64(guid).u16(map_id).f32(pos[0]).f32(pos[1]).f32(pos[2]).bytes())
        log.info("%s -> map %d%s at %s", session.peer, map_id,
                 f" instance {instance.id}" if instance else "", pos)

    def enter(self, session, dungeon):
        inst = self.instance_for(session, dungeon)
        self.transfer(session, dungeon.map_id, dungeon.inside, inst)
        return inst

    def leave(self, session):
        inst = getattr(session, "instance", None)
        if inst is None:
            return False
        d = inst.dungeon
        self.transfer(session, d.parent, d.outside)
        return True

    def _left(self, inst, session):
        inst.players.discard(session)
        if not inst.players and inst.empty_timer is None:
            loop = getattr(self.server, "loop", None)
            if loop is not None:
                inst.empty_timer = loop.call_later(EMPTY_SECONDS, self.reset, inst)

    def reset(self, inst):
        """Drop an empty instance: the next entry gets a fresh creature set."""
        inst.empty_timer = None
        if inst.players or self.live.get(inst.key) is not inst:
            return False
        del self.live[inst.key]
        log.info("instance %d of %s reset", inst.id, inst.dungeon.name)
        return True

    def logout(self, session):
        inst = getattr(session, "instance", None)
        if inst is not None:
            self._left(inst, session)
            session.instance = None

    # -- portals --------------------------------------------------------------------
    def check_portal(self, session):
        """Called on hero movement: walking into a dungeon's entrance (or back to its arrival
        point from inside) moves the hero."""
        pos = session.hero_pos
        inst = getattr(session, "instance", None)
        if inst is not None:
            target = inst.dungeon.inside
            points = [(target, None)]
        else:
            points = [(d.outside, d) for d in DUNGEONS.values()
                      if d.portal and d.parent == session.map_id]
        near = [(p, d) for p, d in points if _flat_dist(pos, p) <= PORTAL_RADIUS]
        if not getattr(session, "portal_armed", True):
            if all(_flat_dist(pos, p) > ARM_DISTANCE for p, _ in points):
                session.portal_armed = True
            return
        if not near:
            return
        _, dungeon = near[0]
        if dungeon is None:
            self.leave(session)
            return
        level = session.hero_fields.get(ch.F_LEVEL, 1)
        if level < dungeon.min_level:
            session.portal_armed = False
            session.party.system(f"You must be level {dungeon.min_level} to enter {dungeon.name}.")
            return
        self.enter(session, dungeon)

    def on_reset_request(self, session):
        """0x0689: reset the caller's (group's) instances that nobody is in."""
        k = self.key(session)
        busy = [i for (m, key), i in self.live.items() if key == k and i.players]
        if busy:
            session.party.system("You cannot perform this action while you or your teammates "
                                 "are in the dungeon.")
            return
        for (m, key), inst in list(self.live.items()):
            if key == k:
                if inst.empty_timer:
                    inst.empty_timer.cancel()
                self.reset(inst)
        session.send(RESET_RESP, PacketWriter().u32(0).u8(1).bytes())


def _flat_dist(a, b):
    """Distance on the ground plane (x, z): the client's y follows the terrain."""
    return math.hypot(a[0] - b[0], a[2] - b[2])


def find_dungeon(text):
    text = text.strip().lower()
    if text.isdigit():
        return DUNGEONS.get(int(text))
    hits = [d for d in DUNGEONS.values() if text in d.name.lower()]
    return hits[0] if hits else None


def handlers(session) -> dict:
    def reset(payload):
        if session.world_ready and session.selected_guid is not None:
            Instances.of(session.server).on_reset_request(session)
    return {C_RESET_INSTANCE: reset}
