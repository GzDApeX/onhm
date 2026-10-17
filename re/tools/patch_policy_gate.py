"""User-approved patch: force the login-time version/policy gate to pass.

WebSession::AcceptIOSStartupPolicy (0x10007f790) only proceeds to the world
connect when FUN_10007faf4(policyMap,"public_b",200202,1) == 2. Static analysis
shows our signed local policy satisfies every documented condition, yet the gate
rejects it at runtime (device shows error 40001 and never dials the world port).

This overwrites FUN_10007faf4's entry with `movz w0,#2 ; ret`, so the version
gate always reports "current/valid". Callers are AcceptIOSStartupPolicy,
IsLatestVersion and the auth URLSession delegate — all version checks, so
forcing "valid" is benign. Patches a COPY (build/ipa); the original IPA is
untouched.

Usage: python3 -I re/tools/patch_policy_gate.py
"""
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
BIN = ROOT / "build/ipa/Payload/ONHMClient.app/ONHMClient"
OFF = 0x7faf4                      # file offset of FUN_10007faf4 (vaddr 0x10007faf4)
# arm64, little-endian: movz w0,#2 (0x52800040) ; ret (0xd65f03c0)
PATCH = bytes.fromhex("40008052c0035fd6")
ORIG_PROLOGUE = bytes.fromhex("ffc302d1fc6f05a9")   # sub sp,...; stp x28,x27 — sanity check

data = bytearray(BIN.read_bytes())
cur = bytes(data[OFF:OFF + 8])
if cur == PATCH:
    print("already patched")
elif cur != ORIG_PROLOGUE:
    raise SystemExit(f"unexpected bytes at 0x{OFF:x}: {cur.hex()} (expected {ORIG_PROLOGUE.hex()})")
else:
    bak = ROOT / "build/backups/ONHMClient.prepatch"   # keep backups OUT of the .app bundle
    bak.parent.mkdir(parents=True, exist_ok=True)
    if not bak.exists():
        shutil.copy2(BIN, bak)
        print(f"backup -> {bak.name}")
    data[OFF:OFF + 8] = PATCH
    BIN.write_bytes(data)
    print(f"patched FUN_10007faf4 @ 0x{OFF:x}: {cur.hex()} -> {PATCH.hex()}  (movz w0,#2; ret)")
