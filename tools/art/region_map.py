#!/usr/bin/env python3
"""Osterra Town Map (replaces Hoenn's region map art) + MAPSEC positions.

Lays every connected outdoor map onto the 28x15 region-map grid from the real world layout,
draws one landmass in biome colours (salt flats, bog, snow, ash, quarry), roads that follow the
map connections, town markers, and the three seas with their islands. Writes:
  graphics/pokenav/region_map/map.png (8bpp tiles, existing palette), map.bin (64x64 affine map)
  src/data/region_map/region_map_sections.json (Osterra MAPSEC x/y/w/h)
  and patches -num_tiles in src/region_map.c.
Run: python3 tools/art/region_map.py [preview.png]"""
import json
import os
import re
import sys

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools", "saltglass_mapgen"))
import render_tiles as RT  # noqa: E402

RM = os.path.join(ROOT, "graphics", "pokenav", "region_map")
GW, GH = 28, 15            # region map grid (cells of 8 px), drawn at tile (x+1, y+2)
P = 112                    # the map's 32 colours sit at palette index 112+

# palette slots (index into map.pal)
SEA_L, SEA, SEA_D, COAST, GRASS_L, GRASS, GRASS_D, FOREST = 1, 4, 6, 14, 10, 11, 12, 13
WHITE, CREAM, SAND, ROAD, ROAD_L, ROAD_D, RED, RED_L, RED_D, GREY_L, GREY = 17, 18, 19, 20, 21, 22, 24, 23, 26, 27, 28
BIOME = {  # mapsec -> (fill, accent)
    "MAPSEC_SILTBARROW": (CREAM, WHITE), "MAPSEC_GORSEFORD_TRAIL": (CREAM, SAND),
    "MAPSEC_GALENABARROW": (GREY_L, CREAM), "MAPSEC_PUMICE_TERRACE": (GREY_L, GREY),
    "MAPSEC_COBALTREACH": (GREY_L, GREY), "MAPSEC_OSTERRA_ROUTE3": (GRASS, GRASS_L),
    "MAPSEC_TALCLOCK": (GRASS, GRASS_L), "MAPSEC_OSTERRA_ROUTE4": (GRASS_D, FOREST),
    "MAPSEC_SEDGELANDING": (GRASS_D, FOREST), "MAPSEC_OSTERRA_ROUTE5": (GRASS, GRASS_L),
    "MAPSEC_MARLMILLS": (GRASS_L, GRASS), "MAPSEC_OSTERRA_ROUTE8": (SAND, CREAM),
    "MAPSEC_LOAMCUT": (SAND, ROAD_L), "MAPSEC_OSTERRA_ROUTE9": (WHITE, GREY_L),
    "MAPSEC_SEDGEFELL": (WHITE, GREY_L), "MAPSEC_SLAG_ROAD": (GREY, GREY_L),
    "MAPSEC_DROSSMOUTH": (GREY, GREY_L), "MAPSEC_OSTERRA_ROUTE6": (GREY_L, GREY),
    "MAPSEC_PYRITEHOLLOW": (GREY_L, CREAM), "MAPSEC_VICTORY_ROAD": (GRASS, GRASS_D),
    "MAPSEC_PELLUCID_HALL": (GRASS_L, CREAM),
}
ISLE_TOWNS = {"MAPSEC_BASALTHOLM": (1, 12), "MAPSEC_GYPSUMWICK": (GW - 2, 12)}   # towns on the water (ferry/Surf)
TOWN_WORDS = ("SILTBARROW", "GALENABARROW", "COBALTREACH", "TALCLOCK", "SEDGELANDING", "MARLMILLS",
              "LOAMCUT", "SEDGEFELL", "PYRITEHOLLOW", "PELLUCID_HALL", "DROSSMOUTH", "BASALTHOLM", "GYPSUMWICK")


def map_json(n):
    return json.load(open(os.path.join(ROOT, "data", "maps", n, "map.json")))


def world():
    ids = {}
    for g, lst in json.load(open(os.path.join(ROOT, "data", "maps", "map_groups.json"))).items():
        if g != "group_order":
            for n in lst:
                ids[map_json(n)["id"]] = n
    size = lambda n: (RT.LAYOUTS[map_json(n)["layout"]]["width"], RT.LAYOUTS[map_json(n)["layout"]]["height"])
    pos, q, edges = {"SiltbarrowTown": (0, 0)}, ["SiltbarrowTown"], set()
    while q:
        a = q.pop(0)
        wa, ha = size(a)
        ax, ay = pos[a]
        for c in map_json(a)["connections"] or []:
            b = ids.get(c["map"])
            if not b:
                continue
            edges.add(tuple(sorted((a, b))))
            if b in pos:
                continue
            wb, hb = size(b)
            o = c["offset"]
            pos[b] = {"up": (ax + o, ay - hb), "down": (ax + o, ay + ha), "left": (ax - wb, ay + o), "right": (ax + wa, ay + o)}[c["direction"]]
            q.append(b)
    return pos, {n: size(n) for n in pos}, edges


def layout_cells():
    pos, sz, edges = world()
    pos = {n: p for n, p in pos.items() if n != "SiltbarrowConservatory"}
    minx = min(x for x, _ in pos.values()); maxx = max(x + sz[n][0] for n, (x, _) in pos.items())
    miny = min(y for _, y in pos.values()); maxy = max(y + sz[n][1] for n, (_, y) in pos.items())
    X0, X1, Y0, Y1 = 4, GW - 5, 1, GH - 3          # leave room for seas west/east/south
    cx = lambda x: X0 + (x - minx) * (X1 - X0) / (maxx - minx)
    cy = lambda y: Y0 + (y - miny) * (Y1 - Y0) / (maxy - miny)
    cells, centre, sec = {}, {}, {}
    for n, (x, y) in pos.items():
        w, h = sz[n]
        ms = map_json(n)["region_map_section"]
        a0, a1 = int(cx(x)), max(int(cx(x)), int(cx(x + w) - 0.01))
        b0, b1 = int(cy(y)), max(int(cy(y)), int(cy(y + h) - 0.01))
        town = any(t in ms for t in TOWN_WORDS)
        mx, my = int(round(cx(x + w / 2) - 0.5)), int(round(cy(y + h / 2) - 0.5))
        centre[n] = (mx, my)
        if town:
            a0 = a1 = mx; b0 = b1 = my
        sec[ms] = (a0, b0, a1 - a0 + 1, b1 - b0 + 1)
        for gx in range(a0, a1 + 1):
            for gy in range(b0, b1 + 1):
                if not (town is False and (gx, gy) in cells and cells[(gx, gy)][1]):
                    cells[(gx, gy)] = (ms, town)
    return cells, centre, sec, edges


def build(preview=None):
    cells, centre, sec, edges = layout_cells()
    land = {c for c in cells}
    for (gx, gy) in list(land):                       # one landmass: thicken around the roads
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                if 0 <= gx + dx < GW and 0 <= gy + dy < GH - 2:
                    land.add((gx + dx, gy + dy))
    biome = {}
    for c in land:
        near = min(cells, key=lambda k: abs(k[0] - c[0]) + abs(k[1] - c[1]))
        biome[c] = BIOME.get(cells[near][0], (GRASS, GRASS_L))
    roads = {}
    def link(a, b):
        (x0, y0), (x1, y1) = a, b
        path = [(x, y0) for x in range(min(x0, x1), max(x0, x1) + 1)] + [(x1, y) for y in range(min(y0, y1), max(y0, y1) + 1)]
        for (p, q) in zip(path, path[1:]):
            d = (q[0] - p[0], q[1] - p[1])
            roads.setdefault(p, set()).add(d); roads.setdefault(q, set()).add((-d[0], -d[1]))
    for a, b in edges:
        if a in centre and b in centre:
            link(centre[a], centre[b])
    towns = {centre[n] for n in centre if any(t in map_json(n)["region_map_section"] for t in TOWN_WORDS)}
    towns |= set(ISLE_TOWNS.values())
    # seas and islands
    seas = {"MAPSEC_OSTERRA_SEA_WEST": (0, 4, 3, 7), "MAPSEC_OSTERRA_SEA_SOUTH": (6, 13, 14, 2),
            "MAPSEC_OSTERRA_SEA_EAST": (GW - 3, 4, 3, 7)}
    islands = [(1, 5), (1, 9), (2, 7), (8, 14), (12, 14), (17, 14), (GW - 2, 5), (GW - 2, 9)]
    # ---- draw 256x160 at 1 px per pixel, palette indices
    W, H = 256, 160
    px = [[P + SEA] * W for _ in range(H)]
    for y in range(H):                                 # sea with soft horizontal swell lines
        for x in range(W):
            if y % 4 == 0 and (x // 4 + y // 4) % 3 != 0:
                px[y][x] = P + SEA_L
    def cell_rect(gx, gy):
        return (gx + 1) * 8, (gy + 2) * 8
    is_land = lambda gx, gy: (gx, gy) in land
    for (gx, gy) in land:
        ox, oy = cell_rect(gx, gy)
        fill, acc = biome[(gx, gy)]
        for j in range(8):
            for i in range(8):
                c = fill if (i * 3 + j * 5 + gx + gy) % 11 else acc
                # coast: 1 px dark edge where the neighbour is sea, rounded outer corners
                n_, s_, w_, e_ = is_land(gx, gy - 1), is_land(gx, gy + 1), is_land(gx - 1, gy), is_land(gx + 1, gy)
                if (j == 0 and not n_) or (j == 7 and not s_) or (i == 0 and not w_) or (i == 7 and not e_):
                    c = COAST
                if ((not n_ and not w_ and i + j < 2) or (not n_ and not e_ and (7 - i) + j < 2) or
                        (not s_ and not w_ and i + (7 - j) < 2) or (not s_ and not e_ and (7 - i) + (7 - j) < 2)):
                    c = SEA
                px[oy + j][ox + i] = P + c
    for (gx, gy) in ISLE_TOWNS.values():              # a bigger island under each water town
        ox, oy = cell_rect(gx, gy)
        for j in range(-3, 11):
            for i in range(-3, 11):
                d = (i - 3.5) ** 2 / 42 + (j - 3.5) ** 2 / 36
                if d < 1 and 0 <= ox + i < W and 0 <= oy + j < H:
                    px[oy + j][ox + i] = P + (COAST if d > 0.75 else SAND if d > 0.55 else GRASS)
    for (gx, gy) in islands:
        ox, oy = cell_rect(gx, gy)
        for j in range(2, 7):
            for i in range(1, 7):
                d = (i - 3.5) ** 2 / 9 + (j - 4.2) ** 2 / 5
                if d < 1:
                    px[oy + j][ox + i] = P + (COAST if d > 0.6 else GRASS)
    for (gx, gy), dirs in roads.items():               # roads: 2 px orange with dark rims
        ox, oy = cell_rect(gx, gy)
        for (dx, dy) in dirs:
            for t in range(0, 5):
                for w_ in (-1, 0, 1, 2):
                    if dx:
                        x, y = ox + 3 + dx * t + (1 if dx > 0 else 0), oy + 3 + w_
                    else:
                        x, y = ox + 3 + w_, oy + 3 + dy * t + (1 if dy > 0 else 0)
                    if 0 <= x < W and 0 <= y < H:
                        px[y][x] = P + (ROAD_D if w_ in (-1, 2) else ROAD)
        for j in range(3, 5):
            for i in range(3, 5):
                px[oy + j][ox + i] = P + ROAD
    for (gx, gy) in towns:                             # town markers
        ox, oy = cell_rect(gx, gy)
        for j in range(1, 7):
            for i in range(1, 7):
                edge = i in (1, 6) or j in (1, 6)
                px[oy + j][ox + i] = P + (RED_D if edge else RED)
        px[oy + 2][ox + 2] = P + WHITE; px[oy + 2][ox + 3] = P + RED_L
    # ---- tiles + affine map
    tiles, ids, tmap = [], {}, bytearray(64 * 64)
    sea_key = None
    for ty in range(20):
        for tx in range(32):
            key = bytes(px[ty * 8 + j][tx * 8 + i] for j in range(8) for i in range(8))
            if key not in ids:
                ids[key] = len(tiles); tiles.append(key)
            if ty == 0 and tx == 0:
                sea_key = key
            tmap[ty * 64 + tx] = ids[key]
    for ty in range(64):
        for tx in range(64):
            if ty >= 20 or tx >= 32:
                tmap[ty * 64 + tx] = ids[sea_key]
    assert len(tiles) <= 256, len(tiles)
    src = Image.open(os.path.join(RM, "map.png"))
    pal = src.getpalette()
    rows = (len(tiles) + 15) // 16
    sheet = Image.new("P", (128, rows * 8), 0)
    sheet.putpalette(pal)
    p = sheet.load()
    for k, key in enumerate(tiles):
        ox, oy = (k % 16) * 8, (k // 16) * 8
        for i, v in enumerate(key):
            p[ox + i % 8, oy + i // 8] = v
    sheet.save(os.path.join(RM, "map.png"))
    open(os.path.join(RM, "map.bin"), "wb").write(bytes(tmap))
    rc = os.path.join(ROOT, "src", "region_map.c")
    s = open(rc).read()
    s = re.sub(r'(map\.png", "\.8bpp\.smol", "-num_tiles )\d+', lambda m: m.group(1) + str(len(tiles)), s)
    open(rc, "w").write(s)
    # ---- MAPSEC positions
    sp = os.path.join(ROOT, "src", "data", "region_map", "region_map_sections.json")
    J = json.load(open(sp))
    sec.update(seas)
    sec.update({ms: (x, y, 1, 1) for ms, (x, y) in ISLE_TOWNS.items()})
    town_cell = {ms: (x, y) for ms, (x, y, w, h) in sec.items()}
    sec.setdefault("MAPSEC_GALENA_SEAM_CAVERN", (*town_cell.get("MAPSEC_GALENABARROW", (0, 0)), 1, 1))
    sec.setdefault("MAPSEC_CHOOSING_HALL", (*town_cell.get("MAPSEC_COBALTREACH", (0, 0)), 1, 1))
    for e in J["map_sections"]:
        if e["id"] in sec:
            x, y, w, h = sec[e["id"]]
            e.update(x=int(x), y=int(y), width=int(w), height=int(h))
        else:                                   # Hoenn sections: no place on the Osterra map
            for k in ("x", "y", "width", "height"):
                e.pop(k, None)
    json.dump(J, open(sp, "w"), indent=2)
    # cursor grid (what the Town Map / Fly screen names under the cursor): Osterra only.
    # Seas first, then routes, then towns on top so a town cell always reads as the town.
    grid = [["MAPSEC_NONE"] * GW for _ in range(GH)]
    def area(item):
        k, (x, y, w, h) = item
        return (0 if "SEA" in k else 2 if any(t in k for t in TOWN_WORDS) else 1, -(w * h))
    for ms, (x, y, w, h) in sorted(sec.items(), key=area):
        if ms in ("MAPSEC_GALENA_SEAM_CAVERN", "MAPSEC_CHOOSING_HALL"):
            continue
        for gy in range(int(y), int(y + h)):
            for gx in range(int(x), int(x + w)):
                if 0 <= gx < GW and 0 <= gy < GH:
                    grid[gy][gx] = ms
    lay = os.path.join(ROOT, "src", "data", "region_map", "region_map_layout.h")
    with open(lay, "w") as f:
        f.write("// Auto-generated by tools/art/region_map.py: the Osterra Town Map cursor grid.\n")
        f.write("static const mapsec_u8_t sRegionMap_MapSectionLayout[MAP_HEIGHT][MAP_WIDTH] = {\n")
        for row in grid:
            f.write("    {" + ", ".join(row) + "},\n")
        f.write("};\n")
    open(sp, "a").write("\n")
    print("tiles", len(tiles), "sections", len(sec))
    if preview:
        im = Image.new("P", (W, H)); im.putpalette(pal)
        im.putdata([v for row in px for v in row])
        im.convert("RGB").resize((W * 3, H * 3), Image.NEAREST).save(preview)


if __name__ == "__main__":
    build(sys.argv[1] if len(sys.argv) > 1 else None)
