"""Auth endpoint tests: exercise /auth/login and the getserverinfo policy with the recovered
request/response shapes (PROTOCOL.md §3), both at the service layer and over real HTTP.

The success body the client's ParseAuthResponse (0x100bf79c8) requires is
{"status":"0","gluid":...,"game_login_token":...}; the policy leg's ParsePolicyResponse (0x100bf6c44)
requires {"status":"0","list":{...signed policy...}}. The signed policy is verified the way the
client's verifier (0x100082488) does, via authpolicy.verify_policy.
"""
import base64
import json
import subprocess
import tempfile
import unittest
import urllib.request
from pathlib import Path

from ocserver.authpolicy import SIGNED_FIELD_ORDER, verify_policy
from ocserver.authserver import AuthServer, AuthService
from ocserver.config import Config
from ocserver.db import Database


def have_openssl() -> bool:
    try:
        subprocess.run(["openssl", "version"], check=True, capture_output=True)
        return True
    except Exception:
        return False


class AuthServerTestBase(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.db = Database(":memory:")
        self.key = str(Path(self.tmp.name) / "policy.pem")
        self.spki_b64 = None
        if have_openssl():
            subprocess.run(["openssl", "ecparam", "-name", "prime256v1", "-genkey", "-noout",
                            "-out", self.key], check=True, capture_output=True)
            der = subprocess.run(["openssl", "ec", "-in", self.key, "-pubout", "-outform", "DER"],
                                 check=True, capture_output=True).stdout
            self.spki_b64 = base64.b64encode(der).decode()
        self.cfg = Config(policy_private_key=self.key, auth_port=0)

    def tearDown(self):
        self.db.close()
        self.tmp.cleanup()


class LoginServiceTests(AuthServerTestBase):
    def _login(self, **body):
        svc = AuthService(self.cfg, self.db, self.key)
        return svc.login(json.dumps(body).encode())

    def test_login_success_shape(self):
        # Full 4-key request body as EncodeAuthRequest builds it.
        code, obj = self._login(username="hero", password="pw",
                                device_id="DEV-123", language="en")
        self.assertEqual(code, 200)
        self.assertEqual(obj["status"], "0")
        self.assertEqual(obj["gluid"], "hero")
        self.assertTrue(obj["game_login_token"])
        self.assertIn("expires_in", obj)

    def test_login_key_order_independent(self):
        # NSDictionary→JSON order is not guaranteed; parsing must be by key.
        code, obj = self._login(language="fr", device_id="d", password="p", username="u")
        self.assertEqual(obj["status"], "0")
        self.assertEqual(obj["gluid"], "u")

    def test_login_persists_token_for_world_logon(self):
        _, obj = self._login(username="zed", password="x", device_id="d", language="en")
        row = self.db.get_account("zed")  # world Logon keys on gluid (= account name)
        self.assertIsNotNone(row)
        self.assertEqual(row["token"], obj["game_login_token"])  # strict-mode Logon would accept

    def test_empty_username_rejected(self):
        code, obj = self._login(username="", password="pw", device_id="d", language="en")
        self.assertEqual(obj["status"], "502")
        self.assertEqual(obj["reason"], "INVALID_CREDENTIALS")

    def test_malformed_body_rejected(self):
        svc = AuthService(self.cfg, self.db, self.key)
        code, obj = svc.login(b"not json")
        self.assertEqual(obj["status"], "502")
        self.assertEqual(obj["reason"], "INVALID_CREDENTIALS")

    def test_require_password_when_configured(self):
        self.cfg.auth_accept_any_login = False
        code, obj = self._login(username="u", password="", device_id="d", language="en")
        self.assertEqual(obj["status"], "502")


@unittest.skipUnless(have_openssl(), "openssl CLI not available")
class PolicyServiceTests(AuthServerTestBase):
    def test_getserverinfo_signed_policy(self):
        svc = AuthService(self.cfg, self.db, self.key)
        code, obj = svc.getserverinfo()
        self.assertEqual(code, 200)
        self.assertEqual(obj["status"], "0")
        policy = obj["list"]
        # all signed fields present + the metadata the verifier reads
        for k in SIGNED_FIELD_ORDER:
            self.assertIn(k, policy)
        self.assertEqual(policy["package_name"], "com.oc.v70best")
        self.assertEqual(policy["policy_sig_alg"], "ecdsa-p256-sha256")
        self.assertEqual(policy["environment"], "local")
        # signature verifies against the matching public key, the way the client checks it
        self.assertTrue(verify_policy(self.spki_b64, policy))

    def test_getserverinfo_missing_key(self):
        cfg = Config(policy_private_key=str(Path(self.tmp.name) / "absent.pem"), auth_port=0)
        code, obj = AuthService(cfg, self.db).getserverinfo()
        self.assertEqual(obj["status"], "502")


def client_accepts_authenticated(obj: dict, consumedinfo: bool) -> bool:
    """Mirror of GLXWebComponent::OnResponseReady (0x1007c5620) for a Bearer-authenticated read.
    A False here is exactly the "web request failed." -> error 40001 path on the device."""
    if not isinstance(obj, dict) or obj.get("status") != "0":
        return False
    if not isinstance(obj.get("action"), str) or not isinstance(obj.get("characters"), list):
        return False
    if consumedinfo:
        if obj["action"] != "getconsumedinfo" or not isinstance(obj.get("slots"), list):
            return False
        return all(isinstance(obj.get(k), str) for k in (
            "character_slot_count", "rune", "gold", "sub_expired", "time",
            "game_master_level", "subscription_status"))
    return obj["action"] in ("getusercharacter", "getusercharactor")


def all_leaf_values_are_strings(v) -> bool:
    # Every field is read with Json::Value::asString in the handlers.
    if isinstance(v, dict):
        return all(all_leaf_values_are_strings(x) for x in v.values())
    if isinstance(v, list):
        return all(all_leaf_values_are_strings(x) for x in v)
    return isinstance(v, str)


class AuthenticatedReadTests(AuthServerTestBase):
    def setUp(self):
        super().setUp()
        self.svc = AuthService(self.cfg, self.db, self.key)
        self.svc.login(json.dumps({"username": "test", "password": "test"}).encode())
        self.qs = {"action": ["getconsumedinfo"], "ggi": ["51141"], "user": ["test"]}

    def test_consumedinfo_passes_client_validator_empty_account(self):
        code, obj = self.svc.web_api("getconsumedinfo", self.qs)
        self.assertEqual(code, 200)
        self.assertTrue(client_accepts_authenticated(obj, consumedinfo=True))
        self.assertEqual(obj["characters"], [])
        self.assertTrue(all_leaf_values_are_strings(obj))
        self.assertRegex(obj["time"], r"^\d{4}-\d\d-\d\d \d\d:\d\d:\d\d$")

    def test_consumedinfo_lists_characters(self):
        acct = self.db.get_account("test")
        self.db.create_character(acct["id"], "Hero", 1, 1)
        code, obj = self.svc.web_api("getconsumedinfo", self.qs)
        self.assertTrue(client_accepts_authenticated(obj, consumedinfo=True))
        self.assertEqual([c["cname"] for c in obj["characters"]], ["Hero"])
        self.assertTrue(all_leaf_values_are_strings(obj))

    def test_usercharacter_passes_client_validator(self):
        for action in ("getusercharacter", "getusercharactor"):
            code, obj = self.svc.web_api(action, dict(self.qs, action=[action]))
            self.assertTrue(client_accepts_authenticated(obj, consumedinfo=False), action)

    def test_policy_shape_would_be_rejected(self):
        # Regression guard: the old reply (policy dict) is what produced 40001 on device.
        code, obj = self.svc.web_api("getserverinfo", {})
        self.assertFalse(client_accepts_authenticated(obj, consumedinfo=True))


class AndroidPlatformLoginTests(AuthServerTestBase):
    """Android 2.5.1: GET ?action=getmiuilogin&ggi=..&code=<install_id>&sid=<install_id>."""

    def setUp(self):
        super().setUp()
        self.svc = AuthService(self.cfg, self.db, self.key)
        self.qs = {"action": ["getmiuilogin"], "ggi": ["51141"],
                   "code": ["1760918400123456789"], "sid": ["1760918400123456789"]}

    def test_response_passes_handle_uc_get_login(self):
        code, obj = self.svc.web_api("getmiuilogin", self.qs)
        self.assertEqual(code, 200)
        self.assertEqual(obj["status"], "0")       # atoi(status) == 0
        self.assertTrue(obj["access_token"])        # empty access_token -> ReturnToLogin
        self.assertEqual(obj["uid"], "android_1760918400123456789")
        self.assertTrue(all_leaf_values_are_strings(obj))
        self.assertGreater(int(obj["token_expired"]), 0)

    def test_same_install_same_account_and_world_logon_token(self):
        _, first = self.svc.web_api("getmiuilogin", self.qs)
        _, second = self.svc.web_api("getmiuilogin", self.qs)
        self.assertEqual(first["uid"], second["uid"])
        acct = self.db.get_account(second["uid"])
        self.assertEqual(acct["token"], second["access_token"])  # Logon(uid, access_token) matches

    def test_every_platform_action_and_sid_fallback(self):
        for action in AuthService.PLATFORM_LOGIN_ACTIONS:
            _, obj = self.svc.web_api(action, {"action": [action], "sid": ["abc"]})
            self.assertEqual((obj["status"], obj["uid"]), ("0", "android_abc"), action)

    def test_missing_code_rejected_and_odd_chars_dropped(self):
        _, obj = self.svc.web_api("getmiuilogin", {"action": ["getmiuilogin"]})
        self.assertNotEqual(obj["status"], "0")
        self.assertEqual(AuthService.android_account("a b/c'd;"), "android_abcd")


class HttpEndToEndTests(AuthServerTestBase):
    def setUp(self):
        super().setUp()
        self.cfg.bind_host = "127.0.0.1"
        self.server = AuthServer(self.cfg, self.db, self.key).start_background()
        host, port = self.server.address
        self.base = f"http://{host}:{port}"

    def tearDown(self):
        self.server.stop()
        super().tearDown()

    def _post_json(self, path, obj):
        data = json.dumps(obj).encode()
        req = urllib.request.Request(self.base + path, data=data, method="POST",
                                     headers={"Content-Type": "application/json; charset=utf-8",
                                              "Accept": "application/json"})
        with urllib.request.urlopen(req, timeout=5) as r:
            return r.status, json.loads(r.read())

    def test_post_auth_login_over_http(self):
        status, obj = self._post_json("/auth/login",
                                      {"username": "net", "password": "p",
                                       "device_id": "d", "language": "en"})
        self.assertEqual(status, 200)
        self.assertEqual(obj["status"], "0")
        self.assertEqual(obj["gluid"], "net")
        self.assertTrue(obj["game_login_token"])

    @unittest.skipUnless(have_openssl(), "openssl CLI not available")
    def test_get_getserverinfo_over_http(self):
        with urllib.request.urlopen(
                self.base + "/?action=getserverinfo&ggi=51141&ver=2.2.2", timeout=5) as r:
            obj = json.loads(r.read())
        self.assertEqual(obj["status"], "0")
        self.assertTrue(verify_policy(self.spki_b64, obj["list"]))


if __name__ == "__main__":
    unittest.main()
