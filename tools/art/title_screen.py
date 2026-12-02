#!/usr/bin/env python3
"""Saltglass title screen: SALTGLASS VERSION banner, no Rayquaza, salt-dusk sky palette."""
import colorsys
import os

from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
T = os.path.join(ROOT, "graphics", "title_screen")


def font(size, bold=True):
    for p in ("/System/Library/Fonts/Supplemental/Arial Black.ttf", "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
              "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(p):
            return ImageFont.truetype(p, size)
    return ImageFont.load_default()


def banner():
    W, H = 128, 32
    pal = [(255, 74, 238)]  # 0 transparent
    # 1..15: dark outline -> salt white gradient with a cyan glint
    ramp = [(14, 34, 44), (22, 58, 70), (34, 86, 98), (52, 116, 126), (76, 146, 152), (104, 174, 176), (134, 198, 196),
            (164, 216, 212), (190, 230, 226), (212, 240, 236), (228, 246, 244), (240, 250, 248), (250, 253, 252),
            (255, 255, 255), (120, 230, 240)]
    pal += ramp
    big = font(17)
    small = font(9)
    mask = Image.new("L", (W, H), 0)
    d = ImageDraw.Draw(mask)
    tw = d.textlength("SALTGLASS", font=big)
    d.text(((W - tw) / 2, -2), "SALTGLASS", fill=255, font=big)
    sw = d.textlength("VERSION", font=small)
    d.text(((W - sw) / 2, 20), "VERSION", fill=255, font=small)
    img = Image.new("P", (W, H), 0)
    flat = []
    for c in pal:
        flat += list(c)
    img.putpalette(flat + [0] * (768 - len(flat)))
    px, mp = img.load(), mask.load()
    for y in range(H):
        for x in range(W):
            if mp[x, y] > 60:
                px[x, y] = 7 + min(7, (H - y) * 7 // H) if y < 19 else 12
            elif any(0 <= x + dx < W and 0 <= y + dy < H and mp[x + dx, y + dy] > 60
                     for dx in (-1, 0, 1) for dy in (-1, 0, 1)):
                px[x, y] = 1  # outline
    img.save(os.path.join(T, "emerald_version.png"), bits=4)


def blank_rayquaza():
    im = Image.open(os.path.join(T, "rayquaza.png"))
    out = Image.new("P", im.size, 0)
    out.putpalette(im.getpalette())
    out.save(os.path.join(T, "rayquaza.png"))


def sky():
    p = os.path.join(T, "rayquaza_and_clouds.pal")
    lines = open(p).read().split("\n")
    out = lines[:3]
    for i in range(16):
        r, g, b = (int(v) for v in lines[3 + i].split())
        h, s, v = colorsys.rgb_to_hsv(r / 255, g / 255, b / 255)
        if s > 0.15 and i not in (0, 14):
            hd = h * 360
            nh = (28 + (hd - 150) * 0.25) % 360 if 90 <= hd < 200 else (265 + (hd - 215) * 0.3) % 360
            s, v = min(1, s * 0.75), min(1, v * 1.05)
            r, g, b = (round(c * 255) for c in colorsys.hsv_to_rgb(nh / 360, s, v))
        out.append(f"{r} {g} {b}")
    open(p, "w").write("\n".join(out) + "\n")


if __name__ == "__main__":
    banner()
    blank_rayquaza()
    sky()
    print("title screen updated")
