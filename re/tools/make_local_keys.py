"""Generate the local keys + patch spec for a re-keyed client.

Produces, under <out_dir> (default server/local_keys/):
  policy_ec_private.pem   P-256 private key; the local auth server signs the startup
                          policy with it. KEEP LOCAL.
  policy_ec_spki.b64      124-char base64 SubjectPublicKeyInfo of the matching public
                          key; goes into the binary in place of the shipped policy key.
  patch_spec.json         ready for re/tools/patch_client.py (endpoint + policy key).

Endpoint strings replaced (whitelist entry 0 / public_b):
  https://b-auth.worldofchaos.is                                 -> --auth-url
  https://b-api.worldofchaos.is/ope/iphone_subscription_player.php-> --api-url
  18.167.142.163                                                 -> --world-host

The world port stays 7011 (matches the server default; it is a u64 in the table,
not a string, so it needs no patch).

Requires the `openssl` CLI. Does not touch the client binary; patch_client.py does.

Usage:
    python3 -I re/tools/make_local_keys.py \
        --world-host 127.0.0.1 --auth-url https://127.0.0.1:8443 \
        --api-url https://127.0.0.1:8443/ope/iphone_subscription_player.php \
        [--out-dir server/local_keys]
"""
import argparse
import json
import subprocess
from pathlib import Path

ORIG_AUTH = "https://b-auth.worldofchaos.is"
ORIG_API = "https://b-api.worldofchaos.is/ope/iphone_subscription_player.php"
ORIG_HOST = "18.167.142.163"
ORIG_POLICY_KEY = ("MFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAEYVF8O/jXdcoKWBXDGHeVmYdTQKrf"
                   "5MNBysebk3PAmHXmq5H+C+89RtgDdBo5NReeoxB+9GsXjGle3l/D3urKMQ==")


def sh(*args: str) -> bytes:
    return subprocess.run(args, check=True, capture_output=True).stdout


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--world-host", default="127.0.0.1")
    ap.add_argument("--auth-url", default="https://127.0.0.1:8443")
    ap.add_argument("--api-url", default="https://127.0.0.1:8443/ope/iphone_subscription_player.php")
    ap.add_argument("--out-dir", default="server/local_keys")
    args = ap.parse_args()

    for value, orig, name in [(args.auth_url, ORIG_AUTH, "auth-url"),
                              (args.api_url, ORIG_API, "api-url"),
                              (args.world_host, ORIG_HOST, "world-host")]:
        if len(value) > len(orig):
            raise SystemExit(f"--{name} {value!r} ({len(value)}B) exceeds original {len(orig)}B; "
                             f"use a shorter host/URL")

    out = Path(args.out_dir)
    out.mkdir(parents=True, exist_ok=True)
    key_pem = out / "policy_ec_private.pem"
    sh("openssl", "ecparam", "-name", "prime256v1", "-genkey", "-noout", "-out", str(key_pem))
    spki = sh("openssl", "ec", "-in", str(key_pem), "-pubout", "-outform", "DER")
    import base64
    spki_b64 = base64.b64encode(spki).decode()
    assert len(spki_b64) == len(ORIG_POLICY_KEY), f"unexpected SPKI length {len(spki_b64)}"
    (out / "policy_ec_spki.b64").write_text(spki_b64 + "\n")

    spec = {"patches": [
        {"name": "auth_url", "find": ORIG_AUTH, "replace": args.auth_url},
        {"name": "api_url", "find": ORIG_API, "replace": args.api_url},
        {"name": "world_host", "find": ORIG_HOST, "replace": args.world_host},
        {"name": "policy_pubkey", "find": ORIG_POLICY_KEY, "replace": spki_b64},
    ]}
    (out / "patch_spec.json").write_text(json.dumps(spec, indent=2) + "\n")
    print(f"wrote {key_pem}")
    print(f"wrote {out/'policy_ec_spki.b64'}")
    print(f"wrote {out/'patch_spec.json'}")


if __name__ == "__main__":
    main()
