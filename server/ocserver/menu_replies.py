"""Answers to menu/HUD queries with empty replies (layouts in protocol/menus.py).

handlers(session) returns {C2S opcode: handler} for WorldSession to merge into its dispatch table.
Request layouts are [C] from the client senders cited below.
"""
import logging

from .protocol import character, menus
from .protocol.packet import PacketReader

log = logging.getLogger("ocserver.menus")


def handlers(session) -> dict:
    def reply(opcode, build):
        def handle(payload: bytes):
            if session.account is not None:
                session.send(opcode, build())
        return handle

    def hero_reply(opcode, build):
        def handle(payload: bytes):
            if session.selected_guid is not None:
                session.send(opcode, build(character.wire_guid(session.selected_guid)))
        return handle

    def on_quest_status(payload: bytes):
        # [C] SendRequestObjectQuestStatus @0x100037190: u64 object guid.
        session.send(0x0454, menus.build_quest_status([PacketReader(payload).u64()]))

    def on_player_gold(payload: bytes):
        # [C] SendGetPlayerGoldCount @0x100032eac (in game): u64 player guid.
        guid = PacketReader(payload).u64()
        row = session.db.get_character(character.db_guid(guid)) if session.account else None
        gold = row["money"] if row is not None and row["account_id"] == session.account["id"] else 0
        session.send(0x0028, menus.build_player_gold_count(guid, gold))

    def on_leaderboard_time_left(payload: bytes):
        # [C] SendLeaderboardGetTimeLeft @0x1000431c0: u16 leaderboard id, u8.
        session.send(0x0A75, menus.build_leaderboard_time_left(PacketReader(payload).u16()))

    def on_arena_player_data(payload: bytes):
        # [C] SendArenaGetPlayerData @0x100062ef8: u64 player guid. Only the hero's own data
        # is answered; other players' arena data is not modelled.
        guid = PacketReader(payload).u64()
        if session.selected_guid is not None and guid == character.wire_guid(session.selected_guid):
            session.send(0x0817, menus.build_arena_player_data(guid))

    def on_mail(payload: bytes):
        # [C] MailSystem::Send*Request share 0x050E; the u32 sub-type 0 is the list request.
        if session.world_ready and PacketReader(payload).u32() == menus.MAIL_GET_LIST:
            session.send(0x050F, menus.build_mail_list())

    return {
        0x0443: on_quest_status,
        0x0027: on_player_gold,
        # [I policy] No account-wide gold pool exists yet, so there is nothing to transfer.
        0x0033: reply(0x0034, menus.build_account_gold_count),
        0x002D: reply(0x002E, menus.build_rune_price_list),
        0x0868: reply(0x0869, menus.build_guild_member_info),
        0x0886: reply(0x0887, menus.build_join_local_channel),
        0x0AC0: reply(0x0AC1, menus.build_daily_event_list),
        0x0A74: on_leaderboard_time_left,
        0x089A: hero_reply(0x089B, menus.build_player_titles),
        0x0898: hero_reply(0x0899, menus.build_achievements),
        0x0AC4: reply(0x0AC5, menus.build_daily_dungeon),
        0x088D: reply(0x088E, menus.build_lotto_list),
        0x0816: on_arena_player_data,
        0x050E: on_mail,
    }
