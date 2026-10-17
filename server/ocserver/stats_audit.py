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
                scope='Class mask and required level only; stat bonuses, sets, enchants and other restrictions are not calculated.')


def character_stats_audit(row, session=None):
    live = session is not None and session.world_ready
    fields = session.hero_fields if live else {}
    def speed(index):
        if index not in fields:
            return None
        value = struct.unpack('<f', struct.pack('<I', fields[index]))[0]
        return value if math.isfinite(value) else None
    return dict(
        original_stats_verified=False,
        level=dict(saved=row['level'], live=fields.get(ch.F_LEVEL),
                   consistent=fields.get(ch.F_LEVEL) == row['level'] if live else None,
                   source='Saved character value; original level progression is not implemented.'),
        health=dict(current=fields.get(ch.F_HP), maximum=fields.get(ch.F_MAX_HP),
                    consistent=(0 <= fields.get(ch.F_HP, -1) <= fields.get(ch.F_MAX_HP, -1)
                                and fields.get(ch.F_MAX_HP, 0) > 0) if live else None,
                    source='Local test value: login uses 100 HP; GM/admin overrides last until relog.',
                    original_value_verified=False),
        resource=dict(name={1: 'Morale', 3: 'Vigor'}.get(row['class'], 'MP'),
                      current=fields.get(ch.F_RESOURCE, 0) if live else None,
                      maximum=fields.get(ch.F_MAX_RESOURCE, 0) if live else None,
                      source='Resource fields currently default to zero; original values unverified.'),
        movement=dict(walk=speed(ch.F_WALK_SPEED), run=speed(ch.F_RUN_SPEED),
                      source='Local configuration or live override; original base speeds unverified.'),
        attributes=dict(status='unimplemented', wire_words=72,
                        source='CharacterAttribute payload is zeroed on login and equipment changes.',
                        primary_values={name: 0 if live else None for name in ('strength', 'agility', 'stamina', 'wisdom')},
                        missing=['mana/resource', 'strength', 'agility', 'stamina', 'wisdom',
                                 'armour', 'damage', 'hit/critical ratings', 'gear bonuses',
                                 'level/class growth']),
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
