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
strings. The APK's string tables have no language suffix (Chinese). Keep the iOS client's tables
as the source of truth and join the APK's server-only tables by id. Same column layouts
(items 119, spell_new 57, creature_proto 76, quests 168 columns), so the ids should line up.
Spot-check that before relying on them.

## Other assets
- Maps (`world_split`): the same set as iOS. No new zones.
- `UI.bin` 22.5 MB vs 20.0 MB and `icons.bin` 34.9 MB vs 23.9 MB: possibly more icons/UI, but not compared yet.
- `libgame.so`: 32-bit ARM, stripped. Less useful for reverse engineering than the iOS binary,
  which has symbols. It's the basis for a possible Android client later: it would need the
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
