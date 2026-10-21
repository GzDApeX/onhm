# Protocol notes (input to re/tools/protocol_doc.py -> docs/PROTOCOL.md)

Format: `## C <sender>` (sender = symbol without arguments and without `CGameSession::`) or
`## S 0xNNNN`, then `layout:`, `drives:`, `note:`, `status:` lines (a line without a key continues
the previous one). Layouts are [C] from the decompile cache re/data/dec/<address>.c unless tagged.

# ---------------------------------------------------------------- C2S: login, account, characters

## C SendLogon
layout: 0x0018 first, empty. Then 0x0004: str16 account, str16 token, u32 protocol 0x79, str16 MD5 of the MAC address, str16 checksum of it (key "cccccccccc"), str16 session string (this+0x678), str16 GLLive server version, u8 cheat-enable, u32 account level, u32 (Game vfunc +0x88), u8 has-WiFi, u32 physics CRC, u32 CRC chunk index, u32 chunk CRC, u32 6 (platform), str16 IDFA, str16 IDFV.
drives: Login after the TCP connect and on reconnect (ReconnectMgr).

## C SendLogout
layout: u64 account/character guid
drives: Exit game / switch account (Game::ExitGameCallBack, PopupMenuOption).

## C SendLogoutCharacter
layout: u64 character guid
drives: Back to character select (also clears the arena ready state first).

## C SendSelectCharacter
layout: u64 character guid
drives: Character select "Enter"; also sent by HandleLoginResp to auto-select. Only while __canPlay.

## C SendReqListCharacter
layout: empty
drives: Character list refresh; starts a 30 s UIWait (DlgCreatePlayer::CallbackRequestCharacterListOutTime).

## C SendCreateCharacter
layout: str16 name, u8 race, u8 class, u16 (param 5), u8, u8, u8, u8 (params 6..9: appearance), u8 (stack argument)
drives: DlgInputName "Create".
note: The server's parser: protocol/character.py.

## C SendDeleteCharacter
layout: u64 character guid, str16 typed confirmation (only sent when the guid's high word is 0x20a and the text is non-empty)
drives: DlgCreatePlayer delete confirmation box.

## C SendRequestPlayerAttribute
layout: u64 player guid
drives: Character sheet / inspect stats (DlgProperty, DlgWatProperty); answered by S2C 0x0099.

## C SendLoadMapFinish
layout: u16 map load id (Game+0x160, low 16 bits)
drives: Sent when the map has loaded (GS_GamePlay::UpdateLoad, HandleCharacterLoadMap).

## C SendMigrationCheck
layout: u64 character guid, u32 (uninitialised stack word; 12 bytes sent)
drives: Server transfer: "switch server" warning box (DlgCreatePlayer::WarningSwitchServerCallback). Answer S2C 0x0052.

## C SendMigrateTo
layout: u64 character guid, u32 target server id
drives: Server transfer confirm (DlgStoreDeathMsg::onClicked store page). Answer S2C 0x0054/0x0055.

## C SendCharacterRename
layout: u64 character guid, str16 new name
drives: Free rename after a server change (DlgCreatePlayer::ChangeServerChangeNameOver). Answer S2C 0x0042.

## C SendCharacterPaymentRename
layout: u64 character guid, str16 new name
drives: Paid rename (DlgInputNameIG rename box, store item). Answer S2C 0x0042.

## C SendSubscribeVIP
layout: i32 VIP plan (param 2), u64 character guid
drives: DlgVIPDesc purchase. Answer S2C 0x0AC9.

## C SendRequestReceiveGiftBag
layout: u64 character guid
drives: Gift bag claim on character select (DlgCreatePlayer::cbHandleReceiveGiftBag). Answer S2C 0x005C.

## C RequestAccountShop
layout: u32 1, i32 request seq (DAT_100fdb1c4, increments), u32 p1 (1 buy / 2 list), u32 p2 (shop id, 2 = chat stickers), u32 p3 (item index), str16 cached receipt/token string (DAT_100fdb1e0); 22 bytes + string.
drives: Account shop (chat sticker shop). SendBuyChatSticker(n) = RequestAccountShop(1, 2, n); SendGetChatSticker() = RequestAccountShop(2, 2, 0). Answer S2C 0x0071.

## C SendGetPlayerGoldCount
layout: u64 character guid (in game); out of game it asks WebSession::InitGetConsumedInfo instead.
drives: Store gold display. Answer S2C 0x0028.

## C GameSessionSendGetPlayerCountGoldCount
layout: wrapper for SendGetPlayerGoldCount.

## C GameSessionSendGetExpiredTime
layout: no world packet: asks WebSession::InitGetConsumedInfo.
status: not a world packet

## C SendGetSubscriptionTime
layout: no world packet: asks WebSession::InitGetConsumedInfo.
status: not a world packet

## C GameSessionSendGetRuneStoneCount
layout: empty function (returns).
status: not a world packet

## C SendGetRuneStoneCount
layout: empty function (returns).
status: not a world packet

## C SendSubmitLastPurchase
layout: no packet; resumes the store / account gold hand-over UI.
status: not a world packet

## C SendBindGoldOnPlayerInGameBuyGold
layout: u64 character guid
drives: Gold bought in the in-game store is bound to this character. Answer S2C 0x0032.

## C SendBindGoldOnPlayer
layout: u64 character guid (in game); out of game WebSession::SendBindTransferGoldOnCharacter.
drives: Account gold transfer to a character. Answer S2C 0x0030.

## C HandleAccountRemainGoldInGameOnSelectPlayer
layout: u64 character guid (same 0x0031 packet as SendBindGoldOnPlayer)

## C SendRuneConsumptionRequest
layout: u32 RuneStoneConsumptionType (< 15, else not sent)
drives: Paid services priced in rune stones (revive, reset, ...; DlgStoreDeathMsg). Answer S2C 0x002C.

## C SendGetPriceOfRuneConsumptionList
layout: empty
drives: Price list for rune services (sent after login). Answer S2C 0x002E.

## C SendGetAccountGoldCount
layout: empty
drives: Account gold for the transfer screen. Answer S2C 0x0034.

## C HandleMacChecksum
layout: str16 checksum of the MAC address MD5 (key "cccccccccc"), sent as C2S 0x001C in answer to S2C 0x001B.

## C HandleLoginResp
layout: 0x0043 SelectCharacter (u64 guid) sent automatically after a successful login response.

## C DlgStore::CallBackInAppBuy
layout: C2S 0x000F, empty: an in-app purchase finished; the server should re-send balances.

## C WebSession::HandleGetOrderResult
layout: C2S 0x000F, empty (same as DlgStore::CallBackInAppBuy).

## C SendGetWorldList
layout: no world packet: WebSession::InitGetWorldsInfo (HTTP).
status: not a world packet

## C SendGetAreaList
layout: no world packet: WebSession::InitGetAreaList (HTTP).
status: not a world packet

## C SendGetLobbyInfo
layout: no world packet: WebSession::InitGetLobbyInfo (HTTP).
status: not a world packet

## C RefreshCharacterList
layout: 0x004B SendReqListCharacter, or WebSession::InitGetCharacterList when the lobby is in use.
status: not a world packet

## C SendGetTunnelList
layout: no world packet: LobbySession::sendGetRoomList.
status: not a world packet

## C SendGetGsAddr
layout: no world packet: LobbySession::sendCreateRoom / SendJoinRoom.
status: not a world packet

## C SendRequestTopUpState
layout: empty function (returns its argument).
status: not a world packet

## C SendGetVIPStatus
layout: empty function.
status: not a world packet

## C SendRandDungeonGetPlayerData
layout: empty function (S2C 0x0A12 handler is empty as well).
status: not a world packet

## C SendGetAuctionByQueryString
layout: empty function.
status: not a world packet

## C SendBuyChatSticker
layout: RequestAccountShop(1, 2, sticker) -> C2S 0x0070.
status: see 0x0070

## C SendGetChatSticker
layout: RequestAccountShop(2, 2, 0) -> C2S 0x0070.
status: see 0x0070

## C DlgOPCodeInfo::ServerOPCodeCallback
layout: debug console: opcode taken from a text field, payload [u8 1/0 for options 2/4] + u32 from a second field.
status: debug only

# ---------------------------------------------------------------- C2S: targeting, combat, duels

## C SendPlayerSwitchTarget
layout: u32 0
drives: [U] no caller found in the xrefs (called through a vtable or unused).

## C SendStartAttack
layout: u32 0
drives: Auto-attack start (Hero::TargetEnemy, StartInteractive).

## C SendChangeTarget
layout: u64 target guid (0 = none)
drives: Every target change.

## C SendRequestDuelWithTarget
layout: u64 target guid (hero+0x508). Not sent when the target is not a player (type 0x20a) or is busy; then prints "requested a duel" (0x3e0) locally.
drives: Duel button in the target portrait menu (DlgTopBar::_DoInteractive). Server answers S2C 0x0197 to the target.

## C SendAnswerDuelRequest
layout: u64 challenger guid, u8 accept, u8 blocked
drives: DlgDuel accept/decline box. HandleDuel (S2C 0x0197) auto-declines with accept=0, blocked=0 when the challenger is not visible, and blocked=1 when the challenger is on the chat ignore list (DlgChatControl::IsPlayerMaskOff).

## C SendDuelOutOfRange
layout: empty
drives: DlgDuel::MsgTimerCallback: the hero left the duel area (the flag position from S2C 0x019A). Server should end the duel (0x019D) / announce the loser.

## C SendIsEnterPVPZone
layout: u8 entering, u32 zone id
drives: ZoneMgr::Update when the hero crosses into / out of a PvP zone.

# ---------------------------------------------------------------- C2S: movement

## C SendStartTurn
layout: MoveInfo (MoveInfo::write @0x1003d96d4) with opcode 0x0229
note: Same MoveInfo body as every movement packet; parser in session.py on_player_state.

## C SendPlayerState
layout: MoveInfo; opcode picked from the movement state: 0x0223, 0x0224 (default), 0x022A, 0x022B, 0x022C
drives: Movement start/stop/jump/fall state changes (Hero::HandleMovementState and others).

## C Hero::SendLandingOnGround
layout: MoveInfo with opcode 0x0226
drives: Landing after a jump/fall.

## C SentBusTeleport
layout: u32 bus/teleporter id, u32 destination
drives: DlgAreaMap teleport point tap (asks the price, answer S2C 0x0230).

## C SentBusTeleportConfirmed
layout: u32 bus/teleporter id, u32 destination
drives: DlgAreaMap teleport confirmation box.

## C Hero::BeginAirAutorun
layout: 11 x i32 (FUN_100032b6c): run seq (hero+0x7eec), 3, ms since airborne, vx*1000, vy*1000, vz*1000, speed*1000, start param (hero+0x7ef8), x*1000, y*1000, z*1000 (rounded half away from zero)
drives: Gliding/air auto-run start (C2S 0x0AE0). [U] server reply none found.

## C Hero::SendAirAutorunLand
layout: i32 run seq
drives: Air auto-run landed (C2S 0x0AE1).

## C Hero::BeginAirAutorunAirborne
layout: i32 run seq (new, hero+0x7ee8 + 1)
drives: Air auto-run became airborne (C2S 0x0AE2); arms a 7000 ms window.

## C Hero::RideDownMount
layout: empty
drives: Dismount button (C2S 0x0903). Server answers S2C 0x0901.

## C Unit::SetUnitTeleported
layout: u64 unit guid
drives: Teleport finished acknowledgement (C2S 0x0506); also from HandleSpellTeleport (S2C 0x0252).

## C HandleSpellTeleport
layout: u64 hero guid -> C2S 0x0506 (see Unit::SetUnitTeleported)

# ---------------------------------------------------------------- C2S: spells, talents, action bar

## C SendSpellCast
layout: u32 spell id, u64 target guid
drives: Every spell button.

## C SendAuraCancel
layout: u32 spell/aura id
drives: Tap a buff icon to cancel it (DlgBuff).

## C SendSetActionBar
layout: u32 slot, u32 (param 2: not written; stays the stack value) [C], u32 type, u32 id; 16 bytes
drives: Action bar edits (DlgShortcutBar, ButtonSwitch).

## C SendTalentActive
layout: u32 talent id, u32 rank
drives: Talent learn (Hero::SendTalentActive).

## C SendTalentQuery
layout: u64 player guid
drives: [U] no caller found (vtable or unused); answer S2C 0x0298.

## C RequestTalentPreset
layout: C2S 0x0B20 built by FUN_10006b270 (u32 preset op, u32 seq, u64 session key this+0x400, u32 page, string); sent through FUN_10006bf9c with a length prefix.
drives: Talent presets: save, apply, list, page switch (DlgTalent). Answer S2C 0x0B21.
note: [U] exact field order inside FUN_10006b270 not yet read.

## C SendDisableTutorial
layout: u32 hint/tip id, u8 enable
drives: TeachMgr enable/disable hints and tips (tutorial).

## C SendStandState
layout: u32 stand state
drives: Sit/stand emotes (Player::UpdateCinematicEmote). Broadcast as S2C 0x0503.

## C SendActiveTrigger
layout: u32 trigger id, u8 active
drives: [U] no caller found.

# ---------------------------------------------------------------- C2S: items, loot, vendors, bank

## C SendLootBody
layout: u64 corpse/object guid, u8 open (1 open, 0 close)
drives: Loot window open/close (DlgLoot::Show, PersonalLoot).

## C SendPickupItem
layout: u64 corpse guid, i32 loot slot (-1 money [I])
drives: DlgLoot pick one / pick all / money; DlgItemInfo pickup.

## C SendAllotItemToPlayer
layout: u64 corpse guid, i32 loot slot, u64 receiver guid
drives: Master loot assignment (DlgLootAssign). Server answers S2C 0x0306 list / 0x0308 error.

## C SendRollRequest
layout: u64 corpse guid, i32 loot slot, u8 need (1 roll, 0 pass)
drives: Group loot roll dice (DlgLootDice). Rolls start with S2C 0x0309, end with 0x030B.

## C SendSwapItem
layout: i32 from slot, i32 to slot
drives: Drag items in bags, bank, sell and auction pages.

## C SendItemStorageUpgrade
layout: u32 storage type, u32 (param 4), u32 (param 3) [order as written]
drives: Buy bag/bank slots (DlgStorageBox::DoUpgradeStorage). Server: storage.py.

## C SendQueryItemProto
layout: u32, u32, u32 (item entry and two [U] keys)
drives: Item tooltip for an item not in the local tables (DlgGoodsDesc::SetItem, DlgItemInfo). Answer S2C 0x0317.

## C SendEquipItem
layout: i32 bag slot, u64 item guid, u8, i32 equip slot
drives: Equip from DlgItemInfo.

## C SendDestoryItem
layout: u64 item guid, i32 slot, u32 count
drives: Discard item confirmation.

## C SendUseItem
layout: i32 bag slot, u64 item guid, SpellCastTarget (SpellCastTarget::Write @0x1000f9cb8)
drives: Use item.

## C SendHelloProfiteer
layout: u64 vendor guid; when the vendor is Nick (entry 0xa34) also u32 0x4e4b5031 ("1PKN"), u32 3
drives: Talk to a vendor (Hero::StartInteractive). Answer S2C 0x0329.

## C RefreshNickShopQuote
layout: u64 Nick's guid, u32 0x4e4b5031, u32 3 (opcode 0x0324)
drives: Refresh Nick's shop quote; falls back to SendHelloNick when no Nick guid is known.

## C SendHelloNick
layout: u64 constant DAT_100d09700 (C2S 0x0A57)
drives: Nick's shop from the menu (MCToolBar, DlgBlackMarket, gem windows). [U] meaning of the constant.

## C SendBuyItem
layout: u64 vendor guid, u32 item entry, u32 (param 3), u32 count, u32 (param 5); for Nick also u32 0x4e4b5031 and the quote's three u32 (24 bytes, or 48 with the quote)
drives: DlgGoodsDesc buy. Server: npcs.py.

## C SendSellItem
layout: u64 vendor guid, i32 bag slot, u64 item guid
drives: DlgSell. Server: npcs.py.

## C SendItemStorageSortItems
layout: u8 storage (0 bag, 1 bank [I])
drives: Sort button.

## C SendItemStorageOpenBank
layout: u64 banker guid
drives: Talk to a banker (Hero::StartInteractive). Answer S2C 0x030E (contents) and 0x030F (open/close).

## C SendSplitItem
layout: i32 bag slot, u64 item guid, u32 count, i32 destination slot
drives: Split stack (bags, bank, sell, auction pages).

## C SendNickBuyItem
layout: u32 x4 (entry, quote id, count, price [I])
drives: [U] no caller found (vtable). Answer S2C 0x032D.

## C SendNickBuyConfirmation
layout: u32 x4 (same as SendNickBuyItem [I])
drives: [U] no caller found. Answer S2C 0x032F.

## C SendPersonalLoot
layout: u8 version (4, or 5 when DAT_100fdb560 == 0), u8 action (not sent for 6), u64 a, u64 b, u32 request id (PersonalLoot::RegisterRequest), u32 c, u64 d, u16 e, u8 language, u8 0
drives: PersonalLoot (BeginSession, Discover, Open, Interact, Claim, Reroll, Receive, Tick). Answer S2C 0x0B11.
note: [U] meaning of a..e per action; read PersonalLoot::* callers next.

## C SendUnlockItemSock
layout: u32 item (guid low / slot [I]), u32 socket index
drives: CGemEmbed unlock socket. Answer S2C 0x0A7D.

## C SendEmbedItemGem
layout: u32 item, u32 socket index, u32 gem item
drives: CGemEmbed embed. Answer S2C 0x0A7E.

## C SendRemoveItemGem
layout: u32 item, u32 socket index
drives: CGemEmbed remove gem. Answer S2C 0x0A7F.

## C SendGemCombine
layout: u32 gem entry, u32 count
drives: CGemCombined combine gems. Answer S2C 0x0A80.

# ---------------------------------------------------------------- C2S: team

## C SendTeamInvite
layout: u32 1, u64 player guid  (by guid);  u32 2, str16 name  (by name, string overload)
drives: Invite from player link, team window, top bar, friends.

## C SendTeamAccept
layout: u8 accept
drives: Invite box; HandleTeamInvite auto-declines (ignored players).

## C HandleTeamInvite
layout: 0x0408 u8 0 sent automatically to decline an invite.

## C SendTeamQuit
layout: empty

## C SendVoiceChatCreated
layout: str16 voice room id
drives: [U] no caller found.

## C SendRemoveMember
layout: u64 member guid

## C SendAssignLeader
layout: u64 member guid

## C SendTeamLootMethod
layout: u32 LootMethod

## C SendTeamLootQuality
layout: u32 ItemQuality threshold

# ---------------------------------------------------------------- C2S: chat

## C SendChatMessage
layout: u32 MessageType, u64 target guid, str16 text, then for type 4 (guild) str16 guild id as decimal text, else str16 target name
drives: Chat input (DlgChatText), whisper from friends/guild windows. Blocked locally by the mute timer and ChineseContentPolicy.
note: Server parser: protocol/chat.py.

## C SendChatUIConfig
layout: u32 15, 15 x i8 channel filter values, u32 12, 12 x u8 flags (bools)
drives: Chat channel/language filter changes (DlgChatControl). Answer S2C 0x0424 (empty handler).

## C SendChatGetPlayerInfo
layout: str16 player name
drives: Tap a name in chat (DlgPlayerLink). Answer S2C 0x0426.

## C SendJoinLocalChannel
layout: on a zone change: 0x0888 str16 old zone id (decimal text) when one was joined, then 0x0886 str16 new zone id (decimal text)
drives: Zone (local) chat channel, from Hero::UpdatePosition. Answers S2C 0x0889 / 0x0887.

## C SendLeaveLocalChannel
layout: str16 zone id (decimal text)
drives: [U] no caller found (logout path [I]).

# ---------------------------------------------------------------- C2S: quests

## C SendRequestObjectQuestStatus
layout: u64 object guid
drives: Every quest giver that appears. Answer S2C 0x0454.

## C SendDestroyQuest
layout: u32 quest id, u32 log slot
drives: Abandon quest. Answer S2C 0x044B.

## C SendShareQuest
layout: u32 quest id, u32 log slot
drives: Share quest button (DlgQuestLog). Server relays S2C 0x045A to party members, results S2C 0x0452.

## C SendAcceptShareQuest
layout: u64 sharer guid, u32 quest id, u8 accept
drives: Shared quest query box. Answer S2C 0x0452 to the sharer [I].

## C Hero::SendGetQuests
layout: u64 giver guid, u32 (param 2)
drives: Talk to a quest giver (C2S 0x0442).

## C Hero::HandleAcceptQuest
layout: u64 hero guid (C2S 0x0444 quest list refresh) after S2C 0x0456

## C Hero::HandleCompleteQuest
layout: u64 hero guid (C2S 0x0444) after S2C 0x0458

## C Hero::SendSetCanAcceptQuest
layout: empty (C2S 0x0445)

## C Hero::SendAcceptQuest
layout: u64 giver guid, i32 quest id (C2S 0x0446)

## C Hero::SendFinishQuest
layout: u64 giver guid, i32 quest id, u32 reward choice (C2S 0x0447)

# ---------------------------------------------------------------- C2S: death, social, gossip, mail

## C SendReleaseSoul
layout: empty
drives: Release / revive at graveyard (DlgRevival, DlgStoreDeathMsg).

## C SendCheckTargetEquip
layout: u64 player guid
drives: Inspect (top bar). Answer S2C 0x0509.

## C SendTeleportRequest
layout: u64 NPC/object guid
drives: DlgNPCChat::SetChat (teleporter NPC). Answer S2C 0x0511.

## C SendSOS
layout: empty
drives: "Stuck" / SOS option (PopupMenuOption). Answer S2C 0x0514 cooldown.

## C SendReportPlayer
layout: str16 player name (trimmed), str16 reason text
drives: DlgReport. Answer S2C 0x051E.

## C SendGossipHello
layout: u64 NPC guid

## C SendGossipChoose
layout: u64 NPC guid, u32 menu id, u32 option, u32 (param 4)

## C SendGossipBack
layout: u64 NPC guid

## C SendSocialAdd
layout: u32 1, u64 player guid, u8 friend (1) / ignore (0)

## C SendSocialAddByName
layout: u32 2, str16 name, u8 friend (1) / ignore (0)

## C SendSocialDel
layout: u64 player guid, u8 friend (1) / ignore (0)

## C SendSocialSameGsFriendsExtendDataUpdate
layout: empty

## C SendCharacterOption
layout: u32 option id, u8 value
drives: Settings toggles (PopupMenuOption), e.g. refuse duels/invites [I].

## C MailSystem::SendGetMailListRequest
layout: C2S 0x050E: u32 0, u8 (param 1), u32 hero guid low

## C MailSystem::SendReceiveMailRequest
layout: u32 1, u32 hero guid low, u32 mail id

## C MailSystem::SendWriteMailRequest
layout: u32 2, str16 recipient, then FUN_100160c74 writes the mail body (hero guid low, recipient, subject, body, money, up to 4 attached items with counts) [I order; see mail.py]

## C MailSystem::SendReceiveMailAttachRequest
layout: u32 5, u32 hero guid low, u32 mail id, u32, u32, u32 (attachment index/guid [I])

## C MailSystem::SendDeleteMailRequest
layout: u32 6, u32 hero guid low, u32 mail id

## C MailSystem::SendReceiveMoneyRequest
layout: u32 7, u32 hero guid low, u32 mail id (MailSystem+0x508)

## C MailSystem::SendReturnMailRequest
layout: u32 0xb, u32 hero guid low, u32 mail id

# ---------------------------------------------------------------- C2S: trade, dungeons

## C SendPlayerTradeRequest
layout: u64 player guid, u32 1
drives: Trade from the target portrait (DlgTopBar). Server relays S2C 0x0685.

## C SendPlayerTradeAccept
layout: u64 player guid, u32 2
drives: Trade request box (accept).

## C SendPlayerTradeRefuse
layout: u64 player guid, u32 3
drives: Trade request box (refuse), also automatic from HandlePlayerTradeStatus.

## C SendPlayerTradeConfirm
layout: u64 player guid, u32 4, u8 confirmed (lock / unlock)
drives: DlgTrade confirm button.

## C SendPlayerTradeCancel
layout: u64 player guid, u32 5
drives: DlgTrade close/cancel.

## C SendPlayerTradeUpdate
layout: trade offer written by FUN_100071940 from hero+0x8920 (gold and item slots); clears both "locked" flags first
drives: DlgTrade item/gold changes. Server relays S2C 0x0686.
note: [U] field order inside FUN_100071940 not yet read.

## C SendResetInstance
layout: empty
drives: Team settings "reset dungeons". Answer S2C 0x068A.

## C SendSummonRequestAccept
layout: u8 accept
drives: Summon question box. (S2C 0x068B asks.)

## C SendDungeonMode
layout: u8 legendary/heroic mode
drives: Hero::SetLegendDungeon. Answer S2C 0x0691.

## C SendRandDungeonJoinQueue
layout: u32 DungeonQueueType, u32 DungeonSpecificMap
drives: Dungeon finder "Join" (DlgRanDungeonMsg). See dungeon_queue.py.

## C SendRandDungeonSelProfResp
layout: i32 role/profession, u8 accepted
drives: Role pick box after S2C 0x0A08 (DlgSelRanDungeonProf).

## C SendRandDungeonEnterMapConfirmResp
layout: u8 enter
drives: "Dungeon ready" box (CRandDungeon) after S2C 0x0A0B.

## C SendRandDungeonQuitQueue
layout: empty

## C SendRandDungeonGetRewardInfo
layout: u32 DungeonSpecificMap
drives: Dungeon finder reward panel. Answer S2C 0x0A10.

## C SendGetDailyDungeon
layout: u64 hero guid
drives: DlgTabDungeonFinder. Answer S2C 0x0AC5.

## C SendGetPlayerTodayCompleteDun
layout: u64 hero guid
drives: After S2C 0x0AC5. Answer S2C 0x0AC7.

# ---------------------------------------------------------------- C2S: auction (full detail: protocol/auction.py)

## C SendGetAuctionOrderByType
layout: 61-byte query (six u32 code/value pairs, u32 sort, u32 offset, u32 count, u8 ascending); this overload fills only sort/offset/count/ascending

## C SendGetAuctionOfPlayerOrderByType
layout: 61-byte query with the first word 7 (seller guid low condition)

## C SendGetAuctionOfID
layout: 61-byte query, condition (10, auction id), ascending 1

## C SendGetAuctionOfTypeOrderByType
layout: 61-byte query, the 15 u32 arguments in order then u8 ascending

## C SendAddNewAuction
layout: u64 item guid, u32 count, u32 start price, u32 buyout, u32 duration s, u32 category, u32 subcategory

## C SendCancelAuction
layout: u32 auction id

## C SendBidAuction
layout: u32 auction id, u32 amount

## C SendBNAuction
layout: u32 auction id

## C Hero::StartInteractive
layout: C2S 0x0806, empty: open the auction house at an auctioneer (creature flag bit 21). Answer S2C 0x0811.

# ---------------------------------------------------------------- C2S: arena, leaderboards

## C SendArenaGetPlayerData
layout: u64 player guid
drives: PvP window, team settings, watching tabs, and on world entry. Answer S2C 0x0817.

## C SendArenaJoinQueue
layout: i32 arena type (1v1/2v2/3v3 [I])
drives: DlgPVPSetting / DlgTeamSetting join. Answer S2C 0x081D.

## C SendArenaQuitQueue
layout: u32 ArenaType
drives: CArena message box (leave queue). Answer S2C 0x081F.

## C SendArenaReadyResponse
layout: u32 ArenaType, u8 1, u64 (param 3: arena/match id [I]); 13 bytes
drives: CGameSession::UpdateArenaReadyState: the "arena ready" confirmation. Server then S2C 0x0824/0x0821.

## C SendArenaAbort
layout: empty
drives: Leave arena (CArena box, DlgPVPBattleResult close); also auto-sent by HandleArenaGetPlayerData in some states. Answer S2C 0x0815.

## C HandleArenaGetPlayerData
layout: C2S 0x0814 SendArenaAbort-style empty packet sent from inside the S2C 0x0817 handler [C] (state mismatch).

## C SendArenaGetTopPlayerData
layout: i32, i32, i32 (arena type, page start, count [I])
drives: DlgPVPTopList. Answer S2C 0x0819.

## C SendArenaGetSearchFromTopList
layout: str16 player name, u8 (param 3)
drives: DlgPVPTopList search. Answer S2C 0x081B.

## C SendLeaderboardGetData
layout: u16 leaderboard id, u8 page/type
drives: DlgLeaderBoard, DlgActivity, weekly tab. Answer S2C 0x0A71.

## C SendLeaderboardGetInfo
layout: u16 leaderboard id
drives: Own rank (from CLeaderBoard::LoadListFromPacket). Answer S2C 0x0A73.

## C SendLeaderboardGetTimeLeft
layout: u16 leaderboard id, u8
drives: DlgActivity countdown. Answer S2C 0x0A75.

# ---------------------------------------------------------------- C2S: guild, titles, achievements, lotto

## C SendAddGuild
layout: str16 guild name, u64 (param 2), u32 hero update field 3 (hero->fields[3])
drives: DlgGuildCreate "Create". Answer S2C 0x0857.

## C SendQuitGuild
layout: u32 hero guid low, u32 guild id (hero+0x2b40); only when in a guild
drives: Leave guild question. Answer S2C 0x0859.

## C SendGuildInvite
layout: u32 1, str16 player name, u32 guild id
drives: DlgGuildManage / DlgPlayerLink invite. Answer S2C 0x085B to the inviter, S2C 0x085D to the invitee.

## C SendGuildInviteRecv
layout: u32 b, u32 a, u8 accept  (a, b = the two u32 of S2C 0x085D in reverse order: guild id and inviter id [I])
drives: Guild invite question box; auto-decline (accept 0) when the inviter is ignored.

## C SendGuildInviteRespon
layout: u32 b, u32 a, u32 GErrorCode (0xa013 when the hero object is missing)
drives: Sent by HandleGuildInviteRecv when the invite cannot be shown.

## C SendGuildKick
layout: u32 member id, u32 guild id
drives: DlgGuildInteractor kick question. Answer S2C 0x0861.

## C SendGuildRise
layout: u32 member id, u32 new rank, u32 guild id
drives: Promote / make master (DlgGuildInteractor). Answer S2C 0x0863.

## C SendGuildChangeRemark
layout: u32 member id, str16 remark, u32 guild id
drives: DlgGuildInteractor remark edit. Answer S2C 0x0865.

## C SendGuildChangeTitle
layout: u32 rank index, str16 title, u32 guild id
drives: DlgGuildManage rank names. Answer S2C 0x086B.

## C SendGuildChangeTip
layout: str16 notice, u32 guild id
drives: DlgGuildManage guild notice. Answer S2C 0x086D.

## C SendGetGuildMemberInfo
layout: empty
drives: Guild window and every guild change. Answer S2C 0x0869.

## C SendGetGuildInfo
layout: empty (clears the local member count first)
drives: [U] no caller found. Answer S2C 0x0867.

## C SendGetAchievement
layout: u64 hero guid
drives: DlgAchievement open. Answer S2C 0x0899.

## C SendGetPlayerTitles
layout: u64 hero guid
drives: DlgAchievement open. Answer S2C 0x089B.

## C SendChangePlayerTitle
layout: u64 hero guid, u32 title id
drives: Title "use" button (AchDesc). Answer S2C 0x089D.

## C SendGetLottoList
layout: empty
drives: Lotto store page (CStoreLotto). Answer S2C 0x088E.

## C SendOpenLottoBox
layout: u32, u32, u32 (box id, slot, cost type [I])
drives: Open a lotto box (CStoreLotto). Answer S2C 0x0890.

## C SendAcceptLottoItem
layout: u8 accept (param 2), u32 (param 1: prize id [I]); 5 bytes
drives: Keep/decline the prize. Answer S2C 0x0892.

## C SendGetAllLottoItemList
layout: empty
drives: Prize list page. Answer S2C 0x0894.

## C SendClickedLottoHL
layout: empty
drives: Lotto highlight seen (map/world map/toolbar badge). [U] no answer.

# ---------------------------------------------------------------- C2S: appearance, daily, VIP, black market, misc

## C SendGetOutwardInfo
layout: empty
drives: Appearance change NPC (Hero::StartInteractive). Answer S2C 0x0A03.

## C SendChangeOutward
layout: 8 x u32 (params 1..8: the new look: hair, hair colour, face, skin, ... and the price/currency [I])
drives: Appearance change confirm. Answer S2C 0x0A05.
note: [U] order of the eight values: read ChangeOutward's caller next.

## C SendEnterOWTracking
layout: empty
drives: Sent from HandleGetOutwardInfo (appearance screen entered).

## C SendGetDailyEventList
layout: empty
drives: Event list tab and on character login. Answer S2C 0x0AC1.

## C SendGetDailyEvent
layout: empty
drives: DlgEventTab / EventDaily. Answer S2C 0x0AB1 (empty handler).

## C SendGetArenaEvent
layout: empty
drives: DlgArenaTab / EventArena. Answer S2C 0x0AB3 (empty handler).

## C SendGetBlackMarketGoods
layout: empty
drives: Black market open. Answer S2C 0x0AA3.

## C SendGetBlackMarketBidList
layout: empty
drives: Black market "my bids" tab. Answer S2C 0x0AA5.

## C SendGetBlackMarketGoodsBidderList
layout: u8 goods index
drives: DlgBlackMarketBid bidders. Answer S2C 0x0AA7.

## C SendBlackMarketBid
layout: u8 goods index, u8 (param 2), u32 amount, u8 (param 4)
drives: DlgBlackMarketBid bid. Answer S2C 0x0AA1.

## C SendGetVIPQuestReward
layout: u64 hero guid, u32 quest/reward id
drives: DlgVIPActiveness claim. Answer S2C 0x0ACF.

## C SendCheckVIPQuests
layout: u64 hero guid, u8 force (rate-limited to one per 3 s when set) (C2S 0x0ACC)
drives: Character / item windows. Answer S2C 0x0ACD.

## C SendVerifyExchangeCode
layout: u64 hero guid, str16 code (rate-limited to one per 3 s)
drives: Exchange (gift) code box (DlgInputNameIG). Answer S2C 0x0A5C.

## C SendLocalModelPhyMD5
layout: str16 constant "aefff31e50cc293ac21663f89a2b1043" (the argument is only checked to be non-empty); once per session
drives: MD5_Checking. Answer S2C 0x0A5A.

## C SendTrackEvent
layout: [U] analytics event (TrackClientEventType, operator/int, strings); opcode 0x0011
drives: Store, welcome screen, toolbar analytics.
note: Both overloads; layout not yet read.

# ================================================================ S2C: duels (HandleDuel @0x100028074, one handler)

## S 0x0197
layout: u64 challenger guid
drives: Duel request: DlgDuel::Request (accept/decline box). Auto-declines (C2S 0x0198) when the challenger is not visible or ignored.

## S 0x0199
layout: u64 player guid
drives: Chat line, string 0x3e5 with that player's name (the challenge was declined [I]).

## S 0x019A
layout: u64 challenger guid, f32 flag x, f32 flag z
drives: Duel countdown starts: stores the flag position (height from CPhysics::GetHeight) in hero+0x8640, Hero::ResetDuelCountDown; chat line 0x3e2 when the guid is the hero, else 0x3e3 with the opponent's name. Leaving the area sends C2S 0x019F.

## S 0x019B
layout: empty
drives: Chat line with the remaining countdown (Hero::GetDuelCountDown).

## S 0x019C
layout: u64 opponent guid
drives: Duel begins: Hero::SetStartDuel, DlgDuel::StartDuel, chat line 0x3e4.

## S 0x019D
layout: empty
drives: Duel over for the hero: Hero::SetEndDuel, DlgDuel::EndDuel.

## S 0x019E
layout: u64 winner guid, u64 loser guid
drives: Duel result for bystanders: chat line 1000 with both names, only when neither guid is the hero.

## S 0x01A0
layout: empty
drives: Chat line 0x3e9 [U] (duel cancelled / out of range [I]).

## S 0x01A1
layout: str16 winner name, str16 loser name
drives: Duel result line (1000) by name, for players out of sight.

# ================================================================ S2C: arena (IGM::s_arena = CArena)

## S 0x0813
layout: i32 state; values other than 2 and 3 clear the pending ready state (session+0x5f0..0x600)
drives: [U] arena state change; nothing else visible.

## S 0x0815
layout: empty
drives: Clears the ready state, CArena::SetState(0) (arena aborted).

## S 0x0817
layout: u64 player guid; if it is the hero: CArena::LoadPVPModeFromNetpack @0x100174e58: u32 mode, u32 rating/value (CArena+0x10), i32 queue seconds (mode 1 only, *1000). Modes: 0 not queued (reset), 1 queued, 2 in arena, 3 [U], 4 counting down (state 5). If the guid is the player shown in DlgWatching: LoadPVPModeForWatchPlayer skips u32, u32, u32 then FUN_100175024 reads the watched player's stats.
drives: DlgTeamSetting and DlgPVPSetting arena panels; when DlgPVPBattleResult is open and DAT_100fd75d8 < 0 the client closes it and sends C2S 0x0814.

## S 0x0819
layout: CArena::LoadPVPTopListFromNetpack -> FUN_100174c60 (top list) [see FUN_100174c60.c]
drives: DlgPVPTopList refresh / show.

## S 0x081B
layout: DlgPVPTopList::LoadSearchInfo @0x100289b18: u8 auto-page flag, i8 count, count x entry (FUN_100175c28: u64 guid, str16 name, u8 [U], u8 arena type 0 or 2, u32 rank, u16, u32, u64). Entries whose name matches the searched name fill the 1v1 (type 0) or 3v3 (type 2 [I]) slot; with the flag set the client then requests that page of the top list (C2S 0x0818, count 20).
drives: DlgPVPTopList search result.

## S 0x081D
layout: u32 arena type, i32 result: 0 = joined (chat 0x424, CArena::SetPVPMode(type), state 1, arena buttons refresh); errors 0x1001 -> 0x20b3, 0x9001 -> 0x20ae, 0xa005 -> 0x20af, 0xa014 -> 0x20ab, 0xa015 -> 0x20b0, 0xa016 -> 0x20ac, 0xa018 -> 0x20ad, 0xe005 -> 0x20b7, else "Join queue error, error code: %d"
drives: Arena queue join result.

## S 0x081F
layout: u32 (skipped), i32 result: 0 = left the queue (chat 0x42a, closes CArena box 2, state 0); 0xa018 -> 0x20b2, 0xa007 -> 0x20b1, else "Join queue error, error code: %d"
drives: Arena queue leave result; always clears the ready state.

## S 0x0820
layout: CArena::LoadPVPResultFromNetpack @0x1001754f8: u32 (CArena+0x2c8), u32 (+0x2cc), u8 n, n x player record (FUN_100176228, 0x28 bytes each). The hero's index decides the outcome: in the first half = team 1 / win? ([I]: GetMyBattleResult 1 plays the win animation and string 0x436), else 0x437; not listed = 0x435.
drives: DlgPVPResultAnim win/lose animation, result sound, Hero::ShowPVPResult after 5 s.

## S 0x0821
layout: i32 (values other than 2/3 clear the ready state), then CArena::LoadPVPTeamFromNetpack @0x10017528c: i32 n1, n1 x member (FUN_100175374, 0x28 bytes), i32 n2, n2 x member
drives: Arena teams (both sides); hides DlgPVPSetting and DlgPVPTopList.

## S 0x0822
layout: u64 guid, u8 (both skipped)
drives: Nothing [C] (gladiator entered/left).

## S 0x0823
layout: u8 counting, i32 seconds. counting=1 and seconds < 1: state 5, chat 0x430 (fight). counting=1: state 4, countdown timer 30000 - s*1000, DlgNumAnim shows the number when s < 6, else chat 0x42f with the number. counting=0: chat 0x457 with TranslateTime(seconds).
drives: Arena start countdown.

## S 0x0824
layout: u32 arena type, u64 match id, u32 (ready timeout [I])
drives: "Arena ready" confirmation (UpdateArenaReadyState), which answers C2S 0x0812. A repeat for the same match id only refreshes the box.

# ================================================================ S2C: guilds

## S 0x0232
layout: u64 player guid, str16 guild name
drives: Guild name over a player's head (unit+0xe8 string, then a nameplate refresh); players only.

## S 0x0857
layout: i32 result: > 0 = the new guild id (chat 0x347, hero update field 0x42 = id); -3 -> error 0x516; other <= 0 -> error 0x346
drives: DlgGuildCreate result; closes the create window.

## S 0x0859
layout: i32 result (0 = failed, nothing happens)
drives: Left the guild: closes the guild window, field 0x42 = 0, guild info and member count cleared.

## S 0x085B
layout: i32 result, str16 invitee name. 1 = "invited %s" (0x34e); 0x61..0x66 -> errors 0x34f, 0x350, 0x351, 0x352, 0x353, 0x542
drives: Inviter feedback.

## S 0x085D
layout: str16 inviter name, str16 guild name, u32 a (guild id [I]), u32 b (inviter id [I])
drives: Guild invite box (IGM::ReceiveGuildInviteInfo); answer C2S 0x085C (b, a, accept). Ignored inviters are declined at once; with no hero object C2S 0x088C is sent with 0xa013.

## S 0x085E
layout: str16 invitee name, i32 result: 0 = declined (error 0x34c with the name), else accepted (client refreshes members: C2S 0x0868)
drives: Inviter learns the answer.

## S 0x085F
layout: i32 result (non-zero: joined; client sends C2S 0x0868)
drives: Invitee joined.

## S 0x0861
layout: i32 result (non-zero: kicked)
drives: Refresh members (C2S 0x0868), close the guild window, message box 0x34d.

## S 0x0863
layout: str16 member name, u32 (skipped)
drives: Promotion done: marks the guild list dirty and sends C2S 0x0868.

## S 0x0865
layout: str16 remark
drives: Stores the remark on the member being edited in DlgGuildManage (+0x364), sends C2S 0x0868 if the list is open.

## S 0x0867
layout: u32 has guild (0 clears guild info); else GuildInfo (see 0x0869); member count taken from GuildInfo+0xd0
drives: DlgGuildList::SetGuildMemberList, DlgPlayerLink::UpdateGuildInfo.

## S 0x0869
layout: u32 has guild (0 clears guild info and members); else GuildInfo, u32 member count, count x Member. GuildInfo (UnpackGuildInfo @0x10002b87c): u32 guild id, str16 name, 10 x u32 (+0x20..+0x48: [U] level, members, max members, creation date, master id, ...), 4 x { str16 rank title, u32, u32 }, u32 member count (+0xd0), str16 notice (+0xd8). Member (UnpackGuildMemberInfo @0x10002be1c, 0x58 bytes): str16 name, u32 member id (+0x30), str16 remark, u8 (+0x35), u16 level [I] (+0x36), u32, u32, u32 (+0x48..0x50), u8 rank [I] (+0x34), u32 (+0x38), u8 (+0x3c), u8 class [I] (+0x3d), u32 (+0x40), u8 online [I] (+0x44)
drives: Guild window members list (DlgGuildList), player link guild info. Server today sends has-guild 0 (protocol/menus.py).

## S 0x086B
layout: u32 (skipped; no effect)
drives: Title change ack.

## S 0x086D
layout: u32 (skipped; no effect)
drives: Notice change ack.

## S 0x086E
layout: u32 (skipped), str16 a, str16 b, str16 c, u32 n (shared by 0x086E..0x0873 and 0x0876, HandleGuildMsg @0x100027830)
drives: Guild channel system line (IGM msg type 4), format string 0x543 with the names; refreshes members if the guild list is open.

## S 0x086F
layout: as 0x086E; string 0x544 (TextParser formatted)

## S 0x0870
layout: as 0x086E; string 0x545 with a, b, c (c is replaced when empty and n < 4)

## S 0x0871
layout: as 0x086E; string 0x546

## S 0x0872
layout: as 0x086E; string 0x547

## S 0x0873
layout: as 0x086E; string 0x548

## S 0x0876
layout: as 0x086E; string 0x67c

# ================================================================ S2C: loot, items, bank

## S 0x0302
layout: u64 corpse guid, u32 loot slot, u64 item guid
drives: IGM::RemoveLootItem when DlgLoot shows that corpse.

## S 0x0303
layout: u64 object guid, i32 loot state. Creatures: stored at unit+0x6e4; state 2 with a pending personal-loot session opens PersonalLoot::Open. Static objects (type bits 0x12): stored at +0x658.
drives: Corpse/chest lootable sparkle and personal loot opening.

## S 0x0305
layout: u64 static object guid, u8 lootable
drives: StaticObject::RefreshLootState; when 0 and DlgLoot shows that object, the loot window closes (DlgLoot::CancelLoot).

## S 0x0306
layout: u64 corpse guid, i32 loot slot, u8 n, n x { u64 player guid, str16 name }
drives: Master-loot assignment list (DlgLootAssign) for the item in that slot; shown only when DlgLoot shows that corpse and the hero is the master looter.

## S 0x0308
layout: str16 player name
drives: Error 0x207d with the name (cannot assign the item to that player).

## S 0x0309
layout: u64 corpse guid, u32 (skipped), u64 (skipped item guid), item body (Item::LoadFromCreatePacket; see docs/ITEM_PACKET.md)
drives: Group loot roll window (DlgLootDice::SetItem); answer C2S 0x030A.

## S 0x030B
layout: u64 corpse guid, i32 loot slot
drives: Roll over: DlgLoot::SetItemStatus(slot, 0).

## S 0x030E
layout: ItemStorage::LoadFromBankPacket @0x1001216fc: u32 (storage+0xf00: bank size [I]), u32 (+0xf04 [U]), i32 n, n x { u64 item guid, item body (CreateItemByPacket: the 0x0094 item body without its guid) }; items go into their slot (< 0x1d1) if it is empty
drives: Bank contents (after C2S 0x030D), then the bag UI refresh.

## S 0x030F
layout: u8 open
drives: Show/hide the bank window (DlgStorageBox vfunc +0x88).

## S 0x0312
layout: u64 item guid, u32 old slot (fast path when slot < 0x1d1 holds that guid), i32 new slot
drives: ItemStorage::SwapItem then the hero's inventory refresh (server-driven move).

## S 0x0317
layout: u32 request kind (0x2b = DlgGoodsDesc tooltip, 0x1c = DlgItemInfo), u64 item guid (used for kind 0x1c)
drives: Item tooltip after C2S 0x0316: reloads the shown item's proto (and its spells), then ShowItemInfo.

## S 0x031D
layout: u32 slot (< 0x1d1), u64 item guid, u32 bind flags
drives: Item update field 7 (bound state).

## S 0x031E
layout: u32 error code (GetErrorMessage)
drives: Red error line for item actions.

## S 0x031F
layout: u32 slot, u64 item guid, i32 enchant spell id, i32 duration ms
drives: Item::SetSpellProperty (temporary enchant with expiry now + duration).

## S 0x0320
layout: u32 slot, u64 item guid
drives: Removes the item's enchant (SetSpellProperty(0, 0)).

## S 0x0321
layout: u32 n (1 or 2), n x { u32 spell id, u32 level }, i32 kind
drives: "Learn %s first" style error listing the required spells/levels (strings 0x6b4 / 0x208e, 0x289 / 0x65c).

## S 0x0323
layout: u32 item entry (read without a bounds check)
drives: CCoolDownMgr::RemoveItemCoolDown.

## S 0x032D
layout: u32 or u32 + u32 (only skipped; no effect)
drives: Nick buy response: nothing visible [C].

## S 0x032F
layout: u32, u8 (only skipped; no effect)
drives: Nick buy confirm response: nothing visible [C].

# ================================================================ S2C: chat

## S 0x0422
layout: empty
drives: Chat line 0x597 (sending too fast: server chat cooldown).

## S 0x0424
layout: empty (handler only prints "CGameSession::HandleChatUIConfigUpdate_Resp")
drives: Ack of C2S 0x0423.

## S 0x0426
layout: read by DlgChatPlayerInfo::HandleChatGetPlayerInfo [U] (not yet decompiled)
drives: Player info popup from a chat name (answer to C2S 0x0425).

# ================================================================ S2C: trade (PlayerTradeTargetData at hero+0x8998)

## S 0x0685
layout: u64 player guid, i32 status, then for status 4: u8 locked
drives: DlgTrade state. 1 = trade request from that player (DlgTrade::TradeRequest; ignored players are refused with C2S 0x0687/3). 2 = trade opened with that player (resets both offers, shows DlgTrade). 3 = refused (error 0x40f). 4 = the other side locked (u8 1) / unlocked (u8 0; also clears our lock); DlgTrade::UpdateItem. 5 = cancelled (closes, error 0x410). 6 = u32 (skipped), closed (error 0x411, trade done [I]). 7 = closed with error 0x412.

## S 0x0686
layout: u64 gold [I] (+0x8998), u32 (+0x89a0), i32 n, n x { u32 trade slot (0..5), u64 (skipped item guid), item body (Item vfunc +0x18 = LoadFromCreatePacket) }
drives: The other player's offer in DlgTrade (DlgTrade::UpdateItem); clears their lock flag.

# ================================================================ S2C: gems (DlgGemEmbed / CGemCombined)

## S 0x0A7D
layout: i32 result (1 = ok, else "unlock error %d"), then on ok: u32 bag slot (< 0x1d1), i32 socket number (1-based)
drives: Unlocks the socket (item+0xac[socket-1] = 0), inventory refresh, DlgGemEmbed::HandleServerMsg.

## S 0x0A7E
layout: i32 result (4 = ok, 0x11 = error 0x828, else "embed error %d"), then on ok: u32 bag slot, i32 socket number (1-based), u32 gem entry
drives: Writes the gem into item+0xac[socket-1]; inventory refresh; DlgGemEmbed::HandleServerMsg.

## S 0x0A7F
layout: i32 result (10 = ok, 9 = error 0x20d8, else "remove gem error %d"), then on ok: u32 bag slot, i32 socket number (1-based)
drives: Clears the socket; inventory refresh; DlgGemEmbed::HandleServerMsg.

## S 0x0A80
layout: u32 result code
drives: CGemCombined::_ShowErrMsg(code) (combine result / error text).

# ================================================================ S2C: black market (CBlackMarketData)

## S 0x0AA1
layout: u8 success. 1: CBlackMarketData::LoadFromPacketBidSuccess @0x100189eb4: u8 goods index, u32 new top bid, u8 (1 = not the hero's own bid [I]); message 0x801, or 0x802 when that returns non-zero. 0: u8 (skipped), u8 reason (0 -> 0x20db, else 0x20dd), u8 (skipped), u8 kind (2 -> 0x823 instead)
drives: Bid result message box; DlgBlackMarket refresh. The hero's name is stored as the top bidder unless the last flag is set ("*****" otherwise).

## S 0x0AA3
layout: CBlackMarketData::LoadGoodsFromPacket @0x1001899fc: exactly 8 x goods { u8 index, u32 item entry, u8, u8 (skipped), u8 list (0 = second list at +0x20, else first at +0x08), u32 current bid, str16 top bidder }, then u32 (+0x38: time left / refresh [I])
drives: Black market goods (DlgBlackMarket shows or refreshes; DlgBlackMarketBid content).

## S 0x0AA5
layout: CBlackMarketData::LoadFromPacketBidList @0x10018a254: u8 n, u32 (+0x38), n x { u8 goods index, u32 item entry, u8, u8 (skipped), u8, u32, u32 my bid, str16 bidder }
drives: "My bids" tab.

## S 0x0AA7
layout: CBlackMarketData::LoadFromPacketBidderList @0x10018a770: u8 goods index, u8 n, n x { str16 bidder name, u32 bid }; the first entry also becomes the goods' top bid/bidder
drives: DlgBlackMarketBidderList, DlgBlackMarketBid, DlgBlackMarket refresh.

## S 0x0AA9
layout: u32 item entry (read; formatted as item link 0x822 with prefix 0)
drives: Chat line: you were outbid on that item.

# ================================================================ S2C: lotto (CStoreLotto at STOREM+0x240 -> +0x338)

## S 0x088E
layout: CStoreLotto::UpdateLottoList @0x1002d5138: u8 free-chance flag, i32 n (clamped 0..3), n x { u8 box kind, i32 price (0 = free), i32 (stored at +0x18 later), i32 (+0xc) }
drives: Lotto boxes on the store page; a free box (price 0) on a level 70+ hero raises the lotto hint (TeachMgr 0x27). Cancels the store UIWait. Server today: count 0 (protocol/menus.py).

## S 0x0890
layout: CStoreLotto::HandleOpenLottoBox @0x1002d57bc: i32 result, u32 prize item entry, u32 (+0x58c), u8 auto-accept. Results: 0x6000 ok (prize box "you got %s" 0x630 with the item tooltip; unknown entry -> 0x631; when the flag is 0 the client asks to keep it: QuestionAcceptLottoItem 0x632, answered with C2S 0x0891), 0x6004 list changed (0x63e, re-request), 0x6010 not enough currency (opens the store, 0x8cf), 0x6023 -> 0x20bf, 0x9001 -> 0x122, else 0x62f with the code
drives: Lotto opening animation (SetEffectState) and result boxes.

## S 0x0892
layout: CStoreLotto::HandleAcceptLottoItem @0x1002d6740: i32 result, u32 item entry. 0x6000 -> 0x63a, 0x6004/0x601e -> 0x63b, 0x601d -> 0x63c (with the item name)
drives: Prize accepted / declined message; re-enables the store close button.

## S 0x0894
layout: CStoreLotto::UpdateAllLottoItemList @0x1002d537c: i32 n (up to 3 boxes), n x { i32 m, m x u32 item entry } (the last three entries of each box are kept as its highlight)
drives: Prize list per lotto box.

## S 0x0A58
layout: str16 player name, u32 (skipped), u32 item entry, u32 (skipped)
drives: Lotto prize announcement: builds the item name; [U] the message call was not decompiled (function ends in an abort path).

# ================================================================ S2C: personal loot

## S 0x0B11
layout: PersonalLoot::Receive @0x100052a68: the whole remaining payload is copied (20..13016 bytes accepted), u8 version (4, or 5 when DAT_100fdb560 == 0), u8 action (6 ignored), then FUN_100053110 parses the session record (u64 corpse guid, u64 item/session, u32 request id, ...) [U]
drives: Personal loot sessions: claim / reroll states, Creature::RefreshLootState, RefreshPersonalLootUI; may answer with C2S 0x0B10 action 4 (within 10 m) or C2S 0x0300 (open the corpse).
note: Read FUN_100053110 for the exact record (not yet decompiled).

# ================================================================ S2C: character services, account, VIP

## S 0x0042
layout: i32 result
drives: Rename result: in game DlgInputNameIG::RenameRequestOver(result); on character select DlgCreatePlayer::ChangeCharacterNameResult (rename dialog mode 2) or ChangeServerChangeNameResult.

## S 0x005A
layout: u32 (skipped), str16 (read, unused)
drives: Top-up state: only re-enables a character-select button (+0x320 widget).

## S 0x005C
layout: empty
drives: Gift bag received: message box 0x8ca on the store, re-enables the character-select button.

## S 0x0071
layout: payload 0..0x800 bytes: i32 (1 = reply to our request), i32 request seq (must equal the last C2S 0x0070 seq), i32 p1 (1 buy / 2 list / 0 info), i32 shop id, u32 item/package id, u32 status (< 7; 6 = done), i32 (hero stones), i32 (7..10: unlock tier), i32 (count), str16 token (< 33 bytes, kept for the next C2S 0x0070), u32 n, n x u32 (n <= 256; must fill the rest exactly)
drives: Account shop replies: chat sticker purchase (message 0x768 with the package name; HandleBuyChatSticker with a synthesized 0x0A61 packet), unlock-character cost (DlgStore::s_unlockCharacterCost 10/20/40 and s_heroStone), DlgCreatePlayer::UnLockLastCharacter.

## S 0x0A01
layout: i32 days (streak), then for i in 0..6 where i < days or i == 6: u32 item entry (reward of that day)
drives: Daily login bonus window data (DlgDailyBonus: s_bHasDailyBonus, s_dailyBonusDays, item icons).

## S 0x0A03
layout: ChangeOutward::LoadOWInfoFromNetpack @0x1000dd5bc (needs >= 8 bytes): u32 price A, u32 price C (values above 0x7fffffff mean -1 / not allowed); optional: u32 magic 0x3150574f ("OWP1"), u32 price B. The shown price is A, B or C depending on which part of the look changed.
drives: Opens the appearance changer (closes other windows, switches to the LGM character scene) and sends C2S 0x0A06.

## S 0x0A05
layout: i32 result: 0x500d = success (message 0x6e6, then "relogin" box ShowReloginMsg); 0x1002 -> 0x6e7; else 0x6e8
drives: Appearance change result (cancels the UIWait).

## S 0x0AC9
layout: i32 result: 1 = u64 character guid, then VIP info (Player::LoadFromVipInfoPacket via DlgCreatePlayer::SetPlayerVipInfo) and message 0x873 / 0x874 (new or extended); 2 = not enough currency (opens the store); always closes store dialog 9
drives: VIP purchase result.

## S 0x0ACB
layout: Player::LoadFromVipInfoPacket @0x10013286c: u32 (+0x6dc), u32 (+0x6e0), u32 VIP exp (+0x6e4), u32 exp for next level (+0x6e8), u32 (+0x6ec), u32 VIP level (+0x6f0) (only when the payload is not empty)
drives: Hero VIP status.

## S 0x0ACD
layout: u64 (skipped), u32 n, n x { u32 quest id, u32 progress, u32 target, u32 reward, u32 state } (20 bytes; DlgVIPActiveness::s_VIPQuests), then u8 open (missing or 1 shows DlgVIPActiveness)
drives: VIP activity quests list.

## S 0x0ACF
layout: empty payload means nothing; else u64 (skipped), i32 VIP level, u32 VIP exp, u32 exp for next level, u32 quest index (marked claimed)
drives: VIP reward claimed: DlgVIPActiveness exp bar animation / level up.

## S 0x0A5C
layout: i32 result: 0 -> 0x8bb, 1 -> 0x8bc, 2 -> 0x8bd, 3 -> 0x8be, 4 -> 0x8bf, 5 -> 0x8c0, 6000 -> 0x8c1 (success: also closes the code input box)
drives: Exchange code result message box.

# ================================================================ S2C: dungeon finder (IGM::s_randDungeon = CRandDungeon)

## S 0x0A08
layout: u32 queue type, u32 dungeon map
drives: Role pick box (CRandDungeon state 0, SetType, message box 3). Without an IGM the client answers C2S 0x0A09 (0, false) at once.

## S 0x0A10
layout: CRandDungeon::LoadSpecDunRewardInfoFromPacket @0x100391570: i32 dungeon index (into the 32-byte dungeon list), u32 reward A (+0x18), u32 reward B (+0x1c)
drives: Reward panel of DlgTeamSetting's dungeon finder when that dungeon is selected.

## S 0x0A12
layout: empty
drives: CRandDungeonDlg::InitRanDunBtnState (refresh the finder buttons).

## S 0x0A13
layout: i32 confirmed players (no bounds check)
drives: DlgRanDunWait::UpdatePlayers (how many accepted the "enter?" box).
