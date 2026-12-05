Drossmouth_MapScripts::
	.byte 0

Drossmouth_EventScript_Local1::
	msgbox Drossmouth_EventScript_Local1_Text, MSGBOX_NPC
	end

Drossmouth_EventScript_Local1_Text:
	.string "Pick a door, traveler. Only one.$"

Drossmouth_EventScript_Local2::
	msgbox Drossmouth_EventScript_Local2_Text, MSGBOX_NPC
	end

Drossmouth_EventScript_Local2_Text:
	.string "The Order of the One Door does not\nshout. It waits.$"

Drossmouth_EventScript_Sign::
	msgbox Drossmouth_Text_Sign, MSGBOX_SIGN
	goto_if_set FLAG_UNUSED_0x279, Drossmouth_FieldNote_Done
	msgbox Drossmouth_FieldNote, MSGBOX_SIGN
Drossmouth_FieldNote_Done:
	end

Drossmouth_Text_Sign:
	.string "DROSSMOUTH$"

Drossmouth_EventScript_BARRETT::
	trainerbattle_single TRAINER_OST_BARRETT, Drossmouth_Text_BARRETTIntro, Drossmouth_Text_BARRETTDefeat
	msgbox Drossmouth_Text_BARRETTPost, MSGBOX_AUTOCLOSE
	end

Drossmouth_Text_BARRETTIntro:
	.string "BARRETT: You came to the door and\nwould not choose. Then fight.$"

Drossmouth_Text_BARRETTDefeat:
	.string "The door stays open for you.$"

Drossmouth_Text_BARRETTPost:
	.string "High Chooser MAUREEN waits in\nthe chapel. Go and choose.$"

Drossmouth_EventScript_VINCE::
	trainerbattle_single TRAINER_OST_VINCE, Drossmouth_Text_VINCEIntro, Drossmouth_Text_VINCEDefeat
	msgbox Drossmouth_Text_VINCEPost, MSGBOX_AUTOCLOSE
	end

Drossmouth_Text_VINCEIntro:
	.string "VINCE: You came to the door and\nwould not choose. Then fight.$"

Drossmouth_Text_VINCEDefeat:
	.string "The door stays open for you.$"

Drossmouth_Text_VINCEPost:
	.string "High Chooser MAUREEN waits in\nthe chapel. Go and choose.$"

Drossmouth_EventScript_Keeper_tide::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, Drossmouth_EventScript_Keeper_tide_NotYet
	msgbox Drossmouth_EventScript_Keeper_tide_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE1_TIDE
	release
	end

Drossmouth_EventScript_Keeper_tide_NotYet::
	msgbox Drossmouth_EventScript_Keeper_tide_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Drossmouth_EventScript_Keeper_tide_Text_Tell:
	.string "ACOLYTE SANCHE: The Tide and\nBedrock? I only know half of\nit. Find DIVER NAIM in\pTALCLOCK and say I sent you.$"

Drossmouth_EventScript_Keeper_tide_Text_NotYet:
	.string "ACOLYTE SANCHE: You want to\nhear about the Tide and\nBedrock? Not yet. Come back\pwhen you carry 7 badges.$"

Drossmouth_EventScript_Keeper_time::
	lock
	faceplayer
	goto_if_unset FLAG_CLUE1_TIME, Drossmouth_EventScript_Keeper_time_Stranger
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Drossmouth_EventScript_Keeper_time_NotYet
	msgbox Drossmouth_EventScript_Keeper_time_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_TIME
	release
	end

Drossmouth_EventScript_Keeper_time_NotYet::
	msgbox Drossmouth_EventScript_Keeper_time_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Drossmouth_EventScript_Keeper_time_Stranger::
	msgbox Drossmouth_EventScript_Keeper_time_Text_Stranger, MSGBOX_DEFAULT
	release
	end

Drossmouth_EventScript_Keeper_time_Text_Stranger:
	.string "CHOOSER IRWIN: I don't talk\nabout that to strangers. Who\nsent you?$"

Drossmouth_EventScript_Keeper_time_Text_Tell:
	.string "CHOOSER IRWIN: Time and space\nhold the basin together under\nPELLUCID HALL. The stone is\pwest of the avenue. I told you\nnothing.$"

Drossmouth_EventScript_Keeper_time_Text_NotYet:
	.string "CHOOSER IRWIN: You want to\nhear about the Time and Space?\nNot yet. Come back when you\pcarry 8 badges.$"

Drossmouth_EventScript_Stone_door::
	lock
	goto_if_unset FLAG_CLUE_DOOR, Drossmouth_EventScript_Stone_door_Sealed
	msgbox Drossmouth_EventScript_Stone_door_Text_Open, MSGBOX_DEFAULT
Drossmouth_EventScript_Stone_door_Pick::
	dynmultipush ChoosingHall_LegName_GIRATINA, 25
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Drossmouth_EventScript_Stone_door_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 25, Drossmouth_EventScript_Stone_door_Try_GIRATINA
	goto Drossmouth_EventScript_Stone_door_Done

Drossmouth_EventScript_Stone_door_Try_GIRATINA::
	setvar VAR_0x8004, SPECIES_GIRATINA
	goto_if_set FLAG_LEG_GIRATINA, Drossmouth_EventScript_Stone_door_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Drossmouth_EventScript_Stone_door_Need_8
	msgbox ChoosingHall_Text_Enter_GIRATINA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Drossmouth_EventScript_Stone_door_Pick
	closemessage
	warp MAP_SANCTUM_GIRATINA, 0
	waitstate
	end

Drossmouth_EventScript_Stone_door_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, Drossmouth_EventScript_Stone_door_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto Drossmouth_EventScript_Stone_door_Pick

Drossmouth_EventScript_Stone_door_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto Drossmouth_EventScript_Stone_door_Pick

Drossmouth_EventScript_Stone_door_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto Drossmouth_EventScript_Stone_door_Pick

Drossmouth_EventScript_Stone_door_Sealed::
	msgbox Drossmouth_EventScript_Stone_door_Text_Sealed, MSGBOX_DEFAULT
Drossmouth_EventScript_Stone_door_Done::
	release
	end

Drossmouth_EventScript_Stone_door_Need_8::
	msgbox ChoosingHall_Text_Need_8, MSGBOX_DEFAULT
	goto Drossmouth_EventScript_Stone_door_Pick

Drossmouth_EventScript_Stone_door_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

Drossmouth_EventScript_Stone_door_Text_Open:
	.string "The stone remembers the The\nThing Behind the Door. It\nhums, and a way opens beneath\pit.$"

Drossmouth_EventScript_Stone_terapagos::
	lock
	goto_if_unset FLAG_CLUE_TERAPAGOS, Drossmouth_EventScript_Stone_terapagos_Sealed
	msgbox Drossmouth_EventScript_Stone_terapagos_Text_Open, MSGBOX_DEFAULT
Drossmouth_EventScript_Stone_terapagos_Pick::
	dynmultipush ChoosingHall_LegName_TERAPAGOS, 77
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Drossmouth_EventScript_Stone_terapagos_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 77, Drossmouth_EventScript_Stone_terapagos_Try_TERAPAGOS
	goto Drossmouth_EventScript_Stone_terapagos_Done

Drossmouth_EventScript_Stone_terapagos_Try_TERAPAGOS::
	setvar VAR_0x8004, SPECIES_TERAPAGOS
	goto_if_set FLAG_LEG_TERAPAGOS, Drossmouth_EventScript_Stone_terapagos_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Drossmouth_EventScript_Stone_terapagos_Need_8
	msgbox ChoosingHall_Text_Enter_TERAPAGOS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Drossmouth_EventScript_Stone_terapagos_Pick
	closemessage
	warp MAP_SANCTUM_TERAPAGOS, 0
	waitstate
	end

Drossmouth_EventScript_Stone_terapagos_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, Drossmouth_EventScript_Stone_terapagos_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto Drossmouth_EventScript_Stone_terapagos_Pick

Drossmouth_EventScript_Stone_terapagos_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto Drossmouth_EventScript_Stone_terapagos_Pick

Drossmouth_EventScript_Stone_terapagos_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto Drossmouth_EventScript_Stone_terapagos_Pick

Drossmouth_EventScript_Stone_terapagos_Sealed::
	msgbox Drossmouth_EventScript_Stone_terapagos_Text_Sealed, MSGBOX_DEFAULT
Drossmouth_EventScript_Stone_terapagos_Done::
	release
	end

Drossmouth_EventScript_Stone_terapagos_Need_8::
	msgbox ChoosingHall_Text_Need_8, MSGBOX_DEFAULT
	goto Drossmouth_EventScript_Stone_terapagos_Pick

Drossmouth_EventScript_Stone_terapagos_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

Drossmouth_EventScript_Stone_terapagos_Text_Open:
	.string "The stone remembers the The\nStellar Shell. It hums, and a\nway opens beneath it.$"


Drossmouth_EventScript_FieldSupply::
	finditem ITEM_DUSK_BALL
	end
Drossmouth_FieldNote:
	.string "Grave tender's note: the tag\nis for a living traveler.\pLeave the offerings alone.\pStart just outside the Mart.\nWalk three steps south. Search\pthe next tile ahead.$"
