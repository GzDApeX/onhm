"""Policy signer round-trip: sign with the local key, verify the way the client does."""
import base64
import subprocess
import tempfile
import unittest
from pathlib import Path

from ocserver.authpolicy import SIGNED_FIELD_ORDER, canonical_message, sign_policy, verify_policy

FIELDS = {
    "policy_schema": "1", "environment": "local",
    "min_version_code": "200202", "latest_version_code": "200202",
    "security_epoch": "1", "policy_issued_at": "1760000000", "policy_expires_at": "1790000000",
}


def have_openssl() -> bool:
    try:
        subprocess.run(["openssl", "version"], check=True, capture_output=True)
        return True
    except Exception:
        return False


@unittest.skipUnless(have_openssl(), "openssl CLI not available")
class PolicyTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.key = str(Path(self.tmp.name) / "k.pem")
        subprocess.run(["openssl", "ecparam", "-name", "prime256v1", "-genkey", "-noout",
                        "-out", self.key], check=True, capture_output=True)
        der = subprocess.run(["openssl", "ec", "-in", self.key, "-pubout", "-outform", "DER"],
                             check=True, capture_output=True).stdout
        self.spki_b64 = base64.b64encode(der).decode()

    def tearDown(self):
        self.tmp.cleanup()

    def test_canonical_message_order_and_separators(self):
        msg = canonical_message({**FIELDS, "package_name": "com.oc.v70best"}).decode()
        # exact bytes the client's verifier builds: "\n"-joined pairs, no trailing newline
        self.assertEqual(
            msg,
            "policy_schema=1\nenvironment=local\npackage_name=com.oc.v70best\n"
            "min_version_code=200202\nlatest_version_code=200202\nsecurity_epoch=1\n"
            "policy_issued_at=1760000000\npolicy_expires_at=1790000000")
        self.assertFalse(msg.endswith("\n"))
        self.assertEqual(msg.count("\n"), len(SIGNED_FIELD_ORDER) - 1)

    def test_sign_then_verify_ok(self):
        policy = sign_policy(self.key, FIELDS)
        self.assertEqual(policy["policy_sig_alg"], "ecdsa-p256-sha256")
        self.assertEqual(policy["policy_key_id"], "local-2026-01")
        self.assertTrue(verify_policy(self.spki_b64, policy))

    def test_tamper_breaks_verification(self):
        policy = sign_policy(self.key, FIELDS)
        policy["min_version_code"] = "999999"  # changed after signing
        self.assertFalse(verify_policy(self.spki_b64, policy))

    def test_wrong_key_fails(self):
        policy = sign_policy(self.key, FIELDS)
        other = str(Path(self.tmp.name) / "other.pem")
        subprocess.run(["openssl", "ecparam", "-name", "prime256v1", "-genkey", "-noout",
                        "-out", other], check=True, capture_output=True)
        other_der = subprocess.run(["openssl", "ec", "-in", other, "-pubout", "-outform", "DER"],
                                   check=True, capture_output=True).stdout
        self.assertFalse(verify_policy(base64.b64encode(other_der).decode(), policy))


if __name__ == "__main__":
    unittest.main()
