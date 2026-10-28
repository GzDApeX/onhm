"""Talent trees: learning, reset, persistence and the talent part of SpellInit.

Wire [C] (protocol/spell.py):
  C2S 0x0293 SendTalentActive @0x1000691cc: u32 talent, u32 rank. DlgTalentDesc::onClicked
      @0x100301718 sends the absolute target rank (current + the points the player queued with
      "+", capped by hero field 65).
  S2C 0x0294 TalentActiveResp: u32 talent, u32 rank, i32 points spent (0 = ignored).
  C2S 0x0297 SendTalentQuery @0x1000692b8: u64 guid -> S2C 0x0298 HandleTalentQueryResp
      @0x10006dbc0 (u64 skipped, then the _LoadTalent block); only the hero's own guid is answered.
  S2C 0x0296 TalentResetResp: the _LoadTalent block (all trees, all talents) after a reset.
  Hero field 65 (values +0x104) = unspent talent points: DlgTalent::UpdateUI @0x1002fecbc shows
      it and tag_TalentData::CheckActive @0x1002fe830 only enables "+" while it is non-zero.
Rules [C] from CheckActive / SetData: a talent needs `req` points already spent in its tree and
every prerequisite at its max rank; ranks go up to col 8.
Local policy [I]: one point per level from level 10 (61 at 70); the client has no reset button
(no C2S reset was found; RequestTalentPreset is a preset store [U]), so `.talentreset` resets;
learning a talent that names an active spell teaches that spell line (spells.py kit).
Effects [I]: rank spells with spell modifiers feed spells.modifiers_of; others are [U].
"""
import logging

from . import spells as sp
from .protocol import character as ch, spell as wire
from .protocol.packet import PacketReader, PacketWriter

log = logging.getLogger(__name__)

F_TALENT_POINTS = 65
FIRST_TALENT_LEVEL = 10


def points_for_level(level):
    """[I] One talent point per level from level 10."""
    return max(0, level - FIRST_TALENT_LEVEL + 1)


class Talents:
    def __init__(self, gameplay):
        self.g = gameplay
        self.s = gameplay.s
        self.learned = {}            # talent id -> rank

    @property
    def book(self):
        return self.g.book

    def klass(self):
        return self.s.selected_row['class'] if self.s.selected_row else 0

    def level(self):
        return self.s.hero_fields.get(ch.F_LEVEL, self.s.selected_row['level'] if self.s.selected_row else 1)

    def trees(self):
        return self.book.classes.get(self.klass(), {}).get('trees', [])

    def load(self):
        self.learned = {t: r for t, r in self.s.db.character_talents(self.s.selected_guid).items()
                        if t in self.book.talents and self.book.talents[t]['tree'] in self.trees()}
        return self.learned

    def used(self, tree):
        return sum(r for t, r in self.learned.items() if self.book.talents[t]['tree'] == tree)

    def used_by_skillset(self, skillsets):
        return tuple(self.used(s) for s in skillsets)

    def unspent(self):
        return max(0, points_for_level(self.level()) - sum(self.learned.values()))

    def taught_spell_talents(self):
        return set(self.learned)

    def modifiers(self):
        out = []
        for talent, rank in self.learned.items():
            ranks = self.book.talents[talent]['ranks']
            spell = self.book.get(ranks[min(rank, len(ranks)) - 1]) if ranks else None
            if spell is not None:
                out.extend(sp.modifiers_of(spell))
        return out

    def check(self, talent_id, rank):
        """-> error text or None for raising `talent_id` to `rank`."""
        t = self.book.talents.get(talent_id)
        if t is None or t['tree'] not in self.trees():
            return 'not a talent of your class'
        current = self.learned.get(talent_id, 0)
        if not current < rank <= t['max_rank']:
            return f"rank {rank} is not above {current} and at most {t['max_rank']}"
        if self.used(t['tree']) < t['req']:
            return f"needs {t['req']} points in this tree"
        for pre in t['prereq']:
            need = self.book.talents.get(pre)
            if need and self.learned.get(pre, 0) < need['max_rank']:
                return f"needs {need['name']} at rank {need['max_rank']}"
        if rank - current > self.unspent():
            return 'not enough talent points'
        return None

    def learn(self, talent_id, rank):
        error = self.check(talent_id, rank)
        if error:
            log.info('%s talent %s rank %s refused: %s', self.s.peer, talent_id, rank, error)
            return error
        spent = rank - self.learned.get(talent_id, 0)
        self.learned[talent_id] = rank
        self.s.db.set_character_talent(self.s.selected_guid, talent_id, rank)
        self.s.send(0x0294, wire.build_talent_active_resp(talent_id, rank, spent))
        self.send_points()
        self.g.refresh_kit()
        if self.s.world_ready:
            self.s.refresh_hero_stats()          # passive attribute talents (hero_buffs.talent_effects)
        return None

    def reset(self):
        self.learned.clear()
        self.s.db.reset_character_talents(self.s.selected_guid)
        self.s.send(0x0296, self.block())
        self.send_points()
        self.g.refresh_kit()
        if self.s.world_ready:
            self.s.refresh_hero_stats()          # passive attribute talents (hero_buffs.talent_effects)

    def block(self):
        skillsets = self.g.skillsets.get(str(self.klass()), (0, 0, 0))
        return wire.build_talent_block(skillsets, self.used_by_skillset(skillsets), self.learned)

    def send_points(self):
        if self.s.world_ready:
            self.s.gm.set_fields({F_TALENT_POINTS: self.unspent()})

    def describe(self):
        lines = []
        for talent, rank in sorted(self.learned.items()):
            t = self.book.talents[talent]
            lines.append(f"#{talent} {t['name']} {rank}/{t['max_rank']} (tree {t['tree']})")
        return lines


def handlers(session) -> dict:
    """C2S talent requests for WorldSession's dispatch table (no-ops without gameplay data)."""
    def talents():
        game = session.gameplay
        if game is None or not session.world_ready or not game.book:
            return None
        return game.talents

    def on_talent_active(payload):
        t = talents()
        if t is not None and len(payload) >= 8:
            r = PacketReader(payload)
            t.learn(r.u32(), r.u32())

    def on_talent_query(payload):
        t = talents()
        if t is not None and len(payload) >= 8:
            guid = PacketReader(payload).u64()
            if guid == ch.wire_guid(session.selected_guid):
                session.send(0x0298, PacketWriter().u64(guid).raw(t.block()).bytes())
    return {0x0293: on_talent_active, 0x0297: on_talent_query}
