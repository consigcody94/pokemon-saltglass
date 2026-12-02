GorsefordTrail_MapScripts::
	.byte 0

GorsefordTrail_EventScript_Hiker::
	msgbox GorsefordTrail_EventScript_Hiker_Text, MSGBOX_NPC
	end

GorsefordTrail_EventScript_Hiker_Text:
	.string "Galenabarrow's wells ran dry\nlast week.\pNobody will say why.$"

GorsefordTrail_EventScript_Sign::
	msgbox GorsefordTrail_EventScript_Sign_Text, MSGBOX_SIGN
	end

GorsefordTrail_EventScript_Sign_Text:
	.string "GORSEFORD TRAIL\nSouth: SILTBARROW  North: GALENABARROW$"

GorsefordTrail_EventScript_Bea::
	trainerbattle_single TRAINER_OST_BEA, GorsefordTrail_Text_BeaIntro, GorsefordTrail_Text_BeaDefeat
	msgbox GorsefordTrail_Text_BeaPost, MSGBOX_AUTOCLOSE
	end

GorsefordTrail_Text_BeaIntro:
	.string "The trail is mine today!\nBattle me!$"

GorsefordTrail_Text_BeaDefeat:
	.string "Okay, okay. You win.$"

GorsefordTrail_Text_BeaPost:
	.string "My Lotad likes the damp ground.\nThere is less of it every year.$"

GorsefordTrail_EventScript_Philip::
	trainerbattle_single TRAINER_OST_PHILIP, GorsefordTrail_Text_PhilipIntro, GorsefordTrail_Text_PhilipDefeat
	msgbox GorsefordTrail_Text_PhilipPost, MSGBOX_AUTOCLOSE
	end

GorsefordTrail_Text_PhilipIntro:
	.string "You walk like a surveyor.\nLet's see how you fight.$"

GorsefordTrail_Text_PhilipDefeat:
	.string "Ha! You really are tough.$"

GorsefordTrail_Text_PhilipPost:
	.string "Nobody here trusts the Trust.$"

GorsefordTrail_EventScript_Saad::
	msgbox GorsefordTrail_EventScript_Saad_Text, MSGBOX_NPC
	end

GorsefordTrail_EventScript_Saad_Text:
	.string "I am SAAD. I run messages for a\nunion that does not exist.\pA work order fell out of my bag.\nIt clamps GALENABARROW's spring.\pSomeone did that on purpose.\nHead north and see for yourself.$"

GorsefordTrail_EventScript_Stone_plates::
	lock
	goto_if_unset FLAG_CLUE_PLATES, GorsefordTrail_EventScript_Stone_plates_Sealed
	msgbox GorsefordTrail_EventScript_Stone_plates_Text_Open, MSGBOX_DEFAULT
GorsefordTrail_EventScript_Stone_plates_Pick::
	dynmultipush ChoosingHall_LegName_REGIROCK, 9
	dynmultipush ChoosingHall_LegName_REGICE, 10
	dynmultipush ChoosingHall_LegName_REGISTEEL, 11
	dynmultipush ChoosingHall_LegName_REGIELEKI, 12
	dynmultipush ChoosingHall_LegName_REGIDRAGO, 13
	dynmultipush ChoosingHall_LegName_REGIGIGAS, 14
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, GorsefordTrail_EventScript_Stone_plates_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 9, GorsefordTrail_EventScript_Stone_plates_Try_REGIROCK
	goto_if_eq VAR_TEMP_0, 10, GorsefordTrail_EventScript_Stone_plates_Try_REGICE
	goto_if_eq VAR_TEMP_0, 11, GorsefordTrail_EventScript_Stone_plates_Try_REGISTEEL
	goto_if_eq VAR_TEMP_0, 12, GorsefordTrail_EventScript_Stone_plates_Try_REGIELEKI
	goto_if_eq VAR_TEMP_0, 13, GorsefordTrail_EventScript_Stone_plates_Try_REGIDRAGO
	goto_if_eq VAR_TEMP_0, 14, GorsefordTrail_EventScript_Stone_plates_Try_REGIGIGAS
	goto GorsefordTrail_EventScript_Stone_plates_Done

GorsefordTrail_EventScript_Stone_plates_Try_REGIROCK::
	setvar VAR_0x8004, SPECIES_REGIROCK
	goto_if_set FLAG_LEG_REGIROCK, GorsefordTrail_EventScript_Stone_plates_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, GorsefordTrail_EventScript_Stone_plates_Need_5
	msgbox ChoosingHall_Text_Enter_REGIROCK, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GorsefordTrail_EventScript_Stone_plates_Pick
	closemessage
	warp MAP_SANCTUM_REGIROCK, 0
	waitstate
	end

GorsefordTrail_EventScript_Stone_plates_Try_REGICE::
	setvar VAR_0x8004, SPECIES_REGICE
	goto_if_set FLAG_LEG_REGICE, GorsefordTrail_EventScript_Stone_plates_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, GorsefordTrail_EventScript_Stone_plates_Need_5
	msgbox ChoosingHall_Text_Enter_REGICE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GorsefordTrail_EventScript_Stone_plates_Pick
	closemessage
	warp MAP_SANCTUM_REGICE, 0
	waitstate
	end

GorsefordTrail_EventScript_Stone_plates_Try_REGISTEEL::
	setvar VAR_0x8004, SPECIES_REGISTEEL
	goto_if_set FLAG_LEG_REGISTEEL, GorsefordTrail_EventScript_Stone_plates_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, GorsefordTrail_EventScript_Stone_plates_Need_5
	msgbox ChoosingHall_Text_Enter_REGISTEEL, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GorsefordTrail_EventScript_Stone_plates_Pick
	closemessage
	warp MAP_SANCTUM_REGISTEEL, 0
	waitstate
	end

GorsefordTrail_EventScript_Stone_plates_Try_REGIELEKI::
	setvar VAR_0x8004, SPECIES_REGIELEKI
	goto_if_set FLAG_LEG_REGIELEKI, GorsefordTrail_EventScript_Stone_plates_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, GorsefordTrail_EventScript_Stone_plates_Need_6
	msgbox ChoosingHall_Text_Enter_REGIELEKI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GorsefordTrail_EventScript_Stone_plates_Pick
	closemessage
	warp MAP_SANCTUM_REGIELEKI, 0
	waitstate
	end

GorsefordTrail_EventScript_Stone_plates_Try_REGIDRAGO::
	setvar VAR_0x8004, SPECIES_REGIDRAGO
	goto_if_set FLAG_LEG_REGIDRAGO, GorsefordTrail_EventScript_Stone_plates_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, GorsefordTrail_EventScript_Stone_plates_Need_6
	msgbox ChoosingHall_Text_Enter_REGIDRAGO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GorsefordTrail_EventScript_Stone_plates_Pick
	closemessage
	warp MAP_SANCTUM_REGIDRAGO, 0
	waitstate
	end

GorsefordTrail_EventScript_Stone_plates_Try_REGIGIGAS::
	setvar VAR_0x8004, SPECIES_REGIGIGAS
	goto_if_set FLAG_LEG_REGIGIGAS, GorsefordTrail_EventScript_Stone_plates_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, GorsefordTrail_EventScript_Stone_plates_Need_7
	msgbox ChoosingHall_Text_Enter_REGIGIGAS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GorsefordTrail_EventScript_Stone_plates_Pick
	closemessage
	warp MAP_SANCTUM_REGIGIGAS, 0
	waitstate
	end

GorsefordTrail_EventScript_Stone_plates_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, GorsefordTrail_EventScript_Stone_plates_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto GorsefordTrail_EventScript_Stone_plates_Pick

GorsefordTrail_EventScript_Stone_plates_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto GorsefordTrail_EventScript_Stone_plates_Pick

GorsefordTrail_EventScript_Stone_plates_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto GorsefordTrail_EventScript_Stone_plates_Pick

GorsefordTrail_EventScript_Stone_plates_Sealed::
	msgbox GorsefordTrail_EventScript_Stone_plates_Text_Sealed, MSGBOX_DEFAULT
GorsefordTrail_EventScript_Stone_plates_Done::
	release
	end

GorsefordTrail_EventScript_Stone_plates_Need_5::
	msgbox ChoosingHall_Text_Need_5, MSGBOX_DEFAULT
	goto GorsefordTrail_EventScript_Stone_plates_Pick

GorsefordTrail_EventScript_Stone_plates_Need_6::
	msgbox ChoosingHall_Text_Need_6, MSGBOX_DEFAULT
	goto GorsefordTrail_EventScript_Stone_plates_Pick

GorsefordTrail_EventScript_Stone_plates_Need_7::
	msgbox ChoosingHall_Text_Need_7, MSGBOX_DEFAULT
	goto GorsefordTrail_EventScript_Stone_plates_Pick

GorsefordTrail_EventScript_Stone_plates_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

GorsefordTrail_EventScript_Stone_plates_Text_Open:
	.string "The stone remembers the The\nSix Plates. It hums, and a way\nopens beneath it.$"

SurveyQuest1_EventScript_Gauge::
	lock
	goto_if_set 0x30, SurveyQuest1_EventScript_GaugeDone
	msgbox SurveyQuest1_Text_Gauge, MSGBOX_DEFAULT
	playse SE_PIN
	setflag 0x30
	msgbox SurveyQuest1_Text_GaugeLogged, MSGBOX_DEFAULT
	release
	end

SurveyQuest1_EventScript_GaugeDone::
	msgbox SurveyQuest1_Text_GaugeDone, MSGBOX_DEFAULT
	release
	end

SurveyQuest1_Text_Gauge:
	.string "A BRINE GAUGE. The needle twitches\nagainst the red line.\p{PLAYER} copied down the reading.$"

SurveyQuest1_Text_GaugeLogged:
	.string "Take it back to the FIELD CLERK\nin town.$"

SurveyQuest1_Text_GaugeDone:
	.string "The reading is already copied down.$"

GorsefordTrail_EventScript_Wild0::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, GorsefordTrail_EventScript_WildNoMon
	playmoncry SPECIES_ROOKIDEE, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_ROOKIDEE, 4
	dowildbattle
	setflag FLAG_TEMP_1A
	removeobject VAR_LAST_TALKED
	release
	end

GorsefordTrail_EventScript_Wild1::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, GorsefordTrail_EventScript_WildNoMon
	playmoncry SPECIES_POOCHYENA, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_POOCHYENA, 4
	dowildbattle
	setflag FLAG_TEMP_1B
	removeobject VAR_LAST_TALKED
	release
	end

GorsefordTrail_EventScript_Wild2::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, GorsefordTrail_EventScript_WildNoMon
	playmoncry SPECIES_LOTAD, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_LOTAD, 3
	dowildbattle
	setflag FLAG_TEMP_1C
	removeobject VAR_LAST_TALKED
	release
	end

GorsefordTrail_EventScript_Wild3::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, GorsefordTrail_EventScript_WildNoMon
	playmoncry SPECIES_NACLI, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_NACLI, 4
	dowildbattle
	setflag FLAG_TEMP_1D
	removeobject VAR_LAST_TALKED
	release
	end

GorsefordTrail_EventScript_WildNoMon::
	msgbox GorsefordTrail_Text_WildNoMon, MSGBOX_DEFAULT
	release
	end

GorsefordTrail_Text_WildNoMon:
	.string "It looks wild. Too dangerous to go\nnear it without a POKeMON.$"


GorsefordTrail_EventScript_FieldSupply::
	finditem ITEM_REPEL
	end
