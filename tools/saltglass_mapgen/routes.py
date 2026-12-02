"""Composed routes and the remaining Act 1 towns (no vanilla layouts).

compose_route builds a winding 2-wide road between its exits, then grows forests, tall-grass
meadows and ponds around it. Every compose_* returns (layout_id, info) with gap positions,
doors and walkable 'spots' (for trainers/NPCs) so specs can place events on real ground.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import kit  # noqa: E402


def _ts(theme):
    return f"gTileset_Osterra{theme}General", f"gTileset_Osterra{theme}Petalburg"


def _spots(c, n, near_path=True, avoid=()):
    """Walkable grass tiles next to the road, spread out."""
    cand = []
    for (x, y) in sorted(c.path):
        for dx, dy in ((2, 0), (-1, 0), (0, 2), (0, -1)):
            p = (x + dx, y + dy)
            if p in c.path or p in c.blocked or p in avoid:
                continue
            if 2 < p[0] < c.w - 3 and 2 < p[1] < c.h - 3:
                cand.append(p)
    c.rng.shuffle(cand)
    out = []
    for p in cand:
        if all(abs(p[0] - q[0]) + abs(p[1] - q[1]) >= 6 for q in out):
            out.append(p)
        if len(out) >= n:
            break
    return out


def compose_route(name, w, h, exits, theme, seed, meadows=4, forest=0.55, ponds=1):
    """exits: dict side -> start (gap of 2 tiles). Road joins every exit through a mid hub."""
    c = kit.Canvas(w, h, seed=seed)
    c.border(gaps=[(s, p, 2) for s, p in exits.items()])
    hub = (w // 2 - 1 + c.rng.randrange(-3, 4), h // 2 - 1 + c.rng.randrange(-3, 4))

    def edge_point(side, p):
        return {"N": (p, 0), "S": (p, h - 1), "W": (0, p), "E": (w - 1, p)}[side]

    for side, p in exits.items():
        x, y = edge_point(side, p)
        pts = [(x, y)]
        # wander toward the hub in 2-4 legs
        cx, cy = x, y
        legs = c.rng.randrange(2, 5)
        for k in range(legs):
            tx = cx + (hub[0] - cx) * (k + 1) // legs + (c.rng.randrange(-4, 5) if k < legs - 1 else 0)
            ty = cy + (hub[1] - cy) * (k + 1) // legs + (c.rng.randrange(-4, 5) if k < legs - 1 else 0)
            tx = max(3, min(w - 5, tx)) if k < legs - 1 else hub[0]
            ty = max(3, min(h - 5, ty)) if k < legs - 1 else hub[1]
            if side in ("N", "S"):
                pts += [(pts[-1][0], ty), (tx, ty)]
            else:
                pts += [(tx, pts[-1][1]), (tx, ty)]
        c.road([p for i, p in enumerate(pts) if i == 0 or p != pts[i - 1]])
    c.path_rect(hub[0] - 1, hub[1] - 1, hub[0] + 2, hub[1] + 2)
    # ponds
    for _ in range(ponds):
        for _try in range(40):
            pw, ph = c.rng.randrange(3, 7), c.rng.randrange(2, 4)
            px, py = c.rng.randrange(3, w - pw - 3), c.rng.randrange(3, h - ph - 4)
            cells = [(px + i, py + j) for i in range(-1, pw + 1) for j in range(-1, ph + 2)]
            if not any(q in c.path or q in c.blocked for q in cells):
                c.pond(px, py, pw, ph)
                break
    # tall-grass meadows hugging the road
    for _ in range(meadows):
        x, y = c.rng.choice(sorted(c.path))
        mw, mh = c.rng.randrange(4, 9), c.rng.randrange(3, 7)
        c.tall_grass(max(2, x - mw // 2), max(2, y - mh // 2), min(w - 2, x + mw // 2), min(h - 2, y + mh // 2))
    # woods: solid walls beyond a corridor along the path, plus a few open clearings
    clearings = []
    for _ in range(max(2, (w * h) // 500)):
        x, y = c.rng.choice(sorted(c.path))
        clearings.append((x + c.rng.randrange(-5, 6), y + c.rng.randrange(-5, 6), c.rng.randrange(3, 6)))
    c.forest_walls(corridor=3 + int((1 - forest) * 4), clearings=clearings)
    for cx_, cy_, r_ in clearings[:2]:
        c.tall_grass(max(2, cx_ - r_ + 1), max(2, cy_ - r_ + 1), min(w - 2, cx_ + r_ - 1), min(h - 2, cy_ + r_ - 1))
    c.flower_patches(w * h // 400)
    spots = _spots(c, 8)
    lid = c.save(name, *_ts(theme))
    return lid, dict(exits=exits, spots=spots, canvas=c)


def compose_galenabarrow():
    """Quarry town on two terraces: gym and mine office up top, market street below."""
    c = kit.Canvas(36, 30, seed=303)
    c.border(gaps=[("S", 17, 2), ("W", 20, 2)])
    c.road([(17, 29), (17, 6)])              # main street north from the trail
    c.road([(0, 20), (17, 20)])              # west road to Pumice Terrace
    c.road([(5, 12), (31, 12)])              # upper terrace street
    c.stamp("gym", 6, 3, "gym")              # door (9,7)
    c.road([(9, 7), (9, 12)])
    c.stamp("house_small", 24, 4, "mine")    # Galena Seam Works office -> cavern
    c.road([(25, 7), (25, 12)])
    c.stamp("center", 21, 15, "center")      # door (22,18)
    c.road([(22, 18), (22, 20)])
    c.stamp("mart", 27, 15, "mart")          # door (28,18)
    c.road([(19, 20), (30, 20)])
    c.road([(28, 18), (28, 20)])
    c.stamp("house_wide", 4, 22, "house")    # quarry family home, door (6,25)
    c.road([(6, 25), (6, 27)])
    c.road([(6, 26), (17, 26)])
    c.pond(11, 15, 4, 2)                     # the dry cistern (refills after the clamp is removed)
    c.forest(2, 2, 34, 28, density=0.35)
    c.flower_patches(3)
    for x, y in ((15, 9), (19, 22)):
        c.sign(x, y)
    spots = _spots(c, 6)
    lid = c.save("GalenabarrowTown", *_ts("Gal"))
    return lid, dict(doors=c.doors, south_gap=17, west_gap=20, spots=spots, canvas=c)


def compose_cobaltreach():
    """Foundry town: a slag canal splits it; gym and Choosing Hall on the north bank."""
    c = kit.Canvas(40, 34, seed=404)
    c.border(gaps=[("E", 17, 2), ("N", 20, 2)])
    c.road([(39, 17), (4, 17)])              # main avenue from Pumice Terrace
    c.road([(20, 0), (20, 17)])              # north road (to Route 3, later)
    c.lava = True                            # slag pools: solid, never surfable or fishable
    c.pond(5, 22, 13, 3)                     # slag canal (recolored water), west reach
    c.pond(22, 22, 13, 3)                    # east reach; the causeway between them crosses it
    c.path_rect(18, 21, 21, 26)              # causeway across the canal
    c.stamp("gym", 5, 6, "gym")              # door (8,10)
    c.road([(8, 10), (8, 17)])
    c.stamp("house_tall", 27, 4, "hall")     # Choosing Hall, door (30,8)
    c.road([(30, 8), (30, 17)])
    c.stamp("center", 12, 11, "center")      # door (13,14)
    c.road([(13, 14), (13, 17)])
    c.stamp("mart", 24, 11, "mart")          # door (25,14)
    c.road([(25, 14), (25, 17)])
    c.stamp("house_small", 6, 27, "house1")  # door (7,30)
    c.stamp("house_wide", 26, 27, "house2")  # door (28,30)
    c.road([(7, 30), (7, 31)])
    c.road([(28, 30), (28, 31)])
    c.road([(7, 31), (28, 31)])
    c.road([(19, 26), (19, 31)])
    c.forest(2, 2, 38, 32, density=0.3)
    c.flower_patches(2)
    for x, y in ((17, 15), (33, 19)):
        c.sign(x, y)
    spots = _spots(c, 6)
    lid = c.save("CobaltreachTown", *_ts("Cob"))
    return lid, dict(doors=c.doors, east_gap=17, north_gap=20, spots=spots, canvas=c)


if __name__ == "__main__":
    print(compose_route("GorsefordTrail", 28, 56, {"S": 13, "N": 15}, "Gors", 11)[0])
    print(compose_route("PumiceTerrace", 64, 26, {"E": 12, "W": 13}, "Pum", 22, ponds=2)[0])
    print(compose_galenabarrow()[0])
    print(compose_cobaltreach()[0])


def compose_isle_town(name, w, h, theme, seed, buildings):
    """Town on the water: one large island (beach ring, plaza, streets) in open sea, a 2-wide ferry
    dock running south into the water, and three wooded islets. Surf in from the bordering sea map."""
    c = kit.Canvas(w, h, seed=seed)
    c.sea()
    c.island(4, 4, w - 8, h - 12, trees=False)
    land = set(c.island_cells)
    cx, cy = w // 2 - 1, (h - 8) // 2
    c.sign(cx - 3, cy - 3)
    c.path_rect(cx - 2, cy - 2, cx + 3, cy + 3)
    c.road([(7, cy), (w - 8, cy)])
    c.road([(cx, 7), (cx, h - 10)])
    c.path = {p for p in c.path if p in land}
    dock = [(x, y) for y in range(h - 12, h - 3) for x in (cx, cx + 1) if (x, y) not in land]
    for p in dock:
        c.water.discard(p)
        c.path.add(p)
    land_or_dock = land | set(dock)
    for key, st in buildings:
        blocks, dcol = kit.STAMPS[st]
        bh, bw = len(blocks), len(blocks[0])
        placed = False
        for (rx, ry) in sorted(c.path & land, key=lambda p: (abs(p[0] - cx) + abs(p[1] - cy), p)):
            for kk in range(1, 6):
                dx, dy = rx, ry - kk - 1
                x0, y0 = dx - dcol, dy - bh + 1
                area = [(x0 + i, y0 + j) for i in range(-1, bw + 1) for j in range(-1, bh + 1)]
                if any(a not in land or a in c.blocked or a in c.path for a in area):
                    continue
                c.stamp(st, x0, y0, key)
                c.road([(dx, dy + 1), (dx, ry)])
                placed = True
                break
            if placed:
                break
        if not placed:
            raise SystemExit(f"{name}: could not place {key}")
    before = set(c.island_cells)
    for ix, iy, iw, ih in ((0, h - 10, 6, 6), (w - 7, h - 10, 6, 6), (w - 10, 1, 8, 4)):
        c.island(ix, iy, iw, ih, trees=True)
    for y in range(0, h, 2):                              # groves on the main island, never on streets
        for x in range(0, w, 2):
            cells = [(x + i, y + j) for i in range(2) for j in range(2)]
            if all(q in land for q in cells) and not any(q in c.blocked or q in c.path for q in cells):
                if min(abs(x - cx), abs(y - cy)) > 5 and c.rng.random() < 0.6:
                    c.tree(x, y)
    spots = [p for p in _spots(c, 40) if p in land][:8]
    lid = c.save(name, *_ts(theme))
    return lid, dict(doors=c.doors, exits={}, spots=spots, canvas=c, sign=(cx - 3, cy - 3),
                     dock=(cx, h - 5), captain=(cx + 1, h - 4))


def compose_town(name, w, h, exits, theme, seed, style, buildings):
    """Parametric town. buildings: list of (door_key, stamp). Returns doors, spots, gaps."""
    if style == "isle":
        return compose_isle_town(name, w, h, theme, seed, buildings)
    c = kit.Canvas(w, h, seed=seed)
    c.border(gaps=[(s, p, 2) for s, p in exits.items()])
    cx, cy = w // 2 - 1, h // 2 - 1
    # style geometry first (water and plazas), then roads to every exit
    if style == "harbor":
        c.pond(3, h - 9, w // 2 - 4, 5)                  # harbor basin in the south-west
        c.path_rect(w // 2 - 2, h - 10, w // 2 - 1, h - 4)  # pier
    elif style == "bog":
        for _ in range(5):
            pw, ph = c.rng.randrange(3, 6), 2
            px, py = c.rng.randrange(3, w - 8), c.rng.randrange(3, h - 6)
            if not any((px + i, py + j) in c.blocked for i in range(-1, pw + 1) for j in range(-1, ph + 2)):
                c.pond(px, py, pw, ph)
    elif style == "league":
        c.path_rect(cx - 1, 2, cx + 2, h - 1)            # grand avenue
        c.pond(cx - 7, h // 2 + 3, 4, 2)
        c.pond(cx + 5, h // 2 + 3, 4, 2)
        c.road([(3, 8), (w - 4, 8)])
    c.path_rect(cx - 2, cy - 2, cx + 3, cy + 3)          # central plaza
    for side, p in exits.items():
        if side == "N":
            c.road([(p, 0), (p, cy)]); c.road([(min(p, cx), cy), (max(p, cx), cy)])
        elif side == "S":
            c.road([(p, h - 1), (p, cy)]); c.road([(min(p, cx), cy), (max(p, cx), cy)])
        elif side == "W":
            c.road([(0, p), (cx, p)]); c.road([(cx, min(p, cy)), (cx, max(p, cy))])
        else:
            c.road([(w - 1, p), (cx, p)]); c.road([(cx, min(p, cy)), (cx, max(p, cy))])
    if style == "grid":
        c.road([(3, cy - 8), (w - 4, cy - 8)])
        c.road([(3, cy + 8), (w - 4, cy + 8)])
        c.road([(cx - 12, 3), (cx - 12, h - 4)])
        c.road([(cx + 12, 3), (cx + 12, h - 4)])
    # buildings: door spur of 1-6 tiles down to an existing road cell
    ring_added = False
    for key, st in buildings:
        blocks, dcol = kit.STAMPS[st]
        bh, bw = len(blocks), len(blocks[0])
        roads = sorted(c.path)
        c.rng.shuffle(roads)
        done = False
        for (rx, ry) in roads:
            for k in range(1, 7):
                dx, dy = rx, ry - k - 1
                x0, y0 = dx - dcol, dy - bh + 1
                if x0 < 3 or y0 < 3 or x0 + bw > w - 3 or dy + 1 >= h - 2:
                    continue
                area = [(x0 + i, y0 + j) for i in range(-1, bw + 1) for j in range(-1, bh)]
                spur = [(dx, dy + t) for t in range(1, k + 1)] + [(dx + 1, dy + t) for t in range(1, k + 1)]
                if any(a in c.blocked or a in c.path for a in area) or any(s in c.blocked for s in spur):
                    continue
                c.stamp(st, x0, y0, key)
                c.road([(dx, dy + 1), (dx, ry)])
                done = True
                break
            if done:
                break
        if not done and not ring_added:
            # make room: an inner ring road gives every side new frontage, then retry this building
            c.road([(5, h - 7), (w - 7, h - 7)]); c.road([(5, 9), (5, h - 7)]); c.road([(w - 7, 9), (w - 7, h - 7)])
            ring_added = True
            roads = sorted(c.path)
            c.rng.shuffle(roads)
            for (rx, ry) in roads:
                for k in range(1, 7):
                    dx, dy = rx, ry - k - 1
                    x0, y0 = dx - dcol, dy - bh + 1
                    if x0 < 3 or y0 < 3 or x0 + bw > w - 3 or dy + 1 >= h - 2:
                        continue
                    area = [(x0 + i, y0 + j) for i in range(-1, bw + 1) for j in range(-1, bh)]
                    spur = [(dx, dy + t) for t in range(1, k + 1)] + [(dx + 1, dy + t) for t in range(1, k + 1)]
                    if any(a in c.blocked or a in c.path for a in area) or any(q in c.blocked for q in spur):
                        continue
                    c.stamp(st, x0, y0, key)
                    c.road([(dx, dy + 1), (dx, ry)])
                    done = True
                    break
                if done:
                    break
        if not done:
            raise SystemExit(f"{name}: could not place {key}")
    # trees: a thick ring inside the border, plus a few deliberate groves (no random singles)
    ring = {"snow": 5, "bog": 5, "league": 3}.get(style, 4)
    c.forest(2, 2, w - 2, 2 + ring, density=0.9)
    c.forest(2, h - 2 - ring, w - 2, h - 2, density=0.9)
    c.forest(2, 2, 2 + ring, h - 2, density=0.9)
    c.forest(w - 2 - ring, 2, w - 2, h - 2, density=0.9)
    for _ in range({"snow": 8, "bog": 9, "league": 3}.get(style, 7)):
        gx, gy = c.rng.randrange(6, max(7, w - 8)), c.rng.randrange(6, max(7, h - 8))
        c.forest(gx, gy, gx + 4, gy + 4, density=0.8)
    c.flower_patches(w * h // 260)
    c.sign(cx - 3, cy - 3)
    spots = _spots(c, 8)
    lid = c.save(name, *_ts(theme))
    return lid, dict(doors=c.doors, exits=exits, spots=spots, canvas=c, sign=(cx - 3, cy - 3))


def compose_sea(name, w, h, islands, seed):
    """Open sea with named islands. islands: list of (key, x, y, w, h). Returns docks (beach tile per island)."""
    c = kit.Canvas(w, h, seed=seed)
    c.sea()
    docks = {}
    for key, x, y, iw, ih in islands:
        before = set(getattr(c, "island_cells", set()))
        c.island(x, y, iw, ih)
        land = c.island_cells - before
        # dock: the southernmost beach tile nearest the island's middle column
        mid = x + iw // 2
        docks[key] = max(land, key=lambda p: (p[1], -abs(p[0] - mid)))
        c.blocked.discard(docks[key])
    lid = c.save(name, *_ts("Sea"))
    return lid, dict(docks=docks, canvas=c)
