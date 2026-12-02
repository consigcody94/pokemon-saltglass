OsterraRoute3_MapScripts::
	.byte 0

OsterraRoute3_EventScript_Guard::
	msgbox OsterraRoute3_EventScript_Guard_Text, MSGBOX_NPC
	end

OsterraRoute3_EventScript_Guard_Text:
	.string "PELLUCID TRUST CHECKPOINT.\nCome back with more badges.\pOrders are orders.$"

OsterraRoute3_EventScript_Hiker::
	msgbox OsterraRoute3_EventScript_Hiker_Text, MSGBOX_NPC
	end

OsterraRoute3_EventScript_Hiker_Text:
	.string "The basin looks different from up\nhere. Like a wound healing badly.$"

SurveyQuest3_EventScript_Gauge::
	lock
	goto_if_set 0x34, SurveyQuest3_EventScript_GaugeDone
	msgbox SurveyQuest3_Text_Gauge, MSGBOX_DEFAULT
	playse SE_PIN
	setflag 0x34
	msgbox SurveyQuest3_Text_GaugeLogged, MSGBOX_DEFAULT
	release
	end

SurveyQuest3_EventScript_GaugeDone::
	msgbox SurveyQuest3_Text_GaugeDone, MSGBOX_DEFAULT
	release
	end

SurveyQuest3_Text_Gauge:
	.string "A BRINE GAUGE. The needle twitches\nagainst the red line.\p{PLAYER} copied down the reading.$"

SurveyQuest3_Text_GaugeLogged:
	.string "Take it back to the FIELD CLERK\nin town.$"

SurveyQuest3_Text_GaugeDone:
	.string "The reading is already copied down.$"

OsterraRoute3_EventScript_Wild0::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute3_EventScript_WildNoMon
	playmoncry SPECIES_WINGULL, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_WINGULL, 23
	dowildbattle
	setflag FLAG_TEMP_1A
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute3_EventScript_Wild1::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute3_EventScript_WildNoMon
	playmoncry SPECIES_KRABBY, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_KRABBY, 23
	dowildbattle
	setflag FLAG_TEMP_1B
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute3_EventScript_Wild2::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute3_EventScript_WildNoMon
	playmoncry SPECIES_SHELLOS, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_SHELLOS, 24
	dowildbattle
	setflag FLAG_TEMP_1C
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute3_EventScript_Wild3::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, OsterraRoute3_EventScript_WildNoMon
	playmoncry SPECIES_WATTREL, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_WATTREL, 24
	dowildbattle
	setflag FLAG_TEMP_1D
	removeobject VAR_LAST_TALKED
	release
	end

OsterraRoute3_EventScript_WildNoMon::
	msgbox OsterraRoute3_Text_WildNoMon, MSGBOX_DEFAULT
	release
	end

OsterraRoute3_Text_WildNoMon:
	.string "It looks wild. Too dangerous to go\nnear it without a POKeMON.$"


OsterraRoute3_EventScript_FieldSupply::
	finditem ITEM_SUPER_REPEL
	end
