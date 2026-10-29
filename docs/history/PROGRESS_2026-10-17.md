# Progress

Last updated: 2026-10-17 (session 2)

## Milestones
| # | Milestone | State | Validation |
|---|---|---|---|
| 1 | Server starts and accepts a client connection | **Done (emulated client)** | `scripts/test.sh` (13 tests) + manual run on 127.0.0.1:7011. Real client: blocked (ISSUES #1) |
| 2 | Test account login | **WORKS on real device (web/auth leg)** | Real iPhone clears signed policy + POST /auth/login (200) against the local server. World TCP connect still blocked: getserverinfo returns no serverlist |
| 3 | Character selection and creation | **Partial (server-side, unverified)** | Create/list/select reversed + implemented + DB-backed; full chain green via headless client. Field *meanings* & real-client acceptance unverified |
| 4 | Enter world | **Partial (server-side, unverified)** | Reversed 0x4D/0x4F/0x56 + sequence, implemented; hero ObjectCreate 0x94 partially reversed, gated off (needs real-client captures) |
| 5 | Movement / sync | Not started | |
| 6 | NPCs and monsters | Not started | |
| 7 | Combat | Not started | |
| 8 | Inventory / equipment / loot | Not started | |
| 9 | Quests, shops, skills, progression | Not started | |
| 10 | Persistence, maps, dungeons | Not started | SQLite schema v1 exists (accounts, characters) |

No milestone has been tested against the real iOS client.

## Done this session
- Extracted IPA (code/config/tables), identified binary, engine, encryption state, signing state.
- Found and documented the endpoint whitelist, TLS pinning and signed policy (FINDINGS §3.2).
- Recovered framing, 247 S2C + ~166 C2S opcodes, Logon/LoginResp/CharacterList/Ping layouts.
- Built Python server skeleton with capture logging, SQLite, tests, scripts.
- Owner approved the re-key approach (ISSUES #1) and installing Ghidra (#2).
- Installed JDK 21 + Ghidra 12.1.4, built arm64 native decompiler, wired into REA (live next session).
- Built the re-key patch pipeline (keys + patch tool + build script) for the 3 confirmed sites;
  verified it rewrites a copy in place without changing size (PATCHING.md).

## Also done this session (continued, radare2)
- Reversed the TLS architecture: auth leg = NSURLSession/default-trust (so http://localhost works,
  no cert); pinning is OpenSSL CSSLSocket for the legacy /ope web API, anchor = embedded PEM at
  vaddr 0x100f892d6 (re-keyable), off the login path. (ISSUES #1b resolved.)
- Fully reversed the startup-policy signature (ECDSA-P256 / SHA256 / base64 DER, field order) and
  reimplemented + round-trip tested it in `server/ocserver/authpolicy.py`. (17 tests pass.)

## Done this session (session 2, radare2)
- Reversed the full `/auth/login` leg (request + response byte layout) and the separate
  `getserverinfo` startup-policy leg. Evidence + addresses in PROTOCOL.md §3 and FINDINGS §3.8.
  Resolved three prior [U]s: the JSON shapes, `environment=local`, and no https/scheme enforcement.
- Built `server/ocserver/authserver.py` (stdlib http.server): POST `/auth/login` → token, GET
  `?action=getserverinfo` → signed policy (via authpolicy.py + local_keys). Persists the issued token
  to the DB so the world Logon accepts it; made `db.Database` thread-safe for the asyncio+HTTP mix.
  Wired into `__main__`/`run_server.sh`. Added `server/tests/test_authserver.py`; suite now **27/27**.
- Confirmed the REA Ghidra provider spawns but times out per-call on this 20 MB binary (ISSUES #2).

## Next actions (in order)
1. **Re-key + sign the client against the local endpoints** and test the real iOS client end-to-end:
   `python3 -I re/tools/make_local_keys.py --auth-url http://127.0.0.1:8080 …`, then
   `scripts/build_patched_app.sh`; owner re-signs + installs (ISSUES #5). Verify /auth/login, policy,
   and world Logon with the real client. Watch for: the auth base URL length budget (must fit the
   shipped string), and whether the client appends `/auth/login` to a bare host vs a host+path base.
2. Reverse `Player::LoadFromCharacterListPacket`, `SendCreateCharacter`, `HandleCharacterCreate`.
3. Reverse select/enter-world chain: 0x43 → 0x44 → 0x4D → 0x4E → 0x4F/0x56.
4. (Optional) Pre-build a saved Ghidra project so REA's decompiler is usable without re-analysis.

## Session 3 (local build + headless client)
- Moved the project to a permanent folder (~/Documents/woc).
- Re-keyed and repackaged the full app to the Mac's LAN IP (192.168.0.215): build/ONHM-woc-patched.ipa.
  Server runs on all interfaces; login + signed policy verified over the LAN IP.
- Added server/headless_client.py: no-device end-to-end client (auth -> verify signed policy ->
  world Logon -> character list). Runs green against the live server. This is the local test path;
  the real iOS device build cannot run in the Simulator (Corellium is the only device emulator, paid).
- Next: reverse Player::LoadFromCharacterListPacket + character create/select/enter-world so the
  flow continues past the (currently empty) character list.

## Session 3 (cont.) — character layer
- Reversed char-list record shape (name + f32 + 11u32 + 2f32 + 19u32 + 6u32 VIP + 4u32),
  CreateCharacter request (str16 name,u8,u8,u16,u8x5), SelectCharacter (u64), and the
  CharacterLoginResp shape. See PROTOCOL.md §4 (addresses + [C]/[U] tags).
- Implemented in protocol/character.py + db.py (characters) + session.py handlers
  (0x47 create, 0x49 delete, 0x43 select, 0x4B list). Headless client now runs
  create -> list -> select green. Tests: 32/32.
- NOT verified against the real client; numeric field slot meanings are guesses [U].
- Next: reverse the world-entry chain (0x4D LoadMap, 0x4F EnterMapResp, 0x56 FirstPushToWorld,
  0x94 ObjectCreate) so the hero actually spawns.

## Session 3 (cont.) — world entry
- Reversed CharacterLoadMap 0x4D (u16 map + 3 f32 pos), EnterMapResp 0x4F (u64 guid+pos),
  FirstPushToWorld 0x56 (u8), and the ObjectCreate 0x94 layered shape (guid + LocatableObject
  + Unit; player trailing fields + guid type-encoding still unknown). PROTOCOL.md §4.
- protocol/world.py + session handlers: select -> 0x44 + 0x4D; LoadMapFinish(0x4E) -> 0x4F + 0x56;
  hero 0x94 gated behind cfg.send_hero_object (default off — don't send an unverified object to
  the real client). 36/36 tests pass.
- Packaged ~/Downloads/testing.ipa (app display name 'testing', keyed to 192.168.0.215).
- Login: server accepts ANY username/password (local single-player).

## Session 3 (cont.) — REAL DEVICE milestone (2026-10-17)
- Re-signed testing.ipa installed on a real iPhone (192.168.0.153). End-to-end over the LAN:
  signed startup policy ACCEPTED, then POST /auth/login -> 200 (auth ok). The login screen loads.
- Fixes that got us here: (1) policy canonical message is \n-joined, NO trailing newline
  (verifier @0x100082100); (2) policy validity window must be <=900s and ~now on the DEVICE
  clock (verifier @0x100081fc0: expires-issued<=900, issued<=now+60, expires>=now) — so the
  Mac clock must match the phone; (3) plain-http auth URL (no TLS/pinning on this leg).
- BLOCKER now: after auth the app needs a 'serverlist' in the getserverinfo response
  (keys: serverlist/datacenter/vserver/cname/vsname/vstatus/characters/host/port/lobbyDomain/
  lobbyPort @ 0x100cbd740 block). Ours returns only the policy -> app has no server -> 'request
  timed out error 40001'. Next: reverse the serverlist JSON structure and return one entry
  pointing at 192.168.0.215:7011.

## Session 3 (cont.) — fresh-install resource gate
- Real client now clears policy+auth+world-connect; after patching ALL 4 endpoint entries to
  192.168.0.215 it got past the 40001 world-connect timeout.
- New gate on a FRESH install: "缺少完整资源，请先安装完整基础包。不要卸载现有 App。" (missing complete
  resources / install full base package / don't uninstall). This is GameResMgr's resource-completeness
  check on the app's ../Documents/ container, NOT a packaging problem (all bundled assets verified
  byte-identical to the original IPA; app reads resources relative to the bundle, writes to ../Documents).
- The first install skipped unpacking (inherited a populated Documents from the prior app, same bundle id);
  deleting the app wiped it; the fresh install's unpack ("unpacking content") didn't complete the check.
- Binary HAS a local LZMA decoder (LzmaDecode @0x100011518) and res.bin.onhmlzma (~1GB) is bundled, so
  resources CAN unpack offline — no worldofchaos download needed (and must not be used).
- OPEN: reverse GameResMgr init / the completeness check (GameResMgr @0x1000e5528, GetSubFileList,
  OnlineSubState, "manifest_invalid" @0x100d08830) to make the fresh unpack complete offline, OR serve
  the resource set from the local server. OR preserve the Documents container (Sideloadly update, never delete).

## Session 3 (cont.) — resource gate SOLVED (offline)
- Root cause: .onhmlzma files are standard XZ wrapping ZIP packs. ONHMAssetManifest.json expects the
  DECOMPRESSED res/res.bin, res/model.bin, res/effects_max_fx.bin (sha256+bytes), but the IPA ships
  only the compressed .onhmlzma. This build doesn't self-unpack on a clean install -> "missing complete
  resources". (It made NO network requests for resources — purely a local presence check via CPackReader.)
- Fix (scripts/embed_resources.py): decompress .onhmlzma -> res.bin/model.bin in the bundle, drop the
  .onhmlzma, repackage. Verified the decompressed files MATCH the manifest sha256/bytes exactly.
  New ~/Downloads/testing.ipa is 2.4 GB. Fully offline; no worldofchaos.

## Session 3 (cont.) — cracking the resource gate (in progress)
- Traced the gate to ApplicationImpl::Update (0x1003c91b8) state machine. It calls GameResMgr::
  Init_Splash_Resource (0x1000e9d04) + Create_Res_Bin_Reader (0x1000e984c) at two sites
  (0x1003c9394/0x1003c93b0 and 0x1003c9490/0x1003c94a4); neither errors directly.
- Runtime read path CONFIRMED: Create_Res_Bin_Reader -> CPackReader -> createReadFile (0x1004c4380)
  -> CReadFile -> CFileSystem::open, i.e. res/res.bin is opened via the glitch FS relative to the
  app cwd (bundle ONHMAssets, set by chdir in ONHMPrepareNativeRuntime 0x100bfa734). So the
  decompressed res.bin embedded in the bundle IS readable at runtime.
- The "missing resources" check still fails with res.bin in the bundle AND makes NO network calls,
  so it checks a WRITABLE Documents marker/version, not res.bin presence. Global 0x100fda250 is set
  to 1 unconditionally (not the gate).
- Plan: Ghidra headless import (re/ghidra_proj/onhm) running now; then decompile ApplicationImpl::
  Update with re/decompile_targets.py to find the exact gate branch, NOP/invert it, repackage,
  reinstall. Runtime should then load res.bin from the bundle.
- Current ~/Downloads/testing.ipa already has res.bin/model.bin decompressed in the bundle (matches
  manifest sha256). re/bin/ONHMClient = clean unpatched analysis copy. Server still running.

## Session 3 (cont.) — resource gate cracked (the real check found)
- The fatal "missing resources" is ONHMPrepareNativeRuntime (0x100bfa734): it verifies 17 required
  files exist+nonzero under the bundle resource path (NSConstantArray @0x100f7ba70):
  UI.bin, string.bin, icons.bin, res/res.bin, res/effects_max_fx.bin, res/model.bin, tables.bin,
  init.bin, model_phy.bin, {Default,Custom,Efflib,gameswf}_effects.bdae/*.bdae, ui/Fontin.ttf,
  ui/FontJP.ttf, ui/arial.ttf, conf.bin.
  The shipped "Full" IPA has only res/res.bin.onhmlzma + res/model.bin.onhmlzma (compressed), so
  res/res.bin and res/model.bin are ABSENT -> check fails -> that's why it demands the "complete base package".
- Fix: embed decompressed res/res.bin + res/model.bin (sha256 matches ONHMAssetManifest.json). After
  that the device advanced from the error to the "unpacking content" screen (gate cleared), then froze
  there (no progress bar, no network) -> likely the unpack step still reads .onhmlzma which embed_resources
  had removed. scripts/embed_both.py now ships BOTH decompressed + .onhmlzma. testing.ipa = 3.4 GB.
- Ghidra headless is set up (re/ghidra_proj, re/DecompileTargets.java) and WORKS for clean decompiles.

## Session 3 (cont.) — the resource wall is an anti-fresh-install installer
- The fatal "缺少完整资源" comes from FUN_100bfb470 (async block dispatched by the GlitchGLView update
  method, caller @0x100bfb240). It: verifies ONHMAssetManifest.json's own sha256 == hardcoded
  cf_a40f029c... (ours matches), iterates all 269 manifest "files", sha256-verifies them, and COPIES
  them from the bundle (ONHMAssets) into Documents/ONHMAssetSets/ (copyItemAtPath_toPath), which the
  game then runs from (_assetDirectory -> ONHMPrepareNativeRuntime chdir).
- All 269 bundle files verified present + sha256-match; manifest own-hash matches. So the bundle is a
  valid complete base. The installer still fails on a FRESH install (Documents/ONHMAssetSets empty) ->
  "缺少完整资源 / don't uninstall the existing App" = deliberate: it provisions only as an update over an
  already-provisioned container, not from scratch.
- My NOP of ONHMPrepareNativeRuntime's 17-file check was the wrong/secondary gate; the real one is
  FUN_100bfb470. Patching it safely is hard (runtime depends on Documents/ONHMAssetSets being populated;
  it's a large async installer with many bail branches: cf_manifest_invalid, cf_storage_unavailable).
- NEXT: device console logs (Console.app filtered to the device / the app) would show the exact failing
  branch instantly. Else: deep-patch FUN_100bfb470 to force the copy on fresh install (risky, multi-iter).
