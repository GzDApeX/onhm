# World-server protocol (ONHM client 2.2.2)

Tags: **[C]** confirmed from client code (address given), **[I]** inferred, **[U]** unknown.
All integers little-endian. `str16` = `u16 byte_len` + bytes, no terminator [C].
Full opcode lists: `re/data/opcodes_s2c.tsv`, `re/data/opcodes_c2s.tsv`, generated into
`server/ocserver/protocol/opcodes.py`.

## 1. Framing [C]

| Dir | Bytes 0-1 | Bytes 2-3 | Bytes 4-5 | Source |
|---|---|---|---|---|
| C→S | total_len (payload + 6) | opcode | check | `CClientSocket::_OutPacket` 0x10002ef44 |
| S→C | total_len (payload + 6, must be ≥ 6) | opcode | ignored by client | `CClientSocket::OnRead` 0x10002e7b0 |

`check = (prev_check + (opcode >> 1) + 8·K) & 0xFF`, kept per socket. K = `atol` of the last
character of a string reachable from the socket's session object (`this+0x2a8` → `+8`) [C formula,
U which string]. The server logs it and does not enforce it.

Transport: plain TCP, port 7011 [C]. Client disconnects after 30 s without receiving data [C].

## 2. Messages

### Connection / heartbeat
| Op | Dir | Name | Payload | Status |
|---|---|---|---|---|
| 0x0015 | C→S | Ping | `u32 client_ms` | [C] 0x10002f374 |
| 0x0016 | S→C | Pong | `u32 echo` (client: lag = now − echo) | [C] 0x10002ec7c |
| 0x022D | C→S | MapPing | 4 bytes | [C] size, [I] same as Ping |
| 0x022E | S→C | MapPong | `u32 echo` | [I] |
| 0x0018 | C→S | (hello) | empty, sent just before Logon | [C] 0x10001bddc |
| 0x0019 | S→C | HelloClient | `str16, u32, u8, u8` | [C] layout 0x10001da18, [U] meaning/timing |

### Login
**0x0004 C→S Logon** [C] `CGameSession::SendLogon` 0x10001bd58:

| # | Type | Field | Notes |
|---|---|---|---|
| 1 | str16 | account | [I] meaning |
| 2 | str16 | token | [I] HTTPS-issued token |
| 3 | u32 | protocol version | constant 0x79 |
| 4 | str16 | MD5(MAC) | `Game::GetMd5MacAddr` |
| 5 | str16 | MD5(MAC) checksum | `Game::GetMd5MacAddrChecksum` |
| 6 | str16 | ? | `CGameSession+0x678` |
| 7 | str16 | GLLive server version | `GetGLLiveServerVersion()` |
| 8 | u8 | ? | global |
| 9 | u32 | account level | global 0x100fd7218 (set by LoginResp) |
| 10 | u32 | ? | |
| 11 | u8 | ? | global 0x100f84d40 |
| 12-14 | u32 ×3 | physics CRC, chunk idx, chunk CRC | `CPhysics::*` |
| 15 | u32 | platform | constant 6 [I] iOS |
| 16 | str16 | IDFA | |
| 17 | str16 | IDFV | |

**0x0005 S→C LoginResp** [C] `HandleLoginResp` 0x10001dbf8: `u32 code`.
- `0x4001` OK → `u32 account_level`; client then sends 0x33, 0x2D, 0x4B.
- `0x4009` with resume-token window → credentials invalidated [C]; meaning "token expired" [I].
- `0x4012` → `DlgLogin::AbortInteractiveLoginWithError` [C].
- Other codes → `GetSafeErrorMessage` warning, return to login [C].

### Characters
| Op | Dir | Name | Payload | Status |
|---|---|---|---|---|
| 0x004B | C→S | ReqListCharacter | empty | [C] opcode, [I] empty |
| 0x004C | S→C | CharacterListResp | `u32 n; n × (u64 guid, <Player blob>)`; then if client flag: `u32 f; if f: u64 guid` | [C] 0x10001e504; Player blob [U] |
| 0x0047 | C→S | CreateCharacter | `(name, u8, u8, u16, u8 ×5)` from signature | [C] opcode, [U] order |
| 0x0048 | S→C | CharacterCreate | | [U] |
| 0x0049/0x004A | C↔S | Delete / resp | `(u64 guid, name)` | [U] |
| 0x0043 | C→S | SelectCharacter | `u64 guid` | [C] opcode, [I] payload |
| 0x0044 | S→C | CharacterLoginResp | | [U] |
| 0x004D | S→C | CharacterLoadMap | | [U] |
| 0x004E | C→S | LoadMapFinish | | [C] opcode |
| 0x004F | S→C | CharacterEnterMapResp | | [U] |
| 0x0056 | S→C | PlayerFirstPushToWorld | | [U] |

## 3. HTTPS auth + startup policy

Two separate TLS stacks (FINDINGS §3.7):
- **`/auth/login` and policy: NSURLSession** (`onhm_ios_auth::*`, delegate `ONHMIOSAuthDelegate`).
  The challenge handler (0x100bf4124) performs *default* system trust — **no custom pinning** — so
  re-keying to `http://127.0.0.1:PORT` (ATS `NSAllowsLocalNetworking=true`) avoids TLS entirely for
  this leg. [I] a scheme check in the auth path has not been ruled out.
- **Legacy `/ope/*` web API: OpenSSL `CSSLSocket`** with custom pinning
  (`onhm::ios_tls::ConfigureClientConnection`, 0x10084cff8). Anchors come from an `X509_STORE` the
  caller fills from the embedded PEM block at file offset 16290518 (vaddr 0x100f892d6); the verify
  callback converts the peer chain to `SecCertificate`s and calls `SecTrustSetAnchorCertificatesOnly`.
  Re-key by replacing that PEM with a local CA. This leg is **not** on the primary login path.

### Startup policy signature [C] (verifier at 0x100082488)
```
message   = "\n".join(f"{k}={v}" for k in ORDER)      # "\n" SEPARATOR, NO trailing newline (CONFIRMED @0x100082100)
ORDER     = policy_schema, environment, package_name,
            min_version_code, latest_version_code, security_epoch,
            policy_issued_at, policy_expires_at
pubkey    = d2i_PUBKEY(base64_decode(SPKI @ 0x100c91d36))   # the patched policy key
ok        = ECDSA_verify(SHA256(message), base64_decode(policy_signature), pubkey)
```
- `policy_signature` = base64(DER ECDSA-P256 sig); base64 decoder at 0x100082af8. [C]
- Constants: `package_name=com.oc.v70best`, `policy_key_id=local-2026-01`,
  `policy_sig_alg=ecdsa-p256-sha256`. [C]
- Implemented + round-trip tested in `server/ocserver/authpolicy.py` (signs with the key from
  `make_local_keys.py`). [I] exact `environment` value and empty-field handling need a real-client check.

### `/auth/login` request [C] (reversed 2026-10-17, Ghidra provider unavailable → radare2)

Built in `onhm_ios_auth::EncodeAuthRequest` (0x100bf76bc) + the request dispatcher
(0x100bf4c54 → `func.100bf5f0c`). All strings below are the exact cfstring/cstring literals.

- **URL**: `<auth_base>` + `"/auth/login"` [C] (path cstring @ 0x100d08489, appended at 0x100bf4d50).
- **Method**: `POST` [C] (`setHTTPMethod:` "POST" @ 0x100bf4d98, cfstr 0x100f7ade0).
- **Headers** [C]:
  - `Content-Type: application/json; charset=utf-8` (`setValue:forHTTPHeaderField:` @ 0x100bf4da8)
  - `Accept: application/json` (@ 0x100bf5f94 inside func.100bf5f0c)
- **Transport**: `NSMutableURLRequest` (`requestWithURL:cachePolicy:timeoutInterval:`) on NSURLSession.
  No `Authorization` header is set on this leg (the `Bearer`/`Authorization` strings belong to a
  different code block). Scheme is **not** enforced here — `AreRequestInputsValid` (0x100bf69f0) only
  length-checks the 4 inputs; the only endpoint gate is `IsSupportedEndpointSnapshot` (the whitelist),
  which the re-key satisfies. So `http://127.0.0.1:PORT` works. [C]
- **Body**: compact JSON object, serialized by `NSJSONSerialization dataWithJSONObject:options:0`
  from an `NSDictionary dictionaryWithObjects:forKeys:count:4` [C]:

  ```json
  {"username":"<u>","password":"<p>","device_id":"<d>","language":"<l>"}
  ```

  Keys are cfstrings `username`(0x100f7aec0), `password`(0xee0), `device_id`(0xf00),
  `language`(0xf20). Values are the 4 `std::string` args, UTF-8 (`initWithBytes:length:encoding:4`).
  Key **order is not guaranteed** (NSDictionary hash order) — parse by key. Input length caps
  (`func.100bf6a90`): username/password/device_id ≤ 0x1000, language ≤ 0x10. [C]

### `/auth/login` response [C] (`onhm_ios_auth::ParseAuthResponse` 0x100bf79c8)

Parsed as a JSON **dict** (`NSJSONSerialization`, `func.100bf7360`). Dispatch on top-level `status`:

- **Success — `"status":"0"`** [C]. Client then requires, as JSON strings:
  | Key | → `Result` field | Notes |
  |---|---|---|
  | `gluid` | account id (`Result+0x28`) | must be non-empty [C] |
  | `game_login_token` | **token** (`Result+0x40`) | 1..~0xffff bytes; **this is Logon field #2 "token"** [C] |
  | `expires_in` | (optional) | read if present [C] |
- **Error — `"status":"502"`** [C] with `reason`:
  - `"INVALID_CREDENTIALS"` [C]
  - `"ACCOUNT_BANNED"` [C] → also top-level `msg`, `start`, `end`, and nested
    `"ban": { "reason_code", "started_at", "expires_at", "permanent"(bool) }` [C].

Minimal success body the client accepts:
`{"status":"0","gluid":"<acct>","game_login_token":"<tok>"}`.

### Startup policy = **separate** `getserverinfo` leg [C] (not on the /auth/login response)

`onhm_ios_auth::Start` (Purpose=policy) / `StartPolicyOnly` build a request to
`<base>?action=getserverinfo&ggi=51141&ver=<version>` (query template cstring @ 0x100d084b5;
`ver` is PercentEncode(version), e.g. `2.2.2`). [C]

`ParsePolicyResponse` (0x100bf6c44) parses the JSON dict `{ "status", "list" }`:
- `status` must start with `'0'` [C].
- `list` is an **NSDictionary** (`isKindOfClass` checked) of **string→string** copied into the
  policy `std::map` [C]. It carries the policy fields the verifier (0x100082488) reads:
  `policy_schema, environment, package_name, min_version_code, latest_version_code, security_epoch,
  policy_issued_at, policy_expires_at, policy_key_id, policy_sig_alg, policy_signature` [C names].

Embedded policy template @ 0x100c91c1f **confirms** the §"Startup policy signature" constants:
`environment=local`, `package_name=com.oc.v70best`, key id `local-2026-01`,
alg `ecdsa-p256-sha256`, and the shipped SPKI. Resolves the old [U] on the `environment` value:
the template value is **`local`** (the EndpointSnapshot's separate `public_b`/`public_c` gate is
unrelated to the policy-message `environment`). [C]

Implemented in `server/ocserver/authserver.py` (POST `/auth/login` + GET `?action=getserverinfo`).
The earlier string list (access_token, refresh_token, lobbytoken, osptoken, …) belongs to the legacy
`/ope/*` web API, **not** this NSURLSession leg. [C]

## 4. Character messages (reversed session 3, radare2)

Shapes **[C]** from the client (de)serializers; numeric field *meanings* **[U]** — not yet
verified against the real client (no local parser for a character record). Implemented in
`server/ocserver/protocol/character.py`.

### 0x004C CharacterListResp [C shape] — HandleCharacterListResp 0x10001e504 + Player::LoadFromCharacterListPacket 0x100131f50
```
u32 count
count × ( u64 guid
          str16 name
          u32 ×11          # [C] fields 4 gender, 3 level, 5 race, 33 class, 6, 34-37, 79, then map
          f32 ×3           # [C] position x,y,z -> vt+0x68 setter (no f32 before block 1)
          u32 ×28          # [C] display fields, store order: e4 e8 98, 1 discarded,
                           #     9c a0 a4 a8 ac b0, 4 discarded, b4 b8 c0 c8 cc d0 d4 d8
                           #     64 68 6c 70 ec, flags (bit 0 clears 0x98)
                           #     (armour/weapon/decoration as in the 0x315 equip block)
          u32 ×6 )         # [C] VIP sub-block, Player::LoadFromVipInfoPacket 0x10013286c;
                           #     read whenever packet bytes remain, so records must be exact
u32 renameFlag             # client reads it only when an internal flag is set; 0 is always safe
```

### 0x0047 CreateCharacter (C→S) [C shape] — SendCreateCharacter 0x10001cd60
`str16 name, u8 race, u8 class, u16 ?, u8 ×5 appearance` (names from the C++ signature [I]).
Response **0x0048 CharacterCreate**: `u32 code` (success code value [U]; server uses 0x4001).

### 0x0043 SelectCharacter (C→S) [C] — SendSelectCharacter 0x10001cac0
`u64 guid`. Response **0x0044 CharacterLoginResp** — HandleCharacterLoginResp 0x10001e728,
shape `u32, u64, u32, u32, u32, str16, u64, str16, u32, u32, u32, str16` [C shape], field
meanings [U]: hands the client a map-server host/port + token to enter the world.

### 0x0045 LogoutCharacter / 0x0006 Logout (C→S) [C] — SendLogoutCharacter 0x10001c9bc, SendLogout 0x10001c8d0
Both `u64` (the function argument; [I] hero guid). Replies have **empty bodies** [C]:
**0x0046 CharacterLogoutResp** (HandleCharacterLogoutResp 0x10001fc18 resets client state and,
if Game+0x19d is set [I: logout pending], calls Game::SetLogoutCharacter 0x1000e40c0 → back to
character select) and **0x0007 LogoutResp** (HandleLogoutResp 0x10001fc6c → Game::SetLogout
0x1000e2e54, drops the reconnect manager). No success code is read. The server saves the hero's
map + last MoveInfo position on either request and on disconnect; select restores it when the
saved map is a map_info.tbl row. That the client re-requests 0x4B after 0x46 is [U] (not seen on device yet).

### 0x004E LoadMapFinish (C→S) [C opcode] — sent after the client loads the map.
The world-entry response chain (CharacterLoadMap 0x4D, EnterMapResp 0x4F, PlayerFirstPushToWorld
0x56, ObjectCreate 0x94 for the hero) is **not reversed yet** — this is where world entry stands.

## 5. World messages
### World (opcodes confirmed, payloads unknown)
Object create/update 0x94/0x96/0x9C/0x9E, combat 0x137/0x138 (C→S), spells 0x247 (C→S),
loot 0x300-0x301, items 0x313-0x31B, quests 0x443-0x44A, chat 0x420, gossip 0x516-0x519.
See the TSVs for the full list.
