"""Players see each other: heroes on the same map and instance within VIEW_RANGE get each other's
create packet, movement, HP, casts and deaths.

How the client shows another player [C]:
  * 0x0094 ObjectCreate with the other hero's 0x20a guid: ObjectServer::SpawnUnit @0x10012f848
    builds a Player for any 0x20a guid that is not the hero's own and reads the same body as the
    hero's (world.build_hero_object_create; the Hero-only tail is not read), as for party bots.
  * Movement: the client's own MoveInfo (C2S 0x0223..0x022c, guid first) is forwarded unchanged
    with the same opcode. HandlePlayerMovement @0x100062a80 reads it with MoveInfo::init (u64 guid,
    then the body), finds the Player and calls Player::PredictMove; 0x022a/0x022b pick its turn
    modes. A unit known to ObjectServer but not ObjectMgr only gets SetPosition.
  * 0x009C ObjectRemove (u64 guid) when the other leaves range, the map or the game.
  * Relayed from the hero's own packets (guid first): 0x009E value updates (public fields only:
    no money or XP), 0x024A/0x024B spell start/go, 0x0507 death, 0x0502 revive, 0x0142/0x0143
    combat on/off, 0x0232 guild name, 0x0315 equipment (without the hero-only stats block).

Policy [I]: VIEW_RANGE metres to appear, HIDE_RANGE to disappear again (no flicker at the edge).
Range is checked on every movement packet of either hero. Party bots are still shown only to their
master (bots.py).

Hooks: session.py registers `handlers(session, session.handlers)`, which wraps the movement,
map-loaded, select and logout handlers and the session's `send` and `close`.
"""
import logging
import math
import struct

from .protocol import character as ch, world
from .protocol import item as it

log = logging.getLogger(__name__)

VIEW_RANGE = 100.0
HIDE_RANGE = 120.0

MOVES = (0x0223, 0x0224, 0x0226, 0x0229, 0x022a, 0x022b, 0x022c)
REMOVE = 0x009c
VALUES = 0x009e
EQUIP = 0x0315
RELAYED = {VALUES, 0x024a, 0x024b, 0x0507, 0x0502, 0x0142, 0x0143, 0x0232, EQUIP}
LOAD_MAP = 0x004d
# hero fields another player's client may know [I]: not money, XP or anything else private
PUBLIC = ({ch.F_LEVEL, ch.F_GENDER, ch.F_RACE, ch.F_HP, ch.F_MAX_HP, ch.F_CLASS, ch.F_DISPLAY_ID,
           ch.F_RESOURCE, ch.F_MAX_RESOURCE, ch.F_WALK_SPEED, ch.F_WALK_MOD, ch.F_RUN_SPEED, ch.F_RUN_MOD,
           0x42, 0x43} | set(ch.F_APPEARANCE))       # guild id (guilds.F_GUILD), PvP flags (pvp.py)


def parse_value_update(payload):
    """(guid, {field: value}) of a 0x009E body (world.build_value_update)."""
    guid, nbits = struct.unpack_from('<QI', payload)
    nwords = (nbits + 31) // 32
    words = struct.unpack_from(f'<{nwords}I', payload, 12)
    fields = [i for i in range(nbits) if words[i // 32] >> (i % 32) & 1]
    values = struct.unpack_from(f'<{len(fields)}I', payload, 12 + 4 * nwords)
    return guid, dict(zip(fields, values))


def public(fields):
    return {k: v for k, v in fields.items() if k in PUBLIC}


class Visibility:
    """Server-wide: who currently shows whom."""

    def __init__(self, server):
        self.server = server
        self.shown = {}          # viewer session -> {other session: other's wire guid}

    @staticmethod
    def of(server):
        v = getattr(server, 'visibility', None)
        if v is None:
            v = server.visibility = Visibility(server)
        return v

    # -- who is where -----------------------------------------------------------------------------
    @staticmethod
    def place(s):
        if not s.world_ready or s.selected_guid is None:
            return None
        inst = getattr(s, 'instance', None)
        return s.map_id, inst.id if inst is not None else 0

    def sees(self, viewer, other):
        return other in self.shown.get(viewer, {})

    def watchers(self, s):
        return [v for v, others in self.shown.items() if s in others]

    def refresh(self, s):
        """Show or hide every other hero for `s` and `s` for them, by place and range."""
        here = self.place(s)
        for o in list(getattr(self.server, 'sessions', ())):
            if o is s:
                continue
            same = here is not None and self.place(o) == here
            d = math.dist(s.hero_pos, o.hero_pos) if same else math.inf
            for viewer, other in ((s, o), (o, s)):
                if self.sees(viewer, other):
                    if d > HIDE_RANGE:
                        self.hide(viewer, other)
                elif d <= VIEW_RANGE:
                    self.show(viewer, other)

    # -- packets ----------------------------------------------------------------------------------
    def show(self, viewer, other):
        from .guilds import tag
        from .titles import current
        guid = ch.wire_guid(other.selected_guid)
        inst = getattr(other, 'instance', None)
        viewer.send(0x0094, world.build_hero_object_create(
            guid, other.map_id, *other.hero_pos, name=other.selected_row['name'], fields=public(other.hero_fields),
            equip=other._equip_block(), instance=inst.id if inst is not None else 0,
            guild_name=tag(other)[1], title=current(other.db, other.selected_guid)))
        self.shown.setdefault(viewer, {})[other] = guid
        log.info('%s now sees %s', viewer.peer, other.selected_row['name'])

    def hide(self, viewer, other):
        guid = self.shown.get(viewer, {}).pop(other, None)
        if guid is not None and viewer.world_ready:
            viewer.send(REMOVE, it.build_object_remove(guid))

    def drop(self, s):
        """`s` leaves the map or the game: everyone forgets it, it forgets everyone (its client
        clears its own objects on a map load or logout)."""
        for viewer in self.watchers(s):
            self.hide(viewer, s)
        self.shown.pop(s, None)

    def relay(self, s, opcode, payload):
        """One of the hero's own packets that the players who see it should get too."""
        if s.selected_guid is None or len(payload) < 8:
            return
        me = ch.wire_guid(s.selected_guid)
        if struct.unpack_from('<Q', payload)[0] != me:
            return
        if opcode == VALUES:
            values = public(parse_value_update(payload)[1])
            if not values:
                return
            payload = world.build_value_update(me, values)
        elif opcode == EQUIP:
            payload = payload[:8 + 4 * world.EQUIP_U32]
        for viewer in self.watchers(s):
            viewer.send(opcode, payload)

    def moved(self, s, opcode, payload):
        self.refresh(s)
        if s.selected_guid is None or len(payload) < 8:
            return
        if struct.unpack_from('<Q', payload)[0] != ch.wire_guid(s.selected_guid):
            return
        for viewer in self.watchers(s):
            viewer.send(opcode, payload)


def handlers(session, current) -> dict:
    """Wrapped handlers for session.handlers (see the module text); also wraps session.send/close."""
    vis = Visibility.of(session.server)
    send, close = session.send, session.close

    def sending(opcode, payload=b''):
        if opcode == LOAD_MAP:                    # a map change (instances.transfer) or select
            vis.drop(session)
        send(opcode, payload)
        if opcode in RELAYED and vis.watchers(session):
            vis.relay(session, opcode, payload)

    def closing():
        vis.drop(session)
        close()

    session.send, session.close = sending, closing

    def after(fn, then):
        def run(payload):
            fn(payload)
            then(payload)
        return run

    def before(fn):
        def run(payload):
            vis.drop(session)
            fn(payload)
        return run

    out = {op: after(current[op], lambda p, op=op: vis.moved(session, op, p)) for op in MOVES if op in current}
    out[0x004E] = after(current[0x004E], lambda p: vis.refresh(session))        # map loaded
    for op in (0x0043, 0x0045, 0x0006):                                         # select, logouts
        out[op] = before(current[op])
    return out
