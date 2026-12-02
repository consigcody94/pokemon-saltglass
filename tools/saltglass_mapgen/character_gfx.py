"""Give every named Osterra character their own sprite (OBJ_EVENT_GFX_SG_<KEY>, tools/art/characters.py).

Runs last in world_spec. Handles objects defined in specs and objects kept from vanilla templates."""
import json
import os
import re

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
LEADERS = {"Galenabarrow": "MARGOT", "Cobaltreach": "RAJIV", "Basaltholm": "SHERRI", "Sedgelanding": "SHAWN",
           "Marlmills": "PAUL", "Gypsumwick": "MIRIAM", "Loamcut": "JINGBAI", "Pyritehollow": "OZAN"}
VANILLA_LEADER_GFX = {"ROXANNE", "BRAWLY", "WATTSON", "FLANNERY", "NORMAN", "WINONA", "TATE", "LIZA", "JUAN",
                      "SIDNEY", "PHOEBE", "GLACIA", "DRAKE", "STEVEN", "WALLACE"}
BY_SCRIPT = [  # regex on the script label -> character key
    (r"_E0$", "ERNEST"), (r"_E1$", "JOYCE"), (r"_E2$", "HEINZ"), (r"_E3$", "ISIDORE"), (r"Champion", "LLOYD"),
    (r"Miriam", "MIRIAM"), (r"Vivek", "VIVEK"), (r"Wolfgang", "WOLFGANG"), (r"Tanaka", "TANAKA"), (r"Giles", "GILES"),
    (r"Doorkeeper", "DOORKEEPER"), (r"Archivist", "ARCHIVIST"), (r"Registry", "REGISTRY"),
    (r"Stationmaster", "STATIONMASTER"), (r"Caretaker", "CARETAKER"), (r"Warden(?!Off|On|End)", "WARDEN"),
    (r"BARRETT|VINCE|Acolyte", "ORDER"), (r"Maureen", "MAUREEN"),
]


def _town_of(mapname):
    m = re.match(r"([A-Z][a-z]+)", mapname)
    return m.group(1) if m else ""


def _pick(mapname, script, gfx):
    g = gfx.replace("OBJ_EVENT_GFX_", "")
    if "Gym" in mapname and (g in VANILLA_LEADER_GFX or re.search(r"Leader|Margot|Rajiv", script)):
        key = LEADERS.get(_town_of(mapname))
        if key:
            return key
    for pat, key in BY_SCRIPT:
        if re.search(pat, script):
            return key
    return None


def apply(MAPS):
    n = 0
    for m in MAPS:
        name = m["name"]
        for o in m.get("objects", []):
            key = _pick(name, o.get("script", ""), o.get("gfx", ""))
            if key:
                o["gfx"] = f"OBJ_EVENT_GFX_SG_{key}"
                n += 1
        keep = m.get("keep_objects")
        if keep:
            import kit
            tmpl = json.load(open(os.path.join(kit.template_dir(m["template"]), "map.json")))["object_events"]
            out = []
            for k in keep:
                over = {}
                if isinstance(k, tuple):
                    k, over = k
                    over = dict(over)
                src = tmpl[k] if isinstance(k, int) else next((o for o in tmpl if k in o["script"]), None)
                if src is not None:
                    key = _pick(name, over.get("script", src["script"]), src["graphics_id"])
                    if key:
                        over["graphics_id"] = f"OBJ_EVENT_GFX_SG_{key}"
                        n += 1
                out.append((k, over) if over else k)
            m["keep_objects"] = out
    return n
