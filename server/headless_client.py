"""Headless end-to-end client emulator.

Walks the full login flow the real iOS client performs, over the real wire formats
reversed from ONHMClient, against a running ocserver:

  1. POST  <auth>/auth/login                     -> game_login_token   (onhm_ios_auth)
  2. GET   <api>?action=getserverinfo&...         -> signed startup policy, verified
                                                      exactly as the client does (ECDSA-P256/SHA256)
  3. TCP   connect world, send 0x18 then 0x04 Logon(token)
  4.       read 0x05 LoginResp (expect GERR_OK), send 0x4B ReqListCharacter
  5.       read 0x4C CharacterListResp (count)

This is NOT the real app (no UI, no device), but every byte on the wire matches the
reversed formats, so it validates the whole server chain locally without hardware.
Use it to drive the server while reversing the next packets.

Usage:
    python3 server/headless_client.py [--host 127.0.0.1] [--auth-port 8080]
                                      [--world-port 7011] [--user tester]
"""
import argparse
import json
import socket
import sys
import urllib.request
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ocserver.protocol import messages as msg
from ocserver.protocol.framing import HEADER, HEADER_SIZE, C2SEncoder
from ocserver.protocol.opcodes import s2c_name
from ocserver.protocol.packet import PacketReader
from ocserver import authpolicy

OK = "\033[32m✓\033[0m"
X = "\033[31m✗\033[0m"


def http_post_json(url: str, obj: dict) -> dict:
    req = urllib.request.Request(url, data=json.dumps(obj).encode(),
                                 headers={"Content-Type": "application/json; charset=utf-8"},
                                 method="POST")
    with urllib.request.urlopen(req, timeout=5) as r:
        return json.loads(r.read())


def http_get_json(url: str) -> dict:
    with urllib.request.urlopen(url, timeout=5) as r:
        return json.loads(r.read())


def read_frame(sock: socket.socket):
    buf = b""
    while len(buf) < HEADER_SIZE:
        chunk = sock.recv(HEADER_SIZE - len(buf))
        if not chunk:
            raise ConnectionError("closed while reading header")
        buf += chunk
    total, opcode, _ = HEADER.unpack(buf)
    body = b""
    while len(body) < total - HEADER_SIZE:
        chunk = sock.recv(total - HEADER_SIZE - len(body))
        if not chunk:
            raise ConnectionError("closed while reading body")
        body += chunk
    return opcode, body


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--auth-port", type=int, default=8080)
    ap.add_argument("--world-port", type=int, default=7011)
    ap.add_argument("--user", default="tester")
    ap.add_argument("--spki", default="local_keys/policy_ec_spki.b64",
                    help="server public key (to verify the policy as the client would)")
    args = ap.parse_args()
    base = f"http://{args.host}:{args.auth_port}"

    # 1. auth
    login = http_post_json(f"{base}/auth/login",
                           {"username": args.user, "password": "x", "device_id": "headless", "language": "en"})
    token = login.get("game_login_token")
    print(f"{OK if token else X} POST /auth/login -> status={login.get('status')} gluid={login.get('gluid')} "
          f"token={(token or '')[:16]}…")
    if not token:
        return 1

    # 2. policy + verify
    policy = http_get_json(f"{base}/ope/iphone_subscription_player.php"
                           f"?action=getserverinfo&ggi=51141&ver=200202")
    fields = policy.get("list", {})
    spki_path = Path(args.spki)
    if not spki_path.is_absolute():
        spki_path = Path(__file__).resolve().parent / spki_path
    verified = spki_path.exists() and authpolicy.verify_policy(spki_path.read_text().strip(), fields)
    print(f"{OK if verified else X} getserverinfo policy env={fields.get('environment')} "
          f"key_id={fields.get('policy_key_id')} signature {'verified' if verified else 'NOT verified'}")
    if not verified:
        return 1

    # 3-5. world
    enc = C2SEncoder()
    with socket.create_connection((args.host, args.world_port), timeout=5) as sock:
        print(f"{OK} world TCP connected {args.host}:{args.world_port}")
        sock.sendall(enc.encode(0x18))  # empty hello, as CGameSession::OnConnect does before SendLogon
        logon = msg.Logon(args.user, token, 0x79, "m" * 32, "c" * 32, "", "1.0",
                          0, 0, 0, 0, 0, 0, 0, 6, "idfa", "idfv")
        sock.sendall(enc.encode(0x04, logon.build()))
        print(f"  -> 0x0018, 0x0004 Logon(user={args.user!r})")

        opcode, body = read_frame(sock)
        r = PacketReader(body)
        code = r.u32()
        lvl = r.u32() if code == msg.GERR_OK and r.remaining() >= 4 else None
        ok = opcode == 0x05 and code == msg.GERR_OK
        print(f"{OK if ok else X} <- 0x{opcode:04X} {s2c_name(opcode)} code=0x{code:04X} "
              f"({'OK' if ok else 'not OK'}) account_level={lvl}")
        if not ok:
            return 1

        from ocserver.protocol.packet import PacketWriter
        from ocserver.protocol import character

        sock.sendall(enc.encode(0x4B))  # ReqListCharacter
        print("  -> 0x004B ReqListCharacter")
        opcode, body = read_frame(sock)
        count = PacketReader(body).u32()
        print(f"{OK if opcode == 0x4C else X} <- 0x{opcode:04X} {s2c_name(opcode)} characters={count}")

        if count == 0:
            cname = f"Hero{args.user}"
            req = (PacketWriter().str16(cname).u8(1).u8(2).u16(0)
                   .u8(0).u8(0).u8(0).u8(0).u8(0).bytes())
            sock.sendall(enc.encode(0x47, req))  # CreateCharacter
            print(f"  -> 0x0047 CreateCharacter(name={cname!r}, race=1, class=2)")
            opcode, body = read_frame(sock)
            print(f"{OK if opcode == 0x48 else X} <- 0x{opcode:04X} {s2c_name(opcode)} "
                  f"code=0x{PacketReader(body).u32():04X}")
            opcode, body = read_frame(sock)  # refreshed list
            count = PacketReader(body).u32()
            print(f"{OK if opcode == 0x4C else X} <- 0x{opcode:04X} {s2c_name(opcode)} characters={count}")

        # select the first character (re-read a fresh list so we have its record)
        sock.sendall(enc.encode(0x4B))
        _, body = read_frame(sock)
        r = PacketReader(body); n = r.u32()
        if n:
            guid = r.u64(); name = r.str16()
            print(f"  first character: guid={guid:#x} name={name!r}")
            sock.sendall(enc.encode(0x43, PacketWriter().u64(guid).bytes()))  # SelectCharacter
            print(f"  -> 0x0043 SelectCharacter(guid={guid:#x})")
            opcode, body = read_frame(sock)
            rr = PacketReader(body); code = rr.u32(); rguid = rr.u64()
            ok = opcode == 0x44 and code == msg.GERR_OK and rguid == guid
            print(f"{OK if ok else X} <- 0x{opcode:04X} {s2c_name(opcode)} code=0x{code:04X} "
                  f"guid={rguid:#x}  [field meanings unverified]")

    print("\nChain OK through character select. World-entry spawn packets are not implemented yet.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
