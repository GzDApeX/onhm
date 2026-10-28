"""Personal-loot packets (the iOS client's DlgPersonalLoot window). [C] from the functions cited.

Which corpses: PersonalLoot::WorldCandidate @0x10005106c and ::Interact @0x100051d58 test the
creature's +0x760, which is the CreaturePrototype that Creature::InitCreature @0x100102424 loads by
entry, so its first field: the creature entry from ObjectCreate. Entries 0xef8 + bits of 0x1809:
3832 Gelinu, 3835 Mato, 3843 Palu the Slayer, 3844 King of the Ice Beasts (level-70 world bosses).
::Candidate @0x100051098 also lists 25 dungeon bosses (4202.., 3535.., 4644.., 4426.., 4808..); for
those the client still opens the normal 0x0300 window and only adds a "personal" button to it
(DlgLoot::RefreshPersonalEntry) when the server pushes a record; nothing is pushed for them.

The flow is switched on per map entry: HandleCharacterEnterMapResp @0x10001f21c calls
::BeginSession, which resets the client's records and sends a hello (type 0, guid 0). Only a
hello reply with status 0 sets ::Enabled; until then (or after 2 x 10 s without a reply) every
corpse uses 0x0300 SendLootBody.

C2S 0x0B10 SendPersonalLoot @0x100051520 (38 bytes): u8 version (5; 4 after a hello timed out),
  u8 type, u64 corpse guid, u64 loot id, u32 request id (::RegisterRequest), u32 revision, u64 0,
  u16 0, u8 language, u8 0. Types: 0 hello; 3 roll (::Interact on a corpse with no loot id yet,
  and ::Discover @0x100051a10 for dead candidates within 58 yards, at most 3 x per 5 s); 4 view
  (::Interact with a loot id; also sent by ::Receive itself after a type-3 reply that gives a
  loot id, when the hero is alive and within 10 yards); 5 claim (::Claim @0x1000521b0: the
  whole offer, revision = the record's); 7 reroll (::Reroll, 30 Hero Emblems); 1 poll (::Tick,
  every 15 s while a claim/reroll waits, 3 x); 2 open (::Open, from the public loot window).
S2C 0x0B11 ::Receive @0x100052a68, parser FUN_100053c40/FUN_100053110 (record field = R+offset):
  u8 version (must equal the client's current one), u8 type, u8 status R+0x22 (<= 15; 0 ok),
  u8 eligible R+0x23 (<= 1; 0 hides the window), u8 state R+0x20 (<= 2: 1 open, 2 claimed),
  u64 corpse, u64 loot id R+8, u8 view R+0x21 (<= 2: 1 = use the 0x0300 window, 2 = this one),
  u8 R+0x24 (<= 1) [U], u32 request id (0: unsolicited, only type 1 is taken), u32 revision R+0x2c
  (a record only replaces one with a lower or equal revision), u8 pending R+0x30 (<= 3: 1 claim
  in flight and keep the request, 2 sync pending, 3 = claimed, settled), u8 has offer R+0x28
  (<= 1; 0 keeps the old item list), u8 R+0x31 [U] (1 blanks text03), u8 R+0x32 [U], u32 R+0x10
  [U], u32 money R+0x1c (copper; drawn as the first row), u16 n (<= 64), n x 17 bytes (row id
  != 0 and unique, item entry != 0, count != 0, u32 -> the shown Item +0x28 [U, zero], u8 [U]).
  Version 5 adds u8 R+0x50 (<= 1), u8 R+0xc9 (<= 1; 0 shows the reroll button), u8 R+0xca
  (<= 5), u8 R+0xcb (<= 2, claim op in flight), u8 1, u32 30 (reroll price), u8 catalog (0).
  A claimed record (state 2, has offer 1) must have pending 3, no rows and no money, and
  DlgPersonalLoot::Refresh @0x1002607d8 then closes the window by itself. The window opens
  (RefreshPersonalLootUI(true)) on the reply to the request it waits for: type 4 with view 2 and
  status 0 (or 4), or type 2 with state 1; type 4 with view 1 sends 0x0300 instead.
  Any row of the window, or its claim button, calls ::Claim; there is no per-item pickup.
"""
import struct

from .packet import PacketReader, PacketWriter

PERSONAL_LOOT, PERSONAL_LOOT_REPLY = 0x0B10, 0x0B11
WORLD_BOSSES = frozenset({3832, 3835, 3843, 3844})   # [C] WorldCandidate: 0xef8 + bits of 0x1809
HELLO, POLL, OPEN, ROLL, VIEW, CLAIM, REROLL = 0, 1, 2, 3, 4, 5, 7
STATE_OPEN, STATE_CLAIMED = 1, 2
VIEW_PUBLIC, VIEW_PERSONAL = 1, 2
PENDING_NONE, PENDING_SETTLED = 0, 3
STATUS_OK, STATUS_REFUSED = 0, 1                 # [C] non-zero = refused; [U] which text each shows
REROLL_PRICE = 30                                # [C] the parser rejects anything else
MAX_ROWS = 64
HEADER = struct.Struct('<5BQQ2BII4BIIH')         # 45 bytes, then the rows
ROW = struct.Struct('<IIIIB')


def parse(payload: bytes) -> dict:
    r = PacketReader(payload)
    return dict(version=r.u8(), kind=r.u8(), guid=r.u64(), loot_id=r.u64(), request=r.u32(),
                revision=r.u32())


def build(version, kind, request, guid=0, loot_id=0, status=STATUS_OK, eligible=0, state=0,
          view=0, revision=0, pending=PENDING_NONE, has_offer=0, money=0, rows=()) -> bytes:
    """rows: [(item entry, count)]; row ids are 1..n. Version 5 always hides the reroll button."""
    rows = list(rows)
    if len(rows) > MAX_ROWS or not 0 <= money <= 0xffffffff:
        raise ValueError('invalid personal loot')
    w = PacketWriter().raw(HEADER.pack(version, kind, status, eligible, state, guid, loot_id, view, 0,
                                       request, revision, pending, has_offer, 0, 0, 0, money, len(rows)))
    for row_id, (entry, count) in enumerate(rows, 1):
        w.raw(ROW.pack(row_id, entry, count, 0, 0))
    if version == 5:
        w.raw(struct.pack('<5BIB', 0, 1, 0, 0, 1, REROLL_PRICE, 0))
    return w.bytes()
