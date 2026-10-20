"""Local HTTP auth endpoint for the re-keyed ONHM iOS client.

Serves the two NSURLSession legs reversed from the client (PROTOCOL.md §3, FINDINGS §3.8):

  POST /auth/login
      Request  body : {"username","password","device_id","language"}  (compact JSON, any key order)
                       Built by onhm_ios_auth::EncodeAuthRequest (0x100bf76bc).
      Success  body : {"status":"0","gluid":<acct>,"game_login_token":<tok>,"expires_in":<n>}
                       Parsed by onhm_ios_auth::ParseAuthResponse (0x100bf79c8). `gluid` → world
                       Logon field 1 (account), `game_login_token` → Logon field 2 (token).
      Failure  body : {"status":"502","reason":"INVALID_CREDENTIALS"}  (also "ACCOUNT_BANNED").

  GET  <anything>?action=getserverinfo&ggi=51141&ver=<version>
      Response body : {"status":"0","list":{ <policy fields as strings> }}
                       Parsed by onhm_ios_auth::ParsePolicyResponse (0x100bf6c44). `list` is a dict
                       copied into the client's policy map; the startup-policy verifier (0x100082488)
                       then reconstructs the canonical message and checks `policy_signature`.
                       The policy is signed by authpolicy.sign_policy with the local P-256 key.

Everything binds to localhost by default. Headers and verbs the client actually sends are matched
(POST, Content-Type: application/json; charset=utf-8, Accept: application/json), but a permissive
HTTP server does not need to enforce them, so we don't.

Stdlib only (http.server). The policy signer shells out to the `openssl` CLI (see authpolicy.py).
"""
import json
import logging
import secrets
import socket
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlparse, parse_qs

from . import authpolicy
from .admin import AdminRoutes, AdminService, validate_admin_host

log = logging.getLogger("ocserver.auth")


class LoggingHTTPServer(ThreadingHTTPServer):
    """Logs every accepted connection and its first bytes, so we can see whether a client
    speaks HTTP ('GET'/'POST') or TLS (first byte 0x16) and from which address."""
    allow_reuse_address = True

    def get_request(self):
        sock, addr = super().get_request()
        try:
            peek = sock.recv(16, socket.MSG_PEEK)
            kind = "TLS-ClientHello" if peek[:1] == b"\x16" else "plain/HTTP"
            log.info("TCP connect from %s:%s  [%s]  first16=%s", addr[0], addr[1], kind, peek.hex())
        except Exception as e:
            log.info("TCP connect from %s:%s  (peek failed: %s)", addr[0], addr[1], e)
        return sock, addr

# Keys of the /auth/login request body (cfstrings 0x100f7aec0/ee0/f00/f20). [C]
LOGIN_REQUEST_KEYS = ("username", "password", "device_id", "language")


class AuthService:
    """Request logic, independent of the HTTP transport so it is unit-testable."""

    def __init__(self, cfg, db, key_path: str | None = None):
        self.cfg = cfg
        self.db = db
        # Resolve the policy key relative to the server package root (…/server) if it is relative.
        kp = Path(key_path if key_path is not None else cfg.policy_private_key)
        if not kp.is_absolute():
            kp = Path(__file__).resolve().parent.parent / kp
        self.key_path = kp
        self._lock = threading.Lock()  # DB writes come from handler threads.

    # --- /auth/login -------------------------------------------------------------------------
    def login(self, body: bytes) -> tuple[int, dict]:
        try:
            req = json.loads(body.decode("utf-8"))
        except (ValueError, UnicodeDecodeError):
            return 400, {"status": "502", "reason": "INVALID_CREDENTIALS"}
        if not isinstance(req, dict):
            return 400, {"status": "502", "reason": "INVALID_CREDENTIALS"}

        username = str(req.get("username", "")).strip()
        password = str(req.get("password", ""))
        if not username or (not self.cfg.auth_accept_any_login and not password):
            return 200, {"status": "502", "reason": "INVALID_CREDENTIALS"}

        # gluid = the account id the world server keys on. For local single-player it is the username.
        gluid = username
        token = secrets.token_hex(32)
        with self._lock:
            self.db.upsert_account_token(gluid, token, self.cfg.default_account_level)
        log.info("auth login ok user=%r gluid=%r device_id=%r", username, gluid,
                 req.get("device_id"))
        return 200, {
            "status": "0",
            "gluid": gluid,
            "game_login_token": token,
            "expires_in": str(self.cfg.token_ttl_seconds),
        }

    # --- getserverinfo (startup policy) ------------------------------------------------------
    def policy_fields(self) -> dict:
        # CONFIRMED freshness rule in the verifier (@0x100081fc0, vs time()):
        #   expires - issued <= 900   AND   issued <= now+60   AND   expires >= now
        # So the policy must be SHORT-LIVED and issued ~now on the DEVICE's clock. We issue at the
        # server clock with a <=900s window; this REQUIRES the Mac's clock to match the phone's to
        # within ~a minute. policy_window_seconds must stay <= 900.
        now = int(time.time())
        window = min(int(self.cfg.policy_window_seconds), 900)
        issued = now - 10                     # a few seconds in the past for clock skew
        expires = issued + window
        return {
            "policy_schema": self.cfg.policy_schema,
            "environment": self.cfg.policy_environment,
            "min_version_code": self.cfg.policy_min_version_code,
            "latest_version_code": self.cfg.policy_latest_version_code,
            "security_epoch": self.cfg.policy_security_epoch,
            "policy_issued_at": str(issued),
            "policy_expires_at": str(expires),
        }

    def _policy_response(self) -> tuple[int, dict]:
        if not self.key_path.exists():
            log.warning("policy key %s missing; run re/tools/make_local_keys.py", self.key_path)
            return 200, {"status": "502", "reason": "POLICY_KEY_MISSING"}
        signed = authpolicy.sign_policy(str(self.key_path), self.policy_fields())
        # `list` is the string→string dict the client copies into its policy map. [C]
        return 200, {"status": "0", "list": {k: str(v) for k, v in signed.items()}}

    # Host the device dials for the world/lobby server.
    def _adv_host(self) -> str:
        return self.cfg.advertise_host or self.cfg.bind_host

    # --- XPlayerLib online-handshake web API (action=…) --------------------------------------
    # Two distinct consumers hit ?action=getserverinfo at the SAME URL:
    #   * the iOS-native policy leg (onhm_ios_auth, ver=2.2.2) wants list={policy fields}      [C]
    #   * the C++ SDK (XPlayerLib::GLXWebComponent::HandleGetServerInfo, ver=1.0.0) wants a
    #     server list in `list` (parsed as an object of key→string pairs).                     [C schema / U values]
    # We branch on ver so each gets the shape it parses.
    def getserverinfo(self, qs: dict | None = None) -> tuple[int, dict]:
        # NOTE: the GLX SDK (ver=1.0.0) and the iOS-native policy leg (ver=2.2.2) both hit this.
        # Device oracle (2026-10-17): returning a server-list for ver=1.0.0 REGRESSED the client
        # (it stopped probing the world). The policy dict is tolerated by BOTH legs, so return it
        # for every ver until a capture proves the SDK needs a different shape.
        return self._policy_response()

    def getserverlist(self, qs: dict) -> tuple[int, dict]:
        # HandleGetServerList: {status,msg,serverlist:[{datacenter,name}]}  (asString) [C schema]
        return 200, {"status": "0", "msg": "",
                     "serverlist": [{"datacenter": "local", "name": "Local"}]}

    def getworldsinfo(self, qs: dict) -> tuple[int, dict]:
        # HandleGetWorldsInfo: {status,msg,list:[{id,name,load_rate,multi_lang:[…]}]} [C schema]
        return 200, {"status": "0", "msg": "",
                     "list": [{"id": "1", "name": "Local", "load_rate": "0",
                               "multi_lang": [{"lang": "en", "name": "Local"}]}]}

    def getlobbyinfo(self, qs: dict) -> tuple[int, dict]:
        # HandleGetLobbyInfo: reads domain(str), port(str→atoi), token(str), status/msg/error [C schema].
        # domain+port is the world/lobby server the client then dials over TCP. port must be non-0
        # and domain non-empty ("lobbyIP empty or lobbyPort 0" guard).
        tok = secrets.token_hex(16)
        return 200, {
            "status": "0", "error": "0", "msg": "", "message": "",
            "domain": self._adv_host(),
            "port": str(self.cfg.game_port),
            "token": tok,
            "expire": str(int(time.time()) + self.cfg.token_ttl_seconds),
        }

    # --- Android 2.5.1 client: platform login (docs/ANDROID.md) -------------------------------
    # The repack auto-logs in: DlgLogin::Update (libgame 0x5d17bc) keeps a random `install_id` in
    # its local config and calls Game::SendUCGetLogin(install_id, install_id), which GETs
    # UC_HOST?action=<platform action>&ggi=<ggi>&code=<install_id>&sid=<install_id>
    # (GLXWebComponent::SendGetLogin 0xab45f0; the action comes from a per-platform table:
    # getlogin / getmiuilogin / get91login / getoppologin; this build sends getmiuilogin).   [C]
    # HandleGetLogin (0xac8440) reads status/msg/uid/access_token/osp_token/token_expired/
    # lobby_token (asString). WebSession::HandleUCGetLogin (0x5303d8) needs status "0" and a
    # non-empty access_token, then FinishAuthenticateUCsid sets the world Logon's account = uid
    # and token = access_token. token_expired is in minutes (x60; 0 -> 600 s).               [C]
    PLATFORM_LOGIN_ACTIONS = ("getlogin", "getmiuilogin", "get91login", "getoppologin")

    @staticmethod
    def android_account(code: str) -> str:
        """Stable account name for one Android install (install_id -> 'android_<id>')."""
        clean = "".join(ch for ch in code if ch.isalnum() or ch in "-_")[:48]
        return f"android_{clean}" if clean else ""

    def platform_login(self, qs: dict) -> tuple[int, dict]:
        action = qs.get("action", ["getmiuilogin"])[0]
        code = qs.get("code", [""])[0] or qs.get("sid", [""])[0]
        gluid = self.android_account(code)
        if not gluid:
            return 200, {"status": "502", "msg": "missing code", "action": action}
        token = secrets.token_hex(32)
        with self._lock:
            self.db.upsert_account_token(gluid, token, self.cfg.default_account_level)
        log.info("android login ok action=%s gluid=%r ggi=%s", action, gluid,
                 qs.get("ggi", [""])[0])
        return 200, {
            "status": "0", "msg": "", "action": action,
            "uid": gluid, "access_token": token, "osp_token": token, "lobby_token": token,
            "token_expired": str(max(1, self.cfg.token_ttl_seconds // 60)),
        }

    def verifytoken(self, qs: dict) -> tuple[int, dict]:
        return 200, {"status": "0", "msg": "", "error": "0"}

    # --- authenticated reads (Bearer) ----------------------------------------------------------
    # After /auth/login the client binds its web component to (url, gluid, game_login_token) and
    # sends getconsumedinfo / getusercharacter with `Authorization: Bearer <token>`.
    # GLXWebComponent::OnResponseReady (0x1007c5620) then REJECTS the body ("web request failed."
    # -> error 40001) unless: status == "0" (string), `action` is a string, `characters` is an
    # array, and either
    #   * getconsumedinfo (type 0xc): action == "getconsumedinfo", `slots` is an array, and
    #     character_slot_count/rune/gold/sub_expired/time/game_master_level/subscription_status
    #     are all strings;                                                                     [C]
    #   * otherwise: action == "getusercharacter" (or the typo "getusercharactor").            [C]
    # Field lists below are from HandleGetConsumedInfo@1007d4e98 / HandleGetUserCharactor@1007d3218
    # (every field isNull-guarded, read with asString). Dates are "YYYY-MM-DD HH:MM:SS"
    # (WebSession::ConvertTime@10007ca84).                                                     [C]
    # Field VALUES (what vserver/vstatus/room ids mean) are unverified [U].
    @staticmethod
    def _fmt_time(ts: int) -> str:
        return time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(ts))

    def _characters_for(self, qs: dict) -> list[dict]:
        user = qs.get("user", [""])[0]
        acct = self.db.get_account(user) if user else None
        if acct is None:
            return []
        out = []
        for c in self.db.list_characters(acct["id"]):
            created = self._fmt_time(c["created_at"])
            out.append({
                "id": str(c["guid"]), "cname": c["name"],
                "vserver": "1", "vsname": "Local", "vstatus": "0",           # [U]
                "creation": created, "time": created,
                "gold_amount": "0", "creation_room": "0", "last_login_room": "0",  # [U]
            })
        return out

    def getconsumedinfo(self, qs: dict) -> tuple[int, dict]:
        # HandleConsumedInfo: slot count is clamped to [3,5]; 5 - count slots are shown locked.
        # slots[] entries are {id,available,cost,credit}; slots[0].available == "3" (with rune<1)
        # turns on an ad banner, so avoid 3.                                                  [C]
        slots = [{"id": str(i), "available": "1", "cost": "0", "credit": "0"} for i in range(5)]
        return 200, {
            "status": "0", "msg": "", "action": "getconsumedinfo",
            "characters": self._characters_for(qs),
            "slots": slots,
            "character_slot_count": "5",
            "rune": "0", "gold": "0",
            "sub_expired": "2099-12-31 23:59:59",
            "time": self._fmt_time(int(time.time())),
            "game_master_level": "0",
            "subscription_status": "0",       # [U]
            "rmb_to_runes_rate": "1",
        }

    def getusercharacter(self, qs: dict) -> tuple[int, dict]:
        return 200, {"status": "0", "msg": "", "action": "getusercharacter",
                     "characters": self._characters_for(qs)}

    def web_api(self, action: str, qs: dict) -> tuple[int, dict]:
        """Dispatch an ?action=… web-API GET. Unknown actions get a benign status:0 so the
        SDK does not treat them as an error while we learn the real flow from the log."""
        handler = {
            "getserverinfo": self.getserverinfo,
            "getserverlist": self.getserverlist,
            "getworldsinfo": self.getworldsinfo,
            "getlobbyinfo": self.getlobbyinfo,
            "verifytoken": self.verifytoken,
            "refreshtoken": self.verifytoken,
            "getconsumedinfo": self.getconsumedinfo,
            "getusercharacter": self.getusercharacter,
            "getusercharactor": self.getusercharacter,
            **{a: self.platform_login for a in self.PLATFORM_LOGIN_ACTIONS},
        }.get(action)
        if handler is None:
            log.warning("web-api UNHANDLED action=%r qs=%s -> returning status:0 stub", action, qs)
            return 200, {"status": "0", "msg": ""}
        return handler(qs)


def make_handler(service: AuthService, admin=None):
    class AuthHandler(AdminRoutes, BaseHTTPRequestHandler):
        server_version = "ONHMLocalAuth/1.0"

        def _send_json(self, code: int, obj: dict):
            payload = json.dumps(obj, separators=(",", ":")).encode("utf-8")
            self.send_response(code)
            self.send_header("Content-Type", "application/json; charset=utf-8")
            self.send_header("Content-Length", str(len(payload)))
            self.end_headers()
            if self.command != "HEAD":
                self.wfile.write(payload)

        def do_POST(self):
            if self._admin_route(admin):
                return
            path = urlparse(self.path).path
            length = int(self.headers.get("Content-Length", 0) or 0)
            body = self.rfile.read(length) if length else b""
            log.info("HTTP POST %s from %s (%d bytes) body=%s", self.path,
                     self.address_string(), length, body[:200])
            if path == "/auth/login":
                code, obj = service.login(body)
                self._send_json(code, obj)
            else:
                log.warning("unhandled POST %s", path)
                self._send_json(404, {"status": "502", "reason": "NOT_FOUND"})

        def do_GET(self):
            if self._admin_route(admin):
                return
            parsed = urlparse(self.path)
            qs = parse_qs(parsed.query)
            action = qs.get("action", [""])[0]
            authz = self.headers.get("Authorization", "")
            log.info("HTTP GET path=%s action=%r query=%s from %s auth=%s",
                     parsed.path, action, parsed.query, self.address_string(),
                     f"{authz.split(' ', 1)[0]}(len={len(authz)})" if authz else "none")
            if action:
                code, obj = service.web_api(action, qs)
                log.info("web-api action=%r -> %d %s", action, code,
                         json.dumps(obj, separators=(",", ":"))[:300])
                self._send_json(code, obj)
            else:
                log.warning("unhandled GET (no action) %s", self.path)
                self._send_json(404, {"status": "502", "reason": "NOT_FOUND"})

        def log_message(self, fmt, *args):  # route through logging, not stderr
            log.info("%s - %s", self.address_string(), fmt % args)

    return AuthHandler


class AuthServer:
    """Threaded HTTP auth server that can run alongside the world server."""

    def __init__(self, cfg, db, key_path: str | None = None, world=None):
        self.cfg = cfg
        self.service = AuthService(cfg, db, key_path)
        host = cfg.auth_bind_host or cfg.bind_host
        self.admin_httpd = None
        self._admin_thread = None
        admin = AdminService(cfg, db, world) if cfg.admin_enabled and world is not None else None
        admin_host = validate_admin_host(cfg.admin_bind_host) if admin else None
        shared = admin is not None and host in (admin_host, 'localhost') and cfg.auth_port == cfg.admin_port
        if admin and not shared and cfg.auth_port == cfg.admin_port and host == '0.0.0.0':
            # Reserve loopback:8080 for admin; keep phone auth on the explicitly configured LAN IP.
            host = cfg.advertise_host
            if not host or host == admin_host:
                raise ValueError('set auth_bind_host to the Mac LAN IP or choose a separate admin_port')
            validate_admin_host(host)
        self.httpd = LoggingHTTPServer((host, cfg.auth_port), make_handler(self.service, admin if shared else None))
        if admin and not shared:
            try:
                self.admin_httpd = ThreadingHTTPServer((admin_host, cfg.admin_port), make_handler(self.service, admin))
            except Exception:
                self.httpd.server_close()
                raise
        self._thread: threading.Thread | None = None

    @property
    def address(self):
        return self.httpd.server_address  # (host, port) — port is real even if configured 0

    def start_background(self):
        self._thread = threading.Thread(target=self.httpd.serve_forever,
                                        name="auth-http", daemon=True)
        self._thread.start()
        if self.admin_httpd:
            self._admin_thread = threading.Thread(target=self.admin_httpd.serve_forever,
                                                   name="admin-http", daemon=True)
            self._admin_thread.start()
            log.info("admin on http://%s:%d/admin/items", *self.admin_httpd.server_address)
        host, port = self.address
        log.info("auth HTTP server on http://%s:%d  (POST /auth/login, GET ?action=getserverinfo)",
                 host, port)
        return self

    def stop(self):
        if self.admin_httpd:
            self.admin_httpd.shutdown()
            self.admin_httpd.server_close()
            if self._admin_thread:
                self._admin_thread.join(timeout=5)
        self.httpd.shutdown()
        self.httpd.server_close()
        if self._thread:
            self._thread.join(timeout=5)
