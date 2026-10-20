"""re/tools/android: the conf.bin retargeting used by scripts/build_android.sh (docs/ANDROID.md)."""
import io
import sys
import unittest
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "re/tools/android"))
import retarget_conf  # noqa: E402

# Shape of the 2.5.1 APK's game.conf (server addresses replaced with documentation IPs).
GAME_CONF = """[network]
servercount = 2

server1name = Hong Kong
server1 = 203.0.113.1:7011

server2name = China
server2 = 203.0.113.2:7011

[Login]
Accout = 6

[Version]
UC_HOST = http://203.0.113.1:16088/iphone_subscription_player.php
Ver = 0.0.5
"""


class RetargetConfTests(unittest.TestCase):
    def test_single_server_and_web_api(self):
        out = retarget_conf.retarget(GAME_CONF, "192.168.0.26", 7011, 8080, "ONHM")
        self.assertIn("servercount = 1\nserver1name = ONHM\nserver1 = 192.168.0.26:7011", out)
        self.assertIn("UC_HOST = http://192.168.0.26:8080/iphone_subscription_player.php", out)
        self.assertNotIn("203.0.113", out)
        self.assertIn("[Login]\nAccout = 6", out)     # other sections untouched
        self.assertIn("Ver = 0.0.5", out)

    def test_platform_logins_dropped(self):
        conf = "[Platform]\nPlatformType=XM\n;code = abc\n;id = 1\ncode=def\nid=2\n[Language]\nMultiLang = 1\n"
        out = retarget_conf.retarget(conf, "10.0.0.5", 7011, 8080, "ONHM")
        self.assertIn("PlatformType=XM", out)
        self.assertNotIn("code", out)
        self.assertNotRegex(out, r"(?m)^;?\s*id\s*=")
        self.assertIn("MultiLang = 1", out)

    def test_zip_entries_kept(self):
        src, dst = io.BytesIO(), io.BytesIO()
        with zipfile.ZipFile(src, "w") as z:
            z.writestr("items.tbl", b"\x01\x02")
            z.writestr("game.conf", GAME_CONF)
        src.seek(0)
        retarget_conf.main(src, dst, "10.0.0.5")
        with zipfile.ZipFile(dst) as z:
            self.assertEqual(z.namelist(), ["items.tbl", "game.conf"])
            self.assertEqual(z.read("items.tbl"), b"\x01\x02")
            self.assertIn("server1 = 10.0.0.5:7011", z.read("game.conf").decode())


if __name__ == "__main__":
    unittest.main()
