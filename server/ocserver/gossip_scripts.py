"""Gossip scripts: what a "script=N" link in an NPC's chat menu does (npcs.py resolves the link to
a script id through chat_menu, game_data.build_npc_data). The original server ran graphml scripts
the client and the APK do not ship; npcs.json `gossip_scripts` says what each one does, read from
its name (game_data.gossip_script) [I data]:

  * teleport: to the teleport_spot of that name (hf_silent_town -> 1 HF-Silent town;
    caligula_skygarden_to_sandcliff -> 66, the way up to the Hanging Gardens), free [I].
  * give (Quest_221_Itemgiver_01 "Fracktharias said that you could give me a box of Cloud
    Mushrooms."): while the quest is in the log, the item one of its collect objectives still
    lacks: the one named after the NPC ("Old Pamil's Debt" from Old Pamil), else the script's
    ordinal objective, else the first missing. 'talk' scripts of a quest (02_quest_other_99_03_
    start) do the same for single items, else nothing (quests whose talk is the whole task have
    no objectives and are turned in at the next NPC).
  * hostile (97_Nancys_Quest_startfight, Quest_669_FactionChange): the NPC drops out of the
    hero's view for HIDE_SECONDS and a hostile creature of the same template stands in its
    place to be killed for the quest (or the quest's kill creatures when the NPC is not one).
  * summon (quest_942_summon_devil): the quest's unfinished kill creatures appear next to the NPC.
"""
import logging
import math
import time

from .protocol import quest as qproto

log = logging.getLogger(__name__)

HIDE_SECONDS = 120.0       # [I] how long an NPC that turned hostile stays away
SUMMON_OFFSET = 4.0        # [I] summoned creatures stand this far from the NPC


def active_quest(quests, info):
    return next((q for q in info.get('quests', ()) if q in quests.active), None)


def run(session, npc, guid, script, info):
    """True when the script did something (the dialog then closes)."""
    game = session.gameplay
    if 'teleport' in info:
        log.info('%s gossip script %d %s -> spot %d', session.peer, script, info.get('name'), info['teleport'])
        return bool(session.travel.go_spot(info['teleport']))
    kind = info.get('kind')
    if not kind or game is None:
        return False
    quests = game.quests
    quests.load()
    qid = active_quest(quests, info)
    if qid is None:
        log.info('%s gossip script %d %s: no matching quest in the log', session.peer, script, info.get('name'))
        return False
    if kind in ('give', 'talk'):
        return give(session, npc, qid, info, single_only=kind == 'talk')
    if kind == 'hostile':
        return turn_hostile(session, npc, guid, qid)
    if kind == 'summon':
        return summon(session, npc, qid)
    return False


def missing_items(quests, qid):
    """[(objective index, item, count still missing)] of the quest's collect objectives."""
    from .quests import goals
    bag = quests.bag()
    return [(i, goal[1], goal[2] - bag.get(goal[1], 0)) for i, goal in enumerate(goals(quests.quests[qid]) or ())
            if goal and goal[0] == qproto.GOAL_COLLECT and bag.get(goal[1], 0) < goal[2]]


def give(session, npc, qid, info, single_only=False):
    quests = session.gameplay.quests
    lacking = missing_items(quests, qid)
    if single_only:
        lacking = [m for m in lacking if quests.quests[qid]['collect'][m[0]][1] == 1]
    if not lacking:
        return False
    catalog = getattr(session.server, 'item_catalog', {}) or {}
    template = session.gameplay.templates.get(npc['entry']) or {}
    name = (template.get('name') or '').lower()
    named = [m for m in lacking if name and name in (catalog.get(m[1]) or {}).get('name', '').lower()]
    ordinal = [m for m in lacking if info.get('index') and m[0] == info['index'] - 1]
    _, item, count = (named or ordinal or lacking)[0]
    if not quests.give(item, count):
        return False
    quests.sync_items()
    log.info('%s gossip gave %d x%d for quest %d', session.peer, item, count, qid)
    return True


def kill_targets(quests, qid):
    """[(creature entry, kills still needed)] of the quest's unfinished kill objectives."""
    state = quests.active[qid]
    return [(goal[1], goal[2] - state['kills'][i]) for i, goal in quests.kill_goals(qid)
            if state['kills'][i] < goal[2]]


def spawn_near(game, entry, pos, n, offset=SUMMON_OFFSET):
    out = []
    for k in range(n):
        angle = 2 * math.pi * k / max(1, n)
        point = (pos[0] + offset * math.cos(angle), pos[1], pos[2] + offset * math.sin(angle))
        out.append(game.add_creature(entry, point, replace_farthest=True))
    return out


def turn_hostile(session, npc, guid, qid):
    game = session.gameplay
    quests = game.quests
    targets = kill_targets(quests, qid)
    if not targets:
        return False
    if any(entry == npc['entry'] for entry, _ in targets):
        game.npcs.hide(guid, HIDE_SECONDS)
        mob = game.add_creature(npc['entry'], npc['pos'], replace_farthest=True)
        log.info('%s NPC %d (%#x) turned hostile for quest %d as %#x', session.peer, npc['entry'], guid, qid, mob)
        return True
    for entry, need in targets:
        spawn_near(game, entry, npc['pos'], min(need, 3))
    log.info('%s NPC %d called %s for quest %d', session.peer, npc['entry'], targets, qid)
    return True


def summon(session, npc, qid):
    game = session.gameplay
    targets = kill_targets(game.quests, qid)
    for entry, need in targets:
        if entry in game.templates:
            spawn_near(game, entry, npc['pos'], min(need, 3))
    log.info('%s gossip summoned %s for quest %d', session.peer, targets, qid)
    return bool(targets)


def hidden_until(npcs, guid):
    return npcs.hidden.get(guid, 0) > time.monotonic()
