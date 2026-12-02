GalenaSeamCavern_MapScripts::
	.byte 0

GalenaSeamCavern_EventScript_Roberto::
	trainerbattle_single TRAINER_OST_ROBERTO, GalenaSeamCavern_Text_RobertoIntro, GalenaSeamCavern_Text_RobertoDefeat
	msgbox GalenaSeamCavern_Text_RobertoPost, MSGBOX_AUTOCLOSE
	end

GalenaSeamCavern_Text_RobertoIntro:
	.string "Authorized crews only. Turn\nback now.$"

GalenaSeamCavern_Text_RobertoDefeat:
	.string "That was not in the manual.$"

GalenaSeamCavern_Text_RobertoPost:
	.string "The Inspector is further in.\nHe will not be pleased.$"

GalenaSeamCavern_EventScript_Wolfgang::
	lock
	faceplayer
	goto_if_set FLAG_HIDE_GALENA_GYM_GUARD, GalenaSeamCavern_EventScript_WolfgangDone
	trainerbattle_single TRAINER_TRUST_WOLFGANG, GalenaSeamCavern_Text_WolfgangIntro, GalenaSeamCavern_Text_WolfgangDefeat, GalenaSeamCavern_EventScript_WolfgangDefeated
	end

GalenaSeamCavern_EventScript_WolfgangDefeated::
	msgbox GalenaSeamCavern_Text_ClampReleased, MSGBOX_DEFAULT
	setflag FLAG_HIDE_GALENA_GYM_GUARD
	setvar VAR_GALENA_CAVERN_STATE, 1
	setvar VAR_OSTERRA_STORY_STATE, 5
	release
	end

GalenaSeamCavern_EventScript_WolfgangDone::
	msgbox GalenaSeamCavern_Text_WolfgangAfter, MSGBOX_DEFAULT
	release
	end

GalenaSeamCavern_Text_WolfgangIntro:
	.string "I am INSPECTOR WOLFGANG of the\nPellucid Trust.\pThis clamp keeps the grid\npressure inside tolerance.\pIf it comes off, the numbers\nfall apart. I cannot allow that.$"

GalenaSeamCavern_Text_WolfgangDefeat:
	.string "My reports will not like this.$"

GalenaSeamCavern_Text_ClampReleased:
	.string "WOLFGANG: ...The throttle is off.\nThe spring will run again.\pMARGOT's voice carries down the\nshaft: Water! The wells are full!\pThe gym should be open now.$"

GalenaSeamCavern_Text_WolfgangAfter:
	.string "The clamp is off. Do not expect\nthe Trust to forget this.$"

GalenaSeamCavern_EventScript_Stone_paradox::
	lock
	goto_if_unset FLAG_CLUE_PARADOX, GalenaSeamCavern_EventScript_Stone_paradox_Sealed
	msgbox GalenaSeamCavern_EventScript_Stone_paradox_Text_Open, MSGBOX_DEFAULT
GalenaSeamCavern_EventScript_Stone_paradox_Pick::
	dynmultipush ChoosingHall_LegName_KORAIDON, 71
	dynmultipush ChoosingHall_LegName_MIRAIDON, 72
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, GalenaSeamCavern_EventScript_Stone_paradox_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 71, GalenaSeamCavern_EventScript_Stone_paradox_Try_KORAIDON
	goto_if_eq VAR_TEMP_0, 72, GalenaSeamCavern_EventScript_Stone_paradox_Try_MIRAIDON
	goto GalenaSeamCavern_EventScript_Stone_paradox_Done

GalenaSeamCavern_EventScript_Stone_paradox_Try_KORAIDON::
	setvar VAR_0x8004, SPECIES_KORAIDON
	goto_if_set FLAG_LEG_KORAIDON, GalenaSeamCavern_EventScript_Stone_paradox_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, GalenaSeamCavern_EventScript_Stone_paradox_Need_8
	msgbox ChoosingHall_Text_Enter_KORAIDON, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GalenaSeamCavern_EventScript_Stone_paradox_Pick
	closemessage
	warp MAP_SANCTUM_KORAIDON, 0
	waitstate
	end

GalenaSeamCavern_EventScript_Stone_paradox_Try_MIRAIDON::
	setvar VAR_0x8004, SPECIES_MIRAIDON
	goto_if_set FLAG_LEG_MIRAIDON, GalenaSeamCavern_EventScript_Stone_paradox_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, GalenaSeamCavern_EventScript_Stone_paradox_Need_8
	msgbox ChoosingHall_Text_Enter_MIRAIDON, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GalenaSeamCavern_EventScript_Stone_paradox_Pick
	closemessage
	warp MAP_SANCTUM_MIRAIDON, 0
	waitstate
	end

GalenaSeamCavern_EventScript_Stone_paradox_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, GalenaSeamCavern_EventScript_Stone_paradox_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto GalenaSeamCavern_EventScript_Stone_paradox_Pick

GalenaSeamCavern_EventScript_Stone_paradox_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto GalenaSeamCavern_EventScript_Stone_paradox_Pick

GalenaSeamCavern_EventScript_Stone_paradox_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto GalenaSeamCavern_EventScript_Stone_paradox_Pick

GalenaSeamCavern_EventScript_Stone_paradox_Sealed::
	msgbox GalenaSeamCavern_EventScript_Stone_paradox_Text_Sealed, MSGBOX_DEFAULT
GalenaSeamCavern_EventScript_Stone_paradox_Done::
	release
	end

GalenaSeamCavern_EventScript_Stone_paradox_Need_8::
	msgbox ChoosingHall_Text_Need_8, MSGBOX_DEFAULT
	goto GalenaSeamCavern_EventScript_Stone_paradox_Pick

GalenaSeamCavern_EventScript_Stone_paradox_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

GalenaSeamCavern_EventScript_Stone_paradox_Text_Open:
	.string "The stone remembers the\nParadox Pair. It hums, and a\nway opens beneath it.$"


GalenaSeamCavern_EventScript_FieldSupply::
	finditem ITEM_SUPER_POTION
	end
