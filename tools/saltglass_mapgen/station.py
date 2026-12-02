"""Siltbarrow Halt station art for the Silt tileset copy (called by retheme.py after rails.add).

Draws the station building (8x4 metatiles), platform slabs, platform edge, a bench, a buffer stop
and a trackside fence in palette slot 12, dedupes 8x8 tiles, and appends them after the rail
metatile. Metatile ids are fixed by ORDER so towns.py can use them without running this first."""
import os
import struct

from PIL import Image, ImageDraw

import rails

PAL_SLOT = 12
PAL = [(0, 0, 0), (40, 36, 48), (96, 40, 40), (150, 62, 52), (196, 98, 74), (236, 226, 200), (196, 180, 152),
       (52, 74, 104), (128, 170, 206), (88, 60, 40), (140, 100, 64), (214, 214, 206), (160, 160, 156),
       (232, 196, 64), (250, 250, 246), (244, 239, 219)]
(_, OUT, ROOF_D, ROOF, ROOF_L, WALL, WALL_S, WIN_D, WIN_L, WOOD_D, WOOD, STONE_L, STONE_M, YEL, WHITE,
 GRAVEL) = range(16)
MB_NON_ANIMATED_DOOR = 0x60
GRASS = [2 | (2 << 12), 3 | (2 << 12), 3 | (2 << 12), 2 | (2 << 12)]   # primary metatile 1 (grass)
LAYER_COVERED = 1 << 12

BLD_W, BLD_H = 8, 4
DOOR_COL = 3
ORDER = [f"bld_{x}_{y}" for y in range(BLD_H) for x in range(BLD_W)] + [
    "platform", "edge", "bench_l", "bench_r", "buffer", "fence", "scorch"]
FIRST = rails.RAIL + 1
ID = {name: FIRST + i for i, name in enumerate(ORDER)}

FONT = {  # 3x5 pixel font
    "S": ["111", "100", "111", "001", "111"], "I": ["111", "010", "010", "010", "111"],
    "L": ["100", "100", "100", "100", "111"], "T": ["111", "010", "010", "010", "010"],
    "B": ["110", "101", "110", "101", "110"], "A": ["010", "101", "111", "101", "101"],
    "R": ["110", "101", "110", "101", "101"], "O": ["111", "101", "101", "101", "111"],
    "W": ["101", "101", "101", "111", "101"], "H": ["101", "101", "111", "101", "101"], " ": ["000"] * 5,
}


def text(im, x, y, s, col):
    p = im.load()
    for ch in s:
        for j, row in enumerate(FONT[ch]):
            for i, bit in enumerate(row):
                if bit == "1":
                    p[x + i, y + j] = col
        x += 4


def new(w, h, fill):
    im = Image.new("P", (w, h), fill)
    return im, ImageDraw.Draw(im)


def building():
    im, d = new(BLD_W * 16, BLD_H * 16, 0)   # transparent: town grass shows through
    W = BLD_W * 16
    # wall
    d.rectangle([3, 26, W - 4, 59], fill=WALL, outline=OUT)
    d.rectangle([4, 54, W - 5, 58], fill=WALL_S)
    d.rectangle([2, 59, W - 3, 63], fill=STONE_M, outline=OUT)
    # roof with shingles
    d.polygon([(1, 26), (W - 2, 26), (W - 10, 5), (9, 5)], fill=ROOF, outline=OUT)
    for y in range(9, 26, 4):
        inset = round((26 - y) * 8 / 21) + 2
        d.line([(1 + inset, y), (W - 2 - inset, y)], fill=ROOF_D)
    d.line([(10, 6), (W - 11, 6)], fill=ROOF_L)
    d.rectangle([2, 26, W - 3, 28], fill=WOOD_D, outline=OUT)
    # clock gable over the door
    cx = DOOR_COL * 16 + 8
    d.polygon([(cx - 15, 26), (cx, 1), (cx + 15, 26)], fill=WALL, outline=OUT)
    d.ellipse([cx - 6, 10, cx + 6, 22], fill=WHITE, outline=OUT)
    d.line([(cx, 16), (cx, 12)], fill=OUT)
    d.line([(cx, 16), (cx + 3, 16)], fill=OUT)
    # sign board
    d.rectangle([66, 32, W - 8, 40], fill=WOOD, outline=OUT)
    text(im, 70, 34, "SILTBARROW", YEL)
    d.rectangle([8, 32, 40, 40], fill=WOOD, outline=OUT)
    text(im, 14, 34, "HALT", YEL)
    # windows
    for x0 in (8, 26, 76, 100):
        d.rectangle([x0, 43, x0 + 14, 54], fill=WIN_L, outline=OUT)
        d.rectangle([x0 + 1, 49, x0 + 13, 53], fill=WIN_D)
        d.line([(x0 + 7, 44), (x0 + 7, 53)], fill=WHITE)
    # door
    dx = DOOR_COL * 16
    d.rectangle([dx + 2, 42, dx + 13, 63], fill=WOOD, outline=OUT)
    d.rectangle([dx + 4, 45, dx + 11, 51], fill=WIN_L, outline=WOOD_D)
    d.point([(dx + 11, 56)], fill=YEL)
    d.rectangle([dx + 6, 39, dx + 9, 40], fill=YEL)
    return im


def slab(im, d, x0, y0):
    d.rectangle([x0, y0, x0 + 15, y0 + 15], fill=STONE_L)
    d.line([(x0, y0), (x0 + 15, y0)], fill=STONE_M)
    d.line([(x0, y0), (x0, y0 + 15)], fill=STONE_M)
    d.line([(x0 + 8, y0 + 8), (x0 + 15, y0 + 8)], fill=STONE_M)


def tracks(d, x0=0):
    for x in range(x0, 16):
        if x % 4 in (1, 2):
            d.line([(x, 2), (x, 13)], fill=WOOD if x % 4 == 1 else WOOD_D)
    for ry in (4, 10):
        d.line([(x0, ry), (15, ry)], fill=STONE_L)
        d.line([(x0, ry + 1), (15, ry + 1)], fill=STONE_M)
        d.line([(x0, ry + 2), (15, ry + 2)], fill=OUT)


def pieces():
    out = {}
    b = building()
    for y in range(BLD_H):
        for x in range(BLD_W):
            out[f"bld_{x}_{y}"] = b.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))
    im, d = new(16, 16, STONE_L); slab(im, d, 0, 0); out["platform"] = im
    im, d = new(16, 16, STONE_L); slab(im, d, 0, 0)
    d.rectangle([0, 10, 15, 11], fill=YEL); d.rectangle([0, 12, 15, 14], fill=STONE_M); d.line([(0, 15), (15, 15)], fill=OUT)
    out["edge"] = im
    im, d = new(32, 16, STONE_L); slab(im, d, 0, 0); slab(im, d, 16, 0)
    d.rectangle([2, 4, 29, 6], fill=WOOD, outline=OUT); d.rectangle([2, 8, 29, 10], fill=WOOD, outline=OUT)
    for x in (4, 26):
        d.rectangle([x, 11, x + 1, 13], fill=OUT)
    out["bench_l"], out["bench_r"] = im.crop((0, 0, 16, 16)), im.crop((16, 0, 32, 16))
    im, d = new(16, 16, GRAVEL); tracks(d)
    d.rectangle([1, 1, 7, 14], fill=ROOF, outline=OUT)
    for y in (4, 9):
        d.line([(2, y), (6, y)], fill=WHITE)
    d.rectangle([8, 3, 9, 12], fill=OUT)
    out["buffer"] = im
    im, d = new(16, 16, GRAVEL)          # white picket fence
    d.rectangle([0, 6, 15, 7], fill=WALL_S)
    d.rectangle([0, 11, 15, 12], fill=WALL_S)
    for x in (1, 5, 9, 13):
        d.rectangle([x, 4, x + 1, 14], fill=WHITE)
        d.point([(x, 3), (x + 1, 3)], fill=WHITE)
        d.line([(x + 2, 5), (x + 2, 14)], fill=STONE_M)
    d.line([(0, 15), (15, 15)], fill=STONE_M)
    out["fence"] = im
    im, d = new(16, 16, WOOD_D)              # scorched ground: ash, cracks, embers
    rng = __import__("random").Random(5)
    for _ in range(26):
        x, y = rng.randrange(16), rng.randrange(16)
        d.point([(x, y)], fill=OUT)
    for _ in range(10):
        x, y = rng.randrange(16), rng.randrange(16)
        d.point([(x, y)], fill=WOOD)
    d.line([(2, 4), (6, 7), (5, 12)], fill=OUT)
    d.line([(10, 2), (12, 8), (14, 11)], fill=OUT)
    for x, y in ((4, 9), (11, 5), (13, 13), (7, 2)):
        d.point([(x, y)], fill=ROOF_L)
    d.point([(12, 6)], fill=YEL)
    out["scorch"] = im
    return out


def add(folder, base_tiles):
    """Append the station art. Returns the new tile count for -num_tiles."""
    tiles_png = os.path.join(folder, "tiles.png")
    sheet = Image.open(tiles_png)
    art = pieces()
    tile_ids, tile_data = {}, []
    mts = []
    for name in ORDER:
        im = art[name]
        refs = []
        for ty in (0, 8):
            for tx in (0, 8):
                key = bytes(im.crop((tx, ty, tx + 8, ty + 8)).tobytes())
                if key not in tile_ids:
                    tile_ids[key] = base_tiles + len(tile_data)
                    tile_data.append(key)
                refs.append((512 + tile_ids[key]) | (PAL_SLOT << 12))
        if name.startswith("bld_"):
            mts.append(GRASS + refs)          # grass below, art on the covered layer
        else:
            mts.append(refs + [0, 0, 0, 0])
    total = base_tiles + len(tile_data)
    rows = (total + 15) // 16
    if sheet.size[1] < rows * 8:
        big = Image.new("P", (128, rows * 8), 0)
        big.putpalette(sheet.getpalette())
        big.paste(sheet, (0, 0))
        sheet = big
    p = sheet.load()
    for k, key in enumerate(tile_data):
        t = base_tiles + k
        tx, ty = (t % 16) * 8, (t // 16) * 8
        for i, v in enumerate(key):
            p[tx + i % 8, ty + i // 8] = v
    sheet.save(tiles_png)
    with open(os.path.join(folder, "palettes", "%02d.pal" % PAL_SLOT), "w") as f:
        f.write("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in PAL))
    mt = os.path.join(folder, "metatiles.bin")
    data = open(mt, "rb").read()
    assert len(data) // 16 + 512 == FIRST, "rail metatile must come first"
    with open(mt, "ab") as f:
        for refs in mts:
            f.write(struct.pack("<8H", *refs))
    with open(os.path.join(folder, "metatile_attributes.bin"), "ab") as f:
        for name in ORDER:
            a = MB_NON_ANIMATED_DOOR if name == f"bld_{DOOR_COL}_{BLD_H - 1}" else 0
            f.write(struct.pack("<H", a | (LAYER_COVERED if name.startswith("bld_") else 0)))
    return total


def preview(path):
    art = pieces()
    pal = []
    for c in PAL:
        pal += list(c)
    im = Image.new("P", (16 * 10, 16 * 6), GRAVEL)
    im.putpalette(pal + [0] * (768 - len(pal)))
    for y in range(BLD_H):
        for x in range(BLD_W):
            im.paste(art[f"bld_{x}_{y}"], (x * 16, y * 16))
    for x in range(10):
        im.paste(art["platform"], (x * 16, 64))
        im.paste(art["edge"], (x * 16, 80))
    im.paste(art["bench_l"], (128, 64)); im.paste(art["bench_r"], (144, 64))
    im.paste(art["buffer"], (128, 16)); im.paste(art["fence"], (144, 16))
    im.convert("RGB").resize((im.width * 4, im.height * 4), Image.NEAREST).save(path)


if __name__ == "__main__":
    import sys
    preview(sys.argv[1])
