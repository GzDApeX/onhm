"""TCP framing of the world-server connection (plain TCP, no TLS on this socket).

Header: 6 bytes, little-endian, total length INCLUDES the header.

Client -> server (CClientSocket::_OutPacket @ 0x10002ef44):
    u16 total_len   (= payload_len + 6)
    u16 opcode
    u16 check       (= (prev_check + (opcode >> 1) + 8 * K) & 0xFF, stored back as prev)
  K is atol() of the last character of a string owned by the socket's session
  object (this+0x2a8 -> +8). Which string that is has NOT been confirmed yet, so
  the server records `check` but never rejects on it.

Server -> client (CClientSocket::OnRead @ 0x10002e7b0):
    u16 total_len   (client computes payload_len = total_len - 6; must be >= 6)
    u16 opcode
    u16 unused      (read into the header buffer, not consumed by OnRead)
"""
import struct

HEADER = struct.Struct("<HHH")
HEADER_SIZE = HEADER.size
# ConnectionLobby logs "more than 2048 ONLINE_MAX_PACKET_SIZE" for the lobby path;
# the world socket uses a growable buffer, so only the u16 length bounds us here.
MAX_PACKET = 0xFFFF


def encode_s2c(opcode: int, payload: bytes = b"", extra: int = 0) -> bytes:
    total = len(payload) + HEADER_SIZE
    if total > MAX_PACKET:
        raise ValueError(f"packet too large: {total}")
    return HEADER.pack(total, opcode, extra) + payload


class C2SEncoder:
    """Client-side encoder (used by tests and the probe tool) mirroring _OutPacket."""

    def __init__(self, key_digit: int = 0):
        self.prev = 0
        self.key_digit = key_digit

    def encode(self, opcode: int, payload: bytes = b"") -> bytes:
        self.prev = (self.prev + (opcode >> 1) + 8 * self.key_digit) & 0xFF
        return HEADER.pack(len(payload) + HEADER_SIZE, opcode, self.prev) + payload


class FrameDecoder:
    """Incremental decoder: feed bytes, get (opcode, check, payload) tuples."""

    def __init__(self):
        self.buf = bytearray()

    def feed(self, data: bytes):
        self.buf += data
        frames = []
        while len(self.buf) >= HEADER_SIZE:
            total, opcode, check = HEADER.unpack_from(self.buf, 0)
            if total < HEADER_SIZE:
                raise ValueError(f"invalid frame length {total} (opcode 0x{opcode:04X})")
            if len(self.buf) < total:
                break
            payload = bytes(self.buf[HEADER_SIZE:total])
            del self.buf[:total]
            frames.append((opcode, check, payload))
        return frames
