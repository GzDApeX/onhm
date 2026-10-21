"""PvP packets: duels (0x019x), PvP zones (0x01A2), the arena (0x08xx) and the weekly tournament
leaderboards (0x0A7x). Tags: [C] read from the client code at the address given, [I] inferred,
[U] unknown. Strings are the client's string.bin/strings/en.bar ids (CStringManager::GetString).

Duels
C2S 0x0196 SendRequestDuelWithTarget @0x10002c450   u64 target (the hero's selected unit; only
           sent for a Player, "You have asked %s to duel." 0x3e0)                         [C]
C2S 0x0198 SendAnswerDuelRequest @0x10002c1f4       u64 requester, u8 accept, u8 answered (the
           dialog DlgDuel::MsgBoxCallback @0x10020db3c sends (guid, yes, 1); HandleDuel declines
           by itself with (guid, 0, 0) when the requester is unknown, (guid, 0, 1) when masked)  [C]
C2S 0x019F SendDuelOutOfRange @0x10002c674          empty: DlgDuel::MsgTimerCallback once the
           hero stayed outside the duel area (Hero::IsOutOfDuelArea @0x100118ddc: 40 m from the
           flag, back inside under 38 m)                                                   [C]
C2S 0x01A2 SendIsEnterPVPZone @0x10002c34c          u8 entered, u32 zone                   [C]
           (no caller found in the iOS build; CHintCondition::Handler_PVP_Zone is empty)   [U]
S2C HandleDuel @0x100028074, one handler for all of them                                   [C]
    0x0197 request    u64 requester -> DlgDuel::Request: "%s wants to duel with you." (0x3e1)
                      yes/no box with a 10 s timer
    0x0199 refused    u64 unit: "%s refused to duel with you." (0x3e5)
    0x019A accepted   u64 accepter, f32 x, f32 z: the duel flag (Hero+0x8640, y from the
                      ground); "You have accepted this duel. It will start in 5 seconds..." when
                      the guid is the hero (0x3e2), else "%s has accepted..." (0x3e3)
    0x019B            empty: prints Hero::GetDuelCountDown (the out-of-area countdown)
    0x019C start      u64 opponent -> Hero::SetStartDuel (Hero+0x8638), "Start!" (0x3e4)
    0x019D end        empty -> Hero::SetEndDuel, DlgDuel::EndDuel
    0x019E defeated   u64 winner, u64 loser: "%s just defeated %s in a duel!" (1000), shown
                      only when the hero is neither
    0x01A0 canceled   empty: "Duel has been canceled." (0x3e9)
    0x01A1 defeated   str16 winner, str16 loser: the same line by names
Hostility [C]: Hero::IsHostile @0x100118e84 treats the duel opponent (Hero+0x8638) as hostile
when both units have update field 0x43 bit 8; any Player whose team (Unit+0x3b8, S2C 0x009B
HandleChangeFaction @0x100024a24: u64 guid, u32 team) is >= 4 and differs from the hero's is
hostile too, and Unit::CanAttack @0x10014ebec allows attacking a unit of another team.

Arena (CArena = IGM::s_arena, CGameSession+0x5f0 ready state)
C2S 0x081C SendArenaJoinQueue @0x100062fec          u32 arena type (DlgPVPSetting::onClicked
           @0x100288b60 sends 0 and 2)                                                     [C]
C2S 0x081E SendArenaQuitQueue @0x1000630e0          u32 arena type                         [C]
C2S 0x0812 SendArenaReadyResponse @0x1000631d4      u32 type, u8 1, u64 match id: sent by
           UpdateArenaReadyState @0x10006335c by itself once 0x0824 arrived and the hero is in
           the game (no question to the player)                                            [C]
C2S 0x0814 SendArenaAbort @0x1000634a8              empty: "Give up" (0x432), or 30 s after the
           result window (CArena::Update @0x100174ba4)                                     [C]
C2S 0x0816 SendArenaGetPlayerData @0x100062ef8      u64 player (on every map entry and when the
           PvP window opens)                                                               [C]
C2S 0x0818 SendArenaGetTopPlayerData @0x100063588   u32 type, u32 start, u32 count (0, 20)  [C]
C2S 0x081A SendArenaGetSearchFromTopList @0x1000636e0  str16 name, u8 jump                 [C]
Types [C strings 0x421..0x423, 0x443..0x445]: 0 = 2 v 2, 1 = 3 v 3, 2 = 4 v 4.
S2C 0x081D HandleArenaJoinQueueResp @0x100063b94    u32 type, i32 code: 0 = "Queue up
           successful." (0x424) and CArena state 1 (queued); else an error string (0x1001,
           0x9001, 0xa005, 0xa014..0xa018, 0xe005)                                          [C]
S2C 0x081F HandleArenaQuitQueueResp @0x100063e40    u32 type, i32 code: 0 = "Arena queue has
           been quit." (0x42a), state 0 (0xa007 / 0xa018 errors)                           [C]
S2C 0x0817 HandleArenaGetPlayerData @0x1000638cc    u64 guid (the hero's: its own data, else
           the watched player's), then CArena::LoadPVPModeFromNetpack @0x100174e58:
           u32 mode (0 none, 1 queued, 2 / 3 matched / waiting to enter, 4 fighting), u32 type,
           i32 seconds queued, FUN_100175024: u16 arena points [I], u8 n, n x record (type 0 and
           2 are kept), u16 points cap [I] (default 1500)                                  [C]
S2C 0x0821 HandleArenaInfo @0x10006414c             u32 mode, then CArena::LoadPVPTeamFromNetpack
           @0x10017528c: u32 n, n x member, u32 m, m x member (red, blue: 0x42d / 0x42e);
           member FUN_100175374 = u64 guid, str16 name, u8 class [I], u32 level [I]        [C]
S2C 0x0823 HandleArenaCountDown @0x100064200        u8 flag, i32 seconds: flag bit 0 = the start
           countdown ("Battle will start in %s second(s)." 0x42f, big numbers under 6, state 4;
           0 = "Battle start!" 0x430, state 5), else "Battle time remaining: %s" (0x457)    [C]
S2C 0x0820 HandleArenaResult @0x1000645b8 -> CArena::LoadPVPResultFromNetpack @0x1001754f8:
           u32 [U], u32 [U], u8 n, n x result (FUN_100176228). The hero won when it is in the
           first half of the list (VICTORY 0x435 / DEFEAT 0x436 animation); Hero::ShowPVPResult
           5 s later                                                                       [C]
           result = u64 guid, u8 class [I], u8 team [I], u32 damage, u32 healing, u16 kills,
           u16 survival seconds, u16 arena points gained (CArena::GetMyThisRoundGainedArenaPoint
           @0x100175904 reads it) [C], i32 rating change, u32 rating (labels 0x439..0x43f) [I]
S2C 0x0824 HandleArenaEnterMapConfirm @0x10006406c  u32 type, u64 match id, u32 seconds    [C]
S2C 0x0815 HandleArenaAbort @0x100064770            empty: ready state cleared, CArena state 0
S2C 0x0819 HandleArenaGetTopPlayerData @0x1000647c0 -> FUN_100174c60: u32 type (0 / 2),
           u32 total (ScrollCycle::SetItems), u32 start index, i32 n, n x record           [C]
S2C 0x081B HandleArenaGetSearchFromTopList -> DlgPVPTopList::LoadSearchInfo @0x100289b18:
           u8 jump, i8 n, n x record; with jump the list scrolls to the found rank - 7    [C]
Record (FUN_100175c28, 0x38 bytes): u64 guid, str16 name, u8 class (class icon, DlgPVPTopList
displayCallback @0x10028ba70) [C], u8 arena type [C], u32 rank (0-based; the search scrolls to
it) [C], u16 level [I], u32 rating [I], u16 wins, u16 draws, u16 losses (games = their sum,
"%d%%" win rate; DlgPVPSetting::UpdateArenaPlayerDisplay @0x1002880c4) [C order, I names],
u16 [U].

Leaderboards: the weekly tournaments (CLeaderBoard; theme names DlgLeaderBoard::GetLBThemeName
@0x10024fe88 from the table at 0x100d132e4): 0 Dungeon, 1 Daily Quest, 2 Honor, 3 Epic Loot,
4 Treasure, 5 Arena Point, 6 Attraction, 8 Arena (7 has no name).
C2S 0x0A70 SendLeaderboardGetData @0x100042fd4      u16 board, u8 [U] (0 from ShowTab)      [C]
C2S 0x0A72 SendLeaderboardGetInfo @0x1000430cc      u16 board                              [C]
C2S 0x0A74 SendLeaderboardGetTimeLeft @0x1000431c0  u16 board, u8 [U]                      [C]
S2C 0x0A71 HandleLeaderboardGetData @0x100029ed8 -> CLeaderBoard::LoadInfoFromPacket @0x100349c38:
           header (FUN_100349100: u16 board, u16 [U], u32 x 12 [U], 5 x (u32 item, u32 x 3)
           rewards (item 0 = none), u8, u8, u8 [U]), u32 seconds left, u16 n, u16 m,
           n + m x entry. Board ids < 1000 go to DlgLeaderBoard                            [C]
           entry (FUN_10034acac) = u64 guid, u32 value, str16 name, u8 class [I], str16 guild [I],
           u32 rank [I]
S2C 0x0A73 HandleLeaderboardGetInfo -> LoadSelfInfoFromPacket @0x10034bb60: u16 board, u32 the
           hero's own value                                                                [C]
S2C 0x0A75 HandleLeaderboardGetTimeLeft -> DlgActivity::LoadDataFromPacket @0x1001b5300:
           u16 board, u32 seconds left                                                     [C]
"""
from dataclasses import dataclass

from .packet import PacketReader, PacketWriter

# duels
C_DUEL_REQUEST, C_DUEL_ANSWER, C_DUEL_OUT_OF_RANGE, C_PVP_ZONE = 0x0196, 0x0198, 0x019F, 0x01A2
DUEL_REQUEST, DUEL_REFUSED, DUEL_ACCEPTED, DUEL_COUNTDOWN = 0x0197, 0x0199, 0x019A, 0x019B
DUEL_START, DUEL_END, DUEL_DEFEATED, DUEL_CANCELED, DUEL_DEFEATED_NAMES = 0x019C, 0x019D, 0x019E, 0x01A0, 0x01A1
CHANGE_FACTION = 0x009B
DUEL_SECONDS = 5                 # [C] "It will start in 5 seconds..." (0x3e2 / 0x3e3)
DUEL_AREA = 40.0                 # [C] Hero::IsOutOfDuelArea
DUEL_FLAG = 8                    # [C] update field 0x43 bit tested by Hero::IsHostile
F_PVP_FLAGS = 0x43

# arena
C_ARENA_READY, C_ARENA_ABORT, C_ARENA_PLAYER_DATA = 0x0812, 0x0814, 0x0816
C_ARENA_TOP_LIST, C_ARENA_SEARCH, C_ARENA_JOIN, C_ARENA_QUIT = 0x0818, 0x081A, 0x081C, 0x081E
ARENA_STATE, ARENA_ABORT, ARENA_PLAYER_DATA, ARENA_TOP_LIST = 0x0813, 0x0815, 0x0817, 0x0819
ARENA_SEARCH, ARENA_JOIN, ARENA_QUIT, ARENA_RESULT = 0x081B, 0x081D, 0x081F, 0x0820
ARENA_INFO, ARENA_GLADIATOR, ARENA_COUNTDOWN, ARENA_ENTER_CONFIRM = 0x0821, 0x0822, 0x0823, 0x0824
MODE_NONE, MODE_QUEUED, MODE_MATCHED, MODE_ENTERING, MODE_FIGHTING = 0, 1, 2, 3, 4
TYPES = {0: 2, 1: 3, 2: 4}       # [C strings] arena type -> players per team
OK = 0
ERR_JOIN = 0x9001                # [U] meaning; the client shows its string 0x20ae
ERR_QUIT = 0xa007                # [U] meaning; string 0x20b1

# leaderboards
C_LB_DATA, C_LB_INFO, C_LB_TIME_LEFT = 0x0A70, 0x0A72, 0x0A74
LB_DATA, LB_INFO, LB_TIME_LEFT = 0x0A71, 0x0A73, 0x0A75
BOARDS = {0: 'Dungeon', 1: 'Daily Quest', 2: 'Honor', 3: 'Epic Loot', 4: 'Treasure',
          5: 'Arena Point', 6: 'Attraction', 8: 'Arena'}


# -- duels ---------------------------------------------------------------------------------
def parse_guid(payload: bytes) -> int:
    return PacketReader(payload).u64()


def parse_duel_answer(payload: bytes):
    """-> (requester guid, accepted, answered)"""
    r = PacketReader(payload)
    guid, accept = r.u64(), r.u8()
    answered = r.u8() if r.remaining() else 0
    return guid, bool(accept), bool(answered)


def parse_pvp_zone(payload: bytes):
    r = PacketReader(payload)
    return bool(r.u8()), r.u32()


def build_guid(guid: int) -> bytes:
    return PacketWriter().u64(guid).bytes()


def build_duel_accepted(accepter: int, flag) -> bytes:
    """`flag`: (x, y, z) of the duel flag; the client takes y from the ground."""
    return PacketWriter().u64(accepter).f32(flag[0]).f32(flag[2]).bytes()


def build_duel_defeated(winner: int, loser: int) -> bytes:
    return PacketWriter().u64(winner).u64(loser).bytes()


def build_duel_defeated_names(winner: str, loser: str) -> bytes:
    return PacketWriter().str16(winner).str16(loser).bytes()


def build_change_faction(guid: int, team: int) -> bytes:
    return PacketWriter().u64(guid).u32(team).bytes()


# -- arena ---------------------------------------------------------------------------------
@dataclass
class Record:
    """A player's arena standing in one arena type (top lists, player data)."""
    guid: int
    name: str
    klass: int = 0
    arena_type: int = 0
    rank: int = 0
    level: int = 0
    rating: int = 1500
    wins: int = 0
    draws: int = 0
    losses: int = 0

    def write(self, w: PacketWriter) -> PacketWriter:
        return (w.u64(self.guid).str16(self.name).u8(self.klass).u8(self.arena_type).u32(self.rank)
                .u16(self.level).u32(self.rating).u16(self.wins).u16(self.draws).u16(self.losses).u16(0))


def read_record(r: PacketReader) -> Record:
    rec = Record(r.u64(), r.str16(), r.u8(), r.u8(), r.u32(), r.u16(), r.u32(), r.u16(), r.u16(), r.u16())
    r.u16()
    return rec


def parse_arena_type(payload: bytes) -> int:
    return PacketReader(payload).u32()


def parse_ready(payload: bytes):
    """-> (arena type, accepted, match id)"""
    r = PacketReader(payload)
    return r.u32(), bool(r.u8()), r.u64()


def parse_top_list(payload: bytes):
    """-> (arena type, start, count)"""
    r = PacketReader(payload)
    return r.u32(), r.u32(), r.u32()


def parse_search(payload: bytes):
    r = PacketReader(payload)
    return r.str16(), bool(r.u8())


def build_join(arena_type: int, code: int = OK) -> bytes:
    return PacketWriter().u32(arena_type).i32(code).bytes()


build_quit = build_join


def build_player_data(guid: int, mode: int, arena_type: int = 0, seconds: int = 0, records=(),
                      points: int = 0, points_cap: int = 1500) -> bytes:
    w = PacketWriter().u64(guid).u32(mode).u32(arena_type).i32(seconds)
    records = list(records)
    w.u16(points).u8(len(records))
    for rec in records:
        rec.write(w)
    return w.u16(points_cap).bytes()


@dataclass
class Member:
    guid: int
    name: str
    klass: int = 0
    level: int = 1


def build_arena_info(mode: int, red, blue) -> bytes:
    w = PacketWriter().u32(mode)
    for team in (red, blue):
        team = list(team)
        w.u32(len(team))
        for m in team:
            w.u64(m.guid).str16(m.name).u8(m.klass).u32(m.level)
    return w.bytes()


def build_countdown(seconds: int, start: bool = True) -> bytes:
    return PacketWriter().u8(1 if start else 0).i32(seconds).bytes()


@dataclass
class Result:
    guid: int
    klass: int = 0
    team: int = 0
    damage: int = 0
    healing: int = 0
    kills: int = 0
    survival: int = 0
    points: int = 0
    rating_change: int = 0
    rating: int = 1500


def build_result(results) -> bytes:
    """`results`: the winning team first (the client compares the hero's index with n / 2)."""
    results = list(results)
    w = PacketWriter().u32(0).u32(0).u8(len(results))
    for x in results:
        (w.u64(x.guid).u8(x.klass).u8(x.team).u32(x.damage).u32(x.healing).u16(x.kills)
         .u16(x.survival).u16(x.points).i32(x.rating_change).u32(x.rating))
    return w.bytes()


def build_enter_confirm(arena_type: int, match_id: int, seconds: int) -> bytes:
    return PacketWriter().u32(arena_type).u64(match_id).u32(seconds).bytes()


def build_top_list(arena_type: int, total: int, start: int, records) -> bytes:
    records = list(records)
    w = PacketWriter().u32(arena_type).u32(total).u32(start).i32(len(records))
    for rec in records:
        rec.write(w)
    return w.bytes()


def build_search(jump: bool, records) -> bytes:
    records = list(records)
    w = PacketWriter().u8(1 if jump else 0).u8(len(records))
    for rec in records:
        rec.write(w)
    return w.bytes()


# -- leaderboards --------------------------------------------------------------------------
def parse_board(payload: bytes) -> int:
    return PacketReader(payload).u16()


@dataclass
class Entry:
    guid: int
    value: int
    name: str
    klass: int = 0
    guild: str = ''
    rank: int = 0


def build_board(board: int, seconds_left: int, entries, own=()) -> bytes:
    """0x0A71: an empty header (no rewards), the top list and a second list (`own`: the hero's
    own entry when it is not in the top list [I])."""
    w = PacketWriter().u16(board).u16(0)
    for _ in range(12):
        w.u32(0)
    for _ in range(5 * 4):
        w.u32(0)
    w.u8(0).u8(0).u8(0)
    entries, own = list(entries), list(own)
    w.u32(seconds_left).u16(len(entries)).u16(len(own))
    for e in entries + own:
        w.u64(e.guid).u32(e.value).str16(e.name).u8(e.klass).str16(e.guild).u32(e.rank)
    return w.bytes()


def build_board_self(board: int, value: int) -> bytes:
    return PacketWriter().u16(board).u32(value).bytes()


def build_time_left(board: int, seconds: int) -> bytes:
    return PacketWriter().u16(board).u32(seconds).bytes()
