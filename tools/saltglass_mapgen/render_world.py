#!/usr/bin/env python3
"""Stitch Osterra's connected outdoor maps into one world image using the real tiles.

  python3 tools/saltglass_mapgen/render_world.py   -> qa/renders/world_osterra.png
"""
import json
import os
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(__file__))
import render_tiles as RT  # noqa: E402

ROOT = RT.ROOT


def info(name):
    m = json.load(open(os.path.join(ROOT, "data", "maps", name, "map.json")))
    l = RT.LAYOUTS[m["layout"]]
    return m, l["width"], l["height"]


def main(start="SiltbarrowTown"):
    pos = {start: (0, 0)}
    ids = {}
    for g, lst in json.load(open(os.path.join(ROOT, "data", "maps", "map_groups.json"))).items():
        if g == "group_order":
            continue
        for n in lst:
            ids[json.load(open(os.path.join(ROOT, "data", "maps", n, "map.json")))["id"]] = n
    def visit(queue):
        while queue:
            a = queue.pop(0)
            ma, wa, ha = info(a)
            ax, ay = pos[a]
            for c in ma["connections"] or []:
                b = ids.get(c["map"])
                if not b or b in pos or b not in os.listdir(os.path.join(ROOT, "data", "maps")):
                    continue
                _, wb, hb = info(b)
                o, d = c["offset"], c["direction"]
                if d == "up":
                    pos[b] = (ax + o, ay - hb)
                elif d == "down":
                    pos[b] = (ax + o, ay + ha)
                elif d == "left":
                    pos[b] = (ax - wb, ay + o)
                else:
                    pos[b] = (ax + wa, ay + o)
                queue.append(b)
    visit([start])
    # the seas are reached by ferry, not connections: lay them off the coasts
    xs = [x for x, _ in pos.values()]; ys = [y for _, y in pos.values()]
    if "OsterraSeaWest" not in pos:
        pos["OsterraSeaWest"] = (min(xs) - 70, -170)
        pos["OsterraSeaSouth"] = (-40, 32)
        pos["OsterraSeaEast"] = (max(x + info(n)[1] for n, (x, _) in pos.items() if not n.startswith("OsterraSea")) + 6, -170)
        visit(["OsterraSeaWest", "OsterraSeaEast", "OsterraSeaSouth"])
    sizes = {n: info(n)[1:] for n in pos}
    minx = min(x for x, _ in pos.values()); miny = min(y for _, y in pos.values())
    maxx = max(pos[n][0] + sizes[n][0] for n in pos); maxy = max(pos[n][1] + sizes[n][1] for n in pos)
    W, H = (maxx - minx) * 16, (maxy - miny) * 16
    # open ocean everywhere between the maps, using the sea map's own water tile
    RT.render("OsterraSeaWest", scale=1)
    sea = Image.open(os.path.join(RT.OUT, "tiles_OsterraSeaWest.png")).convert("RGB")
    tile = sea.crop((16, 16, 48, 48))
    pad = 24 * 16
    W, H = W + 2 * pad, H + 2 * pad
    world = Image.new("RGB", (W, H))
    for yy in range(0, H, 32):
        for xx in range(0, W, 32):
            world.paste(tile, (xx, yy))
    minx -= 24; miny -= 24
    for n, (x, y) in pos.items():
        RT.render(n, scale=1)
        world.paste(Image.open(os.path.join(RT.OUT, f"tiles_{n}.png")), ((x - minx) * 16, (y - miny) * 16))
    path = os.path.join(RT.OUT, "world_osterra.png")
    world.save(path)
    print(path, world.size, {n: pos[n] for n in pos})


if __name__ == "__main__":
    main()
