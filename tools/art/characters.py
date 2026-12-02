#!/usr/bin/env python3
"""Unique overworld sprites for every named Osterra character (OBJ_EVENT_GFX_SG_<KEY>).

Each is a generic NPC body recoloured with its own palette (skin protected), so no leader,
Elite Four member, Champion or story character uses an Emerald character sprite.
Run: python3 tools/art/characters.py"""
import os
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(__file__))
import osterra_recolor as rc  # noqa: E402
import player_sprites as ps  # noqa: E402

PEOPLE = os.path.join(ps.G, "object_events", "pics", "people")
BASE_PAL = {"woman_5": "npc_2", "man_3": "npc_2", "man_5": "npc_2", "black_belt": "npc_3", "beauty": "npc_3",
            "man_1": "npc_3", "man_2": "npc_3", "gentleman": "npc_3", "woman_2": "npc_3", "hiker": "npc_1",
            "psychic_m": "npc_4", "swimmer_f": "npc_2", "expert_m": "npc_4", "expert_f": "npc_4", "hex_maniac": "npc_4"}
CHARACTERS = [  # key, base body
    ("MARGOT", "woman_5"), ("RAJIV", "black_belt"), ("SHERRI", "beauty"), ("SHAWN", "man_1"),
    ("PAUL", "psychic_m"), ("ARNOLD", "gentleman"), ("JINGBAI", "hiker"), ("OZAN", "expert_m"),
    ("ERNEST", "black_belt"), ("JOYCE", "hex_maniac"), ("HEINZ", "gentleman"), ("ISIDORE", "man_3"),
    ("LLOYD", "man_5"), ("VIVEK", "man_2"), ("WOLFGANG", "man_3"), ("TANAKA", "man_5"), ("GILES", "man_2"),
    ("DOORKEEPER", "man_5"), ("ARCHIVIST", "expert_m"), ("REGISTRY", "gentleman"), ("STATIONMASTER", "man_1"),
    ("CARETAKER", "woman_2"), ("WARDEN", "man_3"), ("ORDER", "hex_maniac"), ("MAUREEN", "expert_f"),
    ("MIRIAM", "beauty"),   # gym 6 leader (replaced ARNOLD; his entry stays so tags do not shift)
]
TAG0 = 0x11A0


def main():
    for k, (key, body) in enumerate(CHARACTERS):
        src = Image.open(os.path.join(PEOPLE, f"{body}.png"))
        pal_path = os.path.join(ps.OWPAL, f"{BASE_PAL[body]}.pal")
        base = ps.read_pal(pal_path + ".orig" if os.path.exists(pal_path + ".orig") else pal_path)
        rules = rc.seeded_rules("char:" + key)
        cols = [base[0]] + [rc.shift(c, rules, True) for c in base[1:]]
        if key == "MIRIAM":  # Water-based greasepaint, worn onstage.
            cols[1:4] = [(169, 224, 241), (113, 183, 217), (74, 133, 182)]
            cols[8:11] = [(91, 163, 221), (54, 101, 168), (41, 59, 125)]
            cols[5:8] = [(252, 216, 161), (180, 104, 125), (97, 55, 91)]
        fname = f"sg_{key.lower()}"
        flat = []
        for c in cols:
            flat += list(c)
        im = src.copy()
        im.putpalette(flat + [0] * (768 - len(flat)))
        im.save(os.path.join(PEOPLE, f"{fname}.png"), bits=4)
        ps.write_pal(os.path.join(ps.OWPAL, f"{fname}.pal"), cols)
        ps.register_npc("Sg" + key.title().replace("_", ""), f"SG_{key}", fname, TAG0 + k)
    print("characters", len(CHARACTERS))


if __name__ == "__main__":
    main()
