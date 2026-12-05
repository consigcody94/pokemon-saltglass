OsterraRoute5_MapScripts::
	.byte 0

OsterraRoute5_EventScript_Guard::
	msgbox OsterraRoute5_EventScript_Guard_Text, MSGBOX_NPC
	end

OsterraRoute5_EventScript_Guard_Text:
	.string "PELLUCID TRUST CHECKPOINT.\nCome back with more badges.\pOrders are orders.$"

OsterraRoute5_EventScript_Hiker::
	msgbox OsterraRoute5_EventScript_Hiker_Text, MSGBOX_NPC
	end

OsterraRoute5_EventScript_Hiker_Text:
	.string "The basin looks different from up\nhere. Like a wound healing badly.$"

OsterraRoute5_EventScript_Stone_swords::
	lock
	goto_if_unset FLAG_CLUE_SWORDS, OsterraRoute5_EventScript_Stone_swords_Sealed
	msgbox OsterraRoute5_EventScript_Stone_swords_Text_Open, MSGBOX_DEFAULT
OsterraRoute5_EventScript_Stone_swords_Pick::
	dynmultipush ChoosingHall_LegName_COBALION, 28
	dynmultipush ChoosingHall_LegName_TERRAKION, 29
	dynmultipush ChoosingHall_LegName_VIRIZION, 30
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, OsterraRoute5_EventScript_Stone_swords_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 28, OsterraRoute5_EventScript_Stone_swords_Try_COBALION
	goto_if_eq VAR_TEMP_0, 29, OsterraRoute5_EventScript_Stone_swords_Try_TERRAKION
	goto_if_eq VAR_TEMP_0, 30, OsterraRoute5_EventScript_Stone_swords_Try_VIRIZION
	goto OsterraRoute5_EventScript_Stone_swords_Done

OsterraRoute5_EventScript_Stone_swords_Try_COBALION::
	setvar VAR_0x8004, SPECIES_COBALION
	goto_if_set FLAG_LEG_COBALION, OsterraRoute5_EventScript_Stone_swords_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, OsterraRoute5_EventScript_Stone_swords_Need_4
	msgbox ChoosingHall_Text_Enter_COBALION, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute5_EventScript_Stone_swords_Pick
	closemessage
	warp MAP_SANCTUM_COBALION, 0
	waitstate
	end

OsterraRoute5_EventScript_Stone_swords_Try_TERRAKION::
	setvar VAR_0x8004, SPECIES_TERRAKION
	goto_if_set FLAG_LEG_TERRAKION, OsterraRoute5_EventScript_Stone_swords_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, OsterraRoute5_EventScript_Stone_swords_Need_4
	msgbox ChoosingHall_Text_Enter_TERRAKION, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute5_EventScript_Stone_swords_Pick
	closemessage
	warp MAP_SANCTUM_TERRAKION, 0
	waitstate
	end

OsterraRoute5_EventScript_Stone_swords_Try_VIRIZION::
	setvar VAR_0x8004, SPECIES_VIRIZION
	goto_if_set FLAG_LEG_VIRIZION, OsterraRoute5_EventScript_Stone_swords_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, OsterraRoute5_EventScript_Stone_swords_Need_4
	msgbox ChoosingHall_Text_Enter_VIRIZION, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute5_EventScript_Stone_swords_Pick
	closemessage
	warp MAP_SANCTUM_VIRIZION, 0
	waitstate
	end

OsterraRoute5_EventScript_Stone_swords_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, OsterraRoute5_EventScript_Stone_swords_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto OsterraRoute5_EventScript_Stone_swords_Pick

OsterraRoute5_EventScript_Stone_swords_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto OsterraRoute5_EventScript_Stone_swords_Pick

OsterraRoute5_EventScript_Stone_swords_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto OsterraRoute5_EventScript_Stone_swords_Pick

OsterraRoute5_EventScript_Stone_swords_Sealed::
	msgbox OsterraRoute5_EventScript_Stone_swords_Text_Sealed, MSGBOX_DEFAULT
OsterraRoute5_EventScript_Stone_swords_Done::
	release
	end

OsterraRoute5_EventScript_Stone_swords_Need_4::
	msgbox ChoosingHall_Text_Need_4, MSGBOX_DEFAULT
	goto OsterraRoute5_EventScript_Stone_swords_Pick

OsterraRoute5_EventScript_Stone_swords_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

OsterraRoute5_EventScript_Stone_swords_Text_Open:
	.string "The stone remembers the Swords\nof Justice. It hums, and a way\nopens beneath it.$"

SurveyQuest5_EventScript_Gauge::
	lock
	goto_if_set 0x38, SurveyQuest5_EventScript_GaugeDone
	msgbox SurveyQuest5_Text_Gauge, MSGBOX_DEFAULT
	playse SE_PIN
	setflag 0x38
	msgbox SurveyQuest5_Text_GaugeLogged, MSGBOX_DEFAULT
	release
	end

SurveyQuest5_EventScript_GaugeDone::
	msgbox SurveyQuest5_Text_GaugeDone, MSGBOX_DEFAULT
	release
	end

SurveyQuest5_Text_Gauge:
	.string "A BRINE GAUGE. The needle twitches\nagainst the red line.\p{PLAYER} copied down the reading.$"

SurveyQuest5_Text_GaugeLogged:
	.string "Take it back to the FIELD CLERK\nin town.$"

SurveyQuest5_Text_GaugeDone:
	.string "The reading is already copied down.$"

OsterraRoute5_EventScript_Wild0::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute5_EventScript_WildNoMon
	playmoncry SPECIES_MAGNEMITE, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_MAGNEMITE, 37
	dowildbattle
	setflag FLAG_TEMP_1A
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute5_EventScript_Wild1::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute5_EventScript_WildNoMon
	playmoncry SPECIES_VOLTORB, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_VOLTORB, 37
	dowildbattle
	setflag FLAG_TEMP_1B
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute5_EventScript_Wild2::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute5_EventScript_WildNoMon
	playmoncry SPECIES_ELEKID, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_ELEKID, 37
	dowildbattle
	setflag FLAG_TEMP_1C
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute5_EventScript_Wild3::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute5_EventScript_WildNoMon
	playmoncry SPECIES_KLINK, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_KLINK, 38
	dowildbattle
	setflag FLAG_TEMP_1D
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute5_EventScript_WildNoMon::
	msgbox OsterraRoute5_Text_WildNoMon, MSGBOX_DEFAULT
	release
	end

OsterraRoute5_Text_WildNoMon:
	.string "It looks wild. Too dangerous to go\nnear it without a POKeMON.$"


OsterraRoute5_EventScript_FieldSupply::
	finditem ITEM_HYPER_POTION
	end

OsterraRoute5_WardPost::
	lock
	faceplayer
	call Night_Tareq
	msgbox OsterraRoute5_WardPost_Text, MSGBOX_DEFAULT
	release
	end

OsterraRoute5_WardPost_Text:
	.string "TAREQ: The guards check badges.\nI just carry the ward post.\pLetters go through. Trainers,\nnot so much.$"
