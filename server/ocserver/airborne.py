"""Air autorun: the client's jump / fall telemetry (there are no flight paths in this client).

[C] The client has no taxi, flight-master or flight-path code or table (no Taxi*/FlyPath symbols;
travel is portals, teleporter NPCs and summoning stones, travel.py). "Air autorun" is the hero
moving on by itself while airborne:
  C2S 0x0AE2 Hero::BeginAirAutorunAirborne @0x10011096c: i32 run seq. Sent when the hero leaves
      the ground (OnAirborneJumpDescending @0x100110af4 at the top of a jump, state 0x28 / 200;
      OnAirborneDropStateEntered @0x100110b60 on a drop, state 0x30 / 0xd0), not in water; arms a
      7000 ms window (hero+0x7ef0).
  C2S 0x0AE0 Hero::BeginAirAutorun @0x100110bb4: 11 x i32 (FUN_100032b6c): run seq, 3, ms since
      airborne, velocity x/y/z x 1000 (direction x speed), speed x 1000, kind (1 jump, 2 drop),
      position x/y/z x 1000 (rounded half away from zero). Sent once per run.
  C2S 0x0AE1 Hero::SendAirAutorunLand @0x100110fb8: i32 run seq, on landing.
No S2C answer exists (no handler in CGameSession::InitPacketHandlerTable reads a reply). Landing
also sends the ordinary MoveInfo 0x0226 (session.on_player_state), which places the hero.
Policy [I]: 0x0AE0's position updates the hero's server position when it is finite and within
60 m of the last known one (falls off cliffs keep the server in step until the landing move).
"""
import logging
import math
import struct

log = logging.getLogger(__name__)

AIRBORNE, AUTORUN, LAND = 0x0AE2, 0x0AE0, 0x0AE1
MAX_JUMP = 60.0


def parse_autorun(payload):
    if len(payload) < 44:
        return None
    v = struct.unpack_from('<11i', payload)
    return dict(seq=v[0], ms=v[2], velocity=tuple(x / 1000 for x in v[3:6]), speed=v[6] / 1000,
                kind=v[7], pos=tuple(x / 1000 for x in v[8:11]))


def handlers(session) -> dict:
    state = {'seq': 0}

    def on_airborne(payload):
        if len(payload) >= 4:
            state['seq'] = struct.unpack_from('<i', payload)[0]

    def on_autorun(payload):
        run = parse_autorun(payload)
        if run is None or not session.world_ready:
            return
        pos = run['pos']
        if all(math.isfinite(c) for c in pos) and math.dist(pos, session.hero_pos) <= MAX_JUMP:
            session.hero_pos = pos
        log.debug('%s air autorun %s', session.peer, run)

    def on_land(payload):
        state['seq'] = 0
    return {AIRBORNE: on_airborne, AUTORUN: on_autorun, LAND: on_land}
