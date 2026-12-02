OsterraRoute4_MapScripts::
	.byte 0

OsterraRoute4_EventScript_Guard::
	msgbox OsterraRoute4_EventScript_Guard_Text, MSGBOX_NPC
	end

OsterraRoute4_EventScript_Guard_Text:
	.string "PELLUCID TRUST CHECKPOINT.\nCome back with more badges.\pOrders are orders.$"

OsterraRoute4_EventScript_Hiker::
	msgbox OsterraRoute4_EventScript_Hiker_Text, MSGBOX_NPC
	end

OsterraRoute4_EventScript_Hiker_Text:
	.string "The basin looks different from up\nhere. Like a wound healing badly.$"

OsterraRoute4_EventScript_Stone_beasts::
	lock
	goto_if_unset FLAG_CLUE_BEASTS, OsterraRoute4_EventScript_Stone_beasts_Sealed
	msgbox OsterraRoute4_EventScript_Stone_beasts_Text_Open, MSGBOX_DEFAULT
OsterraRoute4_EventScript_Stone_beasts_Pick::
	dynmultipush ChoosingHall_LegName_RAIKOU, 3
	dynmultipush ChoosingHall_LegName_ENTEI, 4
	dynmultipush ChoosingHall_LegName_SUICUNE, 5
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, OsterraRoute4_EventScript_Stone_beasts_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 3, OsterraRoute4_EventScript_Stone_beasts_Try_RAIKOU
	goto_if_eq VAR_TEMP_0, 4, OsterraRoute4_EventScript_Stone_beasts_Try_ENTEI
	goto_if_eq VAR_TEMP_0, 5, OsterraRoute4_EventScript_Stone_beasts_Try_SUICUNE
	goto OsterraRoute4_EventScript_Stone_beasts_Done

OsterraRoute4_EventScript_Stone_beasts_Try_RAIKOU::
	setvar VAR_0x8004, SPECIES_RAIKOU
	goto_if_set FLAG_LEG_RAIKOU, OsterraRoute4_EventScript_Stone_beasts_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, OsterraRoute4_EventScript_Stone_beasts_Need_4
	msgbox ChoosingHall_Text_Enter_RAIKOU, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute4_EventScript_Stone_beasts_Pick
	closemessage
	warp MAP_SANCTUM_RAIKOU, 0
	waitstate
	end

OsterraRoute4_EventScript_Stone_beasts_Try_ENTEI::
	setvar VAR_0x8004, SPECIES_ENTEI
	goto_if_set FLAG_LEG_ENTEI, OsterraRoute4_EventScript_Stone_beasts_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, OsterraRoute4_EventScript_Stone_beasts_Need_4
	msgbox ChoosingHall_Text_Enter_ENTEI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute4_EventScript_Stone_beasts_Pick
	closemessage
	warp MAP_SANCTUM_ENTEI, 0
	waitstate
	end

OsterraRoute4_EventScript_Stone_beasts_Try_SUICUNE::
	setvar VAR_0x8004, SPECIES_SUICUNE
	goto_if_set FLAG_LEG_SUICUNE, OsterraRoute4_EventScript_Stone_beasts_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, OsterraRoute4_EventScript_Stone_beasts_Need_4
	msgbox ChoosingHall_Text_Enter_SUICUNE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute4_EventScript_Stone_beasts_Pick
	closemessage
	warp MAP_SANCTUM_SUICUNE, 0
	waitstate
	end

OsterraRoute4_EventScript_Stone_beasts_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, OsterraRoute4_EventScript_Stone_beasts_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto OsterraRoute4_EventScript_Stone_beasts_Pick

OsterraRoute4_EventScript_Stone_beasts_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto OsterraRoute4_EventScript_Stone_beasts_Pick

OsterraRoute4_EventScript_Stone_beasts_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto OsterraRoute4_EventScript_Stone_beasts_Pick

OsterraRoute4_EventScript_Stone_beasts_Sealed::
	msgbox OsterraRoute4_EventScript_Stone_beasts_Text_Sealed, MSGBOX_DEFAULT
OsterraRoute4_EventScript_Stone_beasts_Done::
	release
	end

OsterraRoute4_EventScript_Stone_beasts_Need_4::
	msgbox ChoosingHall_Text_Need_4, MSGBOX_DEFAULT
	goto OsterraRoute4_EventScript_Stone_beasts_Pick

OsterraRoute4_EventScript_Stone_beasts_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

OsterraRoute4_EventScript_Stone_beasts_Text_Open:
	.string "The stone remembers the Rift\nBeasts. It hums, and a way\nopens beneath it.$"

SurveyQuest4_EventScript_Gauge::
	lock
	goto_if_set 0x36, SurveyQuest4_EventScript_GaugeDone
	msgbox SurveyQuest4_Text_Gauge, MSGBOX_DEFAULT
	playse SE_PIN
	setflag 0x36
	msgbox SurveyQuest4_Text_GaugeLogged, MSGBOX_DEFAULT
	release
	end

SurveyQuest4_EventScript_GaugeDone::
	msgbox SurveyQuest4_Text_GaugeDone, MSGBOX_DEFAULT
	release
	end

SurveyQuest4_Text_Gauge:
	.string "A BRINE GAUGE. The needle twitches\nagainst the red line.\p{PLAYER} copied down the reading.$"

SurveyQuest4_Text_GaugeLogged:
	.string "Take it back to the FIELD CLERK\nin town.$"

SurveyQuest4_Text_GaugeDone:
	.string "The reading is already copied down.$"

OsterraRoute4_EventScript_Wild0::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute4_EventScript_WildNoMon
	playmoncry SPECIES_CROAGUNK, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_CROAGUNK, 30
	dowildbattle
	setflag FLAG_TEMP_1A
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute4_EventScript_Wild1::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute4_EventScript_WildNoMon
	playmoncry SPECIES_WOOPER, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_WOOPER, 30
	dowildbattle
	setflag FLAG_TEMP_1B
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute4_EventScript_Wild2::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute4_EventScript_WildNoMon
	playmoncry SPECIES_LOTAD, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_LOTAD, 30
	dowildbattle
	setflag FLAG_TEMP_1C
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute4_EventScript_Wild3::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute4_EventScript_WildNoMon
	playmoncry SPECIES_SKRELP, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_SKRELP, 31
	dowildbattle
	setflag FLAG_TEMP_1D
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute4_EventScript_WildNoMon::
	msgbox OsterraRoute4_Text_WildNoMon, MSGBOX_DEFAULT
	release
	end

OsterraRoute4_Text_WildNoMon:
	.string "It looks wild. Too dangerous to go\nnear it without a POKeMON.$"


OsterraRoute4_EventScript_FieldSupply::
	finditem ITEM_NET_BALL
	end
