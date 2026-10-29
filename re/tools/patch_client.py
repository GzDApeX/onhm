"""Re-key the ONHMClient binary for LOCAL play, on a copy.

This does NOT disable any security check. It rewrites, in place, the data each
check reads so the checks pass against keys/endpoints you own:

  * endpoint strings of whitelist entry 0 (public_b): auth URL, API URL, world host
    -- the same cstrings onhm_ios_auth::ConfiguredLocalEndpoints uses, so the value
    the client connects to and the value IsSupportedEndpointSnapshot allows stay equal;
  * the embedded ECDSA P-256 policy public key (base64 SubjectPublicKeyInfo) that
    WebSession::AcceptIOSStartupPolicy verifies.

Each target is matched as an exact NUL-terminated C string (unique match required).
Replacements must be <= the original length; the tool writes replacement + NUL and
leaves the trailing original bytes untouched, so neighbouring strings are never moved.

Not handled here: the OpenSSL-pinned anchor (embedded PEM at vaddr 0x100f892d6). It is
NOT needed for login -- the /auth/login leg uses NSURLSession default trust and is
re-keyed to http://localhost, and the world leg is plain TCP. The anchor only guards
the legacy /ope/* web API over TLS; re-key that PEM separately if you ever need it
(see docs/FINDINGS.md / docs/PATCHING.md).

Usage:
    python3 -I re/tools/patch_client.py <in_binary> <patch_spec.json> <out_binary>

patch_spec.json: {"patches": [{"name": "...", "find": "...", "replace": "..."}, ...]}
The original IPA/binary is never modified; always pass a copy as <in_binary>.
"""
import json
import shutil
import sys
from pathlib import Path


def apply(in_path: str, spec_path: str, out_path: str) -> int:
    data = bytearray(Path(in_path).read_bytes())
    spec = json.loads(Path(spec_path).read_text())
    for p in spec["patches"]:
        find = p["find"].encode()
        repl = p["replace"].encode()
        if len(repl) > len(find):
            raise ValueError(f"{p['name']}: replacement {len(repl)}B longer than original {len(find)}B")
        needle = find + b"\x00"
        offsets, at = [], data.find(needle)
        while at >= 0:
            offsets.append(at)
            at = data.find(needle, at + 1)
        if not offsets:
            raise ValueError(f"{p['name']}: original string not found: {p['find']!r}")
        for off in offsets:
            data[off:off + len(repl) + 1] = repl + b"\x00"
        where = ", ".join(f"0x{o:06x}" for o in offsets)
        print(f"  {p['name']}: {p['find']!r} -> {p['replace']!r} at {where}")
    Path(out_path).write_bytes(data)
    print(f"wrote {out_path} ({len(data)} bytes)")
    return 0


if __name__ == "__main__":
    if len(sys.argv) != 4:
        print(__doc__)
        sys.exit(2)
    sys.exit(apply(*sys.argv[1:4]))
