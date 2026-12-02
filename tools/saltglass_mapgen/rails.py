"""Rail-track metatile for the Siltbarrow tileset copy (called by retheme.py after the Silt copy).

Appends 4 tiles to the secondary tile sheet, writes palette slot 11, and appends one metatile
(id RAIL) with gravel path underneath and rails + sleepers on the covered layer (below objects,
so the train sprite sits on the rails)."""
import os
import struct

from PIL import Image

import buildings_merge as _bm

BASE_TILES = _bm.END_TILES                 # the Osterra buildings (buildings_merge.py)
NUM_TILES = BASE_TILES + 4
RAIL = _bm.FIRST + _bm.COUNT               # right after the building metatiles
PAL_SLOT = 11
PAL = [(0, 0, 0), (36, 34, 42), (112, 118, 130), (196, 202, 212), (70, 50, 36), (122, 90, 62)]
PATH_C = (264, 280, 280, 264)   # primary path tiles, palette 5 (from metatile 289)


def _rail_pixels():
    """16x16 indices: sleepers every 4px, rails on rows 4-5 and 10-11."""
    px = [[0] * 16 for _ in range(16)]
    for x in range(16):
        if x % 4 in (1, 2):
            for y in range(2, 14):
                px[y][x] = 5 if x % 4 == 1 else 4
    for ry in (4, 10):
        for x in range(16):
            px[ry][x] = 3
            px[ry + 1][x] = 2
            px[ry + 2][x] = 1
    return px


def add(folder):
    tiles = os.path.join(folder, "tiles.png")
    im = Image.open(tiles)
    w, h = im.size
    need = ((NUM_TILES + 15) // 16) * 8
    if h < need:
        big = Image.new("P", (w, need), 0)
        big.putpalette(im.getpalette())
        big.paste(im, (0, 0))
        im = big
    px = _rail_pixels()
    p = im.load()
    for k in range(4):                       # tiles BASE..BASE+3 = TL, TR, BL, BR
        t = BASE_TILES + k
        tx, ty = (t % 16) * 8, (t // 16) * 8
        ox, oy = (k % 2) * 8, (k // 2) * 8
        for y in range(8):
            for x in range(8):
                p[tx + x, ty + y] = px[oy + y][ox + x]
    im.save(tiles)
    with open(os.path.join(folder, "palettes", "%02d.pal" % PAL_SLOT), "w") as f:
        f.write("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in PAL + [(0, 0, 0)] * (16 - len(PAL))))
    mt = os.path.join(folder, "metatiles.bin")
    data = open(mt, "rb").read()
    assert len(data) // 16 == RAIL - 512, "unexpected metatile count"
    bottom = [t | (5 << 12) for t in PATH_C]
    top = [(512 + BASE_TILES + k) | (PAL_SLOT << 12) for k in range(4)]
    open(mt, "wb").write(data + struct.pack("<8H", *(bottom + top)))
    at = os.path.join(folder, "metatile_attributes.bin")
    open(at, "ab").write(struct.pack("<H", 1 << 12))   # METATILE_LAYER_TYPE_COVERED, normal behavior
