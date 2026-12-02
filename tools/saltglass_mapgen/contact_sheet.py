#!/usr/bin/env python3
"""Contact sheets of a tileset pair's metatiles, labeled with their IDs (for choosing decor)."""
import os
import struct
import sys

from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, os.path.dirname(__file__))
import render_tiles as RT  # noqa: E402


def sheets(layout_id, out_prefix, per_row=16, cell=48):
    lay = RT.LAYOUTS[layout_id]
    prim = RT.Tileset(lay["primary_tileset"], range(0, RT.NUM_PRIMARY_PALS))
    sec = RT.Tileset(lay["secondary_tileset"], range(RT.NUM_PRIMARY_PALS, 13))
    pals = {**prim.pals, **sec.pals}
    backdrop = pals[0][0]
    # reuse the renderer by building each metatile image through a tiny shim
    import types
    cache = {}

    def tile_img(idx, pal):
        key = (idx, pal)
        if key in cache:
            return cache[key]
        ts = prim if idx < RT.NUM_PRIMARY_TILES else sec
        i = idx if idx < RT.NUM_PRIMARY_TILES else idx - RT.NUM_PRIMARY_TILES
        sx, sy = (i % 16) * 8, (i // 16) * 8
        if sy + 8 > ts.tiles.height:
            cache[key] = None
            return None
        crop = ts.tiles.crop((sx, sy, sx + 8, sy + 8)); px = crop.load()
        img = Image.new("RGBA", (8, 8)); out = img.load()
        cols = pals.get(pal, [(255, 0, 255)] * 16)
        for y in range(8):
            for x in range(8):
                out[x, y] = (0, 0, 0, 0) if px[x, y] == 0 else (*cols[px[x, y]], 255)
        cache[key] = img
        return img

    def meta(ts, i):
        img = Image.new("RGBA", (16, 16), (*backdrop, 255))
        if i * 8 + 8 > len(ts.meta):
            return None
        for layer in (0, 1):
            for k in range(4):
                e = ts.meta[i * 8 + layer * 4 + k]
                t = tile_img(e & 0x3FF, e >> 12)
                if t is None:
                    continue
                if e & 0x400: t = t.transpose(Image.FLIP_LEFT_RIGHT)
                if e & 0x800: t = t.transpose(Image.FLIP_TOP_BOTTOM)
                img.alpha_composite(t, ((k % 2) * 8, (k // 2) * 8))
        return img

    font = ImageFont.load_default()
    for label, ts, base, count in (("primary", prim, 0, 512), ("secondary", sec, 512, 512)):
        rows = (count + per_row - 1) // per_row
        sheet = Image.new("RGB", (per_row * cell, rows * (cell + 10)), (30, 30, 36))
        d = ImageDraw.Draw(sheet)
        for i in range(count):
            m = meta(ts, i)
            if m is None:
                continue
            x, y = (i % per_row) * cell, (i // per_row) * (cell + 10)
            sheet.paste(m.convert("RGB").resize((cell, cell), Image.NEAREST), (x, y))
            d.text((x + 1, y + cell), str(base + i), fill=(255, 220, 120), font=font)
        # split into 4 vertical chunks of 8 rows... save two halves for viewing
        half = sheet.height // 2
        for n, (a, b) in enumerate(((0, half), (half, sheet.height))):
            sheet.crop((0, a, sheet.width, b)).save(f"{out_prefix}_{label}_{n}.png")
    print("ok")


if __name__ == "__main__":
    sheets(sys.argv[1], sys.argv[2])
