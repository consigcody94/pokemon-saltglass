#!/usr/bin/env python3
"""Hand-placed pixel art for Osterra's vehicles (all 64x64 overworld objects sharing the sg_train palette):

  sg_train_loco / sg_train_coach / sg_train_car   salt-line steam train (bow to the left, wheels on the rail row)
  sg_ferry                                          Talclock salt ferry
  sg_yacht                                          white motor yacht
  sg_cruise_bow / sg_cruise_stern                   two-object cruise liner (place stern 4 tiles right of bow)

Shading is a fixed light from the top-left: top edges take the light ramp step, bottom edges the dark one,
everything gets a 1 px dark outline. Overwrites the train/ferry PNGs from train.py and registers the new
objects. Idempotent: python3 tools/art/vehicles.py [preview.png]"""
import os
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(__file__))
import train as T  # noqa: E402

K, BLACK, DK, MID, LT, LT2, WHITE, RED, RED2, ORG, YEL, TEAL, TEAL2, SALT, BRN, BRN2 = range(16)


class Pix:
    def __init__(self):
        self.im = Image.new("P", (64, 64), K)
        self.p = self.im.load()

    def set(self, x, y, c):
        if 0 <= x < 64 and 0 <= y < 64:
            self.p[x, y] = c

    def get(self, x, y):
        return self.p[x, y] if 0 <= x < 64 and 0 <= y < 64 else K

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.set(x, y, c)

    def hline(self, x0, x1, y, c):
        self.rect(x0, y, x1, y, c)

    def vline(self, x, y0, y1, c):
        self.rect(x, y0, x, y1, c)

    def box(self, x0, y0, x1, y1, mid, light, dark, outline=BLACK):
        """Filled box with a lit top row, shaded bottom row and an outline."""
        self.rect(x0, y0, x1, y1, outline)
        self.rect(x0 + 1, y0 + 1, x1 - 1, y1 - 1, mid)
        self.hline(x0 + 1, x1 - 1, y0 + 1, light)
        self.hline(x0 + 1, x1 - 1, y1 - 1, dark)

    def disc(self, cx, cy, r, c):
        for y in range(cy - r, cy + r + 1):
            for x in range(cx - r, cx + r + 1):
                if (x - cx) ** 2 + (y - cy) ** 2 <= r * r + r * 0.6:
                    self.set(x, y, c)

    def outline(self, c=BLACK):
        """1 px outline around every opaque pixel (only onto transparent ones)."""
        add = []
        for y in range(64):
            for x in range(64):
                if self.p[x, y] == K and any(self.get(x + dx, y + dy) not in (K,) and self.get(x + dx, y + dy) != c
                                             for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                    add.append((x, y))
        for x, y in add:
            self.p[x, y] = c

    def poly_rows(self, rows, c):
        """rows: {y: (x0, x1)} spans."""
        for y, (x0, x1) in rows.items():
            self.hline(x0, x1, y, c)


# ------------------------------------------------------------------ train
RAIL_Y = 56          # wheel centres sit on the same row as before so the cars still meet the track


def wheel(g, cx, cy, r, spokes=True):
    g.disc(cx, cy, r, BLACK)
    g.disc(cx, cy, r - 1, MID)
    g.disc(cx, cy, r - 2, DK)
    if spokes and r >= 5:
        for dx, dy in ((1, 0), (0, 1), (1, 1), (1, -1)):
            for k in range(1, r - 1):
                g.set(cx + dx * k, cy + dy * k, MID)
                g.set(cx - dx * k, cy - dy * k, MID)
    g.set(cx, cy, LT2)
    g.set(cx - r + 1, cy - 2, LT)        # rim glint top-left
    g.set(cx - 2, cy - r + 1, LT)


def steam(g, x, y):
    for cx, cy, r, c in ((x, y, 6, LT), (x + 5, y - 6, 5, LT2), (x + 11, y - 10, 4, WHITE), (x - 4, y - 3, 4, LT2)):
        g.disc(cx, cy, r, c)
    for cx, cy, r in ((x - 1, y - 2, 3), (x + 4, y - 8, 2), (x + 10, y - 12, 2)):
        g.disc(cx, cy, r, WHITE)


def loco():
    g = Pix()
    # running board and buffer beam
    g.box(0, 47, 63, 51, DK, MID, BLACK)
    g.box(0, 44, 5, 51, RED2, ORG, RED)                       # red buffer beam
    g.rect(1, 46, 2, 47, YEL)                                  # buffer face
    # cowcatcher
    for i in range(6):
        g.hline(0, 6 - i, 52 + i, DK if i % 2 else MID)
    # boiler: 3-tone cylinder
    g.rect(6, 28, 41, 46, BLACK)
    g.rect(7, 29, 40, 45, TEAL)
    g.hline(7, 40, 29, SALT); g.hline(7, 40, 30, TEAL2); g.hline(7, 40, 31, TEAL2)
    g.hline(7, 40, 44, DK); g.hline(7, 40, 45, BLACK)
    for x in (16, 26, 36):                                     # brass boiler bands
        g.vline(x, 29, 45, ORG); g.vline(x + 1, 29, 45, YEL); g.set(x + 1, 29, WHITE)
    # smokebox front, darker, with door and headlamp
    g.rect(6, 28, 12, 46, BLACK)
    g.rect(7, 29, 11, 45, DK); g.hline(7, 11, 29, MID)
    g.rect(2, 30, 6, 35, BLACK); g.rect(3, 31, 5, 34, YEL); g.set(3, 31, WHITE)   # headlamp
    # chimney with flared cap
    g.rect(9, 18, 14, 28, BLACK); g.rect(10, 19, 13, 27, DK); g.vline(10, 19, 27, MID)
    g.rect(7, 15, 16, 18, BLACK); g.hline(8, 15, 16, MID); g.hline(8, 15, 17, DK)
    # steam dome and sand dome (brass)
    for cx in (22, 32):
        g.rect(cx - 3, 23, cx + 3, 28, BLACK)
        g.rect(cx - 2, 24, cx + 2, 28, ORG); g.hline(cx - 2, cx + 2, 24, YEL); g.set(cx - 2, 24, WHITE)
    g.hline(30, 32, 22, BLACK); g.set(31, 21, YEL)              # whistle
    # cab
    g.box(41, 20, 62, 47, RED2, ORG, RED)
    g.vline(41, 20, 47, BLACK)
    g.box(45, 25, 57, 35, TEAL2, SALT, TEAL)                   # window
    g.vline(51, 25, 35, BLACK)
    g.set(46, 26, WHITE); g.set(47, 26, WHITE)
    g.rect(43, 38, 60, 39, RED); g.hline(43, 60, 40, ORG)       # cab panel line
    g.rect(39, 16, 63, 20, BLACK); g.hline(40, 62, 17, MID); g.hline(40, 62, 18, DK)  # roof
    # firebox under cab, coal glow
    g.rect(43, 42, 47, 46, BLACK); g.rect(44, 43, 46, 45, ORG); g.set(45, 44, YEL)
    # wheels: small leading wheel, two big drivers with coupling rod
    wheel(g, 10, RAIL_Y, 4, spokes=False)
    wheel(g, 25, RAIL_Y - 1, 7)
    wheel(g, 43, RAIL_Y - 1, 7)
    wheel(g, 57, RAIL_Y, 4, spokes=False)
    g.hline(23, 45, 54, LT2); g.hline(23, 45, 55, MID)        # coupling rod
    g.rect(22, 53, 24, 56, LT); g.rect(42, 53, 44, 56, LT)
    g.hline(12, 24, 52, MID)                                   # piston rod
    g.rect(8, 49, 15, 53, BLACK); g.rect(9, 50, 14, 52, MID)   # cylinder
    steam(g, 12, 9)
    return g.im


def coach():
    g = Pix()
    # roof: rounded with a highlight
    g.rect(2, 17, 61, 22, BLACK)
    g.rect(1, 19, 62, 22, BLACK)
    g.hline(3, 60, 18, MID); g.hline(2, 61, 19, LT); g.hline(2, 61, 20, MID); g.hline(2, 61, 21, DK)
    for x in (14, 30, 46):                                     # roof vents
        g.rect(x, 15, x + 3, 17, BLACK); g.hline(x + 1, x + 2, 16, LT)
    # body
    g.box(2, 22, 61, 49, TEAL, TEAL2, DK)
    g.hline(3, 60, 23, SALT)
    g.rect(3, 41, 60, 43, SALT); g.hline(3, 60, 41, WHITE); g.hline(3, 60, 43, LT2)   # cream waist band
    g.hline(3, 60, 44, TEAL)
    # windows with passengers
    for i, x0 in enumerate((11, 22, 33, 44)):
        g.rect(x0, 26, x0 + 8, 37, BLACK)
        g.rect(x0 + 1, 27, x0 + 7, 36, YEL)
        g.hline(x0 + 1, x0 + 7, 27, WHITE)
        g.hline(x0 + 1, x0 + 7, 36, ORG)
        if i in (0, 2, 3):                                     # silhouettes
            hx = x0 + (3 if i % 2 else 5)
            g.rect(hx - 1, 30, hx, 31, BRN)
            g.rect(hx - 2, 32, hx + 1, 36, BRN)
            g.hline(hx - 1, hx, 33, BRN2)
        g.hline(x0, x0 + 8, 38, LT2)                           # sill
    # end doors with step
    for x0 in (3, 54):
        g.rect(x0, 25, x0 + 6, 48, BLACK)
        g.rect(x0 + 1, 26, x0 + 5, 47, TEAL2)
        g.rect(x0 + 2, 27, x0 + 4, 32, YEL)
        g.set(x0 + 4, 38, YEL)
        g.hline(x0, x0 + 6, 51, MID)
    # underframe and two bogies
    g.box(1, 49, 62, 52, DK, MID, BLACK)
    for bx in (12, 50):
        g.rect(bx - 9, 51, bx + 9, 54, BLACK); g.hline(bx - 8, bx + 8, 52, MID)
        wheel(g, bx - 5, RAIL_Y, 4, spokes=False)
        wheel(g, bx + 5, RAIL_Y, 4, spokes=False)
    return g.im


def hopper():
    g = Pix()
    # salt heap first (the body overlaps its base)
    heap = {}
    import math
    for x in range(6, 58):
        t = (x - 6) / 51
        h = 7 + 5 * math.sin(t * math.pi) + 2 * math.sin(t * 9.0) + 1.2 * math.sin(t * 21.0)
        top = int(31 - h)
        for y in range(top, 32):
            heap[(x, y)] = WHITE if y <= top + 1 or (x + y) % 7 == 0 else (SALT if y < 29 else LT2)
    for (x, y), c in heap.items():
        g.set(x, y, c)
    for x in range(6, 58, 5):                                  # crystal glints
        ys = [y for (hx, y) in heap if hx == x]
        if ys:
            g.set(x, min(ys) + 1, TEAL2)
    # body: tapered wooden hopper with slats
    for y in range(30, 51):
        inset = max(0, (y - 42) // 2) if y > 42 else 0
        g.hline(3 + inset, 60 - inset, y, BRN2 if (y - 30) % 4 else BRN)
    for y in range(30, 51):
        inset = max(0, (y - 42) // 2) if y > 42 else 0
        g.set(3 + inset, y, BLACK); g.set(60 - inset, y, BLACK)
    g.hline(3, 60, 30, BLACK); g.hline(4, 59, 31, ORG)
    g.hline(3, 60, 50, BLACK)
    for x in (14, 25, 38, 49):                                 # iron straps
        g.vline(x, 31, 49, DK); g.vline(x + 1, 31, 49, MID)
        for y in (34, 40, 46):
            g.set(x + 1, y, LT2)
    g.rect(27, 36, 36, 43, BLACK); g.rect(28, 37, 35, 42, SALT)   # placard
    g.hline(29, 34, 39, TEAL); g.hline(29, 34, 40, TEAL)
    # chute and underframe
    g.rect(26, 50, 37, 53, BLACK); g.rect(27, 50, 36, 52, DK)
    g.rect(1, 51, 62, 53, BLACK); g.hline(2, 61, 52, MID)
    wheel(g, 9, RAIL_Y, 4, spokes=False); wheel(g, 19, RAIL_Y, 4, spokes=False)
    wheel(g, 44, RAIL_Y, 4, spokes=False); wheel(g, 54, RAIL_Y, 4, spokes=False)
    return g.im


# ------------------------------------------------------------------ boats (waterline at y 52, bow to the left)
WL = 52


def hull(g, x0, x1, top, bow_rake, stern_rake, colour, light, dark, stripe=None):
    """Side-view hull from deck line `top` down to the waterline: raked bow on the left, transom on the right."""
    for y in range(top, WL + 1):
        f = (y - top) / max(1, WL - top)
        a = x0 + int(bow_rake * f)
        b = x1 - int(stern_rake * f)
        g.hline(a, b, y, colour)
        g.set(a, y, BLACK); g.set(b, y, BLACK)
    g.hline(x0, x1, top, BLACK)
    g.hline(x0 + 1, x1 - 1, top + 1, light)
    g.hline(x0 + bow_rake, x1 - stern_rake, WL, BLACK)
    g.hline(x0 + bow_rake - 1, x1 - stern_rake, WL - 1, dark)
    if stripe:
        y, c = stripe
        f = (y - top) / max(1, WL - top)
        g.hline(x0 + int(bow_rake * f) + 1, x1 - int(stern_rake * f) - 1, y, c)


def wake(g, x0, x1):
    for x in range(x0, x1, 3):
        g.set(x, WL + 2, WHITE if x % 2 else SALT)
    for x in range(x0 + 4, x1 - 4, 5):
        g.hline(x, x + 2, WL + 4, SALT)
    g.hline(x0 + 2, x1 - 2, WL + 1, TEAL2)


def ferry():
    g = Pix()
    hull(g, 1, 63, 38, 8, 2, RED2, ORG, RED, stripe=(48, RED))
    g.hline(3, 62, 41, WHITE); g.hline(3, 62, 42, LT2)           # sheer stripe
    for x in (18, 28, 38, 48, 57):                               # portholes
        g.rect(x - 1, 44, x + 1, 46, BLACK); g.set(x, 45, YEL)
    g.box(22, 25, 58, 38, SALT, WHITE, LT2)                      # deckhouse
    for x0 in (26, 34, 42, 50):
        g.rect(x0, 29, x0 + 5, 33, BLACK); g.rect(x0 + 1, 30, x0 + 4, 32, TEAL2); g.set(x0 + 1, 30, SALT)
    g.rect(20, 23, 60, 25, BLACK); g.hline(21, 59, 24, MID)      # roof
    g.box(10, 30, 23, 38, SALT, WHITE, LT2)                      # bridge
    g.rect(12, 32, 21, 34, BLACK); g.hline(13, 20, 33, TEAL2)
    g.rect(43, 9, 52, 23, BLACK); g.rect(44, 10, 51, 22, TEAL); g.vline(44, 10, 22, TEAL2)
    g.rect(44, 13, 51, 15, WHITE); g.rect(43, 8, 52, 9, BLACK)   # funnel + band
    g.disc(50, 4, 3, LT2); g.disc(55, 2, 2, WHITE)
    g.vline(5, 26, 38, DK); g.hline(5, 12, 27, MID)              # mast + stay
    g.set(5, 25, RED2)
    for x in range(26, 58, 4):                                   # deck rail posts
        g.set(x, 37, LT)
    wake(g, 8, 62)
    return g.im


def yacht():
    g = Pix()
    hull(g, 0, 63, 40, 12, 3, WHITE, WHITE, LT2, stripe=(46, TEAL))
    g.hline(8, 61, 47, TEAL2)
    g.hline(12, 60, 50, DK)                                      # boot stripe
    g.hline(5, 60, 42, LT)
    g.rect(18, 43, 54, 45, BLACK)                                # long tinted hull window
    g.hline(19, 53, 44, TEAL)
    # main deck saloon, swept forward
    rows = {y: (16 + (39 - y) // 1 * 1 - 0, 58) for y in range(30, 40)}
    for y in range(30, 40):
        a = 14 + (39 - y)
        g.hline(a, 58, y, WHITE)
        g.set(a, y, BLACK)
    g.vline(58, 30, 39, BLACK); g.hline(24, 58, 29, BLACK)
    g.rect(24, 32, 55, 35, BLACK); g.hline(25, 54, 33, TEAL); g.hline(25, 54, 34, TEAL2)  # saloon glass
    g.hline(16, 57, 39, LT2)
    # flybridge + radar arch
    for y in range(22, 29):
        a = 30 + (28 - y)
        g.hline(a, 52, y, WHITE); g.set(a, y, BLACK)
    g.vline(52, 22, 28, BLACK); g.hline(36, 52, 21, BLACK)
    g.rect(38, 23, 50, 25, BLACK); g.hline(39, 49, 24, TEAL2)
    g.vline(44, 12, 21, LT2); g.vline(45, 12, 21, MID)           # arch / mast
    g.hline(40, 49, 12, BLACK); g.hline(41, 48, 13, LT)          # radar bar
    g.set(45, 10, RED2); g.set(45, 11, MID)
    for x in range(18, 58, 3):                                    # bow / deck rails
        g.set(x, 38, LT)
    g.hline(4, 18, 39, LT)
    g.set(62, 39, RED2); g.vline(63, 33, 39, DK)                 # ensign staff
    g.rect(60, 33, 62, 35, RED2)
    wake(g, 6, 62)
    return g.im


def cruise(half):
    """half 0 = bow (left 64 px), 1 = stern (right 64 px) of a 128 px liner."""
    W = 128
    big = [[K] * W for _ in range(64)]

    def put(x, y, c):
        if 0 <= x < W and 0 <= y < 64:
            big[y][x] = c

    def hl(x0, x1, y, c):
        for x in range(x0, x1 + 1):
            put(x, y, c)

    def rect(x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            hl(x0, x1, y, c)

    # hull: dark navy (DK) with red boot topping and a white sheer line
    top = 36
    for y in range(top, WL + 1):
        f = (y - top) / (WL - top)
        a, b = 1 + int(14 * f), W - 2 - int(4 * f)
        hl(a, b, y, DK)
        put(a, y, BLACK); put(b, y, BLACK)
    hl(1, W - 2, top, BLACK); hl(2, W - 3, top + 1, MID)
    hl(4, W - 4, 38, WHITE)
    for y in (49, 50, 51):
        f = (y - top) / (WL - top)
        hl(2 + int(14 * f), W - 3 - int(4 * f), y, RED2 if y < 51 else RED)
    hl(15, W - 6, WL, BLACK)
    for x in range(20, W - 8, 5):                                 # hull portholes
        put(x, 43, LT2); put(x + 2, 43, LT2)
    # superstructure decks, stepping back from the bow
    decks = [(18, 33, 36), (22, 28, 33), (28, 23, 28), (36, 18, 23)]
    for i, (x0, y0, y1) in enumerate(decks):
        x1 = W - 6 - i * 3
        rect(x0, y0, x1, y1, WHITE)
        hl(x0, x1, y0, BLACK); put(x0, y0, BLACK)
        for y in range(y0, y1 + 1):
            put(x0, y, BLACK); put(x1, y, BLACK)
        hl(x0 + 1, x1 - 1, y1, LT2)
        for x in range(x0 + 3, x1 - 2, 3):                        # balcony glass
            put(x, y0 + 2, TEAL2); put(x + 1, y0 + 2, TEAL)
        for x in range(x0 + 2, x1 - 1, 2):                        # rails
            put(x, y0 + 4 if y1 - y0 > 4 else y1 - 1, LT)
    rect(36, 18, 44, 22, BLACK); hl(37, 43, 20, TEAL2); hl(37, 43, 19, SALT)   # bridge windows
    hl(30, 46, 17, BLACK); hl(31, 45, 16, LT)                     # bridge wings / roof
    # lifeboats along deck 2
    for x in range(30, W - 14, 12):
        rect(x, 29, x + 7, 31, BLACK); hl(x + 1, x + 6, 30, ORG); put(x + 1, 29, YEL)
    # funnel: raked, teal with white band and red top
    for y in range(4, 19):
        sh = (18 - y) // 3
        hl(80 + sh, 92 + sh, y, TEAL)
        put(80 + sh, y, BLACK); put(92 + sh, y, BLACK); put(81 + sh, y, TEAL2)
    for y in (9, 10):
        sh = (18 - y) // 3
        hl(81 + sh, 91 + sh, y, WHITE)
    for y in (4, 5, 6):
        sh = (18 - y) // 3
        hl(81 + sh, 91 + sh, y, RED2)
    hl(84, 96, 3, BLACK)
    for cx, cy, r, c in ((99, 1, 3, LT2), (106, 0, 2, WHITE)):
        for yy in range(cy - r, cy + r + 1):
            for xx in range(cx - r, cx + r + 1):
                if (xx - cx) ** 2 + (yy - cy) ** 2 <= r * r:
                    put(xx, yy, c)
    # masts, pool deck at the stern, bow mooring detail
    for y in range(9, 18):
        put(56, y, MID)
    hl(53, 59, 11, LT)
    rect(104, 21, 116, 22, TEAL2); hl(104, 116, 20, SALT)        # pool
    put(110, 19, ORG); put(111, 18, YEL)                          # umbrella
    hl(3, 16, 35, LT)                                             # foredeck rail
    put(6, 34, DK); put(6, 33, YEL)                               # bow light
    # wake
    for x in range(14, W - 4, 3):
        put(x, WL + 2, WHITE if x % 2 else SALT)
    for x in range(20, W - 10, 6):
        hl(x, x + 2, WL + 4, SALT)
    hl(16, W - 6, WL + 1, TEAL2)
    g = Pix()
    for y in range(64):
        for x in range(64):
            g.p[x, y] = big[y][x + 64 * half]
    return g.im


# ------------------------------------------------------------------ registration
NEW = [("SgYacht", "SG_YACHT", "sg_yacht"), ("SgCruiseBow", "SG_CRUISE_BOW", "sg_cruise_bow"),
       ("SgCruiseStern", "SG_CRUISE_STERN", "sg_cruise_stern")]


def register():
    def edit(path, anchor, add):
        s = open(path).read()
        if add in s:
            return
        i = s.index(anchor)
        open(path, "w").write(s[:i] + add + s[i:])

    base = os.path.join(T.ROOT, "src", "data", "object_events")
    ev = os.path.join(T.ROOT, "include", "constants", "event_objects.h")
    for sym, const, fname in NEW:
        edit(os.path.join(base, "object_event_graphics.h"), "const u32 gObjectEventPic_CableCar[]",
             f'const u32 gObjectEventPic_{sym}[] = INCGFX_U32("graphics/object_events/pics/misc/{fname}.png", ".4bpp");\n')
        edit(os.path.join(base, "object_event_pic_tables.h"), "static const struct SpriteFrameImage sPicTable_CableCar[] = {",
             f"static const struct SpriteFrameImage sPicTable_{sym}[] = {{\n    obj_frame_tiles(gObjectEventPic_{sym}),\n}};\n\n")
        edit(os.path.join(base, "object_event_graphics_info.h"), "const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_CableCar = {",
             f"const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{sym} = {{\n    .tileTag = TAG_NONE,\n"
             "    .paletteTag = OBJ_EVENT_PAL_TAG_SG_TRAIN,\n    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,\n"
             "    .size = 2048,\n    .width = 64,\n    .height = 64,\n    .paletteSlot = PALSLOT_NPC_SPECIAL,\n"
             "    .shadowSize = SHADOW_SIZE_NONE,\n    .inanimate = TRUE,\n    .tracks = TRACKS_NONE,\n"
             "    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,\n    .oam = &gObjectEventBaseOam_64x64,\n"
             "    .subspriteTables = sOamTables_64x64,\n    .anims = sAnimTable_Inanimate,\n"
             f"    .images = sPicTable_{sym},\n}};\n\n")
        edit(os.path.join(base, "object_event_graphics_info_pointers.h"),
             "extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_CableCar;",
             f"extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{sym};\n")
        edit(os.path.join(base, "object_event_graphics_info_pointers.h"), "    [OBJ_EVENT_GFX_CABLE_CAR] =",
             f"    [OBJ_EVENT_GFX_{const}] = &gObjectEventGraphicsInfo_{sym},\n")
        edit(ev, "    NUM_OBJ_EVENT_GFX,", f"    OBJ_EVENT_GFX_{const},\n")


def main(preview=None):
    out = {"sg_train_loco": loco(), "sg_train_coach": coach(), "sg_train_car": hopper(), "sg_ferry": ferry(),
           "sg_yacht": yacht(), "sg_cruise_bow": cruise(0), "sg_cruise_stern": cruise(1)}
    for n, im in out.items():
        T.save(im, n + ".png")
    register()
    if preview:
        order = [["sg_train_loco", "sg_train_coach", "sg_train_car"], ["sg_ferry", "sg_yacht"], ["sg_cruise_bow", "sg_cruise_stern"]]
        sheet = Image.new("RGB", (64 * 3 + 16, 64 * 3 + 16), (84, 150, 200))
        for r, row in enumerate(order):
            for c, n in enumerate(row):
                im = Image.open(os.path.join(T.PIC, n + ".png")).convert("RGBA")
                px = im.load()
                for y in range(64):
                    for x in range(64):
                        if px[x, y][:3] == (255, 0, 255):
                            px[x, y] = (0, 0, 0, 0)
                gap = 0 if r == 2 else 8 * c
                sheet.paste(im, (c * 64 + gap, r * 72), im)
        sheet.resize((sheet.width * 4, sheet.height * 4), Image.NEAREST).save(preview)
    print("vehicles", len(out))


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else None)
