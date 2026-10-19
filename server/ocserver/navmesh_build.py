"""Offline: client Detour tiles (world_split .nav) -> one compact .onav per world (navmesh.py).

Tile layout [C data]: every .nav in the shipped worlds parses exactly with the 2010-era Detour
v4 layout below (file size = header + sections, no slack, checked on all of them):
  header '<4s13i10f' (96 bytes): 'VAND' (DT_NAVMESH_MAGIC 'DNAV' little-endian), version 4,
         x, y (tile grid position), userId, polyCount, vertCount, maxLinkCount,
         detailMeshCount, detailVertCount, detailTriCount, bvNodeCount, offMeshConCount,
         offMeshBase, walkableHeight 1.8, walkableRadius 0.1, walkableClimb 0.9,
         bmin[3], bmax[3], bvQuantFactor
  verts      vertCount x f32[3]
  polys      polyCount x '<I6H6HHBB' (firstLink, verts[6], neis[6], flags, vertCount, area|type);
             neis: 0 = wall, 0x8000|side = edge on the tile border, else neighbour index + 1
  links      maxLinkCount x 12 bytes (runtime scratch, ignored)
  detail     detailMeshCount x '<4H' (vertBase, vertCount, triBase, triCount)
  dverts     detailVertCount x f32[3]
  dtris      detailTriCount x u8[4] (3 vertex indices + edge flags)
  bvtree, off-mesh connections: ignored (no shipped tile has off-mesh connections).
Every polygon has flags 1 and area 0, so all of them are walkable. Border edges are joined
here the way dtNavMesh::connectExtLinks does at runtime: same border line, overlapping span,
heights within reach.
"""
import lzma
import math
import struct
from array import array

from .navmesh import HEADER, MAGIC, SCALE, VERSION

TILE_HEADER = struct.Struct('<4s13i10f')
POLY = struct.Struct('<I6H6HHBB')
EXT_LINK = 0x8000
BORDER_EPS = 0.01
LINK_CLIMB = 2.0            # [I] max height gap where two border edges meet


def parse_tile(data):
    h = TILE_HEADER.unpack_from(data)
    magic, version, tx, ty, _, pc, vc, mlc, dmc, dvc, dtc, bvc, omc, _ = h[:14]
    floats = h[14:]                 # walkableHeight, walkableRadius, walkableClimb, bmin, bmax, quant
    if magic != b'VAND' or version != 4:
        raise ValueError('not a Detour v4 tile')
    expect = 96 + vc * 12 + pc * 32 + mlc * 12 + dmc * 8 + dvc * 12 + dtc * 4 + bvc * 16 + omc * 36
    if expect != len(data):
        raise ValueError(f'tile size {len(data)} != {expect}')
    off = 96
    verts = list(struct.unpack_from(f'<{vc * 3}f', data, off))
    off += vc * 12
    polys = []
    for i in range(pc):
        r = POLY.unpack_from(data, off + i * 32)
        n = r[14]
        polys.append(dict(verts=list(r[1:1 + n]), neis=list(r[7:7 + n]), flags=r[13], area=r[15]))
    off += pc * 32 + mlc * 12
    for i in range(dmc):
        vb, vcount, tb, tcount = struct.unpack_from('<4H', data, off + i * 8)
        polys[i].update(dvbase=vb, dvcount=vcount, dtbase=tb, dtcount=tcount)
    off += dmc * 8
    dverts = list(struct.unpack_from(f'<{dvc * 3}f', data, off))
    off += dvc * 12
    dtris = data[off:off + dtc * 4]
    return dict(x=tx, y=ty, bmin=floats[3:6], bmax=floats[6:9], climb=floats[2],
                verts=verts, polys=polys, dverts=dverts, dtris=dtris)


def _border(tile, a, b):
    """(neighbour tile, axis along the border, line coordinate) for an edge on the tile's
    border, else None. axis 0 = the edge runs along x (a z border), 2 = along z."""
    (x0, _, z0), (x1, _, z1) = tile['bmin'], tile['bmax']
    tx, ty = tile['x'], tile['y']
    for coord, line, step, along in ((0, x1, (1, 0), 2), (0, x0, (-1, 0), 2),
                                     (2, z1, (0, 1), 0), (2, z0, (0, -1), 0)):
        if abs(a[coord] - line) < BORDER_EPS and abs(b[coord] - line) < BORDER_EPS:
            return (tx + step[0], ty + step[1]), along, line
    return None


def _height_at(a, b, along, c):
    span = b[along] - a[along]
    t = 0.5 if span == 0 else (c - a[along]) / span
    return a[1] + (b[1] - a[1]) * t


def build(tiles):
    """Merge parsed tiles into .onav bytes (uncompressed)."""
    tiles = sorted(tiles, key=lambda t: (t['x'], t['y']))
    sizes = {round(t['bmax'][0] - t['bmin'][0]) for t in tiles} | {round(t['bmax'][2] - t['bmin'][2]) for t in tiles}
    if len(sizes) != 1:
        raise ValueError(f'mixed tile sizes {sizes}')
    size = sizes.pop()
    vbase, pbase, at = {}, {}, {}
    nverts = npolys = 0
    for t in tiles:
        key = (t['x'], t['y'])
        if key in at:
            raise ValueError(f'duplicate tile {key}')
        if (round(t['bmin'][0]), round(t['bmin'][2])) != (t['x'] * size, t['y'] * size):
            raise ValueError(f'tile {key} is not on the {size}-unit grid')
        at[key] = t
        vbase[key], pbase[key] = nverts, npolys
        nverts += len(t['verts']) // 3
        npolys += len(t['polys'])

    def vert(t, i):
        return tuple(t['verts'][i * 3:i * 3 + 3])

    # Border edges per tile: (poly index, edge, a, b, along, line)
    borders = {}
    for t in tiles:
        key = (t['x'], t['y'])
        for pi, p in enumerate(t['polys']):
            n = len(p['verts'])
            for e, nei in enumerate(p['neis']):
                if nei & EXT_LINK:
                    a, b = vert(t, p['verts'][e]), vert(t, p['verts'][(e + 1) % n])
                    side = _border(t, a, b)
                    if side:
                        borders.setdefault(key, []).append((pi, e, a, b) + side)
    links = []      # per global poly: [(neighbour, edge, tmin, tmax)]
    for t in tiles:
        key = (t['x'], t['y'])
        for pi, p in enumerate(t['polys']):
            out = []
            for e, nei in enumerate(p['neis']):
                if nei and not nei & EXT_LINK:
                    out.append((pbase[key] + nei - 1, e, 0, 255))
            links.append(out)
    for key, edges in borders.items():
        for pi, e, a, b, other, along, line in edges:
            for qi, _, c, d, back, along2, line2 in borders.get(other, ()):
                if back != key or along2 != along or abs(line2 - line) > BORDER_EPS:
                    continue
                lo = max(min(a[along], b[along]), min(c[along], d[along]))
                hi = min(max(a[along], b[along]), max(c[along], d[along]))
                if hi - lo < 0.01:
                    continue
                mid = (lo + hi) / 2
                if abs(_height_at(a, b, along, mid) - _height_at(c, d, along, mid)) > LINK_CLIMB:
                    continue
                span = b[along] - a[along]
                t0, t1 = sorted(((lo - a[along]) / span, (hi - a[along]) / span))
                links[pbase[key] + pi].append((pbase[other] + qi, e, max(0, math.floor(t0 * 255)),
                                               min(255, math.ceil(t1 * 255))))

    q = lambda v: round(v * SCALE)  # noqa: E731
    out = bytearray()
    ndverts = sum(len(t['dverts']) // 3 for t in tiles)
    ndtris = sum(p.get('dtcount', 0) for t in tiles for p in t['polys'])
    nlinks = sum(len(x) for x in links)
    out += HEADER.pack(MAGIC, VERSION, size, len(tiles), nverts, npolys, nlinks, ndverts, ndtris)
    for t in tiles:
        out += struct.pack('<iiII', t['x'], t['y'], pbase[t['x'], t['y']], len(t['polys']))
    for k in range(3):
        out += array('i', (q(v) for t in tiles for v in t['verts'][k::3])).tobytes()
    out += bytes(len(p['verts']) for t in tiles for p in t['polys'])
    flat = [vbase[t['x'], t['y']] + v for t in tiles for p in t['polys'] for v in p['verts']]
    out += array('i', (v - prev for v, prev in zip(flat, [0] + flat))).tobytes()
    out += bytes(len(x) for x in links)
    out += array('i', (n - p for p, ls in enumerate(links) for n, _, _, _ in ls)).tobytes()
    for k in (1, 2, 3):
        out += bytes(link[k] for ls in links for link in ls)
    # Detail meshes: stored per poly in poly order (Detour already keeps them that way).
    dv = {k: [] for k in range(3)}
    dvcounts, dtcounts, tris = array('H'), array('H'), bytearray()
    for t in tiles:
        for p in t['polys']:
            vb, vc = p.get('dvbase', 0), p.get('dvcount', 0)
            tb, tc = p.get('dtbase', 0), p.get('dtcount', 0)
            dvcounts.append(vc)
            dtcounts.append(tc)
            for k in range(3):
                dv[k].extend(q(v) for v in t['dverts'][vb * 3 + k:(vb + vc) * 3:3])
            for i in range(tb, tb + tc):
                tris += t['dtris'][i * 4:i * 4 + 3]
    out += dvcounts.tobytes() + dtcounts.tobytes()
    for k in range(3):
        out += array('i', dv[k]).tobytes()
    out += tris
    return bytes(out)


def compress(blob):
    return lzma.compress(blob, preset=9 | lzma.PRESET_EXTREME)
