# Re-keying the client for local play

Goal: make **your own copy** of the client talk to **your** local server, without disabling any
check. Every signature/pin/whitelist check still runs; it just validates against keys and endpoints
you control. The original `.ipa` is never modified.

## What gets changed and why
| Site | Original | Patched to | Confirmed? |
|---|---|---|---|
| Whitelist entry 0 auth URL | `https://b-auth.worldofchaos.is` | your local auth URL | **Yes** (0xc9181b) |
| Whitelist entry 0 API URL | `…b-api…/iphone_subscription_player.php` | your local API URL | **Yes** (0xc9183a, 0xd0f792) |
| Whitelist entry 0 world host | `18.167.142.163` | `127.0.0.1` (or LAN IP) | **Yes** (0xc9187b) |
| World port | `7011` (u64 in table) | unchanged — server uses 7011 | n/a |
| Policy public key | shipped P-256 SPKI | your P-256 SPKI | **Yes** (0xc91d36) |
| **Pinned TLS anchor** | embedded anchor cert(s) | your local CA | **NOT located yet** — see docs/history/ISSUES_2026-10-17.md #1 |

All text patches are in place (replacement ≤ original, NUL-terminated), so the binary size and all
offsets are unchanged.

## Steps
```sh
# 1. Extract a working copy (original .ipa stays untouched)
unzip -q -o ~/Downloads/ONHM-2.2.2-production-Full.ipa -d build/ipa

# 2. Generate local keys + patch spec, then re-key the binary in build/ipa
#    (defaults: world 127.0.0.1, auth http://127.0.0.1:8080)
scripts/build_patched_app.sh build/ipa/Payload 127.0.0.1 \
    http://127.0.0.1:8080 http://127.0.0.1:8080/ope/iphone_subscription_player.php
```
This writes `server/local_keys/policy_ec_private.pem` (the auth server signs the startup policy with
it) and `policy_ec_spki.b64` (what went into the binary). Use a LAN IP instead of 127.0.0.1 for both
the world host and the auth URL if you run the server on a different machine from the device — keep the
auth URL ≤ 30 chars and the API URL ≤ 63 chars (the in-place patch cannot grow a string).

## TLS: no anchor patch needed for login
The `/auth/login` + policy legs use NSURLSession with **default system trust**, and the re-keyed URLs
are `http://` to localhost (ATS `NSAllowsLocalNetworking=true`), so **no certificate or anchor patch is
required** for login. The OpenSSL-pinned anchor (embedded PEM at vaddr 0x100f892d6) only guards the
legacy `/ope/*` web API over TLS, which is off the login path; re-key it (replace that PEM with a local
CA) only if you later need that leg over HTTPS. (FINDINGS §3.7.)

## Run the server, then sign and install
1. **Start the local server** (world TCP 7011 + HTTP auth 8080):
   ```sh
   scripts/run_server.sh                 # localhost only
   scripts/run_server.sh --host 0.0.0.0  # also reachable from a device on your LAN
   ```
   The auth server signs the startup policy with `server/local_keys/policy_ec_private.pem`, which must be
   the key whose public half was patched into the binary (same `build_patched_app.sh` run).
2. **Sign and install (you only):** the IPA is unsigned and has no provisioning profile. Re-sign the
   re-keyed `.app` with your own Apple ID / certificate and install via Xcode, Sideloadly or AltStore.
   The iOS Simulator cannot run it (device-only arm64 build). This step needs your developer
   credentials, so it is yours to do; the tools here stop at producing the re-keyed, unsigned `.app`.
