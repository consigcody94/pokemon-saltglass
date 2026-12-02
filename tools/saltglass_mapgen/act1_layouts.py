"""Move the Act 1 outdoor maps onto composed layouts: connections from gap positions, door warps,
and events re-seated on walkable tiles next to the roads."""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import routes  # noqa: E402

SILT_NORTH_GAP = 16  # towns.compose_siltbarrow north gap


def _face_toward_path(c, x, y):
    for dx, dy, mv in ((0, 1, "MOVEMENT_TYPE_FACE_DOWN"), (0, -1, "MOVEMENT_TYPE_FACE_UP"),
                       (1, 0, "MOVEMENT_TYPE_FACE_RIGHT"), (-1, 0, "MOVEMENT_TYPE_FACE_LEFT")):
        for k in range(1, 4):
            if (x + dx * k, y + dy * k) in c.path:
                return mv
    return "MOVEMENT_TYPE_LOOK_AROUND"


def _reseat(m, info, keep_fixed=()):
    c = info["canvas"]
    spots = list(info["spots"])
    for o in m.get("objects", []):
        if o.get("script") in keep_fixed:
            continue
        if not spots:
            break
        o["x"], o["y"] = spots.pop(0)
        o["move"] = _face_toward_path(c, o["x"], o["y"])


def apply(MAPS):
    by = {m["name"]: m for m in MAPS}
    g_lid, G = routes.compose_route("GorsefordTrail", 28, 56, {"S": 13, "N": 15}, "Gors", 11)
    p_lid, P = routes.compose_route("PumiceTerrace", 64, 26, {"E": 12, "W": 13}, "Pum", 22, ponds=2)
    gal_lid, GL = routes.compose_galenabarrow()
    cob_lid, CB = routes.compose_cobaltreach()

    # --- Siltbarrow <-> Gorseford
    o = SILT_NORTH_GAP - 13
    by["SiltbarrowTown"]["connections"] = [(n, d, (o if n == "GorsefordTrail" else off)) for n, d, off in by["SiltbarrowTown"]["connections"]]

    # --- Gorseford Trail
    m = by["GorsefordTrail"]
    m["layout"] = g_lid
    m["connections"] = [("GalenabarrowTown", "up", 15 - GL["south_gap"]), ("SiltbarrowTown", "down", -o)]
    _reseat(m, G)
    m["signs"] = []

    # --- Galenabarrow
    m = by["GalenabarrowTown"]
    m["layout"] = gal_lid
    d = GL["doors"]
    m.pop("warps", None)
    m["warps_xy"] = [(*d["gym"], "GalenabarrowGym", 0), (*d["mine"], "GalenaSeamCavern", 0),
                     (*d["center"], "GalenabarrowCenter1F", 0), (*d["mart"], "GalenabarrowMart", 0),
                     (*d["house"], "GalenabarrowHouse", 0)]
    m["connections"] = [("GorsefordTrail", "down", GL["south_gap"] - 15), ("PumiceTerrace", "left", GL["west_gap"] - 12)]
    gx, gy = d["gym"]
    _reseat(m, GL, keep_fixed=("GalenabarrowTown_EventScript_GymGuard",))
    for ob in m["objects"]:
        if ob["script"] == "GalenabarrowTown_EventScript_GymGuard":
            ob["x"], ob["y"], ob["move"] = gx, gy + 1, "MOVEMENT_TYPE_FACE_DOWN"
    m["signs"] = [dict(x=15, y=9, script="GalenabarrowTown_EventScript_TownSign"),
                  dict(x=19, y=22, script="GalenabarrowTown_EventScript_MineSign")]
    MAPS.append(dict(name="GalenabarrowHouse", template="OldaleTown_House1", mapsec="MAPSEC_GALENABARROW",
                     music="MUS_SG_GALENABARROW", warps=[(0, "GalenabarrowTown", 4), (1, "GalenabarrowTown", 4)],
                     objects=[dict(gfx="OBJ_EVENT_GFX_MAN_3", x=6, y=4, script="GalenabarrowHouse_EventScript_Quarryman")],
                     scripts="GalenabarrowHouse_MapScripts::\n\t.byte 0\n\n"
                             "GalenabarrowHouse_EventScript_Quarryman::\n\tmsgbox GalenabarrowHouse_Text_Quarryman, MSGBOX_NPC\n\tend\n\n"
                             "GalenabarrowHouse_Text_Quarryman:\n\t.string \"Three generations of us cut stone\\nhere. The water was always free.$\"\n\n"))
    for name in ("GalenabarrowGym", "GalenaSeamCavern", "GalenabarrowCenter1F", "GalenabarrowMart"):
        pass  # their warp dest indexes (0..3) are unchanged

    # --- Galena Seam Cavern: generated cave, ladder up to the Seam Works office
    import cave
    cav_lid, CV = cave.compose_cave("GalenaSeamCavern", 44, 30, 7)
    m = by["GalenaSeamCavern"]
    m["layout"] = cav_lid
    m["warps"] = []
    m["warps_xy"] = [(*CV["ladder"], "GalenabarrowTown", 1)]
    route = CV["route"]
    for ob in m["objects"]:
        if ob["script"].endswith("Wolfgang"):
            ob["x"], ob["y"] = CV["far"]
        else:
            ob["x"], ob["y"] = route[len(route) // 3]
            ob["move"] = "MOVEMENT_TYPE_LOOK_AROUND"

    # --- Pumice Terrace
    m = by["PumiceTerrace"]
    m["layout"] = p_lid
    m["connections"] = [("GalenabarrowTown", "right", 12 - GL["west_gap"]), ("CobaltreachTown", "left", 13 - CB["east_gap"])]
    c = P["canvas"]
    mid = c.w // 2
    col = sorted(y for (x, y) in c.path if x == mid)
    m["coords"] = [dict(x=mid, y=y, var="VAR_OSTERRA_STORY_STATE", value=6, script="PumiceTerrace_EventScript_TareqAmbush") for y in col]
    _reseat(m, P, keep_fixed=("PumiceTerrace_EventScript_TareqIdle",))
    for ob in m["objects"]:
        if ob["script"] == "PumiceTerrace_EventScript_TareqIdle":
            ob["x"], ob["y"], ob["move"] = mid - 2, (col[0] if col else 12), "MOVEMENT_TYPE_FACE_RIGHT"
    m["signs"] = []

    # --- Cobaltreach
    m = by["CobaltreachTown"]
    m["layout"] = cob_lid
    d = CB["doors"]
    m["warps"] = []
    m["warps_xy"] = [(*d["house1"], "CobaltreachHouse1", 0), (*d["house2"], "CobaltreachHouse2", 0),
                     (*d["gym"], "CobaltreachGym", 0), (*d["center"], "CobaltreachCenter1F", 0),
                     (*d["hall"], "ChoosingHall", 0), (*d["mart"], "CobaltreachMart", 0)]
    m["connections"] = [("PumiceTerrace", "right", CB["east_gap"] - 13)]
    _reseat(m, CB)
    m["signs"] = [dict(x=17, y=15, script="CobaltreachTown_EventScript_TownSign")]
