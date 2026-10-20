# Android APK 2.5.1 ("混沌与秩序70级2.5.1.apk"): what it gives us

Source: `~/Downloads/混沌与秩序70级2.5.1.apk` (3.2 GB, Chinese build, UC game SDK, app code wrapped by
the 360 Jiagu protector). The small data files are extracted to `../apk-2.5.1/` (outside the repo):
`assets/ocdata/{tables,conf,UI,string,icons,init,model_phy}.bin`, `oconf.bar`,
`world_split/complete_world_manifest.txt`, `lib/armeabi-v7a/libgame.so`.
Re-extract with `unzip <apk> 'assets/ocdata/*.bin' ...` into an empty folder.

## The big win: server-side tables the iOS client doesn't ship
`assets/ocdata/tables.bin` (same container and .tbl format as iOS; read it with
`ocserver.assets.parse_ftable` / `read_gbmp_zip_entry`) has 312 tables vs. 297 on iOS. The extra
ones are the server's own data, which we have been inferring ([I]) until now:

| Table | Rows | What it should replace |
|---|---|---|
| `loot`, `loot_feature`, `loot_feature_items`, `loot_display_filter` | 9262 / 1598 / 7539 / 1020 | loot.py's invented drops (money = level x 3..8, 35% one item) |
| `playercreateinfo` (+ `_items`, `_spells`, `_skills`, `_bars`) | 20 / 136 / 281 / 16 / 40 | inferred start position, base stats, starting gear, spells and action bars |
| `way_points` (+ `way_tracks`, stride not parsed yet) | 8721 | invented roaming: real creature patrol routes |
| `zone_creature`, `zone_object` | 81 / 13 | zone-wide creature/object rules |
| `creature_visibleifquest` | 77 | quest-phased creatures (only shown with a quest) |
| `creature_subname` | 668 | NPC titles under names |
| `scripts` (+ `map_hook_script`, stride not parsed yet) | 2172 | names of AI/event scripts (`enemy_ai.graphml`, ...); the script files themselves were not found yet |
| `item_prefix`, `prefixes_filter` | 4304 | random item prefixes |
| `spell_group`, `c_skills`, `config` | 139 / 19 / 2 | spell school groups, armour/weapon skills, `db_version` 2 |

`conf.bin` (15 MB) is a zip of 315 .tbl files plus `game_w.conf`; it looks like another copy of the
table set and needs a closer look.

**In use since 2026-10-20** (`server_tables.json`, `server/ocserver/server_tables.py`; column
meanings in docs/GAMEPLAY.md "Server tables from the APK"): loot, playercreateinfo (start kit and
level-1 stats), way_points (creature patrols; `way_tracks` and `map_hook_script` are simply empty),
creature_visibleifquest (quest phasing) and creature_subname (reference only). Ids were checked:
creature_proto rows are identical, item names and quest titles match (one renamed item).
Since 2026-10-20 also item_prefix + prefixes_filter (random item prefixes), zone_creature (rare
spawn chances) and spell_group (it names the bits of spell_new col 44..47, which fixed the talent
modifier masks). Useless here: c_skills (a bare list of 19 armour/weapon skill names; the client's
reader has no callers) and config (db_version 2, talent_version 6). zone_object is the gathering
work's. scripts lists AI script names whose files are not in the APK.

## Otherwise iOS data is the bigger set
For shared tables iOS 2.2.2 has slightly more rows (items 8098 vs 8007, spells 8274 vs 8160,
quests 1356 vs 1353, creature_spawns 17422 vs 17409), and iOS also has EventCalendar and Title
strings. The APK has every String_* table in all 12 languages plus an unsuffixed (Chinese) copy.
Keep the iOS client's tables
as the source of truth and join the APK's server-only tables by id. Same column layouts
(items 119, spell_new 57, creature_proto 76, quests 168 columns), so the ids should line up.
Spot-check that before relying on them.

## Other assets
- Maps (`world_split`): the same set as iOS. No new zones.
- `UI.bin`, `icons.bin`: compared in the third pass below (iOS is newer/better for both).
- `libgame.so`: 32-bit ARM. *Not* stripped of its dynamic symbols (37k exported C++ names, see the
  third pass). It's the basis for a possible Android client later: it would need the
  server address re-keyed in libgame.so plus dealing with the Jiagu-packed Java layer.

## Second pass (2026-10-19)
- **It's a private-server repack, and its server list is plain text.** `conf.bin` holds
  `game_w.conf` and `game.conf` (INI). `[network]` lists servers as `host:7011` (other people's
  servers, e.g. 43.160.235.219 and 43.142.135.93; never contact them) plus `LOCAL = localhost:7011`,
  and `game.conf` has `UC_HOST = http://<host>:16088/iphone_subscription_player.php`. Same world
  port and web API path as ours. So an **Android client could be pointed at our PC by editing
  those conf files** (repack conf.bin, re-sign the APK) instead of patching libgame.so. The
  Jiagu-protected Java layer and the UC SDK login still need checking. This is the most promising
  route to an Android build.
- `conf.bin` = the same 315 tables as tables.bin, plus the EventCalendar/Title string tables and the two conf files.
- AI/event scripts: **not shipped.** `scripts` names 2172 `.graphml` files, but neither
  tables.bin, conf.bin, init.bin, res.bin nor libgame.so contain them (server-side only).
- `res/res.bin` = about 9,900 .tga textures plus shaders and models (not compared with iOS yet).
- `icons.bin`: 506 icons iOS lacks (gem and "lotto" gem icons, creature avatars, VIP/gift heads,
  achievements). `UI.bin` is packed differently (IGM.swf/LGM.swf plus store/VIP/price-off images).
- `assets/ondev/{p,k}`: encrypted blobs (`OKDF` header), SDK or protector data. Ignored.

## Third pass (2026-10-20): everything else, compared with the iOS client

Short answer: **2.5.1 is not newer than our iOS client in anything that matters.** Its code
(`libgame.so`) is the original 2014 Chinese UC/9game build (hdyzx.cn web API, UC SDK login, file
dates up to 2014-05) and its data tables are a 2026 community snapshot that is a subset of ours.
The only things worth taking are the server-side tables (done, see above), the spell-tome prices,
the icons of 157 items/spells that are blank on iOS (patch kit below), and the confirmation that
the protocol and the navmesh are the same.

Tools: `scripts/apk_compare.py` (pack/entry/table diffs; reads GBMP/FBMP zips, deflate and LZMA)
and `scripts/apk_opcodes.py` (decodes libgame.so's packet tables). Full extract (3.2 GB) in
`../apk-2.5.1-full/` (`unzip <apk> 'assets/ocdata/*' 'lib/*' 'res/raw/*'` into an empty folder).
REA (the reverse-engineer-anything MCP) connected and identified libgame.so (ELF32 ARM, sha256
`5ce7b83c…0c9537`, section headers evidence `ev_5eef1d5d…`), but its Ghidra provider is unusable
on this Mac (`~/tools/ghidra_12.1.4_PUBLIC` has no `application.properties`/`analyzeHeadless`) and
Hopper is not installed, so the code comparison used objdump/nm/c++filt statically.

### Assets: what differs and what could be swapped into the iOS build
Run `python3 -I scripts/apk_compare.py packs <apk ocdata> <iOS ONHMAssets>` for the table below
(names compared case-insensitively: the iOS packs are lower-cased).

| Pack | Result | Worth swapping? |
|---|---|---|
| `sounds/sound.bin` (one 483 MB pack) vs iOS `sounds/*.bin` (61 packs) | identical: same 3,904 wav/mpc files, same CRCs | no |
| `model_phy.bin` | identical, plus 3 tiny 40-byte `.phy` iOS lacks | no |
| `res/model.bin` | same models; APK `.bdae` hold only `little_endian_not_quantized.bdae`, iOS ones add a `_64` variant for arm64. The extra 2,463 `.phy` are copies of model_phy.bin | **no** (32-bit only, would break arm64) |
| `res/res.bin` | APK = ETC1 textures only (`format.ini` = `etc`); iOS = universal pack (PVRTC in `texture/`, plus `_etc`, `_atc`, `_dds` copies). All 8,268 APK textures equal the iOS `texture_etc/` ones; 51 were re-encoded by the repacker as uncompressed (header format 277/274 instead of ETC1 310; `res.bin.bak` has the originals: chests, mechanical dungeon props, leaves, water), mostly at the iOS size; about 6 are 512 where iOS has 256 | no |
| `res/effects_max_fx.bin` | same effects; APK bdae again 32-bit only | no |
| `icons.bin` | iOS icons are 100x100, APK 50x50. 383 APK-only icons (`*_lotto` lottery frames, pet/gem lotto, festival gift bags, `vip_#`); 41 iOS-only (lv75 gems, eggs, lava coffers, dragon knight). **87 of the APK-only icons belong to items and spells whose icon is blank on iOS**, see "Blank icons" below | **yes**, patch kit below |
| `UI.bin` (IGM.swf, LGM.swf, store.swf) | APK IGM.swf 442 KB (2014-05), iOS 500 KB (rebuilt 2026-10). `scripts/swf_names.py` (exports, frame labels, instance and text-field names): iOS IGM has 119 names the APK lacks (graphics settings page, FPS/view range, DPS meter, reroll, Boss Drop List, World Boss Boost) and the APK only 10 older atlas exports and "Wi-Fi Only"; LGM differs by the login fields and Discord/QQ/KOOK buttons; store.swf identical | no, iOS is newer |
| `string.bin` | iOS is a superset (3,518 vs 3,423 UI keys; 0 APK-only). APK has no ar/tr | no |
| `init.bin` | shaders and splash screens only (repacker splash art, KR rating table) | no |
| `world_split/*` | same 37 maps, same entry lists, **navmesh tiles identical** on every map. Differences: terrain blend masks `.msk` and shadow maps `.shw` are **512x512 on Android vs 128x128 on iOS** (raw 8-bit, 256 KB vs 16 KB per tile); 3 `city/items/*.itm` tiles place more props (0x27/0x14/0x22 vs 0x25/0x0f/0x0a objects) | **no** without a binary patch: iOS `STerrainTile::LoadMSK()` @0x1000a57a4 only accepts 0x4000-byte (128x128) .msk files (the 256/512 branches are still there but gated) and skips anything else |

`python3 -I scripts/apk_compare.py worlds <apk world_split> <iOS world_split>` gives the per-map
counts. The pathing work (navmesh extracted from iOS packs) needs no change.

### Data: shared tables diffed by id
`python3 -I scripts/apk_compare.py tables <apk tables.bin> <iOS tables.bin> --show 10` (numbers
only; string columns differ by language and are skipped). Every shared table has the same layout.
iOS has more rows almost everywhere (they are the iOS community rebuild's additions, ids 400001+,
11407-11413, 12704 ...): items -91, spells -114, spell_effect -117, spell_creation -55 recipes,
itemdisplayinfo -95, creature_proto/appearance -3, creature_spawns -13, staticobject_spawns -10,
vendor items -59, quests -3, and the matching String_* rows. What 2.5.1 has that we don't:

- **Spell tomes have real prices.** Items 6800-7123 (class 0/9, 324 rows: "Fireball II" ...
  "Paralyzing Toxicity IV", the rank-up books) cost buy col 8 / sell col 9 = 100/33 copper at
  rank II up to 102900/34300 at level 64; the iOS rebuild set all of them to 1/0. If we sell
  tomes at trainers or vendors, the APK prices are the original economy.
- **Mount 512915** (dragon boat with `dragon_boat_purple.tga`), not in iOS mountprototype (iOS
  has 512914 `_lightblue` instead). The model is in both packs, but neither has a purple (or
  lightblue) texture, so both rows are community additions without art. Nothing to take.
- Small differences where iOS was edited: items col 21 = 0 in the APK for 63 PvP sets
  ("Merciless Combatant's ...", 1651-2901 on iOS: the rebuild's arena-rank requirement, cf. its
  `ERROR_ARENA_RANK_REQUIRED` string); items 6634/6635 col 5 = 0x7fffffff; four "Larger Ancestors'
  Package" quality 1 vs 5; quests 1202/1203/1208/1209 without the iOS reward item 400078 and
  1319-1322 rewarding 10213-10219 instead of 11407-11413; spell_new 10768-10775 col 6 = 0 (iOS 2..9);
  16 vendor rows count 1 vs 5; creaturedisplayinfo 24 rows col 1 = 23 vs 286.
- The `[U]` entries in docs/GAMEPLAY.md are packet fields; the APK data does not touch them, and
  the APK code reads the same packets with the same readers (no extra log strings naming them).

### Blank icons on iOS: patch kit (2026-10-20)
131 itemdisplayinfo rows (col 5) and 26 spell_new rows (col 10) have an **empty icon name on
iOS**, while the APK names one that only the APK's icons.bin has. They are the China event and
VIP items, all with ids 516xxx: VIP pets (Cool Kevin, UCsquirrel, Tinfrog, Mamegoma, Kylinbaby,
Whitebearbaby), VIP day/week/month cards, Dragon Boat festival zongzi and its ingredients, Duanwu
EXP box, summer speed/wisdom certificates, the horse whip/halter/saddle set, 34 "O&C knowledge
card"s, mid-autumn mooncakes and gift bags, Halloween and Christmas gift items; spells: VIP mounts
(Big Frog, Panda, Fire Kylin), Beast Nian, Brown Bear Spirit, Halloween Broom, zongzi buffs,
summer certificates, fashion outfits. They are reachable: 10 iOS vendor rows sell them, 11 quests
(500002-500012) reward them, 10 recipes make them and 80 rows of the APK `loot_feature_items`
(which the server now uses) can drop them.

`python3 -I scripts/apk_icon_patch.py <apk ocdata> <iOS ONHMAssets> <out>` builds patched copies
outside the bundle (built: `../apk-2.5.1-patch/icons/`): `tables.bin` with the 157 icon names
filled in (appended to each table's string pool; strings are u32 offset + u16 length, no NUL),
`icons.bin` with the 87 icons added under `ui/icons/item|spell/` (lower-cased, like every iOS
icon; the client lower-cases lookups, e.g. 237 iOS rows name `icon_junk_Hardalligator.png`) and
upscaled 50 -> 100 px with `sips`, and `ONHMAssetManifest.json` with the two files' new sizes and
sha256. Every other entry is byte-identical (CRC-checked), and both tables parse. The packs' local
file headers must say "GBMP" (not "PK\3\4") or the client stops at "资源准备失败" (resource
preparation failed); the tool now copies that magic over (first testing_v0.4 build, 2026-10-20).
Current kit: `../apk-2.5.1-patch/icons-gbmp/`. **Not yet
installed or checked in the client** (installing is the main session's job): replace
`ONHMAssets/tables.bin`, `ONHMAssets/icons.bin` and `ONHMAssetManifest.json`, then look at e.g.
`.spawn 516873` (zongzi) in the bag.

### Code: libgame.so vs the iOS binary
- **Same protocol.** `python3 -I scripts/apk_opcodes.py <libgame.so>` decodes
  `CGameSession::InitPacketHandlerTable` (0x56aa48): 299 S2C handlers, every one at the same
  opcode and with the same name as in `server/ocserver/protocol/opcodes.py`. The 12 iOS-only
  S2C opcodes are the rebuild's additions (AccountShop 0x71, ChatMute 0xaf0/0xaf1,
  TalentIndicatorState 0xaf2, RuntimeSample 0xb01/0xb03, PersonalLoot 0xb11, TalentPreset 0xb21,
  PongDiag/MapPongDiag) plus Pong/MapPong, which neither client puts in the table. C2S: 161 of our
  send functions carry the same opcode constant in the APK; `SendArenaReadyResponse` is
  `SendArenaEnterMapConfirmResp` there (same 0x0812). **An Android client built from this APK can
  talk to our server unchanged**, minus the rebuild-only features (personal loot window, talent
  presets, account shop, chat mute).
- Both clients know the same 123 data tables (`CTableCache<...>`), so the server-only tables
  (loot, way_points, playercreateinfo, ...) are also *client* table types in the original code;
  the client just never loads them.
- APK-only code: the UC SDK (`WebSession::*UC*`, `Game::GetUCAccessToken`, `DlgLogin::*UCsid`),
  Android glue (`CAndroidSocket`, `ABundle`, JNI), `CCheatParser` (splits a typed command; its
  table is filled at run time, no command list in the file). Web API calls still present:
  GetLobbyInfo, GetConsumedInfo, GetWorldsInfo, UnlockCharacterSlot, TransferCoins, UCGetServerInfo
  (beta/gold server), against `iphone_subscription_player.php` (`res/raw/data.txt`:
  live.hdyzx.cn / web.dev.hdyzx.cp.9game.cn). Same path our server answers.
- Features iOS lacks: none. The dialog classes are the same 169 on both sides except
  `DlgStoreCover` (APK) / `DlgPersonalLoot` (iOS). The 24 classes with no name at all in the iOS
  binary (`CWebShopFacade`, `LottoItemInfoSub`, `LootEleItem`, `QuestItemGroup`, `GladiatorInfo`,
  `MountDef`, ...) are UI helpers of dialogs both clients have (inlined on iOS), plus Android/UC
  glue and `CCheatParser`.
- Strings about the original server: none new beyond the above. The `scripts` table's
  `.graphml` AI files are not in the APK in any form.

### Worth doing next (in order)
1. **Android client**: the protocol check above removes the main risk; the remaining work is the
   conf.bin server list, the UC SDK login and the Jiagu layer (session "Android client from the
   2.5.1 APK").
2. **Spell-tome prices**: if tomes are sold anywhere, take items col 8/9 for 6800-7123 from the APK
   (server-side price override; the iOS client shows its own col 8, so this needs a client table
   patch or a server-side check that the client accepts).
3. **Install the blank-icon patch** (below): a client asset change only, built and checked.
4. Not worth it: 512x512 terrain masks (needs a patch of the 0x4000 size checks in
   `STerrainTile::LoadMSK()` @0x1000a57a4 and more texture memory), the 51 re-encoded textures.
Nothing else in the APK (sounds, models, UI, strings, navmesh) improves on the iOS assets.

## Android build (2026-10-20)
The APK now runs against our server as `../ipas/onhm-android-v0.1.apk`: see `docs/ANDROID.md`
(OnDev shell decrypted offline, UC SDK already stripped by the repack, conf.bin retargeted,
automatic per-install login via `getmiuilogin`, S2C opcodes identical to iOS 2.2.2).
