#!/usr/bin/env python3
"""Schematic PNG renders of Osterra maps (collision + events), plus a labeled atlas.

Not tile-accurate art: shows walkable ground, walls, warps, NPCs, trainers, signs and
triggers. Run from repo root:  python3 tools/saltglass_mapgen/render_maps.py
Outputs go to qa/renders/ (delete when done; they are regenerable).
"""
import json
import os
import sys

from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, os.path.dirname(__file__))
import mapview  # noqa: E402

ROOT = mapview.ROOT
OUT = os.path.join(ROOT, "qa", "renders")
CELL = 16
COL = {
    "floor": (222, 207, 170), "wall": (62, 58, 70), "warp": (70, 150, 230), "npc": (60, 170, 90),
    "trainer": (220, 70, 60), "sign": (240, 200, 60), "coord": (170, 90, 200), "grid": (200, 185, 150),
}


def font(sz):
    for p in ("/System/Library/Fonts/Menlo.ttc", "/System/Library/Fonts/Helvetica.ttc"):
        try:
            return ImageFont.truetype(p, sz)
        except Exception:
            pass
    return ImageFont.load_default()


def render(name):
    m = json.load(open(os.path.join(ROOT, "data", "maps", name, "map.json")))
    grid, w, h = mapview.load_grid(m["layout"])
    pad = 26
    img = Image.new("RGB", (w * CELL, h * CELL + pad), (30, 28, 34))
    d = ImageDraw.Draw(img)
    for y in range(h):
        for x in range(w):
            c = COL["wall"] if grid[y][x] else COL["floor"]
            d.rectangle([x * CELL, y * CELL + pad, x * CELL + CELL - 1, y * CELL + pad + CELL - 1], fill=c)
            d.rectangle([x * CELL, y * CELL + pad, x * CELL + CELL - 1, y * CELL + pad + CELL - 1], outline=COL["grid"] if not grid[y][x] else (50, 46, 58))

    def mark(e, col, ch):
        x, y = e["x"], e["y"]
        if 0 <= x < w and 0 <= y < h:
            d.rectangle([x * CELL + 1, y * CELL + pad + 1, x * CELL + CELL - 2, y * CELL + pad + CELL - 2], fill=col)
            d.text((x * CELL + 4, y * CELL + pad + 1), ch, fill=(255, 255, 255), font=font(11))

    for e in m.get("coord_events", []): mark(e, COL["coord"], "!")
    for e in m.get("bg_events", []): mark(e, COL["sign"], "i")
    for i, e in enumerate(m.get("warp_events", [])): mark(e, COL["warp"], str(i))
    for e in m.get("object_events", []):
        mark(e, COL["trainer"] if e["trainer_type"] != "TRAINER_TYPE_NONE" else COL["npc"],
             "T" if e["trainer_type"] != "TRAINER_TYPE_NONE" else "N")
    for c in m.get("connections") or []:
        d.text((4, 4), "", font=font(11))
    d.text((6, 5), f"{name}   {w}x{h}   conn: " + ", ".join(f"{c['direction']}->{c['map'][4:].title()}" for c in (m['connections'] or [])),
           fill=(240, 235, 220), font=font(12))
    path = os.path.join(OUT, f"{name}.png")
    img.save(path)
    return path, img


def main():
    os.makedirs(OUT, exist_ok=True)
    groups = json.load(open(os.path.join(ROOT, "data", "maps", "map_groups.json")))
    names = groups["gMapGroup_Osterra"]
    imgs = {n: render(n)[1] for n in names}
    # world atlas: outdoor maps laid out west->east along Act 1's route
    row = ["CobaltreachTown", "PumiceTerrace", "GalenabarrowTown", "GorsefordTrail", "SiltbarrowTown"]
    gap = 24
    # place: Cobaltreach | Pumice | Galenabarrow, with Gorseford and Siltbarrow stacked below Galenabarrow
    W = imgs["CobaltreachTown"].width + imgs["PumiceTerrace"].width + imgs["GalenabarrowTown"].width + gap * 4
    H = max(imgs["CobaltreachTown"].height, imgs["PumiceTerrace"].height, imgs["GalenabarrowTown"].height) + \
        imgs["GorsefordTrail"].height + imgs["SiltbarrowTown"].height + gap * 4
    atlas = Image.new("RGB", (W, H), (18, 18, 24))
    x = gap
    for n in row[:3]:
        atlas.paste(imgs[n], (x, gap)); x += imgs[n].width + gap
    gx = gap + imgs["CobaltreachTown"].width + gap + imgs["PumiceTerrace"].width + gap
    top = gap + max(imgs[n].height for n in row[:3]) + gap
    atlas.paste(imgs["GorsefordTrail"], (gx, top))
    atlas.paste(imgs["SiltbarrowTown"], (gx, top + imgs["GorsefordTrail"].height + gap))
    ap = os.path.join(OUT, "_atlas_outdoors.png")
    atlas.save(ap)
    print("wrote", len(names), "maps +", ap)


if __name__ == "__main__":
    main()
