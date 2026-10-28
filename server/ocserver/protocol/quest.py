"""Quest packets. Little endian; every field is written explicitly.

Client flow [C] (ONHMClient, arm64):
  * Quest givers are not a creature+0x630 flag: Hero::StartInteractive @0x1001126f8 counts the
    quest option when the creature's QuestStatus (vt+0x310, set by 0x0454 SetGiverStatus) is
    non-zero. Quest only -> C2S 0x0442 Hero::SendGetQuests(target, 0); quest + gossip/vendor ->
    DlgTopBar::StartMenuInteractive @0x100313458, whose quest entry also sends 0x0442.
  * S2C 0x0453 lists several quests (DlgQuestList); picking one sends 0x0442 with its entry.
  * S2C 0x0455 opens DlgQuest. "Accept" sends 0x0446 (status 4/5), "Complete" sends 0x0447
    (status 6/7), cancel/close sends 0x0445 (DlgQuest::onClicked @0x1002920e8).
  * S2C 0x0456 adds the QuestLog, 0x044C..0x044F update it, 0x0458 removes it as completed.
    After 0x0456 and 0x0458 the client sends 0x0444 (u64 hero guid).
QuestStatus [C] Creature::GetHeadIconName @0x100104148: 1 low level, 3 unfinished,
4/5 available, 6/7 finished; 0 draws no quest icon. 5 and 7 are [U] variants of 4 and 6.
"""
import struct

from .npc import build_merchandise_item
from .packet import PacketReader, PacketWriter

STATUS_NONE = 0
STATUS_LOW_LEVEL = 1
STATUS_INCOMPLETE = 3
# [C] Creature::GetHeadIconName @0x100104148: 4 ui_head_questavailable_special (the purple mark),
# 5 ui_head_questavailable, 6 ui_head_questfinished_special, 7 ui_head_questfinished. The special
# marks are for daily/repeatable quests (quests.tbl col 14 flags 2/4) [I].
STATUS_AVAILABLE_SPECIAL = 4
STATUS_AVAILABLE = 5
STATUS_COMPLETE_SPECIAL = 6
STATUS_COMPLETE = 7
ACCEPT_STATUSES = (STATUS_AVAILABLE_SPECIAL, STATUS_AVAILABLE)
COMPLETE_STATUSES = (STATUS_COMPLETE_SPECIAL, STATUS_COMPLETE)

GOAL_KILL, GOAL_COLLECT = 'kill', 'collect'
# [I] objectives counted like kills but not by killing: using a quest static object (sent in the
# trigger fields, updated with 0x044E) and casting a spell (sent in the kill fields, 0x044C).
GOAL_TRIGGER, GOAL_CAST = 'trigger', 'cast'
OBJECT_STATIC = 0x12     # [C] Hero::HasQuestObjective @0x100116e4c: static object entries (+0x8058)
OBJECTIVES = 4           # [C] QuestLog::Init @0x1000f4218 reads exactly 4 objective blocks
LOG_SLOTS = 20           # [C] Hero::AddQuestLog @0x100116884 rejects slot > 0x13
DIALOG_ITEMS = 12        # [C] BaseQuest::SetItems @0x100295548 walks 12 item pointers
LOG_ITEMS = 15           # [C] QuestLog::LoadQuestItems @0x1000f4124 caps each list at 15
OBJECT_CREATURE = 0x40a  # [C] creature guid high word; IsHeroQuestRelation @0x1001053ec asks
                         #     Hero::HasQuestObjective(0x40a, creature entry)
# [C] BaseQuest::SetItems groups dialog items by their slot (item+0x20): 5..10 go to the first
# list, the one DlgQuest::onClicked makes the player pick from before 0x0447 (choice rewards);
# 1..4 to the second list; 11..14 and 0 to the other two ([U] their captions).
REWARD_SLOTS = range(1, 5)
CHOICE_SLOTS = range(5, 11)
# 0x0455 skips 24 u32 between the texts and the money ([C] HandleGetQuests @0x1001374d0
# advances the cursor without storing them); their meaning is [U], sent as 0.
DIALOG_SKIPPED_U32 = 24


# ---------------------------------------------------------------- C2S parsers
def parse_get_quests(payload: bytes) -> tuple[int, int]:
    """0x0442 Hero::SendGetQuests @0x100137080 (12 bytes): u64 giver guid, u32 quest entry
    (0 from a tap or the NPC menu; the chosen entry from DlgQuestList::onClicked @0x100296fb8)."""
    r = PacketReader(payload)
    return r.u64(), r.u32()


def parse_accept(payload: bytes) -> tuple[int, int]:
    """0x0446 Hero::SendAcceptQuest @0x100137184 (12 bytes): u64 giver guid, i32 quest entry."""
    r = PacketReader(payload)
    return r.u64(), r.u32()


def parse_finish(payload: bytes) -> tuple[int, int, int]:
    """0x0447 Hero::SendFinishQuest @0x100137370 (16 bytes): u64 giver guid, i32 quest entry,
    i32 chosen reward (DlgQuest+0x718, -1 when nothing was picked; [U] index vs. item slot)."""
    r = PacketReader(payload)
    return r.u64(), r.u32(), r.i32()


def parse_destroy(payload: bytes) -> tuple[int, int]:
    """0x0448 CGameSession::SendDestroyQuest @0x1000372d4 (8 bytes), from DiscardQuest
    @0x10029a7d4: u32 log slot (QuestLog+200), u32 quest entry (QuestLog+0xc)."""
    r = PacketReader(payload)
    return r.u32(), r.u32()


def parse_guid(payload: bytes) -> int:
    """0x0443 SendRequestObjectQuestStatus @0x100037190 (giver guid) and 0x0444, which
    Hero::HandleAcceptQuest / HandleCompleteQuest send after updating the log (hero guid)."""
    return PacketReader(payload).u64()


# ---------------------------------------------------------------- S2C builders
def build_quest_status(statuses) -> bytes:
    """0x0454 HandleRequestCreatureQuestStatus @0x100025570: u8 count [C], then per object
    u64 guid [C] and u32 QuestStatus [C], passed to SetGiverStatus (Creature @0x100103eac).
    statuses: iterable of (guid, status)."""
    statuses = list(statuses)
    if len(statuses) > 0xff:
        raise ValueError('at most 255 statuses per packet')
    w = PacketWriter().u8(len(statuses))
    for guid, status in statuses:
        w.u64(guid).u32(status)
    return w.bytes()


def build_quest_list(entries) -> bytes:
    """0x0453 HandleQuestListResp @0x100025b44 -> DlgQuestList: u8 count [C], then per quest
    u32 status [C] (DlgQuestList::UpdateUI @0x100297be8 re-requests the first 6/7 one at once),
    u32 entry [C] (sent back in 0x0442), u32 [U] (0), u32 quest level [C] (GetQuestColor against
    the hero level), u32 String_Quest title id [C].
    entries: iterable of (status, entry, quest level, title id)."""
    entries = list(entries)
    if len(entries) > 7:            # [C] DlgQuestList::onClicked handles 7 rows
        raise ValueError('at most 7 quests per list')
    w = PacketWriter().u8(len(entries))
    for status, entry, level, title in entries:
        w.u32(status).u32(entry).u32(0).u32(level).u32(title)
    return w.bytes()


def _items(w: PacketWriter, items, limit):
    """u32 count + per item u64 (skipped by the reader) + Item::LoadFromCreatePacket body, read
    through Item vt+0x18 [C] — the HandleShowMerchandises item record (protocol/npc.py).
    items: list of (slot, entry, raw, count)."""
    if len(items) > limit:
        raise ValueError('too many quest items')
    w.u32(len(items))
    for slot, entry, raw, count in items:
        w.raw(build_merchandise_item(slot, entry, raw or {}, count))


def reward_items(rewards, choices, catalog):
    """Dialog/log item records: fixed rewards in slots 1..4, choices in slots 5..10 [C grouping]."""
    def records(pairs, slots):
        return [(slot, entry, (catalog.get(entry) or {}).get('raw') or {}, count)
                for slot, (entry, count) in zip(slots, pairs)]
    return records(rewards, REWARD_SLOTS), records(choices, CHOICE_SLOTS)


def build_quest_details(giver: int, entry: int, status: int, texts, money: int = 0,
                        rewards=(), choices=()) -> bytes:
    """0x0455 RequestCreatureQuest -> Hero::HandleGetQuests @0x1001374d0, opens DlgQuest.
      u64 giver guid [C] (must be a known object unless its high word is 0x20a)
      u32 quest entry [C] -> pending QuestLog+0xc, echoed by 0x0446/0x0447
      u32, u32 [U] skipped by the reader, 0
      u32 status [C]: 3 -> mode 0 (unfinished), 4/5 -> mode 1 (accept), 6/7 -> mode 2 (complete)
      String_Quest ids [C]: status 3/4/5: three (+0xd0 title, +0xe8, +0x100); status 3 adds one
        more (+0x148) and a u32 CreatureAnimation id; status 6/7: two (+0xd0 title, +0x130) and
        the animation id. Animation 0 plays nothing. Which text goes where is [I]: the dialog
        shows (title, +0x100, +0xe8) when offering, (title, +0x100, +0x148) when unfinished,
        (title, "", +0x130) when complete.
      24 x u32 [U] skipped by the reader, 0
      i32 money [C] -> IGM::SetupQuestDlg reward money
      4 item lists [C] (u32 count + records); the dialog groups items by slot, not by list.
    texts: the String_Quest ids for this status, in wire order (3, 4 or 2 ids)."""
    want = {STATUS_INCOMPLETE: 4, **{st: 3 for st in ACCEPT_STATUSES}, **{st: 2 for st in COMPLETE_STATUSES}}
    texts = list(texts)
    if want.get(status) != len(texts):
        raise ValueError('wrong text count for this quest status')
    if len(rewards) + len(choices) > DIALOG_ITEMS:
        raise ValueError('too many dialog items')
    w = PacketWriter().u64(giver).u32(entry).u32(0).u32(0).u32(status)
    for text in texts:
        w.u32(text)
    if status in (STATUS_INCOMPLETE, *COMPLETE_STATUSES):
        w.u32(0)                     # CreatureAnimation id: none
    for _ in range(DIALOG_SKIPPED_U32):
        w.u32(0)
    w.i32(money)
    _items(w, list(rewards), DIALOG_ITEMS)
    _items(w, list(choices), DIALOG_ITEMS)
    w.u32(0).u32(0)
    return w.bytes()


def build_quest_log(title: int, objectives: int, log: int, can_finish: bool, goals,
                    rewards=(), choices=(), timer=None) -> bytes:
    """QuestLog::Init @0x1000f4218 body, shared by 0x0456 and the hero ObjectCreate
    (Hero::LoadFromCreatePacket @0x10010b018). The entry and slot precede it.
      u32 +0x3ac, u32 +0x3b0, u8 +0x3b8 [U] 0
      u32 +0x3b4, u32 +0xc4 [C] a timer: Hero::UpdateQuests @0x10010d938 counts +0xc4 while
        both are non-zero; 0 = untimed. timer=(limit s, elapsed s) fills them [I: +0x3b4 the limit,
        +0xc4 the seconds gone, counting from 1]
      u8 can-be-finished [C] (== 1) -> QuestLog+10 (CanBeFinished @0x1000f4ee4)
      u32 x3 String_Quest ids [C] -> +0xd0 title, +0xe8, +0x100 ([I] objectives, log text)
      4 objective blocks [C], 13 u32 each, for objective i:
        kills +0x10, triggers +0x30, items +0x20 (current counts)
        item entry +0x238, item count +0x248, trigger count +0x2b8
        4 x u32 +0x258+16i [U] ([I] the creature entry in the first)
        kill count +0x2a8, kill count +0x298, String_Quest objective name -> +0x178
        BaseQuest::GetQuestProcessInfo @0x1002958b8 draws "name  cur/need" from the first
        non-zero of +0x298 (kills), +0x238/+0x248 (items), +0x2a8 (kills), +0x2b8 (triggers)
      u32 +0xc0 [U] 0
      QuestLog::LoadQuestItems: 4 item lists (u32 count + records, at most 15 each) [C]
      4 x u8 zone flag (+0x2c9..+0x2cc) and u8 +0x2c8 [C], each followed by a "uuffffffff"
        record when non-zero; 0 here.
    goals: list of up to 4 (kind, entry, current, required, name id, *more creatures) or None per
    index; GOAL_KILL fills the kill fields (the creature entries in the four +0x258 u32 [I]: the
    quest's own four per objective), GOAL_CAST the kill counts, GOAL_TRIGGER the trigger fields
    (+0x30 / +0x2b8, which QuestLog::OnQuestUpdateTrigger @0x1000f50bc updates), GOAL_COLLECT the
    item fields."""
    goals = list(goals)
    if len(goals) > OBJECTIVES:
        raise ValueError('at most 4 objectives')
    goals += [None] * (OBJECTIVES - len(goals))
    limit, elapsed = timer or (0, 0)
    w = PacketWriter().u32(0).u32(0).u8(0).u32(limit).u32(elapsed).u8(1 if can_finish else 0)
    w.u32(title).u32(objectives).u32(log)
    for goal in goals:
        kind, entry, current, required, name, *more = goal or (GOAL_KILL, 0, 0, 0, 0)
        kill, item, trigger = kind in (GOAL_KILL, GOAL_CAST), kind == GOAL_COLLECT, kind == GOAL_TRIGGER
        creatures = ([entry] + list(more) + [0, 0, 0])[:4] if kind == GOAL_KILL else [0, 0, 0, 0]
        w.u32(current if kill else 0).u32(current if trigger else 0).u32(current if item else 0)
        w.u32(entry if item else 0).u32(required if item else 0).u32(required if trigger else 0)
        for creature in creatures:
            w.u32(creature)
        w.u32(0).u32(required if kill else 0).u32(name)                   # +0x2a8, +0x298, name
    w.u32(0)
    _items(w, list(rewards), LOG_ITEMS)
    _items(w, list(choices), LOG_ITEMS)
    w.u32(0).u32(0)
    for _ in range(5):
        w.u8(0)
    return w.bytes()


def build_quest_accept(entry: int, slot: int, log: bytes, giver: int) -> bytes:
    """0x0456 HandleQuestAccept -> Hero::HandleAcceptQuest @0x1001380a4: u32 entry [C] (ignored
    unless it matches the open DlgQuest's quest), u32 log slot 0..19 [C], QuestLog body [C],
    u32 animation count [C] (0), u64 giver guid [C] (the unit that would play them)."""
    if not 0 <= slot < LOG_SLOTS:
        raise ValueError('quest log slot out of range')
    return struct.pack('<II', entry, slot) + log + struct.pack('<IQ', 0, giver)


def build_quest_complete(entry: int, giver: int) -> bytes:
    """0x0458 HandleQuestComplete -> Hero::HandleCompleteQuest @0x100138458: u32 entry [C]
    (the log entry is destroyed with the "complete" banner and sound), u32 animation count [C]
    (0), u64 giver guid [C]."""
    return struct.pack('<IIQ', entry, 0, giver)


def build_quest_update_kill(entry: int, index: int, count: int) -> bytes:
    """0x044C -> HandleRequestCreatureQuestUpdate @0x10002569c -> QuestLog::OnQuestUpdateKill
    @0x1000f5028: u32 entry [C], u32 objective index [C], u32 kill count [C] -> +0x10[index];
    the client shows the progress message (SetRenderQuestState)."""
    if not 0 <= index < OBJECTIVES:
        raise ValueError('objective index out of range')
    return struct.pack('<III', entry, index, count)


def build_quest_update_trigger(entry: int, index: int, count: int) -> bytes:
    """0x044E -> QuestLog::OnQuestUpdateTrigger @0x1000f50bc: u32 entry [C], u32 objective index
    [C], u32 count [C] -> +0x30[index]; at the required count the objective is done (+0x2cd)."""
    if not 0 <= index < OBJECTIVES:
        raise ValueError('objective index out of range')
    return struct.pack('<III', entry, index, count)


def build_quest_update_item(entry: int, index: int, count: int, can_finish: bool) -> bytes:
    """0x044D -> QuestLog::OnQuestUpdateLoot @0x1000f4f1c: u32 entry [C], u32 objective index [C],
    u32 item count [C] -> +0x20[index], u8 can-be-finished [C] -> QuestLog+10 (going 1 -> 0
    refreshes object view states)."""
    if not 0 <= index < OBJECTIVES:
        raise ValueError('objective index out of range')
    return struct.pack('<IIIB', entry, index, count, 1 if can_finish else 0)


def build_spell_learn(spell: int) -> bytes:
    """0x0257 HandleSpellLearn @0x10006d5e8: u32 spell [C] -> Hero::LoadSpellProto, AddSpell
    (also DlgBusinessSkills::onAddSpell), ReplaceLowLevelSpell. Used for profession spells
    taught by quest rewards."""
    return struct.pack('<I', spell)


def build_quest_can_finish(entry: int) -> bytes:
    """0x044F -> QuestLog::OnQuestUpdateCanBeFinish @0x1000f5150: u32 entry [C]; marks the log
    finishable and plays the objective-complete sound."""
    return struct.pack('<I', entry)


def build_quest_failed(slot: int) -> bytes:
    """S2C 0x0459 HandleQuestFailed @0x100025828: u32 log slot [C], u32 [U] (read and skipped).
    The log entry is marked failed (QuestLog +9 = 1, which stops its timer) and the client prints
    the title + string 0x3f2."""
    return struct.pack('<II', slot, 0)


def build_quest_destroyed(slot: int, entry: int) -> bytes:
    """0x044B HandleQuestDestroyed @0x100025a88: u32 log slot [C] (QuestLog::Destroy), u32 entry
    [C] (DlgQuestLog::CancelTrackQuest)."""
    return struct.pack('<II', slot, entry)


def build_objective(entry: int, kind: int = OBJECT_CREATURE) -> bytes:
    """0x0450 HandleQuestObjectiveAdd @0x100025768 / 0x0451 HandleQuestObjectiveRemove
    @0x1000257c8: u32 OBJECT_TYPE [C], u32 entry [C] -> Hero::Add/RemoveQuestObjective."""
    return struct.pack('<II', kind, entry)
