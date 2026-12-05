Loamcut_MapScripts::
	.byte 0

Loamcut_EventScript_Local1::
	msgbox Loamcut_EventScript_Local1_Text, MSGBOX_NPC
	end

Loamcut_EventScript_Local1_Text:
	.string "The deep bore holds something huge.\nThe ground breathes at night.$"

Loamcut_EventScript_Local2::
	msgbox Loamcut_EventScript_Local2_Text, MSGBOX_NPC
	end

Loamcut_EventScript_Local2_Text:
	.string "Jingbai digs with his own crew.\nNo Trust drills here.$"

Loamcut_EventScript_Sign::
	msgbox Loamcut_Text_Sign, MSGBOX_SIGN
	goto_if_set FLAG_UNUSED_0x274, Loamcut_FieldNote_Done
	msgbox Loamcut_FieldNote, MSGBOX_SIGN
Loamcut_FieldNote_Done:
	end

Loamcut_Text_Sign:
	.string "LOAMCUT$"

Loamcut_EventScript_Tanaka::
	trainerbattle_single TRAINER_OST_TANAKA, Loamcut_Text_TanakaIntro, Loamcut_Text_TanakaDefeat
	msgbox Loamcut_Text_TanakaPost, MSGBOX_AUTOCLOSE
	end

Loamcut_Text_TanakaIntro:
	.string "TANAKA: The rig stays sealed.\nThe titan under it powers a city.\pOuter towns are a rounding error.\nYou are a rounding error.$"

Loamcut_Text_TanakaDefeat:
	.string "Lloyd will hear about this.$"

Loamcut_Text_TanakaPost:
	.string "The Director's numbers don't\nchange because you won a fight.$"

Loamcut_EventScript_Keeper_origin::
	lock
	faceplayer
	goto_if_unset FLAG_CLUE1_ORIGIN, Loamcut_EventScript_Keeper_origin_Stranger
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Loamcut_EventScript_Keeper_origin_NotYet
	msgbox Loamcut_EventScript_Keeper_origin_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_ORIGIN
	release
	end

Loamcut_EventScript_Keeper_origin_NotYet::
	msgbox Loamcut_EventScript_Keeper_origin_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Loamcut_EventScript_Keeper_origin_Stranger::
	msgbox Loamcut_EventScript_Keeper_origin_Text_Stranger, MSGBOX_DEFAULT
	release
	end

Loamcut_EventScript_Keeper_origin_Text_Stranger:
	.string "DR. VENKATA: I don't talk\nabout that to strangers. Who\nsent you?$"

Loamcut_EventScript_Keeper_origin_Text_Tell:
	.string "DR. VENKATA: Annex 9 still has\none sealed level in the SOUTH\nSEA. The stone opens the\pstairwell. I told you nothing.$"

Loamcut_EventScript_Keeper_origin_Text_NotYet:
	.string "DR. VENKATA: You want to hear\nabout the The Annex Project?\nNot yet. Come back when you\pcarry 8 badges.$"

Loamcut_EventScript_Keeper_furnace::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Loamcut_EventScript_Keeper_furnace_NotYet
	msgbox Loamcut_EventScript_Keeper_furnace_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_FURNACE
	release
	end

Loamcut_EventScript_Keeper_furnace_NotYet::
	msgbox Loamcut_EventScript_Keeper_furnace_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Loamcut_EventScript_Keeper_furnace_Text_Tell:
	.string "FOREMAN DOUG: The titan\nbreathes under the SLAG ROAD.\nThe stone sits where the\pground is hottest. I told you\nnothing.$"

Loamcut_EventScript_Keeper_furnace_Text_NotYet:
	.string "FOREMAN DOUG: You want to hear\nabout the The Furnace Titan?\nNot yet. Come back when you\pcarry 6 badges.$"

Loamcut_EventScript_Keeper_heroes::
	lock
	faceplayer
	goto_if_unset FLAG_CLUE1_HEROES, Loamcut_EventScript_Keeper_heroes_Stranger
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Loamcut_EventScript_Keeper_heroes_NotYet
	msgbox Loamcut_EventScript_Keeper_heroes_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_HEROES
	release
	end

Loamcut_EventScript_Keeper_heroes_NotYet::
	msgbox Loamcut_EventScript_Keeper_heroes_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Loamcut_EventScript_Keeper_heroes_Stranger::
	msgbox Loamcut_EventScript_Keeper_heroes_Text_Stranger, MSGBOX_DEFAULT
	release
	end

Loamcut_EventScript_Keeper_heroes_Text_Stranger:
	.string "VETERAN KATHRYN: I don't talk\nabout that to strangers. Who\nsent you?$"

Loamcut_EventScript_Keeper_heroes_Text_Tell:
	.string "VETERAN KATHRYN: Sword, shield\nand the dark thing before them\nwait at a stone inside the\pPYRITEHOLLOW walls, by the\nnorth gate. I told you\nnothing.$"

Loamcut_EventScript_Keeper_heroes_Text_NotYet:
	.string "VETERAN KATHRYN: You want to\nhear about the Heroes of the\nOld Oath? Not yet. Come back\pwhen you carry 6 badges.$"

Loamcut_EventScript_Stone_ruin::
	lock
	goto_if_unset FLAG_CLUE_RUIN, Loamcut_EventScript_Stone_ruin_Sealed
	msgbox Loamcut_EventScript_Stone_ruin_Text_Open, MSGBOX_DEFAULT
Loamcut_EventScript_Stone_ruin_Pick::
	dynmultipush ChoosingHall_LegName_WO_CHIEN, 67
	dynmultipush ChoosingHall_LegName_CHIEN_PAO, 68
	dynmultipush ChoosingHall_LegName_TING_LU, 69
	dynmultipush ChoosingHall_LegName_CHI_YU, 70
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Loamcut_EventScript_Stone_ruin_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 67, Loamcut_EventScript_Stone_ruin_Try_WO_CHIEN
	goto_if_eq VAR_TEMP_0, 68, Loamcut_EventScript_Stone_ruin_Try_CHIEN_PAO
	goto_if_eq VAR_TEMP_0, 69, Loamcut_EventScript_Stone_ruin_Try_TING_LU
	goto_if_eq VAR_TEMP_0, 70, Loamcut_EventScript_Stone_ruin_Try_CHI_YU
	goto Loamcut_EventScript_Stone_ruin_Done

Loamcut_EventScript_Stone_ruin_Try_WO_CHIEN::
	setvar VAR_0x8004, SPECIES_WO_CHIEN
	goto_if_set FLAG_LEG_WO_CHIEN, Loamcut_EventScript_Stone_ruin_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Loamcut_EventScript_Stone_ruin_Need_6
	msgbox ChoosingHall_Text_Enter_WO_CHIEN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Loamcut_EventScript_Stone_ruin_Pick
	closemessage
	warp MAP_SANCTUM_WO_CHIEN, 0
	waitstate
	end

Loamcut_EventScript_Stone_ruin_Try_CHIEN_PAO::
	setvar VAR_0x8004, SPECIES_CHIEN_PAO
	goto_if_set FLAG_LEG_CHIEN_PAO, Loamcut_EventScript_Stone_ruin_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Loamcut_EventScript_Stone_ruin_Need_6
	msgbox ChoosingHall_Text_Enter_CHIEN_PAO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Loamcut_EventScript_Stone_ruin_Pick
	closemessage
	warp MAP_SANCTUM_CHIEN_PAO, 0
	waitstate
	end

Loamcut_EventScript_Stone_ruin_Try_TING_LU::
	setvar VAR_0x8004, SPECIES_TING_LU
	goto_if_set FLAG_LEG_TING_LU, Loamcut_EventScript_Stone_ruin_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Loamcut_EventScript_Stone_ruin_Need_6
	msgbox ChoosingHall_Text_Enter_TING_LU, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Loamcut_EventScript_Stone_ruin_Pick
	closemessage
	warp MAP_SANCTUM_TING_LU, 0
	waitstate
	end

Loamcut_EventScript_Stone_ruin_Try_CHI_YU::
	setvar VAR_0x8004, SPECIES_CHI_YU
	goto_if_set FLAG_LEG_CHI_YU, Loamcut_EventScript_Stone_ruin_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Loamcut_EventScript_Stone_ruin_Need_6
	msgbox ChoosingHall_Text_Enter_CHI_YU, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Loamcut_EventScript_Stone_ruin_Pick
	closemessage
	warp MAP_SANCTUM_CHI_YU, 0
	waitstate
	end

Loamcut_EventScript_Stone_ruin_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, Loamcut_EventScript_Stone_ruin_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto Loamcut_EventScript_Stone_ruin_Pick

Loamcut_EventScript_Stone_ruin_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto Loamcut_EventScript_Stone_ruin_Pick

Loamcut_EventScript_Stone_ruin_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto Loamcut_EventScript_Stone_ruin_Pick

Loamcut_EventScript_Stone_ruin_Sealed::
	msgbox Loamcut_EventScript_Stone_ruin_Text_Sealed, MSGBOX_DEFAULT
Loamcut_EventScript_Stone_ruin_Done::
	release
	end

Loamcut_EventScript_Stone_ruin_Need_6::
	msgbox ChoosingHall_Text_Need_6, MSGBOX_DEFAULT
	goto Loamcut_EventScript_Stone_ruin_Pick

Loamcut_EventScript_Stone_ruin_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

Loamcut_EventScript_Stone_ruin_Text_Open:
	.string "The stone remembers the The\nFour Ruins. It hums, and a way\nopens beneath it.$"

Loamcut_EventScript_Keeper_paradox_ancient::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Loamcut_EventScript_Keeper_paradox_ancient_NotYet
	msgbox Loamcut_EventScript_Keeper_paradox_ancient_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_PARADOX_ANCIENT
	release
	end

Loamcut_EventScript_Keeper_paradox_ancient_NotYet::
	msgbox Loamcut_EventScript_Keeper_paradox_ancient_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Loamcut_EventScript_Keeper_paradox_ancient_Text_Tell:
	.string "QUARRYMAN ROGER: Six ancient\nterrors roam north of\nMARLMILLS. They return to a\pstone on the steel road at\ndusk. I told you nothing.$"

Loamcut_EventScript_Keeper_paradox_ancient_Text_NotYet:
	.string "QUARRYMAN ROGER: You want to\nhear about the Ancient Rage?\nNot yet. Come back when you\pcarry 8 badges.$"

Loamcut_EventScript_TareqDefects::
	lock
	faceplayer
	goto_if_unset FLAG_TAREQ_SAW_MAP, Loamcut_EventScript_TareqDefects_Cold
	msgbox Loamcut_EventScript_TareqDefects_Text, MSGBOX_DEFAULT
	special HealPlayerParty
	giveitem ITEM_MAX_REVIVE, 2
	setflag FLAG_TAREQ_DEFECTED
	msgbox Loamcut_EventScript_TareqDefects_Text_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	release
	end

Loamcut_EventScript_TareqDefects_Cold::
	msgbox Loamcut_EventScript_TareqDefects_Text_Cold, MSGBOX_DEFAULT
	release
	end

Loamcut_EventScript_TareqDefects_Text:
	.string "TAREQ tore the Trust badge off his\ncoat and threw it in the slurry.\pTAREQ: I'm done. I'll pay for JUSTIN\nsome other way.\pTANAKA is guarding the rig. Let me\npatch up your team first.$"

Loamcut_EventScript_TareqDefects_Text_After:
	.string "TAREQ: Go. I'll keep his crew busy\nfrom the other side.$"

Loamcut_EventScript_TareqDefects_Text_Cold:
	.string "TAREQ: ...Inspectorate. Move along.$"

SurveyQuest7_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set 0x3D, SurveyQuest7_EventScript_ClerkDone
	goto_if_set 0x3C, SurveyQuest7_EventScript_ClerkReward
	msgbox SurveyQuest7_Text_Ask, MSGBOX_DEFAULT
	release
	end

SurveyQuest7_EventScript_ClerkReward::
	msgbox SurveyQuest7_Text_Thanks, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_L
	setflag 0x3D
	addvar VAR_SURVEY_FILED, 1
	msgbox SurveyQuest7_Text_Filed, MSGBOX_DEFAULT
	release
	end

SurveyQuest7_EventScript_ClerkDone::
	msgbox SurveyQuest7_Text_Done, MSGBOX_DEFAULT
	release
	end

SurveyQuest7_Text_Ask:
	.string "FIELD CLERK: You're BYRON's surveyor?\nI need a reading for the SURVEY LOG.\pThere's a brine gauge out on\nSLAG ROAD.\pIt tracks heat seeping from the slag.\nRead it and come back to me.$"

SurveyQuest7_Text_Thanks:
	.string "That's the reading. BYRON will want\nthis one. Here, for your trouble.$"

SurveyQuest7_Text_Filed:
	.string "Filed in the SURVEY LOG. The CENTER\nboard keeps count of every report.$"

SurveyQuest7_Text_Done:
	.string "Your reading's on file. The ground\nkeeps moving, though.$"


Loamcut_EventScript_FieldSupply::
	finditem ITEM_MAX_POTION
	end
Loamcut_FieldNote:
	.string "Metalworkers' chalk mark: one\nsample coat for a trainer who\pknows where to look.\pStart just outside the Gym.\nWalk two steps west. Search\pthe next tile ahead.$"
