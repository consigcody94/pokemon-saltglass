"""Byron's Survey Log: one errand per town.

A FIELD CLERK in each town asks for a reading from a brine gauge (OBJ_EVENT_GFX_SG_GAUGE) out on
that town's route. Reading the gauge sets the errand's READ flag; reporting back gives a reward and
counts toward VAR_SURVEY_FILED. A SURVEY CLERK in every Pokemon Center shows progress.
Flags 0x30-0x3F (READ/FILED pairs). Run from world_spec after interior.apply().
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import kit  # noqa: E402

GFX = "OBJ_EVENT_GFX_"
QUESTS = [  # town, route with the gauge, route words, reward, flavour
    ("SiltbarrowTown", "GorsefordTrail", "GORSEFORD TRAIL", "ITEM_RARE_CANDY", "the ford's brine level"),
    ("GalenabarrowTown", "PumiceTerrace", "PUMICE TERRACE", "ITEM_PP_UP", "ash in the terrace springs"),
    ("CobaltreachTown", "OsterraRoute3", "the coast road north", "ITEM_NUGGET", "salt creeping into the canal"),
    ("Talclock", "OsterraRoute4", "the bog road east", "ITEM_WATER_STONE", "how fast the tide pools drain"),
    ("Sedgelanding", "OsterraRoute5", "the mill road east", "ITEM_ABILITY_CAPSULE", "pressure under the reed beds"),
    ("Marlmills", "OsterraRoute8", "the loam road east", "ITEM_BIG_NUGGET", "the hum in the mill floors"),
    ("Loamcut", "SlagRoad", "SLAG ROAD", "ITEM_EXP_CANDY_L", "heat seeping from the slag"),
    ("Pyritehollow", "OsterraRoute6", "the pyrite road south", "ITEM_ABILITY_PATCH", "crystal growth on the rocks"),
]
FLAG_BASE = 0x30
PATH_IDS = set(range(280, 300))


def _layout_blocks(m):
    lid = m.get("layout")
    if not lid:
        lid = json.load(open(os.path.join(kit.template_dir(m["template"]), "map.json")))["layout"]
    return kit._blocks(lid)


def _taken(m):
    t = {(o["x"], o["y"]) for o in m.get("objects", [])}
    t |= {(w[0], w[1]) for w in m.get("warps_xy", [])}
    t |= {(c["x"], c["y"]) for c in m.get("coords", [])}
    t |= {(s["x"], s["y"]) for s in m.get("signs", [])}
    return t


def _free_cell(m, prefer_path=True, near=None):
    w, h, v = _layout_blocks(m)
    taken = _taken(m)
    walk = lambda x, y: 0 <= x < w and 0 <= y < h and ((v[y * w + x] >> 10) & 3) == 0
    mid = lambda x, y: v[y * w + x] & 0x3FF
    cx, cy = near or (w // 2, h // 2)
    best = None
    for y in range(3, h - 3):
        for x in range(3, w - 3):
            if not walk(x, y) or (x, y) in taken or mid(x, y) in PATH_IDS:
                continue
            if any((x + dx, y + dy) in taken for dx in (-1, 0, 1) for dy in (-1, 0, 1)):
                continue
            nb_path = any(walk(x + dx, y + dy) and mid(x + dx, y + dy) in PATH_IDS for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))
            if prefer_path and not nb_path:
                continue
            score = abs(x - cx) + abs(y - cy)
            if best is None or score < best[0]:
                best = (score, x, y)
    if best is None and prefer_path:
        return _free_cell(m, False, near)
    return best[1], best[2]


def add_script(m, body):
    if "scripts" not in m:
        m["scripts"] = f"{m['name']}_MapScripts::\n\t.byte 0\n\n"
    m["scripts"] += body


def text(label, *paras):
    return f'{label}:\n\t.string "' + "\\p".join(paras) + '$"\n\n'


def apply(MAPS):
    by = {m["name"]: m for m in MAPS}
    for i, (town, route, route_words, reward, what) in enumerate(QUESTS):
        if town not in by or route not in by:
            continue
        read, filed = FLAG_BASE + 2 * i, FLAG_BASE + 2 * i + 1
        T, R = by[town], by[route]
        q = f"SurveyQuest{i + 1}"
        tx, ty = _free_cell(T)
        T.setdefault("objects", []).append(dict(gfx=GFX + "SCIENTIST_1", x=tx, y=ty, move="MOVEMENT_TYPE_LOOK_AROUND",
                                                script=f"{q}_EventScript_Clerk"))
        w, h, _ = _layout_blocks(R)
        gx, gy = _free_cell(R, near=(w * 2 // 3, h // 3))
        R.setdefault("objects", []).append(dict(gfx=GFX + "SG_GAUGE", x=gx, y=gy, move="MOVEMENT_TYPE_NONE",
                                                script=f"{q}_EventScript_Gauge"))
        add_script(T, f"""{q}_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set 0x{filed:X}, {q}_EventScript_ClerkDone
	goto_if_set 0x{read:X}, {q}_EventScript_ClerkReward
	msgbox {q}_Text_Ask, MSGBOX_DEFAULT
	release
	end

{q}_EventScript_ClerkReward::
	msgbox {q}_Text_Thanks, MSGBOX_DEFAULT
	giveitem {reward}
	setflag 0x{filed:X}
	addvar VAR_SURVEY_FILED, 1
	msgbox {q}_Text_Filed, MSGBOX_DEFAULT
	release
	end

{q}_EventScript_ClerkDone::
	msgbox {q}_Text_Done, MSGBOX_DEFAULT
	release
	end

""" + text(f"{q}_Text_Ask", "FIELD CLERK: You're BYRON's surveyor?\\nI need a reading for the SURVEY LOG.",
           f"There's a brine gauge out on\\n{route_words}.",
           f"It tracks {what}.\\nRead it and come back to me.") \
            + text(f"{q}_Text_Thanks", "That's the reading. BYRON will want\\nthis one. Here, for your trouble.") \
            + text(f"{q}_Text_Filed", "Filed in the SURVEY LOG. The CENTER\\nboard keeps count of every report.") \
            + text(f"{q}_Text_Done", "Your reading's on file. The ground\\nkeeps moving, though."))
        add_script(R, f"""{q}_EventScript_Gauge::
	lock
	goto_if_set 0x{read:X}, {q}_EventScript_GaugeDone
	msgbox {q}_Text_Gauge, MSGBOX_DEFAULT
	playse SE_PIN
	setflag 0x{read:X}
	msgbox {q}_Text_GaugeLogged, MSGBOX_DEFAULT
	release
	end

{q}_EventScript_GaugeDone::
	msgbox {q}_Text_GaugeDone, MSGBOX_DEFAULT
	release
	end

""" + text(f"{q}_Text_Gauge", "A BRINE GAUGE. The needle twitches\\nagainst the red line.",
           "{PLAYER} copied down the reading.") \
            + text(f"{q}_Text_GaugeLogged", "Take it back to the FIELD CLERK\\nin town.") \
            + text(f"{q}_Text_GaugeDone", "The reading is already copied down."))
    # survey board clerks in every Osterra Pokemon Center
    for m in MAPS:
        if not m["name"].endswith("Center1F") or "mapsec" not in m or not str(m.get("mapsec", "")).startswith("MAPSEC_"):
            continue
        sx, sy = _free_cell(m, prefer_path=False, near=(2, 5))
        lab = f"{m['name']}_EventScript_SurveyBoard"
        m.setdefault("objects", []).append(dict(gfx=GFX + "SCIENTIST_1", x=sx, y=sy, move="MOVEMENT_TYPE_FACE_DOWN", script=lab))
        add_script(m, f"""{lab}::
	lock
	faceplayer
	buffernumberstring STR_VAR_1, VAR_SURVEY_FILED
	msgbox SurveyBoard_Text_Count, MSGBOX_DEFAULT
	release
	end

""")
    # shared text (defined once, in Siltbarrow's script block)
    add_script(by["SiltbarrowTown"], text("SurveyBoard_Text_Count",
                                            "SURVEY CLERK: BYRON's SURVEY LOG has\\n{STR_VAR_1} of 8 field reports filed.",
                                            "Every town has a FIELD CLERK who\\nneeds a gauge read nearby."))
