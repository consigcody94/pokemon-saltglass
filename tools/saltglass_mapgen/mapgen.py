#!/usr/bin/env python3
"""Generate Osterra maps by cloning vanilla pokeemerald-expansion maps.

Each map in world_spec.MAPS reuses a vanilla layout (no new tile art), gets
its own map.json, scripts.inc, warps, connections and events, and is
registered in data/maps/map_groups.json under gMapGroup_Osterra.

Run from the repo root:  python3 tools/saltglass_mapgen/mapgen.py
Idempotent: regenerates every Osterra map from the spec each run.
"""
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
import world_spec as W  # noqa: E402
import field_supplies
import kit  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
MAPS_DIR = os.path.join(ROOT, "data", "maps")
GROUP = "gMapGroup_Osterra"


def snake(name):
    s = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name)
    return s.upper()


def map_id(name):
    return "MAP_" + snake(name)


def load(path):
    with open(path) as f:
        return json.load(f)


def dump(path, obj):
    with open(path, "w") as f:
        json.dump(obj, f, indent=2)
        f.write("\n")


def build_map(spec):
    tmpl = load(os.path.join(kit.template_dir(spec["template"]), "map.json"))
    m = dict(tmpl)
    m["id"] = map_id(spec["name"])
    m["name"] = spec["name"]
    m["layout"] = spec.get("layout", tmpl["layout"])
    m["music"] = spec.get("music", tmpl["music"])
    m["region_map_section"] = spec.get("mapsec", tmpl["region_map_section"])
    m["show_map_name"] = spec.get("show_map_name", tmpl.get("show_map_name", True))
    for k in ("weather", "map_type", "allow_running", "allow_cycling", "allow_escaping"):
        if k in spec:
            m[k] = spec[k]

    # connections
    conns = spec.get("connections")
    m["connections"] = (
        [{"map": map_id(c[0]), "offset": c[2], "direction": c[1]} for c in conns] if conns else None
    )

    # warps: list of (template_warp_index, dest_map_name, dest_warp_id)
    warps = []
    for tidx, dest, did in spec.get("warps", []):
        tw = tmpl["warp_events"][tidx]
        warps.append(
            {
                "x": tw["x"],
                "y": tw["y"],
                "elevation": tw["elevation"],
                "dest_map": map_id(dest),
                "dest_warp_id": str(did),
            }
        )
    for x, y, dest, did in spec.get("warps_xy", []):
        warps.append({"x": x, "y": y, "elevation": 3, "dest_map": map_id(dest), "dest_warp_id": str(did)})
    m["warp_events"] = warps

    # events
    keep = spec.get("keep_objects", [])  # template object indexes to keep verbatim
    objs = []
    for k in keep:
        over = {}
        if isinstance(k, tuple):
            k, over = k
        if isinstance(k, int):
            o = dict(tmpl["object_events"][k])
        else:
            hit = [o for o in tmpl["object_events"] if k in o["script"]]
            if not hit:
                raise SystemExit(f"{spec['name']}: no template object matching {k!r}")
            o = dict(hit[0])
        o.update(over)
        objs.append(o)
    for o in spec.get("objects", []):
        obj = {
            "graphics_id": o["gfx"],
            "x": o["x"],
            "y": o["y"],
            "elevation": o.get("elev", 3),
            "movement_type": o.get("move", "MOVEMENT_TYPE_FACE_DOWN"),
            "movement_range_x": o.get("rx", 0),
            "movement_range_y": o.get("ry", 0),
            "trainer_type": o.get("trainer_type", "TRAINER_TYPE_NONE"),
            "trainer_sight_or_berry_tree_id": str(o.get("sight", 0)),
            "script": o["script"],
            "flag": o.get("flag", "0"),
        }
        if "local_id" in o:
            obj["local_id"] = o["local_id"]
        objs.append(obj)
    m["object_events"] = objs

    keep_bg = spec.get("keep_bg", [])
    bgs = []
    for k in keep_bg:
        over = {}
        if isinstance(k, tuple):
            k, over = k
        b = dict(tmpl["bg_events"][k])
        b.update(over)
        bgs.append(b)
    for b in spec.get("signs", []):
        bgs.append(
            {
                "type": "sign",
                "x": b["x"],
                "y": b["y"],
                "elevation": b.get("elev", 0),
                "player_facing_dir": "BG_EVENT_PLAYER_FACING_ANY",
                "script": b["script"],
            }
        )
    m["bg_events"] = bgs

    coords = []
    for c in spec.get("coords", []):
        coords.append(
            {
                "type": "trigger",
                "x": c["x"],
                "y": c["y"],
                "elevation": c.get("elev", 3),
                "var": c["var"],
                "var_value": str(c["value"]),
                "script": c["script"],
            }
        )
    coords += [dict(c) for c in spec.get("raw_coords", [])]   # template coord events, already renamed
    m["coord_events"] = coords
    return m


def write_map(spec):
    d = os.path.join(MAPS_DIR, spec["name"])
    os.makedirs(d, exist_ok=True)
    m = build_map(spec)
    supply = field_supplies.place(m)
    from night_shift import ward_post
    scripts = ward_post(m, spec.get("scripts", f"{spec['name']}_MapScripts::\n\t.byte 0\n") + supply)
    from street_life import finish
    scripts = finish(m, scripts)
    dump(os.path.join(d, "map.json"), m)
    with open(os.path.join(d, "scripts.inc"), "w") as f:
        f.write(scripts)
    # remove stale generated files from a previous run so the build regenerates them
    for stale in ("header.inc", "events.inc", "connections.inc"):
        p = os.path.join(d, stale)
        if os.path.exists(p):
            os.remove(p)


MAPSECS = [
    ("MAPSEC_SILTBARROW", "SILTBARROW", 20, 14),
    ("MAPSEC_GORSEFORD_TRAIL", "GORSEFORD TRAIL", 21, 14),
    ("MAPSEC_GALENABARROW", "GALENABARROW", 22, 14),
    ("MAPSEC_GALENA_SEAM_CAVERN", "GALENA SEAM", 23, 14),
    ("MAPSEC_PUMICE_TERRACE", "PUMICE TERRACE", 24, 14),
    ("MAPSEC_COBALTREACH", "COBALTREACH", 25, 14),
    ("MAPSEC_SANCTUM", "SANCTUM", 26, 14),
    ("MAPSEC_CHOOSING_HALL", "CHOOSING HALL", 27, 14),
]


def register_mapsecs():
    path = os.path.join(ROOT, "src", "data", "region_map", "region_map_sections.json")
    j = load(path)
    have = {s["id"] for s in j["map_sections"]}
    for sid, name, x, y in MAPSECS:
        if sid not in have:
            j["map_sections"].append({"id": sid, "name": name, "x": x, "y": y, "width": 1, "height": 1})
    dump(path, j)


def register_scripts(names):
    inc = os.path.join(ROOT, "data", "osterra_map_scripts.inc")
    with open(inc, "w") as f:
        f.write("@ Auto-generated by tools/saltglass_mapgen/mapgen.py. Do not edit.\n")
        f.write('\t.include "data/osterra_common.inc"\n')
        for n in names:
            f.write(f'\t.include "data/maps/{n}/scripts.inc"\n')
    es = os.path.join(ROOT, "data", "event_scripts.s")
    line = '\t.include "data/osterra_map_scripts.inc"\n'
    text = open(es).read()
    if line not in text:
        # Must sit outside the `.if IS_FRLG ... .endif` block that holds FRLG map scripts.
        anchor = '\t.include "data/maps/SevenIsland_SevaultCanyon_House_Frlg/scripts.inc"\n'
        i = text.index(anchor) + len(anchor)
        j = text.index(".endif\n", i) + len(".endif\n")
        open(es, "w").write(text[:j] + line + text[j:])


def register(names):
    path = os.path.join(MAPS_DIR, "map_groups.json")
    g = load(path)
    if GROUP not in g["group_order"]:
        g["group_order"].append(GROUP)
    g[GROUP] = list(names)
    dump(path, g)


def main():
    names = []
    for spec in W.MAPS:
        write_map(spec)
        names.append(spec["name"])
    register(names)
    register_mapsecs()
    register_scripts(names)
    print(f"generated {len(names)} maps in {GROUP}")


if __name__ == "__main__":
    main()
