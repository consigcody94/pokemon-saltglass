SaltglassSubBasin_MapScripts::
	.byte 0

SaltglassSubBasin_EventScript_TrialDone::
	msgbox SaltglassSubBasin_Text_TrialDone, MSGBOX_DEFAULT
	release
	end

SaltglassSubBasin_Text_TrialDone:
	.string "The other doors have sealed. The\nOrder's trial is over.$"

SaltglassSubBasin_EventScript_DoorFurnace::
	lock
	goto_if_set FLAG_SUB_TRIAL_DONE, SaltglassSubBasin_EventScript_TrialDone
	msgbox SaltglassSubBasin_EventScript_DoorFurnace_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SaltglassSubBasin_EventScript_DoorFurnace_Bye
	setvar VAR_SG_TRIAL, 1
	setflag FLAG_SUB_TRIAL_DONE
	msgbox SaltglassSubBasin_Text_Chosen, MSGBOX_DEFAULT
SaltglassSubBasin_EventScript_DoorFurnace_Bye::
	release
	end

SaltglassSubBasin_EventScript_DoorFurnace_Text:
	.string "The FURNACE DOOR breathes like a\nbellows. Heat waits behind it.\pChoose this door? The other two will\nseal for good.$"

SaltglassSubBasin_EventScript_DoorSteam::
	lock
	goto_if_set FLAG_SUB_TRIAL_DONE, SaltglassSubBasin_EventScript_TrialDone
	msgbox SaltglassSubBasin_EventScript_DoorSteam_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SaltglassSubBasin_EventScript_DoorSteam_Bye
	setvar VAR_SG_TRIAL, 2
	setflag FLAG_SUB_TRIAL_DONE
	msgbox SaltglassSubBasin_Text_Chosen, MSGBOX_DEFAULT
SaltglassSubBasin_EventScript_DoorSteam_Bye::
	release
	end

SaltglassSubBasin_EventScript_DoorSteam_Text:
	.string "The STEAM DOOR hisses. Water and\nfire are arguing on the other side.\pChoose this door? The other two will\nseal for good.$"

SaltglassSubBasin_EventScript_DoorBedrock::
	lock
	goto_if_set FLAG_SUB_TRIAL_DONE, SaltglassSubBasin_EventScript_TrialDone
	msgbox SaltglassSubBasin_EventScript_DoorBedrock_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SaltglassSubBasin_EventScript_DoorBedrock_Bye
	setvar VAR_SG_TRIAL, 3
	setflag FLAG_SUB_TRIAL_DONE
	msgbox SaltglassSubBasin_Text_Chosen, MSGBOX_DEFAULT
SaltglassSubBasin_EventScript_DoorBedrock_Bye::
	release
	end

SaltglassSubBasin_EventScript_DoorBedrock_Text:
	.string "The BEDROCK DOOR does not move.\nSomething under it is very old.\pChoose this door? The other two will\nseal for good.$"

SaltglassSubBasin_Text_Chosen:
	.string "The chosen door swings open. Behind\nyou, two doors grind shut.\pA voice in the dark: A door opened\ndoes not open twice.$"

SaltglassSubBasin_EventScript_ValveA::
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

SaltglassSubBasin_Text_ValveA:
	.string "The INTAKE VALVE groans open. Brine\nrushes into the cooling channels.$"

SaltglassSubBasin_Text_WrongOrder:
	.string "The EXHAUST VALVE won't turn. The\ngauge says the intake is still shut.$"

SaltglassSubBasin_Text_NeedTrial:
	.string "Three doors stand between you and\nthe valves. The Order wants a choice.$"

SaltglassSubBasin_Text_Vented:
	.string "The EXHAUST VALVE spins free. The\nwhole basin exhales.\pFar above, the grid holds. The\nhospitals keep their lights.$"

SaltglassSubBasin_Text_Done:
	.string "The core is vented. The basin is\nquiet.$"

SaltglassSubBasin_Text_TareqWait:
	.string "TAREQ: Intake first, then exhaust.\nGet it backwards and it all blows.$"

SaltglassSubBasin_Text_Reconcile:
	.string "TAREQ: You did it. The lights are\non in MARLMILLS. JUSTIN's ward too.\pI picked the wrong side for a long\ntime. Thanks for not giving up on me.\pThe Order kept one ball in the safe.\nOne catch. No second chances.\pTake it. Or keep it empty. For once,\nthat choice belongs to you.$"

SaltglassSubBasin_Text_HoldBall:
	.string "TAREQ: Your bag is full. I can hold\nonto it until you make room.$"

SaltglassSubBasin_Text_Farewell:
	.string "VICTORY ROAD is open now. Go beat\nLLOYD. I'll be watching.$"


SaltglassSubBasin_EventScript_FieldSupply::
	finditem ITEM_FULL_RESTORE
	end
