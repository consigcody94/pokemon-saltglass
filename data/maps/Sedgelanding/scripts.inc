Sedgelanding_MapScripts::
	.byte 0

Sedgelanding_EventScript_Local1::
	msgbox Sedgelanding_EventScript_Local1_Text, MSGBOX_NPC
	end

Sedgelanding_EventScript_Local1_Text:
	.string "Peatfire meets in the reed-bogs.\nYou didn't hear that from me.$"

Sedgelanding_EventScript_Local2::
	msgbox Sedgelanding_EventScript_Local2_Text, MSGBOX_NPC
	end

Sedgelanding_EventScript_Local2_Text:
	.string "The bog glows at night.$"

Sedgelanding_EventScript_Sign::
	msgbox Sedgelanding_Text_Sign, MSGBOX_SIGN
	goto_if_set FLAG_UNUSED_0x26E, Sedgelanding_FieldNote_Done
	msgbox Sedgelanding_FieldNote, MSGBOX_SIGN
Sedgelanding_FieldNote_Done:
	end

Sedgelanding_Text_Sign:
	.string "SEDGELANDING$"

Sedgelanding_EventScript_Giles::
	msgbox Sedgelanding_EventScript_Giles_Text, MSGBOX_NPC
	end

Sedgelanding_EventScript_Giles_Text:
	.string "GILES FRANCOIS. Peatfire, if you\nwant a name for it.\pWe cut pipes so the outer towns\nkeep their water. Sometimes the\lwrong people get hurt.\pI hate that. I do it anyway.$"

Sedgelanding_EventScript_Keeper_beasts::
	lock
	faceplayer
	goto_if_unset FLAG_CLUE1_BEASTS, Sedgelanding_EventScript_Keeper_beasts_Stranger
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, Sedgelanding_EventScript_Keeper_beasts_NotYet
	msgbox Sedgelanding_EventScript_Keeper_beasts_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_BEASTS
	release
	end

Sedgelanding_EventScript_Keeper_beasts_NotYet::
	msgbox Sedgelanding_EventScript_Keeper_beasts_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Sedgelanding_EventScript_Keeper_beasts_Stranger::
	msgbox Sedgelanding_EventScript_Keeper_beasts_Text_Stranger, MSGBOX_DEFAULT
	release
	end

Sedgelanding_EventScript_Keeper_beasts_Text_Stranger:
	.string "RANGER JELSKE: I don't talk\nabout that to strangers. Who\nsent you?$"

Sedgelanding_EventScript_Keeper_beasts_Text_Tell:
	.string "RANGER JELSKE: Follow the\nscorch marks north of the bog\nroad east of TALCLOCK. The\prunners rest by a stone in the\nreeds. I told you nothing.$"

Sedgelanding_EventScript_Keeper_beasts_Text_NotYet:
	.string "RANGER JELSKE: You want to\nhear about the Rift Beasts?\nNot yet. Come back when you\pcarry 4 badges.$"

Sedgelanding_EventScript_Stone_lakes::
	lock
	goto_if_unset FLAG_CLUE_LAKES, Sedgelanding_EventScript_Stone_lakes_Sealed
	msgbox Sedgelanding_EventScript_Stone_lakes_Text_Open, MSGBOX_DEFAULT
Sedgelanding_EventScript_Stone_lakes_Pick::
	dynmultipush ChoosingHall_LegName_UXIE, 20
	dynmultipush ChoosingHall_LegName_MESPRIT, 21
	dynmultipush ChoosingHall_LegName_AZELF, 22
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Sedgelanding_EventScript_Stone_lakes_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 20, Sedgelanding_EventScript_Stone_lakes_Try_UXIE
	goto_if_eq VAR_TEMP_0, 21, Sedgelanding_EventScript_Stone_lakes_Try_MESPRIT
	goto_if_eq VAR_TEMP_0, 22, Sedgelanding_EventScript_Stone_lakes_Try_AZELF
	goto Sedgelanding_EventScript_Stone_lakes_Done

Sedgelanding_EventScript_Stone_lakes_Try_UXIE::
	setvar VAR_0x8004, SPECIES_UXIE
	goto_if_set FLAG_LEG_UXIE, Sedgelanding_EventScript_Stone_lakes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, Sedgelanding_EventScript_Stone_lakes_Need_3
	msgbox ChoosingHall_Text_Enter_UXIE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sedgelanding_EventScript_Stone_lakes_Pick
	closemessage
	warp MAP_SANCTUM_UXIE, 0
	waitstate
	end

Sedgelanding_EventScript_Stone_lakes_Try_MESPRIT::
	setvar VAR_0x8004, SPECIES_MESPRIT
	goto_if_set FLAG_LEG_MESPRIT, Sedgelanding_EventScript_Stone_lakes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, Sedgelanding_EventScript_Stone_lakes_Need_3
	msgbox ChoosingHall_Text_Enter_MESPRIT, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sedgelanding_EventScript_Stone_lakes_Pick
	closemessage
	warp MAP_SANCTUM_MESPRIT, 0
	waitstate
	end

Sedgelanding_EventScript_Stone_lakes_Try_AZELF::
	setvar VAR_0x8004, SPECIES_AZELF
	goto_if_set FLAG_LEG_AZELF, Sedgelanding_EventScript_Stone_lakes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, Sedgelanding_EventScript_Stone_lakes_Need_3
	msgbox ChoosingHall_Text_Enter_AZELF, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sedgelanding_EventScript_Stone_lakes_Pick
	closemessage
	warp MAP_SANCTUM_AZELF, 0
	waitstate
	end

Sedgelanding_EventScript_Stone_lakes_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, Sedgelanding_EventScript_Stone_lakes_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto Sedgelanding_EventScript_Stone_lakes_Pick

Sedgelanding_EventScript_Stone_lakes_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto Sedgelanding_EventScript_Stone_lakes_Pick

Sedgelanding_EventScript_Stone_lakes_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto Sedgelanding_EventScript_Stone_lakes_Pick

Sedgelanding_EventScript_Stone_lakes_Sealed::
	msgbox Sedgelanding_EventScript_Stone_lakes_Text_Sealed, MSGBOX_DEFAULT
Sedgelanding_EventScript_Stone_lakes_Done::
	release
	end

Sedgelanding_EventScript_Stone_lakes_Need_3::
	msgbox ChoosingHall_Text_Need_3, MSGBOX_DEFAULT
	goto Sedgelanding_EventScript_Stone_lakes_Pick

Sedgelanding_EventScript_Stone_lakes_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

Sedgelanding_EventScript_Stone_lakes_Text_Open:
	.string "The stone remembers the Lake\nSpirits. It hums, and a way\nopens beneath it.$"

Sedgelanding_EventScript_Keeper_swords::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, Sedgelanding_EventScript_Keeper_swords_NotYet
	msgbox Sedgelanding_EventScript_Keeper_swords_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_SWORDS
	release
	end

Sedgelanding_EventScript_Keeper_swords_NotYet::
	msgbox Sedgelanding_EventScript_Keeper_swords_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Sedgelanding_EventScript_Keeper_swords_Text_Tell:
	.string "STEWARD STEPHAN: The last\nsafehouse is a stone off the\nold power road east of\pSEDGELANDING. Say the oath,\nand the knights will test you.\nI told you nothing.$"

Sedgelanding_EventScript_Keeper_swords_Text_NotYet:
	.string "STEWARD STEPHAN: You want to\nhear about the Swords of\nJustice? Not yet. Come back\pwhen you carry 4 badges.$"

SurveyQuest5_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set 0x39, SurveyQuest5_EventScript_ClerkDone
	goto_if_set 0x38, SurveyQuest5_EventScript_ClerkReward
	msgbox SurveyQuest5_Text_Ask, MSGBOX_DEFAULT
	release
	end

SurveyQuest5_EventScript_ClerkReward::
	msgbox SurveyQuest5_Text_Thanks, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_CAPSULE
	setflag 0x39
	addvar VAR_SURVEY_FILED, 1
	msgbox SurveyQuest5_Text_Filed, MSGBOX_DEFAULT
	release
	end

SurveyQuest5_EventScript_ClerkDone::
	msgbox SurveyQuest5_Text_Done, MSGBOX_DEFAULT
	release
	end

SurveyQuest5_Text_Ask:
	.string "FIELD CLERK: You're BYRON's surveyor?\nI need a reading for the SURVEY LOG.\pThere's a brine gauge out on\nthe mill road east.\pIt tracks pressure under the reed beds.\nRead it and come back to me.$"

SurveyQuest5_Text_Thanks:
	.string "That's the reading. BYRON will want\nthis one. Here, for your trouble.$"

SurveyQuest5_Text_Filed:
	.string "Filed in the SURVEY LOG. The CENTER\nboard keeps count of every report.$"

SurveyQuest5_Text_Done:
	.string "Your reading's on file. The ground\nkeeps moving, though.$"


Sedgelanding_EventScript_FieldSupply::
	finditem ITEM_FULL_HEAL
	end
Sedgelanding_FieldNote:
	.string "Seed exchange: a gardener left\none Miracle Seed for the next\ppair of muddy boots.\pStart just outside the Mart.\nWalk three steps east. Search\pthe next tile ahead.$"
