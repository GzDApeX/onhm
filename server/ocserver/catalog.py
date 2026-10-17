"""Confirmed item facets; no tier is inferred from rarity or item IDs.

[C] DisplayItemProto @0x10033f690 -> GetQualityColor(proto+0x14): col 5.
[C] _GetAllowableClassString @0x100342d80: proto+0x34, bits 1..4: col 13.
[C] _GetReqLevelString @0x100342b50: proto+0x40: col 16.
[C] CBidQualityData::_InitData @0x1003579ec maps 1..6 to CString IDs
0x378..0x37d. English strings confirmed in string.bin/strings/en.bar.
[C] Class names use CString IDs 0x2e,0x2f,0x32,0x33 in that class reader.
"""
RARITIES = {1: 'Coarse', 2: 'Normal', 3: 'Good', 4: 'Superior', 5: 'Epic', 6: 'Legendary'}
CLASSES = {1: 'Warrior', 2: 'Mage', 3: 'Ranger', 4: 'Monk'}


def item_facets(item):
    raw = item.get('raw', {})
    quality, mask, level = (raw.get(k) for k in ('5', '13', '16'))
    # [C data] inventory types 23..26 map to dedicated decoration slots.
    vanity = raw.get('1') == 4 and raw.get('11') in (23, 24, 25, 26)
    return dict(item, vanity=vanity, vanity_kind={23: 'Wings / back', 24: 'Head ornament',
                25: 'Tail / accessory', 26: 'Effect'}.get(raw.get('11')) if vanity else None,
                rarity=quality, rarity_name=RARITIES.get(quality, 'Unknown'),
                class_mask=mask, classes=[name for key, name in CLASSES.items()
                                         if mask is not None and (mask == 0 or mask & (1 << key))],
                required_level=level)


def filter_options(items):
    qualities = sorted({r['rarity'] for r in items if r['rarity'] is not None})
    return dict(rarities=[dict(id=q, name=RARITIES.get(q, f'Unknown ({q})')) for q in qualities],
                classes=[dict(id=k, name=v) for k, v in CLASSES.items()], tier_supported=False)
