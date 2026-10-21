"""Chat side requests: local (zone) channels, the chat-tab settings, a player's chat card and
the voice-chat notice.

[C] CGameSession::SendJoinLocalChannel @0x100041218 (0x0886): the client finds the top zone of
the hero's position itself (ZoneMgr::GetTopZoneForLoading) and, when it changed, sends 0x0888
SendLeaveLocalChannel @0x100041590 for the old zone then 0x0886 for the new one, each a str16 with
the zone id in decimal. S2C 0x0887 HandleJoinLocalChannel @0x1000417b4 / 0x0889
HandleLeaveLocalChannel @0x1000419f0: u8 [U], str16 zone id; a known zone prints "Joined Channel
%s" / "Left Channel %s" (0x209b / 0x209c) with the zone's name in the chat's system tab.
Policy [I]: Local chat (type 5) reaches players in the same local channel; a hero that never
joined one (or whose client doesn't send it) falls back to the whole map (social.py).

[C] SendChatUIConfig @0x10005aa18 (0x0423): u32 15, 15 x i8 (tab settings), u32 12, 12 x u8
(channel on/off); the client keeps its own copy (CGameSession+0x1196d / +0x11960). S2C 0x0424
HandleChatUIConfigUpdate_Resp @0x10005d018 only logs, so the server answers it empty and keeps
the last settings for the session.

[C] SendChatGetPlayerInfo @0x1000439c4 (0x0425): str16 name. S2C 0x0426 -> DlgChatPlayerInfo::
HandleChatGetPlayerInfo @0x1001f6bdc: str16 name, u8 gender, u8 class, u8 level, str16 guild
name; the class label is index class * 2 + gender of DlgChatPlayerInfo::UpdateText's table
(0x18c.. male, 0x5c1.. female class names), and the card opens.

[C] SendVoiceChatCreated @0x1000704fc (0x0414): str16 (a voice room id [I]). No S2C handler
answers it; voice chat isn't served, so it is logged only.
"""
import logging
import struct

from . import guilds
from .protocol import character, chat
from .protocol.packet import PacketReader, PacketWriter

log = logging.getLogger("ocserver.channels")

UI_TABS, UI_CHANNELS = 15, 12


def parse_zone(payload: bytes) -> str:
    return PacketReader(payload).str16() if len(payload) >= 2 else ""


def build_channel(zone_id: str) -> bytes:
    return PacketWriter().u8(0).str16(zone_id).bytes()


def parse_ui_config(payload: bytes):
    """-> (15 tab values, 12 channel flags); short packets read as zeros."""
    data = payload + bytes(max(0, 4 + UI_TABS + 4 + UI_CHANNELS - len(payload)))
    tabs = list(struct.unpack_from(f'<{UI_TABS}b', data, 4))
    flags = [bool(b) for b in data[8 + UI_TABS:8 + UI_TABS + UI_CHANNELS]]
    return tabs, flags


def build_player_info(name, gender, klass, level, guild_name) -> bytes:
    return (PacketWriter().str16(name).u8(gender).u8(klass).u8(min(level, 255))
            .str16(guild_name).bytes())


def local_channel(session) -> str:
    return getattr(session, 'local_channel', '') or ''


def same_local(a, b) -> bool:
    """Does Local chat from `a` reach `b`? Same channel when `a` has one, else same map."""
    ch = local_channel(a)
    if ch:
        return local_channel(b) == ch and a.map_id == b.map_id
    return a.map_id == b.map_id


def handlers(session) -> dict:
    def selected(fn):
        def run(payload):
            if session.selected_guid is not None:
                fn(payload)
        return run

    def account(fn):
        def run(payload):
            if session.account is not None:
                fn(payload)
        return run

    def on_join(payload):
        zone = parse_zone(payload)
        session.local_channel = zone
        session.send(0x0887, build_channel(zone))
        log.info("%s joined local channel %s", session.peer, zone)

    def on_leave(payload):
        zone = parse_zone(payload)
        if local_channel(session) == zone:
            session.local_channel = ''
        session.send(0x0889, build_channel(zone))

    def on_ui_config(payload):
        session.chat_ui_config = parse_ui_config(payload)
        session.send(0x0424)

    def on_player_info(payload):
        name = parse_zone(payload)
        row = session.db.find_character(name) if name else None
        if row is None:
            return session.send(0x0421, chat.build_chat_message(
                character.wire_guid(session.selected_guid), "System", chat.SPEAK,
                f"Player [{name or '?'}] does not exist."))
        st = guilds.store(session)
        m = st.membership(row["guid"])
        g = st.get(m["guild_id"]) if m else None
        online = guilds.Guilds.of(session.server).session_of(row["guid"])
        level = online.hero_fields.get(character.F_LEVEL, row["level"]) if online else row["level"]
        session.send(0x0426, build_player_info(row["name"], row["gender"], row["class"], level,
                                               g["name"] if g else ""))

    def on_voice(payload):
        log.info("%s voice chat created %r (not served)", session.peer, parse_zone(payload))

    return {0x0886: account(on_join), 0x0888: account(on_leave), 0x0423: selected(on_ui_config),
            0x0425: selected(on_player_info), 0x0414: selected(on_voice)}
