"""Procedural house interiors on the Building + GenericBuilding tilesets.

compose_house(name, seed) -> (layout_id, info) with 'door' (two mat tiles on the bottom row,
used as the warp tiles), and 'spots' (free floor tiles for residents)."""
import json
import os
import random
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
import kit  # noqa: E402

FLOOR, SHADOW, WALL_TOP, WALL_FACE, WALL_BASE, MAT_L, MAT_R, PLANT = 547, 569, 517, 525, 548, 520, 521, 554


def _blocks(lid):
    return kit._blocks(lid)


RAWB = {}
for _lid in ("LAYOUT_HOUSE1", "LAYOUT_HOUSE2"):
    _w, _h, _v = _blocks(_lid)
    for _b in _v:
        RAWB.setdefault(_b & 0x3FF, _b)


def rb(mid):
    return RAWB.get(mid, mid | (3 << 12))


def grab(lid, x, y, w, h):
    return kit.grab(lid, x, y, w, h)


WALL_FURNITURE = [grab("LAYOUT_HOUSE1", 0, 0, 2, 3), grab("LAYOUT_HOUSE1", 2, 0, 2, 3), grab("LAYOUT_HOUSE2", 7, 0, 4, 3)]
CENTER_PIECES = [grab("LAYOUT_HOUSE1", 1, 3, 7, 4), grab("LAYOUT_HOUSE2", 4, 4, 4, 2)]


def compose_house(name, seed):
    """Osterra house interior on the original interior tileset (interiors.py)."""
    import interiors
    return interiors.compose_house(name, seed)


def compose_house_vanilla(name, seed):
    rng = random.Random(seed)
    w, h = rng.randrange(10, 15), rng.randrange(8, 11)
    b = [[rb(FLOOR)] * w for _ in range(h)]
    used = set()
    for x in range(w):
        b[0][x], b[1][x], b[2][x] = rb(WALL_TOP), rb(WALL_FACE), rb(WALL_BASE)
        used |= {(x, 0), (x, 1)}
    for y in range(3, h):
        b[y][0] = rb(SHADOW)
    # wall furniture along the back wall
    x = rng.randrange(0, 2)
    pieces = WALL_FURNITURE[:]
    rng.shuffle(pieces)
    for p in pieces:
        pw = len(p[0])
        if x + pw > w:
            break
        for j, row in enumerate(p):
            for i, v in enumerate(row):
                b[j][x + i] = v
                used.add((x + i, j))
        x += pw + rng.randrange(1, 3)
    # a center set (rug+table or table+chairs)
    c = rng.choice(CENTER_PIECES)
    cw, ch = len(c[0]), len(c)
    if cw + 2 <= w and ch + 6 <= h:
        cx, cy = rng.randrange(1, w - cw), rng.randrange(3, h - ch - 2)
        for j, row in enumerate(c):
            for i, v in enumerate(row):
                b[cy + j][cx + i] = v
                if (v >> 10) & 3:
                    used.add((cx + i, cy + j))
    # plants in the bottom corners, door mat bottom middle
    b[h - 1][w - 1] = rb(PLANT)
    used.add((w - 1, h - 1))
    dx = w // 2 - 1
    b[h - 1][dx], b[h - 1][dx + 1] = rb(MAT_L), rb(MAT_R)
    spots = [(x, y) for y in range(3, h - 2) for x in range(1, w - 1)
             if (x, y) not in used and not ((b[y][x] >> 10) & 3)]
    rng.shuffle(spots)
    d = os.path.join(kit.ROOT, "data", "layouts", name)
    os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, "map.bin"), "wb") as f:
        for row in b:
            f.write(struct.pack("<%dH" % w, *row))
    with open(os.path.join(d, "border.bin"), "wb") as f:
        f.write(struct.pack("<4H", *(rb(WALL_TOP),) * 4))
    lid = "LAYOUT_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).upper()
    j = json.load(open(kit.LAYOUTS_JSON))
    entry = {"id": lid, "name": f"{name}_Layout", "width": w, "height": h, "primary_tileset": "gTileset_Building",
             "secondary_tileset": "gTileset_GenericBuilding", "border_filepath": f"data/layouts/{name}/border.bin",
             "blockdata_filepath": f"data/layouts/{name}/map.bin", "layout_version": "emerald"}
    j["layouts"] = [l for l in j["layouts"] if l["id"] != lid] + [entry]
    json.dump(j, open(kit.LAYOUTS_JSON, "w"), indent=2)
    kit._LAY[lid] = entry
    return lid, dict(door=[(dx, h - 1), (dx + 1, h - 1)], spots=spots[:6])


def apply(MAPS):
    """Give every house-template map its own generated interior."""
    for k, m in enumerate(MAPS):
        if m.get("template") not in ("OldaleTown_House1", "OldaleTown_House2"):
            continue
        lid, I = compose_house(m["name"], 5000 + k)
        dest, did = m["warps"][0][1], m["warps"][0][2]
        m["layout"] = lid
        m["warps"] = []
        m["warps_xy"] = [(*I["door"][0], dest, did), (*I["door"][1], dest, did)]
        spots = list(I["spots"])
        for o in m.get("objects", []):
            if spots:
                o["x"], o["y"] = spots.pop(0)
