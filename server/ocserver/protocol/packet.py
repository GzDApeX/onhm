"""Little-endian payload reader/writer matching the client's INetPacket.

Evidence (ONHMClient, arm64):
  * INetPacket keeps data ptr at +0x10, read cursor at +0x18, size at +0x28,
    opcode at +0x30 (CGameSession::HandlePacket, HandleLoginResp).
  * Every read is bounds-checked (cursor + n <= size) and silently skipped when
    the packet is too short, so missing trailing fields do not crash the client.
  * Strings are a u16 byte length followed by raw bytes, no terminator
    (CGameSession::SendLogon, CGameSession::HandleHelloClient).
"""
import struct


class PacketReader:
    def __init__(self, data: bytes):
        self.data = bytes(data)
        self.pos = 0

    def remaining(self) -> int:
        return len(self.data) - self.pos

    def _take(self, fmt: str):
        size = struct.calcsize(fmt)
        if self.pos + size > len(self.data):
            raise EOFError(f"need {size} bytes at {self.pos}, have {self.remaining()}")
        (value,) = struct.unpack_from(fmt, self.data, self.pos)
        self.pos += size
        return value

    def u8(self) -> int:
        return self._take("<B")

    def u16(self) -> int:
        return self._take("<H")

    def u32(self) -> int:
        return self._take("<I")

    def i32(self) -> int:
        return self._take("<i")

    def u64(self) -> int:
        return self._take("<Q")

    def f32(self) -> float:
        return self._take("<f")

    def raw(self, n: int) -> bytes:
        if self.pos + n > len(self.data):
            raise EOFError(f"need {n} bytes at {self.pos}, have {self.remaining()}")
        out = self.data[self.pos:self.pos + n]
        self.pos += n
        return out

    def str16(self) -> str:
        return self.raw(self.u16()).decode("utf-8", errors="replace")


class PacketWriter:
    def __init__(self):
        self.buf = bytearray()

    def u8(self, v: int) -> "PacketWriter":
        self.buf += struct.pack("<B", v & 0xFF)
        return self

    def u16(self, v: int) -> "PacketWriter":
        self.buf += struct.pack("<H", v & 0xFFFF)
        return self

    def u32(self, v: int) -> "PacketWriter":
        self.buf += struct.pack("<I", v & 0xFFFFFFFF)
        return self

    def i32(self, v: int) -> "PacketWriter":
        self.buf += struct.pack("<i", v)
        return self

    def u64(self, v: int) -> "PacketWriter":
        self.buf += struct.pack("<Q", v & 0xFFFFFFFFFFFFFFFF)
        return self

    def f32(self, v: float) -> "PacketWriter":
        self.buf += struct.pack("<f", v)
        return self

    def raw(self, b: bytes) -> "PacketWriter":
        self.buf += b
        return self

    def str16(self, s: str) -> "PacketWriter":
        data = s.encode("utf-8")
        return self.u16(len(data)).raw(data)

    def bytes(self) -> bytes:
        return bytes(self.buf)
