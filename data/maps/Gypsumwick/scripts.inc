Gypsumwick_MapScripts::
	.byte 0

Gypsumwick_EventScript_Local1::
	msgbox Gypsumwick_EventScript_Local1_Text, MSGBOX_NPC
	end

Gypsumwick_EventScript_Local1_Text:
	.string "The gypsum flats freeze white every\nwinter. We cut blocks for the forts.$"

Gypsumwick_EventScript_Local2::
	msgbox Gypsumwick_EventScript_Local2_Text, MSGBOX_NPC
	end

Gypsumwick_EventScript_Local2_Text:
	.string "The wind off the ice never stops.\nYou get used to it. Mostly.$"

Gypsumwick_EventScript_Sign::
	msgbox Gypsumwick_Text_Sign, MSGBOX_SIGN
	goto_if_set FLAG_UNUSED_0x27B, Gypsumwick_FieldNote_Done
	msgbox Gypsumwick_FieldNote, MSGBOX_SIGN
Gypsumwick_FieldNote_Done:
	end

Gypsumwick_Text_Sign:
	.string "GYPSUMWICK$"

Gypsumwick_EventScript_Captain::
	msgbox Gypsumwick_Text_Captain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Gypsumwick_EventScript_CaptainStay
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_TALCLOCK, 20, 28
	waitstate
	end

Gypsumwick_EventScript_CaptainStay::
	release
	end

Gypsumwick_Text_Captain:
	.string "CAPTAIN: Back to TALCLOCK?$"

Gypsumwick_EventScript_IceGuard::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE05_GET, Gypsumwick_EventScript_IceShut
	msgbox Gypsumwick_Text_LeaderAway, MSGBOX_DEFAULT
	release
	end

Gypsumwick_EventScript_IceShut::
	msgbox Gypsumwick_Text_IceShut, MSGBOX_DEFAULT
	release
	end

Gypsumwick_Text_IceShut:
	.string "The gym doors are iced shut.\nMIRIAM only opens them for trainers\lwith five badges.$"

Gypsumwick_Text_LeaderAway:
	.string "You've got the badges, but the gym\nhas no leader today.\pMIRIAM sailed off to the yacht party\noff BASALTHOLM. Again.\pIf you can drag her back here,\nshe'll battle you. Good luck.$"

Gypsumwick_EventScript_Keeper_sky::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Gypsumwick_EventScript_Keeper_sky_NotYet
	msgbox Gypsumwick_EventScript_Keeper_sky_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE1_SKY
	release
	end

Gypsumwick_EventScript_Keeper_sky_NotYet::
	msgbox Gypsumwick_EventScript_Keeper_sky_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Gypsumwick_EventScript_Keeper_sky_Text_Tell:
	.string "LAMPKEEPER ALISON: The Sky and\nSteam? I only know half of it.\nFind CLIMBER PONTUS in\pSEDGEFELL and say I sent you.$"

Gypsumwick_EventScript_Keeper_sky_Text_NotYet:
	.string "LAMPKEEPER ALISON: You want to\nhear about the Sky and Steam?\nNot yet. Come back when you\pcarry 6 badges.$"

Gypsumwick_EventScript_Keeper_truth::
	lock
	faceplayer
	goto_if_unset FLAG_CLUE1_TRUTH, Gypsumwick_EventScript_Keeper_truth_Stranger
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, Gypsumwick_EventScript_Keeper_truth_NotYet
	msgbox Gypsumwick_EventScript_Keeper_truth_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_TRUTH
	release
	end

Gypsumwick_EventScript_Keeper_truth_NotYet::
	msgbox Gypsumwick_EventScript_Keeper_truth_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Gypsumwick_EventScript_Keeper_truth_Stranger::
	msgbox Gypsumwick_EventScript_Keeper_truth_Text_Stranger, MSGBOX_DEFAULT
	release
	end

Gypsumwick_EventScript_Keeper_truth_Text_Stranger:
	.string "HERMIT PER: I don't talk about\nthat to strangers. Who sent\nyou?$"

Gypsumwick_EventScript_Keeper_truth_Text_Tell:
	.string "HERMIT PER: The two dragons\nand their frozen shell sleep\nbehind a stone on VICTORY\pROAD, west of the climb. I\ntold you nothing.$"

Gypsumwick_EventScript_Keeper_truth_Text_NotYet:
	.string "HERMIT PER: You want to hear\nabout the Truth and Ideals?\nNot yet. Come back when you\pcarry 7 badges.$"

Gypsumwick_EventScript_Stone_life::
	lock
	goto_if_unset FLAG_CLUE_LIFE, Gypsumwick_EventScript_Stone_life_Sealed
	msgbox Gypsumwick_EventScript_Stone_life_Text_Open, MSGBOX_DEFAULT
Gypsumwick_EventScript_Stone_life_Pick::
	dynmultipush ChoosingHall_LegName_XERNEAS, 37
	dynmultipush ChoosingHall_LegName_YVELTAL, 38
	dynmultipush ChoosingHall_LegName_ZYGARDE, 39
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Gypsumwick_EventScript_Stone_life_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 37, Gypsumwick_EventScript_Stone_life_Try_XERNEAS
	goto_if_eq VAR_TEMP_0, 38, Gypsumwick_EventScript_Stone_life_Try_YVELTAL
	goto_if_eq VAR_TEMP_0, 39, Gypsumwick_EventScript_Stone_life_Try_ZYGARDE
	goto Gypsumwick_EventScript_Stone_life_Done

Gypsumwick_EventScript_Stone_life_Try_XERNEAS::
	setvar VAR_0x8004, SPECIES_XERNEAS
	goto_if_set FLAG_LEG_XERNEAS, Gypsumwick_EventScript_Stone_life_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, Gypsumwick_EventScript_Stone_life_Need_7
	msgbox ChoosingHall_Text_Enter_XERNEAS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Gypsumwick_EventScript_Stone_life_Pick
	closemessage
	warp MAP_SANCTUM_XERNEAS, 0
	waitstate
	end

Gypsumwick_EventScript_Stone_life_Try_YVELTAL::
	setvar VAR_0x8004, SPECIES_YVELTAL
	goto_if_set FLAG_LEG_YVELTAL, Gypsumwick_EventScript_Stone_life_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, Gypsumwick_EventScript_Stone_life_Need_7
	msgbox ChoosingHall_Text_Enter_YVELTAL, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Gypsumwick_EventScript_Stone_life_Pick
	closemessage
	warp MAP_SANCTUM_YVELTAL, 0
	waitstate
	end

Gypsumwick_EventScript_Stone_life_Try_ZYGARDE::
	setvar VAR_0x8004, SPECIES_ZYGARDE
	goto_if_set FLAG_LEG_ZYGARDE, Gypsumwick_EventScript_Stone_life_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Gypsumwick_EventScript_Stone_life_Need_8
	msgbox ChoosingHall_Text_Enter_ZYGARDE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Gypsumwick_EventScript_Stone_life_Pick
	closemessage
	warp MAP_SANCTUM_ZYGARDE, 0
	waitstate
	end

Gypsumwick_EventScript_Stone_life_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, Gypsumwick_EventScript_Stone_life_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto Gypsumwick_EventScript_Stone_life_Pick

Gypsumwick_EventScript_Stone_life_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto Gypsumwick_EventScript_Stone_life_Pick

Gypsumwick_EventScript_Stone_life_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto Gypsumwick_EventScript_Stone_life_Pick

Gypsumwick_EventScript_Stone_life_Sealed::
	msgbox Gypsumwick_EventScript_Stone_life_Text_Sealed, MSGBOX_DEFAULT
Gypsumwick_EventScript_Stone_life_Done::
	release
	end

Gypsumwick_EventScript_Stone_life_Need_7::
	msgbox ChoosingHall_Text_Need_7, MSGBOX_DEFAULT
	goto Gypsumwick_EventScript_Stone_life_Pick

Gypsumwick_EventScript_Stone_life_Need_8::
	msgbox ChoosingHall_Text_Need_8, MSGBOX_DEFAULT
	goto Gypsumwick_EventScript_Stone_life_Pick

Gypsumwick_EventScript_Stone_life_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

Gypsumwick_EventScript_Stone_life_Text_Open:
	.string "The stone remembers the Life\nand Death. It hums, and a way\nopens beneath it.$"

Gypsumwick_EventScript_Keeper_ruin::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Gypsumwick_EventScript_Keeper_ruin_NotYet
	msgbox Gypsumwick_EventScript_Keeper_ruin_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_RUIN
	release
	end

Gypsumwick_EventScript_Keeper_ruin_NotYet::
	msgbox Gypsumwick_EventScript_Keeper_ruin_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Gypsumwick_EventScript_Keeper_ruin_Text_Tell:
	.string "ELDER SVANTE: Four treasures\nlie under the first Bore-Lock,\nin the northwest corner of\pLOAMCUT. The stone is the lid.\nI told you nothing.$"

Gypsumwick_EventScript_Keeper_ruin_Text_NotYet:
	.string "ELDER SVANTE: You want to hear\nabout the The Four Ruins? Not\nyet. Come back when you carry\p6 badges.$"


Gypsumwick_EventScript_FieldSupply::
	finditem ITEM_MAX_REPEL
	end
Gypsumwick_FieldNote:
	.string "Stage inventory: the Moon\nStone is real. The moon on the\pceiling is cardboard.\pStart just outside the Mart.\nWalk three steps south. Search\pthe next tile ahead.$"
