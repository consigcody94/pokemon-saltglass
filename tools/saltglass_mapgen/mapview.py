#!/usr/bin/env python3
"""ASCII view of a map's collision layer with its events overlaid.

  python3 tools/saltglass_mapgen/mapview.py SiltbarrowTown
  python3 tools/saltglass_mapgen/mapview.py Route101 --template   # vanilla map

'#' blocked tile, '.' walkable, 'W' warp, 'N' object, 'T' trainer, 'S' sign, 'C' coord trigger.
Collision bits are bits 10-11 of each 16-bit map block (0 = passable).
"""
import json
import os
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
LAYOUTS = json.load(open(os.path.join(ROOT, "data", "layouts", "layouts.json")))["layouts"]


def load_grid(layout_id):
    lay = next(l for l in LAYOUTS if l["id"] == layout_id)
    w, h = lay["width"], lay["height"]
    raw = open(os.path.join(ROOT, lay["blockdata_filepath"]), "rb").read()
    vals = struct.unpack("<%dH" % (len(raw) // 2), raw)
    grid = [[(vals[y * w + x] >> 10) & 3 for x in range(w)] for y in range(h)]
    return grid, w, h


def main():
    name = sys.argv[1]
    m = json.load(open(os.path.join(ROOT, "data", "maps", name, "map.json")))
    grid, w, h = load_grid(m["layout"])
    ch = [["#" if grid[y][x] else "." for x in range(w)] for y in range(h)]
    for k, sym in (("warp_events", "W"), ("coord_events", "C")):
        for e in m.get(k, []):
            if 0 <= e["y"] < h and 0 <= e["x"] < w:
                ch[e["y"]][e["x"]] = sym
    for e in m.get("bg_events", []):
        if 0 <= e["y"] < h and 0 <= e["x"] < w:
            ch[e["y"]][e["x"]] = "S"
    for e in m.get("object_events", []):
        if 0 <= e["y"] < h and 0 <= e["x"] < w:
            ch[e["y"]][e["x"]] = "T" if e["trainer_type"] != "TRAINER_TYPE_NONE" else "N"
    print(f"{name}  {m['layout']}  {w}x{h}")
    print("    " + "".join(str(x % 10) for x in range(w)))
    for y in range(h):
        print(f"{y:3d} " + "".join(ch[y]))


if __name__ == "__main__":
    main()
