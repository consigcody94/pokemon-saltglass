OsterraSeaEast_MapScripts::
	.byte 0

OsterraSeaEast_EventScript_Captain::
	msgbox OsterraSeaEast_Text_Captain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaEast_EventScript_Stay
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_TALCLOCK, 20, 28
	waitstate
	end

OsterraSeaEast_EventScript_Stay::
	release
	end

OsterraSeaEast_Text_Captain:
	.string "CAPTAIN: Back to TALCLOCK?$"

OsterraSeaEast_EventScript_gale::
	msgbox OsterraSeaEast_EventScript_gale_Text, MSGBOX_NPC
	end

OsterraSeaEast_EventScript_gale_Text:
	.string "GALE SPIRE\nA green dragon circles the spire\pA green dragon circles the spire\nwhen storms come in.$"

OsterraSeaEast_EventScript_lantern::
	msgbox OsterraSeaEast_EventScript_lantern_Text, MSGBOX_NPC
	end

OsterraSeaEast_EventScript_lantern_Text:
	.string "LANTERN CAYS\nDreams drift over these cays.\pDreams drift over these cays.\nSailors swear by it.$"

OsterraSeaEast_EventScript_Stone_sky::
	lock
	goto_if_unset FLAG_CLUE_SKY, OsterraSeaEast_EventScript_Stone_sky_Sealed
	msgbox OsterraSeaEast_EventScript_Stone_sky_Text_Open, MSGBOX_DEFAULT
OsterraSeaEast_EventScript_Stone_sky_Pick::
	dynmultipush ChoosingHall_LegName_LUGIA, 6
	dynmultipush ChoosingHall_LegName_HO_OH, 7
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, OsterraSeaEast_EventScript_Stone_sky_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 6, OsterraSeaEast_EventScript_Stone_sky_Try_LUGIA
	goto_if_eq VAR_TEMP_0, 7, OsterraSeaEast_EventScript_Stone_sky_Try_HO_OH
	goto OsterraSeaEast_EventScript_Stone_sky_Done

OsterraSeaEast_EventScript_Stone_sky_Try_LUGIA::
	setvar VAR_0x8004, SPECIES_LUGIA
	goto_if_set FLAG_LEG_LUGIA, OsterraSeaEast_EventScript_Stone_sky_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, OsterraSeaEast_EventScript_Stone_sky_Need_6
	msgbox ChoosingHall_Text_Enter_LUGIA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaEast_EventScript_Stone_sky_Pick
	closemessage
	warp MAP_SANCTUM_LUGIA, 0
	waitstate
	end

OsterraSeaEast_EventScript_Stone_sky_Try_HO_OH::
	setvar VAR_0x8004, SPECIES_HO_OH
	goto_if_set FLAG_LEG_HO_OH, OsterraSeaEast_EventScript_Stone_sky_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, OsterraSeaEast_EventScript_Stone_sky_Need_6
	msgbox ChoosingHall_Text_Enter_HO_OH, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaEast_EventScript_Stone_sky_Pick
	closemessage
	warp MAP_SANCTUM_HO_OH, 0
	waitstate
	end

OsterraSeaEast_EventScript_Stone_sky_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, OsterraSeaEast_EventScript_Stone_sky_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto OsterraSeaEast_EventScript_Stone_sky_Pick

OsterraSeaEast_EventScript_Stone_sky_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto OsterraSeaEast_EventScript_Stone_sky_Pick

OsterraSeaEast_EventScript_Stone_sky_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto OsterraSeaEast_EventScript_Stone_sky_Pick

OsterraSeaEast_EventScript_Stone_sky_Sealed::
	msgbox OsterraSeaEast_EventScript_Stone_sky_Text_Sealed, MSGBOX_DEFAULT
OsterraSeaEast_EventScript_Stone_sky_Done::
	release
	end

OsterraSeaEast_EventScript_Stone_sky_Need_6::
	msgbox ChoosingHall_Text_Need_6, MSGBOX_DEFAULT
	goto OsterraSeaEast_EventScript_Stone_sky_Pick

OsterraSeaEast_EventScript_Stone_sky_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

OsterraSeaEast_EventScript_Stone_sky_Text_Open:
	.string "The stone remembers the Sky\nand Steam. It hums, and a way\nopens beneath it.$"

OsterraSeaEast_EventScript_Stone_dream::
	lock
	goto_if_unset FLAG_CLUE_DREAM, OsterraSeaEast_EventScript_Stone_dream_Sealed
	msgbox OsterraSeaEast_EventScript_Stone_dream_Text_Open, MSGBOX_DEFAULT
OsterraSeaEast_EventScript_Stone_dream_Pick::
	dynmultipush ChoosingHall_LegName_LATIAS, 15
	dynmultipush ChoosingHall_LegName_LATIOS, 16
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, OsterraSeaEast_EventScript_Stone_dream_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 15, OsterraSeaEast_EventScript_Stone_dream_Try_LATIAS
	goto_if_eq VAR_TEMP_0, 16, OsterraSeaEast_EventScript_Stone_dream_Try_LATIOS
	goto OsterraSeaEast_EventScript_Stone_dream_Done

OsterraSeaEast_EventScript_Stone_dream_Try_LATIAS::
	setvar VAR_0x8004, SPECIES_LATIAS
	goto_if_set FLAG_LEG_LATIAS, OsterraSeaEast_EventScript_Stone_dream_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, OsterraSeaEast_EventScript_Stone_dream_Need_5
	msgbox ChoosingHall_Text_Enter_LATIAS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaEast_EventScript_Stone_dream_Pick
	closemessage
	warp MAP_SANCTUM_LATIAS, 0
	waitstate
	end

OsterraSeaEast_EventScript_Stone_dream_Try_LATIOS::
	setvar VAR_0x8004, SPECIES_LATIOS
	goto_if_set FLAG_LEG_LATIOS, OsterraSeaEast_EventScript_Stone_dream_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, OsterraSeaEast_EventScript_Stone_dream_Need_5
	msgbox ChoosingHall_Text_Enter_LATIOS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaEast_EventScript_Stone_dream_Pick
	closemessage
	warp MAP_SANCTUM_LATIOS, 0
	waitstate
	end

OsterraSeaEast_EventScript_Stone_dream_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, OsterraSeaEast_EventScript_Stone_dream_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto OsterraSeaEast_EventScript_Stone_dream_Pick

OsterraSeaEast_EventScript_Stone_dream_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto OsterraSeaEast_EventScript_Stone_dream_Pick

OsterraSeaEast_EventScript_Stone_dream_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto OsterraSeaEast_EventScript_Stone_dream_Pick

OsterraSeaEast_EventScript_Stone_dream_Sealed::
	msgbox OsterraSeaEast_EventScript_Stone_dream_Text_Sealed, MSGBOX_DEFAULT
OsterraSeaEast_EventScript_Stone_dream_Done::
	release
	end

OsterraSeaEast_EventScript_Stone_dream_Need_5::
	msgbox ChoosingHall_Text_Need_5, MSGBOX_DEFAULT
	goto OsterraSeaEast_EventScript_Stone_dream_Pick

OsterraSeaEast_EventScript_Stone_dream_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

OsterraSeaEast_EventScript_Stone_dream_Text_Open:
	.string "The stone remembers the Dream\nPair. It hums, and a way opens\nbeneath it.$"


OsterraSeaEast_EventScript_FieldSupply::
	finditem ITEM_ULTRA_BALL
	end
