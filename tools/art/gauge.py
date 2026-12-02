#!/usr/bin/env python3
"""Brine gauge field object (OBJ_EVENT_GFX_SG_GAUGE) for Byron's Survey Log errands."""
import os
import sys

from PIL import Image, ImageDraw

sys.path.insert(0, os.path.dirname(__file__))
import player_sprites as ps  # noqa: E402

PAL = [(115, 197, 164), (30, 28, 36), (90, 62, 42), (140, 100, 64), (236, 236, 240), (180, 184, 196),
       (200, 60, 50), (60, 150, 170), (140, 220, 230), (250, 210, 90)] + [(0, 0, 0)] * 6


def frame():
    im = Image.new("P", (16, 32), 0)
    d = ImageDraw.Draw(im)
    d.rectangle([7, 14, 8, 30], fill=3, outline=None)        # post
    d.line([(7, 14), (7, 30)], fill=2)
    d.rectangle([4, 29, 11, 31], fill=2, outline=1)          # foot
    d.ellipse([2, 4, 13, 15], fill=4, outline=1)             # dial
    d.ellipse([4, 6, 11, 13], fill=5)
    d.line([(8, 10), (11, 7)], fill=6)                       # needle
    d.point([(8, 10)], fill=1)
    d.rectangle([6, 16, 9, 21], fill=7, outline=1)           # brine vial
    d.rectangle([7, 17, 8, 18], fill=8)
    d.point([(12, 5)], fill=9)                               # lamp
    return im


def main():
    sheet = Image.new("P", (144, 32), 0)
    f = frame()
    for k in range(9):
        sheet.paste(f, (k * 16, 0))
    flat = []
    for c in PAL:
        flat += list(c)
    sheet.putpalette(flat + [0] * (768 - len(flat)))
    sheet.save(os.path.join(ps.G, "object_events", "pics", "people", "sg_gauge.png"), bits=4)
    ps.write_pal(os.path.join(ps.OWPAL, "sg_gauge.pal"), PAL)
    ps.register_npc("SgGauge", "SG_GAUGE", "sg_gauge", 0x1193)
    print("gauge registered")


if __name__ == "__main__":
    main()
