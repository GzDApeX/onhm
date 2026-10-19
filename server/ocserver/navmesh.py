"""Walkable data for creature movement: per-map navmeshes, path search and ground height.

Source [C data]: every world_split/<world>/effective_pc_base.bin (a zip) holds
world/<world>/navmesh/<tx>_<ty>.nav, one Recast/Detour tile per 64 x 64 units: magic 'DNAV',
version 4 (an old Detour tile layout, see navmesh_build.py). The client never reads them (no
navmesh code or strings in ONHMClient; it walks on CPhysics + terrain heights instead), so they
are [I] the original server's walkable data. Coordinates are the game's own (x, height, z):
the High Forest start point (-298.7, 8.0, 24.2) lies on a polygon 8.0-8.8 high.
scripts/extract_navmesh.py turns them into data/navmesh/<world>.onav (this module's format) plus
maps.json (map_info id -> world).

.onav = xz-compressed little-endian blob:
  header  '<4sI7I'  b'ONAV', version, tile size, tiles, verts, polys, links, detail verts, detail tris
  tiles   n x '<iiII'  tx, ty, first poly, poly count (polys are stored tile by tile)
  verts   i32 x[], y[], z[]  in 1/16 units
  polys   u8 vertex count[], then i32 vertex indices, delta-coded
  links   u8 count per poly[], i32 neighbour - poly[], u8 edge[], u8 tmin[], u8 tmax[]
          (the portal is the part tmin..tmax/255 of the edge, as Detour's dtLink bmin/bmax)
  detail  u16 vert count per poly[], u16 tri count per poly[], i32 x[], y[], z[] (1/16 units),
          u8 x 3 per tri: < poly vertex count = poly vertex, else that poly's detail vertex
Everything here is [I] server policy: the search, its limits and the funnel are ours.
"""
from array import array
from itertools import accumulate
import heapq
import json
import logging
import lzma
import math
from pathlib import Path
import struct
import threading

MAGIC, VERSION = b'ONAV', 1
SCALE = 16.0
HEADER = struct.Struct('<4sI7I')
MAX_PATH_POINTS = 32        # [C] LoadMoveInfoFromPack: more than 0x20 points clears the path
SEARCH_NODES = 4096         # A* gives up (partial path) after this many polygons
log = logging.getLogger(__name__)


def _ints(blob, off, n, code='i'):
    a = array(code)
    a.frombytes(blob[off:off + n * a.itemsize])
    return a, off + n * a.itemsize


def _offsets(counts):
    return array('I', accumulate(counts, initial=0))


class NavMesh:
    def __init__(self, blob):
        magic, version, size, ntiles, nverts, npolys, nlinks, ndverts, ndtris = HEADER.unpack_from(blob)
        if magic != MAGIC or version != VERSION:
            raise ValueError('not an ONAV v1 navmesh')
        self.tile_size = float(size)
        off = HEADER.size
        self.tiles = {}
        for i in range(ntiles):
            tx, ty, first, count = struct.unpack_from('<iiII', blob, off + i * 16)
            self.tiles[tx, ty] = (first, count)
        off += ntiles * 16
        self.vx, off = _ints(blob, off, nverts)
        self.vy, off = _ints(blob, off, nverts)
        self.vz, off = _ints(blob, off, nverts)
        nv = blob[off:off + npolys]
        off += npolys
        self.pstart = _offsets(nv)
        deltas, off = _ints(blob, off, self.pstart[-1])
        self.pverts = array('i', accumulate(deltas))
        lc = blob[off:off + npolys]
        off += npolys
        self.lstart = _offsets(lc)
        rel, off = _ints(blob, off, nlinks)
        owner = [p for p in range(npolys) for _ in range(lc[p])]
        self.lnei = array('i', (r + p for r, p in zip(rel, owner)))
        self.ledge, self.ltmin, self.ltmax = (blob[off + k * nlinks:off + (k + 1) * nlinks] for k in range(3))
        off += 3 * nlinks
        dvc, off = _ints(blob, off, npolys, 'H')
        dtc, off = _ints(blob, off, npolys, 'H')
        self.dvstart, self.dtstart = _offsets(dvc), _offsets(dtc)
        self.dx, off = _ints(blob, off, ndverts)
        self.dy, off = _ints(blob, off, ndverts)
        self.dz, off = _ints(blob, off, ndverts)
        self.dtris = blob[off:off + 3 * ndtris]
        self.npolys = npolys

    @classmethod
    def load(cls, path):
        return cls(lzma.decompress(Path(path).read_bytes()))

    # -- geometry -----------------------------------------------------------
    def poly_points(self, p):
        vx, vy, vz = self.vx, self.vy, self.vz
        return [(vx[v] / SCALE, vy[v] / SCALE, vz[v] / SCALE)
                for v in self.pverts[self.pstart[p]:self.pstart[p + 1]]]

    def _detail_point(self, p, pts, i):
        if i < len(pts):
            return pts[i]
        d = self.dvstart[p] + i - len(pts)
        return (self.dx[d] / SCALE, self.dy[d] / SCALE, self.dz[d] / SCALE)

    def poly_height(self, p, x, z, pts=None):
        """Ground height of polygon p at (x, z) from its detail triangles, or None outside it."""
        pts = pts or self.poly_points(p)
        tris = self.dtris
        for t in range(self.dtstart[p], self.dtstart[p + 1]):
            a, b, c = (self._detail_point(p, pts, tris[t * 3 + k]) for k in range(3))
            h = _tri_height(a, b, c, x, z)
            if h is not None:
                return h
        for i in range(1, len(pts) - 1):        # no detail mesh: the polygon's own fan
            h = _tri_height(pts[0], pts[i], pts[i + 1], x, z)
            if h is not None:
                return h
        return None

    def _tile_polys(self, x, z, reach):
        s = self.tile_size
        for tx in range(math.floor((x - reach) / s), math.floor((x + reach) / s) + 1):
            for ty in range(math.floor((z - reach) / s), math.floor((z + reach) / s) + 1):
                first, count = self.tiles.get((tx, ty), (0, 0))
                yield from range(first, first + count)

    def find_poly(self, pos, reach=4.0, climb=5.0):
        """(poly, point on the mesh) nearest to pos: the polygon under it whose ground is closest
        to pos's height, else the nearest edge point within `reach` (x/z). None when nothing is
        within reach or every candidate is more than `climb` above/below."""
        x, y, z = pos
        best, best_score = None, None
        for p in self._tile_polys(x, z, reach):
            pts = self.poly_points(p)
            xs = [q[0] for q in pts]
            zs = [q[2] for q in pts]
            if x < min(xs) - reach or x > max(xs) + reach or z < min(zs) - reach or z > max(zs) + reach:
                continue
            if _inside(x, z, pts):
                h = self.poly_height(p, x, z, pts)
                if h is None:
                    continue
                point, flat = (x, h, z), 0.0
            else:
                point, flat = _closest_on_edges(x, z, pts)
                if flat > reach:
                    continue
            dy = abs(point[1] - y)
            if dy > climb:
                continue
            score = flat + dy
            if best_score is None or score < best_score:
                best, best_score = (p, point), score
        return best

    def ground(self, pos, reach=1.0):
        """pos with its height clamped to the mesh under it (unchanged when off the mesh)."""
        hit = self.find_poly(pos, reach)
        return (pos[0], hit[1][1], pos[2]) if hit else tuple(pos)

    def portal(self, p, link):
        pts = self.poly_points(p)
        e = self.ledge[link]
        a, b = pts[e], pts[(e + 1) % len(pts)]
        t0, t1 = self.ltmin[link] / 255.0, self.ltmax[link] / 255.0
        return _lerp(a, b, t0), _lerp(a, b, t1)

    # -- search -------------------------------------------------------------
    def find_path(self, start, end, max_nodes=SEARCH_NODES, reach=4.0):
        """Straight-line corners from start to end over the mesh, [start', ..., end'] (both
        snapped onto it). When end can't be reached, the path to the reachable polygon nearest
        to it. None when start or end is off the mesh."""
        s = self.find_poly(start, reach)
        e = self.find_poly(end, reach)
        if s is None or e is None:
            return None
        (sp, spt), (ep, ept) = s, e
        if sp == ep:
            return [spt, ept]
        node_pos = {sp: spt}
        g = {sp: 0.0}
        came = {sp: None}
        heap = [(math.dist(spt, ept), 0, sp)]
        closest, closest_h = sp, math.dist(spt, ept)
        tie, done = 0, 0
        while heap and done < max_nodes:
            _, _, p = heapq.heappop(heap)
            if p == ep:
                closest = ep
                break
            done += 1
            for link in range(self.lstart[p], self.lstart[p + 1]):
                q = self.lnei[link]
                a, b = self.portal(p, link)
                mid = ((a[0] + b[0]) / 2, (a[1] + b[1]) / 2, (a[2] + b[2]) / 2)
                cost = g[p] + math.dist(node_pos[p], mid)
                if q == ep:
                    cost += math.dist(mid, ept)
                if cost >= g.get(q, math.inf):
                    continue
                g[q], came[q], node_pos[q] = cost, (p, link), mid
                h = math.dist(mid, ept)
                if h < closest_h:
                    closest, closest_h = q, h
                tie += 1
                heapq.heappush(heap, (cost + h, tie, q))
        corridor, portals = [closest], []
        while came[corridor[-1]] is not None:
            p, link = came[corridor[-1]]
            portals.append(self.portal(p, link))
            corridor.append(p)
        corridor.reverse()
        portals.reverse()
        if closest != ep:
            ept = node_pos[closest] if closest != sp else spt
        path = _funnel(spt, ept, portals)
        out = [spt]
        for pt in path[1:-1]:
            out.append(self.ground(pt) if self.find_poly(pt, 0.5) else pt)
        out.append(ept)
        return out


# -- helpers ----------------------------------------------------------------
def _lerp(a, b, t):
    return (a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t)


def _tri_height(a, b, c, x, z):
    den = (b[2] - c[2]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[2] - c[2])
    if abs(den) < 1e-9:
        return None
    w1 = ((b[2] - c[2]) * (x - c[0]) + (c[0] - b[0]) * (z - c[2])) / den
    w2 = ((c[2] - a[2]) * (x - c[0]) + (a[0] - c[0]) * (z - c[2])) / den
    w3 = 1 - w1 - w2
    if min(w1, w2, w3) < -1e-4:
        return None
    return w1 * a[1] + w2 * b[1] + w3 * c[1]


def _inside(x, z, pts):
    hit = False
    j = len(pts) - 1
    for i in range(len(pts)):
        (x1, _, z1), (x2, _, z2) = pts[i], pts[j]
        if (z1 > z) != (z2 > z) and x < (x2 - x1) * (z - z1) / (z2 - z1) + x1:
            hit = not hit
        j = i
    return hit


def _closest_on_edges(x, z, pts):
    best, best_d = None, math.inf
    for i in range(len(pts)):
        a, b = pts[i], pts[(i + 1) % len(pts)]
        dx, dz = b[0] - a[0], b[2] - a[2]
        span = dx * dx + dz * dz
        t = 0.0 if span == 0 else max(0.0, min(1.0, ((x - a[0]) * dx + (z - a[2]) * dz) / span))
        q = _lerp(a, b, t)
        d = math.hypot(q[0] - x, q[2] - z)
        if d < best_d:
            best, best_d = q, d
    return best, best_d


def _area2(a, b, c):
    """Detour dtTriArea2D (x/z)."""
    return (c[0] - a[0]) * (b[2] - a[2]) - (b[0] - a[0]) * (c[2] - a[2])


def _same(a, b):
    return (a[0] - b[0]) ** 2 + (a[2] - b[2]) ** 2 < 1e-6


def _funnel(start, end, portals):
    """Simple stupid funnel (Detour findStraightPath) over (left, right) portals."""
    portals = [(start, start)] + list(portals) + [(end, end)]
    path = [start]
    apex = left = right = start
    apex_i = left_i = right_i = 0
    i = 1
    while i < len(portals):
        pl, pr = portals[i]
        if _area2(apex, right, pr) <= 0:
            if _same(apex, right) or _area2(apex, left, pr) > 0:
                right, right_i = pr, i
            else:
                if not _same(path[-1], left):
                    path.append(left)
                apex = right = left
                apex_i = right_i = left_i
                i = apex_i + 1
                continue
        if _area2(apex, left, pl) >= 0:
            if _same(apex, left) or _area2(apex, right, pl) < 0:
                left, left_i = pl, i
            else:
                if not _same(path[-1], right):
                    path.append(right)
                apex = left = right
                apex_i = left_i = right_i
                i = apex_i + 1
                continue
        i += 1
    if not _same(path[-1], end) or len(path) == 1:
        path.append(end)
    return path


def path_length(path):
    return sum(math.dist(a, b) for a, b in zip(path, path[1:]))


def walk(path, distance):
    """Move `distance` along path: (new position, remaining path starting there)."""
    pos = path[0]
    for i in range(1, len(path)):
        step = math.dist(pos, path[i])
        if step >= distance:
            t = distance / step if step else 1.0
            pos = _lerp(pos, path[i], t)
            return pos, [pos] + list(path[i:])
        distance -= step
        pos = path[i]
    return pos, [pos]


def trim_end(path, distance):
    """path without its last `distance` units (never shorter than its first point)."""
    total = path_length(path)
    if total <= distance:
        return [path[0]]
    return _cut(path, total - distance)


def _cut(path, keep):
    out = [path[0]]
    for a, b in zip(path, path[1:]):
        step = math.dist(a, b)
        if step >= keep:
            out.append(_lerp(a, b, keep / step if step else 1.0))
            return out
        keep -= step
        out.append(b)
    return out


# -- per-map cache ----------------------------------------------------------
_cache = {}
_lock = threading.Lock()


def for_map(directory, map_id):
    """The navmesh for a map_info id, or None (no data, or still loading in the background:
    the first call starts the load so the server loop never waits on it)."""
    key = (str(directory), map_id)
    with _lock:
        if key in _cache:
            return _cache[key]
        _cache[key] = None
    index = Path(directory) / 'maps.json'
    try:
        world = json.loads(index.read_text()).get(str(map_id))
    except (OSError, ValueError):
        return None
    if not world:
        return None
    path = Path(directory) / f'{world}.onav'

    def load():
        try:
            mesh = NavMesh.load(path)
        except (OSError, ValueError, lzma.LZMAError) as exc:
            log.warning('navmesh %s: %s', path, exc)
            return
        with _lock:
            _cache[key] = mesh
        log.info('navmesh %s loaded for map %s: %d polygons', path.name, map_id, mesh.npolys)
    threading.Thread(target=load, name=f'navmesh-{map_id}', daemon=True).start()
    return None
