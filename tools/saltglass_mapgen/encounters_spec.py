#!/usr/bin/env python3
"""Osterra wild encounter tables, merged into src/data/wild_encounters.json.

Land slots have fixed weights [20,20,10,10,10,10,5,5,4,4,1,1]; list 12 (species, min, max).
Run from repo root:  python3 tools/saltglass_mapgen/encounters_spec.py
"""
import json
import os

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
PATH = os.path.join(ROOT, "src", "data", "wild_encounters.json")

TABLES = {
    "MAP_GORSEFORD_TRAIL": ("gGorsefordTrail", 20, [
        ("ROOKIDEE", 2, 4), ("POOCHYENA", 2, 4), ("LOTAD", 2, 3), ("NACLI", 2, 4),
        ("ROOKIDEE", 3, 5), ("POOCHYENA", 3, 5), ("SHINX", 3, 4), ("TADBULB", 3, 4),
        ("LOTAD", 4, 5), ("NACLI", 4, 5), ("SHINX", 5, 5), ("TADBULB", 5, 5)]),
    "MAP_GALENA_SEAM_CAVERN": ("gGalenaSeamCavern", 10, [
        ("ZUBAT", 6, 8), ("ROGGENROLA", 6, 8), ("ARON", 6, 8), ("WOOPER_PALDEA", 6, 8),
        ("ZUBAT", 8, 10), ("ROGGENROLA", 8, 10), ("ARON", 8, 10), ("WOOPER_PALDEA", 8, 10),
        ("ROGGENROLA", 9, 10), ("ARON", 9, 10), ("TORKOAL", 9, 10), ("TORKOAL", 9, 10)]),
    "MAP_PUMICE_TERRACE": ("gPumiceTerrace", 20, [
        ("NUMEL", 11, 13), ("WATTREL", 11, 13), ("MUDBRAY", 11, 13), ("HOUNDOUR", 11, 13),
        ("NUMEL", 13, 15), ("WATTREL", 13, 15), ("MUDBRAY", 13, 15), ("HOUNDOUR", 13, 15),
        ("SHROOMISH", 14, 16), ("SHROOMISH", 14, 16), ("BRELOOM", 15, 16), ("BRELOOM", 15, 16)]),
}


import sys as _sys
_sys.path.insert(0, os.path.dirname(__file__))
import world2 as _w2  # noqa: E402
TABLES.update(_w2.ENCOUNTERS)


NIGHT_POOLS = (  # nocturnal species by level band
    (15, ["HOOTHOOT", "ZUBAT", "GASTLY", "ODDISH", "SPINARAK", "HOOTHOOT"]),
    (35, ["NOCTOWL", "MURKROW", "MISDREAVUS", "SHUPPET", "DUSKULL", "NOIBAT"]),
    (999, ["HAUNTER", "CROBAT", "BANETTE", "DUSCLOPS", "NOIVERN", "HONCHKROW"]),
)
NIGHT_SLOTS = (2, 3, 6, 7, 10, 11)


def night_table(mons):
    lvl = max(b for _, _, b in mons)
    pool = next(p for cap, p in NIGHT_POOLS if lvl <= cap)
    out = list(mons)
    for k, slot in enumerate(NIGHT_SLOTS):
        _, a, b = out[slot]
        out[slot] = (pool[k % len(pool)], a, b)
    return out


def land(mons, rate):
    return {"encounter_rate": rate,
            "mons": [{"min_level": a, "max_level": b, "species": f"SPECIES_{s}"} for s, a, b in mons]}


def main():
    j = json.load(open(PATH))
    grp = next(g for g in j["wild_encounter_groups"] if g["label"] == "gWildMonHeaders")
    ours = set(TABLES) | set(_w2.WATER_ENC)
    enc = [e for e in grp["encounters"] if e.get("map") not in ours]
    by_map = {}
    for mp, (label, rate, mons) in TABLES.items():
        by_map[mp] = {"map": mp, "base_label": label, "land_mons": land(mons, rate)}
    for mp, (label, mons) in _w2.WATER_ENC.items():
        e = by_map.setdefault(mp, {"map": mp, "base_label": label})
        e["water_mons"] = {"encounter_rate": 4,
                           "mons": [{"min_level": a, "max_level": b, "species": f"SPECIES_{sp}"} for sp, a, b in mons]}
    enc += list(by_map.values())
    nights = 0
    for mp, (label, rate, mons) in TABLES.items():          # night tables for outdoor maps
        if any(k in mp for k in ("CAVERN", "SANCTUM", "CAVE")):
            continue
        enc.append({"map": mp, "base_label": label + "_Night", "land_mons": land(night_table(mons), rate)})
        nights += 1
    grp["encounters"] = enc
    json.dump(j, open(PATH, "w"), indent=2)
    open(PATH, "a").write("\n")
    print(f"merged {len(TABLES)} Osterra encounter tables, {nights} night tables")


if __name__ == "__main__":
    main()
