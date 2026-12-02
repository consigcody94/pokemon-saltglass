#!/usr/bin/env python3
"""Original Osterra building art for Porytiles (no Emerald shapes).

Salt-country architecture: whitewashed coursed stone, timber lintels, round brine-glass windows, slate
roofs with a salt-crusted ridge. Textures repeat on the 8 px tile grid so Porytiles can share tiles.
Each building uses at most 15 colours (one GBA palette); Porytiles packs them into secondary palettes
6-10 and every town's retheme pass recolours them (except PROTECTED colours, so the Center stays coral).

Buildings keep the footprints and door columns of the stamps they replace:
  house_small 4x4 d1 | house_wide 5x4 d2 | house_tall 5x5 d3 | center 4x4 d1 | mart 4x4 d1 | gym 6x5 d3 | lab 7x5 d4

Writes graphics/osterra/buildings/{middle.png, cells.json, preview.png}.
Run: python3 tools/art/os_buildings.py   (then tools/saltglass_mapgen/porytiles_build.py)
"""
import json
import os

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "graphics", "osterra", "buildings")

C = {
    # shared
    "ink": (38, 34, 46), "wall0": (150, 140, 132), "wall1": (204, 194, 180), "wall2": (238, 232, 218),
    "stone": (112, 106, 104), "wood0": (88, 58, 42), "wood1": (138, 94, 60), "glass0": (40, 70, 96),
    "glass1": (130, 196, 214), "brass": (222, 182, 96),
    # houses: slate roofs
    "slate0": (46, 74, 98), "slate1": (70, 112, 140), "slate2": (110, 160, 182), "slate3": (170, 212, 220),
    "red": (172, 70, 58),
    # center: coral dome (protected from town recolours)
    "coral0": (120, 40, 44), "coral1": (186, 66, 62), "coral2": (230, 112, 96), "coral3": (248, 176, 156),
    # mart: indigo awning
    "ind0": (40, 44, 96), "ind1": (68, 78, 156), "ind2": (120, 140, 210),
    # gym: granite hall, violet banners, saltglass crystal
    "gran0": (64, 62, 72), "gran1": (96, 94, 104), "vio0": (88, 46, 110), "vio1": (140, 80, 166),
    # lab: teal panels, roof garden
    "teal0": (32, 96, 104), "teal1": (64, 150, 152), "leaf0": (60, 120, 64), "leaf1": (110, 170, 90),
}
PROTECTED = ["coral0", "coral1", "coral2", "coral3", "wall2", "ink"]   # Center reads the same in every town

FONT = {"P": ["111", "101", "111", "100", "100"], "C": ["111", "100", "100", "100", "111"],
        "M": ["101", "111", "111", "101", "101"], "A": ["010", "101", "111", "101", "101"],
        "R": ["110", "101", "110", "101", "101"], "T": ["111", "010", "010", "010", "010"],
        "G": ["111", "100", "101", "101", "111"], "Y": ["101", "101", "010", "010", "010"],
        "L": ["100", "100", "100", "100", "111"], "B": ["110", "101", "110", "101", "110"],
        "E": ["111", "100", "110", "100", "111"], "N": ["101", "111", "111", "111", "101"], " ": ["000"] * 5}


class Art:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
        self.p = self.im.load()

    def px(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.p[x, y] = C[c] + (255,)

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.px(x, y, c)

    def hline(self, x0, x1, y, c):
        self.rect(x0, y, x1, y, c)

    def vline(self, x, y0, y1, c):
        self.rect(x, y0, x, y1, c)

    def clear(self, x, y):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.p[x, y] = (0, 0, 0, 0)

    def get(self, x, y):
        return self.p[x, y] if 0 <= x < self.w and 0 <= y < self.h else (0, 0, 0, 0)

    def text(self, x, y, s, c):
        for ch in s:
            for j, row in enumerate(FONT[ch]):
                for i, b in enumerate(row):
                    if b == "1":
                        self.px(x + i, y + j, c)
            x += 4

    def outline(self):
        ink = C["ink"] + (255,)
        add = [(x, y) for y in range(self.h) for x in range(self.w)
               if self.p[x, y][3] == 0 and any(self.get(x + dx, y + dy)[3] and self.get(x + dx, y + dy) != ink
                                                 for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))]
        for x, y in add:
            self.p[x, y] = ink

    def colours(self):
        return {self.p[x, y][:3] for y in range(self.h) for x in range(self.w) if self.p[x, y][3]}


# ------------------------------------------------------------------ textures (8 px periodic)
def shingles(a, x0, x1, y0, y1, ridge_y, k=("slate0", "slate1", "slate2", "slate3"), hip=True):
    """Hipped roof, courses 4 px tall, joints every 8 px staggered by 4: repeats on the tile grid."""
    d, m, l, hi = k
    for y in range(y0, y1 + 1):
        inset = 2 * max(0, ridge_y - y) if hip else 0
        a0, a1 = x0 + inset, x1 - inset
        course = y // 4
        for x in range(a0, a1 + 1):
            row = y % 4
            if row == 3 or (x + (course % 2) * 4) % 8 == 0:
                c = d
            elif row == 0:
                c = l
            else:
                c = m
            a.px(x, y, c)
        a.px(a0, y, l)
        a.px(a1, y, d)
    if hip:
        for x in range(x0 + 2 * max(0, ridge_y - y0), x1 - 2 * max(0, ridge_y - y0) + 1):
            a.px(x, ridge_y - 1, hi)
            if x % 4 < 2:
                a.px(x, ridge_y - 2, "wall2")                          # salt crust on the ridge
    for x in range(x0 - 1, x1 + 2):
        a.px(x, y1 + 1, "ink")
        a.px(x, y1, hi if x % 2 else l)


def coursed(a, x0, x1, y0, y1, k=("wall2", "wall1", "wall0")):
    """Coursed stone wall: 4 px courses, joints every 8 px staggered; lit top under the eave."""
    face, joint, shade = k
    a.rect(x0, y0, x1, y1, face)
    for y in range(y0 + 2, y1 - 2):
        for x in range(x0, x1 + 1):
            if y % 4 == 3 or (x + ((y // 4) % 2) * 4) % 8 == 0:
                a.px(x, y, joint)
    a.hline(x0, x1, y0, shade)
    a.hline(x0, x1, y0 + 1, joint)
    a.rect(x0, y1 - 2, x1, y1, "stone")
    a.hline(x0, x1, y1 - 2, shade)
    for x in range(x0, x1, 8):
        a.px(x + 4, y1 - 1, shade)
    a.vline(x0, y0, y1, joint)
    a.vline(x1, y0, y1, shade)


def chimney(a, x, y_top, y_base):
    a.rect(x, y_top, x + 5, y_base, "stone")
    a.vline(x, y_top, y_base, "wall1")
    a.hline(x - 1, x + 6, y_top - 1, "wall2")
    a.hline(x - 1, x + 6, y_top, "wall0")
    for y in range(y_top + 2, y_base, 3):
        a.hline(x + 1, x + 4, y, "wall0")


def lintel(a, x0, x1, y):
    a.hline(x0, x1, y, "wood1")
    a.hline(x0, x1, y + 1, "wood0")
    for x in range(x0 - x0 % 8 + 4, x1, 8):
        a.px(x, y, "brass")


def round_window(a, cx, cy, r=5):
    for y in range(cy - r - 1, cy + r + 2):
        for x in range(cx - r - 1, cx + r + 2):
            dd = (x - cx) ** 2 + (y - cy) ** 2
            if dd <= (r + 1) ** 2:
                a.px(x, y, "wood0")
            if dd <= r * r:
                a.px(x, y, "glass0")
            if dd <= (r - 1) ** 2 and (x - cx) + (y - cy) < -1:
                a.px(x, y, "glass1")
    a.hline(cx - r + 1, cx + r - 1, cy, "wood1")
    a.vline(cx, cy - r + 1, cy + r - 1, "wood1")
    a.px(cx - 2, cy - 3, "wall2")


def square_window(a, x0, y0, w=10, h=9, box=True, frame="wood0", bar="wood1"):
    a.rect(x0 - 1, y0 - 1, x0 + w, y0 + h, frame)
    a.rect(x0, y0, x0 + w - 1, y0 + h - 1, "glass0")
    a.rect(x0 + 1, y0 + 1, x0 + w // 2 - 1, y0 + h // 2, "glass1")
    a.vline(x0 + w // 2, y0, y0 + h - 1, bar)
    a.hline(x0, x0 + w - 1, y0 + h // 2, bar)
    a.px(x0 + 1, y0 + 1, "wall2")
    if box:
        a.rect(x0 - 1, y0 + h + 1, x0 + w, y0 + h + 2, "wood1")
        for x in range(x0, x0 + w, 2):
            a.px(x, y0 + h, "red" if x % 4 else "brass")


def door(a, x0, y0, x1, y1, k=("wood0", "wood1"), jamb="stone"):
    dk, lt = k
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            top = y0 + (3 if x in (x0, x1) else 1 if x in (x0 + 1, x1 - 1) else 0)
            if y >= top:
                a.px(x, y, lt if (x - x0) % 3 else dk)
    a.hline(x0 + 2, x1 - 2, y0, dk)
    a.vline(x0 - 1, y0 + 3, y1, jamb)
    a.vline(x1 + 1, y0 + 3, y1, jamb)
    a.hline(x0 + 1, x1 - 1, y0 - 1, jamb)
    a.px(x1 - 3, (y0 + y1) // 2 + 1, "brass")
    a.hline(x0 - 1, x1 + 1, y1, "wall0")


def glass_door(a, x0, y0, x1, y1, frame):
    a.rect(x0 - 1, y0 - 1, x1 + 1, y1, frame)
    a.rect(x0, y0, x1, y1 - 1, "glass0")
    mid = (x0 + x1) // 2
    a.vline(mid, y0, y1 - 1, frame)
    a.rect(x0 + 1, y0 + 1, mid - 2, y0 + 5, "glass1")
    a.rect(mid + 1, y0 + 1, x1 - 2, y0 + 5, "glass1")
    a.hline(x0 - 1, x1 + 1, y1, "wall0")


def round_corners(a, x0, x1, y0):
    for x, y in ((x0, y0), (x1, y0), (x0 + 1, y0), (x1 - 1, y0), (x0, y0 + 1), (x1, y0 + 1)):
        a.clear(x, y)


def sign(a, x0, y0, word, plate, ink):
    w = len(word) * 4 + 3
    a.rect(x0, y0, x0 + w - 1, y0 + 8, plate)
    a.hline(x0, x0 + w - 1, y0, "wall2")
    a.text(x0 + 2, y0 + 2, word, ink)
    return w


# ------------------------------------------------------------------ houses
def house_small():
    a = Art(64, 64)
    shingles(a, 2, 61, 4, 33, 12)
    chimney(a, 46, 2, 12)
    coursed(a, 3, 60, 35, 63)
    lintel(a, 3, 60, 37)
    door(a, 19, 44, 28, 62)
    round_window(a, 45, 49)
    square_window(a, 6, 43, 8, 8)
    round_corners(a, 2, 61, 4)
    a.outline()
    return a, 1


def house_wide():
    a = Art(80, 64)
    shingles(a, 2, 77, 3, 31, 11)
    for dx in (14, 56):
        a.rect(dx, 12, dx + 9, 22, "wall2")
        a.vline(dx, 12, 22, "wall1")
        square_window(a, dx + 2, 14, 6, 6, box=False)
        a.hline(dx - 1, dx + 10, 11, "slate0")
        a.hline(dx - 1, dx + 10, 10, "slate2")
    chimney(a, 66, 0, 10)
    coursed(a, 3, 76, 33, 63)
    lintel(a, 3, 76, 35)
    door(a, 35, 43, 44, 62)
    square_window(a, 10, 42)
    square_window(a, 58, 42)
    round_window(a, 26, 47, 4)
    round_corners(a, 2, 77, 3)
    a.outline()
    return a, 2


def house_tall():
    a = Art(80, 80)
    shingles(a, 3, 76, 3, 27, 11)
    chimney(a, 12, 1, 11)
    coursed(a, 4, 75, 29, 79)
    lintel(a, 4, 75, 31)
    for x in (12, 32, 52):
        square_window(a, x, 36, 9, 8, box=False)
    a.rect(4, 49, 75, 51, "wood1")
    a.hline(4, 75, 52, "wood0")
    for x in range(6, 75, 4):
        a.vline(x, 46, 49, "wood0")
    a.hline(4, 75, 45, "wood1")
    lintel(a, 4, 75, 56)
    door(a, 51, 61, 60, 78)
    square_window(a, 10, 62, 10, 9)
    round_window(a, 34, 67, 5)
    round_corners(a, 3, 76, 3)
    a.outline()
    return a, 3


# ------------------------------------------------------------------ civic buildings
def center():
    """Healing house: coral tiled roof around a glass dome with the white saltglass cross."""
    a = Art(64, 64)
    shingles(a, 1, 62, 8, 31, 14, k=("coral0", "coral1", "coral2", "coral3"))
    for y in range(1, 24):                                       # dome
        for x in range(18, 46):
            dd = ((x - 31.5) / 14) ** 2 + ((y - 23) / 22) ** 2
            if dd <= 1:
                a.px(x, y, "glass1" if (x - 18) < 9 and y < 14 else "glass0" if dd > 0.7 else "glass1")
                if abs(x - 31.5) < 1 or y % 6 == 0:
                    a.px(x, y, "wall2")
    a.rect(27, 8, 36, 18, "wall2")                                # cross plate
    a.rect(30, 9, 33, 17, "coral1")
    a.rect(28, 11, 35, 14, "coral1")
    coursed(a, 2, 61, 33, 63, k=("wall2", "wall1", "wall0"))
    a.hline(2, 61, 35, "coral1")
    a.hline(2, 61, 36, "coral0")
    glass_door(a, 18, 46, 29, 62, "coral0")
    w = sign(a, 36, 39, "PC", "coral1", "wall2")
    square_window(a, 37, 50, 18, 8, box=False, frame="coral0", bar="wall2")
    a.vline(1, 31, 33, "coral0")
    round_corners(a, 1, 62, 8)
    a.outline()
    return a, 1


def mart():
    """Salt-market shop: indigo striped awning over a goods window, flat parapet roof."""
    a = Art(64, 64)
    a.rect(2, 6, 61, 26, "stone")                                 # flat roof with parapet
    for y in range(8, 26):
        for x in range(3, 61):
            if (x + (y // 4 % 2) * 4) % 8 == 0 or y % 4 == 3:
                a.px(x, y, "wall0")
    a.hline(2, 61, 6, "wall2")
    a.hline(2, 61, 7, "wall1")
    a.rect(44, 10, 55, 18, "ind0")                                # rooftop water tank
    a.hline(44, 55, 10, "ind2")
    a.hline(44, 55, 14, "ind1")
    coursed(a, 2, 61, 27, 63)
    w = sign(a, 22, 29, "MART", "ind1", "wall2")
    for y in range(39, 45):                                       # striped awning
        for x in range(2, 62):
            a.px(x, y, "ind1" if (x // 4) % 2 else "wall2")
    for x in range(2, 62, 4):
        a.px(x + 1, 45, "ind0")
        a.px(x + 2, 45, "ind0")
    a.hline(2, 61, 38, "ind0")
    glass_door(a, 18, 48, 29, 62, "ind0")
    a.rect(35, 48, 58, 58, "ind0")                                # goods window
    a.rect(36, 49, 57, 57, "glass0")
    for i, x in enumerate(range(37, 56, 4)):
        a.rect(x, 53, x + 2, 56, ("red", "brass", "glass1", "wall2", "red")[i % 5])
    a.hline(36, 57, 49, "glass1")
    a.rect(5, 48, 13, 58, "wood1")                                # crates
    a.hline(5, 13, 52, "wood0")
    a.vline(9, 48, 58, "wood0")
    round_corners(a, 2, 61, 6)
    a.outline()
    return a, 1


def gym():
    """Granite hall: pillared front, violet banners, a saltglass crystal over the doors."""
    a = Art(96, 80)
    shingles(a, 2, 93, 6, 27, 6, k=("gran0", "gran1", "wall0", "wall1"), hip=False)
    for x in range(2, 94):                                        # crenellated parapet
        a.px(x, 5, "gran1" if x % 8 < 5 else "ink")
        a.px(x, 4, "gran1" if x % 8 < 5 else "ink")
    for y in range(6, 28):                                        # pediment crystal over the door
        half = (y - 6) // 2
        for x in range(56 - half, 56 + half):
            if abs(x - 55.5) < half:
                a.px(x, y, "glass1" if x < 56 else "glass0")
    a.vline(56, 6, 27, "wall2")
    coursed(a, 3, 92, 29, 79, k=("wall1", "wall0", "gran0"))
    a.rect(3, 29, 92, 33, "gran1")                                # architrave
    a.hline(3, 92, 29, "wall1")
    a.hline(3, 92, 33, "gran0")
    for x in (4, 20, 74, 86):                                     # pillars
        a.rect(x, 34, x + 7, 76, "wall2")
        a.vline(x, 34, 76, "wall1")
        a.vline(x + 6, 34, 76, "wall0")
        a.vline(x + 7, 34, 76, "gran0")
        a.rect(x - 1, 34, x + 8, 36, "wall1")
        a.rect(x - 1, 74, x + 8, 76, "wall0")
    for x in (32, 64):                                            # banners
        a.rect(x, 36, x + 7, 58, "vio1")
        a.vline(x + 7, 36, 58, "vio0")
        a.hline(x, x + 7, 36, "brass")
        for k in range(4):
            a.px(x + 3, 42 + k * 3, "brass")
            a.px(x + 4, 42 + k * 3, "brass")
        a.px(x, 59, "vio0")
        a.px(x + 7, 59, "vio0")
        a.px(x + 3, 60, "vio1")
    door(a, 51, 61, 60, 78, k=("gran0", "vio0"), jamb="gran1")
    sign(a, 49, 37, "GYM", "gran0", "brass")
    a.outline()
    return a, 3


def lab():
    """Field research station: flat green roof garden, solar array, teal panel walls, wide windows."""
    a = Art(112, 80)
    a.rect(2, 8, 109, 28, "teal0")                                # roof deck
    for y in range(10, 27):
        for x in range(4, 108):
            a.px(x, y, "leaf0" if (x // 4 + y // 4) % 3 else "leaf1")
    for x0 in (8, 30):                                            # solar panels
        a.rect(x0, 11, x0 + 17, 21, "glass0")
        for x in range(x0, x0 + 18, 6):
            a.vline(x, 11, 21, "glass1")
        a.hline(x0, x0 + 17, 16, "glass1")
    a.vline(92, 0, 14, "stone")                                   # mast + dish
    a.rect(86, 2, 98, 5, "wall2")
    a.hline(87, 97, 1, "wall1")
    a.px(92, 0, "red")
    a.hline(2, 109, 8, "teal1")
    a.hline(2, 109, 28, "ink")
    coursed(a, 3, 108, 29, 79, k=("wall2", "wall1", "wall0"))
    for x in range(3, 109, 16):                                   # teal panel seams
        a.vline(x, 30, 76, "teal1")
    a.rect(3, 30, 108, 33, "teal0")
    a.hline(3, 108, 30, "teal1")
    for x0 in (8, 26, 84):                                        # ribbon windows
        a.rect(x0 - 1, 40, x0 + 14, 52, "teal0")
        a.rect(x0, 41, x0 + 13, 51, "glass0")
        a.rect(x0 + 1, 42, x0 + 6, 46, "glass1")
        a.vline(x0 + 7, 41, 51, "teal0")
    door_x = 4 * 16 + 3
    glass_door(a, door_x, 61, door_x + 9, 78, "teal0")
    sign(a, 44, 36, "LAB", "teal0", "wall2")
    a.rect(44, 68, 61, 76, "wood1")                               # planter box
    a.hline(44, 61, 68, "wood0")
    for x in range(45, 61, 3):
        a.rect(x, 63, x + 1, 67, "leaf1")
        a.px(x, 62, "leaf0")
    a.outline()
    return a, 4


BUILDINGS = {"house_small": house_small, "house_wide": house_wide, "house_tall": house_tall,
             "center": center, "mart": mart, "gym": gym, "lab": lab}


def pack(sizes):
    """Shelf-pack buildings (w x h metatiles) into an 8-wide sheet. Returns origins."""
    free, origins = [], {}
    rows = 0
    for name, (w, h) in sorted(sizes.items(), key=lambda kv: (-kv[1][1], -kv[1][0])):
        for k, (x, y, sw, sh) in enumerate(free):
            if w <= sw and h <= sh:
                origins[name] = (x, y)
                free[k] = (x + w, y, sw - w, sh)
                break
        else:
            origins[name] = (0, rows)
            free.append((w, rows, 8 - w, h))
            rows += h
    return origins, rows


def main():
    os.makedirs(OUT, exist_ok=True)
    drawn, sizes = {}, {}
    for name, fn in BUILDINGS.items():
        a, dcol = fn()
        assert a.w % 16 == 0 and a.h % 16 == 0
        n = len(a.colours())
        assert n <= 15, f"{name} uses {n} colours"
        drawn[name] = (a, dcol)
        sizes[name] = (a.w // 16, a.h // 16)
    origins, rows = pack(sizes)
    sheet = Image.new("RGBA", (128, rows * 16), (0, 0, 0, 0))
    cells = {}
    for name, (a, dcol) in drawn.items():
        ox, oy = origins[name]
        sheet.paste(a.im, (ox * 16, oy * 16))
        w, h = sizes[name]
        cells[name] = {"origin": [ox, oy], "w": w, "h": h, "door": [dcol, h - 1]}
    sheet.save(os.path.join(OUT, "middle.png"))
    json.dump({"cells": cells, "protected": [list(C[k]) for k in PROTECTED]},
              open(os.path.join(OUT, "cells.json"), "w"), indent=1)
    pv = Image.new("RGBA", (560, 200), (115, 197, 164, 255))
    x, y = 8, 8
    for name, (a, _) in drawn.items():
        if x + a.w > 552:
            x, y = 8, y + 96
        pv.alpha_composite(a.im, (x, y + 88 - a.h))
        x += a.w + 8
    pv.resize((pv.width * 2, pv.height * 2), Image.NEAREST).save(os.path.join(OUT, "preview.png"))
    print("buildings", {k: sizes[k] for k in sizes}, "sheet rows", rows)


if __name__ == "__main__":
    main()
