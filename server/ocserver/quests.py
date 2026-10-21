"""Quests: givers, the quest log, kill/collect objectives and rewards. Wire: protocol/quest.py.

Quest data is the client's own quests.tbl plus creature_quest_starter/_finisher, extracted to
quests.json beside gameplay.json (game_data.build_quest_data; column meanings are [I data]).
Per-character state lives in the character_quests table (db.py v6): quests in the log with their
slot and kill counts, and turned-in quests (rewarded = 1). Collect counts are not stored: they are
the matching items in the bag.

[I policy]
  * Offered: quests whose objectives are creature kills and/or items to collect, or none ("talk
    to X"); quests using other objective columns (47..62) are left out.
  * Collect objectives count the bag (re-checked on the 3 s gameplay refresh and before every
    quest action); turning in removes the required items. Gathering is not modelled, so the
    items come from loot, vendors or the GM `.spawn` command.
  * A quest is available when the hero is at least its min level, it is not in the log or
    turned in, and its previous quest (col 122) is turned in. Daily quests (col 14 flag 2) count
    as turned in only on the day they were (server local date, services.today); repeatable
    quests (flag 4) never do, so they can be taken again at once. Below the min level the giver
    shows status 1 (low level). Quests an item starts (items col 75, e.g. the Letters of
    Introduction) are offered by their finisher while the hero carries that item, instead of
    opening from the item (item use is not modelled).
  * Giver status priority: something to turn in (6) > something to accept (4) > a quest of
    theirs still in progress (3) > low level (1).
  * Turning in grants every fixed reward item, the chosen choice item, col 109 money and
    col 108 XP (through the kill XP path, so the level cap applies). The bag must have room.
    A reward item whose use teaches spells (the profession handbooks) is used on the spot: its
    spells are learned (0x0257) instead of the item entering the bag. One profession per hero
    (the client keeps one, DlgBusinessSkills getUniqueBSSet): a reward teaching a second one is
    refused.
"""
import json
import logging
from pathlib import Path

from . import services
from .item_service import delete_bag_item
from .protocol import character as ch
from .protocol import quest as proto
from .protocol.item import build_inventory_init, build_item_object_create, BAG_END, BAG_START

log = logging.getLogger(__name__)

GIVER_STATUS_LIMIT = 0xff   # [C] 0x0454 count is a u8
DAILY, REPEATABLE = 2, 4    # [I data] quests.tbl col 14: "... (Daily)" titles 2, "(Repeatable)" 4
SPECIAL_FLAGS = DAILY | REPEATABLE
# [C] BusinessSkillData::BusinessSkillLearnState @0x1001e59c8 reads the hero's m_values +0x110
# (field 68) as the profession: it must equal the type (0x17..0x19) of the profession spell an
# item requires; +0x134 (field 77) is the skill compared with the item's required skill. The
# starting skill value 0 is [I].
F_PROFESSION = 68
F_PROFESSION_SKILL = 77


def load_quest_data(server):
    """quests.json beside gameplay.json, cached on the server."""
    data = getattr(server, 'quest_data', None)
    if data is None:
        path = Path(server.cfg.gameplay_data_path).with_name('quests.json')
        data = json.loads(path.read_text()) if path.exists() else {}
        server.quest_data = data
    return data


def goals(quest):
    """Per objective index: (kind, entry, required) or None. An index used by both a kill and an
    item makes the quest unsupported (goals returns None)."""
    out = []
    for i in range(proto.OBJECTIVES):
        kill = quest['kills'][i] if i < len(quest['kills']) else None
        item = quest['collect'][i] if i < len(quest['collect']) else None
        if kill and item:
            return None
        out.append((proto.GOAL_KILL, *kill) if kill else (proto.GOAL_COLLECT, *item) if item else None)
    while out and out[-1] is None:
        out.pop()
    return out


def supported(quest):
    return not quest.get('other') and goals(quest) is not None


class Quests:
    def __init__(self, gameplay):
        self.g = gameplay
        self.s = gameplay.s
        data = load_quest_data(self.s.server)
        self.quests = {int(k): v for k, v in data.get('quests', {}).items()}
        self.starters = {int(k): list(v) for k, v in data.get('starters', {}).items()}
        self.finishers = {int(k): list(v) for k, v in data.get('finishers', {}).items()}
        self.item_starts = {int(k): v for k, v in data.get('item_starts', {}).items()}
        self.learn = {int(k): list(v) for k, v in data.get('learn', {}).items()}
        self.professions = {int(k): v for k, v in data.get('professions', {}).items()}
        # Items some quest asks the hero to collect: they drop only while a quest needs them.
        self.quest_items = frozenset(pair[0] for q in self.quests.values() for pair in q.get('collect', ()) if pair)
        self.active = {}        # quest id -> dict(slot, kills, items)
        self.done = set()
        self.day = None         # services.today() when daily turn-ins were last checked
        self.loaded_for = None

    # -- state ----------------------------------------------------------------
    def reset(self):
        self.active, self.done, self.loaded_for, self.day = {}, set(), None, None

    def load(self):
        guid = self.s.selected_guid
        if guid is None or self.loaded_for == guid:
            return
        self.reset()
        self.loaded_for = guid
        for row in self.s.db.character_quests(guid):
            if row['rewarded']:
                if not self.flags(row['quest_id']) & REPEATABLE:
                    self.done.add(row['quest_id'])
            elif row['quest_id'] in self.quests:
                self.active[row['quest_id']] = dict(
                    slot=row['slot'], kills=[row['kill0'], row['kill1'], row['kill2'], row['kill3']],
                    items=[0] * proto.OBJECTIVES)
        self.expire_dailies()
        self.sync_items(send=False)

    def flags(self, qid):
        return self.quests.get(qid, {}).get('flags', 0)

    def expire_dailies(self):
        """Forget daily turn-ins from an earlier day (at load and when the date changes)."""
        day = services.today()
        if self.day == day:
            return
        self.day = day
        for qid in [q for q in self.done if self.flags(q) & DAILY]:
            if int(services.get_flag(self.s.db, self.s.selected_guid, f'daily:{qid}', 0)) != day:
                self.done.discard(qid)

    def hero_level(self):
        return self.s.hero_fields.get(ch.F_LEVEL, (self.s.selected_row or {'level': 1})['level'])

    def is_giver(self, entry):
        return entry in self.starters or entry in self.finishers

    def bag(self):
        """{item entry: total count} over the inventory bag slots."""
        counts = {}
        for row in self.s.db.list_items(self.s.selected_guid):
            if BAG_START <= row['slot'] < BAG_END:
                counts[row['entry_id']] = counts.get(row['entry_id'], 0) + row['count']
        return counts

    def progress(self, qid, i):
        state = self.active[qid]
        kind = goals(self.quests[qid])[i][0]
        return state['kills'][i] if kind == proto.GOAL_KILL else state['items'][i]

    def complete(self, qid):
        if qid not in self.active:
            return False
        return all(goal is None or self.progress(qid, i) >= goal[2]
                   for i, goal in enumerate(goals(self.quests[qid])))

    def sync_items(self, send=True):
        """Recount collect objectives from the bag; 0x044D for every count that changed."""
        if not any(goal and goal[0] == proto.GOAL_COLLECT
                   for qid in self.active for goal in goals(self.quests[qid])):
            return
        bag = self.bag()
        changed = False
        for qid, state in self.active.items():
            was = self.complete(qid)
            for i, goal in enumerate(goals(self.quests[qid])):
                if goal is None or goal[0] != proto.GOAL_COLLECT:
                    continue
                count = min(bag.get(goal[1], 0), goal[2])
                if count != state['items'][i]:
                    state['items'][i] = count
                    if send:
                        self.s.send(0x044d, proto.build_quest_update_item(qid, i, count, self.complete(qid)))
            changed |= was != self.complete(qid)
        if changed and send:
            self.refresh_givers()

    def availability(self, qid):
        """'ok', 'low' (below min level) or None (not offered)."""
        quest = self.quests.get(qid)
        self.expire_dailies()
        if quest is None or not supported(quest) or qid in self.active or qid in self.done:
            return None
        if quest['prev'] and quest['prev'] not in self.done:
            return None
        if not self.for_hero(quest):
            return None
        return 'ok' if self.hero_level() >= quest['min_level'] else 'low'

    def marked(self, qid, special, normal):
        """Daily and repeatable quests (quests.tbl col 14 flags) get the purple head marks."""
        return special if self.quests[qid].get('flags', 0) & SPECIAL_FLAGS else normal

    def for_hero(self, quest):
        """quests.tbl col 8 class mask and col 7 race mask, bit 1 << id (0 = everyone) [I data]:
        Warrior Trainer 650 has 2 (class 1), Mage Trainer 651 4, Ranger 652 8, Monk 653 16; the
        Human/Elf "A New Journey Begins" 19 has race mask 3."""
        row = self.s.selected_row
        classes, races = quest.get('classes', 0), quest.get('races', 0)
        return ((not classes or classes >> row['class'] & 1)
                and (not races or races >> row['race'] & 1))

    def starts(self, npc_entry):
        """Quests this NPC hands out: its creature_quest_starter rows, plus item-started quests
        it finishes while the hero carries the starting item [I]."""
        carried = [q for q in self.finishers.get(npc_entry, ())
                   if q in self.item_starts and self.item_starts[q] in self.bag()]
        return list(self.starters.get(npc_entry, ())) + carried

    def options(self, npc_entry):
        """(status, quest id) the giver offers, best first: turn-ins, offers, in progress."""
        self.load()
        finish = self.finishers.get(npc_entry, ())
        out = [(self.marked(q, proto.STATUS_COMPLETE_SPECIAL, proto.STATUS_COMPLETE), q)
               for q in finish if self.complete(q)]
        out += [(self.marked(q, proto.STATUS_AVAILABLE_SPECIAL, proto.STATUS_AVAILABLE), q)
                for q in self.starts(npc_entry) if self.availability(q) == 'ok']
        out += [(proto.STATUS_INCOMPLETE, q) for q in finish if q in self.active and not self.complete(q)]
        return out

    def giver_status(self, npc_entry):
        options = self.options(npc_entry)
        if options:
            return options[0][0]
        if any(self.availability(q) == 'low' for q in self.starts(npc_entry)):
            return proto.STATUS_LOW_LEVEL
        return proto.STATUS_NONE

    # -- giver status -----------------------------------------------------------
    def status_of(self, guid):
        npc = self.g.npcs.visible.get(guid)
        return self.giver_status(npc['entry']) if npc is not None else proto.STATUS_NONE

    def on_status_request(self, guid):
        self.load()
        self.sync_items()
        self.s.send(0x0454, proto.build_quest_status([(guid, self.status_of(guid))]))

    def refresh_givers(self):
        """Re-send the status of every visible quest giver (after the log changed)."""
        statuses = [(guid, self.giver_status(npc['entry']))
                    for guid, npc in self.g.npcs.visible.items() if self.is_giver(npc['entry'])]
        for i in range(0, len(statuses), GIVER_STATUS_LIMIT):
            self.s.send(0x0454, proto.build_quest_status(statuses[i:i + GIVER_STATUS_LIMIT]))

    def refresh(self):
        """Gameplay refresh hook (every 3 s): pick up items that entered or left the bag."""
        if self.loaded_for is not None:
            self.sync_items()

    # -- professions ------------------------------------------------------------
    def known_professions(self):
        known = self.s.db.character_spells(self.s.selected_guid, self.s.selected_row['class'])
        return [spell for spell in known if spell in self.professions]

    def on_enter(self):
        """Re-teach learned profession spells (SpellInit only carries combat spells) and set the
        profession field the crafting UI checks."""
        self.load()
        spells = self.known_professions()
        for spell in spells:
            self.s.send(0x0257, proto.build_spell_learn(spell))
        if spells:
            self.s.gm.set_fields({F_PROFESSION: self.professions[spells[0]],
                                  F_PROFESSION_SKILL: self.s.selected_row['profession_skill']})

    def teach(self, spells):
        for spell in spells:
            self.s.db.learn_spell(self.s.selected_guid, spell)
            self.s.send(0x0257, proto.build_spell_learn(spell))
        kinds = {self.professions[s] for s in spells if s in self.professions}
        if kinds:
            self.s.gm.set_fields({F_PROFESSION: min(kinds)})
        log.info('%s learned spells %s', self.s.peer, spells)

    # -- dialogs ----------------------------------------------------------------
    def _items(self, quest):
        return proto.reward_items(quest['rewards'], quest['choices'],
                                  getattr(self.s.server, 'item_catalog', {}))

    def get_quests(self, guid, entry):
        npc = self.g.npcs.near(guid)
        if npc is None:
            return
        self.load()
        self.sync_items()
        options = self.options(npc['entry'])
        if entry:
            options = [o for o in options if o[1] == entry]
        if not options:
            log.info('%s no quest %s at NPC %#x (entry %d)', self.s.peer, entry or '', guid, npc['entry'])
            return
        if len(options) > 1:
            self.s.send(0x0453, proto.build_quest_list(
                (status, q, self.quests[q]['level'], self.quests[q]['title'])
                for status, q in options[:7]))
            return
        self.show(guid, *options[0])

    def show(self, guid, status, qid):
        quest = self.quests[qid]
        rewards, choices = self._items(quest)
        if status in proto.ACCEPT_STATUSES:
            texts = (quest['title'], quest['objectives'], quest['details'])
        elif status == proto.STATUS_INCOMPLETE:
            texts = (quest['title'], quest['objectives'], quest['incomplete'], quest['objectives'])
        else:
            texts = (quest['title'], quest['complete'])
        self.s.send(0x0455, proto.build_quest_details(guid, qid, status, texts, quest['money'],
                                                      rewards, choices))

    # -- quest log ------------------------------------------------------------------
    def log_body(self, qid):
        quest = self.quests[qid]
        lines = [None if goal is None else
                 (goal[0], goal[1], min(self.progress(qid, i), goal[2]), goal[2], quest['objective_text'][i])
                 for i, goal in enumerate(goals(quest))]
        rewards, choices = self._items(quest)
        return proto.build_quest_log(quest['title'], quest['objectives'], quest['log'],
                                     self.complete(qid), lines, rewards, choices)

    def log_records(self):
        """(entry, slot, QuestLog body) for the hero ObjectCreate."""
        self.load()
        return [(qid, state['slot'], self.log_body(qid))
                for qid, state in sorted(self.active.items(), key=lambda kv: kv[1]['slot'])]

    def kill_goals(self, qid):
        return [(i, goal) for i, goal in enumerate(goals(self.quests[qid]))
                if goal and goal[0] == proto.GOAL_KILL]

    def wants_item(self, entry):
        """Loot filter: ordinary items always drop; a quest item only while an active quest still
        needs more of it (counts as of the last bag sync)."""
        if entry not in self.quest_items:
            return True
        self.load()
        return any(goal and goal[0] == proto.GOAL_COLLECT and goal[1] == entry and state['items'][i] < goal[2]
                   for qid, state in self.active.items() for i, goal in enumerate(goals(self.quests[qid]) or ()))

    def done_quests(self):
        self.load()
        return self.done

    def wanted(self, creature, skip=None):
        """Is any unfinished kill objective (other than quest `skip`) still after this creature?"""
        return any(goal[1] == creature and self.active[qid]['kills'][i] < goal[2]
                   for qid in self.active if qid != skip for i, goal in self.kill_goals(qid))

    def accept(self, guid, qid):
        npc = self.g.npcs.near(guid)
        self.load()
        if npc is None or qid not in self.starts(npc['entry']) or self.availability(qid) != 'ok':
            log.info('%s quest %d not available from %#x', self.s.peer, qid, guid)
            return
        self._add(qid, guid)

    def free_slot(self):
        used = {state['slot'] for state in self.active.values()}
        return next((i for i in range(proto.LOG_SLOTS) if i not in used), None)

    def _add(self, qid, guid):
        slot = self.free_slot()
        if slot is None:
            log.info('%s quest log full', self.s.peer)
            return
        self.s.db.add_quest(self.s.selected_guid, qid, slot)
        self.active[qid] = dict(slot=slot, kills=[0] * proto.OBJECTIVES, items=[0] * proto.OBJECTIVES)
        self.sync_items(send=False)
        self.s.send(0x0456, proto.build_quest_accept(qid, slot, self.log_body(qid), guid))
        for _, goal in self.kill_goals(qid):
            self.s.send(0x0450, proto.build_objective(goal[1]))
        self.refresh_givers()
        log.info('%s accepted quest %d in slot %d', self.s.peer, qid, slot)

    def share_check(self, qid):
        """0 when this hero can take a quest another player shares, else the 0x0452 reason
        (protocol/services.py SHARE_*)."""
        from .protocol import services as share
        self.load()
        quest = self.quests.get(qid)
        if quest is None or not supported(quest) or not self.for_hero(quest):
            return share.SHARE_CANT
        if qid in self.active:
            return share.SHARE_HAS_IT
        self.expire_dailies()
        if qid in self.done:
            return share.SHARE_FINISHED
        if quest['prev'] and quest['prev'] not in self.done:
            return share.SHARE_PRIOR
        if self.hero_level() < quest['min_level']:
            return share.SHARE_LEVEL
        if self.free_slot() is None:
            return share.SHARE_LOG_FULL
        return 0

    def accept_shared(self, qid):
        code = self.share_check(qid)
        if not code:
            self._add(qid, 0)
        return code

    def on_kill(self, mob):
        """Gameplay kill hook: count the creature for every active quest that wants it."""
        self.load()
        entry = mob.get('entry')
        counted = False
        for qid, state in list(self.active.items()):
            changed = False
            for i, goal in self.kill_goals(qid):
                if goal[1] == entry and state['kills'][i] < goal[2]:
                    state['kills'][i] += 1
                    changed = True
                    self.s.send(0x044c, proto.build_quest_update_kill(qid, i, state['kills'][i]))
            if not changed:
                continue
            counted = True
            self.s.db.set_quest_kills(self.s.selected_guid, qid, state['kills'])
            if self.complete(qid):
                self.s.send(0x044f, proto.build_quest_can_finish(qid))
                self.refresh_givers()
                log.info('%s quest %d objectives complete', self.s.peer, qid)
        if counted and not self.wanted(entry):
            self.s.send(0x0451, proto.build_objective(entry))

    def _drop_objectives(self, qid):
        """0x0451 for the quest's unfinished kill goals no other quest still wants (finished
        goals were dropped when they completed)."""
        kills = self.active[qid]['kills']
        for i, goal in self.kill_goals(qid):
            if kills[i] < goal[2] and not self.wanted(goal[1], skip=qid):
                self.s.send(0x0451, proto.build_objective(goal[1]))

    def _take_items(self, wanted):
        """Remove {entry: count} from the bag, smallest stacks first (0x031C / 0x009C)."""
        rows = sorted((r for r in self.s.db.list_items(self.s.selected_guid)
                       if BAG_START <= r['slot'] < BAG_END and r['entry_id'] in wanted),
                      key=lambda r: (r['count'], r['slot']))
        for row in rows:
            take = min(row['count'], wanted[row['entry_id']])
            if take:
                delete_bag_item(self.s.server, self.s.db, self.s.selected_guid, row['guid'], row['slot'], take)
                wanted[row['entry_id']] -= take

    def finish(self, guid, qid, choice):
        npc = self.g.npcs.near(guid)
        self.load()
        self.sync_items()
        if npc is None or qid not in self.finishers.get(npc['entry'], ()) or not self.complete(qid):
            log.info('%s quest %d cannot be turned in at %#x', self.s.peer, qid, guid)
            return
        quest = self.quests[qid]
        rewards = [tuple(pair) for pair in quest['rewards'] if pair]
        if quest['choices']:
            # [U] whether the client sends the item slot (5..10) or the list index; accept both.
            pick = choice - proto.CHOICE_SLOTS.start if choice in proto.CHOICE_SLOTS else choice
            if not 0 <= pick < len(quest['choices']) or quest['choices'][pick] is None:
                log.info('%s quest %d turned in without a valid reward choice (%d)', self.s.peer, qid, choice)
                return
            rewards.append(tuple(quest['choices'][pick]))
        taught = [spell for entry, _ in rewards for spell in self.learn.get(entry, ())]
        items = [(entry, count) for entry, count in rewards if entry not in self.learn]
        kinds = {self.professions[s] for s in taught if s in self.professions}
        known = {self.professions[s] for s in self.known_professions()}
        if kinds and (len(kinds) > 1 or (known and known != kinds)):
            log.info('%s quest %d would teach a second profession; refused', self.s.peer, qid)
            return
        collect = {goal[1]: goal[2] for goal in goals(quest) if goal and goal[0] == proto.GOAL_COLLECT}
        rows = self.s.db.list_items(self.s.selected_guid)
        used = {r['slot'] for r in rows}
        emptied = sum(1 for r in rows if BAG_START <= r['slot'] < BAG_END
                      and r['entry_id'] in collect and r['count'] <= collect[r['entry_id']])
        if sum(1 for s in range(BAG_START, BAG_END) if s not in used) + emptied < len(items):
            log.info('%s quest %d: no bag room for %d reward items', self.s.peer, qid, len(items))
            return
        self._drop_objectives(qid)
        self.s.db.reward_quest(self.s.selected_guid, qid)
        del self.active[qid]
        if self.flags(qid) & DAILY:
            services.set_flag(self.s.db, self.s.selected_guid, f'daily:{qid}', services.today())
        if not self.flags(qid) & REPEATABLE:
            self.done.add(qid)
        self.s.send(0x0458, proto.build_quest_complete(qid, guid))
        self._take_items(dict(collect))
        catalog = getattr(self.s.server, 'item_catalog', {})
        for entry, count in items:
            item = self.s.db.add_item(self.s.selected_guid, entry, count)
            if not self.s.inventory_initialized:
                self.s.send(0x0ac8, self.s.inventory_header())
                self.s.inventory_initialized = True
            self.s.send(0x0094, build_item_object_create(
                item['guid'], entry, count, item['slot'], raw=(catalog.get(entry) or {}).get('raw')))
        if taught:
            self.teach(taught)
        if quest['money']:
            npcs = self.g.npcs
            npcs.set_money(min(0xffffffff, npcs.money() + quest['money']))
        if quest['xp']:
            self.g.grant_xp(quest['xp'], f'quest {qid}')
        self.sync_items()
        self.refresh_givers()
        log.info('%s turned in quest %d: %d items, %d spells, %d money, %d XP', self.s.peer, qid,
                 len(items), len(taught), quest['money'], quest['xp'])

    def destroy(self, slot, qid):
        self.load()
        state = self.active.get(qid)
        if state is None or state['slot'] != slot:
            log.info('%s abandon of unknown quest %d (slot %d)', self.s.peer, qid, slot)
            return
        self._drop_objectives(qid)
        self.s.db.drop_quest(self.s.selected_guid, qid)
        del self.active[qid]
        self.s.send(0x044b, proto.build_quest_destroyed(slot, qid))
        self.refresh_givers()
        log.info('%s abandoned quest %d', self.s.peer, qid)


def handlers(session) -> dict:
    """C2S quest requests for WorldSession's dispatch table (no-ops outside the world)."""
    def quests():
        game = session.gameplay
        return game.quests if game is not None and session.world_ready else None

    def on(handle, parse):
        def handler(payload: bytes):
            target = quests()
            if target is not None:
                getattr(target, handle)(*parse(payload))
        return handler

    def on_status(payload: bytes):
        target = quests()
        guid = proto.parse_guid(payload)
        if target is not None:
            target.on_status_request(guid)
        else:
            session.send(0x0454, proto.build_quest_status([(guid, proto.STATUS_NONE)]))

    def on_refresh(payload: bytes):
        # 0x0444 follows 0x0456/0x0458 ([C] it carries the hero guid; the reply is [I]).
        target = quests()
        if target is not None:
            target.refresh_givers()

    return {
        0x0442: on('get_quests', proto.parse_get_quests),
        0x0443: on_status,
        0x0444: on_refresh,
        0x0445: lambda payload: None,     # [C] dialog closed (SendSetCanAcceptQuest), no reply
        0x0446: on('accept', proto.parse_accept),
        0x0447: on('finish', proto.parse_finish),
        0x0448: on('destroy', proto.parse_destroy),
    }
