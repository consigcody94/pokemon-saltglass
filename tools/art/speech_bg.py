#!/usr/bin/env python3
"""Professor-speech backdrop: salt flats at dusk, a far ridge, the night train on the horizon,
and a brine-glazed salt disc where the professor and player stand.

Writes graphics/birch_speech/shadow.png (tiles), map.bin (32x20, palette 0) and bg0.pal.
The scene is 256 px wide and wraps, because the speech scrolls BG1 sideways.
Run: python3 tools/art/speech_bg.py [preview.png]"""
import math
import os
import random
import struct
import sys

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "graphics", "birch_speech")
PAL = [(24, 20, 56), (24, 20, 56), (48, 32, 88), (88, 52, 120), (140, 72, 132), (204, 104, 128), (240, 150, 120),
       (252, 204, 120), (40, 28, 64), (226, 218, 232), (182, 170, 200), (250, 248, 252), (160, 140, 180),
       (140, 210, 214), (60, 120, 140), (255, 232, 150)]
INDIGO, PURPLE, VIOLET, MAUVE, ROSE, PEACH, GOLD, RIDGE, SALT, CRACK, WHITE, HAZE, BRINE, RIM, LAMP = range(1, 16)
W, H = 256, 160
HORIZON = 64
MAX_TILES = 448            # BG1 map lives in screen block 7 (= tile 448 of char block 0)


def scene():
    px = [[INDIGO] * W for _ in range(H)]
    bands = [INDIGO, INDIGO, PURPLE, VIOLET, MAUVE, ROSE, PEACH, GOLD]   # 8 px each, y 0..63
    for y in range(HORIZON):
        b = y // 8
        c = bands[b]
        # 2-row checker dither into the next band at the bottom of each band
        if y % 8 >= 6 and b + 1 < len(bands):
            for x in range(W):
                px[y][x] = bands[b + 1] if (x + y) % 2 == 0 else c
        else:
            px[y][x:=0] = c
            for x in range(W):
                px[y][x] = c
    rng = random.Random(7)
    for _ in range(26):                                   # stars in the top bands
        x, y = rng.randrange(W), rng.randrange(0, 22)
        px[y][x] = WHITE
    # ridge, periodic over 256 px so the scroll wraps cleanly
    for x in range(W):
        t = 2 * math.pi * x / W
        h = 7 + 4 * math.sin(2 * t + 0.6) + 2.5 * math.sin(5 * t + 1.7) + 1.5 * math.sin(11 * t)
        for y in range(int(HORIZON - h), HORIZON):
            px[y][x] = RIDGE
    # salt flats with a hex crack pattern
    for y in range(HORIZON, H):
        for x in range(W):
            px[y][x] = SALT
    for x in range(W):
        px[HORIZON][x] = HAZE
        px[HORIZON + 1][x] = HAZE if x % 2 == 0 else SALT
    seeds = [(rng.randrange(64), rng.randrange(32)) for _ in range(14)]
    def near(x, y):
        best = []
        for sx, sy in seeds:
            for ox in (-64, 0, 64):
                for oy in (-32, 0, 32):
                    best.append((sx + ox - x) ** 2 + (sy + oy - y) ** 2)
        best.sort()
        return best[1] ** 0.5 - best[0] ** 0.5
    pat = [[CRACK if near(x, y) < 1.2 else (WHITE if (x * 7 + y * 13) % 61 == 0 else SALT) for x in range(64)] for y in range(32)]
    for y in range(HORIZON + 3, H):
        for x in range(W):
            if px[y][x] == SALT:
                px[y][x] = pat[(y - HORIZON - 3) % 32][x % 64]
    # night train out on the flats: loco + 3 cars, lit windows
    tx, ty = 150, HORIZON + 4
    for k, w in enumerate((10, 12, 12, 12)):
        for y in range(ty, ty + 4):
            for x in range(tx, tx + w):
                px[y][x] = RIDGE
        if k == 0:
            for y in range(ty - 3, ty):
                px[y][tx + 2] = RIDGE
            px[ty - 4][tx + 1] = HAZE
            px[ty - 5][tx] = HAZE
        else:
            for x in range(tx + 2, tx + w - 1, 3):
                px[ty + 1][x] = LAMP
        tx += w + 1
    # rail under the train
    for x in range(W):
        px[HORIZON + 8][x] = RIDGE if x % 2 == 0 else CRACK
    # brine disc under the characters (centre x 120, y 92)
    cx, cy, rx, ry = 120, 94, 58, 12
    for y in range(cy - ry - 1, cy + ry + 2):
        for x in range(cx - rx - 1, cx + rx + 2):
            d = ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2
            if d <= 1.0:
                px[y][x] = RIM if d > 0.82 else BRINE
                if d < 0.5 and (y - cy) < -4 and (x + y) % 5 == 0:
                    px[y][x] = WHITE
    return px


def build(preview=None):
    px = scene()
    tiles, ids, tmap = [bytes(64)], {bytes(64): 0}, []
    for ty in range(H // 8):
        for tx in range(W // 8):
            key = bytes(px[ty * 8 + j][tx * 8 + i] for j in range(8) for i in range(8))
            if key not in ids:
                ids[key] = len(tiles)
                tiles.append(key)
            tmap.append(ids[key])
    assert len(tiles) <= MAX_TILES, f"{len(tiles)} tiles > {MAX_TILES}"
    rows = (len(tiles) + 15) // 16
    sheet = Image.new("P", (128, rows * 8), 0)
    flat = []
    for c in PAL:
        flat += list(c)
    sheet.putpalette(flat + [0] * (768 - len(flat)))
    p = sheet.load()
    for k, key in enumerate(tiles):
        ox, oy = (k % 16) * 8, (k // 16) * 8
        for i, v in enumerate(key):
            p[ox + i % 8, oy + i // 8] = v
    sheet.save(os.path.join(OUT, "shadow.png"), bits=4)
    with open(os.path.join(OUT, "map.bin"), "wb") as f:
        f.write(struct.pack("<%dH" % len(tmap), *tmap))        # palette 0, no flips
    with open(os.path.join(OUT, "bg0.pal"), "w") as f:
        f.write("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in PAL))
    print("tiles", len(tiles))
    if preview:
        im = Image.new("P", (W, H))
        im.putpalette(flat + [0] * (768 - len(flat)))
        im.putdata([v for row in px for v in row])
        im.convert("RGB").resize((W * 3, H * 3), Image.NEAREST).save(preview)


if __name__ == "__main__":
    build(sys.argv[1] if len(sys.argv) > 1 else None)
