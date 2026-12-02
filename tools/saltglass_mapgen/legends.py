"""Builds the Legendary system: sanctum maps, Wardens, the Choosing Hall registry, flags.

Imported by world_spec.py (maps), trainers_spec.py (Wardens) and run directly to
regenerate include/constants/flags_legends.h:  python3 tools/saltglass_mapgen/legends.py
"""
import json
import os
import random
import re
import secrets
import sys

sys.path.insert(0, os.path.dirname(__file__))
import legendaries_spec as L  # noqa: E402
import namegen  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
INFO = os.path.join(ROOT, "src", "data", "pokemon", "species_info")
NAMES_CACHE = os.path.join(os.path.dirname(__file__), "warden_names.json")
FLAGS_H = os.path.join(ROOT, "include", "constants", "flags_legends.h")
SPECIES_H = os.path.join(ROOT, "include", "constants", "species.h")

GROUP = {g[0]: g for g in L.GROUPS}


def map_id(name):
    return "MAP_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).upper()


def species_list():
    text = open(SPECIES_H).read()
    return set(re.findall(r"SPECIES_([A-Z0-9_]+)\s*(?:=|,)", text))


def read_types():
    types = {}
    for fn in sorted(os.listdir(INFO)):
        if not fn.endswith(".h"):
            continue
        t = open(os.path.join(INFO, fn)).read()
        for m in re.finditer(r"\[SPECIES_([A-Z0-9_]+)\] =\s*\{(.*?)\n    \},", t, re.S):
            tm = re.search(r"\.types = MON_TYPES\(([^)]*)\)", m.group(2))
            if tm and m.group(1) not in types:
                types[m.group(1)] = [x.strip().replace("TYPE_", "") for x in tm.group(1).split(",")]
    return types


def entries():
    """Resolved legend entries, skipping species this build does not know about."""
    known = species_list()
    out, skipped = [], []
    for i, (grp, sp, lvl, badges) in enumerate(L.ROWS):
        if sp not in known:
            skipped.append(sp)
            continue
        out.append(dict(group=grp, sp=sp, level=lvl, badges=badges, mythic=sp in L.MYTHIC_SET))
    for i, e in enumerate(out):
        e["idx"] = i
        e["pascal"] = "".join(w.capitalize() for w in e["sp"].split("_"))
        e["title"] = " ".join(w.capitalize() for w in e["sp"].split("_")).replace("Ho Oh", "Ho-Oh").replace("Type Null", "Type: Null")
        e["map"] = "Sanctum" + e["pascal"]
        e["flag"] = "FLAG_LEG_" + e["sp"]
        e["trainer"] = "TRAINER_OST_WARDEN_" + e["sp"]
    return out, skipped


def warden_names(ents):
    cache = json.load(open(NAMES_CACHE)) if os.path.exists(NAMES_CACHE) else {}
    names = namegen.load_names()
    changed = False
    for e in ents:
        if e["sp"] not in cache:
            cache[e["sp"]] = namegen.person(names).upper()[:10]
            changed = True
    if changed:
        json.dump(cache, open(NAMES_CACHE, "w"), indent=1)
    return cache


# ------------------------------------------------------------------ trainers
def add_trainers(T, trainer, mon):
    ents, _ = entries()
    types = read_types()
    names = warden_names(ents)
    for e in ents:
        ty = types.get(e["sp"], ["NORMAL"])
        rng = random.Random(e["sp"])
        picks = []
        for t in ty + ["DRAGON", "STEEL", "PSYCHIC", "GROUND", "FIRE", "WATER"]:
            pool = [m for m in L.POOL.get(t, []) if m not in picks]
            if pool and len(picks) < 5:
                picks.append(rng.choice(pool))
            if len(picks) >= 5:
                break
        while len(picks) < 5:
            picks.append(rng.choice(L.POOL["NORMAL"]))
        lv = max(e["level"] - 4, 5)
        look = L.WARDEN_LOOK.get(ty[0]) or L.DEFAULT_LOOK[hash(e["sp"]) % 4 if False else rng.randrange(4)]
        party = [mon(p, lv + (2 if i == 4 else 0), ivs="IVs: 24 HP / 24 Atk / 24 Def / 24 SpA / 24 SpD / 24 Spe")
                 for i, p in enumerate(picks)]
        gender = "Female" if look[1].endswith(" F") else "Male"
        T.append(trainer(e["trainer"], names[e["sp"]], look[0], "Sg Warden A", "Male", party,
                         ai="Check Bad Move / Try To Faint / Force Setup First Turn", items="Hyper Potion / Hyper Potion"))


# ------------------------------------------------------------------ text helpers
def text(label, *paras):
    body = "\\p".join(paras)
    return f"{label}:\n\t.string \"{body}$\"\n\n"


def wrap(s, width=30):
    """Wrap to GBA textbox lines with \\n; used for generated lore strings."""
    words, lines, cur = s.split(), [], ""
    for w in words:
        if len(cur) + len(w) + (1 if cur else 0) > width:
            lines.append(cur)
            cur = w
        else:
            cur = (cur + " " + w).strip()
    if cur:
        lines.append(cur)
    out = []
    for i in range(0, len(lines), 3):
        out.append("\\n".join(lines[i:i + 3]))
    return out  # list of paragraphs (<=3 lines each)


def first_sentence(s):
    return s.split(". ")[0].rstrip(".") + "."


# ------------------------------------------------------------------ maps
def sanctum_map(e, names):
    import cave
    n = e["map"]
    lid, C = cave.compose_cave(n, 22, 16, 1000 + e["idx"], fill=0.40, sanctum_group=e["group"])
    route = C["route"]
    wx, wy = route[len(route) * 2 // 3]
    lx, ly = C["far"]
    g = GROUP[e["group"]]
    wname = names[e["sp"]]
    sp = e["sp"]
    title = e["title"]
    s = f"{n}_MapScripts::\n\t.byte 0\n\n"
    if sp == "GIRATINA":
        # A broken seal occupies local ID 1, keeping the encounter at local ID 2.
        guardian = dict(gfx="OBJ_EVENT_GFX_TRICK_HOUSE_STATUE", x=wx, y=wy, move="MOVEMENT_TYPE_NONE",
                        script=f"{n}_EventScript_BrokenSeal")
        s += f"{n}_EventScript_BrokenSeal::\n\tmsgbox {n}_Text_BrokenSeal, MSGBOX_SIGN\n\tend\n\n"
        s += text(f"{n}_Text_BrokenSeal", *wrap("A black key snapped off in the lock. From this side, the door has no handle."))
    else:
        guardian = dict(gfx="OBJ_EVENT_GFX_MAN_3", x=wx, y=wy, move="MOVEMENT_TYPE_LOOK_AROUND",
                        trainer_type="TRAINER_TYPE_NORMAL", sight=4, script=f"{n}_EventScript_Warden")
        # Warden
        s += (f"{n}_EventScript_Warden::\n\ttrainerbattle_single {e['trainer']}, {n}_Text_WardenIntro, {n}_Text_WardenDefeat\n"
              f"\tmsgbox {n}_Text_WardenPost, MSGBOX_AUTOCLOSE\n\tend\n\n")
        s += text(f"{n}_Text_WardenIntro", *wrap(f"{wname}: The {g[1]} are not yours to take. Many have come through here. Prove you are not one more who leaves empty handed."))
        s += text(f"{n}_Text_WardenDefeat", "...Then go. It is waiting.")
        s += text(f"{n}_Text_WardenPost", *wrap(f"The {title} will not wait forever. Walk softly."))
    # Legendary
    lore = first_sentence(g[2])
    s += f"""{n}_EventScript_Legend::
	lockall
	msgbox {n}_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_{sp}, {e['level']}
	waitse
	playmoncry SPECIES_{sp}, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, {n}_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, {n}_EventScript_Fainted
	releaseall
	end

{n}_EventScript_Caught::
	setflag {e['flag']}
	removeobject 2
	msgbox {n}_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

{n}_EventScript_Fainted::
	setflag {e['flag']}
	removeobject 2
	msgbox {n}_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

"""
    s += text(f"{n}_Text_Presence", *wrap(lore))
    s += text(f"{n}_Text_Caught", *wrap(f"The sanctum goes quiet. {title} chose to follow you."))
    s += text(f"{n}_Text_Fainted", *wrap(f"{title} fades into the stone. The Archivist in the Choosing Hall can call it back, for a price."))
    return dict(
        name=n, template="GraniteCave_StevensRoom", layout=lid, mapsec="MAPSEC_SANCTUM", music="MUS_SG_SANCTUM",
        warps=[], warps_xy=[(*C["ladder"], "ChoosingHall", 0)],
        objects=[
            guardian,
            dict(gfx=f"OBJ_EVENT_GFX_SPECIES({sp})", x=lx, y=ly, move="MOVEMENT_TYPE_LOOK_AROUND",
                 script=f"{n}_EventScript_Legend", flag=e["flag"]),
        ],
        scripts=s,
    )


def hub_map(ents):
    n = "ChoosingHall"
    S = f"{n}_MapScripts::\n\t.byte 0\n\n"
    groups = []
    for g in L.GROUPS:
        members = [e for e in ents if e["group"] == g[0]]
        if members:
            groups.append((g, members))

    # ---- Registry: group -> legend -> checks -> warp
    S += f"""{n}_EventScript_Registry::
	lock
	faceplayer
	msgbox {n}_Text_RegistryIntro, MSGBOX_DEFAULT
{n}_EventScript_PickGroup::
"""
    for gi, (g, _m) in enumerate(groups):
        S += f"\tdynmultipush {n}_GroupName_{g[0]}, {gi}\n"
    S += f"""	dynmultistack 0, 0, FALSE, 8, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, {n}_EventScript_RegistryDone
	copyvar VAR_TEMP_1, VAR_RESULT
"""
    for gi, (g, _m) in enumerate(groups):
        S += f"\tgoto_if_eq VAR_TEMP_1, {gi}, {n}_EventScript_Group_{g[0]}\n"
    S += f"\tgoto {n}_EventScript_RegistryDone\n\n"
    import legend_sites
    for gi, (g, members) in enumerate(groups):
        S += (f"{n}_EventScript_Group_{g[0]}::\n\tmsgbox {n}_GroupLore_{g[0]}, MSGBOX_DEFAULT\n"
              f"\tmsgbox {n}_Hint_{g[0]}, MSGBOX_DEFAULT\n\tgoto {n}_EventScript_PickGroup\n\n")
        S += text(f"{n}_Hint_{g[0]}", *wrap("The way to them is not on any map. " + legend_sites.SITES[g[0]][4]))
    S += f"{n}_EventScript_RegistryDone::\n\trelease\n\tend\n\n"

    # ---- Archivist: lists fainted (gone, not caught) legends and resurrects for a price
    S += f"""{n}_EventScript_Archivist::
	lock
	faceplayer
	msgbox {n}_Text_ArchivistIntro, MSGBOX_DEFAULT
	setvar VAR_TEMP_2, 0
"""
    for e in ents:
        S += f"\tcall_if_set {e['flag']}, {n}_EventScript_Check_{e['sp']}\n"
    S += f"""	goto_if_eq VAR_TEMP_2, 0, {n}_EventScript_ArchivistNone
	dynmultistack 0, 0, FALSE, 8, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, {n}_EventScript_ArchivistDone
	copyvar VAR_TEMP_0, VAR_RESULT
"""
    for e in ents:
        S += f"\tgoto_if_eq VAR_TEMP_0, {e['idx']}, {n}_EventScript_Revive_{e['sp']}\n"
    S += f"\tgoto {n}_EventScript_ArchivistDone\n\n"
    S += f"""{n}_EventScript_ArchivistNone::
	msgbox {n}_Text_ArchivistNone, MSGBOX_DEFAULT
{n}_EventScript_ArchivistDone::
	release
	end

"""
    for e in ents:
        sp = e["sp"]
        price = L.PRICE_MYTHIC if e["mythic"] else L.PRICE
        S += f"""{n}_EventScript_Check_{sp}::
	setvar VAR_0x8004, SPECIES_{sp}
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, {n}_EventScript_Add_{sp}
	return

{n}_EventScript_Add_{sp}::
	dynmultipush {n}_LegName_{sp}, {e['idx']}
	addvar VAR_TEMP_2, 1
	return

{n}_EventScript_Revive_{sp}::
	checkmoney {price}
	goto_if_eq VAR_RESULT, FALSE, {n}_EventScript_NoMoney
	msgbox {n}_Text_Revive_{sp}, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, {n}_EventScript_ArchivistDone
	removemoney {price}
	clearflag {e['flag']}
	msgbox {n}_Text_Revived, MSGBOX_DEFAULT
	release
	end

"""
    S += f"{n}_EventScript_NoMoney::\n\tmsgbox {n}_Text_NoMoney, MSGBOX_DEFAULT\n\trelease\n\tend\n\n"

    # ---- Doorkeeper: the Order of the One Door lets the player pick ONE legend as a gift (once)
    offer = [e for e in ents if e["sp"] in L.PICK_ONE]
    S += f"""{n}_EventScript_Doorkeeper::
	lock
	faceplayer
	goto_if_set FLAG_OOD_PICKED, {n}_EventScript_DoorkeeperDone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, {L.PICK_ONE_BADGES}, {n}_EventScript_DoorkeeperNotYet
	msgbox {n}_Text_DoorkeeperIntro, MSGBOX_DEFAULT
{n}_EventScript_DoorkeeperPick::
"""
    for e in offer:
        S += f"\tdynmultipush {n}_LegName_{e['sp']}, {e['idx']}\n"
    S += f"""	dynmultistack 0, 0, TRUE, 8, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_TEMP_0, VAR_RESULT
"""
    for e in offer:
        S += f"\tgoto_if_eq VAR_TEMP_0, {e['idx']}, {n}_EventScript_Gift_{e['sp']}\n"
    S += f"\tgoto {n}_EventScript_DoorkeeperPick\n\n"
    for e in offer:
        S += f"""{n}_EventScript_Gift_{e['sp']}::
	msgbox {n}_Text_Confirm_{e['sp']}, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, {n}_EventScript_DoorkeeperPick
	givemon SPECIES_{e['sp']}, 50
	setflag FLAG_OOD_PICKED
	setflag {e['flag']}
	msgbox {n}_Text_Gifted, MSGBOX_DEFAULT
	release
	end

"""
    S += f"""{n}_EventScript_DoorkeeperDone::
	msgbox {n}_Text_DoorkeeperDone, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_DoorkeeperNotYet::
	msgbox {n}_Text_DoorkeeperNotYet, MSGBOX_DEFAULT
	release
	end

"""
    S += text(f"{n}_Text_DoorkeeperIntro", "DOORKEEPER: The Order of the One\\nDoor offers every guest one gift.",
              "Pick one legend. Only one. The\\nrest you must earn on your own.")
    S += text(f"{n}_Text_DoorkeeperNotYet", "DOORKEEPER: Return when you carry\\nenough badges. The door opens for\\nthe proven.")
    S += text(f"{n}_Text_DoorkeeperDone", "DOORKEEPER: You have chosen. A door\\nonce opened does not open twice.")
    S += text(f"{n}_Text_Gifted", "The legend steps through the door\\nand takes its place at your side.")
    for e in offer:
        S += text(f"{n}_Text_Confirm_{e['sp']}", *wrap(f"Choose {e['title']}? You may choose only once."))

    # ---- text
    S += text(f"{n}_Text_RegistryIntro",
              "REGISTRAR: This is the Hall of\\nthe Chosen. We keep the roll of\\nevery legend in the basin.",
              "Their sanctums are sealed under\\nstones all over OSTERRA. Name a\\lgroup and I'll tell you who to ask.")
    for g, members in groups:
        S += f"{n}_GroupName_{g[0]}:\n\t.string \"{g[1]}$\"\n\n"
        S += text(f"{n}_GroupLore_{g[0]}", *wrap(g[2]))
    for e in ents:
        sp = e["sp"]
        tag = f"{e['title']}"
        gate = ("HoF" if e["mythic"] else (f"{e['badges']}B" if e["badges"] else "open"))
        S += f"{n}_LegName_{sp}:\n\t.string \"{tag} {gate}$\"\n\n"
        invitation = ("The stolen seal is broken. Face Giratina at level 75?" if sp == "GIRATINA" else
                      f"Enter the sanctum of {e['title']}? Level {e['level']} awaits, behind a Warden.")
        S += text(f"{n}_Text_Enter_{sp}", *wrap(invitation))
        S += text(f"{n}_Text_Revive_{sp}", *wrap(f"Call back {e['title']} for {L.PRICE_MYTHIC if e['mythic'] else L.PRICE} dollars?"))
    for b in sorted({e["badges"] for e in ents if e["badges"]}):
        S += text(f"{n}_Text_Need_{b}", *wrap(f"The way is shut. Come back with {b} badges."))
    S += text(f"{n}_Text_Lost", "That legend faded. See the\\nArchivist if you want it back.")
    S += text(f"{n}_Text_Claimed", "That legend already follows you.")
    S += text(f"{n}_Text_NeedHallOfFame", "Only a Hall of Fame trainer may\\nenter that sanctum.")
    S += text(f"{n}_Text_ArchivistIntro", "ARCHIVIST: Every legend that\\nfades leaves a mark. I can call\\nit back, for a fee.")
    S += text(f"{n}_Text_ArchivistNone", "Nothing has faded that you did\\nnot already claim.")
    S += text(f"{n}_Text_Revived", "It is done. The sanctum is open\\nonce more.")
    S += text(f"{n}_Text_NoMoney", "You do not have the fee.")
    return dict(
        name=n, template="Route116_TunnelersRestHouse", mapsec="MAPSEC_CHOOSING_HALL", music="MUS_SG_SANCTUM",
        warps=[(0, "CobaltreachTown", 4), (1, "CobaltreachTown", 4)],
        objects=[
            dict(gfx="OBJ_EVENT_GFX_OLD_MAN", x=6, y=5, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{n}_EventScript_Registry"),
            dict(gfx="OBJ_EVENT_GFX_EXPERT_M", x=3, y=6, move="MOVEMENT_TYPE_FACE_RIGHT", script=f"{n}_EventScript_Archivist"),
            dict(gfx="OBJ_EVENT_GFX_MAN_5", x=5, y=3, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{n}_EventScript_Doorkeeper"),
        ],
        scripts=S,
    )


def apply(MAPS):
    ents, skipped = entries()
    names = warden_names(ents)
    # Cobaltreach house 3 becomes the Choosing Hall entrance (warp 4 in the town).
    MAPS[:] = [m for m in MAPS if m["name"] != "CobaltreachHouse3"]
    for m in MAPS:
        if m["name"] == "CobaltreachTown":
            m["warps"] = [(i, ("ChoosingHall" if d == "CobaltreachHouse3" else d), w) for i, d, w in m["warps"]]
    MAPS.append(hub_map(ents))
    for e in ents:
        MAPS.append(sanctum_map(e, names))
    if skipped:
        print("legends: skipped unknown species:", ", ".join(skipped))


def write_flags():
    ents, _ = entries()
    lines = ["#ifndef GUARD_CONSTANTS_FLAGS_LEGENDS_H", "#define GUARD_CONSTANTS_FLAGS_LEGENDS_H", "",
             "// Auto-generated by tools/saltglass_mapgen/legends.py. Do not edit.",
             "// One flag per legend: set once the legend is caught or has fainted (hides its overworld object).",
             "// Lives in the unused tail of the trainer flag range.",
             "#define FLAG_LEGEND_BASE (TRAINER_FLAGS_START + TRAINERS_COUNT_OSTERRA + 8)", ""]
    for i, e in enumerate(ents):
        lines.append(f"#define {e['flag']:<34} (FLAG_LEGEND_BASE + {i})")
    import legend_sites
    clues = legend_sites.all_flags()
    lines += [f"#define {'FLAG_OOD_PICKED':<34} (FLAG_LEGEND_BASE + {len(ents)})", ""]
    lines += ["// Legend sites (legend_sites.py): set by talking to the right keepers."]
    lines += [f"#define {f:<34} (FLAG_LEGEND_BASE + {len(ents) + 1 + k})" for k, f in enumerate(clues)]
    lines += ["", f"#define NUM_LEGEND_FLAGS {len(ents) + 1 + len(clues)}", "",
              "#if (FLAG_LEGEND_BASE + NUM_LEGEND_FLAGS) > TRAINER_FLAGS_END",
              '#error "Raise MAX_TRAINERS_COUNT_EMERALD in opponents.h: not enough trainer-range flags for legends"',
              "#endif", "", "#endif", ""]
    open(FLAGS_H, "w").write("\n".join(lines))
    print(f"wrote {len(ents)} legend flags")


if __name__ == "__main__":
    write_flags()
