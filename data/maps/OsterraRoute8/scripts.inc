OsterraRoute8_MapScripts::
	.byte 0

OsterraRoute8_EventScript_Guard::
	msgbox OsterraRoute8_EventScript_Guard_Text, MSGBOX_NPC
	end

OsterraRoute8_EventScript_Guard_Text:
	.string "PELLUCID TRUST CHECKPOINT.\nCome back with more badges.\pOrders are orders.$"

OsterraRoute8_EventScript_Hiker::
	msgbox OsterraRoute8_EventScript_Hiker_Text, MSGBOX_NPC
	end

OsterraRoute8_EventScript_Hiker_Text:
	.string "The basin looks different from up\nhere. Like a wound healing badly.$"

OsterraRoute8_EventScript_Stone_forces::
	lock
	goto_if_unset FLAG_CLUE_FORCES, OsterraRoute8_EventScript_Stone_forces_Sealed
	msgbox OsterraRoute8_EventScript_Stone_forces_Text_Open, MSGBOX_DEFAULT
OsterraRoute8_EventScript_Stone_forces_Pick::
	dynmultipush ChoosingHall_LegName_TORNADUS, 31
	dynmultipush ChoosingHall_LegName_THUNDURUS, 32
	dynmultipush ChoosingHall_LegName_LANDORUS, 33
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, OsterraRoute8_EventScript_Stone_forces_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 31, OsterraRoute8_EventScript_Stone_forces_Try_TORNADUS
	goto_if_eq VAR_TEMP_0, 32, OsterraRoute8_EventScript_Stone_forces_Try_THUNDURUS
	goto_if_eq VAR_TEMP_0, 33, OsterraRoute8_EventScript_Stone_forces_Try_LANDORUS
	goto OsterraRoute8_EventScript_Stone_forces_Done

OsterraRoute8_EventScript_Stone_forces_Try_TORNADUS::
	setvar VAR_0x8004, SPECIES_TORNADUS
	goto_if_set FLAG_LEG_TORNADUS, OsterraRoute8_EventScript_Stone_forces_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, OsterraRoute8_EventScript_Stone_forces_Need_5
	msgbox ChoosingHall_Text_Enter_TORNADUS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute8_EventScript_Stone_forces_Pick
	closemessage
	warp MAP_SANCTUM_TORNADUS, 0
	waitstate
	end

OsterraRoute8_EventScript_Stone_forces_Try_THUNDURUS::
	setvar VAR_0x8004, SPECIES_THUNDURUS
	goto_if_set FLAG_LEG_THUNDURUS, OsterraRoute8_EventScript_Stone_forces_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, OsterraRoute8_EventScript_Stone_forces_Need_5
	msgbox ChoosingHall_Text_Enter_THUNDURUS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute8_EventScript_Stone_forces_Pick
	closemessage
	warp MAP_SANCTUM_THUNDURUS, 0
	waitstate
	end

OsterraRoute8_EventScript_Stone_forces_Try_LANDORUS::
	setvar VAR_0x8004, SPECIES_LANDORUS
	goto_if_set FLAG_LEG_LANDORUS, OsterraRoute8_EventScript_Stone_forces_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, OsterraRoute8_EventScript_Stone_forces_Need_5
	msgbox ChoosingHall_Text_Enter_LANDORUS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute8_EventScript_Stone_forces_Pick
	closemessage
	warp MAP_SANCTUM_LANDORUS, 0
	waitstate
	end

OsterraRoute8_EventScript_Stone_forces_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, OsterraRoute8_EventScript_Stone_forces_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto OsterraRoute8_EventScript_Stone_forces_Pick

OsterraRoute8_EventScript_Stone_forces_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto OsterraRoute8_EventScript_Stone_forces_Pick

OsterraRoute8_EventScript_Stone_forces_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto OsterraRoute8_EventScript_Stone_forces_Pick

OsterraRoute8_EventScript_Stone_forces_Sealed::
	msgbox OsterraRoute8_EventScript_Stone_forces_Text_Sealed, MSGBOX_DEFAULT
OsterraRoute8_EventScript_Stone_forces_Done::
	release
	end

OsterraRoute8_EventScript_Stone_forces_Need_5::
	msgbox ChoosingHall_Text_Need_5, MSGBOX_DEFAULT
	goto OsterraRoute8_EventScript_Stone_forces_Pick

OsterraRoute8_EventScript_Stone_forces_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

OsterraRoute8_EventScript_Stone_forces_Text_Open:
	.string "The stone remembers the Forces\nof Nature. It hums, and a way\nopens beneath it.$"

SurveyQuest6_EventScript_Gauge::
	lock
	goto_if_set 0x3A, SurveyQuest6_EventScript_GaugeDone
	msgbox SurveyQuest6_Text_Gauge, MSGBOX_DEFAULT
	playse SE_PIN
	setflag 0x3A
	msgbox SurveyQuest6_Text_GaugeLogged, MSGBOX_DEFAULT
	release
	end

SurveyQuest6_EventScript_GaugeDone::
	msgbox SurveyQuest6_Text_GaugeDone, MSGBOX_DEFAULT
	release
	end

SurveyQuest6_Text_Gauge:
	.string "A BRINE GAUGE. The needle twitches\nagainst the red line.\p{PLAYER} copied down the reading.$"

SurveyQuest6_Text_GaugeLogged:
	.string "Take it back to the FIELD CLERK\nin town.$"

SurveyQuest6_Text_GaugeDone:
	.string "The reading is already copied down.$"

OsterraRoute8_EventScript_Wild0::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute8_EventScript_WildNoMon
	playmoncry SPECIES_SANDILE, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_SANDILE, 47
	dowildbattle
	setflag FLAG_TEMP_1A
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute8_EventScript_Wild1::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute8_EventScript_WildNoMon
	playmoncry SPECIES_DRILBUR, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_DRILBUR, 47
	dowildbattle
	setflag FLAG_TEMP_1B
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute8_EventScript_Wild2::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute8_EventScript_WildNoMon
	playmoncry SPECIES_TRAPINCH, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_TRAPINCH, 47
	dowildbattle
	setflag FLAG_TEMP_1C
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute8_EventScript_Wild3::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute8_EventScript_WildNoMon
	playmoncry SPECIES_HIPPOPOTAS, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_HIPPOPOTAS, 48
	dowildbattle
	setflag FLAG_TEMP_1D
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute8_EventScript_WildNoMon::
	msgbox OsterraRoute8_Text_WildNoMon, MSGBOX_DEFAULT
	release
	end

OsterraRoute8_Text_WildNoMon:
	.string "It looks wild. Too dangerous to go\nnear it without a POKeMON.$"


OsterraRoute8_EventScript_FieldSupply::
	finditem ITEM_ULTRA_BALL
	end
