"""Build a town's secondary tileset from the Porytiles-compiled Osterra buildings
(data/tilesets/secondary/osterra_buildings, made by porytiles_build.py).

No Emerald (Petalburg) content is kept: every Osterra building comes from here, and Siltbarrow's
rails and station are appended after it.
  tiles      buildings 0..NUM_TILES-1 (secondary tile ids 512+)
  metatiles  buildings FIRST..FIRST+COUNT-1 (same ids in every town)
  palettes   compiled slots 6-10, recoloured with the town's theme except PROTECTED colours (the Center)

kit.STAMPS reads CELLS + metatile_id() to place the buildings."""
import json
import os
import struct

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SRC = os.path.join(ROOT, "data", "tilesets", "secondary", "osterra_buildings")
PALS = range(6, 11)
FIRST = 512

_m = open(os.path.join(SRC, "metatiles.bin"), "rb").read()
_entries = list(struct.unpack("<%dH" % (len(_m) // 2), _m))
COUNT = len(_entries) // 8
NUM_TILES = 1 + max((v & 0x3FF) - 512 for v in _entries)
END_TILES = NUM_TILES                                            # first free secondary tile after the buildings
_meta = json.load(open(os.path.join(SRC, "cells.json")))
CELLS = _meta["cells"]
PROTECTED = {tuple(c) for c in _meta["protected"]}


def metatile_id(name, i, j):
    ox, oy = CELLS[name]["origin"]
    return FIRST + (oy + j) * 8 + ox + i


def _recolor(src, dst, shift, rules):
    lines = open(src).read().split("\n")
    n = int(lines[2])
    out = lines[:3]
    for k in range(n):
        rgb = tuple(int(x) for x in lines[3 + k].split())
        out.append("%d %d %d" % (rgb if (rgb in PROTECTED or shift is None) else shift(rgb, rules)))
    open(dst, "w").write("\n".join(out) + "\n")


def add(folder, shift=None, rules=None):
    """folder: the town's secondary folder (palettes/ already present). Writes tiles, metatiles,
    attributes and palettes 6-10; returns the number of tiles used."""
    open(os.path.join(folder, "metatiles.bin"), "wb").write(_m)
    open(os.path.join(folder, "metatile_attributes.bin"), "wb").write(
        open(os.path.join(SRC, "metatile_attributes.bin"), "rb").read())
    src = Image.open(os.path.join(SRC, "tiles.png"))
    rows = (END_TILES + 15) // 16
    dst = Image.new("P", (128, max(rows, 1) * 8), 0)
    dst.putpalette(src.getpalette())
    sp, dp = src.load(), dst.load()
    for k in range(NUM_TILES):
        x, y = (k % 16) * 8, (k // 16) * 8
        for j in range(8):
            for i in range(8):
                dp[x + i, y + j] = sp[x + i, y + j] & 0xF
    dst.save(os.path.join(folder, "tiles.png"))
    for k in PALS:
        _recolor(os.path.join(SRC, "palettes", "%02d.pal" % k), os.path.join(folder, "palettes", "%02d.pal" % k), shift, rules)
    return END_TILES
