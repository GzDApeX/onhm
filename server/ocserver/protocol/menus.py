"""Empty / zero-count replies to menu and HUD queries the client sends after entering the world.

Each builder is the smallest reply its client handler accepts. Without a reply some menus
keep waiting (UIWaitMgr) or stay blank. Layouts are [C] from the decompiled S2C handlers named
in each docstring. A tag after a field: [C] confirmed / [I] inferred / [U] unknown (sent as 0).
Loop counts are always sent, as 0.

Handler opcodes come from CGameSession::InitPacketHandlerTable @0x1000229d8. The table is
indexed by opcode, base this+0x6a8, 16 bytes per entry. Some entries are stored through
x20/x21/x22 (this+0xa6a8 / +0x8758 / +0xb6b8), which re/data/opcodes_s2c.tsv does not list
(0x050F, 0x0817, 0x0B11 and others).
"""
from .packet import PacketWriter

# [C] Creature::GetHeadIconName @0x100104148 / StaticObject::GetHeadIconName @0x1001468b8:
# 1 low level, 3 unfinished, 4/5 available, 6/7 finished; 0 draws no quest icon.
QUEST_STATUS_NONE = 0


def build_quest_status(guids) -> bytes:
    """0x0454 RequestCreatureQuestStatus, HandleRequestCreatureQuestStatus @0x100025570.
    u8 count [C], then per object: u64 guid [C], u32 QuestStatus [C], passed to the object's
    SetGiverStatus (Creature @0x100103eac, StaticObject @0x100146b70). Answers 0x0443."""
    guids = list(guids)
    w = PacketWriter().u8(len(guids))
    for guid in guids:
        w.u64(guid).u32(QUEST_STATUS_NONE)
    return w.bytes()


def build_player_gold_count(guid: int, gold: int) -> bytes:
    """0x0028 PlayerGoldCount, HandlePlayerGoldCount @0x10003dfbc.
    u64 player guid [C], u32 gold [C]. The client writes the gold into update field 0x3b
    (F_MONEY) of the matching character-select object and into CStoreFacade. Answers 0x0027."""
    return PacketWriter().u64(guid).u32(gold).bytes()


def build_account_gold_count(gold: int = 0) -> bytes:
    """0x0034 GetAccountGoldCountResp, HandleGetAccountGoldCountResp @0x1000420e8.
    u32 account gold [C], read without a bounds check (always send it) and passed to
    CharactersTransferGold::SetAccountGold. Answers 0x0033."""
    return PacketWriter().u32(gold).bytes()


def build_rune_price_list() -> bytes:
    """0x002E PriceOfRuneConsumptionList, HandlePriceOfRuneConsumptionList @0x10003f730.
    u32 count [C] = 0. Each entry would be u32 price id + u32 price. Answers 0x002D."""
    return PacketWriter().u32(0).bytes()


def build_guild_member_info() -> bytes:
    """0x0869 GetGuildInfo, HandleGetGuildInfo @0x1000275a8.
    u32 has-guild [C] = 0: the client clears its guild info and member count and calls
    DlgGuildList::SetGuildMemberList(0). Answers 0x0868."""
    return PacketWriter().u32(0).bytes()


def build_join_local_channel() -> bytes:
    """0x0887 JoinLocalChannel, HandleJoinLocalChannel @0x1000417b4.
    u8 [U] = 0, str16 zone id as text [C] = "". atoi("") is 0, so the client prints no
    "joined channel" line. Answers 0x0886."""
    return PacketWriter().u8(0).str16("").bytes()


def build_daily_event_list() -> bytes:
    """0x0AC1 DailyEventGetList, HandleDailyEventGetList @0x10002b07c ->
    CLeaderBoard::LoadListFromPacket @0x100348dbc, which reads entries until the packet ends
    (no count). An empty payload means no events; DlgEventBook::OnEventListUpdate still runs.
    Answers 0x0AC0."""
    return b""


def build_leaderboard_time_left(board_id: int, seconds: int = 0) -> bytes:
    """0x0A75 LeaderboardGetTimeLeft, HandleLeaderboardGetTimeLeft @0x100029fac ->
    DlgActivity::LoadDataFromPacket @0x1001b5300.
    u16 leaderboard theme id [C] (echoed from the 0x0A74 request), u32 time left [C] ([U] unit)."""
    return PacketWriter().u16(board_id).u32(seconds).bytes()


def build_player_titles(guid: int) -> bytes:
    """0x089B GetPlayerTitle, HandleGetPlayerTitle @0x100028d24.
    u64 player guid [C], then Hero::LoadPlayerTitles @0x100117778: u32 count [C] = 0.
    Answers 0x089A."""
    return PacketWriter().u64(guid).u32(0).bytes()


def build_achievements(guid: int) -> bytes:
    """0x0899 GetAchievement, HandleGetAchievement @0x100028be4.
    u64 player guid [C], then Player::LoadAchievement @0x100135b10: u32 count [C] = 0.
    Answers 0x0898."""
    return PacketWriter().u64(guid).u32(0).bytes()


def build_daily_dungeon() -> bytes:
    """0x0AC5 GetDailyDungeon, HandleGetDailyDungeon @0x100045354 ->
    CDailyDungeon::LoadDailyDungeonFromPacket @0x1002f10ac.
    u32 DailyDungeon table id [C] = 0, which matches no row, so the list stays empty. The client
    then sends SendGetPlayerTodayCompleteDun. Answers 0x0AC4."""
    return PacketWriter().u32(0).bytes()


def build_lotto_list() -> bytes:
    """0x088E GetLottoList, HandleGetLottoList @0x100028f70 ->
    CStoreLotto::UpdateLottoList @0x1002d5138, which first cancels the store's UIWait.
    u8 free-chance flag [I] = 0, u32 count [C] = 0 (the client caps it at 3; each entry would be
    u8 + u32 + u32 + u32). Answers 0x088D."""
    return PacketWriter().u8(0).u32(0).bytes()


def build_arena_player_data(guid: int) -> bytes:
    """0x0817 ArenaGetPlayerData, HandleArenaGetPlayerData @0x1000638cc.
    u64 guid [C] (the hero's, so the reply goes to CArena), then CArena::LoadPVPModeFromNetpack
    @0x100174e58: u32 mode [C] = 0 (not in arena; resets the arena state), u32 [U] = 0,
    u32 queue seconds [I] (only read in mode 1) = 0. Answers 0x0816."""
    return PacketWriter().u64(guid).u32(0).u32(0).u32(0).bytes()


# [C] MailSystem::SendGetMailListRequest @0x1001600b8 sends 0x050E as u32 0, u8, u32. Other
# MailSystem::Send* requests share 0x050E with other u32 sub-types.
MAIL_GET_LIST = 0


def build_mail_list() -> bytes:
    """0x050F Mail, HandleMail @0x10005eb00 -> MailSystem::HandleMailPacket @0x10015ec34.
    u32 sub-type [C] = 0 (mail list), u32 count [C] = 0 (capped at 20). The client then calls
    DlgMailBox::SetMailListInfo(0). Answers the 0x050E get-list request."""
    return PacketWriter().u32(MAIL_GET_LIST).u32(0).bytes()
