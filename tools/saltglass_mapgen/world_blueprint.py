#!/usr/bin/env python3
"""Osterra full-region blueprint (towns, gyms, routes, ocean, islands). Renders qa/renders/blueprint_osterra.png."""
import os
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "qa", "renders", "blueprint_osterra.png")

# name: (x, y, kind, label)  kind: start town gym1..gym8 league cult cave island
NODES = {
 "Siltbarrow": (720, 930, "start", "SILTBARROW\nstart"),
 "Galenabarrow": (560, 800, "gym", "GALENABARROW\nGym 1 Rock"),
 "Cobaltreach": (330, 660, "gym", "COBALTREACH\nGym 2 Fire/Steel"),
 "Talclock": (230, 470, "gym", "TALCLOCK\nGym 3 Water/Ice"),
 "Sedgelanding": (480, 360, "gym", "SEDGELANDING\nGym 4 Poison/Grass"),
 "Marlmills": (800, 440, "gym", "MARLMILLS\nGym 5 Electric/Psychic"),
 "Sedgefell": (1230, 190, "gym", "SEDGEFELL\nGym 6 Ice/Ghost"),
 "Loamcut": (1340, 450, "gym", "LOAMCUT\nGym 7 Ground/Dragon"),
 "Pyritehollow": (930, 230, "gym", "PYRITEHOLLOW\nGym 8 Dark/Steel"),
 "Pellucid Hall": (800, 90, "league", "PELLUCID HALL\nElite Four + Alvin Lloyd"),
 "Drossmouth": (1020, 640, "cult", "DROSSMOUTH\nOrder of the One Door"),
 "Saltglass Sub-Basin": (810, 600, "cave", "SALTGLASS SUB-BASIN\nfinale dungeon"),
 "Brine Isles": (130, 880, "island", "BRINE ISLES\nTapus"),
 "Ember Atoll": (70, 640, "island", "EMBER ATOLL\nbirds / beasts"),
 "Frost Skerries": (110, 250, "island", "FROST SKERRIES\nKyurem / ice legends"),
 "Titan Reef": (400, 990, "island", "TITAN REEF\nKyogre / Groudon"),
 "Sunken Annex 9": (1120, 980, "island", "SUNKEN ANNEX 9\nMewtwo / Type: Null"),
 "Gale Spire": (1520, 720, "island", "GALE SPIRE\nRayquaza / sky"),
 "Lantern Cays": (1500, 260, "island", "LANTERN CAYS\ndream / moon legends"),
}
ROUTES = [
 ("Siltbarrow", "Galenabarrow", "Route 1"), ("Galenabarrow", "Cobaltreach", "Route 2"),
 ("Cobaltreach", "Talclock", "Route 3"), ("Talclock", "Sedgelanding", "Route 4"),
 ("Sedgelanding", "Marlmills", "Route 5"), ("Marlmills", "Pyritehollow", "Route 6"),
 ("Pyritehollow", "Sedgefell", "Route 7"), ("Marlmills", "Loamcut", "Route 8"),
 ("Loamcut", "Sedgefell", "Route 9"), ("Pyritehollow", "Pellucid Hall", "Victory Road"),
 ("Marlmills", "Saltglass Sub-Basin", "Rift Descent"), ("Loamcut", "Drossmouth", "Slag Road"),
 ("Galenabarrow", "Siltbarrow", ""), ("Drossmouth", "Saltglass Sub-Basin", "Cult Stair"),
]
SEA = [("Siltbarrow", "Titan Reef"), ("Cobaltreach", "Ember Atoll"), ("Siltbarrow", "Brine Isles"),
       ("Talclock", "Frost Skerries"), ("Siltbarrow", "Sunken Annex 9"), ("Loamcut", "Gale Spire"),
       ("Sedgefell", "Lantern Cays")]
COL = {"start": (60, 200, 90), "gym": (240, 200, 60), "league": (230, 80, 200), "cult": (170, 90, 230),
       "cave": (230, 120, 60), "island": (120, 220, 240)}

LAND = [(560, 940), (700, 990), (900, 960), (1040, 900), (1200, 800), (1420, 700), (1440, 520), (1420, 300), (1300, 130),
        (1100, 60), (900, 30), (700, 30), (520, 90), (330, 200), (180, 380), (160, 560), (230, 760), (380, 900)]


def font(s):
    for p in ("/System/Library/Fonts/Menlo.ttc", "/System/Library/Fonts/Helvetica.ttc"):
        try:
            return ImageFont.truetype(p, s)
        except Exception:
            pass
    return ImageFont.load_default()


def main():
    img = Image.new("RGB", (1600, 1080), (24, 60, 110))
    d = ImageDraw.Draw(img)
    for i in range(0, 1600, 80):
        d.line([(i, 0), (i, 1080)], fill=(30, 70, 120))
    for j in range(0, 1080, 80):
        d.line([(0, j), (1600, j)], fill=(30, 70, 120))
    d.polygon(LAND, fill=(150, 160, 110), outline=(220, 220, 180))
    # the rupture: dark scar through the basin
    d.polygon([(700, 420), (860, 410), (900, 520), (1060, 620), (980, 700), (800, 660), (720, 540)], fill=(70, 50, 60))
    d.text((730, 520), "THE RUPTURE\n(Saltglass Basin)", fill=(235, 220, 200), font=font(15))
    for a, b in SEA:
        pa, pb = NODES[a], NODES[b]
        d.line([(pa[0], pa[1]), (pb[0], pb[1])], fill=(210, 235, 250), width=2)
    for a, b, lab in ROUTES:
        pa, pb = NODES[a], NODES[b]
        d.line([(pa[0], pa[1]), (pb[0], pb[1])], fill=(250, 240, 200), width=5)
        if lab:
            d.text(((pa[0] + pb[0]) // 2 - 28, (pa[1] + pb[1]) // 2 - 16), lab, fill=(40, 30, 20), font=font(13))
    for n, (x, y, k, lab) in NODES.items():
        r = 20 if k != "island" else 24
        d.ellipse([x - r, y - r, x + r, y + r], fill=COL[k], outline=(20, 20, 20), width=3)
        d.multiline_text((x - 70, y + r + 4), lab, fill=(255, 255, 255), font=font(14), spacing=2)
    d.text((20, 14), "OSTERRA, full region blueprint (north is up). Gold = gym town, white lines = sea routes, cream = land routes",
           fill=(255, 255, 255), font=font(18))
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    img.save(OUT)
    print(OUT)


if __name__ == "__main__":
    main()
