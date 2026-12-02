"""Procedural caves on the General + Cave tilesets (cellular automata, auto walls, ladder exits).

compose_cave(name, w, h, seed) -> (layout_id, info) with 'ladder' (entrance/exit warp tile),
'far' (deepest floor tile from the ladder) and 'spots' (spread floor tiles for trainers/items).
"""
import collections
import os
import random
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
import kit  # noqa: E402

FLOOR, ROCK, LADDER = 513, 529, 575
WALL = {"S": 537, "N": 521, "E": 530, "W": 528, "SE": 539, "SW": 540, "NE": 547, "NW": 548,
        "dSE": 538, "dSW": 536, "dNE": 546, "dNW": 544}
RUBBLE = (514, 515)
RAWC = {}
_w, _h, _v = kit._blocks("LAYOUT_GRANITE_CAVE_1F")
for _b in _v:
    RAWC.setdefault(((_b & 0x3FF), (_b >> 10) & 3), _b)


# --- wall autotile learned from Emerald's own caves (General + Cave tilesets)
LEARN_FROM = ("LAYOUT_GRANITE_CAVE_1F", "LAYOUT_GRANITE_CAVE_B1F", "LAYOUT_GRANITE_CAVE_B2F", "LAYOUT_VICTORY_ROAD_1F")
NB = [(-1, -1), (0, -1), (1, -1), (-1, 0), (1, 0), (-1, 1), (0, 1), (1, 1), (-1, 2), (0, 2), (1, 2)]


def _sig(isfloor, x, y):
    return sum(1 << i for i, (dx, dy) in enumerate(NB) if isfloor(x + dx, y + dy))


def _learn():
    import collections
    votes = collections.defaultdict(collections.Counter)
    for lid in LEARN_FROM:
        try:
            w, h, v = kit._blocks(lid)
        except Exception:
            continue
        coll = lambda x, y: ((v[y * w + x] >> 10) & 3) if 0 <= x < w and 0 <= y < h else 1
        isfloor = lambda x, y: coll(x, y) == 0
        for y in range(h):
            for x in range(w):
                if isfloor(x, y):
                    continue
                sg = _sig(isfloor, x, y)
                if sg:
                    votes[sg][v[y * w + x]] += 1
    return {sg: c.most_common(1)[0][0] for sg, c in votes.items()}


LEARNED = _learn()


def learned_wall(sig):
    if sig in LEARNED:
        return LEARNED[sig]
    best = min(LEARNED, key=lambda k: (bin(k ^ sig).count("1"), k))
    return LEARNED[best]


def rawc(mid, col):
    return RAWC.get((mid, col), mid | (col << 10) | (3 << 12))


def compose_cave(name, w, h, seed, fill=0.44, steps=5, rubble=0.02, sanctum_group=None):
    rng = random.Random(seed)
    g = [[1 if (x in (0, 1, w - 1, w - 2) or y in (0, 1, h - 1, h - 2) or rng.random() < fill) else 0
          for x in range(w)] for y in range(h)]
    for _ in range(steps):
        n = [[0] * w for _ in range(h)]
        for y in range(h):
            for x in range(w):
                if x < 2 or y < 2 or x >= w - 2 or y >= h - 2:
                    n[y][x] = 1
                    continue
                k = sum(g[y + j][x + i] for j in (-1, 0, 1) for i in (-1, 0, 1))
                n[y][x] = 1 if k >= 5 else 0
        g = n
    # keep the largest open region
    seen, best = set(), []
    for y in range(h):
        for x in range(w):
            if g[y][x] == 0 and (x, y) not in seen:
                comp, q = [], collections.deque([(x, y)])
                seen.add((x, y))
                while q:
                    cx, cy = q.popleft()
                    comp.append((cx, cy))
                    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        p = (cx + dx, cy + dy)
                        if 0 <= p[0] < w and 0 <= p[1] < h and g[p[1]][p[0]] == 0 and p not in seen:
                            seen.add(p)
                            q.append(p)
                if len(comp) > len(best):
                    best = comp
    floor = set(best)
    # walls need a full rock tile between floor regions and the cave edge: thin floor already ok
    ladder = max(floor, key=lambda p: (-(p[1]), -abs(p[0] - w // 2)))  # top-most floor, near the middle
    # distances for 'far'
    dist = {ladder: 0}
    parent = {}
    q = collections.deque([ladder])
    while q:
        cx, cy = q.popleft()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            p = (cx + dx, cy + dy)
            if p in floor and p not in dist:
                dist[p] = dist[(cx, cy)] + 1
                parent[p] = (cx, cy)
                q.append(p)
    far = max(dist, key=dist.get)
    route = [far]
    while route[-1] != ladder:
        route.append(parent[route[-1]])
    route.reverse()
    blocks = [[0] * w for _ in range(h)]
    F = lambda x, y: (x, y) in floor
    for y in range(h):
        for x in range(w):
            if F(x, y):
                blocks[y][x] = rawc(FLOOR, 0)
                continue
            sg = _sig(F, x, y)
            if sg:
                blocks[y][x] = learned_wall(sg)
                continue
            s, n, e, wl = F(x, y + 1), F(x, y - 1), F(x + 1, y), F(x - 1, y)
            if s and e: k = "SE"
            elif s and wl: k = "SW"
            elif n and e: k = "NE"
            elif n and wl: k = "NW"
            elif s: k = "S"
            elif n: k = "N"
            elif e: k = "E"
            elif wl: k = "W"
            elif F(x + 1, y + 1): k = "dSE"
            elif F(x - 1, y + 1): k = "dSW"
            elif F(x + 1, y - 1): k = "dNE"
            elif F(x - 1, y - 1): k = "dNW"
            else: k = None
            blocks[y][x] = rawc(WALL[k], 1) if k else rawc(ROCK, 1)
    blocks[ladder[1]][ladder[0]] = rawc(LADDER, 0)
    # rubble decor on floor away from the main line between ladder and far point
    spots = sorted(floor, key=lambda p: dist.get(p, 0))
    rng.shuffle(spots)
    keep = []
    for p in spots:
        if p in (ladder, far) or dist.get(p, 0) < 3 or p in route:
            continue
        if all(abs(p[0] - k[0]) + abs(p[1] - k[1]) >= 5 for k in keep):
            keep.append(p)
        if len(keep) >= 10:
            break
    for p in list(floor):
        if p not in (ladder, far) and p not in keep and p not in route and rng.random() < rubble:
            # never block: only on floor tiles with 3+ floor neighbours
            if sum(F(p[0] + dx, p[1] + dy) for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))) == 4:
                blocks[p[1]][p[0]] = rawc(rng.choice(RUBBLE), 1)
                floor.discard(p)
    if sanctum_group:
        import sanctum_inlays
        sanctum_inlays.mark(blocks, floor, far, route, sanctum_group)
    d = os.path.join(kit.ROOT, "data", "layouts", name)
    os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, "map.bin"), "wb") as f:
        for row in blocks:
            f.write(struct.pack("<%dH" % w, *row))
    with open(os.path.join(d, "border.bin"), "wb") as f:
        f.write(struct.pack("<4H", *(rawc(ROCK, 1),) * 4))
    import json
    import re
    lid = "LAYOUT_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).upper()
    j = json.load(open(kit.LAYOUTS_JSON))
    entry = {"id": lid, "name": f"{name}_Layout", "width": w, "height": h, "primary_tileset": "gTileset_General",
             "secondary_tileset": "gTileset_Cave", "border_filepath": f"data/layouts/{name}/border.bin",
             "blockdata_filepath": f"data/layouts/{name}/map.bin", "layout_version": "emerald"}
    j["layouts"] = [l for l in j["layouts"] if l["id"] != lid] + [entry]
    json.dump(j, open(kit.LAYOUTS_JSON, "w"), indent=2)
    kit._LAY[lid] = entry
    return lid, dict(ladder=ladder, far=far, spots=keep, floor=floor, route=route)


if __name__ == "__main__":
    print(compose_cave("GalenaSeamCavern", 44, 30, 7))
