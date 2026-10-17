"""Message layouts recovered from ONHMClient 2.2.2 (sha256 c97ca8d3...ad1a6b).

Each layout notes its evidence. CONFIRMED = read directly from the client's
serializer/deserializer code. INFERRED = field meaning guessed from names,
strings or call sites; the byte layout may still be confirmed.
See PROTOCOL.md for the full table.
"""
from dataclasses import dataclass

from .packet import PacketReader, PacketWriter

# GErrorCode values seen in CGameSession::HandleLoginResp (0x10001dbf8).
GERR_OK = 0x4001             # CONFIRMED: success branch (reads account level, sends char list request)
GERR_TOKEN_EXPIRED = 0x4009  # CONFIRMED value; meaning INFERRED from "TOKEN_EXPIRED AUTH_REQUIRED" strings
GERR_LOGIN_ABORT = 0x4012    # CONFIRMED value; triggers DlgLogin::AbortInteractiveLoginWithError


# ---- client -> server -------------------------------------------------------

@dataclass
class Logon:
    """C2S 0x0004, CGameSession::SendLogon @ 0x10001bd58. Layout CONFIRMED.

    Sent right after an empty C2S 0x0018 on every successful connect
    (CGameSession::OnConnect -> SendLogon).
    """
    account: str            # 1st std::string argument (INFERRED: account / user id)
    token: str              # 2nd std::string argument (INFERRED: session token from HTTPS auth)
    proto_version: int      # constant 0x79 (121)
    mac_md5: str            # Game::GetMd5MacAddr
    mac_md5_checksum: str   # Game::GetMd5MacAddrChecksum
    str_678: str            # CGameSession+0x678 (meaning unknown)
    gllive_version: str     # GetGLLiveServerVersion()
    u8_a: int               # global byte (unknown)
    account_level: int      # global @0x100fd7218, the value LoginResp writes back
    u32_b: int              # unknown
    u8_c: int               # global byte @0x100f84d40 (unknown)
    physics_crc: int        # CPhysics::GetPhysicsCrc
    crc_chunk_idx: int      # CPhysics::GetCrcChunkIdx
    chunk_crc: int          # CPhysics::GetChunkCrc
    platform: int           # constant 6 (INFERRED: iOS platform id)
    idfa: str
    idfv: str

    @classmethod
    def parse(cls, data: bytes) -> "Logon":
        r = PacketReader(data)
        return cls(r.str16(), r.str16(), r.u32(), r.str16(), r.str16(), r.str16(), r.str16(),
                   r.u8(), r.u32(), r.u32(), r.u8(), r.u32(), r.u32(), r.u32(), r.u32(),
                   r.str16(), r.str16())

    def build(self) -> bytes:
        return (PacketWriter().str16(self.account).str16(self.token).u32(self.proto_version)
                .str16(self.mac_md5).str16(self.mac_md5_checksum).str16(self.str_678)
                .str16(self.gllive_version).u8(self.u8_a).u32(self.account_level).u32(self.u32_b)
                .u8(self.u8_c).u32(self.physics_crc).u32(self.crc_chunk_idx).u32(self.chunk_crc)
                .u32(self.platform).str16(self.idfa).str16(self.idfv).bytes())


def parse_ping(data: bytes) -> int:
    """C2S 0x0015 / 0x022D, CClientSocket::UpdateHeartPing @ 0x10002f374: 4-byte payload.
    The server echoes it in Pong; _HandlePong computes lag = now_ms - value (CONFIRMED)."""
    return PacketReader(data).u32()


# ---- server -> client -------------------------------------------------------

def build_pong(echo: int) -> bytes:
    """S2C 0x0016 / 0x022E. CClientSocket::_HandlePong reads one u32 (CONFIRMED)."""
    return PacketWriter().u32(echo).bytes()


def build_login_resp(code: int, account_level: int = 0) -> bytes:
    """S2C 0x0005, CGameSession::HandleLoginResp @ 0x10001dbf8.

    u32 code; when code == GERR_OK the handler reads u32 account_level, then sends
    GetAccountGoldCount (0x33), GetPriceOfRuneConsumptionList (0x2D) and
    ReqListCharacter (0x4B). Layout CONFIRMED for the success path only.
    """
    w = PacketWriter().u32(code)
    if code == GERR_OK:
        w.u32(account_level)
    return w.bytes()


def build_character_list_empty() -> bytes:
    """S2C 0x004C, CGameSession::HandleCharacterListResp @ 0x10001e504.

    u32 count; count x (u64 guid + Player::LoadFromCharacterListPacket blob [layout TODO]);
    then, only when a client global flag is set, u32 rename_flag (+ u64 guid if non-zero).
    The trailing u32 0 is always sent: if the flag is clear the client ignores it,
    and if it is set a missing value would leave a stale register in the check.
    """
    return PacketWriter().u32(0).u32(0).bytes()


def build_hello_client(session_str: str, value: int, b1: int = 0, b2: int = 0) -> bytes:
    """S2C 0x0019, CGameSession::HandleHelloClient @ 0x10001da18.

    Layout CONFIRMED: str16, u32, u8, u8. Field meanings UNKNOWN (stored at
    CGameSession+0x11918 / +0x11930 and two globals). When it is sent is UNKNOWN.
    """
    return PacketWriter().str16(session_str).u32(value).u8(b1).u8(b2).bytes()
