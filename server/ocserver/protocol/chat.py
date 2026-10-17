"""Chat packets.

C2S 0x0420 CGameSession::SendChatMessage @0x100059a90 [C]:
    u32 type, u64 target guid, str16 message, str16 target name
    (for type 4 the trailing string is a number instead of a name)
S2C 0x0421 CGameSession::HandleChatMessage @0x10005ba9c [C prefix]:
    u64 from guid; if (hi & 0x20a)==0x20a: str16 from name; elif (hi & 0x40a)==0x40a: u32 creature
    u64 to guid;   same name rule
    u32 type, str16 text, [u32 (read only if >= 4 bytes remain)], then type-specific tails.
Type values (ChatSystem::MessageType) are [U]; replies reuse the type the player typed in.
"""
from dataclasses import dataclass

from .packet import PacketReader, PacketWriter


@dataclass
class ChatIn:
    type: int
    target: int
    text: str
    target_name: str


def parse_chat(payload: bytes) -> ChatIn:
    r = PacketReader(payload)
    t, target, text = r.u32(), r.u64(), r.str16()
    name = r.str16() if r.remaining() >= 2 else ""
    return ChatIn(t, target, text, name)


def build_chat_message(from_guid: int, from_name: str, chat_type: int, text: str,
                       to_guid: int = 0) -> bytes:
    w = PacketWriter().u64(from_guid)
    if ((from_guid >> 32) & 0x20A) == 0x20A:
        w.str16(from_name)
    w.u64(to_guid)            # 0: no name follows
    return w.u32(chat_type).str16(text).u32(0).bytes()
