"""Legendaries spread across Osterra (replaces the Choosing Hall's direct Registry warps).

Every legend group has a SITE: a sealed triangle stone somewhere in the world (sea islands, routes, towns,
caves). The stone stays shut until the player has talked to that group's KEEPER, a specific person in a
different place; big groups need two keepers in a row (the first points to the second). Badge gates and the
Hall of Fame gate still apply, and sea sites need Surf (or the ferry) to reach. Each Sanctum's exit returns
to its stone. The Registrar in the Choosing Hall only gives a cryptic pointer to the first keeper.

Run from world_spec after legends.apply (needs every map to exist):  legend_sites.apply(MAPS)
Flags: FLAG_CLUE_<GROUP> and FLAG_CLUE1_<GROUP> (chains), written by legends.write_flags()."""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import kit  # noqa: E402
import survey_quests as sq  # noqa: E402

GATE_GFX = "OBJ_EVENT_GFX_DEOXYS_TRIANGLE"
WATER_IDS = {176, 177, 178, 184, 161, 186, 192, 194}

# group: (site map, near (x, y), keepers [(map, gfx, who)], clue told by the last keeper, hint at the Registry)
SITES = {
    "lakes": ("Sedgelanding", (8, 26), [("GalenabarrowTown", "OLD_WOMAN", "GRAN KUSUM")],
              "Three pits flooded in the bog west of SEDGELANDING. The stone there hums when you think too hard.",
              "The oldest woman in GALENABARROW still remembers the three pits."),
    "cranes": ("OsterraSeaWest", (46, 12), [("Talclock", "OLD_MAN", "OLD METIN")],
               "The cranes nest where the atoll steams, out on the WEST SEA. Find the stone above the vents.",
               "An old sailor on the TALCLOCK quay has watched the steam birds for fifty years."),
    "tapus": ("OsterraSeaWest", (22, 36), [("Basaltholm", "FISHERMAN", "NETTER HWA")],
              "Four vents feed the BRINE ISLES in the WEST SEA. The guardians answer the stone in the middle.",
              "Ask the net mender in BASALTHOLM about the four vents."),
    "beasts": ("OsterraRoute4", (50, 4), [("CobaltreachTown", "HIKER", "SHIFT BOSS GRANT"), ("Sedgelanding", "CAMPER", "RANGER JELSKE")],
               "Follow the scorch marks north of the bog road east of TALCLOCK. The runners rest by a stone in the reeds.",
               "A slag miner in COBALTREACH swears he saw three beasts run the fault at night."),
    "moon": ("PumiceTerrace", (56, 4), [("CobaltreachTown", "MAN_1", "NIGHT WATCH HAL")],
             "Salt offerings are left at a stone on the high ledge of PUMICE TERRACE. She walks there after midnight.",
             "The night watchman in COBALTREACH leaves salt out for someone."),
    "swords": ("OsterraRoute5", (8, 4), [("Sedgelanding", "MAN_2", "STEWARD STEPHAN")],
               "The last safehouse is a stone off the old power road east of SEDGELANDING. Say the oath, and the knights will test you.",
               "A union steward in SEDGELANDING still keeps the old Peatfire oath."),
    "nullproj": ("Marlmills", (4, 37), [("Talclock", "SAILOR", "DOCKHAND JOCK")],
                 "The Trust buried its chimera crate behind the MARLMILLS grid yard. The stone marks the hatch.",
                 "A TALCLOCK dockhand unloaded a crate the Trust never signed for."),
    "plates": ("GorsefordTrail", (5, 44), [("GalenabarrowTown", "EXPERT_M", "SCHOLAR RENU"), ("Pyritehollow", "GENTLEMAN", "CLERK BRENT")],
               "The vault door is a stone in the salt flats of GORSEFORD TRAIL, west of the path. Six golems wait below.",
               "A scholar in GALENABARROW has been reading braille tablets from the bore crews."),
    "dream": ("OsterraSeaEast", (44, 11), [("Marlmills", "MAN_3", "SMELTER HAND TAL")],
              "Two glints drift over the LANTERN CAYS in the EAST SEA. The stone there is warm even at night.",
              "A smelter hand in MARLMILLS calls the two glints in the heat his luck."),
    "forces": ("OsterraRoute8", (52, 19), [("Marlmills", "EXPERT_F", "FORECASTER PATRICE")],
               "Wind, thunder and soil quarrel over a stone on the dusty road east of MARLMILLS.",
               "The forecaster in MARLMILLS keeps a log of storms that make no sense."),
    "furnace": ("SlagRoad", (20, 32), [("Loamcut", "HIKER", "FOREMAN DOUG")],
                "The titan breathes under the SLAG ROAD. The stone sits where the ground is hottest.",
                "The bore foreman in LOAMCUT knows what the Trust has been tapping."),
    "sunmoon": ("OsterraRoute9", (4, 10), [("Sedgefell", "PSYCHIC_M", "STARGAZER THEO")],
                "Something fell through the sky above the glacier road north of LOAMCUT. A stone marks the crater.",
                "A stargazer in SEDGEFELL saw a star fall and not burn out."),
    "ruin": ("Loamcut", (6, 6), [("Gypsumwick", "OLD_MAN", "ELDER SVANTE")],
             "Four treasures lie under the first Bore-Lock, in the northwest corner of LOAMCUT. The stone is the lid.",
             "The elder of GYPSUMWICK buried something he will only describe to strong trainers."),
    "treasures": ("Talclock", (6, 8), [("Basaltholm", "WOMAN_3", "CANAL WIDOW PAM")],
                  "The canal thieves stashed their masks behind TALCLOCK's old lock house. The stone keeps the stash.",
                  "A widow in BASALTHOLM still talks about the canal thieves."),
    "heroes": ("Pyritehollow", (36, 6), [("Marlmills", "MAN_5", "SHOP STEWARD TRAVIS"), ("Loamcut", "WOMAN_5", "VETERAN KATHRYN")],
               "Sword, shield and the dark thing before them wait at a stone inside the PYRITEHOLLOW walls, by the north gate.",
               "The shop steward in MARLMILLS knows who held the line in the old strikes."),
    "sky": ("OsterraSeaEast", (16, 15), [("Gypsumwick", "OLD_WOMAN", "LAMPKEEPER ALISON"), ("Sedgefell", "HIKER", "CLIMBER PONTUS")],
            "Two wings circle GALE SPIRE in the EAST SEA. The stone is on the spire's lee side.",
            "The GYPSUMWICK lampkeeper has logged two shapes that never land."),
    "tide": ("OsterraSeaSouth", (16, 11), [("Drossmouth", "HEX_MANIAC", "ACOLYTE SANCHE"), ("Talclock", "FISHERMAN", "DIVER NAIM")],
             "Sea and stone fought at TITAN REEF in the SOUTH SEA. The stone on the reef decides which of them wakes.",
             "The Order in DROSSMOUTH teaches the story of sea and stone. Ask an acolyte."),
    "truth": ("VictoryRoad", (4, 8), [("Pyritehollow", "EXPERT_M", "AIDE KAYVAN"), ("Gypsumwick", "PSYCHIC_M", "HERMIT PER")],
              "The two dragons and their frozen shell sleep behind a stone on VICTORY ROAD, west of the climb.",
              "The magistrate's aide in PYRITEHOLLOW has read the old split-crust records."),
    "life": ("Gypsumwick", (10, 10), [("Sedgefell", "WOMAN_2", "MIDWIFE ELAINE")],
             "Growth, ending and the order keeper meet at a stone on the frozen flats of GYPSUMWICK.",
             "The SEDGEFELL midwife says the antlered one came the night the town nearly died."),
    "beasts_ub": ("OsterraSeaWest", (13, 9), [("BasaltholmYacht", "WOMAN_5", "STARGUEST SABRINA")],
                  "The things from beyond the sky gather at a stone on the FROST SKERRIES in the WEST SEA.",
                  "A guest on the BASALTHOLM yacht claims she has seen creatures from beyond the sky."),
    "origin": ("OsterraSeaSouth", (45, 15), [("Marlmills", "NURSE", "ORDERLY AMY"), ("Loamcut", "SCIENTIST_1", "DR. VENKATA")],
               "Annex 9 still has one sealed level in the SOUTH SEA. The stone opens the stairwell.",
               "An orderly in the MARLMILLS ward treats a scientist's nightmares about Annex 9."),
    "door": ("Drossmouth", (8, 8), [("Sedgefell", "WOMAN_2", "SHRINE KEEPER PANDORA")],
             "", "A shrine keeper in SEDGEFELL guarded something the Order of the One Door wanted. Ask her what happened."),
    "time": ("PellucidHall", (5, 20), [("Pyritehollow", "OLD_MAN", "ARCHIVIST RAJESH"), ("Drossmouth", "HEX_MANIAC", "CHOOSER IRWIN")],
             "Time and space hold the basin together under PELLUCID HALL. The stone is west of the avenue.",
             "The PYRITEHOLLOW archivist knows why the Bore-Locks keep time."),
    "paradox": ("GalenaSeamCavern", (36, 20), [("SiltbarrowTown", "MAN_3", "SURVEYOR DONNIE")],
                "Past and future share a skin deep in GALENA SEAM CAVERN, where the rift slows time. Find the stone.",
                "An old surveyor in SILTBARROW once lost a day in the seam."),
    "terapagos": ("Drossmouth", (34, 26), [("Pyritehollow", "WOMAN_2", "DEFECTOR MARSHA"), ("Basaltholm", "MAN_2", "BORE DIVER COLLIN")],
                  "The stellar shell lies under the deepest bore, reached from a stone in the southeast of DROSSMOUTH.",
                  "A woman who left the Order now lives quietly in PYRITEHOLLOW."),
    "paradox_ancient": ("OsterraRoute6", (22, 42), [("Loamcut", "MAN_1", "QUARRYMAN ROGER")],
                        "Six ancient terrors roam north of MARLMILLS. They return to a stone on the steel road at dusk.",
                        "A LOAMCUT quarryman has scars from something that should be extinct."),
    "relics": ("SiltbarrowConservatory", (66, 4), [("SiltbarrowTown", "SCIENTIST_1", "BYRON'S ASSISTANT")],
               "Since the Hall of Fame bell rang, the far corner of the CONSERVATORY has a stone that was not there before.",
               "Champions should ask PROF. BYRON's assistant in SILTBARROW what changed."),
}
# groups whose last keeper only gives the first half (FLAG_CLUE1_*); someone else must be beaten for the rest
FINAL_BY = {"door": "MAUREEN"}
DOOR_STORY = ("SHRINE KEEPER PANDORA: This statue held the seal of the thing behind the door. My family kept it for nine generations.",
              "I fell asleep on watch. Grey salt-cloth, all of them. They took the seal down to DROSSMOUTH and smashed the statue so it can never be remade.",
              "It was banished for its violence. It does not want worship. It wants out, and it wants everyone who shut the door.",
              "Their HIGH CHOOSER MAUREEN keeps the seal in the chapel. If you are strong enough, take it back from her. Please.")


def place(m):
    import re
    sec = m.get("mapsec") or "MAPSEC_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", m["name"]).upper()
    return sec[7:].replace("_", " ").replace(" TOWN", "")


def flag(group, step=None):
    return f"FLAG_CLUE{step or ''}_{group.upper()}"


def all_flags():
    out = []
    for g, (_s, _n, keepers, *_r) in SITES.items():
        if len(keepers) > 1 or g in FINAL_BY:
            out.append(flag(g, 1))
        out.append(flag(g))
    return out


def km_w(m):
    return sq._layout_blocks(m)[0]


def _find(m, near, gate=True, extra=((0, 1),)):
    """Free land cell (and the `extra` offsets free too) closest to `near`, off the road if possible."""
    w, h, v = sq._layout_blocks(m)
    taken = sq._taken(m)
    mid = lambda x, y: v[y * w + x] & 0x3FF
    ok = lambda x, y: (2 <= x < w - 2 and 2 <= y < h - 2 and ((v[y * w + x] >> 10) & 3) == 0
                       and mid(x, y) not in WATER_IDS and (x, y) not in taken)
    best = None
    for y in range(2, h - 3):
        for x in range(2, w - 2):
            if not (ok(x, y) and all(ok(x + dx, y + dy) for dx, dy in extra)):
                continue
            if any((x + dx, y + dy) in taken for dx in (-1, 0, 1) for dy in (-1, 0, 1, 2)):
                continue
            score = abs(x - near[0]) + abs(y - near[1]) + (3 if mid(x, y) in sq.PATH_IDS else 0)
            if best is None or score < best[0]:
                best = (score, x, y)
    if best is None:
        raise SystemExit(f"legend_sites: no room for a stone on {m['name']}")
    return best[1], best[2]


def apply(MAPS):
    import legends
    ents, _ = legends.entries()
    by = {m["name"]: m for m in MAPS}
    groups = {}
    for e in ents:
        groups.setdefault(e["group"], []).append(e)
    wrap, text = legends.wrap, legends.text
    for g, members in groups.items():
        site, near, keepers, clue, _hint = SITES[g]
        gm = by[site]
        title = legends.GROUP[g][1]
        need = min(e["badges"] for e in members)
        mythic = all(e["mythic"] for e in members)
        # ---- keepers
        for k, (kmap, gfx, who) in enumerate(keepers):
            km = by[kmap]
            lab = f"{kmap}_EventScript_Keeper_{g}"
            last = k == len(keepers) - 1 and g not in FINAL_BY
            body = f"{lab}::\n\tlock\n\tfaceplayer\n"
            if k > 0:
                body += f"\tgoto_if_unset {flag(g, 1)}, {lab}_Stranger\n"
            if mythic:
                body += f"\tgoto_if_unset FLAG_SYS_GAME_CLEAR, {lab}_NotYet\n"
            elif need:
                body += f"\tspecialvar VAR_RESULT, OsterraCountBadges\n\tgoto_if_lt VAR_RESULT, {need}, {lab}_NotYet\n"
            body += f"\tmsgbox {lab}_Text_Tell, MSGBOX_DEFAULT\n\tsetflag {flag(g) if last else flag(g, 1)}\n\trelease\n\tend\n\n"
            body += f"{lab}_NotYet::\n\tmsgbox {lab}_Text_NotYet, MSGBOX_DEFAULT\n\trelease\n\tend\n\n"
            if k > 0:
                body += f"{lab}_Stranger::\n\tmsgbox {lab}_Text_Stranger, MSGBOX_DEFAULT\n\trelease\n\tend\n\n"
                body += text(f"{lab}_Text_Stranger", *wrap(f"{who}: I don't talk about that to strangers. Who sent you?"))
            if g in FINAL_BY:
                tell = None
            elif last:
                tell = f"{who}: {clue} I told you nothing."
            else:
                nxt = keepers[k + 1]
                tell = (f"{who}: The {title}? I only know half of it. Find {nxt[2]} in "
                        f"{place(by[nxt[0]])} and say I sent you.")
            if tell is None:
                paras = []
                for t in DOOR_STORY:
                    paras += wrap(t)
                body += text(f"{lab}_Text_Tell", *paras)
            else:
                body += text(f"{lab}_Text_Tell", *wrap(tell))
            body += text(f"{lab}_Text_NotYet", *wrap(
                f"{who}: You want to hear about the {title}? Not yet. Come back when "
                + ("the Hall of Fame knows your name." if mythic else f"you carry {need} badges.")))
            sq.add_script(km, body)
            x, y = sq._free_cell(km)
            if g in FINAL_BY:                      # the broken statue she failed to protect, with rubble
                sx, sy = _find(km, (km_w(km) - 6, 5), extra=((-1, 0), (1, 0), (0, 1), (0, 2)))
                sl = f"{kmap}_EventScript_BrokenStatue"
                sq.add_script(km, f"{sl}::\n\tmsgbox {sl}_Text, MSGBOX_SIGN\n\tend\n\n" + text(
                    f"{sl}_Text", "A statue of a six-winged shape. Its\\nhead has been pried off and its\\lwings smashed.",
                    "Fresh chisel marks. A scrap of grey\\nsalt-cloth is caught on the plinth."))
                km.setdefault("objects", []).extend([
                    dict(gfx="OBJ_EVENT_GFX_TRICK_HOUSE_STATUE", x=sx, y=sy, move="MOVEMENT_TYPE_NONE", script=sl),
                    dict(gfx="OBJ_EVENT_GFX_BREAKABLE_ROCK", x=sx + 1, y=sy, move="MOVEMENT_TYPE_NONE", script=sl),
                    dict(gfx="OBJ_EVENT_GFX_BREAKABLE_ROCK", x=sx - 1, y=sy, move="MOVEMENT_TYPE_NONE", script=sl)])
                x, y = sx, sy + 2
            km.setdefault("objects", []).append(dict(gfx=f"OBJ_EVENT_GFX_{gfx}", x=x, y=y, move="MOVEMENT_TYPE_FACE_UP" if g in FINAL_BY else "MOVEMENT_TYPE_LOOK_AROUND", script=lab))
        # ---- the stone at the site
        gx, gy = _find(gm, near)
        arrival = len(gm.get("warps", [])) + len(gm.get("warps_xy", []))
        gm.setdefault("warps_xy", []).append((gx, gy + 1, members[0]["map"], 0))   # arrival point for the sanctum ladders
        lab = f"{site}_EventScript_Stone_{g}"
        S = f"{lab}::\n\tlock\n\tgoto_if_unset {flag(g)}, {lab}_Sealed\n\tmsgbox {lab}_Text_Open, MSGBOX_DEFAULT\n{lab}_Pick::\n"
        for e in members:
            S += f"\tdynmultipush ChoosingHall_LegName_{e['sp']}, {e['idx']}\n"
        S += (f"\tdynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE\n"
              f"\tgoto_if_eq VAR_RESULT, MULTI_B_PRESSED, {lab}_Done\n\tcopyvar VAR_TEMP_0, VAR_RESULT\n")
        for e in members:
            S += f"\tgoto_if_eq VAR_TEMP_0, {e['idx']}, {lab}_Try_{e['sp']}\n"
        S += f"\tgoto {lab}_Done\n\n"
        for e in members:
            sp = e["sp"]
            S += f"{lab}_Try_{sp}::\n\tsetvar VAR_0x8004, SPECIES_{sp}\n\tgoto_if_set {e['flag']}, {lab}_Gone\n"
            if e["badges"]:
                S += f"\tspecialvar VAR_RESULT, OsterraCountBadges\n\tgoto_if_lt VAR_RESULT, {e['badges']}, {lab}_Need_{e['badges']}\n"
            if e["mythic"]:
                S += f"\tgoto_if_unset FLAG_SYS_GAME_CLEAR, {lab}_NeedHoF\n"
            S += (f"\tmsgbox ChoosingHall_Text_Enter_{sp}, MSGBOX_YESNO\n\tgoto_if_eq VAR_RESULT, NO, {lab}_Pick\n"
                  f"\tclosemessage\n\twarp {legends.map_id(e['map'])}, 0\n\twaitstate\n\tend\n\n")
            # the sanctum's ladder comes back to this stone
            sm = by[e["map"]]
            sm["warps_xy"] = [(x, y, site, arrival) for (x, y, _d, _i) in sm["warps_xy"]]
            sm["scripts"] = sm["scripts"].replace("The Archivist in the Choosing Hall can call it back, for a price.",
                                                  "The Archivist in the Choosing Hall can call it back.")
        S += f"""{lab}_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, {lab}_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto {lab}_Pick

{lab}_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto {lab}_Pick

{lab}_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto {lab}_Pick

{lab}_Sealed::
	msgbox {lab}_Text_Sealed, MSGBOX_DEFAULT
{lab}_Done::
	release
	end

"""
        for b in sorted({e["badges"] for e in members if e["badges"]}):
            S += f"{lab}_Need_{b}::\n\tmsgbox ChoosingHall_Text_Need_{b}, MSGBOX_DEFAULT\n\tgoto {lab}_Pick\n\n"
        S += text(f"{lab}_Text_Sealed", "A cold triangle of stone. It does\\nnot answer you.",
                  "Someone who knows its story might\\nknow how to wake it.")
        S += text(f"{lab}_Text_Open", *wrap(f"The stone remembers the {title}. It hums, and a way opens beneath it."))
        sq.add_script(gm, S)
        gm.setdefault("objects", []).append(dict(gfx=GATE_GFX, x=gx, y=gy, move="MOVEMENT_TYPE_NONE", script=lab))
