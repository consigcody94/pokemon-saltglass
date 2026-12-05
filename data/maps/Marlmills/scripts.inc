Marlmills_MapScripts::
	.byte 0

Marlmills_EventScript_Local1::
	msgbox Marlmills_EventScript_Local1_Text, MSGBOX_NPC
	end

Marlmills_EventScript_Local1_Text:
	.string "JUSTIN is in the Respiratory Ward.\nHis brother visits every evening.$"

Marlmills_EventScript_Local2::
	msgbox Marlmills_EventScript_Local2_Text, MSGBOX_NPC
	end

Marlmills_EventScript_Local2_Text:
	.string "Every light in Osterra runs\nthrough Marlmills.$"

Marlmills_EventScript_Sign::
	msgbox Marlmills_Text_Sign, MSGBOX_SIGN
	goto_if_set FLAG_UNUSED_0x270, Marlmills_FieldNote_Done
	msgbox Marlmills_FieldNote, MSGBOX_SIGN
Marlmills_FieldNote_Done:
	end

Marlmills_Text_Sign:
	.string "MARLMILLS$"

Marlmills_EventScript_Tareq::
	lock
	faceplayer
	call Night_Tareq
	goto_if_set FLAG_UNUSED_0x028, Marlmills_EventScript_TareqDone
	msgbox Marlmills_Text_TareqIntro, MSGBOX_DEFAULT
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 0, Marlmills_EventScript_TGrass
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 2, Marlmills_EventScript_TWater
	trainerbattle_no_intro TRAINER_TAREQ_MARLMILLS_FIRE, Marlmills_Text_TareqDefeat
	goto Marlmills_EventScript_TareqAfter
Marlmills_EventScript_TGrass::
	trainerbattle_no_intro TRAINER_TAREQ_MARLMILLS_GRASS, Marlmills_Text_TareqDefeat
	goto Marlmills_EventScript_TareqAfter
Marlmills_EventScript_TWater::
	trainerbattle_no_intro TRAINER_TAREQ_MARLMILLS_WATER, Marlmills_Text_TareqDefeat
	goto Marlmills_EventScript_TareqAfter
Marlmills_EventScript_TareqAfter::
	setflag FLAG_UNUSED_0x028
	msgbox Marlmills_Text_TareqAfter, MSGBOX_DEFAULT
	release
	end
Marlmills_EventScript_TareqDone::
	msgbox Marlmills_Text_TareqAfter, MSGBOX_DEFAULT
	release
	end

Marlmills_Text_TareqIntro:
	.string "TAREQ: I'm Commander TANAKA's aide\nnow. JUSTIN is upstairs in the ward.\pI don't get to stop and talk.\nSo let's do the other thing.$"

Marlmills_Text_TareqDefeat:
	.string "...Every time.$"

Marlmills_Text_TareqAfter:
	.string "TAREQ: There's a map in TANAKA's\noffice. SILTBARROW is crossed out.\pI need to know what it means\nbefore I decide anything.$"

Marlmills_EventScript_Keeper_origin::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Marlmills_EventScript_Keeper_origin_NotYet
	msgbox Marlmills_EventScript_Keeper_origin_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE1_ORIGIN
	release
	end

Marlmills_EventScript_Keeper_origin_NotYet::
	msgbox Marlmills_EventScript_Keeper_origin_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Marlmills_EventScript_Keeper_origin_Text_Tell:
	.string "ORDERLY AMY: The The Annex\nProject? I only know half of\nit. Find DR. VENKATA in\pLOAMCUT and say I sent you.$"

Marlmills_EventScript_Keeper_origin_Text_NotYet:
	.string "ORDERLY AMY: You want to hear\nabout the The Annex Project?\nNot yet. Come back when you\pcarry 8 badges.$"

Marlmills_EventScript_Keeper_dream::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, Marlmills_EventScript_Keeper_dream_NotYet
	msgbox Marlmills_EventScript_Keeper_dream_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_DREAM
	release
	end

Marlmills_EventScript_Keeper_dream_NotYet::
	msgbox Marlmills_EventScript_Keeper_dream_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Marlmills_EventScript_Keeper_dream_Text_Tell:
	.string "SMELTER HAND TAL: Two glints\ndrift over the LANTERN CAYS in\nthe EAST SEA. The stone there\pis warm even at night. I told\nyou nothing.$"

Marlmills_EventScript_Keeper_dream_Text_NotYet:
	.string "SMELTER HAND TAL: You want to\nhear about the Dream Pair? Not\nyet. Come back when you carry\p5 badges.$"

Marlmills_EventScript_Keeper_forces::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, Marlmills_EventScript_Keeper_forces_NotYet
	msgbox Marlmills_EventScript_Keeper_forces_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_FORCES
	release
	end

Marlmills_EventScript_Keeper_forces_NotYet::
	msgbox Marlmills_EventScript_Keeper_forces_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Marlmills_EventScript_Keeper_forces_Text_Tell:
	.string "FORECASTER PATRICE: Wind,\nthunder and soil quarrel over\na stone on the dusty road east\pof MARLMILLS. I told you\nnothing.$"

Marlmills_EventScript_Keeper_forces_Text_NotYet:
	.string "FORECASTER PATRICE: You want\nto hear about the Forces of\nNature? Not yet. Come back\pwhen you carry 5 badges.$"

Marlmills_EventScript_Stone_nullproj::
	lock
	goto_if_unset FLAG_CLUE_NULLPROJ, Marlmills_EventScript_Stone_nullproj_Sealed
	msgbox Marlmills_EventScript_Stone_nullproj_Text_Open, MSGBOX_DEFAULT
Marlmills_EventScript_Stone_nullproj_Pick::
	dynmultipush ChoosingHall_LegName_TYPE_NULL, 48
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Marlmills_EventScript_Stone_nullproj_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 48, Marlmills_EventScript_Stone_nullproj_Try_TYPE_NULL
	goto Marlmills_EventScript_Stone_nullproj_Done

Marlmills_EventScript_Stone_nullproj_Try_TYPE_NULL::
	setvar VAR_0x8004, SPECIES_TYPE_NULL
	goto_if_set FLAG_LEG_TYPE_NULL, Marlmills_EventScript_Stone_nullproj_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, Marlmills_EventScript_Stone_nullproj_Need_4
	msgbox ChoosingHall_Text_Enter_TYPE_NULL, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Marlmills_EventScript_Stone_nullproj_Pick
	closemessage
	warp MAP_SANCTUM_TYPE_NULL, 0
	waitstate
	end

Marlmills_EventScript_Stone_nullproj_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, Marlmills_EventScript_Stone_nullproj_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto Marlmills_EventScript_Stone_nullproj_Pick

Marlmills_EventScript_Stone_nullproj_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto Marlmills_EventScript_Stone_nullproj_Pick

Marlmills_EventScript_Stone_nullproj_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto Marlmills_EventScript_Stone_nullproj_Pick

Marlmills_EventScript_Stone_nullproj_Sealed::
	msgbox Marlmills_EventScript_Stone_nullproj_Text_Sealed, MSGBOX_DEFAULT
Marlmills_EventScript_Stone_nullproj_Done::
	release
	end

Marlmills_EventScript_Stone_nullproj_Need_4::
	msgbox ChoosingHall_Text_Need_4, MSGBOX_DEFAULT
	goto Marlmills_EventScript_Stone_nullproj_Pick

Marlmills_EventScript_Stone_nullproj_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

Marlmills_EventScript_Stone_nullproj_Text_Open:
	.string "The stone remembers the Type:\nNull. It hums, and a way opens\nbeneath it.$"

Marlmills_EventScript_Keeper_heroes::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Marlmills_EventScript_Keeper_heroes_NotYet
	msgbox Marlmills_EventScript_Keeper_heroes_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE1_HEROES
	release
	end

Marlmills_EventScript_Keeper_heroes_NotYet::
	msgbox Marlmills_EventScript_Keeper_heroes_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Marlmills_EventScript_Keeper_heroes_Text_Tell:
	.string "SHOP STEWARD TRAVIS: The\nHeroes of the Old Oath? I only\nknow half of it. Find VETERAN\pKATHRYN in LOAMCUT and say I\nsent you.$"

Marlmills_EventScript_Keeper_heroes_Text_NotYet:
	.string "SHOP STEWARD TRAVIS: You want\nto hear about the Heroes of\nthe Old Oath? Not yet. Come\pback when you carry 6 badges.$"

SurveyQuest6_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set 0x3B, SurveyQuest6_EventScript_ClerkDone
	goto_if_set 0x3A, SurveyQuest6_EventScript_ClerkReward
	msgbox SurveyQuest6_Text_Ask, MSGBOX_DEFAULT
	release
	end

SurveyQuest6_EventScript_ClerkReward::
	msgbox SurveyQuest6_Text_Thanks, MSGBOX_DEFAULT
	giveitem ITEM_BIG_NUGGET
	setflag 0x3B
	addvar VAR_SURVEY_FILED, 1
	msgbox SurveyQuest6_Text_Filed, MSGBOX_DEFAULT
	release
	end

SurveyQuest6_EventScript_ClerkDone::
	msgbox SurveyQuest6_Text_Done, MSGBOX_DEFAULT
	release
	end

SurveyQuest6_Text_Ask:
	.string "FIELD CLERK: You're BYRON's surveyor?\nI need a reading for the SURVEY LOG.\pThere's a brine gauge out on\nthe loam road east.\pIt tracks the hum in the mill floors.\nRead it and come back to me.$"

SurveyQuest6_Text_Thanks:
	.string "That's the reading. BYRON will want\nthis one. Here, for your trouble.$"

SurveyQuest6_Text_Filed:
	.string "Filed in the SURVEY LOG. The CENTER\nboard keeps count of every report.$"

SurveyQuest6_Text_Done:
	.string "Your reading's on file. The ground\nkeeps moving, though.$"


Marlmills_EventScript_FieldSupply::
	finditem ITEM_MAGNET
	end
Marlmills_FieldNote:
	.string "Ward night book: keep one Max\nEther in reserve. The day\pshift keeps moving the key.\pStart just outside the Center.\nWalk three steps east. Search\pthe next tile ahead.$"
