"""Static objects (gather nodes, chests, ...): create, state and the gather spell. Little endian.

S2C 0x0094 ObjectCreate [C] CGameSession::HandleObjectCreate @0x100024140: u64 guid; a guid whose
high word has bits 0x12 set goes to ObjectServer::SpawnStaticObject @0x10012fb24, which only
accepts high word == 0x12 exactly (the creature check, bits 0x0a, comes after it). Body:
  LocatableObject::LoadFromCreatePacket @0x100122cc4 (Object::LoadFromCreatePacket @0x1001269d0
  reads nothing): u32 map (+0x1c4), u64 [U] (+0x108, 0), f32 x, y, z, f32 direction x, y, z
  (orientation = pi - atan2(x, z)), u32 unit state (+0xb8; Hero::StartInteractive skips 3).
  StaticObject::LoadFromCreatePacket @0x100145c68, in order:
    u32 entry    +0x654  StaticObjectPrototype id (staticobject_proto), kept at +0x630
    u32 display  +0x640  staticobject_displayinfo id: the model (LoadModelsAndAnimations @0x100146130)
    u32 type     +0x64c  interaction kind (Hero::StartInteractive @0x1001126f8, below)
    u32 spell    +0x650  the spell a tap casts
    u8  interactive +0x67c  StaticObject::CanInteractive @0x100146d90 (types other than 6/10)
    u32 [U]      +0x680  (constructor default 0, DAT_100d10e58)
    u32 range    +0x684  interaction range in cm (StartAutoInteractive @0x1001122fc walks to
                         range * 0.01 m); 0 becomes 200
    u32 menu     +0x688  type 11: non-zero sends SendGossipHello instead of casting
    u32 variant  field 1 (Unit fields +4; constructor 1): digit 2..9 patched into the model name
    u32 state    +0x644  1 = opened: CanInteractive is false and the "opened" animation plays
    u8  physics  +0x649  1 registers collision
    f32 scale x, y, z    vtable +0x348 = StaticObject::SetScale @0x100145bc0
  [C] ObjectServer::Update @0x10012ef8c shows a static object within MAX_ENTER_RANGE of the hero
  (no visibility flag, unlike creatures). StaticObject::UpdateGround @0x100146f30 snaps every type
  but 4 to the ground (Unit::UpdateGround).

Tapping one [C] Hero::StartInteractive: type 1 casts +0x650 (Hero::CastSpell @0x10010f0bc ->
C2S 0x0247 u32 spell, u64 target = the static object); 2 ShowStaticObjectInfo; 8 mailbox; 9 bank;
11 gossip/cast; 12/13 arena/leaderboard; any other type casts +0x650 when the hero knows it or
the type is 5 (or uses a bag item with that spell). Hero::CanCast @0x10011477c loads an unknown
spell's prototype instead of refusing it, so heroes need not learn the gather spells.

Loot [C]: CGameSession::SendSpellCast @0x100068dcc calls LootPrizeRouting::SpellRequested
@0x10004b7d0, which marks the target as awaiting loot when it is an interactable static object,
its +0x650 is 0 or the cast spell, and the spell has an immediate effect of type 5 (spell_effect
col 7, "Open Static Object"). HandleLootPrizes @0x10004d32c then accepts S2C 0x0304 for that guid
(protocol/loot.py) and opens the loot window; pickups are C2S 0x0301 as for corpses.
LootPrizeRouting::SpellFailed / SpellInterrupted (0x0251 / 0x024D) drop the mark.

S2C 0x009F SOUpdateState [C] HandleSOUpdateState @0x100024594: u64 guid, u32 state (values < 2
change +0x644 and play "opening"/"closing"), u8 physics change, u8 register (with the change
flag: 1 RegisterPhyiscs, 0 UnRegisterPhyiscs).
S2C 0x009C ObjectRemove [C] HandleObjectRemove @0x100024400: u64 guid -> DeleteStaticObject.
"""
import math

from .packet import PacketWriter

GUID_HIGH = 0x12
TYPE_CAST = 1           # [C] StartInteractive: casts +0x650 unconditionally
TYPE_CAST_KNOWN = 5     # [C] casts +0x650 (known, or no bag item carries it)
STATE_CLOSED, STATE_OPENED = 0, 1
EFFECT_OPEN_STATIC_OBJECT = 5   # [C] spell_effect col 7 value SpellRequested looks for


def static_guid(serial: int) -> int:
    if not 0 < serial <= 0xffffffff:
        raise ValueError('invalid static object serial')
    return (GUID_HIGH << 32) | serial


def build_static_object_create(guid, entry, display, map_id, pos, kind, spell, *, interactive=True,
                               range_cm=0, menu=0, variant=1, state=STATE_CLOSED, physics=False,
                               scale=(1.0, 1.0, 1.0)) -> bytes:
    if guid >> 32 != GUID_HIGH or not 0 < entry <= 0xffffffff:
        raise ValueError('invalid static object guid/entry')
    if not all(math.isfinite(v) for v in (*pos, *scale)):
        raise ValueError('invalid static object position/scale')
    w = PacketWriter().u64(guid).u32(map_id).u64(0)
    for value in (*pos, 0., 0., 1.):
        w.f32(value)
    w.u32(0)
    w.u32(entry).u32(display).u32(kind).u32(spell).u8(1 if interactive else 0)
    w.u32(0).u32(range_cm).u32(menu).u32(variant).u32(state).u8(1 if physics else 0)
    for value in scale:
        w.f32(value)
    return w.bytes()


def build_so_update_state(guid, state, physics_changed=False, physics=False) -> bytes:
    return PacketWriter().u64(guid).u32(state).u8(1 if physics_changed else 0).u8(1 if physics else 0).bytes()
