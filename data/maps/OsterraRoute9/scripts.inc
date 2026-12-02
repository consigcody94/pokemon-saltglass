OsterraRoute9_MapScripts::
	.byte 0

OsterraRoute9_EventScript_Hiker::
	msgbox OsterraRoute9_EventScript_Hiker_Text, MSGBOX_NPC
	end

OsterraRoute9_EventScript_Hiker_Text:
	.string "The basin looks different from up\nhere. Like a wound healing badly.$"

OsterraRoute9_EventScript_Stone_sunmoon::
	lock
	goto_if_unset FLAG_CLUE_SUNMOON, OsterraRoute9_EventScript_Stone_sunmoon_Sealed
	msgbox OsterraRoute9_EventScript_Stone_sunmoon_Text_Open, MSGBOX_DEFAULT
OsterraRoute9_EventScript_Stone_sunmoon_Pick::
	dynmultipush ChoosingHall_LegName_COSMOG, 44
	dynmultipush ChoosingHall_LegName_SOLGALEO, 45
	dynmultipush ChoosingHall_LegName_LUNALA, 46
	dynmultipush ChoosingHall_LegName_NECROZMA, 47
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, OsterraRoute9_EventScript_Stone_sunmoon_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 44, OsterraRoute9_EventScript_Stone_sunmoon_Try_COSMOG
	goto_if_eq VAR_TEMP_0, 45, OsterraRoute9_EventScript_Stone_sunmoon_Try_SOLGALEO
	goto_if_eq VAR_TEMP_0, 46, OsterraRoute9_EventScript_Stone_sunmoon_Try_LUNALA
	goto_if_eq VAR_TEMP_0, 47, OsterraRoute9_EventScript_Stone_sunmoon_Try_NECROZMA
	goto OsterraRoute9_EventScript_Stone_sunmoon_Done

OsterraRoute9_EventScript_Stone_sunmoon_Try_COSMOG::
	setvar VAR_0x8004, SPECIES_COSMOG
	goto_if_set FLAG_LEG_COSMOG, OsterraRoute9_EventScript_Stone_sunmoon_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, OsterraRoute9_EventScript_Stone_sunmoon_Need_6
	msgbox ChoosingHall_Text_Enter_COSMOG, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute9_EventScript_Stone_sunmoon_Pick
	closemessage
	warp MAP_SANCTUM_COSMOG, 0
	waitstate
	end

OsterraRoute9_EventScript_Stone_sunmoon_Try_SOLGALEO::
	setvar VAR_0x8004, SPECIES_SOLGALEO
	goto_if_set FLAG_LEG_SOLGALEO, OsterraRoute9_EventScript_Stone_sunmoon_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, OsterraRoute9_EventScript_Stone_sunmoon_Need_6
	msgbox ChoosingHall_Text_Enter_SOLGALEO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute9_EventScript_Stone_sunmoon_Pick
	closemessage
	warp MAP_SANCTUM_SOLGALEO, 0
	waitstate
	end

OsterraRoute9_EventScript_Stone_sunmoon_Try_LUNALA::
	setvar VAR_0x8004, SPECIES_LUNALA
	goto_if_set FLAG_LEG_LUNALA, OsterraRoute9_EventScript_Stone_sunmoon_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, OsterraRoute9_EventScript_Stone_sunmoon_Need_6
	msgbox ChoosingHall_Text_Enter_LUNALA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute9_EventScript_Stone_sunmoon_Pick
	closemessage
	warp MAP_SANCTUM_LUNALA, 0
	waitstate
	end

OsterraRoute9_EventScript_Stone_sunmoon_Try_NECROZMA::
	setvar VAR_0x8004, SPECIES_NECROZMA
	goto_if_set FLAG_LEG_NECROZMA, OsterraRoute9_EventScript_Stone_sunmoon_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, OsterraRoute9_EventScript_Stone_sunmoon_Need_8
	msgbox ChoosingHall_Text_Enter_NECROZMA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute9_EventScript_Stone_sunmoon_Pick
	closemessage
	warp MAP_SANCTUM_NECROZMA, 0
	waitstate
	end

OsterraRoute9_EventScript_Stone_sunmoon_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, OsterraRoute9_EventScript_Stone_sunmoon_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto OsterraRoute9_EventScript_Stone_sunmoon_Pick

OsterraRoute9_EventScript_Stone_sunmoon_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto OsterraRoute9_EventScript_Stone_sunmoon_Pick

OsterraRoute9_EventScript_Stone_sunmoon_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto OsterraRoute9_EventScript_Stone_sunmoon_Pick

OsterraRoute9_EventScript_Stone_sunmoon_Sealed::
	msgbox OsterraRoute9_EventScript_Stone_sunmoon_Text_Sealed, MSGBOX_DEFAULT
OsterraRoute9_EventScript_Stone_sunmoon_Done::
	release
	end

OsterraRoute9_EventScript_Stone_sunmoon_Need_6::
	msgbox ChoosingHall_Text_Need_6, MSGBOX_DEFAULT
	goto OsterraRoute9_EventScript_Stone_sunmoon_Pick

OsterraRoute9_EventScript_Stone_sunmoon_Need_8::
	msgbox ChoosingHall_Text_Need_8, MSGBOX_DEFAULT
	goto OsterraRoute9_EventScript_Stone_sunmoon_Pick

OsterraRoute9_EventScript_Stone_sunmoon_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

OsterraRoute9_EventScript_Stone_sunmoon_Text_Open:
	.string "The stone remembers the Sun\nand Moon. It hums, and a way\nopens beneath it.$"

OsterraRoute9_EventScript_Wild0::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute9_EventScript_WildNoMon
	playmoncry SPECIES_SNOVER, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_SNOVER, 51
	dowildbattle
	setflag FLAG_TEMP_1A
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute9_EventScript_Wild1::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute9_EventScript_WildNoMon
	playmoncry SPECIES_SNORUNT, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_SNORUNT, 51
	dowildbattle
	setflag FLAG_TEMP_1B
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute9_EventScript_Wild2::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute9_EventScript_WildNoMon
	playmoncry SPECIES_CUBCHOO, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_CUBCHOO, 51
	dowildbattle
	setflag FLAG_TEMP_1C
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute9_EventScript_Wild3::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute9_EventScript_WildNoMon
	playmoncry SPECIES_SWINUB, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_SWINUB, 52
	dowildbattle
	setflag FLAG_TEMP_1D
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute9_EventScript_WildNoMon::
	msgbox OsterraRoute9_Text_WildNoMon, MSGBOX_DEFAULT
	release
	end

OsterraRoute9_Text_WildNoMon:
	.string "It looks wild. Too dangerous to go\nnear it without a POKeMON.$"


OsterraRoute9_EventScript_FieldSupply::
	finditem ITEM_MAX_REPEL
	end
