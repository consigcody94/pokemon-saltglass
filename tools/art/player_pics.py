#!/usr/bin/env python3
"""Crisp 64x64 GBA trainer pics from full-body concept art (white background).

Crops head-to-thigh (keep=0.72 of the figure height) so faces read at GBA size, downsamples,
quantizes to 15 colours with no dithering, and draws a 1 px dark outline.
Usage: python3 tools/art/player_pics.py <src.png> <dst.png> [keep] [flip]"""
import sys

from PIL import Image, ImageEnhance, ImageFilter

KEY = (99, 255, 99)


def figure_mask(im, thresh=40):
    g = im.convert("RGB")
    px = g.load()
    w, h = g.size
    m = Image.new("L", g.size, 0)
    mp = m.load()
    for y in range(h):
        for x in range(w):
            r, gg, b = px[x, y]
            if (255 - r) + (255 - gg) + (255 - b) > thresh:
                mp[x, y] = 255
    return m


def convert(src, dst, keep=0.72, flip=False, size=64):
    im = Image.open(src).convert("RGB")
    im = im.resize((im.width // 2, im.height // 2), Image.LANCZOS)
    m = figure_mask(im)
    x0, y0, x1, y1 = m.getbbox()
    y1 = y0 + int((y1 - y0) * keep)
    fig, fm = im.crop((x0, y0, x1, y1)), m.crop((x0, y0, x1, y1))
    s = (size - 3) / max(fig.size)
    nw, nh = max(1, round(fig.width * s)), max(1, round(fig.height * s))
    fig = fig.resize((nw, nh), Image.LANCZOS)
    fig = ImageEnhance.Color(fig).enhance(1.25)
    fig = ImageEnhance.Contrast(fig).enhance(1.1).filter(ImageFilter.UnsharpMask(1, 80, 2))
    fm = fm.resize((nw, nh), Image.LANCZOS).point(lambda v: 255 if v > 110 else 0)
    canvas = Image.new("RGB", (size, size), KEY)
    canvas.paste(fig, ((size - nw) // 2, size - nh), fm)
    mask = Image.new("L", (size, size), 0)
    mask.paste(fm, ((size - nw) // 2, size - nh))
    body = Image.new("RGB", (size, size), (0, 0, 0))
    body.paste(canvas, (0, 0), mask)
    q = body.quantize(colors=14, method=Image.MEDIANCUT, dither=Image.Dither.NONE)
    pal = q.getpalette()[:42]
    cols = [tuple(pal[i * 3:i * 3 + 3]) for i in range(14)]
    dark = min(range(14), key=lambda i: sum(cols[i]))
    outline = tuple(max(0, c - 30) for c in cols[dark])
    newpal = [KEY] + cols + [outline]
    out = Image.new("P", (size, size), 0)
    flat = []
    for c in newpal:
        flat += list(c)
    out.putpalette(flat + [0] * (768 - len(flat)))
    op, qp, mp = out.load(), q.load(), mask.load()
    for y in range(size):
        for x in range(size):
            if mp[x, y]:
                op[x, y] = qp[x, y] + 1
    for y in range(size):                      # outline: transparent pixels touching the figure
        for x in range(size):
            if not mp[x, y] and any(0 <= x + dx < size and 0 <= y + dy < size and mp[x + dx, y + dy]
                                    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                op[x, y] = 15
    if flip:
        out = out.transpose(Image.FLIP_LEFT_RIGHT)
    out.save(dst, bits=4)
    return dst


if __name__ == "__main__":
    a = sys.argv
    convert(a[1], a[2], float(a[3]) if len(a) > 3 else 0.72, len(a) > 4 and a[4] == "flip")
