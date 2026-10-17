"""User-approved patch: let the GLX web SDK send its authenticated reads over plain http.

Root cause of the post-login "error 40001" (CONFIRMED from the client's own stdout):
  GLXWebComponent::Request Failed, web request failed.
  LG::CGameSession::HandleConsumedInfo: errCode:40001

After /auth/login, WebSession queues getconsumedinfo (action type 5). RecreateWeb binds
the Web component to (web-API URL, gluid, game_login_token), so the request goes through
GLXWebComponent::SendAuthenticatedRead (0x1007c61bc) -> FUN_1007cff70, which builds the
`Authorization: Bearer <token>` header. That builder refuses (returns 0, nothing is sent,
flag 0x119 -> "web request failed." -> GetErrorCode = 40000+1) unless ALL hold:
  * action is getconsumedinfo / getusercharacter(or)
  * request URL == bound URL, and the URL starts with "https://"   <-- fails: ours is http://
  * params["user"] == bound gluid, params["ggi"] == "51141"
  * token is 1..2048 chars of [A-Za-z0-9_-]
Our local web API is http://192.168.0.215:8080/... (no TLS), so only the scheme test fails.

This NOPs the single `cbnz w8, <return 0>` after memcmp(url, "https://", 8) at
vaddr 0x1007d03d4. Every other condition (URL equality, user, ggi, token charset) is kept.
Consequence: the bearer token travels in cleartext to YOUR LAN server only. Patches a COPY
(build/ipa); the original IPA is untouched.

Usage: python3 -I re/tools/patch_bearer_https.py
"""
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
BIN = ROOT / "build/ipa/Payload/ONHMClient.app/ONHMClient"
OFF = 0x7d03d4                      # file offset of vaddr 0x1007d03d4
ORIG = bytes.fromhex("880e0035")     # cbnz w8, 0x1007d05a4  (scheme != "https://" -> return 0)
PATCH = bytes.fromhex("1f2003d5")    # nop
# Context check: the memcmp(url,"https://") result is moved into w8 a few insns earlier.
CTX_OFF, CTX = 0x7d03bc, bytes.fromhex("e80300aa")   # mov x8, x0

data = bytearray(BIN.read_bytes())
if bytes(data[CTX_OFF:CTX_OFF + 4]) != CTX:
    raise SystemExit(f"unexpected context at 0x{CTX_OFF:x}: {data[CTX_OFF:CTX_OFF+4].hex()}")
cur = bytes(data[OFF:OFF + 4])
if cur == PATCH:
    print("already patched")
elif cur != ORIG:
    raise SystemExit(f"unexpected bytes at 0x{OFF:x}: {cur.hex()} (expected {ORIG.hex()})")
else:
    bak = ROOT / "build/backups/ONHMClient.prebearer"   # keep backups OUT of the .app bundle
    bak.parent.mkdir(parents=True, exist_ok=True)
    if not bak.exists():
        shutil.copy2(BIN, bak)
        print(f"backup -> {bak.name}")
    data[OFF:OFF + 4] = PATCH
    BIN.write_bytes(data)
    print(f"patched bearer https-only check @ 0x{OFF:x}: {cur.hex()} -> {PATCH.hex()} (nop)")
