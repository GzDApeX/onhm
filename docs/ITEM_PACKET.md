# Local item workshop

The browser admin page is served at `http://192.168.0.26:8090/admin/items` on the PC server
(`admin_bind_host:admin_port`).
It uses local extracted assets and no external services. The iOS app and its asset
archives are read-only. Implementation is Python stdlib plus vanilla browser JS.

## Setup

From the repository root:

```sh
cd server
python3 -m ocserver.assets --assets ../build/ipa/Payload/ONHMClient.app/ONHMAssets --out data/catalog
python3 -m unittest discover -s tests
python3 -m ocserver --config config.json --host 0.0.0.0
```

Restart an already-running server after code changes. Log into a character on the
phone, select that character in the page, choose a count, and press Spawn. Items
are saved before live delivery; offline API targets receive them on next login.
The dropdown lists characters that have completed map entry.

Configuration defaults:

```json
{
  "admin_enabled": true,
  "admin_bind_host": "127.0.0.1",
  "admin_port": 8080,
  "admin_catalog_dir": "data/catalog"
}
```

Catalog paths follow the existing server working-directory convention. With auth
and admin on the same loopback address/port, they share the HTTP listener. With
wildcard auth binding and both ports 8080, auth binds to the explicitly configured
`advertise_host` LAN address and admin gets its own loopback listener. If no LAN
address is configured, set `auth_bind_host` explicitly or choose another
`admin_port`. Admin routes return 404 on the auth-only listener. Wildcard/public
admin binds are rejected; a private IPv4 LAN address requires explicit config.
HTTP auth must be enabled to start these listeners. JSON POSTs require the same
origin when Origin is supplied, and a matching local Host header.

The API accepts integer DB character guids or character names (case insensitive).
The item count must be a positive u32; per-template stack limits remain unknown.
Malformed input returns 400, unknown item/character 404, a full bag 409, and an
unavailable world loop 503. Spawn returns `ok`, `item_guid`, `slot`, and
`delivered` (false means persisted for replay). HTTP threads schedule snapshots
and mutations on the world asyncio loop using `call_soon_threadsafe`; they never
write to a world transport directly. DB reservation uses BEGIN IMMEDIATE and a
unique character/slot constraint. Schema v2 retains all v1 account/character data.
A persisted monotonic serial makes item guids unique across all characters and
server restarts.

## Evidence and packet layout

[C] means confirmed in code/data; [I] inferred server policy; [U] unknown meaning.
New decompiles are in `re/data/dec_item*.c`. No client binary was modified.

[C] `CGameSession::HandleObjectCreate` at `0x100024140`, opcode `0x0094`, reads a
u64 guid and dispatches high word 4 to `ItemStorage::CreateItemByPacket` at
`0x1001212e8`. It sets the returned item's guid and calls `AddItemToSlot` at
`0x100120e94`, then refreshes the hero. Guid is `(4 << 32) | serial`.

[C] `Item::LoadFromCreatePacket` at `0x10011c638` consumes the following body.
All integers are little endian. Offsets exclude the leading 8-byte guid.

| Body offset | Width | Destination | Meaning/value |
|---|---|---|---|
| 0 | u32 | item+0x20 | [C] slot |
| 4 | u32 | item+0x50 | [C] name string ID from prototype column 3 |
| 8 | u32 | item+0x54 | [C] prefix string ID; zero = no prefix |
| 12 | u32 | item+0x24 | [C] template entry ID |
| 16 | u32 | +0x28 | [U] zero |
| 20,24,28 | u32 each | +0x2c,+0x30,+0x34 | [C] prototype columns 1,2,5; labels [U] |
| 32 | u32 | update field 3 | [C] stack count |
| 36,40,44,48 | u32 each | update fields 4..7 | [U] zero |
| 52 | u32 | +0xa4 | [U] zero |
| 56 | u32 | +0x58 | [C] following u32-pair count, explicitly zero |
| 60,64,68,72,76,80,84 | u32 each | +0xa8,+0xac,+0xb8,+0xb0,+0xbc,+0xb4,+0xc0 | [U] zero |

Total ObjectCreate payload is 96 bytes: guid plus 22 u32 fields. Count zero at
body offset 56 suppresses the variable pair loop. Unknown fields are explicitly
zero rather than relying on missing reads; missing reads can leave constructor
or register state unchanged.

[C] Entry lookup: `Item::GetProto` at `0x10011ccec` passes item+0x24 to the
ItemPrototype table. [C] Stack count: `HandleItemUpdateCount` at `0x10004e860`
updates field 3. [C] Name/prefix use: `GetNameWithPrefix` at `0x10011ca74`.
[C] `LoadFromItemProto` at `0x10011c4d8` gets the name from prototype+0xc
(column 3), and copies prototype+4,+8,+0x14 (columns 1,2,5) into item+0x2c,
+0x30,+0x34. The catalog and both live/replay packets use these confirmed sources.
[C] `GetIconName` at `0x10011c37c` uses the template entry ID for ItemDisplayInfo,
so the icon join remains by entry ID.

## Storage initialization and replay

[C] `IsBagSlot` at `0x100120aa8` identifies normal inventory slots 21..140 and
another inventory range 243..362. Equipment and bank slots are excluded by this
server's allocator. [I] The workshop grants 120 normal slots. Special inventory
categories, unlock progression, equipment actions and gameplay item consumption
are not modelled. Persistence records workshop spawns; arbitrary later client
inventory mutations are not implemented.

[C] `HandleGetItemStorage` at `0x10002b0ac` (opcode `0x0ac8`) reads the hero u64
guid then calls `ItemStorage::LoadFromCreatePacket` at `0x100121498`. That reader
cleans storage and reads four u32 fields into +0xef8,+0xefc,+0xf00,+0xf04, then a
u32 item count and that many `(guid, item body)` records. [C] Inventory-capacity
use of +0xef8 is confirmed by `FindFreeInventorySubSlot` at `0x100120dd0`.
[I] Initialization sends `(hero_guid,120,0,0,0,0)`, 28 bytes, before individual
0x94 item creates. Other capacity fields remain zero. This makes inventory slots
available despite the zeroed ItemStorage constructor at `0x1001206e4`.

On map entry, immediately after the hero's own ObjectCreate, persisted inventory
causes a storage initialization followed by one 0x94 per saved item. An empty
inventory is initialized when its first item is spawned. Initialization always
precedes item creates because its CleanStorage call would erase earlier items.
Map-entry replay and HTTP spawns run on the same event loop, preventing an item
from being emitted both by a concurrent spawn and by the map-entry snapshot.
The precise real-device acceptance of the initialization sequence still needs a
phone check; packet tests establish byte layout, not UI rendering.

## Asset decoding and results

[C] Archives have GBMP local headers and standard ZIP central directories. The
extractor verifies uncompressed length and CRC. [C] FTABLE uses four-byte `u`,
`k`, `f` fields and six-byte `s` fields: absolute u32 file offset, u16 byte length.
Some strings include trailing NUL. This accounts for strides 10, 48 and 478 in
the shipped name, display and item tables. The first five English names decode
as Gold, Coarse Cloth Cape, Militia Mail, Militia Leg Mail, Soldier's Shield.
`k` semantics are [U] and exposed as raw u32.

The supplied assets produce 8,098 rows, with 11 names missing under the confirmed
name-string-ID join and 638 icons missing. These are explicit fallbacks, not invented names
or images. All 118 raw item columns are retained with numeric labels. Confirmed rarity, required-level and class-mask filters are documented in
CHARACTER_EDITOR.md; the original ID/icon-prefix filters remain. The extractor is repeatable and `server/data/catalog/` is ignored.

## Verification

Run the full unittest suite from `server/`. Tests cover GBMP stored/deflated
entries, FTABLE reference bounds, known names, real catalog joins/miss counts,
exact packet bytes, v1 migration/reopen, concurrent allocation, full bags,
HTTP validation, disabled admin, icon traversal, origin/Host checks, world-loop
delivery and simulated relog replay.

Manual device check: spawn an item while logged in, observe its icon/count in the
bag, disconnect/relog, and verify that same item is present. A successful HTTP
response and transport write alone do not establish this last UI check.


## Armour display continuation

[C] `ReloadPlayerModel` @0x1001313e0 maps update bytes 0x98..0xb4 to the
appearance struct at +0x14..+0x30. `GenerateApperance` @0x100090a78 calls
`ChangeEqInBody` @0x10008fa48 with inventory types 1/3/5/6/7/8 and struct
positions +0x14/+0x18/+0x20/+0x24/+0x28/+0x2c. `GetEquipSlotByType`
@0x100121020 maps those types to slots 0/2/4/5/6/7. Thus:

| Equipment slot | Part | Update byte offset |
|---|---|---|
| 0 | Head | 0x98 |
| 2 | Shoulders | 0x9c |
| 4 | Chest | 0xa4 |
| 5 | Legs | 0xa8 |
| 6 | Boots | 0xac |
| 7 | Gloves | 0xb0 |

These entry IDs are now set by the shared `equip_block` used at login and live
0x315 equip updates. Existing weapon fields and all packet widths are preserved.
[U] The remaining 0xa0/0xb4 association to waist/back is not assigned. The former
slot-times-four hypothesis is rejected (it would place shoulders incorrectly).
The decompile is `re/data/dec_armour_parts.c`. Full armour/weapon blocks and
TCP equip persistence have regression tests. Actual rendering still needs a
phone check; use `.refreshgear` after equipping or relog to reload the block.
