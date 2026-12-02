"""Acts 2-3 of Osterra: 8 towns, 8 routes, gyms 3-8, Elite Four + Alvin Lloyd, Drossmouth (Order of the
One Door), story beats, heal locations. Everything is composed (no vanilla layouts).

world_spec calls build(MAPS); trainers_spec calls add_trainers(...); encounters_spec reads ENCOUNTERS.
"""
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
import routes  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
GFX = "OBJ_EVENT_GFX_"

# name: (size, exits, theme, seed, style, mapsec name, music, extra buildings)
TOWNS = {
    "Talclock": ((44, 34), {"S": 19, "E": 15}, "Tal", 31, "harbor", "TALCLOCK", "MUS_SG_TALCLOCK", ["house_tall"]),
    "Sedgelanding": ((40, 32), {"W": 15, "E": 14}, "Sedl", 33, "bog", "SEDGELANDING", "MUS_SG_SEDGELANDING", ["house_tall"]),
    "Marlmills": ((50, 40), {"W": 19, "N": 24, "E": 19}, "Marl", 35, "grid", "MARLMILLS", "MUS_SG_MARLMILLS", ["lab", "house_tall"]),
    "Sedgefell": ((40, 32), {"S": 17}, "Sedf", 37, "snow", "SEDGEFELL", "MUS_SG_SEDGEFELL", ["house_tall"]),
    "Loamcut": ((44, 34), {"W": 14, "N": 18, "S": 18}, "Loam", 41, "quarry", "LOAMCUT", "MUS_SG_LOAMCUT", ["house_tall"]),
    "Pyritehollow": ((42, 34), {"S": 18, "N": 18}, "Pyri", 43, "fortress", "PYRITEHOLLOW", "MUS_SG_PYRITEHOLLOW", ["house_tall"]),
    "PellucidHall": ((34, 30), {"S": 14}, "League", 39, "league", "PELLUCID HALL", "MUS_SG_LEAGUE", []),
    "Drossmouth": ((40, 32), {"N": 15}, "Dross", 45, "quarry", "DROSSMOUTH", "MUS_SG_CULT_THEME", ["lab"]),
    # towns on the water: reached by the Talclock ferry, or by Surf from the sea map to their north
    "Basaltholm": ((48, 40), {}, "Sea", 47, "isle", "BASALTHOLM", "MUS_SG_TALCLOCK", ["house_tall"]),
    "Gypsumwick": ((48, 40), {}, "Sedf", 49, "isle", "GYPSUMWICK", "MUS_SG_SEDGEFELL", ["house_tall"]),
}
ISLE_SEA = {"Basaltholm": "OsterraSeaWest", "Gypsumwick": "OsterraSeaEast"}   # town -> sea map north of it
ISLE_OFFSET = -8                                                               # sea's x relative to the town
# route name: (size, exits, theme, seed, (townA, sideA, townB, sideB), north guard badge flag or None)
ROUTES = {
    "OsterraRoute3": ((28, 50), {"S": 13, "N": 15}, "Tal", 51, ("CobaltreachTown", "N", "Talclock", "S"), "FLAG_BADGE02_GET"),
    "OsterraRoute4": ((60, 24), {"W": 11, "E": 12}, "Sedl", 52, ("Talclock", "E", "Sedgelanding", "W"), "FLAG_BADGE03_GET"),
    "OsterraRoute5": ((60, 24), {"W": 12, "E": 11}, "Marl", 53, ("Sedgelanding", "E", "Marlmills", "W"), "FLAG_BADGE04_GET"),
    "OsterraRoute6": ((28, 50), {"S": 13, "N": 13}, "Pyri", 54, ("Marlmills", "N", "Pyritehollow", "S"), "FLAG_BADGE07_GET"),
    "OsterraRoute8": ((60, 24), {"W": 12, "E": 11}, "Loam", 55, ("Marlmills", "E", "Loamcut", "W"), "FLAG_BADGE05_GET"),
    "OsterraRoute9": ((28, 50), {"S": 14, "N": 15}, "Sedf", 56, ("Loamcut", "N", "Sedgefell", "S"), None),
    "VictoryRoad": ((28, 44), {"S": 13, "N": 13}, "League", 57, ("Pyritehollow", "N", "PellucidHall", "S"), "FLAG_BADGE08_GET"),
    "SlagRoad": ((28, 40), {"N": 14, "S": 13}, "Dross", 58, ("Loamcut", "S", "Drossmouth", "N"), "FLAG_BADGE06_GET"),
}
OPP = {"N": "S", "S": "N", "E": "W", "W": "E"}
DIRWORD = {"N": "up", "S": "down", "E": "right", "W": "left"}

# ---- gyms: town -> (badge no, leader name, class pic, gym trainers, team, TM item, intro line, type words)
GYMS = {
    "Basaltholm": (3, "SHERRI", "Sg Sherri", ["ILYA", "VICTORIA"], [("Spheal", 28), ("Pelipper", 29), ("Lapras", 30, "Sitrus Berry")],
                 "ITEM_TM_WATER_PULSE", "I keep the locks that keep this harbor alive.", "Water and Ice"),
    "Sedgelanding": (4, "SHAWN", "Sg Shawn", ["DONNE", "KINCH"], [("Roselia", 35), ("Amoonguss", 36), ("Venusaur", 37, "Sitrus Berry")],
                     "ITEM_TM_SLUDGE_BOMB", "The bog feeds everything that is patient.", "Poison and Grass"),
    "Marlmills": (5, "PAUL", "Sg Paul", ["ALASTAIR", "RAJA"], [("Magneton", 42), ("Espeon", 43), ("Ampharos", 44, "Sitrus Berry")],
                  "ITEM_TM_SHOCK_WAVE", "I route the power for half of Osterra.", "Electric and Psychic"),
    "Gypsumwick": (6, "MIRIAM", "Sg Miriam", ["LYNDON", "HELGE"], [("Froslass", 49), ("Walrein", 50), ("Dusknoir", 51, "Sitrus Berry")],
                  "ITEM_TM_SHADOW_BALL", "The glacier remembers everyone who crossed it.", "Ice and Ghost"),
    "Loamcut": (7, "JINGBAI", "Sg Jingbai", ["RALF", "PHIROZE"], [("Flygon", 56), ("Krookodile", 57), ("Garchomp", 58, "Sitrus Berry")],
                "ITEM_TM_EARTHQUAKE", "Every bore I sink, I sink with my own hands.", "Ground and Dragon"),
    "Pyritehollow": (8, "OZAN", "Sg Ozan", ["DEAN", "WOODY"], [("Skarmory", 62), ("Houndoom", 63), ("Kingambit", 64, "Sitrus Berry")],
                     "ITEM_TM_IRON_TAIL", "I judge the bastion's cases. Today I judge you.", "Dark and Steel"),
}
TYPE_POOL = {
    "Basaltholm": ["Seel", "Wingull", "Shellder"], "Sedgelanding": ["Croagunk", "Gloom", "Skrelp"],
    "Marlmills": ["Magnemite", "Kadabra", "Voltorb"], "Gypsumwick": ["Snorunt", "Misdreavus", "Sneasel"],
    "Loamcut": ["Gabite", "Sandslash", "Vibrava"], "Pyritehollow": ["Pawniard", "Sableye", "Mightyena"],
}
ELITE = [("ERNEST", "Sg Elite 1", [("Weavile", 66), ("Mamoswine", 66), ("Glalie", 67), ("Walrein", 68)]),
         ("JOYCE", "Sg Elite 2", [("Gengar", 67), ("Chandelure", 67), ("Mismagius", 68), ("Dusknoir", 69)]),
         ("HEINZ", "Sg Elite 3", [("Metagross", 68), ("Skarmory", 68), ("Aggron", 69), ("Scizor", 70)]),
         ("ISIDORE", "Sg Elite 4", [("Salamence", 69), ("Haxorus", 69), ("Kingdra", 70), ("Garchomp", 71)])]
CHAMPION = ("ALVIN", "Sg Alvin Lloyd", [("Porygon-Z", 70), ("Magnezone", 71), ("Gyarados", 71), ("Excadrill", 71),
                                          ("Volcarona", 72), ("Metagross", 73)])

ENCOUNTERS = {
    "MAP_OSTERRA_ROUTE3": ("gOsterraRoute3", 20, [("WINGULL", 20, 23), ("KRABBY", 20, 23), ("SHELLOS", 21, 24), ("WATTREL", 21, 24),
                                    ("PELIPPER", 23, 25), ("TENTACOOL", 21, 24), ("CORPHISH", 22, 25), ("CHINCHOU", 22, 25),
                                    ("WINGULL", 24, 25), ("SHELLOS", 24, 25), ("LAPRAS", 25, 26), ("LANTURN_OSTERRA", 25, 26)]),
    "MAP_OSTERRA_ROUTE4": ("gOsterraRoute4", 20, [("CROAGUNK", 27, 30), ("WOOPER", 27, 30), ("LOTAD", 27, 30), ("SKRELP", 28, 31),
                                    ("LOMBRE", 29, 31), ("GLOOM", 29, 31), ("STUNFISK", 30, 31), ("YANMA", 29, 31),
                                    ("TOXICROAK", 31, 32), ("QUAGSIRE", 31, 32), ("BRELOOM_OSTERRA", 31, 32), ("GOODRA", 32, 32)]),
    "MAP_OSTERRA_ROUTE5": ("gOsterraRoute5", 20, [("MAGNEMITE", 34, 37), ("VOLTORB", 34, 37), ("ELEKID", 34, 37), ("KLINK", 35, 38),
                                    ("PORYGON", 36, 38), ("ABRA", 35, 38), ("TYNAMO", 36, 38), ("ROTOM", 37, 38),
                                    ("MAGNETON", 38, 39), ("KADABRA", 38, 39), ("ELECTABUZZ", 38, 39), ("ROTOM", 39, 39)]),
    "MAP_OSTERRA_ROUTE6": ("gOsterraRoute6", 20, [("PAWNIARD", 55, 58), ("MURKROW", 55, 58), ("SNEASEL", 55, 58), ("SKARMORY", 56, 59),
                                    ("MIGHTYENA", 56, 59), ("SABLEYE", 57, 59), ("HOUNDOUR", 57, 59), ("BISHARP", 58, 60),
                                    ("HONCHKROW", 59, 60), ("WEAVILE", 59, 60), ("ABSOL", 60, 60), ("TYRANITAR", 60, 60)]),
    "MAP_OSTERRA_ROUTE8": ("gOsterraRoute8", 20, [("SANDILE", 44, 47), ("DRILBUR", 44, 47), ("TRAPINCH", 44, 47), ("HIPPOPOTAS", 45, 48),
                                    ("NUMEL", 45, 48), ("GIBLE", 46, 48), ("KROKOROK", 47, 49), ("VIBRAVA", 47, 49),
                                    ("EXCADRILL", 48, 49), ("CAMERUPT", 48, 49), ("GABITE", 49, 50), ("TORKOAL_OSTERRA", 49, 50)]),
    "MAP_OSTERRA_ROUTE9": ("gOsterraRoute9", 20, [("SNOVER", 48, 51), ("SNORUNT", 48, 51), ("CUBCHOO", 48, 51), ("SWINUB", 49, 52),
                                    ("SNEASEL", 49, 52), ("MISDREAVUS", 50, 52), ("PILOSWINE", 50, 52), ("BERGMITE", 50, 52),
                                    ("GLALIE", 51, 53), ("FROSLASS", 51, 53), ("ABOMASNOW", 52, 53), ("DUSKULL", 52, 53)]),
    "MAP_VICTORY_ROAD": ("gVictoryRoad", 15, [("MACHOKE", 62, 65), ("GRAVELER", 62, 65), ("ONIX", 62, 65), ("LAIRON", 63, 66),
                                              ("HARIYAMA", 63, 66), ("SABLEYE", 64, 66), ("FLYGON", 64, 67), ("STEELIX", 65, 67),
                                              ("AGGRON", 66, 67), ("GARCHOMP", 66, 67), ("TYRANITAR", 67, 68), ("METAGROSS", 68, 68)]),
    "MAP_SLAG_ROAD": ("gSlagRoad", 20, [("SLUGMA", 52, 55), ("ROLYCOLY", 52, 55), ("NUMEL", 52, 55), ("HEATMOR", 53, 56),
                                         ("TORKOAL_OSTERRA", 53, 56), ("MAGCARGO", 54, 56), ("CARKOL", 54, 56), ("CAMERUPT", 55, 57),
                                         ("COALOSSAL", 56, 57), ("HEATRAN", 1, 1), ("SALANDIT", 55, 57), ("SALAZZLE", 57, 57)]),
}
# the Heatran slot is a placeholder level 1 we must never ship: replace with another slag mon
ENCOUNTERS["MAP_SLAG_ROAD"][2][9] = ("TURTONATOR", 55, 56)


SEAS = {
    "OsterraSeaWest": ("WEST SEA", [("FROST SKERRIES", "frost", 6, 4, 14, 10, "Ice legends sleep under the skerries.\\nThe Registry keeps their names."),
                                    ("EMBER ATOLL", "ember", 40, 8, 12, 9, "The cranes and the rift beasts nest\\nwhere the atoll steams."),
                                    ("BRINE ISLES", "brine", 14, 30, 16, 12, "Four guardians, four vents. The\\nTapus watch these isles."),
                                    ("FERRY PIER", "pier", 50, 36, 8, 6, "")]),
    "OsterraSeaSouth": ("SOUTH SEA", [("TITAN REEF", "titan", 8, 6, 16, 10, "Sea and stone fought here once.\\nThe reef is what was left."),
                                      ("SUNKEN ANNEX 9", "annex", 38, 10, 14, 10, "The Trust built a lab out here.\\nThe sea took it back."),
                                      ("FERRY PIER", "pier", 50, 36, 8, 6, "")]),
    "OsterraSeaEast": ("EAST SEA", [("GALE SPIRE", "gale", 10, 8, 12, 14, "A green dragon circles the spire\\nwhen storms come in."),
                                    ("LANTERN CAYS", "lantern", 36, 6, 16, 10, "Dreams drift over these cays.\\nSailors swear by it."),
                                    ("FERRY PIER", "pier", 50, 36, 8, 6, "")]),
}
WATER_ENC = {
    "MAP_OSTERRA_SEA_WEST": ("gOsterraSeaWest", [("TENTACOOL", 30, 35), ("WINGULL", 30, 35), ("SPHEAL", 30, 35), ("MANTYKE", 32, 36), ("LAPRAS", 35, 38)]),
    "MAP_OSTERRA_SEA_SOUTH": ("gOsterraSeaSouth", [("TENTACRUEL", 38, 42), ("WAILMER", 38, 42), ("FINNEON", 38, 42), ("MANTINE", 40, 44), ("WAILORD", 44, 46)]),
    "MAP_BASALTHOLM": ("gBasaltholm", [("TENTACOOL", 26, 30), ("WINGULL", 26, 30), ("FINIZEN", 27, 30), ("MARILL", 27, 31), ("PELIPPER", 30, 32)]),
    "MAP_GYPSUMWICK": ("gGypsumwick", [("SPHEAL", 46, 50), ("SEEL", 46, 50), ("CETODDLE", 47, 50), ("DEWGONG", 48, 51), ("WALREIN", 50, 52)]),
    "MAP_OSTERRA_SEA_EAST": ("gOsterraSeaEast", [("PELIPPER", 44, 48), ("LUMINEON", 44, 48), ("KINGDRA", 46, 50), ("DHELMISE", 46, 50), ("DRAGALGE", 48, 50)]),
}


def text(label, *paras):
    body = "\\p".join(paras)
    return f"{label}:\n\t.string \"{body}$\"\n\n"


def npc(label, *paras):
    return f"{label}::\n\tmsgbox {label}_Text, MSGBOX_NPC\n\tend\n\n" + text(f"{label}_Text", *paras)


def snake(n):
    return re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", n).upper()


# ------------------------------------------------------------------ trainers
def _gym_import_config():
    import gym_import
    return gym_import.CONFIG


def add_trainers(T, trainer, mon):
    import namegen  # noqa: F401
    import gym_import
    gym_import.add_trainers(T, trainer, mon, GYMS, TYPE_POOL)
    for town, (b, leader, pic, gts, team, *_rest) in GYMS.items():
        pool = TYPE_POOL[town]
        lv = team[0][1]
        for k, gname in enumerate(gts):
            T.append(trainer(f"TRAINER_OST_{gname}", gname, "Cooltrainer", "Cooltrainer " + ("M" if k == 0 else "F"),
                             "Male" if k == 0 else "Female", [mon(pool[k], lv - 3), mon(pool[2], lv - 2)]))
        if town in _gym_import_config():
            pass
        T.append(trainer(f"TRAINER_LEADER_{leader}", leader, "Leader", pic, "Female" if leader in ("SHERRI", "MIRIAM") else "Male",
                         [mon(sp, l, it[0] if it else None, ivs="IVs: 24 HP / 24 Atk / 24 Def / 24 SpA / 24 SpD / 24 Spe")
                          for sp, l, *it in team],
                         ai="Basic Trainer", items="Hyper Potion / Hyper Potion"))
    for name, pic, team in ELITE:
        T.append(trainer(f"TRAINER_OST_E4_{name}", name, "Elite Four", pic, "Female" if name == "JOYCE" else "Male",
                         [mon(sp, l, ivs="IVs: 28 HP / 28 Atk / 28 Def / 28 SpA / 28 SpD / 28 Spe") for sp, l in team],
                         ai="Check Bad Move / Try To Faint / Check Viability", items="Full Restore / Full Restore"))
    name, pic, team = CHAMPION
    T.append(trainer("TRAINER_OST_CHAMPION_ALVIN", "LLOYD", "Champion", pic, "Male",
                     [mon(sp, l, ivs="IVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe") for sp, l in team],
                     ai="Check Bad Move / Try To Faint / Check Viability", items="Full Restore / Full Restore"))
    for tag, sp in (("GRASS", "Torterra"), ("FIRE", "Typhlosion-Hisui"), ("WATER", "Samurott-Hisui")):
        T.append(trainer(f"TRAINER_TAREQ_MARLMILLS_{tag}", "TAREQ", "Rival", "Sg Tareq", "Male",
                         [mon("Corviknight", 41), mon("Electivire", 41), mon("Houndoom", 42), mon(sp, 44)],
                         ai="Check Bad Move / Try To Faint / Force Setup First Turn", items="Hyper Potion"))
    for nm, cls, pic, g, ow, team, *_ in YACHT_TRAINERS:   # yacht party (names from namegen)
        T.append(trainer(f"TRAINER_OST_{nm}", nm, cls, pic, g, [mon(sp, l, it[0] if it else None) for sp, l, *it in team],
                         ai="Check Bad Move / Try To Faint / Check Viability", items="Full Restore"))
    T.append(trainer("TRAINER_OST_TANAKA", "TANAKA", "Pkmn Trainer 1", "Sg Tanaka", "Male",
                     [mon("Magnezone", 54), mon("Bisharp", 55), mon("Steelix", 56)], ai="Check Bad Move / Try To Faint",
                     items="Hyper Potion / Hyper Potion"))
    T.append(trainer("TRAINER_OST_MAUREEN", "MAUREEN", "Hex Maniac", "Sg Maureen", "Female",
                     [mon("Spiritomb", 71), mon("Hatterene", 71), mon("Bronzong", 71), mon("Gholdengo", 72),
                      mon("Dusknoir", 72), mon("Hydreigon", 74, "Sitrus Berry")],
                     ai="Check Bad Move / Try To Faint / Check Viability", items="Full Restore / Full Restore"))
    T.append(trainer("TRAINER_OST_BARRETT", "BARRETT", "Hex Maniac", "Sg Order Acolyte", "Male",
                     [mon("Banette", 58), mon("Claydol", 58), mon("Bronzong", 59)], ai="Check Bad Move / Try To Faint"))
    T.append(trainer("TRAINER_OST_VINCE", "VINCE", "Hex Maniac", "Sg Order Acolyte", "Male",
                     [mon("Dusknoir", 59), mon("Golurk", 59), mon("Cofagrigus", 60)], ai="Check Bad Move / Try To Faint"))


# ------------------------------------------------------------------ maps
def _gym_map(town, info_door_idx):
    b, leader, pic, gts, team, tm, line, typewords = GYMS[town]
    n = f"{town}Gym"
    surf = "\n\tgiveitem ITEM_HM_SURF" if b == 3 else ""
    surf += "\n\tgiveitem ITEM_HM_FLY" if b == 6 else ""
    tmpl, keys = (("RustboroCity_Gym", ["Roxanne", "Josh", "Tommy", "GymGuide"]) if b % 2 else
                  ("DewfordTown_Gym", ["Brawly", "Takao", "Jocelyn", "GymGuide"]))
    S = f"""{n}_MapScripts::
	.byte 0

{n}_EventScript_Leader::
	trainerbattle_single TRAINER_LEADER_{leader}, {n}_Text_Intro, {n}_Text_Defeat, {n}_EventScript_Defeated, NO_MUSIC
	msgbox {n}_Text_Post, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_Defeated::
	message {n}_Text_Badge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE0{b}_GET
	giveitem {tm}{surf}
	msgbox {n}_Text_Post, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_Guide::
	msgbox {n}_Text_Guide, MSGBOX_NPC
	end

"""
    for k, gname in enumerate(gts):
        S += (f"{n}_EventScript_T{k}::\n\ttrainerbattle_single TRAINER_OST_{gname}, {n}_Text_T{k}Intro, {n}_Text_T{k}Defeat\n"
              f"\tmsgbox {n}_Text_T{k}Post, MSGBOX_AUTOCLOSE\n\tend\n\n")
        S += text(f"{n}_Text_T{k}Intro", f"{leader} trains us hard. You\\nwon't get past me easily.")
        S += text(f"{n}_Text_T{k}Defeat", "Beaten fair.")
        S += text(f"{n}_Text_T{k}Post", f"{typewords}. Plan for both.")
    S += text(f"{n}_Text_Intro", f"I am {leader}. {line}", "Show me what a surveyor's team can\\ndo.")
    S += text(f"{n}_Text_Defeat", "...You've earned it.")
    S += text(f"{n}_Text_Badge", f"{{PLAYER}} received badge number {b}\\nfrom {leader}!")
    S += text(f"{n}_Text_Post", "Take this TM with it. The road ahead\\nonly gets harder.")
    S += text(f"{n}_Text_Guide", f"This gym fights with {typewords}.\\nBring answers for both.")
    return dict(name=n, template=tmpl, mapsec="MAPSEC_" + snake(town), music="MUS_SG_GYM",
                warps=[(0, town, info_door_idx), (1, town, info_door_idx)],
                keep_objects=[(keys[0], {"script": f"{n}_EventScript_Leader"}), (keys[1], {"script": f"{n}_EventScript_T0"}),
                              (keys[2], {"script": f"{n}_EventScript_T1"}), (keys[3], {"script": f"{n}_EventScript_Guide"})],
                scripts=S)


LINES = {
    "Talclock": ["The Trust holds back desalination\\nmembranes until we cede the tariffs.", "SHERRI runs the gym out on\\nBASALTHOLM. The ferry's on the pier."],
    "Sedgelanding": ["Peatfire meets in the reed-bogs.\\nYou didn't hear that from me.", "The bog glows at night."],
    "Marlmills": ["JUSTIN is in the Respiratory Ward.\\nHis brother visits every evening.", "Every light in Osterra runs\\nthrough Marlmills."],
    "Sedgefell": ["The Trust dumps waste heat up here.\\nThe glacier is weeping.", "MIRIAM keeps her gym on GYPSUMWICK,\\nwhen she isn't off at some party."],
    "Basaltholm": ["The whole town sits on one basalt\\nplug. The sea does the rest.", "Fish at dawn, fight at noon.\\nThat's BASALTHOLM."],
    "Gypsumwick": ["The gypsum flats freeze white every\\nwinter. We cut blocks for the forts.", "The wind off the ice never stops.\\nYou get used to it. Mostly."],
    "Loamcut": ["The deep bore holds something huge.\\nThe ground breathes at night.", "Jingbai digs with his own crew.\\nNo Trust drills here."],
    "Pyritehollow": ["Nobody enters the League without\\neight badges. The bastion sees to it.", "The magistrate never smiles."],
    "PellucidHall": ["Welcome to the Pellucid Hall.\\nOsterra's best wait inside.", "The Director himself is the\\nChampion. Few know that."],
    "Drossmouth": ["Pick a door, traveler. Only one.", "The Order of the One Door does not\\nshout. It waits."],
}


def build(MAPS):
    info = {}
    # towns
    for town, (size, exits, theme, seed, style, secname, music, extra) in TOWNS.items():
        bl = [("center", "center"), ("mart", "mart")]
        if town in GYMS:
            bl.append(("gym", "gym"))
        if town == "PellucidHall":
            bl = [("hall", "gym"), ("center", "center")]
        bl += [("house1", "house_small"), ("house2", "house_wide")] + [(f"x{i}", s) for i, s in enumerate(extra)]
        lid, I = routes.compose_town(town, *size, exits, theme, seed, style, bl)
        info[town] = I
    for r, (size, exits, theme, seed, link, guard) in ROUTES.items():
        lid, I = routes.compose_route(r, *size, exits, theme, seed)
        info[r] = I

    def gap(name, side):
        if name in info:
            return info[name]["exits"][side]
        return {"CobaltreachTown": {"N": 20}}[name][side]

    conns = {}
    for r, (size, exits, theme, seed, (a, sa, b, sb), guard) in ROUTES.items():
        # a --sa--> r (route side OPP[sa]) ; r --(side toward b)--> b
        ra = OPP[sa]
        o = gap(a, sa) - exits[ra]
        conns.setdefault(a, []).append((r, DIRWORD[sa], o))
        conns.setdefault(r, []).append((a, DIRWORD[ra], -o))
        rb = OPP[sb]
        o2 = exits[rb] - gap(b, sb)
        conns.setdefault(r, []).append((b, DIRWORD[rb], o2))
        conns.setdefault(b, []).append((r, DIRWORD[sb], -o2))
    # Cobaltreach gets its north connection
    for m in MAPS:
        if m["name"] == "CobaltreachTown":
            m["connections"] = list(m["connections"]) + conns.pop("CobaltreachTown", [])

    for town, sea in ISLE_SEA.items():
        conns.setdefault(town, []).append((sea, "up", ISLE_OFFSET))
        conns.setdefault(sea, []).append((town, "down", -ISLE_OFFSET))

    heal = []
    for town, (size, exits, theme, seed, style, secname, music, extra) in TOWNS.items():
        I = info[town]
        d = I["doors"]
        sec = "MAPSEC_" + snake(town)
        order = [k for k in d]
        dest = {"center": f"{town}Center1F", "mart": f"{town}Mart", "gym": f"{town}Gym", "hall": f"{town}League",
                "house1": f"{town}House1", "house2": f"{town}House2", "x0": f"{town}Special0", "x1": f"{town}Special1"}
        S = f"{town}_MapScripts::\n\t.byte 0\n\n"
        lines = LINES[town]
        S += npc(f"{town}_EventScript_Local1", lines[0]) + npc(f"{town}_EventScript_Local2", lines[1])
        S += f"{town}_EventScript_Sign::\n\tmsgbox {town}_Text_Sign, MSGBOX_SIGN\n\tend\n\n" + text(f"{town}_Text_Sign", f"{secname}")
        objs = []
        spots = list(I["spots"])
        for k, key in enumerate(("Local1", "Local2")):
            if spots:
                x, y = spots.pop(0)
                objs.append(dict(gfx=GFX + ("WOMAN_2" if k else "MAN_3"), x=x, y=y, move="MOVEMENT_TYPE_LOOK_AROUND",
                                 script=f"{town}_EventScript_{key}"))
        # story beats
        if town == "Marlmills":
            S += f"""{town}_EventScript_Tareq::
	lock
	faceplayer
	goto_if_set FLAG_UNUSED_0x028, {town}_EventScript_TareqDone
	msgbox {town}_Text_TareqIntro, MSGBOX_DEFAULT
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 0, {town}_EventScript_TGrass
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 2, {town}_EventScript_TWater
	trainerbattle_no_intro TRAINER_TAREQ_MARLMILLS_FIRE, {town}_Text_TareqDefeat
	goto {town}_EventScript_TareqAfter
{town}_EventScript_TGrass::
	trainerbattle_no_intro TRAINER_TAREQ_MARLMILLS_GRASS, {town}_Text_TareqDefeat
	goto {town}_EventScript_TareqAfter
{town}_EventScript_TWater::
	trainerbattle_no_intro TRAINER_TAREQ_MARLMILLS_WATER, {town}_Text_TareqDefeat
	goto {town}_EventScript_TareqAfter
{town}_EventScript_TareqAfter::
	setflag FLAG_UNUSED_0x028
	msgbox {town}_Text_TareqAfter, MSGBOX_DEFAULT
	release
	end
{town}_EventScript_TareqDone::
	msgbox {town}_Text_TareqAfter, MSGBOX_DEFAULT
	release
	end

"""
            S += text(f"{town}_Text_TareqIntro", "TAREQ: I'm Commander TANAKA's aide\\nnow. JUSTIN is upstairs in the ward.",
                      "I don't get to stop and talk.\\nSo let's do the other thing.")
            S += text(f"{town}_Text_TareqDefeat", "...Every time.")
            S += text(f"{town}_Text_TareqAfter", "TAREQ: There's a map in TANAKA's\\noffice. SILTBARROW is crossed out.",
                      "I need to know what it means\\nbefore I decide anything.")
            x, y = spots.pop(0)
            objs.append(dict(gfx=GFX + "SG_TAREQ", x=x, y=y, move="MOVEMENT_TYPE_LOOK_AROUND", script=f"{town}_EventScript_Tareq"))
        if town == "Loamcut":
            S += (f"{town}_EventScript_Tanaka::\n\ttrainerbattle_single TRAINER_OST_TANAKA, {town}_Text_TanakaIntro, {town}_Text_TanakaDefeat\n"
                  f"\tmsgbox {town}_Text_TanakaPost, MSGBOX_AUTOCLOSE\n\tend\n\n")
            S += text(f"{town}_Text_TanakaIntro", "TANAKA: The rig stays sealed.\\nThe titan under it powers a city.",
                      "Outer towns are a rounding error.\\nYou are a rounding error.")
            S += text(f"{town}_Text_TanakaDefeat", "Lloyd will hear about this.")
            S += text(f"{town}_Text_TanakaPost", "The Director's numbers don't\\nchange because you won a fight.")
            x, y = spots.pop(0)
            objs.append(dict(gfx=GFX + "MAN_5", x=x, y=y, move="MOVEMENT_TYPE_LOOK_AROUND", trainer_type="TRAINER_TYPE_NORMAL",
                             sight=3, script=f"{town}_EventScript_Tanaka"))
        if town == "Sedgelanding":
            S += npc(f"{town}_EventScript_Giles",
                     "GILES FRANCOIS. Peatfire, if you\\nwant a name for it.",
                     "We cut pipes so the outer towns\\nkeep their water. Sometimes the\\lwrong people get hurt.",
                     "I hate that. I do it anyway.")
            x, y = spots.pop(0)
            objs.append(dict(gfx=GFX + "MAN_2", x=x, y=y, move="MOVEMENT_TYPE_LOOK_AROUND", script=f"{town}_EventScript_Giles"))
        if town == "Drossmouth":
            for who in ("BARRETT", "VINCE"):
                S += (f"{town}_EventScript_{who}::\n\ttrainerbattle_single TRAINER_OST_{who}, {town}_Text_{who}Intro, {town}_Text_{who}Defeat\n"
                      f"\tmsgbox {town}_Text_{who}Post, MSGBOX_AUTOCLOSE\n\tend\n\n")
                S += text(f"{town}_Text_{who}Intro", f"{who}: You came to the door and\\nwould not choose. Then fight.")
                S += text(f"{town}_Text_{who}Defeat", "The door stays open for you.")
                S += text(f"{town}_Text_{who}Post", "High Chooser MAUREEN waits in\\nthe chapel. Go and choose.")
                x, y = spots.pop(0)
                objs.append(dict(gfx=GFX + "HEX_MANIAC", x=x, y=y, move="MOVEMENT_TYPE_LOOK_AROUND",
                                 trainer_type="TRAINER_TYPE_NORMAL", sight=3, script=f"{town}_EventScript_{who}"))
        if style == "isle":
            tx, ty = TOWNS["Talclock"][0]
            S += f"""{town}_EventScript_Captain::
	msgbox {town}_Text_Captain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, {town}_EventScript_CaptainStay
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_TALCLOCK, {tx // 2 - 2}, {ty - 6}
	waitstate
	end

{town}_EventScript_CaptainStay::
	release
	end

"""
            S += text(f"{town}_Text_Captain", "CAPTAIN: Back to TALCLOCK?")
            cpx, cpy = I["captain"]
            objs.append(dict(gfx=GFX + "SAILOR", x=cpx, y=cpy, move="MOVEMENT_TYPE_FACE_LEFT", script=f"{town}_EventScript_Captain"))
            objs.append(dict(gfx=GFX + "SG_FERRY", x=cpx - 4, y=cpy - 1, move="MOVEMENT_TYPE_NONE", script="0x0"))
        if town == "Basaltholm":                                   # party yacht: bouncer on the nearest beach tile
            cv = I["canvas"]
            free = lambda p: p in cv.island_cells and p not in cv.blocked and p not in set(d.values())
            yx, yy = 33, size[1] - 3
            gang = min((p for p in cv.island_cells if free(p) and free((p[0] + 1, p[1])) and p[1] < yy - 3),
                       key=lambda p: (abs(p[0] - yx) + abs(p[1] - (yy - 4)), p))
            info["Basaltholm"]["gangway"] = gang
            S += f"""{town}_EventScript_Bouncer::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE05_GET, {town}_EventScript_BouncerNo
	msgbox {town}_Text_BouncerYes, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, {town}_EventScript_BouncerBye
	closemessage
	playse SE_SHIP
	warp MAP_BASALTHOLM_YACHT, 8
	waitstate
	end

{town}_EventScript_BouncerNo::
	msgbox {town}_Text_BouncerNo, MSGBOX_DEFAULT
	release
	end

{town}_EventScript_BouncerBye::
	release
	end

"""
            S += text(f"{town}_Text_BouncerNo", "BOUNCER: Private party on the yacht.\\nTrainers with five badges or more.",
                      "Come back when you're somebody.")
            S += text(f"{town}_Text_BouncerYes", "BOUNCER: Five badges? You're on the\\nlist. Fair warning, these folks\\lbattle with serious money.",
                      "Head aboard?")
            objs.append(dict(gfx=GFX + "MAN_5", x=gang[0] + 1, y=gang[1], move="MOVEMENT_TYPE_FACE_LEFT",
                             script=f"{town}_EventScript_Bouncer"))
        if town == "Basaltholm":                                   # liner and yacht moored in the south roads
            w_, h_ = size
            for gfx, x, y in (("SG_CRUISE_BOW", 10, h_ - 2), ("SG_CRUISE_STERN", 14, h_ - 2), ("SG_YACHT", 33, h_ - 3)):
                objs.append(dict(gfx=GFX + gfx, x=x, y=y, move="MOVEMENT_TYPE_NONE", script="0x0"))
        if town == "Gypsumwick":
            gdx, gdy = d["gym"]
            S += f"""{town}_EventScript_IceGuard::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE05_GET, {town}_EventScript_IceShut
	msgbox {town}_Text_LeaderAway, MSGBOX_DEFAULT
	release
	end

{town}_EventScript_IceShut::
	msgbox {town}_Text_IceShut, MSGBOX_DEFAULT
	release
	end

"""
            S += text(f"{town}_Text_IceShut", "The gym doors are iced shut.\\nMIRIAM only opens them for trainers\\lwith five badges.")
            S += text(f"{town}_Text_LeaderAway", "You've got the badges, but the gym\\nhas no leader today.",
                      "MIRIAM sailed off to the yacht party\\noff BASALTHOLM. Again.",
                      "If you can drag her back here,\\nshe'll battle you. Good luck.")
            objs.append(dict(gfx=GFX + "MAN_5", x=gdx, y=gdy + 1, move="MOVEMENT_TYPE_FACE_DOWN",
                             script=f"{town}_EventScript_IceGuard", flag="FLAG_GYM6_LEADER_BACK"))
        # guard: route exits gated by badge flags are guarded on the route side (see routes below)
        warps_xy = [(*d[k], dest[k], 0) for k in order]
        if town == "Basaltholm":
            gx, gy = info["Basaltholm"]["gangway"]
            warps_xy.append((gx, gy, "BasaltholmYacht", 8))
            MAPS.extend(_yacht_maps(len(order), (gx, gy)))
        m = dict(name=town, template="OldaleTown", layout=f"LAYOUT_{snake(town)}", mapsec=sec, music=music,
                 connections=conns.get(town, []), warps_xy=warps_xy, objects=objs,
                 signs=[dict(x=I["sign"][0], y=I["sign"][1], script=f"{town}_EventScript_Sign")], scripts=S)
        MAPS.append(m)
        idx = {k: i for i, k in enumerate(order)}
        # interiors
        MAPS.append(dict(name=f"{town}Center1F", template="OldaleTown_PokemonCenter_1F", mapsec=sec, music="MUS_POKE_CENTER",
                         warps=[(0, town, idx["center"]), (1, town, idx["center"]), (2, f"{town}Center2F", 0)],
                         keep_objects=["Nurse"], scripts=f"{town}Center1F_MapScripts::\n\t.byte 0\n\n"))
        MAPS.append(dict(name=f"{town}Center2F", template="OldaleTown_PokemonCenter_2F", mapsec=sec, music="MUS_POKE_CENTER",
                         warps=[(0, f"{town}Center1F", 2), (1, "UNION_ROOM", 0), (2, "TRADE_CENTER", 0)],
                         keep_objects=["UnionRoom", "WirelessClub", "DirectCorner", "MysteryGift"],
                         scripts=f"{town}Center2F_MapScripts::\n\t.byte 0\n\n"))
        if "mart" in idx:
            MAPS.append(dict(name=f"{town}Mart", template="OldaleTown_Mart", mapsec=sec, music="MUS_POKE_MART",
                             warps=[(0, town, idx["mart"]), (1, town, idx["mart"])], keep_objects=["Clerk"],
                             scripts=f"{town}Mart_MapScripts::\n\t.byte 0\n\n"))
        if "gym" in idx:
            import gym_import
            if town in gym_import.CONFIG:
                MAPS.extend(gym_import.build_specs(town, idx["gym"], GYMS[town]))   # real vanilla puzzle gym
            else:
                MAPS.append(_gym_map(town, idx["gym"]))
        for hk, tmpl in (("house1", "OldaleTown_House1"), ("house2", "OldaleTown_House2"), ("x0", "OldaleTown_House1"),
                         ("x1", "OldaleTown_House2")):
            if hk not in idx:
                continue
            hn = dest[hk]
            special = {"Marlmills": {"x0": ("Respiratory Ward", ["JUSTIN: My brother says the Trust\\nis paying for all this.",
                                                                 "I wish he looked happier about it."])},
                       "Drossmouth": {"x0": ("Chapel of the One Door", ["MAUREEN: Every guest chooses one.\\nThe Doorkeeper in the CHOOSING\\lHALL holds your gift.",
                                                                        "Choose well. A door opened does not\\nopen twice."])}}.get(town, {}).get(hk)
            lines = special[1] if special else [f"Life in {secname} is hard,\\nbut it's ours.", "Have you met the Gym Leader?"]
            if town == "Drossmouth" and hk == "x0":            # Chapel of the One Door: the Order holds the seal
                MAPS.append(dict(name=hn, template=tmpl, mapsec=sec, music=music,
                                 warps=[(0, town, idx[hk]), (1, town, idx[hk])],
                                 objects=[dict(gfx=GFX + "EXPERT_F", x=6, y=4, move="MOVEMENT_TYPE_FACE_DOWN",
                                               script=f"{hn}_EventScript_Maureen")],
                                 scripts=f"{hn}_MapScripts::\n\t.byte 0\n\n" + _maureen(hn)))
                continue
            MAPS.append(dict(name=hn, template=tmpl, mapsec=sec, music=music,
                             warps=[(0, town, idx[hk]), (1, town, idx[hk])],
                             objects=[dict(gfx=GFX + ("EXPERT_F" if special else "WOMAN_5"), x=6 if tmpl.endswith("1") else 4, y=4,
                                           script=f"{hn}_EventScript_Resident")],
                             scripts=f"{hn}_MapScripts::\n\t.byte 0\n\n" + npc(f"{hn}_EventScript_Resident", *lines)))
        if town == "PellucidHall":
            MAPS.append(_league_map(idx["hall"]))
        # heal location: the tile below the center door
        cxd, cyd = d["center"]
        heal.append({"id": f"HEAL_LOCATION_{snake(town)}", "map": f"MAP_{snake(town)}", "x": cxd, "y": cyd + 1,
                     "respawn_map": f"MAP_{snake(town)}_CENTER1_F", "respawn_npc": "LOCALID_OLDALE_NURSE"})

    # routes
    for r, (size, exits, theme, seed, link, guard) in ROUTES.items():
        I = info[r]
        S = f"{r}_MapScripts::\n\t.byte 0\n\n"
        objs = []
        if guard:
            S += npc(f"{r}_EventScript_Guard", "PELLUCID TRUST CHECKPOINT.\\nCome back with more badges.",
                     "Orders are orders.")
            # stand in the road just inside the route's entry from town A
            side = OPP[link[1]]
            p = exits[side]
            gx, gy = {"N": (p, 2), "S": (p, size[1] - 3), "W": (2, p), "E": (size[0] - 3, p)}[side]
            for k in range(2):
                objs.append(dict(gfx=GFX + "MAN_5", x=gx + (k if side in "NS" else 0), y=gy + (k if side in "EW" else 0),
                                 move="MOVEMENT_TYPE_FACE_DOWN", script=f"{r}_EventScript_Guard", flag=guard))
        S += npc(f"{r}_EventScript_Hiker", "The basin looks different from up\\nhere. Like a wound healing badly.")
        if I["spots"]:
            x, y = I["spots"][0]
            objs.append(dict(gfx=GFX + "HIKER", x=x, y=y, move="MOVEMENT_TYPE_LOOK_AROUND", script=f"{r}_EventScript_Hiker"))
        rmus = "MUS_SG_ROUTE_NORTH" if r in ("OsterraRoute6", "OsterraRoute9", "VictoryRoad") else "MUS_SG_GORSEFORD" if r in ("OsterraRoute3", "OsterraRoute4") else "MUS_SG_PUMICE"
        MAPS.append(dict(name=r, template="Route101", layout=f"LAYOUT_{snake(r)}", mapsec="MAPSEC_" + snake(r), music=rmus,
                         connections=conns.get(r, []), objects=objs, scripts=S))

    # ---- the sea: three open-water maps reached by ferry from Talclock's pier
    tw, th = TOWNS["Talclock"][0]
    pier = (tw // 2 - 2, th - 5)
    ferry = "Talclock_EventScript_Ferry"
    fs = f"""{ferry}::
	lock
	faceplayer
	msgbox Talclock_Text_FerryAsk, MSGBOX_DEFAULT
	dynmultipush Talclock_Text_FerryBasaltholm, 0
	dynmultipush Talclock_Text_FerryWest, 1
	dynmultipush Talclock_Text_FerrySouth, 2
	dynmultipush Talclock_Text_FerryEast, 3
	dynmultipush Talclock_Text_FerryGypsumwick, 4
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Talclock_EventScript_FerryBye
	goto_if_eq VAR_RESULT, 0, Talclock_EventScript_FerryToBasaltholm
	goto_if_unset FLAG_BADGE03_GET, Talclock_EventScript_FerryClosed
	goto_if_eq VAR_RESULT, 1, Talclock_EventScript_FerryToWest
	goto_if_eq VAR_RESULT, 2, Talclock_EventScript_FerryToSouth
	goto_if_eq VAR_RESULT, 3, Talclock_EventScript_FerryToEast
	goto_if_unset FLAG_BADGE05_GET, Talclock_EventScript_FerryIce
	goto Talclock_EventScript_FerryToGypsumwick

Talclock_EventScript_FerryClosed::
	msgbox Talclock_Text_FerryClosed, MSGBOX_DEFAULT
	release
	end

Talclock_EventScript_FerryIce::
	msgbox Talclock_Text_FerryIce, MSGBOX_DEFAULT
	release
	end

Talclock_EventScript_FerryBye::
	release
	end

"""
    for town in ISLE_SEA:
        ddx, ddy = info[town]["dock"]
        fs += f"Talclock_EventScript_FerryTo{town}::\n\tmsgbox Talclock_Text_FerryGo, MSGBOX_DEFAULT\n\tclosemessage\n\tplayse SE_SHIP\n\twaitse\n\twarp MAP_{snake(town)}, {ddx}, {ddy}\n\twaitstate\n\tend\n\n"
        fs += text(f"Talclock_Text_Ferry{town}", TOWNS[town][5].title())
    sea_info = {}
    for i, (sea, (title, isles)) in enumerate(SEAS.items()):
        lid, SI = routes.compose_sea(sea, 64, 48, [(k, x, y, w, h) for _n, k, x, y, w, h, _l in isles], 61 + i)
        sea_info[sea] = SI
        dx, dy = SI["docks"]["pier"]
        short = sea.replace("OsterraSea", "")
        fs += f"Talclock_EventScript_FerryTo{short}::\n\tmsgbox Talclock_Text_FerryGo, MSGBOX_DEFAULT\n\tclosemessage\n\tplayse SE_SHIP\n\twaitse\n\twarp MAP_{snake(sea)}, {dx}, {dy - 1}\n\twaitstate\n\tend\n\n"
        S2 = f"{sea}_MapScripts::\n\t.byte 0\n\n"
        S2 += f"""{sea}_EventScript_Captain::
	msgbox {sea}_Text_Captain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, {sea}_EventScript_Stay
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_TALCLOCK, {pier[0]}, {pier[1] - 1}
	waitstate
	end

{sea}_EventScript_Stay::
	release
	end

"""
        S2 += text(f"{sea}_Text_Captain", "CAPTAIN: Back to TALCLOCK?")
        objs = [dict(gfx=GFX + "SAILOR", x=dx + 1, y=dy - 1, move="MOVEMENT_TYPE_FACE_LEFT", script=f"{sea}_EventScript_Captain")]
        for (nm, key, x, y, w, h, lore) in isles:
            if key == "pier":
                continue
            px, py = SI["docks"][key]
            S2 += npc(f"{sea}_EventScript_{key}", f"{nm}\\n{lore.split(chr(92))[0]}", *([l for l in [lore]]))
            objs.append(dict(gfx=GFX + "FISHERMAN", x=px, y=py - 1, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{sea}_EventScript_{key}"))
        MAPS.append(dict(name=sea, template="Route101", layout=lid, mapsec="MAPSEC_" + snake(sea), music="MUS_SG_ROUTE_SEA",
                         map_type="MAP_TYPE_ROUTE", connections=conns.get(sea, []), objects=objs, scripts=S2))
    fs += text("Talclock_Text_FerryAsk", "CAPTAIN: The salt ferry runs to the\\nisland towns and the open seas.")
    fs += text("Talclock_Text_FerryWest", "West Sea") + text("Talclock_Text_FerrySouth", "South Sea") + text("Talclock_Text_FerryEast", "East Sea")
    fs += text("Talclock_Text_FerryClosed", "CAPTAIN: Open water needs SURF.\\nWin SHERRI's badge in BASALTHOLM\\lfirst and I'll take you anywhere.")
    fs += text("Talclock_Text_FerryGo", "All aboard!")
    fs += text("Talclock_Text_FerryIce", "CAPTAIN: GYPSUMWICK is iced in.\\nThe channel opens once you hold\\lfive badges.")
    for m in MAPS:
        if m["name"] == "Talclock":
            m["scripts"] += fs
            m["objects"].append(dict(gfx=GFX + "SAILOR", x=pier[0], y=pier[1], move="MOVEMENT_TYPE_FACE_UP", script=ferry))
            m["objects"].append(dict(gfx=GFX + "SG_FERRY", x=pier[0] - 3, y=pier[1], move="MOVEMENT_TYPE_NONE", script="0x0"))

    # Siltbarrow / Galenabarrow / Cobaltreach heal points too
    for town, dx, dy in (("SiltbarrowTown", 20, 8), ("GalenabarrowTown", 22, 19), ("CobaltreachTown", 13, 15)):
        base = town.replace("Town", "")
        heal.append({"id": f"HEAL_LOCATION_{snake(town)}", "map": f"MAP_{snake(town)}", "x": dx, "y": dy,
                     "respawn_map": f"MAP_{snake(base)}_CENTER1_F", "respawn_npc": "LOCALID_OLDALE_NURSE"})
    _write_heal(heal)
    _register_mapsecs([(snake(sea), SEAS[sea][0]) for sea in SEAS] + [(snake(t), TOWNS[t][5]) for t in TOWNS] + [(snake(r), "ROUTE " + r.replace("OsterraRoute", "")
                       if r.startswith("OsterraRoute") else re.sub(r"(?<=[a-z])(?=[A-Z])", " ", r).upper()) for r in ROUTES])
    return info


def _register_mapsecs(pairs):
    p = os.path.join(ROOT, "src", "data", "region_map", "region_map_sections.json")
    j = json.load(open(p))
    have = {s["id"] for s in j["map_sections"]}
    for i, (sid, name) in enumerate(pairs):
        if "MAPSEC_" + sid in have:
            continue
        j["map_sections"].append({"id": "MAPSEC_" + sid, "name": name[:16], "x": 1 + i % 26, "y": 0, "width": 1, "height": 1})
    json.dump(j, open(p, "w"), indent=2)


# ---- the party yacht off Basaltholm (gym 6 side quest; optional guests are a badge-7 challenge)
# name (namegen), class, pic, gender, overworld, team, map, x, y, facing
YACHT_TRAINERS = [
    ("OSKAR", "Gentleman", "Gentleman", "Male", "GENTLEMAN", [("Toucannon", 51), ("Lucario", 52), ("Arcanine", 53, "Sitrus Berry")],
     "BasaltholmYacht", 2, 6, "RIGHT"),
    ("GEOFFREY", "Rich Boy", "Rich Boy", "Male", "RICH_BOY", [("Gyarados", 58), ("Magnezone", 59), ("Garchomp", 60, "Sitrus Berry")],
     "BasaltholmYacht", 16, 7, "LEFT"),
    ("PATRICIA", "Beauty", "Beauty", "Female", "BEAUTY", [("Milotic", 58), ("Gardevoir", 59), ("Sylveon", 60, "Sitrus Berry")],
     "BasaltholmYacht", 12, 2, "DOWN"),
    ("MARGARET", "Lady", "Lady", "Female", "WOMAN_2", [("Florges", 57), ("Primarina", 58), ("Togekiss", 59, "Sitrus Berry")],
     "BasaltholmYachtCabins", 3, 13, "DOWN"),
    ("NIGEL", "Gentleman", "Gentleman", "Male", "GENTLEMAN", [("Aegislash", 59), ("Hydreigon", 60), ("Metagross", 61, "Sitrus Berry")],
     "BasaltholmYachtCabins", 23, 14, "DOWN"),
    ("EVELYN", "Lady", "Lady", "Female", "WOMAN_5", [("Kingdra", 60), ("Volcarona", 61), ("Dragonite", 62, "Sitrus Berry")],
     "BasaltholmYachtCabins", 23, 4, "DOWN"),
]
YACHT_LINES = {
    "OSKAR": ("OSKAR: My yacht, my party, my rules.\\nRule one: nobody leaves with MIRIAM.", "...Fine. Take her. Rule one is void.",
                 "Rule two is still dessert at midnight."),
    "GEOFFREY": ("GEOFFREY: Daddy bought me this team.\\nDaddy has excellent taste.", "I'll just buy a better one.",
                 "Come back after your seventh badge.\\nI'll have upgraded by then."),
    "PATRICIA": ("PATRICIA: You're blocking the sunset.\\nBattle me or move.", "Ugh. You win. Move anyway.",
                 "The light off the salt flats is\\nworth the whole trip."),
    "MARGARET": ("MARGARET: A private cabin is private.\\nI'll make an exception for a duel.", "How rude. How thrilling.",
                 "I'll be telling everyone about this\\nat brunch."),
    "NIGEL": ("NIGEL: I collect rare things. You'd\\nbe the first rare trainer.", "...Not for sale, I see.",
              "Eight badges would make you priceless."),
    "EVELYN": ("EVELYN: The VIP suite is for winners.\\nLet's find out which one of us that is.", "Then the suite is yours. For now.",
               "Champions drink here. One day,\\nmaybe you."),
}


def _yacht_maps(arrival_idx, shore):
    sx, sy = shore
    deck, cab = "BasaltholmYacht", "BasaltholmYachtCabins"
    S = {deck: f"{deck}_MapScripts::\n\t.byte 0\n\n", cab: f"{cab}_MapScripts::\n\t.byte 0\n\n"}
    objs = {deck: [], cab: []}
    face = {"LEFT": "MOVEMENT_TYPE_FACE_LEFT", "RIGHT": "MOVEMENT_TYPE_FACE_RIGHT", "DOWN": "MOVEMENT_TYPE_FACE_DOWN", "UP": "MOVEMENT_TYPE_FACE_UP"}
    for nm, cls, pic, g, ow, team, mp, x, y, f in YACHT_TRAINERS:
        lab = f"{mp}_EventScript_{nm.title()}"
        intro, defeat, post = YACHT_LINES[nm]
        S[mp] += (f"{lab}::\n\ttrainerbattle_single TRAINER_OST_{nm}, {lab}Intro, {lab}Defeat\n"
                  f"\tmsgbox {lab}Post, MSGBOX_AUTOCLOSE\n\tend\n\n")
        S[mp] += text(f"{lab}Intro", intro) + text(f"{lab}Defeat", defeat) + text(f"{lab}Post", post)
        objs[mp].append(dict(gfx=GFX + ow, x=x, y=y, move=face[f], trainer_type="TRAINER_TYPE_NORMAL", sight=2, script=lab))
    # the missing gym leader, dancing on the aft deck
    S[deck] += f"""{deck}_EventScript_Miriam::
	lock
	faceplayer
	goto_if_not_defeated TRAINER_OST_OSKAR, {deck}_EventScript_MiriamParty
	msgbox {deck}_Text_MiriamDeal, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_GYM6_LEADER_BACK
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	msgbox {deck}_Text_MiriamGone, MSGBOX_DEFAULT
	release
	end

{deck}_EventScript_MiriamParty::
	msgbox {deck}_Text_MiriamParty, MSGBOX_DEFAULT
	release
	end

{deck}_EventScript_Deckhand::
	msgbox {deck}_Text_Deckhand, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, {deck}_EventScript_DeckhandStay
	closemessage
	warp MAP_BASALTHOLM, {sx}, {sy}
	waitstate
	end

{deck}_EventScript_DeckhandStay::
	release
	end

"""
    S[deck] += text(f"{deck}_Text_MiriamParty", "MIRIAM: Gym? What gym? It's summer\\non the deck and winter at home.",
                    "OSKAR says nobody leaves his\\nparty early. Beat him and maybe\\lI'll think about it.")
    S[deck] += text(f"{deck}_Text_MiriamDeal", "MIRIAM: You actually beat OSKAR?\\nAll right, all right. A deal's a deal.",
                    "Meet me at the GYPSUMWICK GYM.\\nAnd bring a coat.")
    S[deck] += text(f"{deck}_Text_MiriamGone", "MIRIAM caught the next tender\\nback to GYPSUMWICK.")
    S[deck] += text(f"{deck}_Text_Deckhand", "DECKHAND: Gangway's down. Back to\\nBASALTHOLM?")
    for k, (x, y, who, line) in enumerate(((6, 10, "WOMAN_3", "This party has been going for\\nthree days. Nobody knows why."),
                                          (13, 10, "MAN_3", "The buffet is all salt-cured fish.\\nThis is still the best night ever."))):
        lab = f"{deck}_EventScript_Guest{k}"
        S[deck] += npc(lab, line)
        objs[deck].append(dict(gfx=GFX + who, x=x, y=y, move="MOVEMENT_TYPE_LOOK_AROUND", script=lab))
    objs[deck].append(dict(gfx=GFX + "SG_MIRIAM", x=9, y=11, move="MOVEMENT_TYPE_ROTATE_CLOCKWISE",
                           script=f"{deck}_EventScript_Miriam", flag="FLAG_GYM6_LEADER_BACK"))
    objs[deck].append(dict(gfx=GFX + "SAILOR", x=17, y=3, move="MOVEMENT_TYPE_FACE_LEFT", script=f"{deck}_EventScript_Deckhand"))
    sec = "MAPSEC_BASALTHOLM"
    corridor_dest = [0, 2, 4, 6, 8, 9, 10, 11]
    rooms_dest = [0, 0, 1, 1, 2, 2, 3, 3, 4, 5, 6, 7]
    return [dict(name=deck, template="SSTidalCorridor", mapsec=sec, music="MUS_SG_ISLAND",
                 warps=[(i, cab, d) for i, d in enumerate(corridor_dest)] + [(8, "Basaltholm", arrival_idx)],
                 objects=objs[deck], scripts=S[deck]),
            dict(name=cab, template="SSTidalRooms", mapsec=sec, music="MUS_SG_ISLAND",
                 warps=[(i, deck, d) for i, d in enumerate(rooms_dest)], objects=objs[cab], scripts=S[cab])]


def _maureen(n):
    """High Chooser MAUREEN keeps the stolen seal of the thing behind the door (legend_sites.py 'door')."""
    S = f"""{n}_EventScript_Maureen::
	lock
	faceplayer
	goto_if_defeated TRAINER_OST_MAUREEN, {n}_EventScript_MaureenAfter
	goto_if_unset FLAG_CLUE1_DOOR, {n}_EventScript_MaureenCalm
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, {n}_EventScript_MaureenCalm
	goto_if_not_defeated TRAINER_OST_BARRETT, {n}_EventScript_MaureenWardens
	goto_if_not_defeated TRAINER_OST_VINCE, {n}_EventScript_MaureenWardens
	msgbox {n}_Text_MaureenConfront, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_OST_MAUREEN, {n}_Text_MaureenDefeat
	msgbox {n}_Text_MaureenYield, MSGBOX_DEFAULT
	setflag FLAG_CLUE_DOOR
	release
	end

{n}_EventScript_MaureenCalm::
	msgbox {n}_Text_MaureenCalm, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_MaureenWardens::
	msgbox {n}_Text_MaureenWardens, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_MaureenAfter::
	msgbox {n}_Text_MaureenAfter, MSGBOX_DEFAULT
	release
	end

"""
    S += text(f"{n}_Text_MaureenCalm", "MAUREEN: Every guest chooses one.\\nThe Doorkeeper in the CHOOSING\\lHALL holds your gift.",
              "Choose well. A door opened does not\\nopen twice.")
    S += text(f"{n}_Text_MaureenWardens", "MAUREEN: You know about the seal.\\nHow tiresome.",
              "My Wardens BARRETT and VINCE stand\\noutside. Get past them first.")
    S += text(f"{n}_Text_MaureenConfront", "MAUREEN: So the shrine keeper sent\\nyou. She guarded a cage and called\\lit a shrine.",
              "Behind the One Door waits the only\\nguest worth choosing. It was shut\\lout for being honest about hate.",
              "Choose it with us, or choose to\\nstop me. Those are the doors.")
    S += text(f"{n}_Text_MaureenDefeat", "...The door does not care who\\nopens it.")
    S += text(f"{n}_Text_MaureenYield", "MAUREEN: Take the seal, then. The\\nstone outside the chapel will\\lanswer it.",
              "Open the door and you will see\\nwhat we saw. Then you will kneel.")
    S += text(f"{n}_Text_MaureenAfter", "MAUREEN: You hold the seal now.\\nThe door is yours to open, or not.")
    return S


def _league_map(door_idx):
    n = "PellucidHallLeague"
    S = f"{n}_MapScripts::\n\t.byte 0\n\n"
    keys = ["Josh", "Tommy", "Marc", "GymGuide", "Roxanne"]
    for k, (name, pic, team) in enumerate(ELITE):
        S += (f"{n}_EventScript_E{k}::\n\ttrainerbattle_single TRAINER_OST_E4_{name}, {n}_Text_E{k}Intro, {n}_Text_E{k}Defeat\n"
              f"\tmsgbox {n}_Text_E{k}Post, MSGBOX_AUTOCLOSE\n\tend\n\n")
        S += text(f"{n}_Text_E{k}Intro", f"{name} of the ELITE FOUR.\\nOnly the best pass this hall.")
        S += text(f"{n}_Text_E{k}Defeat", "Go on. The next one waits.")
        S += text(f"{n}_Text_E{k}Post", "The Director waits at the end.")
    S += f"""{n}_EventScript_Champion::
	lockall
	trainerbattle_single TRAINER_OST_CHAMPION_ALVIN, {n}_Text_ChampIntro, {n}_Text_ChampDefeat, {n}_EventScript_ChampDefeated, NO_MUSIC
	releaseall
	end

{n}_EventScript_ChampDefeated::
	msgbox {n}_Text_ChampAfter, MSGBOX_DEFAULT
	special HealPlayerParty
	dofieldeffect FLDEFF_HALL_OF_FAME_RECORD
	waitfieldeffect FLDEFF_HALL_OF_FAME_RECORD
	delay 40
	call EverGrandeCity_HallOfFame_EventScript_SetGameClearFlags
	setrespawn HEAL_LOCATION_SILTBARROW_TOWN
	fadescreenspeed FADE_TO_BLACK, 24
	special GameClear
	releaseall
	end

"""
    S += text(f"{n}_Text_ChampIntro", "ALVIN LLOYD: I wrote the numbers\\nthat decided which towns would live.",
              "Prove to me the arithmetic is\\nwrong. I would like to be wrong.")
    S += text(f"{n}_Text_ChampDefeat", "...Then I was wrong.")
    S += text(f"{n}_Text_ChampAfter", "The grid compact will be rewritten.\\nEvery town gets a vote.",
              "Congratulations, Champion of\\nOSTERRA.")
    return dict(name=n, template="RustboroCity_Gym", mapsec="MAPSEC_PELLUCID_HALL", music="MUS_SG_GYM",
                warps=[(0, "PellucidHall", door_idx), (1, "PellucidHall", door_idx)],
                keep_objects=[(keys[0], {"script": f"{n}_EventScript_E0"}), (keys[1], {"script": f"{n}_EventScript_E1"}),
                              (keys[2], {"script": f"{n}_EventScript_E2"}), (keys[3], {"script": f"{n}_EventScript_E3", "trainer_type": "TRAINER_TYPE_NORMAL", "trainer_sight_or_berry_tree_id": "2"}),
                              (keys[4], {"script": f"{n}_EventScript_Champion"})],
                scripts=S)


def _write_heal(entries):
    p = os.path.join(ROOT, "src", "data", "heal_locations.json")
    j = json.load(open(p))
    ids = {e["id"] for e in entries}
    j["heal_locations"] = [e for e in j["heal_locations"] if e["id"] not in ids] + entries
    json.dump(j, open(p, "w"), indent=2)
