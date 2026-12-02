"""Declarative spec for Osterra Act 1 maps (Pokemon Saltglass).

Every map clones a vanilla layout (template). Warp tuples are
(template_warp_index, dest_map_name, dest_warp_index_in_dest_map_final_list).
Geography (west-bound): Siltbarrow (south) -> Gorseford Trail -> Galenabarrow
-> Pumice Terrace (west) -> Cobaltreach (west).
"""

# ---------------------------------------------------------------- helpers
def npc_script(label, *lines):
    """Simple talk-to NPC script plus its text."""
    text = "\\p".join(lines)
    return (
        f"{label}::\n\tmsgbox {label}_Text, MSGBOX_NPC\n\tend\n\n"
        f"{label}_Text:\n\t.string \"{text}$\"\n\n"
    )


def sign_script(label, *lines):
    text = "\\p".join(lines)
    return (
        f"{label}::\n\tmsgbox {label}_Text, MSGBOX_SIGN\n\tend\n\n"
        f"{label}_Text:\n\t.string \"{text}$\"\n\n"
    )


def mapscripts(name):
    return f"{name}_MapScripts::\n\t.byte 0\n\n"


def gfx(n):
    return "OBJ_EVENT_GFX_" + n


# ---------------------------------------------------------------- maps
MAPS = []

# ---- Siltbarrow --------------------------------------------------------
n = "SiltbarrowTown"
MAPS.append(dict(
    name=n, template="LittlerootTown", mapsec="MAPSEC_SILTBARROW", music="MUS_LITTLEROOT",
    connections=[("GorsefordTrail", "up", 0)],
    warps=[(0, "SiltbarrowTareqHouse", 0), (1, "SiltbarrowHouse", 0), (2, "SiltbarrowByronLab", 0)],
    objects=[
        dict(gfx=gfx("OLD_MAN"), x=10, y=11, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{n}_EventScript_Elder"),
        dict(gfx=gfx("LITTLE_BOY"), x=12, y=13, move="MOVEMENT_TYPE_WANDER_AROUND", rx=2, ry=2, script=f"{n}_EventScript_Kid"),
    ],
    signs=[
        dict(x=15, y=13, script=f"{n}_EventScript_TownSign"),
        dict(x=6, y=17, script=f"{n}_EventScript_LabSign"),
    ],
    scripts=mapscripts(n)
    + npc_script(f"{n}_EventScript_Elder",
        "These salt flats used to be\\nrice paddies.",
        "Then the ground split open,\\nand the brine came up.")
    + npc_script(f"{n}_EventScript_Kid",
        "The water gauge at the bunkhouse\\nis shaking again!")
    + sign_script(f"{n}_EventScript_TownSign",
        "SILTBARROW\\nA salt-flat survey settlement")
    + sign_script(f"{n}_EventScript_LabSign",
        "BYRON FIELD STATION\\nHydrology and fault survey"),
))

n = "SiltbarrowHouse"
MAPS.append(dict(
    name=n, template="OldaleTown_House1", mapsec="MAPSEC_SILTBARROW", music="MUS_LITTLEROOT",
    warps=[(0, "SiltbarrowTown", 1), (1, "SiltbarrowTown", 1)],
    objects=[dict(gfx=gfx("MAN_2"), x=6, y=4, script=f"{n}_EventScript_Vivek")],
    scripts=mapscripts(n)
    + npc_script(f"{n}_EventScript_Vivek",
        "I am VIVEK. I keep the surveyor\\nbunkhouse.",
        "Boreholes hum all night out here.\\nYou get used to it.")
))

n = "SiltbarrowTareqHouse"
MAPS.append(dict(
    name=n, template="OldaleTown_House2", mapsec="MAPSEC_SILTBARROW", music="MUS_LITTLEROOT",
    warps=[(0, "SiltbarrowTown", 0), (1, "SiltbarrowTown", 0)],
    objects=[
        dict(gfx=gfx("WOMAN_2"), x=4, y=4, script=f"{n}_EventScript_Mother"),
        dict(gfx=gfx("LITTLE_BOY"), x=7, y=4, script=f"{n}_EventScript_Justin"),
    ],
    scripts=mapscripts(n)
    + npc_script(f"{n}_EventScript_Mother",
        "TAREQ left before dawn.",
        "JUSTIN's cough is worse when the\\nwind blows in from the flats.")
    + npc_script(f"{n}_EventScript_Justin",
        "My brother says the brine will\\nnever reach the city.",
        "He says it a lot.")
))

n = "SiltbarrowByronLab"
_STARTERS = [['Bulbasaur', 'BULBASAUR'], ['Charmander', 'CHARMANDER'], ['Squirtle', 'SQUIRTLE'], ['Chikorita', 'CHIKORITA'], ['Cyndaquil', 'CYNDAQUIL'], ['Totodile', 'TOTODILE'], ['Treecko', 'TREECKO'], ['Torchic', 'TORCHIC'], ['Mudkip', 'MUDKIP'], ['Turtwig', 'TURTWIG'], ['Chimchar', 'CHIMCHAR'], ['Piplup', 'PIPLUP'], ['Snivy', 'SNIVY'], ['Tepig', 'TEPIG'], ['Oshawott', 'OSHAWOTT'], ['Chespin', 'CHESPIN'], ['Fennekin', 'FENNEKIN'], ['Froakie', 'FROAKIE'], ['Rowlet', 'ROWLET'], ['Litten', 'LITTEN'], ['Popplio', 'POPPLIO'], ['Grookey', 'GROOKEY'], ['Scorbunny', 'SCORBUNNY'], ['Sobble', 'SOBBLE'], ['Sprigatito', 'SPRIGATITO'], ['Fuecoco', 'FUECOCO'], ['Quaxly', 'QUAXLY']]


def _byron_lab_scripts(n):
    t = mapscripts(n)
    # --- Byron: intro, pick any starter from any generation, rival battle ---
    t += f"""{n}_EventScript_Byron::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, {n}_EventScript_ByronAfter
	msgbox {n}_Text_ByronIntro, MSGBOX_DEFAULT
{n}_EventScript_PickStarter::
	msgbox {n}_Text_ByronPick, MSGBOX_DEFAULT
"""
    for disp, const in _STARTERS:
        t += f"\tdynmultipush {n}_Name_{const}, SPECIES_{const}\n"
    t += f"""	dynmultistack 0, 0, TRUE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_TEMP_0, VAR_RESULT
	bufferspeciesname STR_VAR_1, VAR_TEMP_0
	msgbox {n}_Text_ByronConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, {n}_EventScript_PickStarter
	copyvar VAR_0x8004, VAR_TEMP_0
	special GiveOsterraStarter
	playfanfare MUS_OBTAIN_ITEM
	message {n}_Text_ReceivedStarter
	waitmessage
	waitfanfare
	setflag FLAG_SYS_POKEMON_GET
	msgbox {n}_Text_TareqChallenge, MSGBOX_DEFAULT
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 0, {n}_EventScript_RivalGrass
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 2, {n}_EventScript_RivalWater
	goto {n}_EventScript_RivalFire

{n}_EventScript_RivalGrass::
	trainerbattle_no_intro TRAINER_TAREQ_LAB_GRASS, {n}_Text_TareqDefeated
	goto {n}_EventScript_AfterRival

{n}_EventScript_RivalFire::
	trainerbattle_no_intro TRAINER_TAREQ_LAB_FIRE, {n}_Text_TareqDefeated
	goto {n}_EventScript_AfterRival

{n}_EventScript_RivalWater::
	trainerbattle_no_intro TRAINER_TAREQ_LAB_WATER, {n}_Text_TareqDefeated
	goto {n}_EventScript_AfterRival

{n}_EventScript_AfterRival::
	special HealPlayerParty
	msgbox {n}_Text_TareqLeaves, MSGBOX_DEFAULT
	setflag FLAG_HIDE_SILTBARROW_TAREQ
	removeobject 3
	msgbox {n}_Text_ByronGifts, MSGBOX_DEFAULT
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_UNUSED_0x024
	setflag FLAG_UNUSED_0x025
	giveitem ITEM_POKE_BALL, 5
	giveitem ITEM_POTION, 3
	setvar VAR_OSTERRA_STORY_STATE, 3
	release
	end

{n}_EventScript_ByronAfter::
	msgbox {n}_Text_ByronAfter, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_Tareq::
	msgbox {n}_Text_TareqIdle, MSGBOX_NPC
	end

"""
    for disp, const in _STARTERS:
        t += f"{n}_Name_{const}:\n\t.string \"{disp}$\"\n\n"
    t += f"""{n}_Text_ByronIntro:
	.string "I am HEIDI BYRON. I used to sign\\n"
	.string "the Trust's seepage reports.\\p"
	.string "Then I read what was in them.\\n"
	.string "Now I measure the ground myself.\\p"
	.string "This CORE SOUNDER logs the fault\\n"
	.string "pressure under every BORE-LOCK.\\p"
	.string "It needs a surveyor with a\\n"
	.string "partner Pokemon. Pick any one\\l"
	.string "of the starters on the table.$"

{n}_Text_ByronPick:
	.string "Starters from every region are\\n"
	.string "on the shelf. Take your pick.$"

{n}_Text_ByronConfirm:
	.string "So you want {{STR_VAR_1}}?$"

{n}_Text_ReceivedStarter:
	.string "{{PLAYER}} received {{STR_VAR_1}}!$"

{n}_Text_TareqChallenge:
	.string "TAREQ: Hold on. I ran all the way\\n"
	.string "here before dawn. I get one too.\\p"
	.string "Let's see who the ground picks.$"

{n}_Text_TareqDefeated:
	.string "...You pulled that off cleanly.$"

{n}_Text_TareqLeaves:
	.string "TAREQ: The brine gauges at\\n"
	.string "Galenabarrow spiked overnight.\\p"
	.string "I'm heading up the trail. Don't\\n"
	.string "slow down.$"

{n}_Text_ByronGifts:
	.string "BYRON: Take these. The POKeDEX\\n"
	.string "logs the fauna of the basin.\\p"
	.string "Follow GORSEFORD TRAIL north to\\n"
	.string "GALENABARROW. The wells there\\l"
	.string "are running dry.$"

{n}_Text_ByronAfter:
	.string "North along the trail. The wells\\n"
	.string "at GALENABARROW are not drying\\l"
	.string "on their own.$"

{n}_Text_TareqIdle:
	.string "TAREQ: Not yet. Pick first.$"

"""
    t += npc_script(f"{n}_EventScript_Aide",
        "The CORE SOUNDER logs fault\\npressure under every BORE-LOCK.")
    return t


MAPS.append(dict(
    name=n, template="LittlerootTown_ProfessorBirchsLab", mapsec="MAPSEC_SILTBARROW", music="MUS_LITTLEROOT",
    warps=[(0, "SiltbarrowTown", 2), (1, "SiltbarrowTown", 2)],
    objects=[
        dict(gfx=gfx("SG_BYRON"), x=6, y=4, script=f"{n}_EventScript_Byron"),
        dict(gfx=gfx("SCHOOL_KID_M"), x=3, y=8, script=f"{n}_EventScript_Aide"),
        dict(gfx=gfx("SG_TAREQ"), x=8, y=6, script=f"{n}_EventScript_Tareq", flag="FLAG_HIDE_SILTBARROW_TAREQ"),
    ],
    scripts=_byron_lab_scripts(n),
))

# ---- Gorseford Trail ----------------------------------------------------
n = "GorsefordTrail"
MAPS.append(dict(
    name=n, template="Route101", mapsec="MAPSEC_GORSEFORD_TRAIL", music="MUS_ROUTE101",
    connections=[("GalenabarrowTown", "up", 0), ("SiltbarrowTown", "down", 0)],
    objects=[dict(gfx=gfx("BUG_CATCHER"), x=9, y=10, script=f"{n}_EventScript_Hiker")],
    signs=[dict(x=10, y=13, script=f"{n}_EventScript_Sign")],
    scripts=mapscripts(n)
    + npc_script(f"{n}_EventScript_Hiker",
        "Galenabarrow's wells ran dry\\nlast week.",
        "Nobody will say why.")
    + sign_script(f"{n}_EventScript_Sign",
        "GORSEFORD TRAIL\\nSouth: SILTBARROW  North: GALENABARROW"),
))

# ---- Galenabarrow -------------------------------------------------------
n = "GalenabarrowTown"
MAPS.append(dict(
    name=n, template="OldaleTown", mapsec="MAPSEC_GALENABARROW", music="MUS_OLDALE",
    connections=[("GorsefordTrail", "down", 0), ("PumiceTerrace", "left", 0)],
    warps=[(0, "GalenabarrowGym", 0), (1, "GalenaSeamCavern", 0),
           (2, "GalenabarrowCenter1F", 0), (3, "GalenabarrowMart", 0)],
    objects=[
        dict(gfx=gfx("MAN_3"), x=10, y=11, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{n}_EventScript_Miner"),
        dict(gfx=gfx("WOMAN_2"), x=8, y=8, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{n}_EventScript_Woman"),
    ],
    signs=[
        dict(x=12, y=8, script=f"{n}_EventScript_TownSign"),
        dict(x=14, y=17, script=f"{n}_EventScript_MineSign"),
    ],
    scripts=mapscripts(n)
    + npc_script(f"{n}_EventScript_Miner",
        "The cisterns are bone dry.",
        "MARGOT has the whole quarry crew\\nlooking for the cause.")
    + npc_script(f"{n}_EventScript_Woman",
        "We cut stone here for thirty\\nyears. Water was never the\\nproblem.")
    + sign_script(f"{n}_EventScript_TownSign",
        "GALENABARROW\\nQuarry town. Gym: MARGOT")
    + sign_script(f"{n}_EventScript_MineSign",
        "GALENA SEAM WORKS\\nAuthorized crews only"),
))

n = "GalenabarrowCenter1F"
MAPS.append(dict(
    name=n, template="OldaleTown_PokemonCenter_1F", mapsec="MAPSEC_GALENABARROW", music="MUS_POKE_CENTER",
    warps=[(0, "GalenabarrowTown", 2), (1, "GalenabarrowTown", 2), (2, "GalenabarrowCenter2F", 0)],
    keep_objects=["Nurse"],
    scripts=mapscripts(n),
))

n = "GalenabarrowCenter2F"
MAPS.append(dict(
    name=n, template="OldaleTown_PokemonCenter_2F", mapsec="MAPSEC_GALENABARROW", music="MUS_POKE_CENTER",
    warps=[(0, "GalenabarrowCenter1F", 2), (1, "UNION_ROOM", 0), (2, "TRADE_CENTER", 0)],
    keep_objects=["UnionRoom", "WirelessClub", "DirectCorner", "MysteryGift"],
    scripts=mapscripts(n),
))

n = "GalenabarrowMart"
MAPS.append(dict(
    name=n, template="OldaleTown_Mart", mapsec="MAPSEC_GALENABARROW", music="MUS_POKE_MART",
    warps=[(0, "GalenabarrowTown", 3), (1, "GalenabarrowTown", 3)],
    keep_objects=["Clerk"],
    scripts=mapscripts(n),
))

n = "GalenaSeamCavern"
MAPS.append(dict(
    name=n, template="GraniteCave_1F", mapsec="MAPSEC_GALENA_SEAM_CAVERN", music="MUS_PETALBURG_WOODS",
    warps=[(0, "GalenabarrowTown", 1), (1, n, 0), (2, n, 0), (3, n, 0)],
    keep_objects=[],
    scripts=mapscripts(n),
))

n = "GalenabarrowGym"
MAPS.append(dict(
    name=n, template="RustboroCity_Gym", mapsec="MAPSEC_GALENABARROW", music="MUS_GYM",
    warps=[(0, "GalenabarrowTown", 0), (1, "GalenabarrowTown", 0)],
    keep_objects=["Roxanne", "Josh", "Tommy", "GymGuide", "Marc"], keep_bg=[0, 1],
    scripts=mapscripts(n),
))

# ---- Pumice Terrace -----------------------------------------------------
n = "PumiceTerrace"
MAPS.append(dict(
    name=n, template="Route102", mapsec="MAPSEC_PUMICE_TERRACE", music="MUS_ROUTE101",
    connections=[("CobaltreachTown", "left", -10), ("GalenabarrowTown", "right", 0)],
    objects=[dict(gfx=gfx("FISHERMAN"), x=20, y=8, script=f"{n}_EventScript_Prospector")],
    signs=[dict(x=17, y=2, script=f"{n}_EventScript_Sign")],
    scripts=mapscripts(n)
    + npc_script(f"{n}_EventScript_Prospector",
        "Salt crust holds your weight\\nuntil it does not.",
        "Stay on the dark stones.")
    + sign_script(f"{n}_EventScript_Sign",
        "PUMICE TERRACE\\nEast: GALENABARROW  West: COBALTREACH"),
))

# ---- Cobaltreach --------------------------------------------------------
n = "CobaltreachTown"
MAPS.append(dict(
    name=n, template="PetalburgCity", mapsec="MAPSEC_COBALTREACH", music="MUS_PETALBURG",
    connections=[("PumiceTerrace", "right", 10)],
    warps=[(0, "CobaltreachHouse1", 0), (1, "CobaltreachHouse2", 0), (2, "CobaltreachGym", 0),
           (3, "CobaltreachCenter1F", 0), (4, "CobaltreachHouse3", 0), (5, "CobaltreachMart", 0)],
    objects=[
        dict(gfx=gfx("MAN_5"), x=12, y=14, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{n}_EventScript_Smelterman"),
        dict(gfx=gfx("WOMAN_2"), x=22, y=20, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{n}_EventScript_Woman"),
    ],
    signs=[dict(x=17, y=10, script=f"{n}_EventScript_TownSign")],
    scripts=mapscripts(n)
    + npc_script(f"{n}_EventScript_Smelterman",
        "BORE-LOCK ONE sits right over\\nthe smelter district.",
        "When it vents, the whole street\\nrings like a bell.")
    + npc_script(f"{n}_EventScript_Woman",
        "RAJIV runs the foundry shifts and\\nthe gym. He sleeps in neither.")
    + sign_script(f"{n}_EventScript_TownSign",
        "COBALTREACH\\nSmelter town. Gym: RAJIV"),
))

for i, (nm, dest_idx, line) in enumerate([
    ("CobaltreachHouse1", 0, "My shift ends when the whistle\\nblows. Never before."),
    ("CobaltreachHouse2", 1, "TANAKA's patrols check the pipes\\nevery night."),
    ("CobaltreachHouse3", 4, "I keep a bucket by the door.\\nSome nights the taps run brown."),
], start=1):
    tmpl = "OldaleTown_House1" if i % 2 else "OldaleTown_House2"
    MAPS.append(dict(
        name=nm, template=tmpl, mapsec="MAPSEC_COBALTREACH", music="MUS_PETALBURG",
        warps=[(0, "CobaltreachTown", dest_idx), (1, "CobaltreachTown", dest_idx)],
        objects=[dict(gfx=gfx("WOMAN_2"), x=6, y=4, script=f"{nm}_EventScript_Resident")],
        scripts=mapscripts(nm) + npc_script(f"{nm}_EventScript_Resident", line),
    ))

n = "CobaltreachCenter1F"
MAPS.append(dict(
    name=n, template="OldaleTown_PokemonCenter_1F", mapsec="MAPSEC_COBALTREACH", music="MUS_POKE_CENTER",
    warps=[(0, "CobaltreachTown", 3), (1, "CobaltreachTown", 3), (2, "CobaltreachCenter2F", 0)],
    keep_objects=["Nurse"],
    scripts=mapscripts(n),
))

n = "CobaltreachCenter2F"
MAPS.append(dict(
    name=n, template="OldaleTown_PokemonCenter_2F", mapsec="MAPSEC_COBALTREACH", music="MUS_POKE_CENTER",
    warps=[(0, "CobaltreachCenter1F", 2), (1, "UNION_ROOM", 0), (2, "TRADE_CENTER", 0)],
    keep_objects=["UnionRoom", "WirelessClub", "DirectCorner", "MysteryGift"],
    scripts=mapscripts(n),
))

n = "CobaltreachMart"
MAPS.append(dict(
    name=n, template="OldaleTown_Mart", mapsec="MAPSEC_COBALTREACH", music="MUS_POKE_MART",
    warps=[(0, "CobaltreachTown", 5), (1, "CobaltreachTown", 5)],
    keep_objects=["Clerk"],
    scripts=mapscripts(n),
))

n = "CobaltreachGym"
MAPS.append(dict(
    name=n, template="DewfordTown_Gym", mapsec="MAPSEC_COBALTREACH", music="MUS_GYM",
    warps=[(0, "CobaltreachTown", 2), (1, "CobaltreachTown", 2)],
    keep_objects=["Brawly", "Takao", "Jocelyn", "Laura", "GymGuide", "Cristian", "Lilith", "Brenden"],
    scripts=mapscripts(n),
))


# ======================================================================
# Act 1 content pass: trainers, bosses, gyms, gating scenes
# ======================================================================
def _map(name):
    return next(m for m in MAPS if m["name"] == name)


def _text(label, *paras):
    """paras: strings with \\n line breaks; joined with \\p."""
    body = "\\p".join(paras)
    return f"{label}:\n\t.string \"{body}$\"\n\n"


def _trainer_npc(n, key, tid, intro, defeat, post):
    s = f"{n}_EventScript_{key}::\n\ttrainerbattle_single {tid}, {n}_Text_{key}Intro, {n}_Text_{key}Defeat\n"
    s += f"\tmsgbox {n}_Text_{key}Post, MSGBOX_AUTOCLOSE\n\tend\n\n"
    return s + _text(f"{n}_Text_{key}Intro", intro) + _text(f"{n}_Text_{key}Defeat", defeat) + _text(f"{n}_Text_{key}Post", post)


def _gate(n, label, state_var, text_lines):
    """Walk-back gate script."""
    return (
        f"{label}::\n\tlockall\n\tmsgbox {label}_Text, MSGBOX_DEFAULT\n"
        f"\tapplymovement OBJ_EVENT_ID_PLAYER, {label}_Move\n\twaitmovement 0\n\treleaseall\n\tend\n\n"
        f"{label}_Move:\n\twalk_down\n\tstep_end\n\n"
        + _text(f"{label}_Text", text_lines)
    )


# ---- Siltbarrow Town: gate until the lab is done
m = _map("SiltbarrowTown")
m["coords"] = [dict(x=10, y=1, var="VAR_OSTERRA_STORY_STATE", value=0, script="SiltbarrowTown_EventScript_NorthGate"),
               dict(x=11, y=1, var="VAR_OSTERRA_STORY_STATE", value=0, script="SiltbarrowTown_EventScript_NorthGate")]
m["scripts"] += _gate("SiltbarrowTown", "SiltbarrowTown_EventScript_NorthGate", "VAR_OSTERRA_STORY_STATE",
                      "Not yet. PROF. BYRON wanted to\\nsee you at her station first.")

# ---- Gorseford Trail: two trainers and Saad
n = "GorsefordTrail"
m = _map(n)
m["objects"] = [
    dict(gfx=gfx("LASS"), x=16, y=8, move="MOVEMENT_TYPE_FACE_LEFT", trainer_type="TRAINER_TYPE_NORMAL", sight=3, script=f"{n}_EventScript_Bea"),
    dict(gfx=gfx("YOUNGSTER"), x=2, y=13, move="MOVEMENT_TYPE_FACE_RIGHT", trainer_type="TRAINER_TYPE_NORMAL", sight=4, script=f"{n}_EventScript_Philip"),
    dict(gfx=gfx("MAN_3"), x=5, y=11, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{n}_EventScript_Saad"),
    dict(gfx=gfx("BUG_CATCHER"), x=9, y=10, script=f"{n}_EventScript_Hiker"),
]
m["scripts"] += (
    _trainer_npc(n, "Bea", "TRAINER_OST_BEA", "The trail is mine today!\\nBattle me!", "Okay, okay. You win.", "My Lotad likes the damp ground.\\nThere is less of it every year.")
    + _trainer_npc(n, "Philip", "TRAINER_OST_PHILIP", "You walk like a surveyor.\\nLet's see how you fight.", "Ha! You really are tough.", "Nobody here trusts the Trust.")
    + npc_script(f"{n}_EventScript_Saad",
        "I am SAAD. I run messages for a\\nunion that does not exist.",
        "A work order fell out of my bag.\\nIt clamps GALENABARROW's spring.",
        "Someone did that on purpose.\\nHead north and see for yourself.")
)

# ---- Galenabarrow Town: gym guard
n = "GalenabarrowTown"
m = _map(n)
m["objects"].append(dict(gfx=gfx("MAN_2"), x=5, y=8, move="MOVEMENT_TYPE_FACE_UP", script=f"{n}_EventScript_GymGuard", flag="FLAG_HIDE_GALENA_GYM_GUARD"))
m["scripts"] += npc_script(f"{n}_EventScript_GymGuard",
    "The gym is shut. MARGOT is down\\nthe mine, hunting for the leak.",
    "Try the GALENA SEAM WORKS.\\nThe clamp is somewhere in there.")

# ---- Galena Seam Cavern: guard + Inspector Wolfgang
n = "GalenaSeamCavern"
m = _map(n)
m["objects"] = [
    dict(gfx=gfx("MAN_5"), x=36, y=9, move="MOVEMENT_TYPE_FACE_DOWN", trainer_type="TRAINER_TYPE_NORMAL", sight=3, script=f"{n}_EventScript_Roberto"),
    dict(gfx=gfx("MAN_3"), x=25, y=7, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{n}_EventScript_Wolfgang"),
]
m["scripts"] += (
    _trainer_npc(n, "Roberto", "TRAINER_OST_ROBERTO", "Authorized crews only. Turn\\nback now.", "That was not in the manual.", "The Inspector is further in.\\nHe will not be pleased.")
    + f"""{n}_EventScript_Wolfgang::
	lock
	faceplayer
	goto_if_set FLAG_HIDE_GALENA_GYM_GUARD, {n}_EventScript_WolfgangDone
	trainerbattle_single TRAINER_TRUST_WOLFGANG, {n}_Text_WolfgangIntro, {n}_Text_WolfgangDefeat, {n}_EventScript_WolfgangDefeated
	end

{n}_EventScript_WolfgangDefeated::
	msgbox {n}_Text_ClampReleased, MSGBOX_DEFAULT
	setflag FLAG_HIDE_GALENA_GYM_GUARD
	setvar VAR_GALENA_CAVERN_STATE, 1
	setvar VAR_OSTERRA_STORY_STATE, 5
	release
	end

{n}_EventScript_WolfgangDone::
	msgbox {n}_Text_WolfgangAfter, MSGBOX_DEFAULT
	release
	end

"""
    + _text(f"{n}_Text_WolfgangIntro",
            "I am INSPECTOR WOLFGANG of the\\nPellucid Trust.",
            "This clamp keeps the grid\\npressure inside tolerance.",
            "If it comes off, the numbers\\nfall apart. I cannot allow that.")
    + _text(f"{n}_Text_WolfgangDefeat", "My reports will not like this.")
    + _text(f"{n}_Text_ClampReleased",
            "WOLFGANG: ...The throttle is off.\\nThe spring will run again.",
            "MARGOT's voice carries down the\\nshaft: Water! The wells are full!",
            "The gym should be open now.")
    + _text(f"{n}_Text_WolfgangAfter", "The clamp is off. Do not expect\\nthe Trust to forget this.")
)

# ---- Galenabarrow Gym (Margot)
n = "GalenabarrowGym"
m = _map(n)
m["keep_objects"] = [
    ("Roxanne", {"script": f"{n}_EventScript_Margot"}),
    ("Josh", {"script": f"{n}_EventScript_Nicolas"}),
    ("Tommy", {"script": f"{n}_EventScript_Jerald"}),
    ("Marc", {"script": f"{n}_EventScript_Pratt"}),
    ("GymGuide", {"script": f"{n}_EventScript_GymGuide"}),
]
m["keep_bg"] = [(0, {"script": f"{n}_EventScript_StatueLeft"}), (1, {"script": f"{n}_EventScript_StatueRight"})]
m["scripts"] = (
    mapscripts(n)
    + f"""{n}_EventScript_Margot::
	trainerbattle_single TRAINER_LEADER_MARGOT, {n}_Text_MargotIntro, {n}_Text_MargotDefeat, {n}_EventScript_MargotDefeated, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_ROCK_TOMB, {n}_EventScript_GiveTM
	msgbox {n}_Text_MargotPost, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_MargotDefeated::
	message {n}_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox {n}_Text_BadgeInfo, MSGBOX_DEFAULT
	setflag FLAG_BADGE01_GET
	setvar VAR_OSTERRA_STORY_STATE, 6
	goto {n}_EventScript_GiveTM
	end

{n}_EventScript_GiveTM::
	giveitem ITEM_TM_ROCK_TOMB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_ROCK_TOMB
	msgbox {n}_Text_ExplainTM, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, {n}_EventScript_GymGuideDone
	msgbox {n}_Text_GuideAdvice, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_GymGuideDone::
	msgbox {n}_Text_GuideDone, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_StatueLeft::
{n}_EventScript_StatueRight::
	msgbox {n}_Text_Statue, MSGBOX_SIGN
	end

"""
    + _trainer_npc(n, "Nicolas", "TRAINER_OST_NICOLAS", "Quarry hands fight dirty.\\nGood luck.", "Dusted.", "MARGOT teaches us to wait for\\nthe stone to show its grain.")
    + _trainer_npc(n, "Jerald", "TRAINER_OST_JERALD", "Rock beats a lot of things!", "Rock beat me instead.", "Grass and water. Remember those.")
    + _trainer_npc(n, "Pratt", "TRAINER_OST_PRATT", "I cut stone all day. I can\\nhandle you.", "Cut down to size.", "Beat MARGOT and the east road\\nopens for you.")
    + _text(f"{n}_Text_MargotIntro",
            "I am MARGOT. I run the quarry\\nand this gym.",
            "You cleared the clamp off my\\nspring. I owe you for that.",
            "But the badge is earned in here.\\nShow me your grain.")
    + _text(f"{n}_Text_MargotDefeat", "Solid. Not a flaw in it.")
    + _text(f"{n}_Text_ReceivedBadge", "{PLAYER} received the GALENA BADGE\\nfrom MARGOT!")
    + _text(f"{n}_Text_BadgeInfo",
            "The GALENA BADGE raises your\\nPokemon's attack and lets you\\nuse CUT outside battle.",
            "The Trust will be back. Take\\nthis too.")
    + _text(f"{n}_Text_ExplainTM",
            "That is ROCK TOMB. It slows what\\nit hits with falling stone.",
            "Head west to PUMICE TERRACE.\\nCOBALTREACH is beyond it.")
    + _text(f"{n}_Text_MargotPost", "West is the way to COBALTREACH.\\nRAJIV runs a hot gym. Be ready.")
    + _text(f"{n}_Text_GuideAdvice",
            "Rock types hit hard but fall to\\nWater and Grass.",
            "Nacli, Anorith, and a Growlithe.\\nWatch her Rock Tomb.")
    + _text(f"{n}_Text_GuideDone", "You did it! That clamp was no\\nmatch for you.")
    + _text(f"{n}_Text_Statue", "GALENABARROW GYM\\nQuarry Master MARGOT's hall")
)

# ---- Pumice Terrace: trainers + rival ambush
n = "PumiceTerrace"
m = _map(n)
m["objects"] += [
    dict(gfx=gfx("YOUNGSTER"), x=33, y=14, move="MOVEMENT_TYPE_FACE_DOWN", trainer_type="TRAINER_TYPE_NORMAL", sight=3, script=f"{n}_EventScript_Srikanth"),
    dict(gfx=gfx("LASS"), x=25, y=15, move="MOVEMENT_TYPE_FACE_UP", trainer_type="TRAINER_TYPE_NORMAL", sight=2, script=f"{n}_EventScript_Stephanie"),
    dict(gfx=gfx("YOUNGSTER"), x=8, y=7, move="MOVEMENT_TYPE_FACE_DOWN", trainer_type="TRAINER_TYPE_NORMAL", sight=3, script=f"{n}_EventScript_Mosur"),
    dict(gfx=gfx("BOY_1"), x=19, y=4, move="MOVEMENT_TYPE_FACE_DOWN", trainer_type="TRAINER_TYPE_NORMAL", sight=3, script=f"{n}_EventScript_Jacob"),
    dict(gfx=gfx("SG_TAREQ"), x=28, y=15, move="MOVEMENT_TYPE_FACE_RIGHT", script=f"{n}_EventScript_TareqIdle", flag="FLAG_HIDE_PUMICE_TAREQ"),
]
m["coords"] = [dict(x=30, y=yy, var="VAR_OSTERRA_STORY_STATE", value=6, script=f"{n}_EventScript_TareqAmbush") for yy in range(13, 18)]
m["scripts"] = (
    f"{n}_MapScripts::\n\tmap_script MAP_SCRIPT_ON_TRANSITION, {n}_OnTransition\n\t.byte 0\n\n"
    f"""{n}_OnTransition:
	setflag FLAG_HIDE_PUMICE_TAREQ
	goto_if_eq VAR_OSTERRA_STORY_STATE, 6, {n}_EventScript_ShowTareq
	end

{n}_EventScript_ShowTareq::
	clearflag FLAG_HIDE_PUMICE_TAREQ
	end

{n}_EventScript_TareqAmbush::
	lockall
	msgbox {n}_Text_TareqIntro, MSGBOX_DEFAULT
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 0, {n}_EventScript_RivalGrass
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 2, {n}_EventScript_RivalWater
	goto {n}_EventScript_RivalFire

{n}_EventScript_RivalGrass::
	trainerbattle_no_intro TRAINER_TAREQ_PUMICE_GRASS, {n}_Text_TareqDefeat
	goto {n}_EventScript_AfterTareq

{n}_EventScript_RivalFire::
	trainerbattle_no_intro TRAINER_TAREQ_PUMICE_FIRE, {n}_Text_TareqDefeat
	goto {n}_EventScript_AfterTareq

{n}_EventScript_RivalWater::
	trainerbattle_no_intro TRAINER_TAREQ_PUMICE_WATER, {n}_Text_TareqDefeat
	goto {n}_EventScript_AfterTareq

{n}_EventScript_AfterTareq::
	special HealPlayerParty
	msgbox {n}_Text_TareqAfter, MSGBOX_DEFAULT
	setflag FLAG_HIDE_PUMICE_TAREQ
	removeobject 6
	setvar VAR_OSTERRA_STORY_STATE, 7
	releaseall
	end

{n}_EventScript_TareqIdle::
	msgbox {n}_Text_TareqWait, MSGBOX_NPC
	end

"""
    + npc_script(f"{n}_EventScript_Prospector",
        "Salt crust holds your weight\\nuntil it does not.", "Stay on the dark stones.")
    + sign_script(f"{n}_EventScript_Sign",
        "PUMICE TERRACE\\nEast: GALENABARROW  West: COBALTREACH")
    + _trainer_npc(n, "Srikanth", "TRAINER_OST_SRIKANTH", "A hiker watches the ground.\\nI watch you.", "You hit harder than the heat.", "The salt crust shifts at noon.")
    + _trainer_npc(n, "Stephanie", "TRAINER_OST_STEPHANIE", "You look lost. Let me help!\\nWith a battle!", "Oh. You were not lost.", "I like the wind off the terrace.")
    + _trainer_npc(n, "Mosur", "TRAINER_OST_MOSUR", "My Shinx has been waiting all\\nday for a challenger.", "Bright, but not bright enough.", "Shinx loves the static here.")
    + _trainer_npc(n, "Jacob", "TRAINER_OST_JACOB", "Camp is over there. Battle first.", "Packed it in.", "The ground steams at night.")
    + _text(f"{n}_Text_TareqIntro",
            "TAREQ: There you are.",
            "I took the Trust's offer. Junior\\nInspector, three-year contract.",
            "JUSTIN gets a bed in the MARLMILLS\\nward. That is the whole reason.",
            "Don't look at me like that.\\nBattle me.")
    + _text(f"{n}_Text_TareqDefeat", "...Fine. You are better.")
    + _text(f"{n}_Text_TareqAfter",
            "TAREQ: I am not your enemy.\\nI cannot afford to be your friend.",
            "COBALTREACH is next. BORE-LOCK ONE\\nis there. Watch yourself.")
    + _text(f"{n}_Text_TareqWait", "TAREQ: ...")
)

# ---- Cobaltreach Gym (Rajiv)
n = "CobaltreachGym"
m = _map(n)
m["keep_objects"] = [
    ("Brawly", {"script": f"{n}_EventScript_Rajiv"}),
    ("Takao", {"script": f"{n}_EventScript_Mwa"}),
    ("Jocelyn", {"script": f"{n}_EventScript_Karen"}),
    ("Cristian", {"script": f"{n}_EventScript_Srinivasan"}),
    ("GymGuide", {"script": f"{n}_EventScript_GymGuide"}),
]
m["scripts"] = (
    mapscripts(n)
    + f"""{n}_EventScript_Rajiv::
	trainerbattle_single TRAINER_LEADER_RAJIV, {n}_Text_RajivIntro, {n}_Text_RajivDefeat, {n}_EventScript_RajivDefeated, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_OVERHEAT, {n}_EventScript_GiveTM
	msgbox {n}_Text_RajivPost, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_RajivDefeated::
	message {n}_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox {n}_Text_BadgeInfo, MSGBOX_DEFAULT
	setflag FLAG_BADGE02_GET
	setvar VAR_OSTERRA_STORY_STATE, 9
	goto {n}_EventScript_GiveTM
	end

{n}_EventScript_GiveTM::
	giveitem ITEM_TM_FLAMETHROWER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_OVERHEAT
	msgbox {n}_Text_ExplainTM, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, {n}_EventScript_GymGuideDone
	msgbox {n}_Text_GuideAdvice, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_GymGuideDone::
	msgbox {n}_Text_GuideDone, MSGBOX_DEFAULT
	release
	end

"""
    + _trainer_npc(n, "Mwa", "TRAINER_OST_MWA", "The foundry floor is no place\\nfor a visitor.", "Cooled right off.", "Rajiv counts every ingot twice.")
    + _trainer_npc(n, "Karen", "TRAINER_OST_KAREN", "I tune the casting molds. I\\ncan tune you too.", "Cracked down the middle.", "Watch for Steel in his team.")
    + _trainer_npc(n, "Srinivasan", "TRAINER_OST_SRINIVASAN", "I stoke the furnace. I do not\\nlose heat.", "I lost my heat.", "Water puts the fire out. So does\\nlosing to a rookie.")
    + _text(f"{n}_Text_RajivIntro",
            "I am RAJIV. I run the smelter\\nand the shift roster.",
            "The Trust wants my workers to\\nstay inside the lines. I said no.",
            "Prove you can hold the line\\nwhen the pressure rises.")
    + _text(f"{n}_Text_RajivDefeat", "Good. You held.")
    + _text(f"{n}_Text_ReceivedBadge", "{PLAYER} received the SLAG BADGE\\nfrom RAJIV!")
    + _text(f"{n}_Text_BadgeInfo",
            "The SLAG BADGE lets Pokemon up\\nto level 22 obey you without\\nquestion.",
            "Take this. Use it well.")
    + _text(f"{n}_Text_ExplainTM", "That is FLAMETHROWER. Watch the\\nblast radius around Steel types.")
    + _text(f"{n}_Text_RajivPost", "TALCLOCK is the next stop.\\nThe Trust is locking it down.")
    + _text(f"{n}_Text_GuideAdvice", "Fire and Steel, hot and hard.\\nWater and Ground are your friends.")
    + _text(f"{n}_Text_GuideDone", "Two badges! The basin needs more\\nlike you.")
)


# ---- Siltbarrow opening (composed layouts + full arrival/starter story)
import siltbarrow_spec  # noqa: E402
siltbarrow_spec.build(MAPS)
import act1_layouts  # noqa: E402
act1_layouts.apply(MAPS)
import world2  # noqa: E402
world2.build(MAPS)


# ---- Osterra soundtrack (generated on Colab, see tools/music). Applied before legends so sanctums keep their own.
MUSIC_BY_MAP = {
    "SiltbarrowTown": "MUS_SG_SILTBARROW", "SiltbarrowHouse": "MUS_SG_SILTBARROW", "SiltbarrowTareqHouse": "MUS_SG_SILTBARROW",
    "SiltbarrowByronLab": "MUS_SG_LAB", "GorsefordTrail": "MUS_SG_GORSEFORD",
    "GalenabarrowTown": "MUS_SG_GALENABARROW", "GalenaSeamCavern": "MUS_SG_CAVERN",
    "GalenabarrowGym": "MUS_SG_GYM", "PumiceTerrace": "MUS_SG_PUMICE",
    "CobaltreachTown": "MUS_SG_COBALTREACH", "CobaltreachGym": "MUS_SG_GYM",
}
for _m in MAPS:
    if _m["name"] in MUSIC_BY_MAP:
        _m["music"] = MUSIC_BY_MAP[_m["name"]]

# ---- weather by area: salt glare, ash, coastal rain, bog fog, snow, salt storms
WEATHER_BY_MAP = {
    "GorsefordTrail": "WEATHER_SUNNY_CLOUDS", "PumiceTerrace": "WEATHER_VOLCANIC_ASH",
    "OsterraRoute3": "WEATHER_RAIN", "OsterraRoute4": "WEATHER_FOG_HORIZONTAL", "Sedgelanding": "WEATHER_FOG_HORIZONTAL",
    "OsterraRoute9": "WEATHER_SNOW", "Sedgefell": "WEATHER_SNOW", "Gypsumwick": "WEATHER_SNOW", "SlagRoad": "WEATHER_SANDSTORM",
    "Drossmouth": "WEATHER_SHADE", "OsterraRoute6": "WEATHER_SHADE", "OsterraSeaEast": "WEATHER_RAIN_THUNDERSTORM",
    "OsterraSeaSouth": "WEATHER_SUNNY_CLOUDS",
}
for _m in MAPS:
    if _m["name"] in WEATHER_BY_MAP:
        _m["weather"] = WEATHER_BY_MAP[_m["name"]]

# ---- Per-town recolored layouts (created by retheme.py)
THEMED_MAPS = []
import re as _re
for _m in MAPS:
    if _m["name"] in THEMED_MAPS:
        _m["layout"] = "LAYOUT_" + _re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", _m["name"]).upper()


# ---- Legendary system: Choosing Hall, sanctums, wardens
import legends  # noqa: E402
legends.apply(MAPS)
import legend_sites  # noqa: E402
legend_sites.apply(MAPS)   # spread the sanctum stones and their keepers across Osterra
import story_act3  # noqa: E402
story_act3.apply(MAPS)     # Act 3: Tareq's turn, Rift Descent, Saltglass Sub-Basin
import interiors  # noqa: E402
interiors.apply_rooms(MAPS)   # Centers and Marts on the Osterra interior tileset

# ---- generated house interiors (after every house map exists)
import interior  # noqa: E402
interior.apply(MAPS)
import survey_quests  # noqa: E402
survey_quests.apply(MAPS)
import visible_wild  # noqa: E402
import encounters_spec as _enc  # noqa: E402
visible_wild.apply(MAPS, _enc.TABLES)
import character_gfx  # noqa: E402
character_gfx.apply(MAPS)
import night_shift
night_shift.apply(MAPS)
