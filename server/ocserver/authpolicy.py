"""Signed startup policy, matching the client's verifier.

Reversed from the verifier at 0x100082488 (inside the WebSession::InitSendUCGetADInfo
symbol region) and the policy cstring block at 0x100c91bc0:

  message   = "".join(f"{key}={value}\n" for key,value in FIELDS)   # canonical, fixed order
  digest    = SHA256(message)
  signature = ECDSA_verify(digest, DER_sig, EC_pubkey_from(SPKI))   # OpenSSL ECDSA_verify
  policy_signature field = base64(DER_sig)                          # base64 decoder at 0x100082af8
  EC_pubkey = d2i_PUBKEY(base64_decode(embedded SPKI @ 0x100c91d36))

FIELD ORDER (CONFIRMED from the append sequence + the embedded template
"policy_schema=1\\nenvironment=local\\npackage_name=com.oc.v70best\\n" and the
"<key>=" literals that follow):
  policy_schema, environment, package_name,
  min_version_code, latest_version_code, security_epoch,
  policy_issued_at, policy_expires_at

Other policy_* keys the response carries (policy_key_id, policy_sig_alg,
policy_signature) are read from the map but are NOT part of the signed message.
Expected constants: policy_key_id="local-2026-01", policy_sig_alg="ecdsa-p256-sha256",
package_name="com.oc.v70best".

[I] Whether policy_issued_at / policy_expires_at are included when empty, and the
exact environment value the client requires ("local" vs "public_b"), still need a
runtime check against the real client. The signer reproduces the confirmed layout.

Signing uses the `openssl` CLI (no third-party Python deps):
  openssl dgst -sha256 -sign key.pem   -> DER ECDSA signature over SHA256(message)
which is exactly what the client's ECDSA_verify over SHA256 expects.
"""
import base64
import os
import shutil
import subprocess
import tempfile
from pathlib import Path


def _openssl() -> str:
    """OpenSSL CLI: $ONHM_OPENSSL, else `openssl` on PATH, else Git for Windows' copy."""
    env = os.environ.get("ONHM_OPENSSL")
    if env:
        return env
    found = shutil.which("openssl")
    if found:
        return found
    for cand in (r"C:\Program Files\Git\usr\bin\openssl.exe",
                 r"C:\Program Files\OpenSSL-Win64\bin\openssl.exe"):
        if Path(cand).exists():
            return cand
    return "openssl"

SIGNED_FIELD_ORDER = [
    "policy_schema", "environment", "package_name",
    "min_version_code", "latest_version_code", "security_epoch",
    "policy_issued_at", "policy_expires_at",
]
PACKAGE_NAME = "com.oc.v70best"
KEY_ID = "local-2026-01"
SIG_ALG = "ecdsa-p256-sha256"


def canonical_message(fields: dict) -> bytes:
    # CONFIRMED from the verifier (0x100082100..): "\n" is a SEPARATOR between "key=value"
    # pairs, with NO trailing newline. The client builds exactly:
    #   policy_schema=1\nenvironment=local\npackage_name=com.oc.v70best\nmin_version_code=..\n
    #   latest_version_code=..\nsecurity_epoch=..\npolicy_issued_at=..\npolicy_expires_at=..
    return "\n".join(f"{k}={fields.get(k, '')}" for k in SIGNED_FIELD_ORDER).encode()


def sign_policy(private_key_pem: str, fields: dict) -> dict:
    """Return the full policy field map (signed fields + metadata + base64 DER signature)."""
    fields = {**fields, "package_name": PACKAGE_NAME}  # sign the value the client expects
    msg = canonical_message(fields)
    with tempfile.NamedTemporaryFile("wb", suffix=".bin", delete=False) as f:
        f.write(msg)
        msg_path = f.name
    try:
        der = subprocess.run(
            [_openssl(), "dgst", "-sha256", "-sign", private_key_pem, msg_path],
            check=True, capture_output=True).stdout
    finally:
        Path(msg_path).unlink(missing_ok=True)
    out = {k: str(fields.get(k, "")) for k in SIGNED_FIELD_ORDER}
    out.update({
        "package_name": PACKAGE_NAME,
        "policy_key_id": KEY_ID,
        "policy_sig_alg": SIG_ALG,
        "policy_signature": base64.b64encode(der).decode(),
    })
    return out


def verify_policy(spki_b64: str, fields: dict) -> bool:
    """Mirror the client's check (SHA256 + ECDSA_verify with base64(DER) sig). For tests."""
    der = base64.b64decode(fields["policy_signature"])
    spki_der = base64.b64decode(spki_b64)
    with tempfile.TemporaryDirectory() as d:
        dp = Path(d)
        (dp / "pub.der").write_bytes(spki_der)
        (dp / "msg.bin").write_bytes(canonical_message(fields))
        (dp / "sig.der").write_bytes(der)
        pub_pem = subprocess.run(
            [_openssl(), "pkey", "-pubin", "-inform", "DER", "-in", str(dp / "pub.der")],
            check=True, capture_output=True).stdout
        (dp / "pub.pem").write_bytes(pub_pem)
        res = subprocess.run(
            [_openssl(), "dgst", "-sha256", "-verify", str(dp / "pub.pem"),
             "-signature", str(dp / "sig.der"), str(dp / "msg.bin")],
            capture_output=True)
        return res.returncode == 0
