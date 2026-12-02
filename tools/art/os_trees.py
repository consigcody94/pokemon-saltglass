#!/usr/bin/env python3
"""Replace Emerald's round Hoenn tree with an Osterra salt pine, in the General primary tileset.

The tree is 2x2 metatiles (468 469 / 476 477, plus the forest-edge bottoms 484-487). This redraws the
tiles those metatiles use, in place, with palette 2's own colours, so retheme.py's per-town recolouring
still applies and every forest, grove and town edge changes at once. Art is left-right symmetric because
the tree's left and right halves share flipped tiles. Idempotent (works from tiles.png.orig).
Run before retheme:  python3 tools/art/os_trees.py [preview.png]
"""
import os
import shutil
import struct
import sys

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
D = os.path.join(ROOT, "data", "tilesets", "primary", "general")
# palette 2 indices: 1 lightest leaf .. 4 darkest; 13 grass, 12 grass speck, 14/15 grass shade; 6/8 bark
LEAF0, LEAF1, LEAF2, LEAF3 = 4, 3, 2, 1
GRASS, SPECK, SHADE, SHADE2 = 13, 12, 14, 15
BARK, BARK_D = 6, 8
FROST = 12
TREE = {468: (0, 0), 469: (16, 0), 476: (0, 16), 477: (16, 16)}
# forest-edge metatiles reuse the lower tree art; (metatile, position-in-tree)
EDGE = {484: (0, 16), 485: (16, 16), 486: (0, 16), 487: (16, 16)}


def art():
    """32x32 palette-index image of the salt pine on grass."""
    src = Image.open(os.path.join(D, "tiles.png.orig"))
    sp = src.load()
    g = [[sp[(2 % 16) * 8 + x, (2 // 16) * 8 + y] for x in range(8)] for y in range(8)]
    px = [[g[y % 8][x % 8] or GRASS for x in range(32)] for y in range(32)]
    for y in range(25, 32):                                   # ground shadow
        for x in range(32):
            if ((x - 15.5) / 14) ** 2 + ((y - 28.5) / 3.6) ** 2 <= 1:
                px[y][x] = SHADE2 if ((x - 15.5) / 9) ** 2 + ((y - 28.5) / 2.4) ** 2 <= 1 else SHADE
    for y in range(22, 31):                                   # trunk
        for x in range(14, 18):
            px[y][x] = BARK if x < 16 else BARK_D
    tiers = [(0, 8, 6), (4, 13, 10), (8, 19, 14), (13, 25, 16)]
    for top, bot, hw in tiers:
        for y in range(top, bot + 1):
            t = (y - top + 1) / (bot - top + 1)
            w = max(1, round(hw * t))
            for x in range(16 - w, 16 + w):
                d = x - 15.5
                if y == bot:
                    c = LEAF0
                elif d < -w + 2:
                    c = LEAF2
                elif d > w - 2.5:
                    c = LEAF0
                elif (x + y) % 5 == 0:
                    c = LEAF2
                else:
                    c = LEAF1
                px[y][x] = c
        for x in range(16 - max(1, round(hw * 0.35)), 16 + max(1, round(hw * 0.35))):   # salt frost on the tier tip
            yy = top + 1 + abs(int(x - 15.5)) // 2
            if yy < bot:
                px[yy][x] = FROST if (x % 3) else LEAF3
    px[0][15] = px[0][16] = LEAF3
    for y in range(32):                                       # mirror to keep exact symmetry
        for x in range(16):
            px[y][31 - x] = px[y][x] if not (14 <= x <= 17 and 22 <= y <= 30) else px[y][31 - x]
    return px


def flower_frame(sway):
    """16x16 palette-2 indices on transparent: four saltglass blooms (white crystal petals, coral hearts)."""
    px = [[0] * 16 for _ in range(16)]
    for bx, by in ((3, 3), (11, 2), (4, 10), (12, 10)):
        for y in range(by + 3, by + 6):                     # stem
            px[y][bx] = 3
        px[by + 4][bx - 1] = 3
        cx = bx + (sway if by < 8 else -sway)
        for dx, dy, c in ((0, -1, 12), (-1, 0, 12), (1, 0, 12), (0, 1, 1), (-1, -1, 1), (1, 1, 12), (0, 0, 10)):
            x, y = cx + dx, by + 1 + dy
            if 0 <= x < 16 and 0 <= y < 16:
                px[y][x] = c
    return px


def flowers():
    A = os.path.join(D, "anim", "flower")
    pal_img = Image.open(os.path.join(A, "0.png"))
    for k, sway in enumerate((0, 1, -1)):
        p = os.path.join(A, f"{k}.png")
        if not os.path.exists(p + ".orig"):
            shutil.copy(p, p + ".orig")
        im = Image.new("P", (16, 16), 0)
        im.putpalette(pal_img.getpalette())
        fr = flower_frame(sway)
        for y in range(16):
            for x in range(16):
                im.putpixel((x, y), fr[y][x])
        im.save(p)
    return flower_frame(0)


def main(preview=None):
    for f in ("tiles.png", "metatiles.bin"):
        p = os.path.join(D, f)
        if not os.path.exists(p + ".orig"):
            shutil.copy(p, p + ".orig")
    im = Image.open(os.path.join(D, "tiles.png.orig"))
    pal = im.getpalette()
    tiles = im.copy()
    tp = tiles.load()
    meta = bytearray(open(os.path.join(D, "metatiles.bin.orig"), "rb").read())
    px = art()
    written = {}
    for mid, (ox, oy) in list(TREE.items()) + list(EDGE.items()):
        for k in range(4):
            v = struct.unpack_from("<H", meta, (mid * 8 + k) * 2)[0]
            t, flip = v & 0x3FF, (v >> 10) & 3
            qx, qy = ox + (k % 2) * 8, oy + (k // 2) * 8
            block = [[px[qy + y][qx + x] for x in range(8)] for y in range(8)]
            if flip & 1:
                block = [row[::-1] for row in block]
            if flip & 2:
                block = block[::-1]
            if t in written and written[t] != block:
                continue                                       # shared tile already drawn (symmetric art)
            written[t] = block
            sx, sy = (t % 16) * 8, (t // 16) * 8
            for y in range(8):
                for x in range(8):
                    tp[sx + x, sy + y] = block[y][x]
        if mid in (476, 477):                                  # drop the Emerald trunk-base overlay
            for k in range(4, 8):
                struct.pack_into("<H", meta, (mid * 8 + k) * 2, 0)
    fr = flowers()                                             # static copy of frame 0 in tiles 508-511
    for k, t in enumerate((508, 509, 510, 511)):
        ox, oy = (k % 2) * 8, (k // 2) * 8
        sx, sy = (t % 16) * 8, (t // 16) * 8
        for y in range(8):
            for x in range(8):
                tp[sx + x, sy + y] = fr[oy + y][ox + x]
    tiles.putpalette(pal)
    tiles.save(os.path.join(D, "tiles.png"))
    open(os.path.join(D, "metatiles.bin"), "wb").write(bytes(meta))
    if preview:
        L = open(os.path.join(D, "palettes", "02.pal")).read().split()[3:]
        P = [tuple(int(x) for x in L[k * 3:k * 3 + 3]) for k in range(16)]
        out = Image.new("RGB", (96, 64))
        o = out.load()
        for ty in range(2):
            for tx in range(3):
                for y in range(32):
                    for x in range(32):
                        o[tx * 32 + x, ty * 32 + y] = P[px[y][x]]
        out.resize((384, 256), Image.NEAREST).save(preview)
    print("salt pine: tiles", sorted(written))


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else None)
