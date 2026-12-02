"""Import Emerald's puzzle gyms (tiles, puzzle scripts, switches, triggers) as Osterra gyms.

Each vanilla gym keeps its engine puzzle; its leader becomes the Osterra leader (badge, TM,
Crystallization ace), its trainers become new Osterra gym trainers (names from namegen, saved in
gym_trainer_names.json), its statues/guide talk about Osterra, and every label, map id and
vanilla trainer id inside the scripts is renamed.
"""
import json
import os
import re

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
MAPS_DIR = os.path.join(ROOT, "data", "maps")

CONFIG = {  # town -> [(vanilla map, new map)], first entry is the floor the town door opens on
    "Basaltholm": [("SootopolisCity_Gym_1F", "BasaltholmGym"), ("SootopolisCity_Gym_B1F", "BasaltholmGymB1F")],
    "Sedgelanding": [("FortreeCity_Gym", "SedgelandingGym")],
    "Marlmills": [("MauvilleCity_Gym", "MarlmillsGym")],
    "Gypsumwick": [("DewfordTown_Gym", "GypsumwickGym")],
    "Loamcut": [("LavaridgeTown_Gym_1F", "LoamcutGym"), ("LavaridgeTown_Gym_B1F", "LoamcutGymB1F")],
    "Pyritehollow": [("MossdeepCity_Gym", "PyritehollowGym")],
}
VANILLA_TOWN = {"SootopolisCity": "MAP_SOOTOPOLIS_CITY", "FortreeCity": "MAP_FORTREE_CITY",
                "MauvilleCity": "MAP_MAUVILLE_CITY", "DewfordTown": "MAP_DEWFORD_TOWN",
                "LavaridgeTown": "MAP_LAVARIDGE_TOWN", "MossdeepCity": "MAP_MOSSDEEP_CITY"}
VANILLA_NAMES = {v for floors in CONFIG.values() for v, _ in floors}
LEADER_GFX = ("WATTSON", "WINONA", "BRAWLY", "JUAN", "FLANNERY", "TATE", "LIZA")
CLASS = {  # town -> (trainer class, [pic M, pic F])
    "Basaltholm": ("Swimmer M", ["Swimmer M", "Swimmer F"]), "Sedgelanding": ("Aroma Lady", ["Aroma Lady", "Aroma Lady"]),
    "Marlmills": ("Guitarist", ["Guitarist", "Psychic F"]), "Gypsumwick": ("Hex Maniac", ["Psychic M", "Hex Maniac"]),
    "Loamcut": ("Hiker", ["Hiker", "Battle Girl"]), "Pyritehollow": ("Gentleman", ["Gentleman", "Expert F"]),
}


# Each guide teaches the room's actual puzzle; the leader's final line belongs to that town.
ROOM_LINES = {
    "Basaltholm": ("Cross every thin ice tile once.\\nSave the stairs for last.", "Hear that crack? Stand your ground.", "Even the tide gives ground."),
    "Sedgelanding": ("Push a gate at its tip to turn it.\\nThe post in the middle stays put.", "Nothing in my bog grows alone.", "Look at that. New growth."),
    "Marlmills": ("A switch opens one circuit and\\ncloses another. Watch both rails.", "Let's see what your circuit carries.", "You kept the lights on."),
    "Gypsumwick": ("Beat a trainer to widen your light.\\nRemember the way back.", "Now put out the light. Listen.", "Still here when the dark lifts."),
    "Loamcut": ("Some vents drop you a floor.\\nThe updrafts bring you back.", "Mind your footing. I'm not waiting.", "Solid ground. You earned it."),
    "Pyritehollow": ("Watch the statues when you switch\\nthe floor. Their paths move too.", "A locked gate cuts both ways.", "That gate is yours to open."),
}

def map_id(name):
    """Real id: vanilla maps from their map.json, generated maps via mapgen's own rule."""
    import kit
    p = os.path.join(kit.template_dir(name), "map.json")
    if name in VANILLA_NAMES and os.path.exists(p):
        return json.load(open(p))["id"]
    return "MAP_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).upper()   # same rule as mapgen.snake


def load(name):
    import kit
    return json.load(open(os.path.join(kit.template_dir(name), "map.json")))


def trainer_slots(town):
    return sum(1 for van, _ in CONFIG[town] for o in load(van)["object_events"]
               if o.get("trainer_type", "TRAINER_TYPE_NONE") != "TRAINER_TYPE_NONE")


_NAMES = None


def names_for(town):
    """Deterministic slice of the saved generated names for this town's gym trainers."""
    global _NAMES
    if _NAMES is None:
        _NAMES = json.load(open(os.path.join(HERE, "gym_trainer_names.json")))
    start = 0
    for t in CONFIG:
        n = trainer_slots(t)
        if t == town:
            return _NAMES[start:start + n]
        start += n
    return []


def add_trainers(T, trainer, mon, gyms, type_pool):
    for town in CONFIG:
        b, leader, pic, gts, team, *_ = gyms[town]
        cls, pics = CLASS[town]
        pool = type_pool[town]
        lv = team[0][1]
        for k, nm in enumerate(names_for(town)):
            T.append(trainer(f"TRAINER_OST_{nm}", nm, cls, pics[k % 2], "Male" if k % 2 == 0 else "Female",
                             [mon(pool[k % 3], lv - 4 + k % 3), mon(pool[(k + 1) % 3], lv - 3)]))


def text(label, *paras):
    return f'{label}:\n\t.string "' + "\\p".join(paras) + '$"\n\n'


def build_specs(town, door_idx, gym):
    b, leader, pic, gts, team, tm, line, typewords = gym
    floors = CONFIG[town]
    rename = {van: new for van, new in floors}
    names = names_for(town)
    first = floors[0][1]
    extra = "\n\tgiveitem ITEM_HM_SURF" if b == 3 else ""
    extra += "\n\tgiveitem ITEM_HM_FLY" if b == 6 else ""
    specs, slot = [], 0
    for van, new in floors:
        tmpl = load(van)
        import kit
        raw = open(os.path.join(kit.template_dir(van), "scripts.inc")).read()
        # vanilla trainer ids used by this floor's trainer objects, and the leader's
        tmap = {}
        for o in tmpl["object_events"]:
            mlab = re.search(re.escape(o["script"]) + r"::\s*\n(.*?)(?:\n\n|\Z)", raw, re.S)
            ids = re.findall(r"trainerbattle_\w+ (TRAINER_\w+)", mlab.group(1)) if mlab else []
            if o.get("trainer_type", "TRAINER_TYPE_NONE") != "TRAINER_TYPE_NONE" and ids:
                tmap.setdefault(ids[0], None)
        for vid in list(tmap):
            tmap[vid] = f"TRAINER_OST_{names[slot]}" if slot < len(names) else "TRAINER_NONE"
            slot += 1
        lead_ids = set(re.findall(r"trainerbattle_\w+ (TRAINER_(?:WATTSON|WINONA|BRAWLY|JUAN|FLANNERY|TATE_AND_LIZA)\w*)", raw))
        for vid in lead_ids:
            tmap[vid] = f"TRAINER_LEADER_{leader}"
        s = raw
        for v2, n2 in sorted(rename.items(), key=lambda kv: -len(kv[0])):
            s = s.replace(v2, n2).replace(map_id(v2), map_id(n2))
        # shared helper labels across floors (e.g. LavaridgeTown_Gym_EventScript_*)
        base = re.sub(r"_(1F|B1F)$", "", floors[0][0])
        if base != floors[0][0]:
            s = re.sub(r"\b" + re.escape(base) + r"_(?!1F|B1F)", f"{first}Common_", s)
        for vid in sorted(tmap, key=len, reverse=True):
            s = re.sub(r"\b" + vid + r"\b", tmap[vid], s)
        defeated_flags = sorted(set(re.findall(r"FLAG_DEFEATED_\w+_GYM", raw)))
        n = new
        S = s + "\n"
        if van == floors[0][0] or any(o.get("graphics_id", "").replace("OBJ_EVENT_GFX_", "") in LEADER_GFX for o in tmpl["object_events"]):
            S += f"""{n}_EventScript_OstLeader::
	trainerbattle_single TRAINER_LEADER_{leader}, {n}_Text_OstIntro, {n}_Text_OstDefeat, {n}_EventScript_OstDefeated, NO_MUSIC
	msgbox {n}_Text_OstPost, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_OstDefeated::
	message {n}_Text_OstBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE0{b}_GET
""" + "".join(f"\tsetflag {f}\n" for f in defeated_flags) + f"""	giveitem {tm}{extra}
	msgbox {n}_Text_OstPost, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_OstGuide::
	msgbox {n}_Text_OstGuide, MSGBOX_NPC
	end

{n}_EventScript_OstStatue::
	msgbox {n}_Text_OstStatue, MSGBOX_SIGN
	end

""" + text(f"{n}_Text_OstIntro", f"I am {leader}. {line}", ROOM_LINES[town][1]) \
              + text(f"{n}_Text_OstDefeat", ROOM_LINES[town][2]) \
              + text(f"{n}_Text_OstBadge", f"{{PLAYER}} received badge number {b}\\nfrom {leader}!") \
              + text(f"{n}_Text_OstPost", "Put that TM to work out there.") \
              + text(f"{n}_Text_OstGuide", ROOM_LINES[town][0]) \
              + text(f"{n}_Text_OstStatue", f"{town.upper()} POKeMON GYM\\nLEADER: {leader}")
        # trainer scripts for this floor
        for vid, oid in tmap.items():
            if not oid.startswith("TRAINER_OST_"):
                continue
            nm = oid[len("TRAINER_OST_"):]
            S += (f"{n}_EventScript_{nm}::\n\ttrainerbattle_single {oid}, {n}_Text_{nm}Intro, {n}_Text_{nm}Defeat\n"
                  f"\tmsgbox {n}_Text_{nm}Post, MSGBOX_AUTOCLOSE\n\tend\n\n")
            S += text(f"{n}_Text_{nm}Intro", f"{leader}'s floor is half the fight.\\nI'm the other half.")
            S += text(f"{n}_Text_{nm}Defeat", "Fair enough.")
            S += text(f"{n}_Text_{nm}Post", f"{typewords}. Plan for both.")
        # objects: keep all, retarget leader / trainers / guide; hide the second Mossdeep leader
        keep = []
        for k, o in enumerate(tmpl["object_events"]):
            g = o.get("graphics_id", "").replace("OBJ_EVENT_GFX_", "")
            over = {"script": o["script"]}
            for v2, n2 in rename.items():
                over["script"] = over["script"].replace(v2, n2)
            if g == "LIZA":
                continue
            if g in LEADER_GFX:
                over["script"] = f"{n}_EventScript_OstLeader"
            elif "GymGuide" in o["script"]:
                over["script"] = f"{n}_EventScript_OstGuide"
            elif o.get("trainer_type", "TRAINER_TYPE_NONE") != "TRAINER_TYPE_NONE":
                m = re.search(re.escape(o["script"]) + r"::\s*\n(.*?)(?:\n\n|\Z)", raw, re.S)
                ids = re.findall(r"trainerbattle_\w+ (TRAINER_\w+)", m.group(1)) if m else []
                oid = tmap.get(ids[0]) if ids else None
                if oid and oid.startswith("TRAINER_OST_"):
                    over["script"] = f"{n}_EventScript_{oid[len('TRAINER_OST_'):]}"
            keep.append((k, over))
        keep_bg = []
        for k, bg in enumerate(tmpl.get("bg_events", [])):
            sc = bg.get("script", "")
            for v2, n2 in rename.items():
                sc = sc.replace(v2, n2)
            if "Statue" in sc:
                sc = f"{n}_EventScript_OstStatue" if n == first else f"{first}_EventScript_OstStatue"
            keep_bg.append((k, {"script": sc} if "script" in bg else {}))
        coords = []
        for c in tmpl.get("coord_events", []):
            c2 = dict(c)
            for v2, n2 in rename.items():
                c2["script"] = c2.get("script", "").replace(v2, n2)
            coords.append(c2)
        warps = []
        for k, w in enumerate(tmpl["warp_events"]):
            dest = w["dest_map"]
            vt = next((VANILLA_TOWN[p] for p in VANILLA_TOWN if van.startswith(p)), None)
            if dest == vt:
                warps.append((k, town, door_idx))
            else:
                tgt = next((n2 for v2, n2 in rename.items() if map_id(v2) == dest), None)
                warps.append((k, tgt or n, int(w["dest_warp_id"]) if str(w["dest_warp_id"]).isdigit() else 0))
        specs.append(dict(name=n, template=van, mapsec="MAPSEC_" + re.sub(r"(?<=[a-z])(?=[A-Z])", "_", town).upper(),
                          music="MUS_SG_GYM", warps=warps, keep_objects=keep, keep_bg=keep_bg, raw_coords=coords,
                          scripts=S))
    return specs
