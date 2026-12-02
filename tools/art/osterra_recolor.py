#!/usr/bin/env python3
"""Make nothing look like Emerald: recolour interiors, caves, every generic NPC overworld palette
and every generic trainer battle palette into an Osterra scheme. Skin tones are protected.
Idempotent: originals are kept as <file>.orig and every run recolours from those.
Run: python3 tools/art/osterra_recolor.py"""
import colorsys
import glob
import hashlib
import os
import shutil

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
TS = os.path.join(ROOT, "data", "tilesets")
BASE = {"green": 120, "blue": 215, "yellow": 55, "warm": 15}

TILESETS = {  # folder -> rules (category -> target hue, sat mult, val mult)
    "primary/building": {"warm": (275, 0.55, 1.0), "green": (170, 0.9, 1.0), "blue": (195, 0.9, 1.0), "yellow": (42, 0.75, 1.05)},
    "secondary/generic_building": {"warm": (275, 0.55, 1.0), "green": (170, 0.9, 1.0), "blue": (195, 0.9, 1.0), "yellow": (42, 0.75, 1.05)},
    "secondary/pokemon_center": {"warm": (178, 0.85, 1.0), "blue": (282, 0.8, 1.0), "yellow": (28, 0.9, 1.0), "green": (150, 0.9, 1.0)},
    "secondary/shop": {"blue": (35, 0.95, 1.0), "green": (172, 0.9, 1.0), "warm": (350, 0.8, 1.0), "yellow": (190, 0.6, 1.05)},
    "secondary/lab": {"blue": (170, 0.9, 1.0), "green": (150, 0.9, 1.0), "warm": (300, 0.6, 1.0), "yellow": (45, 0.6, 1.05)},
    "secondary/cave": {"warm": (262, 0.5, 0.95), "yellow": (50, 0.35, 1.1), "green": (175, 0.7, 1.0), "blue": (200, 0.8, 1.0)},
    "secondary/rustboro_gym": {"warm": (300, 0.7, 1.0), "yellow": (40, 0.8, 1.0), "blue": (175, 0.9, 1.0), "green": (140, 0.9, 1.0)},
    "secondary/dewford_gym": {"warm": (200, 0.7, 1.0), "yellow": (170, 0.6, 1.0), "blue": (270, 0.8, 1.0), "green": (120, 0.9, 1.0)},
    "secondary/sootopolis_gym": {"blue": (175, 0.9, 1.0), "warm": (330, 0.8, 1.0), "yellow": (50, 0.7, 1.05), "green": (190, 0.9, 1.0)},
    "secondary/lavaridge_gym": {"warm": (25, 1.0, 1.0), "yellow": (45, 0.9, 1.0), "blue": (250, 0.8, 1.0), "green": (90, 0.9, 1.0)},
    "secondary/fortree_gym": {"green": (95, 1.0, 1.0), "warm": (310, 0.8, 1.0), "yellow": (60, 0.8, 1.0), "blue": (165, 0.9, 1.0)},
    "secondary/mauville_gym": {"yellow": (195, 0.9, 1.0), "blue": (275, 0.9, 1.0), "warm": (330, 0.9, 1.0), "green": (160, 0.9, 1.0)},
    "secondary/mossdeep_gym": {"blue": (330, 0.8, 1.0), "warm": (200, 0.8, 1.0), "yellow": (40, 0.8, 1.0), "green": (175, 0.9, 1.0)},
}
PEOPLE = {"green": (172, 1.0, 1.0), "blue": (285, 0.9, 1.0), "yellow": (28, 1.0, 1.0), "warm": (330, 1.0, 1.0)}
NPC_PALS = ["npc_1", "npc_2", "npc_3", "npc_4", "npc_blue", "npc_green", "npc_pink", "npc_white"]
OUR_TRAINER_PALS = ("brendan", "may")      # player palettes are ours already


def category(hd):
    if hd >= 330 or hd < 40:
        return "warm"
    if hd < 75:
        return "yellow"
    if hd < 170:
        return "green"
    if hd < 260:
        return "blue"
    return None


def is_skin(h, s, v):
    hd = h * 360
    return 8 <= hd <= 48 and 0.12 <= s <= 0.68 and v >= 0.5


def shift(rgb, rules, protect_skin):
    r, g, b = [c / 255 for c in rgb]
    h, s, v = colorsys.rgb_to_hsv(r, g, b)
    if s < 0.12 or v < 0.08 or (protect_skin and is_skin(h, s, v)):
        return rgb
    cat = category(h * 360)
    if cat is None or cat not in rules:
        return rgb
    th, sm, vm = rules[cat]
    nh = (th + (h * 360 - BASE[cat]) * 0.35) % 360
    r2, g2, b2 = colorsys.hsv_to_rgb(nh / 360, min(1, s * sm), min(1, v * vm))
    return (round(r2 * 255), round(g2 * 255), round(b2 * 255))


def recolor_file(path, rules, protect_skin=False):
    orig = path + ".orig"
    if not os.path.exists(orig):
        shutil.copy(path, orig)
    lines = open(orig).read().split("\n")
    n = int(lines[2])
    out = lines[:3]
    for i in range(n):
        rgb = tuple(int(x) for x in lines[3 + i].split())
        out.append("%d %d %d" % shift(rgb, rules, protect_skin))
    open(path, "w").write("\n".join(out) + "\n")


def seeded_rules(key):
    """Distinct but tasteful colours per named character, from a hash of the name."""
    hs = hashlib.sha256(key.encode()).digest()
    pick = lambda i, opts: opts[hs[i] % len(opts)]
    return {"green": (pick(0, [150, 170, 190, 95, 60]), 1.0, 1.0), "blue": (pick(1, [200, 230, 260, 290, 320]), 0.95, 1.0),
            "yellow": (pick(2, [20, 35, 50, 175, 300]), 1.0, 1.0), "warm": (pick(3, [345, 5, 300, 200, 270]), 1.0, 1.0)}


def main():
    n = 0
    for folder, rules in TILESETS.items():
        for p in sorted(glob.glob(os.path.join(TS, folder, "palettes", "*.pal"))):
            recolor_file(p, rules)
            n += 1
    op = os.path.join(ROOT, "graphics", "object_events", "palettes")
    for stem in NPC_PALS:
        for suffix in ("", "_reflection"):
            p = os.path.join(op, f"{stem}{suffix}.pal")
            if os.path.exists(p):
                recolor_file(p, PEOPLE, protect_skin=True)
                n += 1
    tp = os.path.join(ROOT, "graphics", "trainers", "palettes")
    for p in sorted(glob.glob(os.path.join(tp, "*.pal"))):
        if os.path.basename(p)[:-4] in OUR_TRAINER_PALS:
            continue
        recolor_file(p, seeded_rules(os.path.basename(p)), protect_skin=True)
        n += 1
    print("recoloured", n, "palettes")


if __name__ == "__main__":
    main()
