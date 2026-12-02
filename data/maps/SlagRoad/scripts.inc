SlagRoad_MapScripts::
	.byte 0

SlagRoad_EventScript_Guard::
	msgbox SlagRoad_EventScript_Guard_Text, MSGBOX_NPC
	end

SlagRoad_EventScript_Guard_Text:
	.string "PELLUCID TRUST CHECKPOINT.\nCome back with more badges.\pOrders are orders.$"

SlagRoad_EventScript_Hiker::
	msgbox SlagRoad_EventScript_Hiker_Text, MSGBOX_NPC
	end

SlagRoad_EventScript_Hiker_Text:
	.string "The basin looks different from up\nhere. Like a wound healing badly.$"

SlagRoad_EventScript_Stone_furnace::
	lock
	goto_if_unset FLAG_CLUE_FURNACE, SlagRoad_EventScript_Stone_furnace_Sealed
	msgbox SlagRoad_EventScript_Stone_furnace_Text_Open, MSGBOX_DEFAULT
SlagRoad_EventScript_Stone_furnace_Pick::
	dynmultipush ChoosingHall_LegName_HEATRAN, 26
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, SlagRoad_EventScript_Stone_furnace_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 26, SlagRoad_EventScript_Stone_furnace_Try_HEATRAN
	goto SlagRoad_EventScript_Stone_furnace_Done

SlagRoad_EventScript_Stone_furnace_Try_HEATRAN::
	setvar VAR_0x8004, SPECIES_HEATRAN
	goto_if_set FLAG_LEG_HEATRAN, SlagRoad_EventScript_Stone_furnace_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, SlagRoad_EventScript_Stone_furnace_Need_6
	msgbox ChoosingHall_Text_Enter_HEATRAN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlagRoad_EventScript_Stone_furnace_Pick
	closemessage
	warp MAP_SANCTUM_HEATRAN, 0
	waitstate
	end

SlagRoad_EventScript_Stone_furnace_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, SlagRoad_EventScript_Stone_furnace_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto SlagRoad_EventScript_Stone_furnace_Pick

SlagRoad_EventScript_Stone_furnace_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto SlagRoad_EventScript_Stone_furnace_Pick

SlagRoad_EventScript_Stone_furnace_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto SlagRoad_EventScript_Stone_furnace_Pick

SlagRoad_EventScript_Stone_furnace_Sealed::
	msgbox SlagRoad_EventScript_Stone_furnace_Text_Sealed, MSGBOX_DEFAULT
SlagRoad_EventScript_Stone_furnace_Done::
	release
	end

SlagRoad_EventScript_Stone_furnace_Need_6::
	msgbox ChoosingHall_Text_Need_6, MSGBOX_DEFAULT
	goto SlagRoad_EventScript_Stone_furnace_Pick

SlagRoad_EventScript_Stone_furnace_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

SlagRoad_EventScript_Stone_furnace_Text_Open:
	.string "The stone remembers the The\nFurnace Titan. It hums, and a\nway opens beneath it.$"

SurveyQuest7_EventScript_Gauge::
	lock
	goto_if_set 0x3C, SurveyQuest7_EventScript_GaugeDone
	msgbox SurveyQuest7_Text_Gauge, MSGBOX_DEFAULT
	playse SE_PIN
	setflag 0x3C
	msgbox SurveyQuest7_Text_GaugeLogged, MSGBOX_DEFAULT
	release
	end

SurveyQuest7_EventScript_GaugeDone::
	msgbox SurveyQuest7_Text_GaugeDone, MSGBOX_DEFAULT
	release
	end

SurveyQuest7_Text_Gauge:
	.string "A BRINE GAUGE. The needle twitches\nagainst the red line.\p{PLAYER} copied down the reading.$"

SurveyQuest7_Text_GaugeLogged:
	.string "Take it back to the FIELD CLERK\nin town.$"

SurveyQuest7_Text_GaugeDone:
	.string "The reading is already copied down.$"

SlagRoad_EventScript_Wild0::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, SlagRoad_EventScript_WildNoMon
	playmoncry SPECIES_SLUGMA, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_SLUGMA, 55
	dowildbattle
	setflag FLAG_TEMP_1A
	removeobject VAR_LAST_TALKED
	release
	end

SlagRoad_EventScript_Wild1::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, SlagRoad_EventScript_WildNoMon
	playmoncry SPECIES_ROLYCOLY, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_ROLYCOLY, 55
	dowildbattle
	setflag FLAG_TEMP_1B
	removeobject VAR_LAST_TALKED
	release
	end

SlagRoad_EventScript_Wild2::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, SlagRoad_EventScript_WildNoMon
	playmoncry SPECIES_NUMEL, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_NUMEL, 55
	dowildbattle
	setflag FLAG_TEMP_1C
	removeobject VAR_LAST_TALKED
	release
	end

SlagRoad_EventScript_Wild3::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, SlagRoad_EventScript_WildNoMon
	playmoncry SPECIES_HEATMOR, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_HEATMOR, 56
	dowildbattle
	setflag FLAG_TEMP_1D
	removeobject VAR_LAST_TALKED
	release
	end

SlagRoad_EventScript_WildNoMon::
	msgbox SlagRoad_Text_WildNoMon, MSGBOX_DEFAULT
	release
	end

SlagRoad_Text_WildNoMon:
	.string "It looks wild. Too dangerous to go\nnear it without a POKeMON.$"


SlagRoad_EventScript_FieldSupply::
	finditem ITEM_FULL_RESTORE
	end
