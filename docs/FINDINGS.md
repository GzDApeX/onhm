# Reverse-engineering findings

Target: `ONHM-2.2.2-production-Full.ipa` (sha256 `3ae4dbc5…4f9533`, 2.27 GB). The original
in `~/Downloads` is untouched. Work copies are in `ipa_extract/` (code, config and tables only;
sounds, `world_split/` and `res/` were not extracted).

Every item is tagged:
- **[C] confirmed**: read directly from the binary or files, with an address or path.
- **[I] inferred**: a reasoned guess from names, strings or call sites.
- **[U] unknown**: open question.

## 1. Tooling actually used

| Tool | Status | Used for |
|---|---|---|
| REA MCP (`rea-agents`) | Installed; `open_binary` worked (identified Mach-O arm64, sha256 `c97ca8d3…ad1a6b`) | Target identification |
| REA Ghidra provider | **Installed but unusable for this binary**: JDK 21 + Ghidra 12.1.4 wired in and the provider spawns, but every `procedure_*` call launches a *fresh* headless analyze-all of the 20 MB image and exceeds the 330 s per-call deadline (`provider_timeout`, "Ghidra startup deadline elapsed"). No project is cached between calls. Would need a pre-built/saved Ghidra project to be viable. | — |
| radare2 6.2.2 (+ r2dec) | Available; used for the /auth/login RE below (byte-level cfstring resolution of DYLD-chained pointers) | All disassembly |
| radare2 6.2.2 (+ r2dec) | Available | All disassembly below |
| otool, nm, c++filt, strings, plutil | Available | Headers, symbols, strings |
| Python 3.14, SQLite | Available | Tooling, server |
| .NET SDK, Frida, tshark | Not installed | — |

## 2. Package and binary

- [C] Bundle `ONHMClient.app`, id `org.onhm.client.publicb.mobile`, display name "ONHM 公网B",
  version 2.2.2 (200202), min iOS 15.0, arm64 only, OpenGL ES 2.
- [C] **No code signature, no `embedded.mobileprovision`, no Frameworks/ folder.** It must be
  signed by the user (for example a free Apple ID + Sideloadly/AltStore, or Xcode) before it installs.
- [C] `LC_ENCRYPTION_INFO_64 cryptid 0`: **not FairPlay-encrypted**, so static analysis is complete.
- [C] Single 20 MB Mach-O with **~34k text symbols, C++ names intact** (`nm | c++filt`). Engine is
  Gameloft's in-house stack: `glitch` (3D), `gameswf` (Flash UI), `vox` (audio), `XPlayerLib`
  (Gameloft online SDK), plus OpenSSL 3.5.9, gloox (XMPP), FreeType, jsoncpp.
- [C] This is **not** the 2011 Gameloft build. It is a recent community rebuild ("ONHM", OpenSSL 3.5.9,
  iOS 15 minimum, policy key id `local-2026-01`) with new `onhm_ios_auth::*` and `ONHM*` code.
- [C] Info.plist keys `ONHMBuildProfile`, `ONHMInternalDiagnostics`, `ONHMRecoveryCandidate`,
  `ONHMResourceVariant` are **never read by the binary** (0 occurrences). The profile is compiled in
  as `ONHM_IOS_PROFILE=production` (0x100e33de0).
- [C] Data files: `ONHMAssets/tables.bin` (15 MB), `string.bin`, `init.bin`, `UI.bin`, `icons.bin`,
  `model_phy.bin`, `res/*.onhmlzma`, `world_split/<zone>/…`. `conf.bin` is a ZIP containing
  `game.conf` (`Ver = 2.2.0`). Formats of the other `.bin` files: [U].

## 3. Network architecture

### 3.1 Two channels
1. **HTTPS auth/policy** via `NSURLSession` (`onhm_ios_auth::Start/Poll/StartPolicyOnly`,
   `ONHMIOSAuthDelegate`). Path `/auth/login` [C]. Request/response JSON keys seen as strings:
   `access_token`, `refresh_token`, `expiration_time`, `server_time`, `lobbytoken`, … [C strings, I usage].
2. **World server: plain TCP** via `CClientSocket` (BSD `recv`/`send`, no SSL object), port **7011** [C].

### 3.2 Endpoint whitelist (this is the main obstacle)
- [C] `onhm_ios_auth::IsSupportedEndpointSnapshot` (0x100bf67a8) accepts an endpoint snapshot only if
  environment is `public_b` or `public_c` **and** (auth URL, API URL, world host, port) exactly matches
  one of four entries in the table at 0x100f7a798:

  | Auth base | World host:port |
  |---|---|
  | `https://b-auth.worldofchaos.is` | 18.167.142.163:7011 |
  | `https://test-auth.worldofchaos.is` | 212.192.13.25:7011 |
  | `https://cn2-auth.worldofchaos.is` | 216.118.252.226:7011 |
  | `https://cn3-auth.worldofchaos.is` | 216.118.252.234:7011 |

- [C] `onhm_ios_auth::ConfiguredLocalEndpoints` (0x100bf671c) despite its name returns the
  **public_b production** entry, not a localhost entry.
- [C] HTTPS trust is pinned: imports `SecTrustSetAnchorCertificates` +
  `SecTrustSetAnchorCertificatesOnly` + `SecTrustEvaluateWithError`.
- [C] A signed startup policy is verified with an embedded ECDSA P-256 public key
  (`MFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAEYVF8…`, alg `ecdsa-p256-sha256`, key id `local-2026-01`)
  over fields `policy_schema=1`, `environment=…`, `package_name=com.oc.v70best`,
  `min_version_code`, `latest_version_code`, `security_epoch`, `policy_issued_at`, `policy_expires_at`
  (`WebSession::AcceptIOSStartupPolicy`).
- [I] `LocalConfig.cnfg`, `DlgLogin::PersistLocalServerPortConfig`, `DlgLogin::SetServerAddr`,
  `NSAllowsLocalNetworking` and the "Connect to the selected local game server" permission text
  suggest a manual server entry existed or exists in another build profile, but in this production
  binary the whitelist check gates it. Not yet traced: whether `LocalConfig.cnfg` can change the world
  host *without* passing the whitelist ([U], next RE task).

**Consequence:** with no binary changes, this client only talks to the four worldofchaos.is
endpoints. No configuration file or plist key was found that redirects it.

### 3.3 Packet framing (world TCP) [C]
See PROTOCOL.md §1. Header is 6 bytes `u16 total_len | u16 opcode | u16 check`, little-endian.
Payloads are not encrypted at this layer (raw `memcpy` into the circular send buffer).

### 3.4 Opcode tables [C]
- **S2C**: `CGameSession::InitPacketHandlerTable` (0x1000229d8) fills a 4356-entry table of
  member-function pointers at `this+0x6a8` (16 bytes each); `HandlePacket` (0x1000368d8) indexes it
  by opcode. Parsed into `re/data/opcodes_s2c.tsv`: **247 opcodes → named handlers**, plus 4
  handled in `CClientSocket::OnRead` (0x16, 0x22E, 0xAD1, 0xAD3).
- **C2S**: opcode immediates in 186 `Send*` functions → `re/data/opcodes_c2s.tsv` (166 resolved,
  20 not extracted by the heuristic, e.g. senders that build packets through helpers).
- Pattern [I]: request opcode = response opcode − 1 (Logon 0x04/0x05, CharLogin 0x43/0x44,
  CharList 0x4B/0x4C, Create 0x47/0x48).

### 3.5 Login sequence [C unless noted]
1. TCP connect → `CGameSession::OnConnect` → `SendLogon`:
   sends **0x18 (empty)** then **0x04 Logon** (layout in PROTOCOL.md).
2. Server → **0x05 LoginResp** `u32 code` (0x4001 = OK, then `u32 account_level`).
3. On OK the client sends 0x33 GetAccountGoldCount, 0x2D GetPriceOfRuneConsumptionList, 0x4B ReqListCharacter.
4. Server → **0x4C CharacterListResp** (`u32 count`, per char `u64 guid` + `Player::LoadFromCharacterListPacket`).
5. On receiving the list the client sends 0x70 RequestAccountShop(2,1,0).
6. Heartbeat: client 0x15 Ping `u32` → server 0x16 Pong echoes it. The client resets the socket if
   **no bytes arrive for 30 s** (`ReadData` sets deadline `now + 0x7530`).

### 3.6 Anti-tamper / telemetry fields the server will see [C]
Logon carries MD5 of MAC + checksum, physics CRC triple (`CPhysics::GetPhysicsCrc/GetCrcChunkIdx/GetChunkCrc`),
IDFA, IDFV. S2C opcodes `RuntimeSampleChallenge`, `MacChecksum`, `LocalModelPhyMD5` exist; these are
server-initiated, so a local server can simply not send them [I].

## 3.7 TLS and startup policy (reversed 2026-10-17, radare2)
- **Two TLS stacks.** `/auth/login` + policy use **NSURLSession** (`onhm_ios_auth`,
  `ONHMIOSAuthDelegate`); its challenge handler (0x100bf4124) does **default system trust, no custom
  pinning** — so a re-keyed auth URL of `http://127.0.0.1:PORT` needs no cert. The legacy `/ope/*` web
  API uses **OpenSSL `CSSLSocket`** with real pinning via `onhm::ios_tls::ConfigureClientConnection`
  (0x10084cff8): anchors are built from an `X509_STORE` filled from the **embedded PEM block at file
  offset 16290518 / vaddr 0x100f892d6**, and the verify callback calls `SecTrustSetAnchorCertificatesOnly`.
  This leg is off the primary login path. (Resolves old ISSUES #1b.)
- **Startup policy signature fully reversed** (verifier 0x100082488): ECDSA-P256 over
  `SHA256(message)` where `message` is the `key=value\n` lines in the order policy_schema, environment,
  package_name, min_version_code, latest_version_code, security_epoch, policy_issued_at,
  policy_expires_at. `policy_signature` is base64(DER sig) (base64 decoder 0x100082af8). Public key =
  base64 SPKI at 0x100c91d36 (the one the patch tool replaces). Reimplemented and round-trip tested in
  `server/ocserver/authpolicy.py`.
## 3.8 `/auth/login` + startup-policy transport (reversed 2026-10-17, radare2)
- **`/auth/login` fully reconstructed** (`EncodeAuthRequest` 0x100bf76bc, `ParseAuthResponse`
  0x100bf79c8, dispatcher 0x100bf4c54). POST, `Content-Type: application/json; charset=utf-8`,
  `Accept: application/json`, body = compact JSON `{username,password,device_id,language}`
  (NSDictionary→NSJSONSerialization, UTF-8). Response = JSON dict keyed on `status`:
  `"0"` + `gluid` + **`game_login_token`** (→ world Logon token) [+ `expires_in`]; `"502"` +
  `reason` (`INVALID_CREDENTIALS` / `ACCOUNT_BANNED` with a `ban` sub-object). Full byte layout and
  evidence addresses in PROTOCOL.md §3. No https/scheme check on this leg (only the whitelist gate,
  which the re-key satisfies) → `http://127.0.0.1` works.
- **Policy is a separate `getserverinfo` leg**, not on the /auth/login response:
  `<base>?action=getserverinfo&ggi=51141&ver=<version>`; `ParsePolicyResponse` (0x100bf6c44) reads
  `{status:"0", list:{<policy fields as string map>}}`. `list` is an NSDictionary of string→string.
- **`environment` value resolved: `local`** — confirmed by the embedded policy template @ 0x100c91c1f
  (`policy_schema=1\nenvironment=local\npackage_name=com.oc.v70best\n`), which also re-confirms the
  key id / alg / SPKI already in `authpolicy.py`.
- Implemented in `server/ocserver/authserver.py` (/auth/login + getserverinfo policy), tests added.

### Prior open items — now closed
- ~~exact `/auth/login` JSON~~ → §3.8 / PROTOCOL §3 [C].
- ~~`environment` value~~ → `local` [C].
- ~~https scheme enforcement on auth path~~ → none [C].

## 4. Not yet analysed
- `Player::LoadFromCharacterListPacket` layout (needed for Milestone 3).
- Character create/enter-world packets (0x47/0x48, 0x43/0x44, 0x4D, 0x4E, 0x56 PlayerFirstPushToWorld).
- Movement: the movement sender is outside `CGameSession::Send*` ([U] candidates in `Hero`/`Player`).
- `tables.bin` / `string.bin` formats (items, creatures, quests); server-side spawn data likely is **not**
  in the client at all ([I]).
- ~~HTTPS `/auth/login` request/response format and the signed-policy text format~~ → done, §3.8.
