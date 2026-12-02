PumiceTerrace_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PumiceTerrace_OnTransition
	.byte 0

PumiceTerrace_OnTransition:
	setflag FLAG_HIDE_PUMICE_TAREQ
	goto_if_eq VAR_OSTERRA_STORY_STATE, 6, PumiceTerrace_EventScript_ShowTareq
	end

PumiceTerrace_EventScript_ShowTareq::
	clearflag FLAG_HIDE_PUMICE_TAREQ
	end

PumiceTerrace_EventScript_TareqAmbush::
	lockall
	msgbox PumiceTerrace_Text_TareqIntro, MSGBOX_DEFAULT
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 0, PumiceTerrace_EventScript_RivalGrass
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 2, PumiceTerrace_EventScript_RivalWater
	goto PumiceTerrace_EventScript_RivalFire

PumiceTerrace_EventScript_RivalGrass::
	trainerbattle_no_intro TRAINER_TAREQ_PUMICE_GRASS, PumiceTerrace_Text_TareqDefeat
	goto PumiceTerrace_EventScript_AfterTareq

PumiceTerrace_EventScript_RivalFire::
	trainerbattle_no_intro TRAINER_TAREQ_PUMICE_FIRE, PumiceTerrace_Text_TareqDefeat
	goto PumiceTerrace_EventScript_AfterTareq

PumiceTerrace_EventScript_RivalWater::
	trainerbattle_no_intro TRAINER_TAREQ_PUMICE_WATER, PumiceTerrace_Text_TareqDefeat
	goto PumiceTerrace_EventScript_AfterTareq

PumiceTerrace_EventScript_AfterTareq::
	special HealPlayerParty
	msgbox PumiceTerrace_Text_TareqAfter, MSGBOX_DEFAULT
	setflag FLAG_HIDE_PUMICE_TAREQ
	removeobject 6
	setvar VAR_OSTERRA_STORY_STATE, 7
	releaseall
	end

PumiceTerrace_EventScript_TareqIdle::
	msgbox PumiceTerrace_Text_TareqWait, MSGBOX_NPC
	end

PumiceTerrace_EventScript_Prospector::
	msgbox PumiceTerrace_EventScript_Prospector_Text, MSGBOX_NPC
	end

PumiceTerrace_EventScript_Prospector_Text:
	.string "Salt crust holds your weight\nuntil it does not.\pStay on the dark stones.$"

PumiceTerrace_EventScript_Sign::
	msgbox PumiceTerrace_EventScript_Sign_Text, MSGBOX_SIGN
	end

PumiceTerrace_EventScript_Sign_Text:
	.string "PUMICE TERRACE\nEast: GALENABARROW  West: COBALTREACH$"

PumiceTerrace_EventScript_Srikanth::
	trainerbattle_single TRAINER_OST_SRIKANTH, PumiceTerrace_Text_SrikanthIntro, PumiceTerrace_Text_SrikanthDefeat
	msgbox PumiceTerrace_Text_SrikanthPost, MSGBOX_AUTOCLOSE
	end

PumiceTerrace_Text_SrikanthIntro:
	.string "A hiker watches the ground.\nI watch you.$"

PumiceTerrace_Text_SrikanthDefeat:
	.string "You hit harder than the heat.$"

PumiceTerrace_Text_SrikanthPost:
	.string "The salt crust shifts at noon.$"

PumiceTerrace_EventScript_Stephanie::
	trainerbattle_single TRAINER_OST_STEPHANIE, PumiceTerrace_Text_StephanieIntro, PumiceTerrace_Text_StephanieDefeat
	msgbox PumiceTerrace_Text_StephaniePost, MSGBOX_AUTOCLOSE
	end

PumiceTerrace_Text_StephanieIntro:
	.string "You look lost. Let me help!\nWith a battle!$"

PumiceTerrace_Text_StephanieDefeat:
	.string "Oh. You were not lost.$"

PumiceTerrace_Text_StephaniePost:
	.string "I like the wind off the terrace.$"

PumiceTerrace_EventScript_Mosur::
	trainerbattle_single TRAINER_OST_MOSUR, PumiceTerrace_Text_MosurIntro, PumiceTerrace_Text_MosurDefeat
	msgbox PumiceTerrace_Text_MosurPost, MSGBOX_AUTOCLOSE
	end

PumiceTerrace_Text_MosurIntro:
	.string "My Shinx has been waiting all\nday for a challenger.$"

PumiceTerrace_Text_MosurDefeat:
	.string "Bright, but not bright enough.$"

PumiceTerrace_Text_MosurPost:
	.string "Shinx loves the static here.$"

PumiceTerrace_EventScript_Jacob::
	trainerbattle_single TRAINER_OST_JACOB, PumiceTerrace_Text_JacobIntro, PumiceTerrace_Text_JacobDefeat
	msgbox PumiceTerrace_Text_JacobPost, MSGBOX_AUTOCLOSE
	end

PumiceTerrace_Text_JacobIntro:
	.string "Camp is over there. Battle first.$"

PumiceTerrace_Text_JacobDefeat:
	.string "Packed it in.$"

PumiceTerrace_Text_JacobPost:
	.string "The ground steams at night.$"

PumiceTerrace_Text_TareqIntro:
	.string "TAREQ: There you are.\pI took the Trust's offer. Junior\nInspector, three-year contract.\pJUSTIN gets a bed in the MARLMILLS\nward. That is the whole reason.\pDon't look at me like that.\nBattle me.$"

PumiceTerrace_Text_TareqDefeat:
	.string "...Fine. You are better.$"

PumiceTerrace_Text_TareqAfter:
	.string "TAREQ: I am not your enemy.\nI cannot afford to be your friend.\pCOBALTREACH is next. BORE-LOCK ONE\nis there. Watch yourself.$"

PumiceTerrace_Text_TareqWait:
	.string "TAREQ: ...$"

PumiceTerrace_EventScript_Stone_moon::
	lock
	goto_if_unset FLAG_CLUE_MOON, PumiceTerrace_EventScript_Stone_moon_Sealed
	msgbox PumiceTerrace_EventScript_Stone_moon_Text_Open, MSGBOX_DEFAULT
PumiceTerrace_EventScript_Stone_moon_Pick::
	dynmultipush ChoosingHall_LegName_CRESSELIA, 27
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, PumiceTerrace_EventScript_Stone_moon_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 27, PumiceTerrace_EventScript_Stone_moon_Try_CRESSELIA
	goto PumiceTerrace_EventScript_Stone_moon_Done

PumiceTerrace_EventScript_Stone_moon_Try_CRESSELIA::
	setvar VAR_0x8004, SPECIES_CRESSELIA
	goto_if_set FLAG_LEG_CRESSELIA, PumiceTerrace_EventScript_Stone_moon_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, PumiceTerrace_EventScript_Stone_moon_Need_4
	msgbox ChoosingHall_Text_Enter_CRESSELIA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PumiceTerrace_EventScript_Stone_moon_Pick
	closemessage
	warp MAP_SANCTUM_CRESSELIA, 0
	waitstate
	end

PumiceTerrace_EventScript_Stone_moon_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, PumiceTerrace_EventScript_Stone_moon_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto PumiceTerrace_EventScript_Stone_moon_Pick

PumiceTerrace_EventScript_Stone_moon_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto PumiceTerrace_EventScript_Stone_moon_Pick

PumiceTerrace_EventScript_Stone_moon_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto PumiceTerrace_EventScript_Stone_moon_Pick

PumiceTerrace_EventScript_Stone_moon_Sealed::
	msgbox PumiceTerrace_EventScript_Stone_moon_Text_Sealed, MSGBOX_DEFAULT
PumiceTerrace_EventScript_Stone_moon_Done::
	release
	end

PumiceTerrace_EventScript_Stone_moon_Need_4::
	msgbox ChoosingHall_Text_Need_4, MSGBOX_DEFAULT
	goto PumiceTerrace_EventScript_Stone_moon_Pick

PumiceTerrace_EventScript_Stone_moon_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

PumiceTerrace_EventScript_Stone_moon_Text_Open:
	.string "The stone remembers the Moon\nWarden. It hums, and a way\nopens beneath it.$"

SurveyQuest2_EventScript_Gauge::
	lock
	goto_if_set 0x32, SurveyQuest2_EventScript_GaugeDone
	msgbox SurveyQuest2_Text_Gauge, MSGBOX_DEFAULT
	playse SE_PIN
	setflag 0x32
	msgbox SurveyQuest2_Text_GaugeLogged, MSGBOX_DEFAULT
	release
	end

SurveyQuest2_EventScript_GaugeDone::
	msgbox SurveyQuest2_Text_GaugeDone, MSGBOX_DEFAULT
	release
	end

SurveyQuest2_Text_Gauge:
	.string "A BRINE GAUGE. The needle twitches\nagainst the red line.\p{PLAYER} copied down the reading.$"

SurveyQuest2_Text_GaugeLogged:
	.string "Take it back to the FIELD CLERK\nin town.$"

SurveyQuest2_Text_GaugeDone:
	.string "The reading is already copied down.$"

PumiceTerrace_EventScript_Wild0::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, PumiceTerrace_EventScript_WildNoMon
	playmoncry SPECIES_NUMEL, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_NUMEL, 13
	dowildbattle
	setflag FLAG_TEMP_1A
	removeobject VAR_LAST_TALKED
	release
	end

PumiceTerrace_EventScript_Wild1::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, PumiceTerrace_EventScript_WildNoMon
	playmoncry SPECIES_WATTREL, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_WATTREL, 13
	dowildbattle
	setflag FLAG_TEMP_1B
	removeobject VAR_LAST_TALKED
	release
	end

PumiceTerrace_EventScript_Wild2::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, PumiceTerrace_EventScript_WildNoMon
	playmoncry SPECIES_MUDBRAY, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_MUDBRAY, 13
	dowildbattle
	setflag FLAG_TEMP_1C
	removeobject VAR_LAST_TALKED
	release
	end

PumiceTerrace_EventScript_Wild3::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, PumiceTerrace_EventScript_WildNoMon
	playmoncry SPECIES_HOUNDOUR, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_HOUNDOUR, 13
	dowildbattle
	setflag FLAG_TEMP_1D
	removeobject VAR_LAST_TALKED
	release
	end

PumiceTerrace_EventScript_WildNoMon::
	msgbox PumiceTerrace_Text_WildNoMon, MSGBOX_DEFAULT
	release
	end

PumiceTerrace_Text_WildNoMon:
	.string "It looks wild. Too dangerous to go\nnear it without a POKeMON.$"


PumiceTerrace_EventScript_FieldSupply::
	finditem ITEM_BURN_HEAL
	end
