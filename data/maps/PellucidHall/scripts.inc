PellucidHall_MapScripts::
	.byte 0

PellucidHall_EventScript_Local1::
	msgbox PellucidHall_EventScript_Local1_Text, MSGBOX_NPC
	end

PellucidHall_EventScript_Local1_Text:
	.string "Welcome to the Pellucid Hall.\nOsterra's best wait inside.$"

PellucidHall_EventScript_Local2::
	msgbox PellucidHall_EventScript_Local2_Text, MSGBOX_NPC
	end

PellucidHall_EventScript_Local2_Text:
	.string "The Director himself is the\nChampion. Few know that.$"

PellucidHall_EventScript_Sign::
	msgbox PellucidHall_Text_Sign, MSGBOX_SIGN
	goto_if_set FLAG_UNUSED_0x278, PellucidHall_FieldNote_Done
	msgbox PellucidHall_FieldNote, MSGBOX_SIGN
PellucidHall_FieldNote_Done:
	end

PellucidHall_Text_Sign:
	.string "PELLUCID HALL$"

PellucidHall_EventScript_Stone_time::
	lock
	goto_if_unset FLAG_CLUE_TIME, PellucidHall_EventScript_Stone_time_Sealed
	msgbox PellucidHall_EventScript_Stone_time_Text_Open, MSGBOX_DEFAULT
PellucidHall_EventScript_Stone_time_Pick::
	dynmultipush ChoosingHall_LegName_DIALGA, 23
	dynmultipush ChoosingHall_LegName_PALKIA, 24
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, PellucidHall_EventScript_Stone_time_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 23, PellucidHall_EventScript_Stone_time_Try_DIALGA
	goto_if_eq VAR_TEMP_0, 24, PellucidHall_EventScript_Stone_time_Try_PALKIA
	goto PellucidHall_EventScript_Stone_time_Done

PellucidHall_EventScript_Stone_time_Try_DIALGA::
	setvar VAR_0x8004, SPECIES_DIALGA
	goto_if_set FLAG_LEG_DIALGA, PellucidHall_EventScript_Stone_time_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, PellucidHall_EventScript_Stone_time_Need_8
	msgbox ChoosingHall_Text_Enter_DIALGA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PellucidHall_EventScript_Stone_time_Pick
	closemessage
	warp MAP_SANCTUM_DIALGA, 0
	waitstate
	end

PellucidHall_EventScript_Stone_time_Try_PALKIA::
	setvar VAR_0x8004, SPECIES_PALKIA
	goto_if_set FLAG_LEG_PALKIA, PellucidHall_EventScript_Stone_time_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, PellucidHall_EventScript_Stone_time_Need_8
	msgbox ChoosingHall_Text_Enter_PALKIA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PellucidHall_EventScript_Stone_time_Pick
	closemessage
	warp MAP_SANCTUM_PALKIA, 0
	waitstate
	end

PellucidHall_EventScript_Stone_time_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, PellucidHall_EventScript_Stone_time_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto PellucidHall_EventScript_Stone_time_Pick

PellucidHall_EventScript_Stone_time_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto PellucidHall_EventScript_Stone_time_Pick

PellucidHall_EventScript_Stone_time_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto PellucidHall_EventScript_Stone_time_Pick

PellucidHall_EventScript_Stone_time_Sealed::
	msgbox PellucidHall_EventScript_Stone_time_Text_Sealed, MSGBOX_DEFAULT
PellucidHall_EventScript_Stone_time_Done::
	release
	end

PellucidHall_EventScript_Stone_time_Need_8::
	msgbox ChoosingHall_Text_Need_8, MSGBOX_DEFAULT
	goto PellucidHall_EventScript_Stone_time_Pick

PellucidHall_EventScript_Stone_time_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

PellucidHall_EventScript_Stone_time_Text_Open:
	.string "The stone remembers the Time\nand Space. It hums, and a way\nopens beneath it.$"


PellucidHall_EventScript_FieldSupply::
	finditem ITEM_LUXURY_BALL
	end
PellucidHall_FieldNote:
	.string "League provisioner: one last\nPP Up for the climb. It is in\pthe public cache, not for\nsale.\pStart just outside the Center.\nWalk three steps east. Search\pthe next tile ahead.$"
