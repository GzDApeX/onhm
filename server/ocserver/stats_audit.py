"""Report implemented values separately from original-game correctness.

This module does not calculate or guess missing original server formulas.
Wire field identities are not evidence that their current values are authentic.
"""
import math
import struct

from .protocol import character as ch
from .catalog import item_facets


def equipment_stats_audit(row, items, catalog):
    entries = []
    for item in items:
        if not 0 <= item['slot'] < 21:
            continue
        template = catalog.get(item['entry_id'])
        facets = item_facets(template or {})
        mask, required = facets['class_mask'], facets['required_level']
        entries.append(dict(entry=item['entry_id'], slot=item['slot'],
                            name=(template or {}).get('name') or 'Unknown item',
                            class_allowed=(mask == 0 or bool(mask & (1 << row['class']))) if mask is not None else None,
                            level_allowed=row['level'] >= required if required is not None else None,
                            required_level=required))
    return dict(items=entries, checked=len(entries),
                conflicts=sum(item['class_allowed'] is False or item['level_allowed'] is False for item in entries),
                unknown=sum(item['class_allowed'] is None or item['level_allowed'] is None for item in entries),
                scope='Class mask and required level only; item stat bonuses are added to the attributes regardless, sets, enchants and other restrictions are not calculated.')


def character_stats_audit(row, session=None, items=None, catalog=None, start=None):
    """items/catalog (db item rows, entry -> catalog row) add equipped gear bonuses; start: the
    race/class's level-1 primary stats (server_tables.start_stats); read-only."""
    from . import hero_stats
    live = session is not None and session.world_ready
    fields = session.hero_fields if live else {}
    def speed(index):
        if index not in fields:
            return None
        value = struct.unpack('<f', struct.pack('<I', fields[index]))[0]
        return value if math.isfinite(value) else None
    level = fields.get(ch.F_LEVEL, row['level'])
    equipped = {i['slot']: (catalog or {}).get(i['entry_id'], {}).get('raw') or {}
                for i in items or () if 0 <= i['slot'] < 20}
    computed = hero_stats.compute(row['class'], level, equipped, start=start)
    attrs = computed['attributes']
    return dict(
        original_stats_verified=False,
        level=dict(saved=row['level'], live=fields.get(ch.F_LEVEL),
                   consistent=fields.get(ch.F_LEVEL) == row['level'] if live else None,
                   source='Saved character value; XP curve is a local [I] policy (progression.py).'),
        health=dict(current=fields.get(ch.F_HP), maximum=fields.get(ch.F_MAX_HP),
                    computed_maximum=computed['max_hp'],
                    consistent=(0 <= fields.get(ch.F_HP, -1) <= fields.get(ch.F_MAX_HP, -1)
                                and fields.get(ch.F_MAX_HP, 0) > 0) if live else None,
                    source='Max HP = [I] class/level/Stamina formula + item Health bonuses (hero_stats.py); '
                           'GM/admin overrides last until the next level or gear change.',
                    original_value_verified=False),
        resource=dict(name=hero_stats.resource_name(row['class']),
                      current=fields.get(ch.F_RESOURCE, 0) if live else None,
                      maximum=fields.get(ch.F_MAX_RESOURCE, 0) if live else None,
                      computed_maximum=computed['max_resource'],
                      source='MP = [I] Wisdom/level formula + item Mana; Morale/Vigor are [I] 100-point pools.'),
        movement=dict(walk=speed(ch.F_WALK_SPEED), run=speed(ch.F_RUN_SPEED),
                      source='Local configuration or live override; original base speeds unverified.'),
        attributes=dict(status='inferred', wire_words=hero_stats.ATTR_U32,
                        source='CharacterAttribute slots are [C] (docs/GAMEPLAY.md); base values are [I] '
                               'class/level formulas, gear bonuses are [C data] item stat columns 28..45.',
                        primary_values=dict(strength=attrs[hero_stats.STRENGTH], agility=attrs[hero_stats.AGILITY],
                                            stamina=attrs[hero_stats.STAMINA], wisdom=attrs[hero_stats.WISDOM]),
                        armor=attrs[hero_stats.ARMOR],
                        missing=['original base stats per class/level', 'original rating conversions',
                                 'set bonuses', 'enchants/gems', 'buffs', 'talents']),
        combat=dict(status='prototype', source='Damage/healing = 10 + 2 * hero level; not original spell formulas.'),
    )


def creature_stats_audit(gameplay, entry):
    template = gameplay.templates.get(entry)
    if template is None:
        raise ValueError('Unknown creature template. Use .mobs <name> to find an ID.')
    raw = template['raw']
    return dict(entry=entry, name=template['name'], display_id=template.get('display_id', 0),
                original_stats_verified=False,
                prototype_level=max(1, min(80, int(raw.get('4', 1)))),
                prototype_hp=max(20, min(100000, int(raw.get('7', 100)))),
                raw_candidates={key: raw.get(key) for key in ('4', '5', '7', '8', '14', '15')},
                source='Raw shipped table values; column-to-stat meanings and clamps remain inferred.',
                missing=['verified HP/level selection', 'resources', 'armour', 'damage formulas',
                         'faction/team selection', 'spell effects'])
