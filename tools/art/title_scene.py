#!/usr/bin/env python3
"""Saltglass title backdrop (replaces Emerald's Rayquaza/clouds layers).

BG0 ('rayquaza' slot): moonlit salt flats at dusk, a ridge, glowing saltglass crystal spires,
the night train on the rail line. Palette 14; colour 15 is pulsed by the title screen code
(UpdateLegendaryMarkingColor), so crystal cores and train windows glow.
BG1 ('clouds' slot): faint drifting salt sparkles instead of smoke clouds.
Run: python3 tools/art/title_scene.py [preview.png]"""
import math
import os
import random
import struct
import sys

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
T = os.path.join(ROOT, "graphics", "title_screen")
PAL = [(0, 0, 0), (14, 12, 40), (28, 22, 64), (52, 36, 92), (92, 54, 118), (150, 78, 128), (220, 120, 110),
       (250, 186, 110), (34, 24, 52), (210, 206, 226), (160, 150, 190), (250, 250, 255), (170, 214, 232),
       (96, 136, 176), (226, 244, 250), (120, 240, 250)]
NIGHT, NIGHT2, VIOLET, PURPLE, ROSE, PEACH, GOLD, RIDGE, SALT, SALT_D, WHITE, CRY, CRY_D, CRY_L, GLOW = range(1, 16)
W, H = 256, 160
HORIZON = 104


def scene():
    rng = random.Random(11)
    px = [[NIGHT] * W for _ in range(H)]
    bands = [NIGHT, NIGHT, NIGHT2, NIGHT2, VIOLET, PURPLE, ROSE, PEACH, GOLD]
    bh = HORIZON / len(bands)
    for y in range(HORIZON):
        b = min(int(y / bh), len(bands) - 1)
        nxt = bands[min(b + 1, len(bands) - 1)]
        frac = (y - b * bh) / bh
        for x in range(W):
            px[y][x] = nxt if frac > 0.7 and (x + y) % 2 == 0 else bands[b]
    for _ in range(46):
        x, y = rng.randrange(W), rng.randrange(0, 50)
        px[y][x] = WHITE if rng.random() < 0.7 else CRY_L
    # moon
    mx, my, r = 206, 30, 13
    for y in range(my - r - 1, my + r + 2):
        for x in range(mx - r - 1, mx + r + 2):
            d = math.hypot(x - mx, y - my)
            if d <= r:
                px[y][x] = SALT if d > r - 1.5 else WHITE
                if (x - mx + 4) ** 2 + (y - my - 3) ** 2 < 18 or (x - mx - 5) ** 2 + (y - my + 4) ** 2 < 8:
                    px[y][x] = SALT_D
    # ridge
    for x in range(W):
        t = 2 * math.pi * x / W
        h = 8 + 5 * math.sin(2 * t + 1.1) + 3 * math.sin(5 * t + 0.3) + 1.5 * math.sin(13 * t)
        for y in range(int(HORIZON - h), HORIZON):
            px[y][x] = RIDGE
    # salt flats with crack polygons
    seeds = [(rng.randrange(64), rng.randrange(28)) for _ in range(12)]
    def edge(x, y):
        ds = sorted((sx + ox - x) ** 2 + (sy + oy - y) ** 2 for sx, sy in seeds for ox in (-64, 0, 64) for oy in (-28, 0, 28))
        return ds[1] ** 0.5 - ds[0] ** 0.5 < 1.1
    pat = [[SALT_D if edge(x, y) else SALT for x in range(64)] for y in range(28)]
    for y in range(HORIZON, H):
        for x in range(W):
            px[y][x] = pat[(y - HORIZON) % 28][x % 64]
    for x in range(W):
        px[HORIZON][x] = SALT_D
    # rail line and the night train (loco + coach + two hoppers), lit windows glow
    ry = HORIZON + 8
    for x in range(W):
        px[ry][x] = RIDGE if x % 2 == 0 else SALT_D
        px[ry + 1][x] = SALT_D
    tx = 58
    for k, w in enumerate((16, 20, 16, 16)):
        top = ry - (9 if k < 2 else 7)
        for y in range(top, ry):
            for x in range(tx, tx + w):
                px[y][x] = RIDGE
        if k == 0:
            for y in range(top - 4, top):
                px[y][tx + 3] = RIDGE
                px[y][tx + 4] = RIDGE
            for i, (sx, sy) in enumerate(((tx + 2, top - 7), (tx - 2, top - 10), (tx - 7, top - 12))):
                for dy in range(-1, 2):
                    for dx in range(-2 - i, 3 + i):
                        if 0 <= sy + dy < H and 0 <= sx + dx < W and abs(dx) + abs(dy) <= 2 + i:
                            px[sy + dy][sx + dx] = SALT_D if i else SALT
            px[top + 2][tx + w - 4] = GLOW
            px[top + 2][tx + w - 3] = GLOW
        elif k == 1:
            for x in range(tx + 2, tx + w - 2, 4):
                px[top + 2][x] = GLOW
                px[top + 2][x + 1] = GLOW
                px[top + 3][x] = GLOW
                px[top + 3][x + 1] = GLOW
        else:
            for x in range(tx + 2, tx + w - 2):
                px[top - 1][x] = SALT
        tx += w + 2
    # saltglass: clusters of glassy cubic salt crystals (salt grows as cubes), isometric
    def fill(pts, col):
        ys = [p[1] for p in pts]
        for y in range(int(math.floor(min(ys))), int(math.ceil(max(ys))) + 1):
            xs = []
            for i in range(len(pts)):
                (x1, y1), (x2, y2) = pts[i], pts[(i + 1) % len(pts)]
                if (y1 <= y < y2) or (y2 <= y < y1):
                    xs.append(x1 + (y - y1) * (x2 - x1) / (y2 - y1))
            xs.sort()
            for k in range(0, len(xs) - 1, 2):
                for x in range(int(round(xs[k])), int(round(xs[k + 1])) + 1):
                    if 0 <= x < W and 0 <= y < H:
                        px[y][x] = col

    def line(p1, p2, col):
        n = int(max(abs(p2[0] - p1[0]), abs(p2[1] - p1[1]))) + 1
        for t in range(n + 1):
            x = int(round(p1[0] + (p2[0] - p1[0]) * t / n)); y = int(round(p1[1] + (p2[1] - p1[1]) * t / n))
            if 0 <= x < W and 0 <= y < H:
                px[y][x] = col

    def cube(bx, by, s, h, glow=False):
        """Isometric block whose bottom-front corner sits on (bx, by); s = half width, h = side height."""
        top = [(bx, by - h - s), (bx + s, by - h - s / 2), (bx, by - h), (bx - s, by - h - s / 2)]
        left = [(bx - s, by - h - s / 2), (bx, by - h), (bx, by), (bx - s, by - s / 2)]
        right = [(bx, by - h), (bx + s, by - h - s / 2), (bx + s, by - s / 2), (bx, by)]
        fill(left, CRY)
        fill(right, CRY_D)
        fill(top, CRY_L)
        for (a_, b_) in ((top[0], top[1]), (top[1], top[2]), (top[2], top[3]), (top[3], top[0])):
            line(a_, b_, WHITE if a_[1] < top[2][1] and b_[1] < top[2][1] else CRY_L)
        line((bx, by - h), (bx, by), WHITE)                 # bright front edge
        line(left[0], left[3], CRY_D)
        line(right[1], right[2], RIDGE)
        if glow:                                            # inner glow seam on the lit face
            for t in range(2, int(h) - 1, 2):
                xg = int(bx - s * 0.5); yg = int(by - s / 4 - t)
                if 0 <= yg < H and 0 <= xg < W:
                    px[yg][xg] = GLOW

    def crust(cx, by, w):
        for y in range(by - 3, by + 4):
            for x in range(cx - w, cx + w + 1):
                d = ((x - cx) / w) ** 2 + ((y - by) / 3.5) ** 2
                if d < 1 and 0 <= x < W and 0 <= y < H:
                    px[y][x] = WHITE if d < 0.35 and (x + 2 * y) % 4 == 0 else (SALT if d < 0.75 else SALT_D)
        for x in range(cx + w // 3, cx + w + 8):            # soft shadow to the right
            for y in (by + 2, by + 3):
                if 0 <= x < W and 0 <= y < H and px[y][x] == SALT:
                    px[y][x] = SALT_D

    def cluster(cx, by, blocks):
        crust(cx, by, max(10, int(max(abs(dx) + s for dx, dy, s, h, g in blocks)) + 4))
        for dx, dy, s, h, g in sorted(blocks, key=lambda b: b[1]):
            cube(cx + dx, by + dy, s, h, g)

    cluster(24, 134, [(-10, -3, 6, 10, False), (6, -4, 7, 26, True), (-2, -1, 8, 42, True), (12, 0, 5, 14, False),
                      (-14, 1, 4, 6, False), (2, 2, 4, 5, False), (18, 2, 3, 4, False)])
    cluster(220, 136, [(10, -3, 6, 18, False), (-6, -3, 6, 30, True), (4, -1, 9, 50, True), (-16, 0, 5, 12, False),
                       (16, 1, 4, 7, False), (-6, 2, 4, 5, False)])
    cluster(150, 122, [(-2, 0, 4, 12, True), (5, 1, 3, 6, False), (-7, 1, 2, 3, False)])
    for x0, y0, s0 in ((70, 140, 2), (112, 150, 3), (186, 146, 2), (96, 128, 2)):   # loose salt cubes
        cube(x0, y0, s0, s0, False)
    for _ in range(30):                                     # salt glints on the flats
        x, y = rng.randrange(W), rng.randrange(HORIZON + 12, H)
        px[y][x] = WHITE
    return px


def tiles_from(px, w, h, pal_bits, max_tiles, blank_first=True):
    tiles, ids, tmap = [bytes(64)], {bytes(64): 0}, []
    for ty in range(32):
        for tx in range(32):
            if ty * 8 >= h or tx * 8 >= w:
                tmap.append(0 | (pal_bits << 12))
                continue
            key = bytes(px[ty * 8 + j][tx * 8 + i] for j in range(8) for i in range(8))
            if key not in ids:
                ids[key] = len(tiles)
                tiles.append(key)
            tmap.append(ids[key] | (pal_bits << 12))
    assert len(tiles) <= max_tiles, (len(tiles), max_tiles)
    return tiles, tmap


def save_tiles(tiles, path):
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
    sheet.save(path, bits=4)


def sparkles():
    rng = random.Random(3)
    px = [[0] * 256 for _ in range(256)]
    for _ in range(90):
        x, y = rng.randrange(256), rng.randrange(256)
        px[y][x] = WHITE
        if rng.random() < 0.35:
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                px[(y + dy) % 256][(x + dx) % 256] = SALT
    return px


def build(preview=None):
    px = scene()
    tiles, tmap = tiles_from(px, W, H, 14, 512)
    save_tiles(tiles, os.path.join(T, "rayquaza.png"))
    with open(os.path.join(T, "rayquaza.bin"), "wb") as f:
        f.write(struct.pack("<1024H", *tmap))
    sp = sparkles()
    stiles, smap = tiles_from(sp, 256, 256, 14, 128)
    save_tiles(stiles, os.path.join(T, "clouds.png"))
    with open(os.path.join(T, "clouds.bin"), "wb") as f:
        f.write(struct.pack("<1024H", *smap))
    with open(os.path.join(T, "rayquaza_and_clouds.pal"), "w") as f:
        f.write("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in PAL))
    gb = b"".join(struct.pack("<H", (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10)) for r, g, b in PAL)
    open(os.path.join(T, "rayquaza_and_clouds.gbapal"), "wb").write(gb)
    print("scene tiles", len(tiles), "sparkle tiles", len(stiles))
    if preview:
        flat = []
        for c in PAL:
            flat += list(c)
        im = Image.new("P", (W, H))
        im.putpalette(flat + [0] * (768 - len(flat)))
        im.putdata([v for row in px for v in row])
        im = im.convert("RGB").crop((0, 0, 240, 160))
        im.resize((720, 480), Image.NEAREST).save(preview)


if __name__ == "__main__":
    build(sys.argv[1] if len(sys.argv) > 1 else None)
