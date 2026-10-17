# Blockers and open problems

## 1. Reaching a local server: re-key approach chosen, partially built
Decision (2026-10-17): re-key a copy of the binary (option A). Evidence in FINDINGS.md §3.2. No config
file or plist key redirects the client; the production build only accepts four worldofchaos.is endpoint
sets, pins HTTPS trust, and verifies an ECDSA-signed startup policy. Re-keying rewrites the data each
check reads so the checks pass against keys/endpoints the owner controls — no check is disabled.

### 1a. Done
- `re/tools/make_local_keys.py` + `re/tools/patch_client.py` + `scripts/build_patched_app.sh`:
  replace whitelist entry 0's auth URL, API URL and world host, and the policy P-256 public key,
  in place (size-preserving, verified). See PATCHING.md.

### 1b. TLS anchor — RESOLVED (and mostly not needed)
The auth leg (NSURLSession) uses default system trust, so pointing the auth URL at `http://127.0.0.1`
needs no cert at all. The real pinning is OpenSSL `CSSLSocket` for the legacy `/ope/*` web API, whose
anchor is the embedded PEM block at file offset 16290518 (vaddr 0x100f892d6) loaded into an X509_STORE;
re-key it by replacing that PEM with a local CA if/when that web leg is needed. It is off the primary
login path. (FINDINGS §3.7.)

### 1c. Local auth + policy server — DONE (2026-10-17)
- **Policy:** fully reversed and reimplemented in `server/ocserver/authpolicy.py` (ECDSA-P256 over
  SHA256 of `key=value\n` lines, base64 DER signature), round-trip tested. Pairs with the key from
  `re/tools/make_local_keys.py`.
- **`/auth/login` reversed** (`EncodeAuthRequest` 0x100bf76bc, `ParseAuthResponse` 0x100bf79c8,
  dispatcher 0x100bf4c54): POST, `application/json; charset=utf-8`, body
  `{username,password,device_id,language}`; success response `{"status":"0","gluid":…,
  "game_login_token":…}` (token → world Logon). Full layout + evidence in PROTOCOL.md §3 / FINDINGS §3.8.
  Resolved the old [U]s: no https/scheme enforcement, and `environment=local`.
- **Policy transport reversed:** it is a **separate** `getserverinfo` leg, not on the /auth/login
  response (`<base>?action=getserverinfo&ggi=51141&ver=<v>` → `{"status":"0","list":{…policy…}}`,
  `ParsePolicyResponse` 0x100bf6c44).
- **Built:** `server/ocserver/authserver.py` serves both (stdlib http.server), signs the policy with
  `server/local_keys/policy_ec_private.pem`, persists the issued token so the world Logon accepts it.
  Wired into `__main__`/`run_server.sh` (bind 127.0.0.1:8080 by default, `--no-auth` / `--auth-port`).
  Tests in `server/tests/test_authserver.py` (service + real-HTTP + signature verify); full suite 27/27.
- **Note (RE tooling):** the REA Ghidra provider is installed but each call re-analyzes the whole
  20 MB image and hits the 330 s deadline, so this leg was done with radare2 + byte-level cfstring
  resolution. See FINDINGS §1 table.

## 2. REA Ghidra backend — INSTALLED but too slow for this binary
Done 2026-10-17: installed openjdk@21 (Homebrew) and Ghidra 12.1.4 to `~/tools/ghidra_12.1.4_PUBLIC`
(checksum verified; native arm64 decompiler built via `./gradlew buildNatives`), wired into REA.
**It now spawns** (confirmed in session 2: `open_binary(provider_id="ghidra")` succeeds). **But** every
`procedure_pseudo_code`/`procedure_assembly` call launches a *fresh* headless analyze-all of the full
20 MB Mach-O and exceeds REA's 330 s per-call deadline → `provider_timeout` ("Ghidra startup deadline
elapsed"); no analyzed project is cached between calls. So for THIS binary Ghidra via REA is not
usable per-call. **Workaround used:** radare2 + `read_bytes` for DYLD-chained cfstring resolution (all
of §3.8 was recovered this way). **To make Ghidra viable later:** pre-build and save a Ghidra project
(headless `analyzeHeadless … -import`) so REA opens an already-analyzed snapshot instead of re-running
auto-analysis, or raise the provider deadline. Until then radare2 remains the working path.

## 3. C2S `check` byte key
Formula confirmed; which string supplies the digit K is unknown. The server ignores the value, so this
only matters if a real server enforced it.

## 4. Game data
Item/creature/quest tables are probably in `ONHMAssets/tables.bin` (format unknown). Spawn points,
loot tables and quest scripts are server-side data and are likely **not** in the client; they will
have to be authored or reconstructed from client tables and world files.

## 5. Device testing
Unsigned IPA. Installing it needs your own signing (free Apple ID via Sideloadly/AltStore, or a paid
developer account). The iOS Simulator cannot run it (device-only arm64 build, not a simulator slice).
