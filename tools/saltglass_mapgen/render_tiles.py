#!/usr/bin/env python3
"""Tile-accurate map renders (real game graphics, no sprites): layouts -> metatiles -> tiles+palettes.

  python3 tools/saltglass_mapgen/render_tiles.py SiltbarrowTown [Name ...]   (writes qa/renders/tiles_<Name>.png)
"""
import json
import os
import re
import struct
import sys

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
LAYOUTS = {l["id"]: l for l in json.load(open(os.path.join(ROOT, "data", "layouts", "layouts.json")))["layouts"]}
META_H = open(os.path.join(ROOT, "src", "data", "tilesets", "metatiles.h")).read() + open(os.path.join(ROOT, "src", "data", "tilesets", "osterra_tilesets.h")).read() + (
    open(os.path.join(ROOT, "src", "data", "tilesets", "osterra_interior.h")).read()
    if os.path.exists(os.path.join(ROOT, "src", "data", "tilesets", "osterra_interior.h")) else "")
OUT = os.path.join(ROOT, "qa", "renders")
NUM_PRIMARY_TILES = 512
NUM_PRIMARY_METATILES = 512
NUM_PRIMARY_PALS = 6


def folder_for(symbol):  # gTileset_General -> data/tilesets/primary/general
    name = symbol.replace("gTileset_", "")
    m = re.search(r"gMetatiles_%s\[\] = INCBIN_U16\(\"([^\"]+)/metatiles\.bin\"\)" % re.escape(name), META_H)
    if not m:
        raise SystemExit(f"no metatiles for {symbol}")
    return os.path.join(ROOT, m.group(1))


def read_pal(path):
    lines = open(path).read().split()
    n = int(lines[2])
    cols = [tuple(int(x) for x in lines[3 + i * 3: 6 + i * 3]) for i in range(n)]
    return cols + [(0, 0, 0)] * (16 - len(cols))


class Tileset:
    def __init__(self, symbol, pal_range):
        self.dir = folder_for(symbol)
        self.tiles = Image.open(os.path.join(self.dir, "tiles.png")).convert("P")
        raw = open(os.path.join(self.dir, "metatiles.bin"), "rb").read()
        self.meta = struct.unpack("<%dH" % (len(raw) // 2), raw)
        self.pals = {}
        for i in pal_range:
            p = os.path.join(self.dir, "palettes", f"{i:02d}.pal")
            if os.path.exists(p):
                self.pals[i] = read_pal(p)


def render(name, scale=None, grid=False):
    m = json.load(open(os.path.join(ROOT, "data", "maps", name, "map.json")))
    lay = LAYOUTS[m["layout"]]
    w, h = lay["width"], lay["height"]
    prim = Tileset(lay["primary_tileset"], range(0, NUM_PRIMARY_PALS))
    sec = Tileset(lay["secondary_tileset"], range(NUM_PRIMARY_PALS, 13))
    pals = {**prim.pals, **sec.pals}
    backdrop = pals.get(0, [(0, 0, 0)])[0]
    raw = open(os.path.join(ROOT, lay["blockdata_filepath"]), "rb").read()
    blocks = struct.unpack("<%dH" % (len(raw) // 2), raw)

    cache = {}

    def tile_img(idx, pal):
        key = (idx, pal)
        if key in cache:
            return cache[key]
        ts = prim if idx < NUM_PRIMARY_TILES else sec
        i = idx if idx < NUM_PRIMARY_TILES else idx - NUM_PRIMARY_TILES
        sx, sy = (i % 16) * 8, (i // 16) * 8
        if sy + 8 > ts.tiles.height:
            cache[key] = None
            return None
        crop = ts.tiles.crop((sx, sy, sx + 8, sy + 8))
        colors = pals.get(pal, [(255, 0, 255)] * 16)
        img = Image.new("RGBA", (8, 8))
        px = crop.load()
        out = img.load()
        for yy in range(8):
            for xx in range(8):
                ci = px[xx, yy]
                out[xx, yy] = (0, 0, 0, 0) if ci == 0 else (*colors[ci], 255)
        cache[key] = img
        return img

    mcache = {}

    def metatile(mid):
        if mid in mcache:
            return mcache[mid]
        ts, i = (prim, mid) if mid < NUM_PRIMARY_METATILES else (sec, mid - NUM_PRIMARY_METATILES)
        img = Image.new("RGBA", (16, 16), (*backdrop, 255))
        if i * 8 + 8 <= len(ts.meta):
            for layer in (0, 1):
                for k in range(4):
                    e = ts.meta[i * 8 + layer * 4 + k]
                    t = tile_img(e & 0x3FF, e >> 12)
                    if t is None:
                        continue
                    if e & 0x400:
                        t = t.transpose(Image.FLIP_LEFT_RIGHT)
                    if e & 0x800:
                        t = t.transpose(Image.FLIP_TOP_BOTTOM)
                    img.alpha_composite(t, ((k % 2) * 8, (k // 2) * 8))
        mcache[mid] = img
        return img

    im = Image.new("RGBA", (w * 16, h * 16), (*backdrop, 255))
    for y in range(h):
        for x in range(w):
            im.alpha_composite(metatile(blocks[y * w + x] & 0x3FF), (x * 16, y * 16))
    s = scale or (3 if w * h <= 450 else 2 if w * h <= 1100 else 1)
    im = im.convert("RGB").resize((w * 16 * s, h * 16 * s), Image.NEAREST)
    if grid:
        from PIL import ImageDraw
        d = ImageDraw.Draw(im)
        for gx in range(0, w, 5):
            d.line([(gx * 16 * s, 0), (gx * 16 * s, h * 16 * s)], fill=(255, 255, 0), width=1)
            d.text((gx * 16 * s + 2, 2), str(gx), fill=(255, 255, 0))
        for gy in range(0, h, 5):
            d.line([(0, gy * 16 * s), (w * 16 * s, gy * 16 * s)], fill=(255, 255, 0), width=1)
            d.text((2, gy * 16 * s + 2), str(gy), fill=(255, 255, 0))
        path_g = os.path.join(OUT, f"grid_{name}.png")
        os.makedirs(OUT, exist_ok=True)
        im.save(path_g)
        return path_g
    os.makedirs(OUT, exist_ok=True)
    path = os.path.join(OUT, f"tiles_{name}.png")
    im.save(path)
    return path


if __name__ == "__main__":
    for n in sys.argv[1:]:
        print(render(n))
