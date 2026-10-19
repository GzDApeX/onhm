"""Navmesh extraction, path search and creature movement around walls (navmesh*.py, combat.py)."""
import math
from pathlib import Path
import random
import struct
import unittest

from ocserver import navmesh as nm, navmesh_build as nb
from ocserver.protocol import combat as wire
from ocserver.protocol.packet import PacketReader
import test_combat as tc

DATA = Path(__file__).resolve().parents[1] / 'data' / 'navmesh'


def detour_tile(tx, ty, size, polys, detail=None):
    """A Detour v4 tile (the client's .nav layout, navmesh_build.py) from polygons given as
    clockwise (x, y, z) lists. Neighbours come from shared edges, tile-border edges get
    0x8000. detail: {poly index: [extra (x, y, z)]} raised as a fan around them."""
    verts, index = [], {}
    def vid(p):
        if p not in index:
            index[p] = len(verts)
            verts.append(p)
        return index[p]
    ids = [[vid(p) for p in poly] for poly in polys]
    owner = {(e[i], e[(i + 1) % len(e)]): n for n, e in enumerate(ids) for i in range(len(e))}
    x0, z0, x1, z1 = tx * size, ty * size, (tx + 1) * size, (ty + 1) * size
    out_polys, dmeshes, dverts, dtris = [], [], [], []
    for n, e in enumerate(ids):
        neis = []
        for i in range(len(e)):
            a, b = verts[e[i]], verts[e[(i + 1) % len(e)]]
            other = owner.get((e[(i + 1) % len(e)], e[i]))
            if other is not None:
                neis.append(other + 1)
            elif (a[0] == b[0] in (x0, x1)) or (a[2] == b[2] in (z0, z1)):
                neis.append(0x8000)
            else:
                neis.append(0)
        out_polys.append(struct.pack('<I6H6HHBB', 0, *(e + [0] * (6 - len(e))), *(neis + [0] * (6 - len(e))),
                                     1, len(e), 0))
        extra = (detail or {}).get(n, [])
        tris = []
        if extra:
            c = len(e)                       # first detail vertex: fan around it
            tris = [(c, i, (i + 1) % len(e)) for i in range(len(e))]
        else:
            tris = [(0, i, i + 1) for i in range(1, len(e) - 1)]
        dmeshes.append(struct.pack('<4H', len(dverts), len(extra), len(dtris), len(tris)))
        dverts += extra
        dtris += tris
    head = struct.pack('<4s13i10f', b'VAND', 4, tx, ty, 0, len(polys), len(verts), 0, len(polys),
                       len(dverts), len(dtris), 0, 0, len(polys), 1.8, 0.1, 0.9,
                       x0, -10, z0, x1, 10, z1, 1.0)
    return (head + struct.pack(f'<{len(verts) * 3}f', *[c for v in verts for c in v]) + b''.join(out_polys)
            + b''.join(dmeshes) + struct.pack(f'<{len(dverts) * 3}f', *[c for v in dverts for c in v])
            + b''.join(struct.pack('<4B', *t, 0) for t in dtris))


def cell(x, z, y=8.0, step=2.0):
    """A clockwise square cell, as Recast winds them."""
    return [(x, y, z), (x, y, z + step), (x + step, y, z + step), (x + step, y, z)]


OX, OZ = -300.0, 20.0         # around the default start point (-298.7, 8.0, 24.2)
WALL = {(3, r) for r in range(4)}   # cells (column, row) missing: a wall at x -294..-292, z 20..28


def walled_mesh():
    """Two 10-unit tiles side by side (2-unit cells, 10 x 5), a wall open only at its north end."""
    tiles = []
    for t in range(2):
        tx = int(OX // 10) + t
        polys = [cell(OX + c * 2, OZ + r * 2) for c in range(t * 5, t * 5 + 5) for r in range(5)
                 if (c, r) not in WALL]
        tiles.append(nb.parse_tile(detour_tile(tx, int(OZ // 10), 10, polys)))
    return nm.NavMesh(nb.build(tiles))


def in_wall(p, eps=1e-3):
    """Strictly inside a wall cell (its edges are walkable)."""
    for c, r in WALL:
        if OX + c * 2 + eps < p[0] < OX + c * 2 + 2 - eps and OZ + r * 2 + eps < p[2] < OZ + r * 2 + 2 - eps:
            return True
    return False


def crosses_wall(path):
    for a, b in zip(path, path[1:]):
        n = max(2, int(math.dist(a, b) * 10))
        if any(in_wall(nm._lerp(a, b, k / n)) for k in range(n + 1)):
            return True
    return False


class NavMeshTests(unittest.TestCase):
    def test_tile_parse_rejects_bad_sizes(self):
        blob = detour_tile(0, 0, 10, [cell(0, 0)])
        self.assertEqual(len(nb.parse_tile(blob)['polys']), 1)
        with self.assertRaises(ValueError):
            nb.parse_tile(blob + b'\0')
        with self.assertRaises(ValueError):
            nb.parse_tile(b'DNAV' + blob[4:])

    def test_round_trip_and_cross_tile_links(self):
        mesh = walled_mesh()
        self.assertEqual(mesh.npolys, 2 * 25 - len(WALL))
        self.assertEqual(len(mesh.tiles), 2)
        # Every poly on the shared border (x = -290) links into the other tile.
        split = mesh.tiles[int(OX // 10) + 1, int(OZ // 10)][0]
        border = [p for p in range(mesh.npolys) if any(abs(q[0] + 290) < 1e-6 for q in mesh.poly_points(p))]
        self.assertEqual(len(border), 10)
        for p in border:
            others = {mesh.lnei[k] for k in range(mesh.lstart[p], mesh.lstart[p + 1])}
            self.assertTrue(any((o >= split) != (p >= split) for o in others), p)

    def test_find_poly_and_ground(self):
        mesh = walled_mesh()
        self.assertEqual(mesh.find_poly((-299, 8.3, 21))[1], (-299, 8.0, 21))
        self.assertIsNone(mesh.find_poly((-299, 30, 21)))             # far above: another floor
        snapped = mesh.find_poly((-293.5, 8, 22), reach=2.0)[1]         # inside the wall
        self.assertEqual(snapped, (-294, 8.0, 22))
        self.assertIsNone(mesh.find_poly((-250, 8, 22)))
        self.assertEqual(mesh.ground((-299, 11, 21)), (-299, 8.0, 21))
        self.assertEqual(mesh.ground((-250, 11, 22)), (-250, 11, 22))  # off the mesh: unchanged

    def test_detail_mesh_heights(self):
        hill = cell(0, 0, y=0.0, step=4.0)
        tile = nb.parse_tile(detour_tile(0, 0, 10, [hill], detail={0: [(2.0, 3.0, 2.0)]}))
        mesh = nm.NavMesh(nb.build([tile]))
        self.assertAlmostEqual(mesh.poly_height(0, 2, 2), 3.0)
        self.assertAlmostEqual(mesh.poly_height(0, 1, 2), 1.5)
        self.assertIsNone(mesh.poly_height(0, 5, 5))

    def test_path_goes_around_the_wall(self):
        mesh = walled_mesh()
        start, end = (-297, 8, 21), (-287, 8, 21)
        self.assertTrue(crosses_wall([start, end]))
        path = mesh.find_path(start, end)
        self.assertEqual(path[0], start)
        self.assertEqual(path[-1], end)
        self.assertFalse(crosses_wall(path))
        self.assertGreater(len(path), 2)
        self.assertTrue(all(p[2] <= 28.0 + 1e-6 for p in path))       # hugs the wall's end
        self.assertTrue(any(abs(p[2] - 28.0) < 1e-6 for p in path))
        self.assertLess(nm.path_length(path), 30)

    def test_open_ground_is_a_straight_line(self):
        mesh = walled_mesh()
        self.assertEqual(mesh.find_path((-289, 8, 21), (-281, 8, 29)), [(-289, 8, 21), (-281, 8, 29)])

    def test_unreachable_goal_gives_a_partial_path(self):
        tiles = [nb.parse_tile(detour_tile(0, 0, 10, [cell(0, 0), cell(6, 0)]))]
        mesh = nm.NavMesh(nb.build(tiles))
        path = mesh.find_path((1, 8, 1), (7, 8, 1))
        self.assertEqual(path, [(1, 8, 1), (1, 8, 1)])                 # stays on its island
        self.assertIsNone(mesh.find_path((1, 8, 1), (30, 8, 1)))       # goal off the mesh

    def test_walk_and_trim(self):
        path = [(0, 0, 0), (3, 0, 0), (3, 0, 4)]
        self.assertEqual(nm.path_length(path), 7)
        pos, rest = nm.walk(path, 5)
        self.assertEqual(pos, (3, 0, 2))
        self.assertEqual(rest, [(3, 0, 2), (3, 0, 4)])
        self.assertEqual(nm.walk(path, 50), ((3, 0, 4), [(3, 0, 4)]))
        self.assertEqual(nm.trim_end(path, 2), [(0, 0, 0), (3, 0, 0), (3, 0, 2)])
        self.assertEqual(nm.trim_end(path, 9), [(0, 0, 0)])

    def test_for_map_without_data(self):
        self.assertIsNone(nm.for_map('/nonexistent', 1))

    def test_creature_move_with_path(self):
        # [C] LoadMoveInfoFromPack @0x100125ad4: n points, the points, then the path index.
        path = [(1., 2., 3.), (4., 2., 3.), (4., 2., 9.)]
        body = wire.build_creature_move(9, path[0], path[-1], 5., path)
        self.assertEqual(body, struct.pack('<QBBiff', 9, 0, 0, 0, 5., 0.) + struct.pack('<fffI', 1., 2., 3., 3)
                         + struct.pack('<9f', *[c for p in path for c in p]) + struct.pack('<IB', 1, 0)
                         + struct.pack('<fffi', 4., 2., 9., -1))
        # Two points is the plain straight leg.
        self.assertEqual(wire.build_creature_move(9, path[0], path[1], 5., path[:2]),
                         wire.build_creature_move(9, path[0], path[1], 5.))
        with self.assertRaises(ValueError):
            wire.build_creature_move(9, path[0], path[1], 5., [path[0]] * 33)


def read_move(body):
    r = PacketReader(body)
    guid = r.u64()
    r.u8(), r.u8(), r.i32()
    speed = r.f32()
    r.f32()
    pos = (r.f32(), r.f32(), r.f32())
    n = r.u32()
    path = [(r.f32(), r.f32(), r.f32()) for _ in range(n)]
    if n:
        r.u32()
    r.u8()
    dest = (r.f32(), r.f32(), r.f32())
    return guid, speed, pos, path or [pos, dest], dest


class FixedRng(tc.AlwaysHit):
    """uniform() gives the low end (roam right away, angle 0) unless told otherwise."""
    angle = 0.0

    def uniform(self, a, b):
        return self.angle if b == 2 * math.pi else a


class CreaturePathingTests(unittest.IsolatedAsyncioTestCase):
    creature_ai = True
    asyncSetUp = tc.CreatureCombatTests.asyncSetUp
    asyncTearDown = tc.CreatureCombatTests.asyncTearDown
    send = tc.CreatureCombatTests.send
    frames = tc.CreatureCombatTests.frames
    setUpGame = tc.CreatureCombatTests.asyncSetUpGame

    async def asyncSetUpGame(self):
        guid = await self.setUpGame(0)
        self.mesh = walled_mesh()
        self.ai.nav = lambda: self.mesh
        self.session.hero_pos = (-298.7, 8.0, 24.2)
        return guid

    async def moves(self):
        return [read_move(body) for op, body in await self.frames() if op == wire.UPDATE_POSITION]

    async def test_chase_walks_around_the_wall(self):
        guid = await self.asyncSetUpGame()
        mob = self.game.creatures[guid]
        mob['pos'] = mob['home'] = (-288.0, 8.0, 24.2)
        self.game.hit(5233, guid, 5)
        await self.frames()
        visited = [mob['pos']]
        for _ in range(20):
            self.ai.tick(0.5)
            for _, speed, pos, path, dest in await self.moves():
                self.assertEqual(speed, tc.combat.CHASE_SPEED)
                self.assertFalse(crosses_wall(path), path)
            visited.append(mob['pos'])
            if math.dist(mob['pos'], self.session.hero_pos) <= tc.combat.MELEE_RANGE:
                break
        self.assertLessEqual(math.dist(mob['pos'], self.session.hero_pos), tc.combat.MELEE_RANGE)
        self.assertFalse(any(in_wall(p) for p in visited))
        self.assertGreater(max(p[2] for p in visited), 27)         # went round the north end
        self.assertTrue(all(p[1] == 8.0 for p in visited))

    async def test_ground_clamp(self):
        guid = await self.asyncSetUpGame()
        mob = self.game.creatures[guid]
        mob['pos'] = mob['home'] = (-288.0, 11.0, 29.0)        # spawned 3 units in the air
        self.game.hit(5233, guid, 5)
        await self.frames()
        self.ai.tick(0.5)
        self.assertEqual(mob['pos'][1], 8.0)
        _, _, pos, _, _ = (await self.moves())[0]
        self.assertEqual(pos[1], 8.0)

    async def test_roam_leg_follows_the_path(self):
        guid = await self.asyncSetUpGame()
        self.ai.rng = FixedRng()
        self.ai.rng.angle = math.pi                               # due west, behind the wall
        self.session.hero_pos = (-280.0, 8.0, 50.0)               # out of aggro range
        mob = self.game.creatures[guid]
        mob['pos'] = mob['home'] = (-290.5, 8.0, 22.0)
        mob['wander'] = 6.0
        self.ai.tick(0.5)
        (_, speed, pos, path, dest), = await self.moves()
        self.assertEqual(speed, tc.combat.WANDER_SPEED)
        self.assertGreater(len(path), 2)
        self.assertFalse(crosses_wall(path))
        self.assertLess(dest[0], -294)
        for _ in range(40):
            self.ai.tick(0.5)
        self.assertLess(math.dist(mob['pos'], dest), 1e-4)       # dest went through f32
        self.assertIsNone(mob['roam_to'])

    async def test_roam_skips_long_detours(self):
        guid = await self.asyncSetUpGame()
        self.ai.rng = FixedRng()
        self.ai.rng.angle = math.pi
        self.session.hero_pos = (-280.0, 8.0, 50.0)
        mob = self.game.creatures[guid]
        mob['pos'] = mob['home'] = (-291.0, 8.0, 20.5)            # wall's far end is 8 north
        mob['wander'] = 3.2                                       # target -294.2: behind the wall
        self.ai.tick(0.5)
        self.assertEqual(await self.moves(), [])
        self.assertIsNone(mob.get('roam_to'))

    async def test_evade_ends_when_home_is_off_the_mesh(self):
        guid = await self.asyncSetUpGame()
        mob = self.game.creatures[guid]
        mob['pos'], mob['home'] = (-297.0, 8.0, 21.0), (-293.0, 8.0, 21.0)   # home inside the wall
        mob['ai'] = 'evade'
        for _ in range(30):
            self.ai.tick(0.5)
            if mob['ai'] is None:
                break
        self.assertIsNone(mob['ai'])
        self.assertFalse(in_wall(mob['pos']))


@unittest.skipUnless((DATA / 'land1.onav').exists(), 'no extracted navmesh data')
class ShippedDataTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.mesh = nm.NavMesh.load(DATA / 'land1.onav')

    def test_start_point_is_on_the_mesh(self):
        # [C data] map_graveyard 2, the High Forest start point.
        p, point = self.mesh.find_poly((-298.67, 8.01, 24.21), reach=0.0)
        self.assertLess(abs(point[1] - 8.01), 1.0)

    def test_wall_east_of_the_start(self):
        # The in-game check: a wall between these two points 4.2 apart.
        a, b = (-277.5, 6.5, 29.0), (-273.3, 6.6, 28.9)
        path = self.mesh.find_path(a, b)
        self.assertLess(math.dist(path[-1], b), 0.1)
        self.assertGreater(nm.path_length(path), 15)

    def test_maps_index(self):
        import json
        index = json.loads((DATA / 'maps.json').read_text())
        self.assertEqual(index['1'], 'land1')
        for world in set(index.values()):
            self.assertTrue((DATA / f'{world}.onav').exists(), world)


if __name__ == '__main__':
    unittest.main()
