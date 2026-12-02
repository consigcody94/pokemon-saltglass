"""Siltbarrow opening: arrival by train, Field Station, Starter Conservatory (all 27 starters),
rival battle, Pokedex + survey permit, Trust checkpoint. Replaces the old Siltbarrow maps in MAPS.

Story state (VAR_SILTBARROW_STATE): 0 arrived, 1 signed in at the Conservatory, 2 starter chosen and
rival beaten, 3 Pokedex and permit received (north gate open). VAR_OSTERRA_STORY_STATE: 0 before the
arrival scene, 1 after it, 3 once Siltbarrow is done.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import towns  # noqa: E402

GFX = "OBJ_EVENT_GFX_"


def text(label, *paras):
    body = "\\p".join(paras)
    return f"{label}:\n\t.string \"{body}$\"\n\n"


def npc(label, *paras):
    return f"{label}::\n\tmsgbox {label}_Text, MSGBOX_NPC\n\tend\n\n" + text(f"{label}_Text", *paras)


def sign(label, *paras):
    return f"{label}::\n\tmsgbox {label}_Text, MSGBOX_SIGN\n\tend\n\n" + text(f"{label}_Text", *paras)


def build(MAPS):
    town_lid, T = towns.compose_siltbarrow()
    yard_lid, Y = towns.compose_conservatory()
    d = T["doors"]
    keep = {"SiltbarrowHouse", "SiltbarrowTareqHouse"}
    MAPS[:] = [m for m in MAPS if not m["name"].startswith("Siltbarrow") or m["name"] in keep]

    # ---------------------------------------------------------------- town
    n = "SiltbarrowTown"
    hx, hy = T["halt"]
    S = f"""{n}_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, {n}_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, {n}_OnWarp
	.byte 0

{n}_OnWarp:
	map_script_2 VAR_OSTERRA_STORY_STATE, 0, {n}_EventScript_HidePlayer
	.2byte 0

{n}_EventScript_HidePlayer::
	hideobjectat OBJ_EVENT_ID_PLAYER, MAP_SILTBARROW_TOWN
	end

{n}_OnFrame:
	map_script_2 VAR_OSTERRA_STORY_STATE, 0, {n}_EventScript_Arrival
	.2byte 0

@ The salt-hauler comes in from the east, stops at the platform, and backs out the way it came
@ (single dead-end line). Object 8 = hopper, 9 = locomotive (leading, facing west), 10 = passenger coach.
{n}_EventScript_Arrival::
	lockall
	delay 30
	addobject 9
	playse SE_TRUCK_MOVE
	applymovement 9, {n}_Movement_LocoLead
	waitmovement 9
	addobject 10
	applymovement 9, {n}_Movement_LocoLead
	applymovement 10, {n}_Movement_LocoLead
	waitmovement 9
	addobject 8
	applymovement 8, {n}_Movement_TrainIn
	applymovement 9, {n}_Movement_TrainIn
	applymovement 10, {n}_Movement_TrainIn
	waitmovement 9
	special StopTrainSound
	playse SE_TRUCK_STOP
	waitse
	delay 20
	msgbox {n}_Text_Narration, MSGBOX_DEFAULT
	closemessage
	showobjectat OBJ_EVENT_ID_PLAYER, MAP_SILTBARROW_TOWN
	playse SE_LEDGE
	applymovement OBJ_EVENT_ID_PLAYER, {n}_Movement_StepOff
	waitmovement 0
	delay 30
	playse SE_TRUCK_MOVE
	applymovement 8, {n}_Movement_TrainOut
	applymovement 9, {n}_Movement_TrainOut
	applymovement 10, {n}_Movement_TrainOut
	waitmovement 9
	removeobject 8
	removeobject 9
	removeobject 10
	special StopTrainSound
	setflag FLAG_HIDE_SILT_TRAIN
	delay 20
	applymovement 1, {n}_Movement_VivekApproach
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, {n}_Movement_FaceLeft
	waitmovement 0
	msgbox {n}_Text_VivekWelcome, MSGBOX_DEFAULT
	setflag FLAG_SYS_B_DASH
	playfanfare MUS_OBTAIN_ITEM
	message {n}_Text_GotShoes
	waitmessage
	waitfanfare
	msgbox {n}_Text_VivekSendOff, MSGBOX_DEFAULT
	setvar VAR_OSTERRA_STORY_STATE, 1
	releaseall
	end

"""
    S += f"""{n}_Movement_LocoLead:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

{n}_Movement_TrainIn:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_left
	walk_left
	walk_slow_left
	walk_slow_left
	step_end

{n}_Movement_StepOff:
	jump_up
	step_end

{n}_Movement_FaceLeft:
	face_left
	step_end

{n}_Movement_TrainOut:
	walk_slow_right
	walk_right
	walk_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	step_end

{n}_Movement_VivekApproach:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	face_right
	step_end

"""
    S += f"""{n}_EventScript_Vivek::
	msgbox {n}_Text_VivekIdle, MSGBOX_NPC
	end

{n}_EventScript_Checkpoint::
	lock
	faceplayer
	msgbox {n}_Text_Checkpoint, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_YardAide::
	lock
	faceplayer
	msgbox {n}_Text_YardAide, MSGBOX_DEFAULT
	release
	end

"""
    S += text(f"{n}_Text_Narration",
              "The night salt-hauler stops at\\nSILTBARROW HALT.",
              "You step down from the passenger\\ncar with your bag. Brine dust\\lsettles on the platform.",
              "Somewhere under the flats, the\\nground hums.")
    S += text(f"{n}_Text_VivekWelcome",
              "VIVEK: You must be the new field\\nsurveyor. I run the bunkhouse.",
              "PROF. BYRON is at the Field Station,\\nnorth-west of the plaza.",
              "You'll be doing a lot of walking\\nout here. Take these.")
    S += text(f"{n}_Text_GotShoes", "{PLAYER} received the RUNNING SHOES!\\nHold B to run.")
    S += text(f"{n}_Text_VivekSendOff",
              "Your bunk is the tall house to the\\nwest. The PokeMon Center and Mart\\lare up by the plaza.",
              "Go see the Professor first. The\\nbrine gauges spiked last night.")
    S += text(f"{n}_Text_VivekIdle", "The Field Station is north-west.\\nBYRON doesn't like waiting.")
    S += text(f"{n}_Text_Checkpoint",
              "PELLUCID TRUST CHECKPOINT.\\nNo survey permit, no passage.",
              "Field permits come from PROF.\\nBYRON's station. Not from me.")
    S += text(f"{n}_Text_YardAide",
              "The Conservatory is closed to\\nvisitors right now.",
              "The Professor has to sign you in\\nbefore you can choose a partner.")
    S += npc(f"{n}_EventScript_Elder", "These flats were rice paddies once.\\nThen the ground split open.")
    S += npc(f"{n}_EventScript_Kid", "Did you come on the salt train?\\nIt only runs at night!")
    S += sign(f"{n}_EventScript_TownSign", "SILTBARROW\\nSurvey town on the salt flats")
    S += sign(f"{n}_EventScript_HaltSign", "SILTBARROW HALT\\nSalt-hauler line, nights only")
    S += sign(f"{n}_EventScript_StationSign", "BYRON FIELD STATION\\nConservatory gate: west road")
    S += sign(f"{n}_EventScript_RailSign", "Rails end here. Mind the brine.")
    town = dict(
        name=n, template="LittlerootTown", layout=town_lid, mapsec="MAPSEC_SILTBARROW", music="MUS_SG_SILTBARROW",
        connections=[("GorsefordTrail", "up", 6), ("SiltbarrowConservatory", "left", 0)],
        warps_xy=[(*d["station"], "SiltbarrowByronLab", 0), (*d["center"], "SiltbarrowCenter1F", 0),
                  (*d["mart"], "SiltbarrowMart", 0), (*d["bunkhouse"], "SiltbarrowHouse", 0),
                  (*d["tareq"], "SiltbarrowTareqHouse", 0), (*d["resident"], "SiltbarrowResidence", 0),
                  (*d["halt"], "SiltbarrowStation", 0)],
        objects=[
            dict(gfx=GFX + "MAN_2", x=24, y=22, move="MOVEMENT_TYPE_FACE_RIGHT", script=f"{n}_EventScript_Vivek"),
            dict(gfx=GFX + "MAN_5", x=16, y=2, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{n}_EventScript_Checkpoint", flag="FLAG_HIDE_SILT_CHECKPOINT"),
            dict(gfx=GFX + "MAN_5", x=17, y=2, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{n}_EventScript_Checkpoint", flag="FLAG_HIDE_SILT_CHECKPOINT"),
            dict(gfx=GFX + "SCHOOL_KID_M", x=2, y=13, move="MOVEMENT_TYPE_FACE_RIGHT", script=f"{n}_EventScript_YardAide", flag="FLAG_HIDE_SILT_YARD_GUARD"),
            dict(gfx=GFX + "SCHOOL_KID_M", x=2, y=14, move="MOVEMENT_TYPE_FACE_RIGHT", script=f"{n}_EventScript_YardAide", flag="FLAG_HIDE_SILT_YARD_GUARD"),
            dict(gfx=GFX + "OLD_MAN", x=12, y=11, move="MOVEMENT_TYPE_FACE_DOWN", script=f"{n}_EventScript_Elder"),
            dict(gfx=GFX + "LITTLE_BOY", x=19, y=12, move="MOVEMENT_TYPE_WANDER_AROUND", rx=2, ry=1, script=f"{n}_EventScript_Kid"),
            dict(gfx=GFX + "SG_TRAIN_CAR", x=42, y=24, move="MOVEMENT_TYPE_NONE", script="0x0", flag="FLAG_HIDE_SILT_TRAIN"),
            dict(gfx=GFX + "SG_TRAIN_LOCO", x=42, y=24, move="MOVEMENT_TYPE_NONE", script="0x0", flag="FLAG_HIDE_SILT_TRAIN"),
            dict(gfx=GFX + "SG_TRAIN_COACH", x=42, y=24, move="MOVEMENT_TYPE_NONE", script="0x0", flag="FLAG_HIDE_SILT_TRAIN"),
        ],
        signs=[dict(x=15, y=9, script=f"{n}_EventScript_TownSign"), dict(x=21, y=21, script=f"{n}_EventScript_HaltSign"),
               dict(x=9, y=12, script=f"{n}_EventScript_StationSign")],
        scripts=S,
    )

    # ---------------------------------------------------------------- conservatory
    n = "SiltbarrowConservatory"
    pens = Y["pens"]
    order = [sp for trio in towns.STARTER_ORDER for sp in trio]
    region_of = {sp: towns.REGION_NAMES[i] for i, trio in enumerate(towns.STARTER_ORDER) for sp in trio}
    tareq_local = len(order) + 2  # objects: caretaker(1), 27 starters (2..28), Tareq (29)
    S = f"{n}_MapScripts::\n\t.byte 0\n\n"
    for k, sp in enumerate(order):
        local = k + 2
        S += f"""{n}_EventScript_Pen_{sp}::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, {n}_EventScript_Taken
	playmoncry SPECIES_{sp}, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_{sp}
	msgbox {n}_Text_Region_{region_of[sp]}, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, {n}_EventScript_Release
	setvar VAR_0x8004, SPECIES_{sp}
	special GiveOsterraStarter
	removeobject {local}
	goto {n}_EventScript_Chosen

"""
    S += f"""{n}_EventScript_Release::
	release
	end

{n}_EventScript_Taken::
	msgbox {n}_Text_Taken, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_Chosen::
	playfanfare MUS_OBTAIN_ITEM
	message {n}_Text_Received
	waitmessage
	waitfanfare
	setflag FLAG_SYS_POKEMON_GET
	msgbox {n}_Text_TareqChallenge, MSGBOX_DEFAULT
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 0, {n}_EventScript_RivalGrass
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 2, {n}_EventScript_RivalWater
	goto {n}_EventScript_RivalFire

{n}_EventScript_RivalGrass::
	trainerbattle_earlyrival TRAINER_TAREQ_LAB_GRASS, RIVAL_BATTLE_HEAL_AFTER | RIVAL_BATTLE_OFFSCREEN, {n}_Text_TareqDefeated, {n}_Text_TareqWon
	goto {n}_EventScript_AfterRival

{n}_EventScript_RivalFire::
	trainerbattle_earlyrival TRAINER_TAREQ_LAB_FIRE, RIVAL_BATTLE_HEAL_AFTER | RIVAL_BATTLE_OFFSCREEN, {n}_Text_TareqDefeated, {n}_Text_TareqWon
	goto {n}_EventScript_AfterRival

{n}_EventScript_RivalWater::
	trainerbattle_earlyrival TRAINER_TAREQ_LAB_WATER, RIVAL_BATTLE_HEAL_AFTER | RIVAL_BATTLE_OFFSCREEN, {n}_Text_TareqDefeated, {n}_Text_TareqWon
	goto {n}_EventScript_AfterRival

{n}_EventScript_AfterRival::
	special HealPlayerParty
	msgbox {n}_Text_TareqLeaves, MSGBOX_DEFAULT
	setflag FLAG_HIDE_SILTBARROW_TAREQ
	removeobject {tareq_local}
	setvar VAR_SILTBARROW_STATE, 2
	release
	end

{n}_EventScript_Tareq::
	msgbox {n}_Text_TareqIdle, MSGBOX_NPC
	end

"""
    S += npc(f"{n}_EventScript_Caretaker",
             "Every partner here came through\\nthe Regional Exchange. Nine regions,\\lthree each.",
             "Grass in the top row, fire in the\\nmiddle, water by the pools. Walk\\lup to the one that suits you.")
    for region in towns.REGION_NAMES:
        S += text(f"{n}_Text_Region_{region}", f"A {{STR_VAR_1}} from {region}.\\nChoose this partner?")
    S += text(f"{n}_Text_Taken", "It's waiting for the next surveyor.")
    S += text(f"{n}_Text_Received", "{PLAYER} chose {STR_VAR_1}!")
    S += text(f"{n}_Text_TareqChallenge",
              "TAREQ: There you are. I ran here\\nbefore dawn and picked mine first.",
              "Byron says a surveyor's partner\\nhas to be tested. So let's test it.")
    S += text(f"{n}_Text_TareqWon", "TAREQ: Easy, partner. First lesson\\nover. Let me patch you both up.")
    S += text(f"{n}_Text_TareqDefeated", "...Not bad. Not bad at all.")
    S += text(f"{n}_Text_TareqLeaves",
              "TAREQ: The brine gauges at\\nGALENABARROW spiked overnight.",
              "Byron has a POKeDEX for you at the\\nstation. I'm heading north first.")
    S += text(f"{n}_Text_TareqIdle", "TAREQ: Pick one already!")
    for i, region in enumerate(towns.REGION_NAMES):
        S += sign(f"{n}_EventScript_Placard_{region}", f"{region} PARTNERS\\nGrass, fire and water.")
    YW = Y["canvas"].w
    objs = [dict(gfx=GFX + "WOMAN_2", x=YW - 4, y=10, move="MOVEMENT_TYPE_FACE_LEFT", script=f"{n}_EventScript_Caretaker")]
    for sp in order:
        x, y = pens[sp]
        objs.append(dict(gfx=f"OBJ_EVENT_GFX_SPECIES({sp})", x=x, y=y, move="MOVEMENT_TYPE_LOOK_AROUND",
                         script=f"{n}_EventScript_Pen_{sp}"))
    objs.append(dict(gfx=GFX + "SG_TAREQ", x=YW - 5, y=11, move="MOVEMENT_TYPE_FACE_LEFT", script=f"{n}_EventScript_Tareq",
                     flag="FLAG_HIDE_SILTBARROW_TAREQ"))
    yard = dict(
        name=n, template="Route101", layout=yard_lid, mapsec="MAPSEC_SILTBARROW", music="MUS_SG_LAB",
        map_type="MAP_TYPE_TOWN", connections=[("SiltbarrowTown", "right", 0)], objects=objs,
        signs=[dict(x=4 + i * 7 + 2, y=5, script=f"{n}_EventScript_Placard_{r}") for i, r in enumerate(towns.REGION_NAMES)],
        scripts=S,
    )

    # ---------------------------------------------------------------- field station (Byron)
    n = "SiltbarrowByronLab"
    S = f"""{n}_MapScripts::
	.byte 0

{n}_EventScript_Byron::
	lock
	faceplayer
	goto_if_eq VAR_SILTBARROW_STATE, 3, {n}_EventScript_ByronDone
	goto_if_eq VAR_SILTBARROW_STATE, 2, {n}_EventScript_ByronGifts
	goto_if_eq VAR_SILTBARROW_STATE, 1, {n}_EventScript_ByronReminder
	msgbox {n}_Text_ByronIntro, MSGBOX_DEFAULT
	setflag FLAG_HIDE_SILT_YARD_GUARD
	setvar VAR_SILTBARROW_STATE, 1
	release
	end

{n}_EventScript_ByronReminder::
	msgbox {n}_Text_ByronReminder, MSGBOX_DEFAULT
	release
	end

{n}_EventScript_ByronGifts::
	msgbox {n}_Text_ByronGifts, MSGBOX_DEFAULT
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_UNUSED_0x024
	setflag FLAG_UNUSED_0x025
	playfanfare MUS_OBTAIN_ITEM
	message {n}_Text_GotDex
	waitmessage
	waitfanfare
	msgbox {n}_Text_CoreIntro, MSGBOX_DEFAULT
	giveitem ITEM_TERA_ORB
	setflag FLAG_TERA_ORB_CHARGED
	msgbox {n}_Text_ShareIntro, MSGBOX_DEFAULT
	giveitem ITEM_EXP_SHARE
	setflag FLAG_EXP_SHARE_ON
	giveitem ITEM_POKE_BALL, 5
	giveitem ITEM_POTION, 3
	msgbox {n}_Text_Permit, MSGBOX_DEFAULT
	setflag FLAG_HIDE_SILT_CHECKPOINT
	setvar VAR_SILTBARROW_STATE, 3
	setvar VAR_OSTERRA_STORY_STATE, 3
	release
	end

{n}_EventScript_ByronDone::
	msgbox {n}_Text_ByronDone, MSGBOX_DEFAULT
	release
	end

"""
    S += text(f"{n}_Text_ByronIntro",
              "I'm HEIDI BYRON. I used to sign the\\nTrust's seepage reports.",
              "Then I read what was in them. Now I\\nmeasure the ground myself.",
              "A surveyor needs a partner. Behind\\nthis station is the CONSERVATORY.",
              "Partners from all nine regions live\\nthere. I've signed you in. Take the\\lwest road and choose one.")
    S += text(f"{n}_Text_ByronReminder", "The Conservatory is down the west\\nroad. Take your time choosing.")
    S += text(f"{n}_Text_ByronGifts",
              "Tareq tested you already? Good.\\nThat boy never waits for anyone.",
              "This is your POKeDEX. It also has\\na DEXNAV for tracking wild Pokemon.")
    S += text(f"{n}_Text_GotDex", "{PLAYER} received the POKeDEX!")
    S += text(f"{n}_Text_CoreIntro",
              "And this. A SALTGLASS CORE, cut\\nfrom the basin floor.",
              "In battle it can CRYSTALLIZE a\\nPOKeMON into a new type. Once.",
              "Any POKeMON CENTER will recharge\\nit. The gym leaders carry them too.")
    S += text(f"{n}_Text_ShareIntro",
              "Last thing. An EXP. SHARE, so the\\nwhole team learns from every fight.",
              "Switch it off in your BAG if you\\nwant a harder road.")
    S += text(f"{n}_Text_Permit",
              "And your SURVEY PERMIT. The Trust\\nguards at the north gate will let\\lyou through now.",
              "GALENABARROW's wells are drying\\nup. Find out why.")
    S += text(f"{n}_Text_ByronDone", "North through the checkpoint, then\\nup GORSEFORD TRAIL. Be careful.")
    S += npc(f"{n}_EventScript_Aide", "The CORE SOUNDER logs fault\\npressure under every BORE-LOCK.")
    lab = dict(
        name=n, template="LittlerootTown_ProfessorBirchsLab", mapsec="MAPSEC_SILTBARROW", music="MUS_SG_LAB",
        warps=[(0, "SiltbarrowTown", 0), (1, "SiltbarrowTown", 0)],
        objects=[dict(gfx=GFX + "SG_BYRON", x=6, y=4, script=f"{n}_EventScript_Byron"),
                 dict(gfx=GFX + "SCHOOL_KID_M", x=3, y=8, script=f"{n}_EventScript_Aide")],
        scripts=S,
    )

    # ---------------------------------------------------------------- center, mart, residence
    center1 = dict(name="SiltbarrowCenter1F", template="OldaleTown_PokemonCenter_1F", mapsec="MAPSEC_SILTBARROW",
                   music="MUS_POKE_CENTER", warps=[(0, "SiltbarrowTown", 1), (1, "SiltbarrowTown", 1), (2, "SiltbarrowCenter2F", 0)],
                   keep_objects=["Nurse"], scripts="SiltbarrowCenter1F_MapScripts::\n\t.byte 0\n\n")
    center2 = dict(name="SiltbarrowCenter2F", template="OldaleTown_PokemonCenter_2F", mapsec="MAPSEC_SILTBARROW",
                   music="MUS_POKE_CENTER", warps=[(0, "SiltbarrowCenter1F", 2), (1, "UNION_ROOM", 0), (2, "TRADE_CENTER", 0)],
                   keep_objects=["UnionRoom", "WirelessClub", "DirectCorner", "MysteryGift"],
                   scripts="SiltbarrowCenter2F_MapScripts::\n\t.byte 0\n\n")
    mart = dict(name="SiltbarrowMart", template="OldaleTown_Mart", mapsec="MAPSEC_SILTBARROW", music="MUS_POKE_MART",
                warps=[(0, "SiltbarrowTown", 2), (1, "SiltbarrowTown", 2)], keep_objects=["Clerk"],
                scripts="SiltbarrowMart_MapScripts::\n\t.byte 0\n\n")
    res = dict(name="SiltbarrowResidence", template="OldaleTown_House2", mapsec="MAPSEC_SILTBARROW", music="MUS_SG_SILTBARROW",
               warps=[(0, "SiltbarrowTown", 5), (1, "SiltbarrowTown", 5)],
               objects=[dict(gfx=GFX + "POKEFAN_F", x=4, y=4, script="SiltbarrowResidence_EventScript_Resident")],
               scripts="SiltbarrowResidence_MapScripts::\n\t.byte 0\n\n" + npc("SiltbarrowResidence_EventScript_Resident",
                       "The salt train brings the mail,\\nthe medicine and the new surveyors.",
                       "It never brings rain."))
    # bunkhouse and Tareq's house now point at their new door indexes
    for m in MAPS:
        if m["name"] == "SiltbarrowHouse":
            m["warps"] = [(0, "SiltbarrowTown", 3), (1, "SiltbarrowTown", 3)]
        if m["name"] == "SiltbarrowTareqHouse":
            m["warps"] = [(0, "SiltbarrowTown", 4), (1, "SiltbarrowTown", 4)]
        if m["name"] == "GorsefordTrail":
            m["connections"] = [(c[0], c[1], -6 if c[0] == "SiltbarrowTown" else c[2]) for c in m["connections"]]
    HARD_MODE = ("SiltbarrowStation_EventScript_Warden::\n\tlock\n\tfaceplayer\n"
                 "\tgoto_if_set FLAG_HARD_MODE_CAPS, SiltbarrowStation_EventScript_WardenOff\n"
                 "\tmsgbox SiltbarrowStation_Text_WardenOffer, MSGBOX_YESNO\n"
                 "\tgoto_if_eq VAR_RESULT, NO, SiltbarrowStation_EventScript_WardenEnd\n"
                 "\tsetflag FLAG_HARD_MODE_CAPS\n\tmsgbox SiltbarrowStation_Text_WardenOn, MSGBOX_DEFAULT\n\trelease\n\tend\n\n"
                 "SiltbarrowStation_EventScript_WardenOff::\n"
                 "\tmsgbox SiltbarrowStation_Text_WardenOfferOff, MSGBOX_YESNO\n"
                 "\tgoto_if_eq VAR_RESULT, NO, SiltbarrowStation_EventScript_WardenEnd\n"
                 "\tclearflag FLAG_HARD_MODE_CAPS\n\tmsgbox SiltbarrowStation_Text_WardenOffDone, MSGBOX_DEFAULT\n\trelease\n\tend\n\n"
                 "SiltbarrowStation_EventScript_WardenEnd::\n\trelease\n\tend\n\n"
                 + text("SiltbarrowStation_Text_WardenOffer",
                        "I'm the TRAIL WARDEN. Want the hard\\nroad? Your team won't grow past the",
                        "level of the next GYM LEADER's ace\\nuntil you earn the badge.",
                        "Turn on the TRAIL WARDEN's rules?")
                 + text("SiltbarrowStation_Text_WardenOn", "Done. Earn every level out there.")
                 + text("SiltbarrowStation_Text_WardenOfferOff", "Level caps are on. Turn them off?")
                 + text("SiltbarrowStation_Text_WardenOffDone", "Caps are off. Train as you like."))
    sta = dict(name="SiltbarrowStation", template="OldaleTown_House1", mapsec="MAPSEC_SILTBARROW", music="MUS_SG_SILTBARROW",
               warps=[(0, "SiltbarrowTown", 6), (1, "SiltbarrowTown", 6)],
               objects=[dict(gfx=GFX + "MAN_1", x=4, y=4, script="SiltbarrowStation_EventScript_Stationmaster"),
                        dict(gfx=GFX + "WOMAN_2", x=6, y=5, script="SiltbarrowStation_EventScript_Traveler"),
                        dict(gfx=GFX + "HIKER", x=8, y=4, script="SiltbarrowStation_EventScript_Warden")],
               scripts="SiltbarrowStation_MapScripts::\n\t.byte 0\n\n" + HARD_MODE
                       + npc("SiltbarrowStation_EventScript_Stationmaster",
                             "SILTBARROW HALT. End of the salt\\nline, start of everything else.",
                             "The hauler comes in after dark,\\nunloads, and backs out to the\\lrefinery before dawn.")
                       + npc("SiltbarrowStation_EventScript_Traveler",
                             "I'm waiting on a crate of brine\\ngauges for the Professor.",
                             "Third night running. The train\\nkeeps bringing salt instead."))
    MAPS[:0] = [town, yard, lab, center1, center2, mart, res, sta]
