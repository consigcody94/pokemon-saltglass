OsterraSeaSouth_MapScripts::
	.byte 0

OsterraSeaSouth_EventScript_Captain::
	msgbox OsterraSeaSouth_Text_Captain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaSouth_EventScript_Stay
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_TALCLOCK, 20, 28
	waitstate
	end

OsterraSeaSouth_EventScript_Stay::
	release
	end

OsterraSeaSouth_Text_Captain:
	.string "CAPTAIN: Back to TALCLOCK?$"

OsterraSeaSouth_EventScript_titan::
	msgbox OsterraSeaSouth_EventScript_titan_Text, MSGBOX_NPC
	end

OsterraSeaSouth_EventScript_titan_Text:
	.string "TITAN REEF\nSea and stone fought here once.\pSea and stone fought here once.\nThe reef is what was left.$"

OsterraSeaSouth_EventScript_annex::
	msgbox OsterraSeaSouth_EventScript_annex_Text, MSGBOX_NPC
	end

OsterraSeaSouth_EventScript_annex_Text:
	.string "SUNKEN ANNEX 9\nThe Trust built a lab out here.\pThe Trust built a lab out here.\nThe sea took it back.$"

OsterraSeaSouth_EventScript_Stone_origin::
	lock
	goto_if_unset FLAG_CLUE_ORIGIN, OsterraSeaSouth_EventScript_Stone_origin_Sealed
	msgbox OsterraSeaSouth_EventScript_Stone_origin_Text_Open, MSGBOX_DEFAULT
OsterraSeaSouth_EventScript_Stone_origin_Pick::
	dynmultipush ChoosingHall_LegName_MEWTWO, 8
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, OsterraSeaSouth_EventScript_Stone_origin_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 8, OsterraSeaSouth_EventScript_Stone_origin_Try_MEWTWO
	goto OsterraSeaSouth_EventScript_Stone_origin_Done

OsterraSeaSouth_EventScript_Stone_origin_Try_MEWTWO::
	setvar VAR_0x8004, SPECIES_MEWTWO
	goto_if_set FLAG_LEG_MEWTWO, OsterraSeaSouth_EventScript_Stone_origin_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, OsterraSeaSouth_EventScript_Stone_origin_Need_8
	msgbox ChoosingHall_Text_Enter_MEWTWO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaSouth_EventScript_Stone_origin_Pick
	closemessage
	warp MAP_SANCTUM_MEWTWO, 0
	waitstate
	end

OsterraSeaSouth_EventScript_Stone_origin_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, OsterraSeaSouth_EventScript_Stone_origin_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto OsterraSeaSouth_EventScript_Stone_origin_Pick

OsterraSeaSouth_EventScript_Stone_origin_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto OsterraSeaSouth_EventScript_Stone_origin_Pick

OsterraSeaSouth_EventScript_Stone_origin_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto OsterraSeaSouth_EventScript_Stone_origin_Pick

OsterraSeaSouth_EventScript_Stone_origin_Sealed::
	msgbox OsterraSeaSouth_EventScript_Stone_origin_Text_Sealed, MSGBOX_DEFAULT
OsterraSeaSouth_EventScript_Stone_origin_Done::
	release
	end

OsterraSeaSouth_EventScript_Stone_origin_Need_8::
	msgbox ChoosingHall_Text_Need_8, MSGBOX_DEFAULT
	goto OsterraSeaSouth_EventScript_Stone_origin_Pick

OsterraSeaSouth_EventScript_Stone_origin_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

OsterraSeaSouth_EventScript_Stone_origin_Text_Open:
	.string "The stone remembers the The\nAnnex Project. It hums, and a\nway opens beneath it.$"

OsterraSeaSouth_EventScript_Stone_tide::
	lock
	goto_if_unset FLAG_CLUE_TIDE, OsterraSeaSouth_EventScript_Stone_tide_Sealed
	msgbox OsterraSeaSouth_EventScript_Stone_tide_Text_Open, MSGBOX_DEFAULT
OsterraSeaSouth_EventScript_Stone_tide_Pick::
	dynmultipush ChoosingHall_LegName_KYOGRE, 17
	dynmultipush ChoosingHall_LegName_GROUDON, 18
	dynmultipush ChoosingHall_LegName_RAYQUAZA, 19
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, OsterraSeaSouth_EventScript_Stone_tide_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 17, OsterraSeaSouth_EventScript_Stone_tide_Try_KYOGRE
	goto_if_eq VAR_TEMP_0, 18, OsterraSeaSouth_EventScript_Stone_tide_Try_GROUDON
	goto_if_eq VAR_TEMP_0, 19, OsterraSeaSouth_EventScript_Stone_tide_Try_RAYQUAZA
	goto OsterraSeaSouth_EventScript_Stone_tide_Done

OsterraSeaSouth_EventScript_Stone_tide_Try_KYOGRE::
	setvar VAR_0x8004, SPECIES_KYOGRE
	goto_if_set FLAG_LEG_KYOGRE, OsterraSeaSouth_EventScript_Stone_tide_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, OsterraSeaSouth_EventScript_Stone_tide_Need_7
	msgbox ChoosingHall_Text_Enter_KYOGRE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaSouth_EventScript_Stone_tide_Pick
	closemessage
	warp MAP_SANCTUM_KYOGRE, 0
	waitstate
	end

OsterraSeaSouth_EventScript_Stone_tide_Try_GROUDON::
	setvar VAR_0x8004, SPECIES_GROUDON
	goto_if_set FLAG_LEG_GROUDON, OsterraSeaSouth_EventScript_Stone_tide_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, OsterraSeaSouth_EventScript_Stone_tide_Need_7
	msgbox ChoosingHall_Text_Enter_GROUDON, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaSouth_EventScript_Stone_tide_Pick
	closemessage
	warp MAP_SANCTUM_GROUDON, 0
	waitstate
	end

OsterraSeaSouth_EventScript_Stone_tide_Try_RAYQUAZA::
	setvar VAR_0x8004, SPECIES_RAYQUAZA
	goto_if_set FLAG_LEG_RAYQUAZA, OsterraSeaSouth_EventScript_Stone_tide_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, OsterraSeaSouth_EventScript_Stone_tide_Need_8
	msgbox ChoosingHall_Text_Enter_RAYQUAZA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaSouth_EventScript_Stone_tide_Pick
	closemessage
	warp MAP_SANCTUM_RAYQUAZA, 0
	waitstate
	end

OsterraSeaSouth_EventScript_Stone_tide_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, OsterraSeaSouth_EventScript_Stone_tide_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto OsterraSeaSouth_EventScript_Stone_tide_Pick

OsterraSeaSouth_EventScript_Stone_tide_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto OsterraSeaSouth_EventScript_Stone_tide_Pick

OsterraSeaSouth_EventScript_Stone_tide_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto OsterraSeaSouth_EventScript_Stone_tide_Pick

OsterraSeaSouth_EventScript_Stone_tide_Sealed::
	msgbox OsterraSeaSouth_EventScript_Stone_tide_Text_Sealed, MSGBOX_DEFAULT
OsterraSeaSouth_EventScript_Stone_tide_Done::
	release
	end

OsterraSeaSouth_EventScript_Stone_tide_Need_7::
	msgbox ChoosingHall_Text_Need_7, MSGBOX_DEFAULT
	goto OsterraSeaSouth_EventScript_Stone_tide_Pick

OsterraSeaSouth_EventScript_Stone_tide_Need_8::
	msgbox ChoosingHall_Text_Need_8, MSGBOX_DEFAULT
	goto OsterraSeaSouth_EventScript_Stone_tide_Pick

OsterraSeaSouth_EventScript_Stone_tide_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

OsterraSeaSouth_EventScript_Stone_tide_Text_Open:
	.string "The stone remembers the Tide\nand Bedrock. It hums, and a\nway opens beneath it.$"


OsterraSeaSouth_EventScript_FieldSupply::
	finditem ITEM_MAX_REVIVE
	end
