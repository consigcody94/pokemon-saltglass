OsterraRoute6_MapScripts::
	.byte 0

OsterraRoute6_EventScript_Guard::
	msgbox OsterraRoute6_EventScript_Guard_Text, MSGBOX_NPC
	end

OsterraRoute6_EventScript_Guard_Text:
	.string "PELLUCID TRUST CHECKPOINT.\nCome back with more badges.\pOrders are orders.$"

OsterraRoute6_EventScript_Hiker::
	msgbox OsterraRoute6_EventScript_Hiker_Text, MSGBOX_NPC
	end

OsterraRoute6_EventScript_Hiker_Text:
	.string "The basin looks different from up\nhere. Like a wound healing badly.$"

OsterraRoute6_EventScript_Stone_paradox_ancient::
	lock
	goto_if_unset FLAG_CLUE_PARADOX_ANCIENT, OsterraRoute6_EventScript_Stone_paradox_ancient_Sealed
	msgbox OsterraRoute6_EventScript_Stone_paradox_ancient_Text_Open, MSGBOX_DEFAULT
OsterraRoute6_EventScript_Stone_paradox_ancient_Pick::
	dynmultipush ChoosingHall_LegName_WALKING_WAKE, 78
	dynmultipush ChoosingHall_LegName_IRON_LEAVES, 79
	dynmultipush ChoosingHall_LegName_GOUGING_FIRE, 80
	dynmultipush ChoosingHall_LegName_RAGING_BOLT, 81
	dynmultipush ChoosingHall_LegName_IRON_BOULDER, 82
	dynmultipush ChoosingHall_LegName_IRON_CROWN, 83
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, OsterraRoute6_EventScript_Stone_paradox_ancient_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 78, OsterraRoute6_EventScript_Stone_paradox_ancient_Try_WALKING_WAKE
	goto_if_eq VAR_TEMP_0, 79, OsterraRoute6_EventScript_Stone_paradox_ancient_Try_IRON_LEAVES
	goto_if_eq VAR_TEMP_0, 80, OsterraRoute6_EventScript_Stone_paradox_ancient_Try_GOUGING_FIRE
	goto_if_eq VAR_TEMP_0, 81, OsterraRoute6_EventScript_Stone_paradox_ancient_Try_RAGING_BOLT
	goto_if_eq VAR_TEMP_0, 82, OsterraRoute6_EventScript_Stone_paradox_ancient_Try_IRON_BOULDER
	goto_if_eq VAR_TEMP_0, 83, OsterraRoute6_EventScript_Stone_paradox_ancient_Try_IRON_CROWN
	goto OsterraRoute6_EventScript_Stone_paradox_ancient_Done

OsterraRoute6_EventScript_Stone_paradox_ancient_Try_WALKING_WAKE::
	setvar VAR_0x8004, SPECIES_WALKING_WAKE
	goto_if_set FLAG_LEG_WALKING_WAKE, OsterraRoute6_EventScript_Stone_paradox_ancient_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, OsterraRoute6_EventScript_Stone_paradox_ancient_Need_8
	msgbox ChoosingHall_Text_Enter_WALKING_WAKE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute6_EventScript_Stone_paradox_ancient_Pick
	closemessage
	warp MAP_SANCTUM_WALKING_WAKE, 0
	waitstate
	end

OsterraRoute6_EventScript_Stone_paradox_ancient_Try_IRON_LEAVES::
	setvar VAR_0x8004, SPECIES_IRON_LEAVES
	goto_if_set FLAG_LEG_IRON_LEAVES, OsterraRoute6_EventScript_Stone_paradox_ancient_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, OsterraRoute6_EventScript_Stone_paradox_ancient_Need_8
	msgbox ChoosingHall_Text_Enter_IRON_LEAVES, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute6_EventScript_Stone_paradox_ancient_Pick
	closemessage
	warp MAP_SANCTUM_IRON_LEAVES, 0
	waitstate
	end

OsterraRoute6_EventScript_Stone_paradox_ancient_Try_GOUGING_FIRE::
	setvar VAR_0x8004, SPECIES_GOUGING_FIRE
	goto_if_set FLAG_LEG_GOUGING_FIRE, OsterraRoute6_EventScript_Stone_paradox_ancient_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, OsterraRoute6_EventScript_Stone_paradox_ancient_Need_8
	msgbox ChoosingHall_Text_Enter_GOUGING_FIRE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute6_EventScript_Stone_paradox_ancient_Pick
	closemessage
	warp MAP_SANCTUM_GOUGING_FIRE, 0
	waitstate
	end

OsterraRoute6_EventScript_Stone_paradox_ancient_Try_RAGING_BOLT::
	setvar VAR_0x8004, SPECIES_RAGING_BOLT
	goto_if_set FLAG_LEG_RAGING_BOLT, OsterraRoute6_EventScript_Stone_paradox_ancient_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, OsterraRoute6_EventScript_Stone_paradox_ancient_Need_8
	msgbox ChoosingHall_Text_Enter_RAGING_BOLT, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute6_EventScript_Stone_paradox_ancient_Pick
	closemessage
	warp MAP_SANCTUM_RAGING_BOLT, 0
	waitstate
	end

OsterraRoute6_EventScript_Stone_paradox_ancient_Try_IRON_BOULDER::
	setvar VAR_0x8004, SPECIES_IRON_BOULDER
	goto_if_set FLAG_LEG_IRON_BOULDER, OsterraRoute6_EventScript_Stone_paradox_ancient_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, OsterraRoute6_EventScript_Stone_paradox_ancient_Need_8
	msgbox ChoosingHall_Text_Enter_IRON_BOULDER, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute6_EventScript_Stone_paradox_ancient_Pick
	closemessage
	warp MAP_SANCTUM_IRON_BOULDER, 0
	waitstate
	end

OsterraRoute6_EventScript_Stone_paradox_ancient_Try_IRON_CROWN::
	setvar VAR_0x8004, SPECIES_IRON_CROWN
	goto_if_set FLAG_LEG_IRON_CROWN, OsterraRoute6_EventScript_Stone_paradox_ancient_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, OsterraRoute6_EventScript_Stone_paradox_ancient_Need_8
	msgbox ChoosingHall_Text_Enter_IRON_CROWN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OsterraRoute6_EventScript_Stone_paradox_ancient_Pick
	closemessage
	warp MAP_SANCTUM_IRON_CROWN, 0
	waitstate
	end

OsterraRoute6_EventScript_Stone_paradox_ancient_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, OsterraRoute6_EventScript_Stone_paradox_ancient_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto OsterraRoute6_EventScript_Stone_paradox_ancient_Pick

OsterraRoute6_EventScript_Stone_paradox_ancient_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto OsterraRoute6_EventScript_Stone_paradox_ancient_Pick

OsterraRoute6_EventScript_Stone_paradox_ancient_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto OsterraRoute6_EventScript_Stone_paradox_ancient_Pick

OsterraRoute6_EventScript_Stone_paradox_ancient_Sealed::
	msgbox OsterraRoute6_EventScript_Stone_paradox_ancient_Text_Sealed, MSGBOX_DEFAULT
OsterraRoute6_EventScript_Stone_paradox_ancient_Done::
	release
	end

OsterraRoute6_EventScript_Stone_paradox_ancient_Need_8::
	msgbox ChoosingHall_Text_Need_8, MSGBOX_DEFAULT
	goto OsterraRoute6_EventScript_Stone_paradox_ancient_Pick

OsterraRoute6_EventScript_Stone_paradox_ancient_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

OsterraRoute6_EventScript_Stone_paradox_ancient_Text_Open:
	.string "The stone remembers the\nAncient Rage. It hums, and a\nway opens beneath it.$"

SurveyQuest8_EventScript_Gauge::
	lock
	goto_if_set 0x3E, SurveyQuest8_EventScript_GaugeDone
	msgbox SurveyQuest8_Text_Gauge, MSGBOX_DEFAULT
	playse SE_PIN
	setflag 0x3E
	msgbox SurveyQuest8_Text_GaugeLogged, MSGBOX_DEFAULT
	release
	end

SurveyQuest8_EventScript_GaugeDone::
	msgbox SurveyQuest8_Text_GaugeDone, MSGBOX_DEFAULT
	release
	end

SurveyQuest8_Text_Gauge:
	.string "A BRINE GAUGE. The needle twitches\nagainst the red line.\p{PLAYER} copied down the reading.$"

SurveyQuest8_Text_GaugeLogged:
	.string "Take it back to the FIELD CLERK\nin town.$"

SurveyQuest8_Text_GaugeDone:
	.string "The reading is already copied down.$"

OsterraRoute6_EventScript_Wild0::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute6_EventScript_WildNoMon
	playmoncry SPECIES_PAWNIARD, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_PAWNIARD, 58
	dowildbattle
	setflag FLAG_TEMP_1A
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute6_EventScript_Wild1::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute6_EventScript_WildNoMon
	playmoncry SPECIES_MURKROW, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_MURKROW, 58
	dowildbattle
	setflag FLAG_TEMP_1B
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute6_EventScript_Wild2::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute6_EventScript_WildNoMon
	playmoncry SPECIES_SNEASEL, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_SNEASEL, 58
	dowildbattle
	setflag FLAG_TEMP_1C
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute6_EventScript_Wild3::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute6_EventScript_WildNoMon
	playmoncry SPECIES_SKARMORY, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_SKARMORY, 59
	dowildbattle
	setflag FLAG_TEMP_1D
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute6_EventScript_WildNoMon::
	msgbox OsterraRoute6_Text_WildNoMon, MSGBOX_DEFAULT
	release
	end

OsterraRoute6_Text_WildNoMon:
	.string "It looks wild. Too dangerous to go\nnear it without a POKeMON.$"


OsterraRoute6_EventScript_FieldSupply::
	finditem ITEM_DUSK_BALL
	end
