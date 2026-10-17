"""Point the patched client at a different server IP.

  python3 -I re/tools/rebuild_for_ip.py 192.168.0.26

Source = the KNOWN-WORKING device build (build/backups/ONHMClient.192.168.0.215, sha256 prefix
298a473d36ebaa99). It already carries every patch the device needs: all 4 endpoint rows
re-keyed (b-, test-, cn2-, cn3- api/auth URLs + world IPs), the local policy pubkey, the
resource-check patch (0xbfa858..), the policy-gate patch (0x7faf4) and the bearer-https
patch (0x7d03d4). Rebuilding from the original + patch_spec.json alone would MISS the extra
rows and the resource patch, so don't do that.

Each NUL-terminated string containing the old IP is rewritten in place with the new IP. Any
192.168.0.x is <= 13 chars, so it always fits the original slot; the tail is NUL-padded.
Writes build/ipa/Payload/ONHMClient.app/ONHMClient. Then:
  python3 -I scripts/repackage_utf8.py ~/Downloads/testing-<ip>.ipa
and re-sign/install with Sideloadly.
"""
import hashlib
import ipaddress
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
REF = ROOT / "build/backups/ONHMClient.192.168.0.215"
REF_SHA_PREFIX = "298a473d36ebaa99"
OUT = ROOT / "build/ipa/Payload/ONHMClient.app/ONHMClient"
OLD_IP = b"192.168.0.215"


def retarget(data: bytes, new_ip: bytes) -> tuple[bytes, int]:
    buf = bytearray(data)
    n = 0
    for m in re.finditer(re.escape(OLD_IP), data):
        # whole C string around the hit
        start = data.rfind(b"\x00", 0, m.start()) + 1
        end = data.index(b"\x00", m.end())
        old = data[start:end]
        if new_ip == OLD_IP or OLD_IP not in buf[start:end]:
            continue
        new = old.replace(OLD_IP, new_ip)
        assert len(new) <= len(old)
        buf[start:end] = new + b"\x00" * (len(old) - len(new))
        n += 1
    return bytes(buf), n


def main(ip: str) -> None:
    ipaddress.IPv4Address(ip)
    new_ip = ip.encode()
    if len(new_ip) > len(OLD_IP):
        raise SystemExit("new IP longer than 13 chars does not fit the URL slots")
    ref = REF.read_bytes()
    sha = hashlib.sha256(ref).hexdigest()
    if not sha.startswith(REF_SHA_PREFIX):
        raise SystemExit(f"{REF} is not the known-working build (sha {sha[:16]})")
    out, n = retarget(ref, new_ip)
    if new_ip != OLD_IP and OLD_IP in out:
        raise SystemExit("old IP still present after retarget")
    OUT.write_bytes(out)
    print(f"rewrote {n} strings: {OLD_IP.decode()} -> {ip}; wrote {OUT.relative_to(ROOT)}")
    for m in re.finditer(rb"[ -~]*" + re.escape(new_ip) + rb"[ -~]*", out):
        print(f"  0x{m.start():06x}  {m.group().decode()}")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print(__doc__)
        raise SystemExit(2)
    main(sys.argv[1])
