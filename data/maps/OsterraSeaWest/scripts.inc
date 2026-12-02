OsterraSeaWest_MapScripts::
	.byte 0

OsterraSeaWest_EventScript_Captain::
	msgbox OsterraSeaWest_Text_Captain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stay
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_TALCLOCK, 20, 28
	waitstate
	end

OsterraSeaWest_EventScript_Stay::
	release
	end

OsterraSeaWest_Text_Captain:
	.string "CAPTAIN: Back to TALCLOCK?$"

OsterraSeaWest_EventScript_frost::
	msgbox OsterraSeaWest_EventScript_frost_Text, MSGBOX_NPC
	end

OsterraSeaWest_EventScript_frost_Text:
	.string "FROST SKERRIES\nIce legends sleep under the skerries.\pIce legends sleep under the skerries.\nThe Registry keeps their names.$"

OsterraSeaWest_EventScript_ember::
	msgbox OsterraSeaWest_EventScript_ember_Text, MSGBOX_NPC
	end

OsterraSeaWest_EventScript_ember_Text:
	.string "EMBER ATOLL\nThe cranes and the rift beasts nest\pThe cranes and the rift beasts nest\nwhere the atoll steams.$"

OsterraSeaWest_EventScript_brine::
	msgbox OsterraSeaWest_EventScript_brine_Text, MSGBOX_NPC
	end

OsterraSeaWest_EventScript_brine_Text:
	.string "BRINE ISLES\nFour guardians, four vents. The\pFour guardians, four vents. The\nTapus watch these isles.$"

OsterraSeaWest_EventScript_Stone_cranes::
	lock
	goto_if_unset FLAG_CLUE_CRANES, OsterraSeaWest_EventScript_Stone_cranes_Sealed
	msgbox OsterraSeaWest_EventScript_Stone_cranes_Text_Open, MSGBOX_DEFAULT
OsterraSeaWest_EventScript_Stone_cranes_Pick::
	dynmultipush ChoosingHall_LegName_ARTICUNO, 0
	dynmultipush ChoosingHall_LegName_ZAPDOS, 1
	dynmultipush ChoosingHall_LegName_MOLTRES, 2
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, OsterraSeaWest_EventScript_Stone_cranes_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 0, OsterraSeaWest_EventScript_Stone_cranes_Try_ARTICUNO
	goto_if_eq VAR_TEMP_0, 1, OsterraSeaWest_EventScript_Stone_cranes_Try_ZAPDOS
	goto_if_eq VAR_TEMP_0, 2, OsterraSeaWest_EventScript_Stone_cranes_Try_MOLTRES
	goto OsterraSeaWest_EventScript_Stone_cranes_Done

OsterraSeaWest_EventScript_Stone_cranes_Try_ARTICUNO::
	setvar VAR_0x8004, SPECIES_ARTICUNO
	goto_if_set FLAG_LEG_ARTICUNO, OsterraSeaWest_EventScript_Stone_cranes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, OsterraSeaWest_EventScript_Stone_cranes_Need_3
	msgbox ChoosingHall_Text_Enter_ARTICUNO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_cranes_Pick
	closemessage
	warp MAP_SANCTUM_ARTICUNO, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_cranes_Try_ZAPDOS::
	setvar VAR_0x8004, SPECIES_ZAPDOS
	goto_if_set FLAG_LEG_ZAPDOS, OsterraSeaWest_EventScript_Stone_cranes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, OsterraSeaWest_EventScript_Stone_cranes_Need_3
	msgbox ChoosingHall_Text_Enter_ZAPDOS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_cranes_Pick
	closemessage
	warp MAP_SANCTUM_ZAPDOS, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_cranes_Try_MOLTRES::
	setvar VAR_0x8004, SPECIES_MOLTRES
	goto_if_set FLAG_LEG_MOLTRES, OsterraSeaWest_EventScript_Stone_cranes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, OsterraSeaWest_EventScript_Stone_cranes_Need_3
	msgbox ChoosingHall_Text_Enter_MOLTRES, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_cranes_Pick
	closemessage
	warp MAP_SANCTUM_MOLTRES, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_cranes_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, OsterraSeaWest_EventScript_Stone_cranes_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto OsterraSeaWest_EventScript_Stone_cranes_Pick

OsterraSeaWest_EventScript_Stone_cranes_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto OsterraSeaWest_EventScript_Stone_cranes_Pick

OsterraSeaWest_EventScript_Stone_cranes_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto OsterraSeaWest_EventScript_Stone_cranes_Pick

OsterraSeaWest_EventScript_Stone_cranes_Sealed::
	msgbox OsterraSeaWest_EventScript_Stone_cranes_Text_Sealed, MSGBOX_DEFAULT
OsterraSeaWest_EventScript_Stone_cranes_Done::
	release
	end

OsterraSeaWest_EventScript_Stone_cranes_Need_3::
	msgbox ChoosingHall_Text_Need_3, MSGBOX_DEFAULT
	goto OsterraSeaWest_EventScript_Stone_cranes_Pick

OsterraSeaWest_EventScript_Stone_cranes_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

OsterraSeaWest_EventScript_Stone_cranes_Text_Open:
	.string "The stone remembers the Brine\nCranes. It hums, and a way\nopens beneath it.$"

OsterraSeaWest_EventScript_Stone_tapus::
	lock
	goto_if_unset FLAG_CLUE_TAPUS, OsterraSeaWest_EventScript_Stone_tapus_Sealed
	msgbox OsterraSeaWest_EventScript_Stone_tapus_Text_Open, MSGBOX_DEFAULT
OsterraSeaWest_EventScript_Stone_tapus_Pick::
	dynmultipush ChoosingHall_LegName_TAPU_KOKO, 40
	dynmultipush ChoosingHall_LegName_TAPU_LELE, 41
	dynmultipush ChoosingHall_LegName_TAPU_BULU, 42
	dynmultipush ChoosingHall_LegName_TAPU_FINI, 43
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, OsterraSeaWest_EventScript_Stone_tapus_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 40, OsterraSeaWest_EventScript_Stone_tapus_Try_TAPU_KOKO
	goto_if_eq VAR_TEMP_0, 41, OsterraSeaWest_EventScript_Stone_tapus_Try_TAPU_LELE
	goto_if_eq VAR_TEMP_0, 42, OsterraSeaWest_EventScript_Stone_tapus_Try_TAPU_BULU
	goto_if_eq VAR_TEMP_0, 43, OsterraSeaWest_EventScript_Stone_tapus_Try_TAPU_FINI
	goto OsterraSeaWest_EventScript_Stone_tapus_Done

OsterraSeaWest_EventScript_Stone_tapus_Try_TAPU_KOKO::
	setvar VAR_0x8004, SPECIES_TAPU_KOKO
	goto_if_set FLAG_LEG_TAPU_KOKO, OsterraSeaWest_EventScript_Stone_tapus_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, OsterraSeaWest_EventScript_Stone_tapus_Need_3
	msgbox ChoosingHall_Text_Enter_TAPU_KOKO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_tapus_Pick
	closemessage
	warp MAP_SANCTUM_TAPU_KOKO, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_tapus_Try_TAPU_LELE::
	setvar VAR_0x8004, SPECIES_TAPU_LELE
	goto_if_set FLAG_LEG_TAPU_LELE, OsterraSeaWest_EventScript_Stone_tapus_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, OsterraSeaWest_EventScript_Stone_tapus_Need_3
	msgbox ChoosingHall_Text_Enter_TAPU_LELE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_tapus_Pick
	closemessage
	warp MAP_SANCTUM_TAPU_LELE, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_tapus_Try_TAPU_BULU::
	setvar VAR_0x8004, SPECIES_TAPU_BULU
	goto_if_set FLAG_LEG_TAPU_BULU, OsterraSeaWest_EventScript_Stone_tapus_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, OsterraSeaWest_EventScript_Stone_tapus_Need_3
	msgbox ChoosingHall_Text_Enter_TAPU_BULU, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_tapus_Pick
	closemessage
	warp MAP_SANCTUM_TAPU_BULU, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_tapus_Try_TAPU_FINI::
	setvar VAR_0x8004, SPECIES_TAPU_FINI
	goto_if_set FLAG_LEG_TAPU_FINI, OsterraSeaWest_EventScript_Stone_tapus_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, OsterraSeaWest_EventScript_Stone_tapus_Need_3
	msgbox ChoosingHall_Text_Enter_TAPU_FINI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_tapus_Pick
	closemessage
	warp MAP_SANCTUM_TAPU_FINI, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_tapus_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, OsterraSeaWest_EventScript_Stone_tapus_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto OsterraSeaWest_EventScript_Stone_tapus_Pick

OsterraSeaWest_EventScript_Stone_tapus_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto OsterraSeaWest_EventScript_Stone_tapus_Pick

OsterraSeaWest_EventScript_Stone_tapus_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto OsterraSeaWest_EventScript_Stone_tapus_Pick

OsterraSeaWest_EventScript_Stone_tapus_Sealed::
	msgbox OsterraSeaWest_EventScript_Stone_tapus_Text_Sealed, MSGBOX_DEFAULT
OsterraSeaWest_EventScript_Stone_tapus_Done::
	release
	end

OsterraSeaWest_EventScript_Stone_tapus_Need_3::
	msgbox ChoosingHall_Text_Need_3, MSGBOX_DEFAULT
	goto OsterraSeaWest_EventScript_Stone_tapus_Pick

OsterraSeaWest_EventScript_Stone_tapus_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

OsterraSeaWest_EventScript_Stone_tapus_Text_Open:
	.string "The stone remembers the The\nFour Tapus. It hums, and a way\nopens beneath it.$"

OsterraSeaWest_EventScript_Stone_beasts_ub::
	lock
	goto_if_unset FLAG_CLUE_BEASTS_UB, OsterraSeaWest_EventScript_Stone_beasts_ub_Sealed
	msgbox OsterraSeaWest_EventScript_Stone_beasts_ub_Text_Open, MSGBOX_DEFAULT
OsterraSeaWest_EventScript_Stone_beasts_ub_Pick::
	dynmultipush ChoosingHall_LegName_NIHILEGO, 49
	dynmultipush ChoosingHall_LegName_BUZZWOLE, 50
	dynmultipush ChoosingHall_LegName_PHEROMOSA, 51
	dynmultipush ChoosingHall_LegName_XURKITREE, 52
	dynmultipush ChoosingHall_LegName_CELESTEELA, 53
	dynmultipush ChoosingHall_LegName_KARTANA, 54
	dynmultipush ChoosingHall_LegName_GUZZLORD, 55
	dynmultipush ChoosingHall_LegName_POIPOLE, 56
	dynmultipush ChoosingHall_LegName_STAKATAKA, 57
	dynmultipush ChoosingHall_LegName_BLACEPHALON, 58
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, OsterraSeaWest_EventScript_Stone_beasts_ub_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 49, OsterraSeaWest_EventScript_Stone_beasts_ub_Try_NIHILEGO
	goto_if_eq VAR_TEMP_0, 50, OsterraSeaWest_EventScript_Stone_beasts_ub_Try_BUZZWOLE
	goto_if_eq VAR_TEMP_0, 51, OsterraSeaWest_EventScript_Stone_beasts_ub_Try_PHEROMOSA
	goto_if_eq VAR_TEMP_0, 52, OsterraSeaWest_EventScript_Stone_beasts_ub_Try_XURKITREE
	goto_if_eq VAR_TEMP_0, 53, OsterraSeaWest_EventScript_Stone_beasts_ub_Try_CELESTEELA
	goto_if_eq VAR_TEMP_0, 54, OsterraSeaWest_EventScript_Stone_beasts_ub_Try_KARTANA
	goto_if_eq VAR_TEMP_0, 55, OsterraSeaWest_EventScript_Stone_beasts_ub_Try_GUZZLORD
	goto_if_eq VAR_TEMP_0, 56, OsterraSeaWest_EventScript_Stone_beasts_ub_Try_POIPOLE
	goto_if_eq VAR_TEMP_0, 57, OsterraSeaWest_EventScript_Stone_beasts_ub_Try_STAKATAKA
	goto_if_eq VAR_TEMP_0, 58, OsterraSeaWest_EventScript_Stone_beasts_ub_Try_BLACEPHALON
	goto OsterraSeaWest_EventScript_Stone_beasts_ub_Done

OsterraSeaWest_EventScript_Stone_beasts_ub_Try_NIHILEGO::
	setvar VAR_0x8004, SPECIES_NIHILEGO
	goto_if_set FLAG_LEG_NIHILEGO, OsterraSeaWest_EventScript_Stone_beasts_ub_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, OsterraSeaWest_EventScript_Stone_beasts_ub_Need_7
	msgbox ChoosingHall_Text_Enter_NIHILEGO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_beasts_ub_Pick
	closemessage
	warp MAP_SANCTUM_NIHILEGO, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_beasts_ub_Try_BUZZWOLE::
	setvar VAR_0x8004, SPECIES_BUZZWOLE
	goto_if_set FLAG_LEG_BUZZWOLE, OsterraSeaWest_EventScript_Stone_beasts_ub_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, OsterraSeaWest_EventScript_Stone_beasts_ub_Need_7
	msgbox ChoosingHall_Text_Enter_BUZZWOLE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_beasts_ub_Pick
	closemessage
	warp MAP_SANCTUM_BUZZWOLE, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_beasts_ub_Try_PHEROMOSA::
	setvar VAR_0x8004, SPECIES_PHEROMOSA
	goto_if_set FLAG_LEG_PHEROMOSA, OsterraSeaWest_EventScript_Stone_beasts_ub_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, OsterraSeaWest_EventScript_Stone_beasts_ub_Need_7
	msgbox ChoosingHall_Text_Enter_PHEROMOSA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_beasts_ub_Pick
	closemessage
	warp MAP_SANCTUM_PHEROMOSA, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_beasts_ub_Try_XURKITREE::
	setvar VAR_0x8004, SPECIES_XURKITREE
	goto_if_set FLAG_LEG_XURKITREE, OsterraSeaWest_EventScript_Stone_beasts_ub_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, OsterraSeaWest_EventScript_Stone_beasts_ub_Need_7
	msgbox ChoosingHall_Text_Enter_XURKITREE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_beasts_ub_Pick
	closemessage
	warp MAP_SANCTUM_XURKITREE, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_beasts_ub_Try_CELESTEELA::
	setvar VAR_0x8004, SPECIES_CELESTEELA
	goto_if_set FLAG_LEG_CELESTEELA, OsterraSeaWest_EventScript_Stone_beasts_ub_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, OsterraSeaWest_EventScript_Stone_beasts_ub_Need_7
	msgbox ChoosingHall_Text_Enter_CELESTEELA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_beasts_ub_Pick
	closemessage
	warp MAP_SANCTUM_CELESTEELA, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_beasts_ub_Try_KARTANA::
	setvar VAR_0x8004, SPECIES_KARTANA
	goto_if_set FLAG_LEG_KARTANA, OsterraSeaWest_EventScript_Stone_beasts_ub_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, OsterraSeaWest_EventScript_Stone_beasts_ub_Need_7
	msgbox ChoosingHall_Text_Enter_KARTANA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_beasts_ub_Pick
	closemessage
	warp MAP_SANCTUM_KARTANA, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_beasts_ub_Try_GUZZLORD::
	setvar VAR_0x8004, SPECIES_GUZZLORD
	goto_if_set FLAG_LEG_GUZZLORD, OsterraSeaWest_EventScript_Stone_beasts_ub_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, OsterraSeaWest_EventScript_Stone_beasts_ub_Need_7
	msgbox ChoosingHall_Text_Enter_GUZZLORD, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_beasts_ub_Pick
	closemessage
	warp MAP_SANCTUM_GUZZLORD, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_beasts_ub_Try_POIPOLE::
	setvar VAR_0x8004, SPECIES_POIPOLE
	goto_if_set FLAG_LEG_POIPOLE, OsterraSeaWest_EventScript_Stone_beasts_ub_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, OsterraSeaWest_EventScript_Stone_beasts_ub_Need_7
	msgbox ChoosingHall_Text_Enter_POIPOLE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_beasts_ub_Pick
	closemessage
	warp MAP_SANCTUM_POIPOLE, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_beasts_ub_Try_STAKATAKA::
	setvar VAR_0x8004, SPECIES_STAKATAKA
	goto_if_set FLAG_LEG_STAKATAKA, OsterraSeaWest_EventScript_Stone_beasts_ub_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, OsterraSeaWest_EventScript_Stone_beasts_ub_Need_7
	msgbox ChoosingHall_Text_Enter_STAKATAKA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_beasts_ub_Pick
	closemessage
	warp MAP_SANCTUM_STAKATAKA, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_beasts_ub_Try_BLACEPHALON::
	setvar VAR_0x8004, SPECIES_BLACEPHALON
	goto_if_set FLAG_LEG_BLACEPHALON, OsterraSeaWest_EventScript_Stone_beasts_ub_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, OsterraSeaWest_EventScript_Stone_beasts_ub_Need_7
	msgbox ChoosingHall_Text_Enter_BLACEPHALON, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraSeaWest_EventScript_Stone_beasts_ub_Pick
	closemessage
	warp MAP_SANCTUM_BLACEPHALON, 0
	waitstate
	end

OsterraSeaWest_EventScript_Stone_beasts_ub_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, OsterraSeaWest_EventScript_Stone_beasts_ub_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto OsterraSeaWest_EventScript_Stone_beasts_ub_Pick

OsterraSeaWest_EventScript_Stone_beasts_ub_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto OsterraSeaWest_EventScript_Stone_beasts_ub_Pick

OsterraSeaWest_EventScript_Stone_beasts_ub_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto OsterraSeaWest_EventScript_Stone_beasts_ub_Pick

OsterraSeaWest_EventScript_Stone_beasts_ub_Sealed::
	msgbox OsterraSeaWest_EventScript_Stone_beasts_ub_Text_Sealed, MSGBOX_DEFAULT
OsterraSeaWest_EventScript_Stone_beasts_ub_Done::
	release
	end

OsterraSeaWest_EventScript_Stone_beasts_ub_Need_7::
	msgbox ChoosingHall_Text_Need_7, MSGBOX_DEFAULT
	goto OsterraSeaWest_EventScript_Stone_beasts_ub_Pick

OsterraSeaWest_EventScript_Stone_beasts_ub_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

OsterraSeaWest_EventScript_Stone_beasts_ub_Text_Open:
	.string "The stone remembers the Ultra\nBeasts. It hums, and a way\nopens beneath it.$"


OsterraSeaWest_EventScript_FieldSupply::
	finditem ITEM_DIVE_BALL
	end
