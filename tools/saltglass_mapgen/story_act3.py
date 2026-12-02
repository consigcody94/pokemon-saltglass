"""Act 3 story beats and the finale dungeon (story bible: 'Bore-Lock Criticality' and 'Saltglass Sub-Basin').

  * Sedgefell: Tareq shows the player Lloyd's contingency map that writes off Siltbarrow.
  * Loamcut: Tareq tears off his Trust badge, patches up the player's team and joins the fight against TANAKA.
  * Pyritehollow (8 badges): the bore-lift operator takes the player down the RIFT DESCENT (Trust guards).
  * SALTGLASS SUB-BASIN: the Order's Pick-One Trial (Furnace, Steam or Bedrock door; the choice is stored in
    VAR_SG_TRIAL and changes the champion epilogue), two pressure valves to vent the core in order, and
    Tareq's reconciliation. FLAG_SUB_BASIN_CLEARED opens Victory Road.
Guard names come from namegen.py. Run from world_spec (apply) and trainers_spec (add_trainers)."""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import survey_quests as sq  # noqa: E402

GFX = "OBJ_EVENT_GFX_"
GUARDS = [("SEDAT", "Black Belt", "Black Belt", "Male", [("Machamp", 62), ("Conkeldurr", 63), ("Lucario", 64)]),
          ("ORVILLE", "Expert", "Expert M", "Male", [("Magnezone", 63), ("Excadrill", 63), ("Bronzong", 64)]),
          ("TRICIA", "Expert", "Expert F", "Female", [("Weavile", 63), ("Honchkrow", 64), ("Hydreigon", 65)]),
          ("CELESTE", "Cooltrainer", "Cooltrainer F", "Female", [("Garchomp", 64), ("Togekiss", 64), ("Metagross", 66)])]
DOORS = [("FURNACE", 1, "The FURNACE DOOR breathes like a\\nbellows. Heat waits behind it."),
         ("STEAM", 2, "The STEAM DOOR hisses. Water and\\nfire are arguing on the other side."),
         ("BEDROCK", 3, "The BEDROCK DOOR does not move.\\nSomething under it is very old.")]


def text(label, *paras):
    return f'{label}:\n\t.string "' + "\\p".join(paras) + '$"\n\n'


def add_trainers(T, trainer, mon):
    for nm, cls, pic, g, team in GUARDS:
        T.append(trainer(f"TRAINER_OST_{nm}", nm, cls, pic, g, [mon(sp, l) for sp, l in team],
                         ai="Check Bad Move / Try To Faint / Check Viability", items="Hyper Potion"))


def _obj(m, gfx, x, y, script, move="MOVEMENT_TYPE_FACE_DOWN", flag=None, **kw):
    o = dict(gfx=GFX + gfx, x=x, y=y, move=move, script=script, **kw)
    if flag:
        o["flag"] = flag
    m.setdefault("objects", []).append(o)


def apply(MAPS):
    import cave
    by = {m["name"]: m for m in MAPS}
    # ---- Sedgefell: the contingency map
    sf = by["Sedgefell"]
    lab = "Sedgefell_EventScript_TareqMap"
    sq.add_script(sf, f"""{lab}::
	lock
	faceplayer
	goto_if_unset FLAG_UNUSED_0x028, {lab}_Busy
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, {lab}_Busy
	msgbox {lab}_Text, MSGBOX_DEFAULT
	setflag FLAG_TAREQ_SAW_MAP
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	release
	end

{lab}_Busy::
	msgbox {lab}_Text_Busy, MSGBOX_DEFAULT
	release
	end

""" + text(f"{lab}_Text", "TAREQ: You need to see this. It was\\nin TANAKA's case.",
           "A map of the basin. Every outer town\\nhas a number next to it.",
           "SILTBARROW: 0. Not rationed. Not\\nrelocated. Zero.",
           "LLOYD signed it. My brother's ward is\\non the inner list. My home isn't.",
           "...I have to think. Meet me in\\nLOAMCUT.")
        + text(f"{lab}_Text_Busy", "TAREQ: Not now. I'm on Trust\\nbusiness."))
    x, y = sq._free_cell(sf)
    _obj(sf, "SG_TAREQ", x, y, lab, "MOVEMENT_TYPE_LOOK_AROUND", flag="FLAG_TAREQ_SAW_MAP")
    # ---- Loamcut: Tareq defects
    lc = by["Loamcut"]
    lab = "Loamcut_EventScript_TareqDefects"
    sq.add_script(lc, f"""{lab}::
	lock
	faceplayer
	goto_if_unset FLAG_TAREQ_SAW_MAP, {lab}_Cold
	msgbox {lab}_Text, MSGBOX_DEFAULT
	special HealPlayerParty
	giveitem ITEM_MAX_REVIVE, 2
	setflag FLAG_TAREQ_DEFECTED
	msgbox {lab}_Text_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	release
	end

{lab}_Cold::
	msgbox {lab}_Text_Cold, MSGBOX_DEFAULT
	release
	end

""" + text(f"{lab}_Text", "TAREQ tore the Trust badge off his\\ncoat and threw it in the slurry.",
           "TAREQ: I'm done. I'll pay for JUSTIN\\nsome other way.",
           "TANAKA is guarding the rig. Let me\\npatch up your team first.")
        + text(f"{lab}_Text_After", "TAREQ: Go. I'll keep his crew busy\\nfrom the other side.")
        + text(f"{lab}_Text_Cold", "TAREQ: ...Inspectorate. Move along."))
    x, y = sq._free_cell(lc)
    _obj(lc, "SG_TAREQ", x, y, lab, "MOVEMENT_TYPE_LOOK_AROUND", flag="FLAG_TAREQ_DEFECTED")
    # ---- Rift Descent and the Sub-Basin
    lid1, A = cave.compose_cave("RiftDescent", 44, 34, 3101, fill=0.42)
    lid2, B = cave.compose_cave("SaltglassSubBasin", 30, 22, 3102, fill=0.36)
    py = by["Pyritehollow"]
    ox, oy = sq._free_cell(py)
    arrival = len(py.get("warps", [])) + len(py.get("warps_xy", []))
    py.setdefault("warps_xy", []).append((ox, oy + 1, "RiftDescent", 0))
    lab = "Pyritehollow_EventScript_BoreLift"
    sq.add_script(py, f"""{lab}::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, {lab}_No
	msgbox {lab}_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, {lab}_Bye
	closemessage
	warp MAP_RIFT_DESCENT, 0
	waitstate
	end

{lab}_No::
	msgbox {lab}_Text_No, MSGBOX_DEFAULT
{lab}_Bye::
	release
	end

""" + text(f"{lab}_Text", "LIFT OPERATOR: The bore lift goes\\nstraight down the RIFT DESCENT.",
           "The core under OSTERRA is building\\npressure. Somebody has to vent it.", "Going down?")
        + text(f"{lab}_Text_No", "LIFT OPERATOR: Bastion orders. Only\\na trainer with eight badges rides."))
    _obj(py, "MAN_5", ox, oy, lab)
    # Rift Descent: ladder back up to Pyritehollow, guards along the main line, ladder down at the far end
    S = "RiftDescent_MapScripts::\n\t.byte 0\n\n"
    objs = []
    route = A["route"]
    for k, (nm, *_r) in enumerate(GUARDS):
        x, y = route[(k + 1) * len(route) // (len(GUARDS) + 1)]
        l = f"RiftDescent_EventScript_{nm.title()}"
        S += (f"{l}::\n\ttrainerbattle_single TRAINER_OST_{nm}, {l}Intro, {l}Defeat\n\tmsgbox {l}Post, MSGBOX_AUTOCLOSE\n\tend\n\n"
              + text(f"{l}Intro", f"{nm}: Trust crews only past the\\nlift. Turn around.")
              + text(f"{l}Defeat", "The director won't like this.")
              + text(f"{l}Post", "The core's past safe limits. If you\\nvent it wrong, the grid goes dark."))
        objs.append(dict(gfx=GFX + ("EXPERT_F" if _r[2] == "Female" else "MAN_5"), x=x, y=y, move="MOVEMENT_TYPE_LOOK_AROUND",
                         trainer_type="TRAINER_TYPE_NORMAL", sight=3, script=l))
    _ladder_at(lid1, A["far"])
    MAPS.append(dict(name="RiftDescent", template="GraniteCave_StevensRoom", layout=lid1, mapsec="MAPSEC_PYRITEHOLLOW",
                     music="MUS_SG_RIFT_DUNGEON", warps=[], warps_xy=[(*A["ladder"], "Pyritehollow", arrival),
                                                                       (*A["far"], "SaltglassSubBasin", 0)],
                     objects=objs, scripts=S))
    # Sub-Basin: trial doors, two valves, Tareq
    S = "SaltglassSubBasin_MapScripts::\n\t.byte 0\n\n"
    objs = []
    spots = [p for p in B["route"][len(B["route"]) // 3:]]
    far = B["far"]

    def near(k):
        return spots[min(len(spots) - 1, k * len(spots) // 8)]
    S += """SaltglassSubBasin_EventScript_TrialDone::
	msgbox SaltglassSubBasin_Text_TrialDone, MSGBOX_DEFAULT
	release
	end

""" + text("SaltglassSubBasin_Text_TrialDone", "The other doors have sealed. The\\nOrder's trial is over.")
    for k, (word, val, desc) in enumerate(DOORS):
        l = f"SaltglassSubBasin_EventScript_Door{word.title()}"
        S += f"""{l}::
	lock
	goto_if_set FLAG_SUB_TRIAL_DONE, SaltglassSubBasin_EventScript_TrialDone
	msgbox {l}_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, {l}_Bye
	setvar VAR_SG_TRIAL, {val}
	setflag FLAG_SUB_TRIAL_DONE
	msgbox SaltglassSubBasin_Text_Chosen, MSGBOX_DEFAULT
{l}_Bye::
	release
	end

""" + text(f"{l}_Text", desc, "Choose this door? The other two will\\nseal for good.")
        x, y = near(1 + k)
        objs.append(dict(gfx=GFX + "DEOXYS_TRIANGLE", x=x, y=y, move="MOVEMENT_TYPE_NONE", script=l))
    S += text("SaltglassSubBasin_Text_Chosen", "The chosen door swings open. Behind\\nyou, two doors grind shut.",
              "A voice in the dark: A door opened\\ndoes not open twice.")
    S += """SaltglassSubBasin_EventScript_ValveA::
	lock
	goto_if_set FLAG_SUB_BASIN_CLEARED, SaltglassSubBasin_EventScript_Vented
	goto_if_unset FLAG_SUB_TRIAL_DONE, SaltglassSubBasin_EventScript_NeedTrial
	setflag FLAG_SUB_VALVE_A
	msgbox SaltglassSubBasin_Text_ValveA, MSGBOX_DEFAULT
	release
	end

SaltglassSubBasin_EventScript_ValveB::
	lock
	goto_if_set FLAG_SUB_BASIN_CLEARED, SaltglassSubBasin_EventScript_Vented
	goto_if_unset FLAG_SUB_TRIAL_DONE, SaltglassSubBasin_EventScript_NeedTrial
	goto_if_unset FLAG_SUB_VALVE_A, SaltglassSubBasin_EventScript_WrongOrder
	setflag FLAG_SUB_BASIN_CLEARED
	playse SE_THUNDER
	msgbox SaltglassSubBasin_Text_Vented, MSGBOX_DEFAULT
	release
	end

SaltglassSubBasin_EventScript_WrongOrder::
	msgbox SaltglassSubBasin_Text_WrongOrder, MSGBOX_DEFAULT
	release
	end

SaltglassSubBasin_EventScript_NeedTrial::
	msgbox SaltglassSubBasin_Text_NeedTrial, MSGBOX_DEFAULT
	release
	end

SaltglassSubBasin_EventScript_Vented::
	msgbox SaltglassSubBasin_Text_Done, MSGBOX_DEFAULT
	release
	end

SaltglassSubBasin_EventScript_Tareq::
	lock
	faceplayer
	goto_if_unset FLAG_SUB_BASIN_CLEARED, SaltglassSubBasin_EventScript_TareqWait
	msgbox SaltglassSubBasin_Text_Reconcile, MSGBOX_DEFAULT
	giveitem ITEM_MASTER_BALL
	goto_if_eq VAR_RESULT, FALSE, SaltglassSubBasin_EventScript_HoldBall
	msgbox SaltglassSubBasin_Text_Farewell, MSGBOX_DEFAULT
	setflag FLAG_TAREQ_RECONCILED
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	release
	end

SaltglassSubBasin_EventScript_HoldBall::
	msgbox SaltglassSubBasin_Text_HoldBall, MSGBOX_DEFAULT
	release
	end

SaltglassSubBasin_EventScript_TareqWait::
	msgbox SaltglassSubBasin_Text_TareqWait, MSGBOX_DEFAULT
	release
	end

"""
    S += text("SaltglassSubBasin_Text_ValveA", "The INTAKE VALVE groans open. Brine\\nrushes into the cooling channels.")
    S += text("SaltglassSubBasin_Text_WrongOrder", "The EXHAUST VALVE won't turn. The\\ngauge says the intake is still shut.")
    S += text("SaltglassSubBasin_Text_NeedTrial", "Three doors stand between you and\\nthe valves. The Order wants a choice.")
    S += text("SaltglassSubBasin_Text_Vented", "The EXHAUST VALVE spins free. The\\nwhole basin exhales.",
              "Far above, the grid holds. The\\nhospitals keep their lights.")
    S += text("SaltglassSubBasin_Text_Done", "The core is vented. The basin is\\nquiet.")
    S += text("SaltglassSubBasin_Text_TareqWait", "TAREQ: Intake first, then exhaust.\\nGet it backwards and it all blows.")
    S += text("SaltglassSubBasin_Text_Reconcile", "TAREQ: You did it. The lights are\\non in MARLMILLS. JUSTIN's ward too.",
              "I picked the wrong side for a long\\ntime. Thanks for not giving up on me.",
              "The Order kept one ball in the safe.\\nOne catch. No second chances.",
              "Take it. Or keep it empty. For once,\\nthat choice belongs to you.")
    S += text("SaltglassSubBasin_Text_HoldBall", "TAREQ: Your bag is full. I can hold\\nonto it until you make room.")
    S += text("SaltglassSubBasin_Text_Farewell", "VICTORY ROAD is open now. Go beat\\nLLOYD. I'll be watching.")
    vx, vy = near(5)
    objs.append(dict(gfx=GFX + "SG_GAUGE", x=vx, y=vy, move="MOVEMENT_TYPE_NONE", script="SaltglassSubBasin_EventScript_ValveA"))
    objs.append(dict(gfx=GFX + "SG_GAUGE", x=far[0], y=far[1], move="MOVEMENT_TYPE_NONE",
                     script="SaltglassSubBasin_EventScript_ValveB"))
    tx, ty = near(6)
    objs.append(dict(gfx=GFX + "SG_TAREQ", x=tx, y=ty, move="MOVEMENT_TYPE_FACE_DOWN", script="SaltglassSubBasin_EventScript_Tareq",
                     flag="FLAG_TAREQ_RECONCILED"))
    MAPS.append(dict(name="SaltglassSubBasin", template="GraniteCave_StevensRoom", layout=lid2, mapsec="MAPSEC_PYRITEHOLLOW",
                     music="MUS_SG_RIFT_DUNGEON",
                     warps=[], warps_xy=[(*B["ladder"], "RiftDescent", 1)], objects=objs, scripts=S))
    # ---- champion epilogue line depends on the door chosen in the Sub-Basin
    for m in MAPS:
        sc = m.get("scripts", "")
        if "_EventScript_ChampDefeated::" not in sc:
            continue
        n = m["name"]
        sc = sc.replace(f"\tmsgbox {n}_Text_ChampAfter, MSGBOX_DEFAULT\n",
                        f"\tmsgbox {n}_Text_ChampAfter, MSGBOX_DEFAULT\n\tcall {n}_EventScript_TrialEpilogue\n", 1)
        sc += f"""{n}_EventScript_TrialEpilogue::
	goto_if_eq VAR_SG_TRIAL, 1, {n}_EventScript_EpFurnace
	goto_if_eq VAR_SG_TRIAL, 2, {n}_EventScript_EpSteam
	goto_if_eq VAR_SG_TRIAL, 3, {n}_EventScript_EpBedrock
	return

{n}_EventScript_EpFurnace::
	msgbox {n}_Text_EpFurnace, MSGBOX_DEFAULT
	return

{n}_EventScript_EpSteam::
	msgbox {n}_Text_EpSteam, MSGBOX_DEFAULT
	return

{n}_EventScript_EpBedrock::
	msgbox {n}_Text_EpBedrock, MSGBOX_DEFAULT
	return

"""
        sc += text(f"{n}_Text_EpFurnace", "LLOYD: You took the FURNACE DOOR.\\nYou walked into the heat on purpose.",
                   "The new compact will be built the\\nsame way. Hot, fast and honest.")
        sc += text(f"{n}_Text_EpSteam", "LLOYD: You took the STEAM DOOR.\\nWater and fire, arguing.",
                   "That is what a vote is. I'll get\\nused to the noise.")
        sc += text(f"{n}_Text_EpBedrock", "LLOYD: You took the BEDROCK DOOR.\\nThe slow, old way down.",
                   "Then we rebuild from the bottom.\\nEvery outer town first.")
        m["scripts"] = sc

    # ---- Victory Road opens only once the core is vented
    vr = by.get("VictoryRoad")
    if vr:
        for o in vr.get("objects", []):
            if o.get("flag") == "FLAG_BADGE08_GET":
                o["flag"] = "FLAG_SUB_BASIN_CLEARED"
        vr["scripts"] = vr["scripts"].replace("PELLUCID TRUST CHECKPOINT.\\nCome back with more badges.",
                                              "The core under PYRITEHOLLOW is\\nventing. Nobody passes until it's safe.")


def _ladder_at(lid, p):
    """Turn the far floor tile into a ladder so it can carry a warp."""
    import struct
    import cave
    import kit
    l = kit._LAY[lid]
    path = os.path.join(kit.ROOT, l["blockdata_filepath"])
    b = bytearray(open(path, "rb").read())
    w = l["width"]
    struct.pack_into("<H", b, (p[1] * w + p[0]) * 2, cave.rawc(cave.LADDER, 0))
    open(path, "wb").write(bytes(b))
