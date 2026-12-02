#!/usr/bin/env python3
"""Static checks for Osterra maps (run from repo root).

1. Every warp destination map exists and dest_warp_id is in range.
2. Warps are reciprocal where the destination warp points back at the source map.
3. Connections are symmetric (A right -> B implies B left -> A, offsets negate).
4. Object scripts referenced in map.json exist as labels in that map's scripts.inc
   (or elsewhere in the repo for kept vanilla scripts).
5. Banned stock names do not appear in Osterra scripts.
"""
import json
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.dirname(__file__))
import namegen  # noqa: E402

MAPS = os.path.join(ROOT, "data", "maps")
OPP = {"up": "down", "down": "up", "left": "right", "right": "left"}


def snake(n):
    return "MAP_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", n).upper()


def main():
    groups = json.load(open(os.path.join(MAPS, "map_groups.json")))
    names = groups["gMapGroup_Osterra"]
    ids = {}
    all_ids = {}
    for g, lst in groups.items():
        if g == "group_order":
            continue
        for n in lst:
            all_ids[snake(n) if False else json.load(open(os.path.join(MAPS, n, "map.json")))["id"]] = n
    for n in names:
        ids[json.load(open(os.path.join(MAPS, n, "map.json")))["id"]] = n
    errs = []
    maps = {n: json.load(open(os.path.join(MAPS, n, "map.json"))) for n in names}
    scripts_all = None
    for n, m in maps.items():
        for i, w in enumerate(m["warp_events"]):
            d = w["dest_map"]
            if d not in all_ids:
                errs.append(f"{n} warp {i}: unknown dest {d}")
                continue
            dn = all_ids[d]
            dm = maps.get(dn) or json.load(open(os.path.join(MAPS, dn, "map.json")))
            did = int(w["dest_warp_id"])
            if did >= len(dm["warp_events"]):
                errs.append(f"{n} warp {i}: dest warp id {did} out of range for {dn} ({len(dm['warp_events'])})")
                continue
            back = dm["warp_events"][did]["dest_map"]
            if dn == n or n.startswith("Sanctum"):
                continue  # intentional self-link (cavern ladders) / one-way sanctum exits
            if dn in maps and back != m["id"]:
                errs.append(f"{n} warp {i} -> {dn}[{did}] does not return to {m['id']} (returns {back})")
        for c in m["connections"] or []:
            tn = ids.get(c["map"]) or all_ids.get(c["map"])
            if not tn:
                errs.append(f"{n}: unknown connection map {c['map']}")
                continue
            tm = maps.get(tn)
            if not tm:
                continue
            ok = any(x["map"] == m["id"] and x["direction"] == OPP[c["direction"]] and x["offset"] == -c["offset"]
                     for x in tm["connections"] or [])
            if not ok:
                errs.append(f"{n} {c['direction']} -> {tn}: no symmetric connection (offset {c['offset']})")
        inc = open(os.path.join(MAPS, n, "scripts.inc")).read()
        labels = set(re.findall(r"^(\w+)::?", inc, re.M))
        for o in m["object_events"]:
            s = o["script"]
            if s in labels or s.startswith("Common_") or s.startswith("CableClub_"):
                continue
            if scripts_all is None:
                scripts_all = subprocess.run(["grep", "-rhoE", r"^\w+::", os.path.join(ROOT, "data")],
                                             capture_output=True, text=True).stdout
            if s not in ("0x0", "0") and s + "::" not in scripts_all:
                errs.append(f"{n}: object script {s} not found")
        bad = namegen.check_text(inc)
        if bad:
            errs.append(f"{n}: banned names in scripts: {bad}")
    print(f"checked {len(names)} maps")
    for e in errs:
        print("ERROR", e)
    sys.exit(1 if errs else 0)


if __name__ == "__main__":
    main()
