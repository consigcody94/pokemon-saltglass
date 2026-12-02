#!/usr/bin/env python3
"""Original Osterra interior art (no Emerald shapes), drawn as 16 px cells for Porytiles.

BASES are 16x16 backgrounds (floors, walls). PIECES are furniture drawn on a transparent background,
`w` x `h` cells, each declaring which base sits under it ('wall' rows or 'floor'). The interior builder
(tools/saltglass_mapgen/interiors.py) turns every (base, piece cell, behaviour) into one metatile.

Style: salt-country homes. Whitewashed plaster with timber, warm plank floors, brine-glass windows,
woven rugs. Centers are coral and cream with a saltglass healing basin; Marts are indigo and cream.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from os_buildings import Art  # noqa: E402
import os_buildings as OB  # noqa: E402

C = OB.C
C.update({
    "plank0": (110, 74, 50), "plank1": (150, 104, 68), "plank2": (182, 136, 92),
    "plas0": (190, 178, 160), "plas1": (224, 214, 196), "plas2": (244, 238, 224),
    "beam0": (78, 52, 38), "beam1": (118, 80, 54),
    "tile0": (196, 192, 182), "tile1": (226, 222, 212), "tile2": (246, 244, 238),
    "rug0": (122, 50, 46), "rug1": (176, 82, 66), "rug2": (224, 176, 112),
    "cloth0": (54, 84, 120), "cloth1": (96, 136, 176), "cloth2": (226, 232, 238),
    "pot": (160, 96, 64), "fire0": (220, 110, 50), "fire1": (250, 210, 110),
})


def art(w, h):
    return Art(16 * w, 16 * h)


# ------------------------------------------------------------------ bases (16x16, tileable)
def b_wall_top():
    a = art(1, 1)
    a.rect(0, 0, 15, 15, "plas1")
    a.rect(0, 0, 15, 5, "beam0")
    a.hline(0, 15, 5, "beam1")
    a.hline(0, 15, 6, "plas0")
    for x in (3, 11):
        a.px(x, 2, "beam1")
    return a


def b_wall_face():
    a = art(1, 1)
    a.rect(0, 0, 15, 15, "plas2")
    for y in (4, 9):
        for x in range(0, 16):
            if (x + y) % 7 == 0:
                a.px(x, y, "plas1")
    a.vline(0, 0, 15, "beam1")
    a.vline(15, 0, 15, "plas1")
    a.rect(0, 13, 15, 15, "beam1")
    a.hline(0, 15, 13, "beam0")
    return a


def b_floor():
    a = art(1, 1)
    a.rect(0, 0, 15, 15, "plank1")
    for y in (3, 7, 11, 15):
        a.hline(0, 15, y, "plank0")
    for y, x in ((1, 5), (5, 12), (9, 2), (13, 9)):
        a.vline(x, y - 1, y + 1, "plank0")
    for y in (0, 4, 8, 12):
        a.hline(1, 14, y, "plank2") if y % 8 == 0 else None
    return a


def b_floor_base():
    a = b_floor()
    a.rect(0, 0, 15, 2, "plank0")
    a.hline(0, 15, 3, "beam0")
    return a


def b_floor_shadow():
    a = b_floor()
    a.rect(0, 0, 2, 15, "plank0")
    return a


def b_tile():
    a = art(1, 1)
    a.rect(0, 0, 15, 15, "tile1")
    a.hline(0, 15, 0, "tile0")
    a.vline(0, 0, 15, "tile0")
    a.hline(0, 15, 8, "tile0")
    a.vline(8, 0, 15, "tile0")
    for x, y in ((2, 2), (10, 2), (2, 10), (10, 10)):
        a.px(x, y, "tile2")
        a.px(x + 1, y, "tile2")
    return a


def b_tile_base():
    a = b_tile()
    a.rect(0, 0, 15, 2, "tile0")
    a.hline(0, 15, 3, "beam0")
    return a


def b_void():
    a = art(1, 1)
    a.rect(0, 0, 15, 15, "ink")
    return a


BASES = {"void": b_void, "wall_top": b_wall_top, "wall_face": b_wall_face, "floor": b_floor, "floor_base": b_floor_base,
         "floor_shadow": b_floor_shadow, "tile": b_tile, "tile_base": b_tile_base}


# ------------------------------------------------------------------ house pieces
def p_window():                         # 1x2 on the wall
    a = art(1, 2)
    a.rect(2, 7, 13, 26, "beam0")
    a.rect(3, 8, 12, 25, "glass0")
    a.rect(4, 9, 7, 16, "glass1")
    a.vline(8, 8, 25, "beam1")
    a.hline(3, 12, 17, "beam1")
    a.rect(1, 5, 4, 27, "cloth1")
    a.rect(11, 5, 14, 27, "cloth1")
    a.vline(4, 5, 27, "cloth0")
    a.vline(11, 5, 27, "cloth0")
    a.hline(0, 15, 4, "beam0")
    return a


def p_bookshelf():                      # 2x2 on the wall
    a = art(2, 2)
    a.rect(1, 2, 30, 31, "beam0")
    a.rect(2, 3, 29, 30, "beam1")
    cols = ("rug1", "cloth1", "leaf1", "brass", "cloth0", "rug0", "plas2")
    for row, y in enumerate((5, 14, 23)):
        a.hline(2, 29, y + 7, "beam0")
        x = 3
        k = row
        while x < 28:
            wbk = 2 + (k % 2)
            a.rect(x, y, x + wbk - 1, y + 6, cols[k % len(cols)])
            a.vline(x, y, y + 6, "ink")
            x += wbk + 1
            k += 3
    return a


def p_dresser():                        # 2x2 on the wall: drawers and a round mirror
    a = art(2, 2)
    a.rect(3, 15, 28, 31, "beam1")
    a.hline(3, 28, 15, "plank2")
    for y in (19, 25):
        a.hline(4, 27, y, "beam0")
        a.px(10, y + 2, "brass")
        a.px(21, y + 2, "brass")
    for y in range(2, 14):
        for x in range(8, 24):
            if (x - 15.5) ** 2 / 64 + (y - 8) ** 2 / 36 <= 1:
                a.px(x, y, "glass1" if x < 15 else "glass0")
    a.outline()
    return a


def p_kitchen():                        # 3x2 on the wall: counter, sink, stove with a kettle
    a = art(3, 2)
    a.rect(0, 14, 47, 31, "beam1")
    a.rect(0, 14, 47, 16, "tile2")
    a.hline(0, 47, 17, "beam0")
    for x in (2, 16, 32):
        a.rect(x, 20, x + 11, 29, "plank1")
        a.vline(x + 6, 20, 29, "beam0")
    a.rect(18, 9, 29, 15, "glass0")           # sink tap / window over sink
    a.rect(19, 10, 28, 13, "glass1")
    a.rect(33, 6, 45, 15, "stone")            # stove
    a.rect(34, 4, 44, 6, "ink")
    a.rect(37, 10, 41, 13, "fire0")
    a.rect(38, 11, 40, 12, "fire1")
    a.rect(4, 6, 11, 13, "brass")             # kettle on the shelf
    a.rect(5, 4, 10, 5, "ink")
    return a


def p_fireplace():                      # 2x2 on the wall
    a = art(2, 2)
    a.rect(2, 4, 29, 31, "stone")
    for y in range(6, 30, 4):
        for x in range(3, 29):
            if (x + (y // 4 % 2) * 4) % 8 == 0:
                a.px(x, y, "wall0")
        a.hline(3, 28, y + 3, "wall0")
    a.rect(0, 2, 31, 5, "beam1")
    a.hline(0, 31, 2, "plank2")
    a.rect(9, 16, 22, 31, "ink")
    a.rect(11, 22, 20, 30, "fire0")
    a.rect(13, 24, 18, 29, "fire1")
    return a


def p_clock():                          # 1x2 on the wall
    a = art(1, 2)
    a.rect(4, 3, 11, 29, "beam1")
    a.vline(4, 3, 29, "beam0")
    for y in range(5, 13):
        for x in range(5, 11):
            if (x - 7.5) ** 2 + (y - 8.5) ** 2 <= 9:
                a.px(x, y, "plas2")
    a.vline(8, 6, 9, "ink")
    a.hline(8, 9, 9, "ink")
    a.rect(6, 17, 9, 26, "glass0")
    a.vline(8, 17, 24, "brass")
    a.rect(7, 24, 9, 26, "brass")
    return a


def p_bed():                            # 2x2 on the floor
    a = art(2, 2)
    a.rect(1, 1, 30, 30, "beam1")
    a.rect(1, 1, 30, 4, "beam0")
    a.rect(3, 5, 28, 29, "cloth2")
    a.rect(5, 6, 26, 11, "plas2")
    a.rect(3, 13, 28, 29, "cloth1")
    for y in (17, 22, 27):
        a.hline(3, 28, y, "cloth0")
    a.outline()
    return a


def p_table():                          # 2x2 on the floor with a bowl of salt-fruit
    a = art(2, 2)
    a.rect(2, 6, 29, 22, "plank2")
    a.hline(2, 29, 6, "plas2")
    a.rect(2, 23, 29, 25, "beam1")
    a.rect(4, 26, 6, 31, "beam0")
    a.rect(25, 26, 27, 31, "beam0")
    a.rect(12, 9, 19, 15, "cloth2")
    a.px(14, 10, "rug1")
    a.px(16, 11, "fire1")
    a.px(15, 12, "leaf1")
    a.outline()
    return a


def p_chair():                          # 1x1 on the floor
    a = art(1, 1)
    a.rect(3, 1, 12, 6, "beam1")
    a.rect(3, 7, 12, 10, "plank2")
    a.rect(3, 11, 4, 15, "beam0")
    a.rect(11, 11, 12, 15, "beam0")
    a.outline()
    return a


def p_rug():                            # 3x2 walkable woven rug
    a = art(3, 2)
    a.rect(2, 3, 45, 28, "rug1")
    a.rect(2, 3, 45, 4, "rug0")
    a.rect(2, 27, 45, 28, "rug0")
    for x in range(6, 42, 6):
        for y in range(8, 24, 6):
            a.px(x, y, "rug2")
            a.px(x + 1, y + 1, "rug2")
            a.px(x - 1, y + 1, "rug2")
            a.px(x, y + 2, "rug2")
    for x in range(2, 46, 2):
        a.px(x, 2, "rug2")
        a.px(x, 29, "rug2")
    return a


def p_plant():                          # 1x1 potted brine fern
    a = art(1, 1)
    a.rect(4, 10, 11, 15, "pot")
    a.hline(4, 11, 10, "rug2")
    for x, y in ((7, 2), (4, 4), (10, 4), (3, 7), (12, 7), (6, 6), (9, 6), (7, 8)):
        a.rect(x, y, x + 1, y + 2, "leaf1" if x < 8 else "leaf0")
    a.outline()
    return a


def p_crate():                          # 1x1
    a = art(1, 1)
    a.rect(2, 3, 13, 14, "plank1")
    a.rect(2, 3, 13, 4, "plank2")
    a.vline(7, 3, 14, "beam0")
    a.hline(2, 13, 9, "beam0")
    a.outline()
    return a


def p_mat():                            # 2x1 exit mat
    a = art(2, 1)
    a.rect(3, 4, 28, 13, "rug0")
    a.rect(5, 6, 26, 11, "rug1")
    for x in range(7, 26, 4):
        a.px(x, 8, "rug2")
        a.px(x + 1, 9, "rug2")
    return a


# ------------------------------------------------------------------ Center pieces (coral)
def p_c_plant():                        # 1x2 tall plant against the wall
    a = art(1, 2)
    a.rect(3, 22, 12, 31, "coral0")
    a.hline(3, 12, 22, "coral2")
    for x, y in ((7, 4), (3, 8), (11, 8), (2, 13), (12, 13), (5, 11), (9, 11), (7, 16), (4, 18), (10, 18)):
        a.rect(x, y, x + 1, y + 3, "leaf1" if x < 8 else "leaf0")
    a.outline()
    return a


def p_c_shelf():                        # 2x2 potion shelf on the wall
    a = art(2, 2)
    a.rect(1, 4, 30, 31, "plas2")
    a.rect(1, 4, 30, 6, "coral1")
    for y in (8, 17, 26):
        a.hline(2, 29, y + 5, "coral0")
        for x in range(4, 28, 5):
            a.rect(x, y, x + 2, y + 4, ("glass1", "coral2", "leaf1", "brass")[(x // 5 + y) % 4])
            a.px(x + 1, y - 1, "ink")
    a.outline()
    return a


def p_c_machine():                      # 2x3 saltglass healing basin
    a = art(2, 3)
    a.rect(2, 20, 29, 47, "plas2")
    a.rect(2, 20, 29, 23, "coral1")
    a.hline(2, 29, 47, "coral0")
    for y in range(4, 32):                    # crystal dome
        for x in range(4, 28):
            d = ((x - 15.5) / 12) ** 2 + ((y - 30) / 26) ** 2
            if d <= 1:
                a.px(x, y, "glass1" if x < 15 and y < 20 else "glass0" if d > 0.7 else "glass1")
    for k in range(3):                        # six ball cradles
        for j in range(2):
            cx, cy = 9 + k * 7, 34 + j * 6
            a.rect(cx - 2, cy - 2, cx + 2, cy + 2, "coral0")
            a.rect(cx - 1, cy - 1, cx + 1, cy + 1, "plas1")
    a.outline()
    return a


def p_c_emblem():                       # 1x2 wall emblem: white saltglass cross on coral
    a = art(1, 2)
    a.rect(2, 6, 13, 21, "coral1")
    a.rect(3, 7, 12, 20, "coral2")
    a.rect(6, 8, 9, 19, "plas2")
    a.rect(4, 11, 11, 15, "plas2")
    a.outline()
    return a


def p_c_pc():                           # 1x2 storage terminal
    a = art(1, 2)
    a.rect(2, 8, 13, 31, "plas1")
    a.rect(2, 8, 13, 9, "coral1")
    a.rect(3, 11, 12, 19, "glass0")
    a.rect(4, 12, 8, 15, "glass1")
    a.rect(3, 22, 12, 24, "stone")
    for x in range(4, 12, 2):
        a.px(x, 23, "plas2")
    a.outline()
    return a


def p_c_map():                          # 2x2 region map of Osterra on the wall
    a = art(2, 2)
    a.rect(1, 3, 30, 26, "beam1")
    a.rect(2, 4, 29, 25, "glass1")
    for y in range(6, 24):
        for x in range(5, 27):
            if ((x - 15) / 10) ** 2 + ((y - 15) / 8) ** 2 <= 1 and (x * 3 + y * 5) % 11:
                a.px(x, y, "leaf1" if y > 12 else "plas2")
    for x, y in ((9, 10), (18, 14), (22, 19), (13, 20)):
        a.px(x, y, "coral1")
    a.outline()
    return a


def p_c_desk():                         # 1x1 back counter with papers
    a = art(1, 1)
    a.rect(0, 2, 15, 15, "plas1")
    a.hline(0, 15, 2, "coral2")
    a.rect(4, 5, 10, 9, "plas2")
    a.hline(5, 9, 7, "stone")
    return a


def p_c_counter(kind):                  # 1x1 front counter: l, m, r
    a = art(1, 1)
    a.rect(0, 0, 15, 15, "plas2")
    a.rect(0, 0, 15, 4, "coral2")
    a.hline(0, 15, 0, "coral3")
    a.hline(0, 15, 5, "coral0")
    a.rect(0, 13, 15, 15, "coral1")
    if kind == "l":
        a.vline(0, 0, 15, "coral0")
    if kind == "r":
        a.vline(15, 0, 15, "coral0")
    return a


def p_c_mosaic():                       # 4x4 walkable saltglass star in the floor
    a = art(4, 4)
    for y in range(64):
        for x in range(64):
            dx, dy = abs(x - 31.5), abs(y - 31.5)
            if dx + dy < 28 and (dx < 4 or dy < 4 or abs(dx - dy) < 3):
                a.px(x, y, "coral2" if dx + dy > 20 else "glass1")
    return a


def p_c_stairs(up=True):                # 2x3 stairs to the other floor
    a = art(2, 3)
    a.rect(0, 0, 31, 47, "stone")
    for k in range(10):
        y = 4 + k * 4
        a.hline(2, 29, y, "plas2" if up else "wall0")
        a.hline(2, 29, y + 1, "wall1")
        a.hline(2, 29, y + 3, "wall0")
    a.vline(1, 0, 47, "coral1")
    a.vline(30, 0, 47, "coral1")
    a.outline()
    return a


def p_c_stool():                        # 1x1 walkable cushion
    a = art(1, 1)
    for y in range(4, 13):
        for x in range(3, 13):
            if ((x - 7.5) / 5) ** 2 + ((y - 8) / 4.5) ** 2 <= 1:
                a.px(x, y, "coral2" if y < 8 else "coral1")
    a.outline()
    return a


def p_c_table():                        # 2x2 low glass table
    a = art(2, 2)
    a.rect(3, 6, 28, 23, "glass1")
    a.rect(4, 7, 14, 13, "plas2")
    a.rect(3, 24, 28, 26, "coral0")
    a.rect(5, 27, 7, 31, "stone")
    a.rect(24, 27, 26, 31, "stone")
    a.outline()
    return a


def p_c_door():                         # 1x2 arched doorway on the 2F wall
    a = art(1, 2)
    a.rect(1, 6, 14, 31, "coral0")
    a.rect(3, 9, 12, 31, "ink")
    a.rect(4, 11, 11, 31, "cloth0")
    a.hline(3, 12, 8, "coral2")
    return a


def p_c_pillar():                       # 1x3 stone column
    a = art(1, 3)
    a.rect(2, 0, 13, 47, "plas2")
    a.vline(2, 0, 47, "plas1")
    a.vline(13, 0, 47, "plas0")
    a.rect(1, 0, 14, 3, "coral1")
    a.rect(1, 44, 14, 47, "coral1")
    return a


def p_c_board():                        # 1x1 results board / link console
    a = art(1, 1)
    a.rect(2, 2, 13, 13, "stone")
    a.rect(3, 3, 12, 9, "glass0")
    for y in (4, 6, 8):
        a.hline(4, 10, y, "glass1")
    a.rect(6, 13, 9, 15, "stone")
    return a


# ------------------------------------------------------------------ Mart pieces (indigo)
def p_m_wallshelf(w=7):                 # w x 2 goods shelves on the back wall
    a = art(w, 2)
    a.rect(0, 2, 16 * w - 1, 31, "beam1")
    for y in (5, 15, 24):
        a.hline(1, 16 * w - 2, y + 6, "beam0")
        for x in range(3, 16 * w - 4, 5):
            a.rect(x, y, x + 3, y + 5, ("ind1", "rug1", "glass1", "brass", "leaf1", "cloth2")[(x // 5 + y) % 6])
    a.hline(0, 16 * w - 1, 2, "ind1")
    return a


def p_m_counter(kind):                  # 1x1 counter: v (vertical), h, c (corner)
    a = art(1, 1)
    a.rect(0, 0, 15, 15, "plas2")
    a.rect(0, 0, 15, 3, "ind1")
    a.hline(0, 15, 4, "ind0")
    a.rect(0, 12, 15, 15, "ind1")
    if kind == "v":
        a.rect(4, 6, 11, 10, "brass")         # till
        a.px(6, 7, "ink")
    return a


def p_m_shelf(w=2):                     # w x 3 freestanding goods shelf
    a = art(w, 3)
    a.rect(1, 2, 16 * w - 2, 46, "beam1")
    for y in (6, 18, 30):
        a.hline(2, 16 * w - 3, y + 8, "beam0")
        for x in range(3, 16 * w - 4, 4):
            a.rect(x, y, x + 2, y + 7, ("ind1", "rug1", "glass1", "brass", "leaf1")[(x // 4 + y) % 5])
    a.outline()
    return a


def p_m_clock():
    return p_clock()


def auto_piece(style, bw, bh):
    """Furniture drawn to fit a vanilla room's solid block of bw x bh cells."""
    W, H = 16 * bw, 16 * bh
    a = art(bw, bh)
    if style == "partition":                  # cabin block / inner wall: plaster with timber and a lit top
        a.rect(0, 0, W - 1, H - 1, "plas2")
        a.rect(0, 0, W - 1, 5, "beam0")
        a.hline(0, W - 1, 5, "beam1")
        for x in range(0, W, 32):
            a.vline(x, 6, H - 1, "beam1")
        a.rect(0, H - 3, W - 1, H - 1, "beam1")
    elif style == "door":
        a.rect(2, 1, 13, 15, "beam0")
        a.rect(4, 3, 11, 15, "plank1")
        a.vline(7, 3, 15, "plank0")
        a.px(10, 9, "brass")
    elif style == "console":                  # lab console / terminal bank
        a.rect(1, 2, W - 2, H - 2, "stone")
        a.rect(1, 2, W - 2, 4, "teal1")
        for x in range(4, W - 8, 10):
            a.rect(x, 7, x + 7, min(H - 5, 15), "glass0")
            a.rect(x + 1, 8, x + 3, 10, "glass1")
        a.outline()
    elif style == "cabinet":                  # tall shelf with jars and books
        a.rect(1, 1, W - 2, H - 2, "beam1")
        for y in range(4, H - 4, 10):
            a.hline(2, W - 3, y + 7, "beam0")
            for x in range(3, W - 5, 5):
                a.rect(x, y, x + 3, y + 6, ("glass1", "rug1", "brass", "leaf1", "cloth1")[(x // 5 + y // 10) % 5])
        a.outline()
    elif style == "pot":
        return p_plant()
    else:                                     # desk / table / counter sized to the block
        a.rect(1, 3, W - 2, H - 4, "plank2")
        a.hline(1, W - 2, 3, "plas2")
        a.rect(1, H - 4, W - 2, H - 2, "beam1")
        for x in range(6, W - 6, 14):
            a.rect(x, 6, x + 6, 10, "plas2")
            a.hline(x + 1, x + 5, 8, "stone")
        a.outline()
    return a


PIECES = {  # name: (draw, base under it: 'wall' or 'floor' or 'tile')
    "window": (p_window, "wall"), "bookshelf": (p_bookshelf, "wall"), "dresser": (p_dresser, "wall"),
    "kitchen": (p_kitchen, "wall"), "fireplace": (p_fireplace, "wall"), "clock": (p_clock, "wall"),
    "bed": (p_bed, "floor"), "table": (p_table, "floor"), "chair": (p_chair, "floor"), "rug": (p_rug, "floor"),
    "plant": (p_plant, "floor"), "crate": (p_crate, "floor"), "mat": (p_mat, "floor"),
    "c_plant": (p_c_plant, "wall"), "c_shelf": (p_c_shelf, "wall"), "c_machine": (p_c_machine, "wall"),
    "c_emblem": (p_c_emblem, "wall"), "c_pc": (p_c_pc, "wall"), "c_map": (p_c_map, "wall"),
    "c_desk": (p_c_desk, "tile"), "c_counter_l": (lambda: p_c_counter("l"), "tile"),
    "c_counter_m": (lambda: p_c_counter("m"), "tile"), "c_counter_r": (lambda: p_c_counter("r"), "tile"),
    "c_mosaic": (p_c_mosaic, "tile"), "c_stairs_up": (lambda: p_c_stairs(True), "tile"),
    "c_stairs_down": (lambda: p_c_stairs(False), "tile"), "c_stool": (p_c_stool, "tile"),
    "c_table": (p_c_table, "tile"), "c_door": (p_c_door, "wall"), "c_pillar": (p_c_pillar, "wall"),
    "c_board": (p_c_board, "tile"), "c_mat": (p_mat, "tile"), "c_potplant": (p_plant, "tile"),
    "m_wallshelf": (p_m_wallshelf, "wall"), "m_counter_v": (lambda: p_m_counter("v"), "tile"),
    "m_counter_h": (lambda: p_m_counter("h"), "tile"), "m_counter_c": (lambda: p_m_counter("c"), "tile"),
    "m_shelf": (p_m_shelf, "tile"), "m_shelf1": (lambda: p_m_shelf(1), "tile"), "m_clock": (p_m_clock, "wall"),
    "m_plant": (p_plant, "tile"), "m_mat": (p_mat, "tile"),
}


def preview(path):
    from PIL import Image
    ims = [(n, f()) for n, (f, _b) in PIECES.items()]
    W = 560
    sheet = Image.new("RGBA", (W, 400), (200, 190, 170, 255))
    x, y, rowh = 4, 4, 0
    for n, a in ims:
        if x + a.w > W - 4:
            x, y, rowh = 4, y + rowh + 6, 0
        sheet.alpha_composite(a.im, (x, y))
        x += a.w + 6
        rowh = max(rowh, a.h)
    sheet.resize((W * 2, 800), Image.NEAREST).save(path)


if __name__ == "__main__":
    preview(sys.argv[1] if len(sys.argv) > 1 else "/tmp/os_interiors.png")
