# Task: Item Spawner "mod menu" for the local ONHM server

You are working in `/Users/krystiankisielewski/Documents/woc`. This is a **local, single-player
private server** for the user's own copy of the ONHM iOS client (a community rebuild of
Gameloft's *Order & Chaos Online*). The server is Python 3 stdlib only, in `server/`.

Build an **admin web page** that lists every item in the game with its real icon, name and
id, with search and filters, and a **Spawn** button that gives the item to the character that
is currently logged in from the iPhone.

> "Mod menu" here means a **browser page served by our own server**, not an overlay inside the
> iOS app. An in-client menu would mean modifying the app's gameswf/Flash UI and re-signing
> the binary. That is out of scope for this task.

---

## Hard rules (read first)

1. **Local only.** Bind every admin endpoint to `127.0.0.1` (or the Mac's LAN IP only if the
   user opts in via config). Never contact any third-party or production server
   (`*.worldofchaos.is` etc.).
2. **Never modify** `~/Downloads/ONHM-2.2.2-production-Full.ipa`, `build/ipa/**`, or anything
   under `re/bin/`. Read game assets from `build/ipa/Payload/ONHMClient.app/ONHMAssets/`
   **read-only**, and write extracted output only to a new folder (`server/data/catalog/`).
3. **Do not invent packet formats.** Every byte the server sends to the client must come from
   a reversed reader in the client binary, with its address in a comment. Mark facts
   **[C]** (confirmed from code/data), **[I]** (inferred) or **[U]** (unknown). If a field
   is unknown, send `0` and say so. Every client reader is bounds-checked, so a short or zeroed
   tail reads as 0. A wrong non-zero value can break things.
4. Keep the existing **42 tests** passing (`cd server && python3 -m unittest discover -s tests`),
   and add tests for everything new.
5. Match the existing code style: stdlib only, small modules, docstrings that cite client
   addresses.

---

## What already exists (verified)

| Thing | Where |
|---|---|
| World server (TCP 7011), one `WorldSession` per client | `server/ocserver/gameserver.py`, `session.py` |
| Live sessions | `WorldServer.sessions: set[WorldSession]`. Send with `session.send(opcode, payload)` |
| HTTP server (port 8080, threaded `http.server`) | `server/ocserver/authserver.py` (`make_handler`, `do_GET`/`do_POST`) |
| Packet builder/reader | `server/ocserver/protocol/packet.py` (`PacketWriter.u8/u16/u32/u64/f32/str16`) |
| Object create (opcode **0x0094**) for the hero | `server/ocserver/protocol/world.py::build_hero_object_create` |
| Player guid encoding | `protocol/character.py::wire_guid` (`0x20A << 32 | db_id`) |
| SQLite DB (`accounts`, `characters`) | `server/ocserver/db.py`, schema versioned by `PRAGMA user_version` |
| Ghidra project + headless scripts for decompiling client functions | `re/ghidra_proj`, `re/DecompileTargets.java`, `re/FindRefsDecompile.java` (Ghidra 12.1.4 at `~/tools/ghidra_12.1.4_PUBLIC`, `JAVA_HOME=/opt/homebrew/opt/openjdk@21`) |
| Function symbol list (C++ names intact) | `re/data/symbols_text.txt` |

Run the server: `cd server && python3 -m ocserver --config config.json --host 0.0.0.0`.
Logs go to `logs_server.out`. Per-connection packet captures go to `server/logs/captures/*.jsonl`.

---

## Game data: where items and icons live [C]

All under `build/ipa/Payload/ONHMClient.app/ONHMAssets/`:

### Archives: `tables.bin` and `icons.bin`
- These are ordinary ZIP files with one change: each **local file header magic is `GBMP`**
  instead of `PK\x03\x04`. The central directory is standard, so `zipfile.ZipFile(...).namelist()`
  and `getinfo()` work. `ZipFile.read()` fails with "Bad magic number".
- To read an entry, take `info.header_offset`, parse the name/extra lengths at
  `+26`/`+28` (little-endian u16), and the data starts at `header_offset + 30 + name_len +
  extra_len`. Then use `zlib.decompress(data, -15)` if `compress_type == 8`, otherwise use the
  raw bytes. (Working reference implementation: see the snippet at the end.)
- `icons.bin` has 4,225 entries. The **item icons are `ui/icons/item/*.png`** (2,322 files).

### Tables (`tables.bin` → `tables/*.tbl`, format "FTABLE")
Header (little-endian): `b"FTABLE"`, `u32 0`, `u16 16`, then 7 × u32 at byte offset 12:
`rows, cols, ids_offset, types_offset, data_offset, row_stride, string_pool_offset`.
- `ids` = `rows` × u32 at `ids_offset` (the row key, e.g. item id).
- `types` = ASCII string of length `cols` at `types_offset`, one char per column
  (`u` u32, `f` f32, `s` string ref, `k` = [U]).
- Rows are `row_stride` bytes each, starting at `data_offset`. The string pool starts at
  `string_pool_offset`.
- **[U] Column widths / string-ref encoding are not fully decoded.** For `map_info.tbl`,
  `stride = 88 = (cols + 1) × 4` (each row begins with its id). Its first `s` value was an
  offset into the file, and a later `s` value looked like `(u16 len | u16 offset) << …`
  packed. For `String_Item_en.tbl` (`types "us"`), `stride = 10`, so widths are **not**
  always 4. **Decode empirically and verify**: a correct decoder must turn the
  `String_Item_en.tbl` row for id `1` into `"Gold"`, and the next rows into
  `"Coarse Cloth Cape"`, `"Militia Mail"`, `"Militia Leg Mail"`, `"Soldier's Shield"`. Add those
  as unit tests.

Relevant tables:

| Table | rows | types | Use |
|---|---|---|---|
| `tables/items.tbl` | 8098 | `uuuk…s…` (118 cols, stride 478) | master item list; ids 3 … 517059 |
| `tables/String_Item_en.tbl` | 10039 | `us` | **id → English name** (other languages: `String_Item_<lang>.tbl`) |
| `tables/itemdisplayinfo.tbl` | 7930 | `uuussssuuu` | **id → icon**: one of its string columns is the icon file name, e.g. `icon_armor_chest_0001.png`; another is a model `.tga` |
| `tables/item_set.tbl`, `items_vip_ext.tbl` | — | — | optional extras |

Item ids are shared across these tables (both `items.tbl` and `itemdisplayinfo.tbl` start
`3, 6, 7, 8, 9 …` and end `517057, 517058, 517059`). Icon PNG names map to
`icons.bin` entries `ui/icons/item/<name>`. Expect some misses: log and count them, and show
a placeholder.

Which `items.tbl` columns hold quality, level, class and type is **[U]**. Expose the raw
columns in the catalog and label only what you can confirm (e.g. by matching known items).

---

## How the client creates an item [C]/[U]

`CGameSession::HandleObjectCreate` @ `0x100024140` (opcode **0x0094**) reads a **u64 guid**
and dispatches on its **high 32 bits**:
- `(hi & 0x12) == 0x12` → static object
- `(hi & 0x0A) == 0x0A` → unit (`0x20a` = player/hero, `0x40a` = creature)
- `hi == 0x802` → ethereal object
- **`hi == 4` → item**: `ItemStorage::CreateItemByPacket(hero+0x8900, packet)`, then sets
  `item->guid = guid`, then `ItemStorage::AddItemToSlot(item, *(int*)(item+0x20))`, then a
  hero refresh call (vtable +0x3b8).

**The item body layout is NOT reversed yet [U].** Reverse these first, before sending
anything:

| Function | Address |
|---|---|
| `ItemStorage::CreateItemByPacket` | `0x1001212e8` |
| `Item::LoadFromCreatePacket` | `0x10011c638` |
| `ItemStorage::AddItemToSlot` | `0x100120e94` |
| `ItemStorage::LoadFromCreatePacket` (bags) | `0x100121498` |
| Related S2C handlers: `HandleItemChangeSlot` `0x10004e0cc`, `HandleItemUpdateCount` `0x10004e860`, `HandleItemError` `0x10004e9b0` | |

Decompile them with the existing scripts, for example:

```
G=~/tools/ghidra_12.1.4_PUBLIC; export JAVA_HOME=/opt/homebrew/opt/openjdk@21
$G/support/analyzeHeadless re/ghidra_proj ONHM -process ONHMClient -noanalysis -readOnly \
  -scriptPath re -postScript DecompileTargets.java $PWD/re/data/dec_item.c 0x1001212e8 0x10011c638 0x100120e94
```

Write the reversed layout into `server/ocserver/protocol/item.py`, with a docstring like
`world.py::build_hero_object_create`: list each field, its width, the client offset it lands
in, and [C]/[I]/[U]. Key fields to find:
- **template/entry id**: must be the `items.tbl` id. Find which read feeds the item-template
  lookup (`DatabaseMgr::GetTable<…>`).
- **slot index**: lands at `item+0x20`. `AddItemToSlot` uses it, so pick a free bag slot.
- **stack count**
- anything that loops on a count (send it explicitly).

Item guids must have **hi = 4** (`(4 << 32) | serial`). Allocate serials server-side and keep
them unique per character.

Only sending 0x94 is a **client-side display**. For the item to survive relog, the server must
also persist it (see below) and re-send all items when the hero enters the world, right after
the hero's own 0x94 in `WorldSession.on_load_map_finish`.

---

## What to build

### 1. `server/ocserver/assets.py`: asset extraction
- `read_gbmp_zip_entry(path, name) -> bytes` (the GBMP reader above).
- `parse_ftable(blob) -> (types, rows)` with the verified string decoding.
- `build_item_catalog(assets_dir) -> list[dict]`: `{id, name, icon (png name or None),
  raw: {...}}` for every `items.tbl` row, joined with `String_Item_en` and `itemdisplayinfo`.
- CLI: `python3 -m ocserver.assets --assets <ONHMAssets dir> --out server/data/catalog/`
  writes `items.json` and extracts the item icons to `server/data/catalog/icons/<png>`.
  The step must be idempotent, and the output folder should be git-ignored.

### 2. Inventory persistence (`db.py`, schema v2 migration)
`items(guid INTEGER PRIMARY KEY, character_guid, entry_id, count, slot, created_at)`, plus
`add_item`, `list_items`, `next_free_slot`. Leave v1 data untouched.

### 3. Admin HTTP API + page
Serve this from the existing HTTP server **only when `cfg.admin_enabled`** (new config flag,
default `True` locally). Bind to `127.0.0.1` by default (`admin_bind_host`).
- `GET /admin/items` → the HTML page (single self-contained file; vanilla JS; no CDN).
- `GET /admin/api/items?q=&offset=&limit=` → paged catalog JSON.
- `GET /admin/icons/<name>.png` → the extracted icon (validate the name against the catalog;
  **no path traversal**).
- `GET /admin/api/online` → characters with a live world session.
- `POST /admin/api/spawn` `{"character": <db guid or name>, "item_id": int, "count": int}`
  → validate the id is in the catalog, persist the item, push 0x94 to the live session if
  online, and return `{ok, item_guid, slot}` or a clear error.

Page features: icon grid with name and id, search box, and filters by type/quality if those
columns are confirmed; otherwise filter by id range and icon-folder prefix (e.g. `icon_weapon_`,
`icon_armor_`, `icon_item_`). A count field and a Spawn button per item, a target-character
dropdown fed by `/online`, and a toast with the result.

Cross-thread note: HTTP handlers run on threads while the world server runs on asyncio.
Push packets with `loop.call_soon_threadsafe(...)`. Do not call `session.send` directly from
an HTTP thread.

### 4. Tests (`server/tests/test_item_spawner.py`)
- GBMP reader + FTABLE parser on small synthetic blobs, plus the known-names check above
  (skip if the assets dir is absent).
- Catalog join: ids, names and icons, and the count of missing icons.
- Item packet builder: exact byte layout per your reversed spec.
- API: spawn validates input, persists, returns 404 for unknown items and 409 for a full bag,
  and the icon route rejects `../`.
- End-to-end: a fake logged-in session receives exactly one 0x94 with `guid >> 32 == 4`.

---

## Acceptance criteria
1. `python3 -m ocserver.assets …` produces `items.json` with ~8,000 entries. Most have a name
   and an icon, and the miss counts are printed.
2. `http://127.0.0.1:8080/admin/items` shows the searchable icon grid.
3. With the iPhone logged in as a character, **Spawn** puts the item in the bag in-game, and
   it is still there after relog.
4. All tests pass. `docs/ITEM_PACKET.md` (or the `item.py` docstring) documents the reversed
   item layout with addresses and [C]/[I]/[U] tags.
5. Nothing outside `server/`, `docs/` and `re/data/` (new decompile outputs) was modified.

---

## Reference: GBMP entry reader (verified working)

```python
import struct, zipfile, zlib

def read_gbmp_zip_entry(path: str, name: str) -> bytes:
    z = zipfile.ZipFile(path)
    info = z.getinfo(name)
    with open(path, "rb") as f:
        f.seek(info.header_offset + 26)
        name_len, extra_len = struct.unpack("<HH", f.read(4))
        f.seek(info.header_offset + 30 + name_len + extra_len)
        data = f.read(info.compress_size)
    return zlib.decompress(data, -15) if info.compress_type == zipfile.ZIP_DEFLATED else data
```
