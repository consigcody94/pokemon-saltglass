"""Layout composer: paint custom outdoor maps from General+Petalburg metatiles.

Blocks are raw u16 values: metatile id | collision<<10 | elevation<<12. Raw values for each id
are sampled from vanilla maps so collision/elevation match what the engine expects.
"""
import json
import os
import random
import struct

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
LAYOUTS_JSON = os.path.join(ROOT, "data", "layouts", "layouts.json")
TEMPLATES = os.path.join(os.path.dirname(os.path.abspath(__file__)), "vanilla_templates")


def template_dir(name):
    """Vanilla maps used as templates live in vanilla_templates/ (the Hoenn maps are pruned from data/maps)."""
    p = os.path.join(TEMPLATES, name)
    return p if os.path.isdir(p) else os.path.join(ROOT, "data", "maps", name)
_LAY = {l["id"]: l for l in json.load(open(LAYOUTS_JSON))["layouts"]}


def _blocks(lid):
    l = _LAY[lid]
    raw = open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read()
    return l["width"], l["height"], list(struct.unpack("<%dH" % (len(raw) // 2), raw))


# sample raw values (with collision + elevation) per metatile id from vanilla outdoor maps
RAW = {}
for _lid in ("LAYOUT_PETALBURG_CITY", "LAYOUT_LITTLEROOT_TOWN", "LAYOUT_OLDALE_TOWN", "LAYOUT_ROUTE101", "LAYOUT_ROUTE102"):
    _w, _h, _v = _blocks(_lid)
    for _b in _v:
        RAW.setdefault(_b & 0x3FF, _b)


def raw(mid, collision=None):
    v = RAW.get(mid, mid | (3 << 12))
    if collision is not None:
        v = (v & ~0x0C00) | (collision << 10)
    return v


def grab(lid, x, y, w, h):
    W, H, v = _blocks(lid)
    return [[v[(y + j) * W + (x + i)] for i in range(w)] for j in range(h)]


# ---- building stamps: (blocks, door column)  door is on the bottom row
STAMPS = {
    "house_small": (grab("LAYOUT_PETALBURG_CITY", 9, 16, 4, 4), 1),
    "house_wide": (grab("LAYOUT_PETALBURG_CITY", 5, 2, 5, 4), 2),
    "house_tall": (grab("LAYOUT_LITTLEROOT_TOWN", 2, 4, 5, 5), 3),
    "lab": (grab("LAYOUT_LITTLEROOT_TOWN", 3, 12, 7, 5), 4),
    "gym": (grab("LAYOUT_PETALBURG_CITY", 12, 4, 6, 5), 3),
    "center": (grab("LAYOUT_PETALBURG_CITY", 19, 13, 4, 4), 1),
    "mart": (grab("LAYOUT_PETALBURG_CITY", 24, 9, 4, 4), 1),
}

def _osterra_stamp(name):
    """Porytiles-compiled Osterra building (buildings_merge.py): solid except the door cell."""
    import buildings_merge as bm
    c = bm.CELLS[name]
    dx, dy = c["door"]
    blocks = [[raw(bm.metatile_id(name, i, j), collision=0 if (i, j) == (dx, dy) else 1) & ~0xF000 | (3 << 12)
               for i in range(c["w"])] for j in range(c["h"])]
    return blocks, dx


for _n in ("house_small", "house_wide", "house_tall", "center", "mart", "gym", "lab"):
    STAMPS[_n] = _osterra_stamp(_n)

GRASS, GRASS2, FLOWER, TALL, SIGN = 1, 2, 4, 13, 3
TREE = ((468, 469), (476, 477))
PATH = {"TL": 280, "T": 281, "TR": 282, "L": 288, "C": 289, "R": 290, "BL": 296, "B": 297, "BR": 298}
WATER = {"TL": 176, "T": 177, "TR": 178, "L": 184, "C": 161, "R": 186, "SHORE": 2}


class Canvas:
    def __init__(self, w, h, seed=0):
        self.w, self.h = w, h
        self.b = [[raw(GRASS) for _ in range(w)] for _ in range(h)]
        self.rng = random.Random(seed)
        self.path = set()
        self.blocked = set()   # cells used by stamps/water/trees (keep props off them)
        self.doors = {}

    # -- primitives
    def put(self, x, y, mid, collision=None):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.b[y][x] = raw(mid, collision)

    def tree(self, x, y):
        for j in range(2):
            for i in range(2):
                self.put(x + i, y + j, TREE[j][i])
                self.blocked.add((x + i, y + j))

    def border(self, gaps=(), thickness=2):
        """Tree wall around the map. gaps: list of (side, start, length) left open."""
        open_cells = set()
        for side, start, length in gaps:
            for k in range(length):
                for t in range(thickness):
                    if side == "N": open_cells.add((start + k, t))
                    if side == "S": open_cells.add((start + k, self.h - 1 - t))
                    if side == "W": open_cells.add((t, start + k))
                    if side == "E": open_cells.add((self.w - 1 - t, start + k))
        for y in range(0, self.h, 2):
            for x in range(0, self.w, 2):
                edge = x < thickness or y < thickness or x >= self.w - thickness or y >= self.h - thickness
                cells = [(x + i, y + j) for i in range(2) for j in range(2)]
                if edge and not any(c in open_cells for c in cells):
                    self.tree(x, y)

    def forest(self, x0, y0, x1, y1, density=0.6):
        for y in range(y0 - y0 % 2, y1, 2):
            for x in range(x0 - x0 % 2, x1, 2):
                cells = [(x + i, y + j) for i in range(2) for j in range(2)]
                if any(c in self.path or c in self.blocked for c in cells):
                    continue
                if self.rng.random() < density:
                    self.tree(x, y)

    def forest_walls(self, corridor=4, clearings=()):
        """Solid forest everywhere except within <corridor> tiles of a path, inside clearings
        (list of (cx, cy, r)), or on blocked cells: routes read as a path through woods."""
        import collections
        dist = {p: 0 for p in self.path}
        q = collections.deque(self.path)
        while q:
            x, y = q.popleft()
            if dist[(x, y)] >= corridor:
                continue
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                n = (x + dx, y + dy)
                if 0 <= n[0] < self.w and 0 <= n[1] < self.h and n not in dist:
                    dist[n] = dist[(x, y)] + 1
                    q.append(n)
        def clear(cell):
            return cell in dist or any((cell[0] - cx) ** 2 + (cell[1] - cy) ** 2 <= r * r for cx, cy, r in clearings)
        for y in range(0, self.h, 2):
            for x in range(0, self.w, 2):
                cells = [(x + i, y + j) for i in range(2) for j in range(2)]
                if any(c[0] >= self.w or c[1] >= self.h or c in self.blocked or c in self.path or clear(c) for c in cells):
                    continue
                self.tree(x, y)

    def stamp(self, name, x, y, door_key=None):
        blocks, dcol = STAMPS[name]
        for j, row in enumerate(blocks):
            for i, v in enumerate(row):
                self.b[y + j][x + i] = v
                self.blocked.add((x + i, y + j))
        door = (x + dcol, y + len(blocks) - 1)
        if door_key:
            self.doors[door_key] = door
        return door

    def pond(self, x, y, w, h):
        """Rectangular pond: edge rows/cols included, a shore row is added below."""
        for j in range(h):
            for i in range(w):
                if j == 0:
                    k = "TL" if i == 0 else "TR" if i == w - 1 else "T"
                else:
                    k = "L" if i == 0 else "R" if i == w - 1 else "C"
                self.put(x + i, y + j, WATER[k])
                self.blocked.add((x + i, y + j))
        for i in range(w):
            self.put(x + i, y + h, WATER["SHORE"])

    def path_rect(self, x0, y0, x1, y1):
        for y in range(min(y0, y1), max(y0, y1) + 1):
            for x in range(min(x0, x1), max(x0, x1) + 1):
                if 0 <= x < self.w and 0 <= y < self.h:
                    self.path.add((x, y))

    def road(self, points, width=2):
        """Thick polyline of axis-aligned segments."""
        for (ax, ay), (bx, by) in zip(points, points[1:]):
            if ax == bx:
                self.path_rect(ax, ay, ax + width - 1, by)
            else:
                self.path_rect(ax, ay, bx, ay + width - 1)

    def scatter(self, mid, n, region=None, avoid_path=True):
        x0, y0, x1, y1 = region or (0, 0, self.w, self.h)
        placed = 0
        for _ in range(n * 20):
            if placed >= n:
                break
            x, y = self.rng.randrange(x0, x1), self.rng.randrange(y0, y1)
            if (x, y) in self.blocked or (avoid_path and (x, y) in self.path):
                continue
            self.put(x, y, mid)
            self.blocked.add((x, y))
            placed += 1

    def flower_patches(self, n):
        """A few deliberate 3x2 flower beds in open grass, away from roads (no random speckle)."""
        placed = 0
        for _ in range(n * 30):
            if placed >= n:
                break
            x, y = self.rng.randrange(3, self.w - 6), self.rng.randrange(3, self.h - 5)
            cells = [(x + i, y + j) for i in range(3) for j in range(2)]
            ring = [(x + i, y + j) for i in range(-1, 4) for j in range(-1, 3)]
            if any(c in self.blocked or c in self.path for c in ring):
                continue
            for c in cells:
                self.put(c[0], c[1], FLOWER)
                self.blocked.add(c)
            placed += 1

    def tall_grass(self, x0, y0, x1, y1, fill=0.85):
        for y in range(y0, y1):
            for x in range(x0, x1):
                if (x, y) not in self.blocked and (x, y) not in self.path and self.rng.random() < fill:
                    self.put(x, y, TALL)

    def sign(self, x, y):
        self.put(x, y, SIGN)
        self.blocked.add((x, y))

    # -- sea maps: everything is water except islands
    def sea(self):
        self.water = {(x, y) for y in range(self.h) for x in range(self.w)}
        self.border_block = WATER["C"]

    def island(self, x, y, w, h, trees=True):
        """Organic island inside the box (x, y, w, h): rounded blob with a sandy beach ring and
        trees in the middle. Shapes change in steps of 2 tiles so the water autotiles stay clean."""
        cx, cy = x + w / 2 - 0.5, y + h / 2 - 0.5
        land = set()
        for j in range(0, h, 2):
            for i in range(0, w, 2):
                px, py = x + i + 0.5, y + j + 0.5
                d = ((px - cx) / (w / 2)) ** 2 + ((py - cy) / (h / 2)) ** 2
                if d <= 1.0 + 0.25 * self.rng.random():
                    for a in range(2):
                        for b in range(2):
                            if i + a < w and j + b < h:
                                land.add((x + i + a, y + j + b))
        for cell in land:
            self.water.discard(cell)
            self.put(cell[0], cell[1], GRASS)
        edge = {c for c in land if any((c[0] + dx, c[1] + dy) not in land for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))}
        for c in edge:
            self.path.add(c)                      # sandy beach ring (path tiles)
        if trees and w > 5 and h > 5:
            for j in range(2, h - 2, 2):
                for i in range(2, w - 2, 2):
                    cells = [(x + i + a, y + j + b) for a in range(2) for b in range(2)]
                    if all(c in land and c not in edge for c in cells) and self.rng.random() < 0.7:
                        if not any(c in self.blocked for c in cells):
                            self.tree(x + i, y + j)
        self.island_cells = getattr(self, "island_cells", set()) | land

    def bake_water(self):
        W = getattr(self, "water", None)
        if not W:
            return
        inside = lambda x, y: (x, y) in W or not (0 <= x < self.w and 0 <= y < self.h)
        for (x, y) in W:
            n, wl, e = inside(x, y - 1), inside(x - 1, y), inside(x + 1, y)
            nw, ne = inside(x - 1, y - 1), inside(x + 1, y - 1)
            if not n and not wl: k = "TL"
            elif not n and not e: k = "TR"
            elif not n: k = "T"
            elif not wl: k = "L"
            elif not e: k = "R"
            elif not nw: k = 192
            elif not ne: k = 194
            else: k = "C"
            self.put(x, y, WATER[k] if isinstance(k, str) else k,
                     collision=1 if getattr(self, "lava", False) else None)
        for y in range(1, self.h):
            for x in range(self.w):
                if (x, y) not in W and (x, y - 1) in W and (x, y) not in self.blocked:
                    self.put(x, y, WATER["SHORE"])

    # -- finish
    def bake_paths(self):
        P = self.path
        for (x, y) in P:
            if (x, y) in self.blocked:
                continue
            n, s, w, e = (x, y - 1) in P, (x, y + 1) in P, (x - 1, y) in P, (x + 1, y) in P
            if not n and not w: k = "TL"
            elif not n and not e: k = "TR"
            elif not s and not w: k = "BL"
            elif not s and not e: k = "BR"
            elif not n: k = "T"
            elif not s: k = "B"
            elif not w: k = "L"
            elif not e: k = "R"
            else: k = "C"
            # paths that run into the map edge (exits) stay open
            if (y == 0 or y == self.h - 1) and k in ("TL", "TR", "BL", "BR", "T", "B"):
                k = "L" if not w else "R" if not e else "C"
            if (x == 0 or x == self.w - 1) and k in ("TL", "TR", "BL", "BR", "L", "R"):
                k = "T" if not n else "B" if not s else "C"
            self.put(x, y, PATH[k])

    def connect_doors(self):
        """Give every door a 2-wide path to the nearest road cell (BFS around buildings and trees)."""
        import collections
        for key, (dx, dy) in sorted(self.doors.items()):
            start = (dx, dy + 1)
            if not (0 <= start[1] < self.h) or start in self.path:
                continue
            free = lambda p: 0 <= p[0] < self.w - 1 and 0 <= p[1] < self.h and p not in self.blocked
            prev, q, goal = {start: None}, collections.deque([start]), None
            while q:
                cur = q.popleft()
                if cur in self.path and cur != start:
                    goal = cur
                    break
                for ddx, ddy in ((0, 1), (1, 0), (-1, 0), (0, -1)):
                    n = (cur[0] + ddx, cur[1] + ddy)
                    if n not in prev and free(n):
                        prev[n] = cur
                        q.append(n)
            if goal is None:
                continue
            cur = prev[goal]
            while cur is not None:
                for cell in (cur, (cur[0] + 1, cur[1])):
                    if cell not in self.blocked:
                        self.path.add(cell)
                cur = prev[cur]

    def garden_doors(self):
        """Flower beds either side of each front door, like Emerald's house fronts."""
        for key, (dx, dy) in sorted(self.doors.items()):
            for x in (dx - 2, dx - 3, dx + 3, dx + 4):
                cell = (x, dy + 1)
                if 0 < x < self.w - 1 and dy + 1 < self.h - 2 and cell not in self.blocked and cell not in self.path:
                    self.put(x, dy + 1, FLOWER)
                    self.blocked.add(cell)

    def bake_tree_edges(self):
        """Forest edges: a tree bottom with no tree below uses Emerald's edge tiles (484/485, with
        486/487 at the ends of a run) instead of the interior tiles that look sliced off."""
        mid = lambda x, y: (self.b[y][x] & 0x3FF) if 0 <= x < self.w and 0 <= y < self.h else None
        for y in range(self.h - 1):
            for x in range(self.w):
                m = mid(x, y)
                if m not in (476, 477):
                    continue
                if mid(x, y + 1) in (468, 469):
                    continue
                if m == 476:
                    left_open = mid(x - 1, y) not in (476, 477, 484, 485, 486, 487)
                    new = 486 if left_open else 484
                else:
                    right_open = mid(x + 1, y) not in (476, 477, 484, 485, 486, 487)
                    new = 487 if right_open else 485
                coll = (self.b[y][x] >> 10) & 3
                self.put(x, y, new, collision=coll)

    def walkable(self, x, y):
        return 0 <= x < self.w and 0 <= y < self.h and ((self.b[y][x] >> 10) & 3) == 0

    def save(self, name, primary, secondary):
        """Write data/layouts/<name>/{map,border}.bin and register LAYOUT_<NAME> in layouts.json."""
        import re
        self.connect_doors()
        self.garden_doors()
        self.bake_paths()
        self.bake_water()
        self.bake_tree_edges()
        d = os.path.join(ROOT, "data", "layouts", name)
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, "map.bin"), "wb") as f:
            for row in self.b:
                f.write(struct.pack("<%dH" % self.w, *row))
        with open(os.path.join(d, "border.bin"), "wb") as f:
            bb = getattr(self, "border_block", None)
            if bb is not None:
                f.write(struct.pack("<4H", *(raw(bb),) * 4))
            else:
                f.write(struct.pack("<4H", raw(468), raw(469), raw(476), raw(477)))
        lid = "LAYOUT_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).upper()
        j = json.load(open(LAYOUTS_JSON))
        entry = {"id": lid, "name": f"{name}_Layout", "width": self.w, "height": self.h,
                 "primary_tileset": primary, "secondary_tileset": secondary,
                 "border_filepath": f"data/layouts/{name}/border.bin",
                 "blockdata_filepath": f"data/layouts/{name}/map.bin", "layout_version": "emerald"}
        j["layouts"] = [l for l in j["layouts"] if l["id"] != lid] + [entry]
        json.dump(j, open(LAYOUTS_JSON, "w"), indent=2)
        _LAY[lid] = entry
        return lid
