VictoryRoad_MapScripts::
	.byte 0

VictoryRoad_EventScript_Guard::
	msgbox VictoryRoad_EventScript_Guard_Text, MSGBOX_NPC
	end

VictoryRoad_EventScript_Guard_Text:
	.string "The core under PYRITEHOLLOW is\nventing. Nobody passes until it's safe.\pOrders are orders.$"

VictoryRoad_EventScript_Hiker::
	msgbox VictoryRoad_EventScript_Hiker_Text, MSGBOX_NPC
	end

VictoryRoad_EventScript_Hiker_Text:
	.string "The basin looks different from up\nhere. Like a wound healing badly.$"

VictoryRoad_EventScript_Stone_truth::
	lock
	goto_if_unset FLAG_CLUE_TRUTH, VictoryRoad_EventScript_Stone_truth_Sealed
	msgbox VictoryRoad_EventScript_Stone_truth_Text_Open, MSGBOX_DEFAULT
VictoryRoad_EventScript_Stone_truth_Pick::
	dynmultipush ChoosingHall_LegName_RESHIRAM, 34
	dynmultipush ChoosingHall_LegName_ZEKROM, 35
	dynmultipush ChoosingHall_LegName_KYUREM, 36
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, VictoryRoad_EventScript_Stone_truth_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 34, VictoryRoad_EventScript_Stone_truth_Try_RESHIRAM
	goto_if_eq VAR_TEMP_0, 35, VictoryRoad_EventScript_Stone_truth_Try_ZEKROM
	goto_if_eq VAR_TEMP_0, 36, VictoryRoad_EventScript_Stone_truth_Try_KYUREM
	goto VictoryRoad_EventScript_Stone_truth_Done

VictoryRoad_EventScript_Stone_truth_Try_RESHIRAM::
	setvar VAR_0x8004, SPECIES_RESHIRAM
	goto_if_set FLAG_LEG_RESHIRAM, VictoryRoad_EventScript_Stone_truth_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, VictoryRoad_EventScript_Stone_truth_Need_7
	msgbox ChoosingHall_Text_Enter_RESHIRAM, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VictoryRoad_EventScript_Stone_truth_Pick
	closemessage
	warp MAP_SANCTUM_RESHIRAM, 0
	waitstate
	end

VictoryRoad_EventScript_Stone_truth_Try_ZEKROM::
	setvar VAR_0x8004, SPECIES_ZEKROM
	goto_if_set FLAG_LEG_ZEKROM, VictoryRoad_EventScript_Stone_truth_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, VictoryRoad_EventScript_Stone_truth_Need_7
	msgbox ChoosingHall_Text_Enter_ZEKROM, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VictoryRoad_EventScript_Stone_truth_Pick
	closemessage
	warp MAP_SANCTUM_ZEKROM, 0
	waitstate
	end

VictoryRoad_EventScript_Stone_truth_Try_KYUREM::
	setvar VAR_0x8004, SPECIES_KYUREM
	goto_if_set FLAG_LEG_KYUREM, VictoryRoad_EventScript_Stone_truth_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, VictoryRoad_EventScript_Stone_truth_Need_7
	msgbox ChoosingHall_Text_Enter_KYUREM, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VictoryRoad_EventScript_Stone_truth_Pick
	closemessage
	warp MAP_SANCTUM_KYUREM, 0
	waitstate
	end

VictoryRoad_EventScript_Stone_truth_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, VictoryRoad_EventScript_Stone_truth_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto VictoryRoad_EventScript_Stone_truth_Pick

VictoryRoad_EventScript_Stone_truth_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto VictoryRoad_EventScript_Stone_truth_Pick

VictoryRoad_EventScript_Stone_truth_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto VictoryRoad_EventScript_Stone_truth_Pick

VictoryRoad_EventScript_Stone_truth_Sealed::
	msgbox VictoryRoad_EventScript_Stone_truth_Text_Sealed, MSGBOX_DEFAULT
VictoryRoad_EventScript_Stone_truth_Done::
	release
	end

VictoryRoad_EventScript_Stone_truth_Need_7::
	msgbox ChoosingHall_Text_Need_7, MSGBOX_DEFAULT
	goto VictoryRoad_EventScript_Stone_truth_Pick

VictoryRoad_EventScript_Stone_truth_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

VictoryRoad_EventScript_Stone_truth_Text_Open:
	.string "The stone remembers the Truth\nand Ideals. It hums, and a way\nopens beneath it.$"

VictoryRoad_EventScript_Wild0::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, VictoryRoad_EventScript_WildNoMon
	playmoncry SPECIES_MACHOKE, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_MACHOKE, 65
	dowildbattle
	setflag FLAG_TEMP_1A
	removeobject VAR_LAST_TALKED
	release
	end

VictoryRoad_EventScript_Wild1::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, VictoryRoad_EventScript_WildNoMon
	playmoncry SPECIES_GRAVELER, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_GRAVELER, 65
	dowildbattle
	setflag FLAG_TEMP_1B
	removeobject VAR_LAST_TALKED
	release
	end

VictoryRoad_EventScript_Wild2::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, VictoryRoad_EventScript_WildNoMon
	playmoncry SPECIES_ONIX, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_ONIX, 65
	dowildbattle
	setflag FLAG_TEMP_1C
	removeobject VAR_LAST_TALKED
	release
	end

VictoryRoad_EventScript_Wild3::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, VictoryRoad_EventScript_WildNoMon
	playmoncry SPECIES_LAIRON, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_LAIRON, 66
	dowildbattle
	setflag FLAG_TEMP_1D
	removeobject VAR_LAST_TALKED
	release
	end

VictoryRoad_EventScript_WildNoMon::
	msgbox VictoryRoad_Text_WildNoMon, MSGBOX_DEFAULT
	release
	end

VictoryRoad_Text_WildNoMon:
	.string "It looks wild. Too dangerous to go\nnear it without a POKeMON.$"


VictoryRoad_EventScript_FieldSupply::
	finditem ITEM_MAX_REVIVE
	end
