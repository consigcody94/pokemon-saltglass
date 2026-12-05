CobaltreachTown_MapScripts::
	.byte 0

CobaltreachTown_EventScript_Smelterman::
	msgbox CobaltreachTown_EventScript_Smelterman_Text, MSGBOX_NPC
	end

CobaltreachTown_EventScript_Smelterman_Text:
	.string "BORE-LOCK ONE sits right over\nthe smelter district.\pWhen it vents, the whole street\nrings like a bell.$"

CobaltreachTown_EventScript_Woman::
	msgbox CobaltreachTown_EventScript_Woman_Text, MSGBOX_NPC
	end

CobaltreachTown_EventScript_Woman_Text:
	.string "RAJIV runs the foundry shifts and\nthe gym. He sleeps in neither.$"

CobaltreachTown_EventScript_TownSign::
	msgbox CobaltreachTown_EventScript_TownSign_Text, MSGBOX_SIGN
	goto_if_set FLAG_UNUSED_0x26A, CobaltreachTown_FieldNote_Done
	msgbox CobaltreachTown_FieldNote, MSGBOX_SIGN
CobaltreachTown_FieldNote_Done:
	end

CobaltreachTown_EventScript_TownSign_Text:
	.string "COBALTREACH\nSmelter town. Gym: RAJIV$"

CobaltreachTown_EventScript_Keeper_beasts::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, CobaltreachTown_EventScript_Keeper_beasts_NotYet
	msgbox CobaltreachTown_EventScript_Keeper_beasts_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE1_BEASTS
	release
	end

CobaltreachTown_EventScript_Keeper_beasts_NotYet::
	msgbox CobaltreachTown_EventScript_Keeper_beasts_Text_NotYet, MSGBOX_DEFAULT
	release
	end

CobaltreachTown_EventScript_Keeper_beasts_Text_Tell:
	.string "SHIFT BOSS GRANT: The Rift\nBeasts? I only know half of\nit. Find RANGER JELSKE in\pSEDGELANDING and say I sent\nyou.$"

CobaltreachTown_EventScript_Keeper_beasts_Text_NotYet:
	.string "SHIFT BOSS GRANT: You want to\nhear about the Rift Beasts?\nNot yet. Come back when you\pcarry 4 badges.$"

CobaltreachTown_EventScript_Keeper_moon::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, CobaltreachTown_EventScript_Keeper_moon_NotYet
	msgbox CobaltreachTown_EventScript_Keeper_moon_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_MOON
	release
	end

CobaltreachTown_EventScript_Keeper_moon_NotYet::
	msgbox CobaltreachTown_EventScript_Keeper_moon_Text_NotYet, MSGBOX_DEFAULT
	release
	end

CobaltreachTown_EventScript_Keeper_moon_Text_Tell:
	.string "NIGHT WATCH HAL: Salt\nofferings are left at a stone\non the high ledge of PUMICE\pTERRACE. She walks there after\nmidnight. I told you nothing.$"

CobaltreachTown_EventScript_Keeper_moon_Text_NotYet:
	.string "NIGHT WATCH HAL: You want to\nhear about the Moon Warden?\nNot yet. Come back when you\pcarry 4 badges.$"

SurveyQuest3_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set 0x35, SurveyQuest3_EventScript_ClerkDone
	goto_if_set 0x34, SurveyQuest3_EventScript_ClerkReward
	msgbox SurveyQuest3_Text_Ask, MSGBOX_DEFAULT
	release
	end

SurveyQuest3_EventScript_ClerkReward::
	msgbox SurveyQuest3_Text_Thanks, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET
	setflag 0x35
	addvar VAR_SURVEY_FILED, 1
	msgbox SurveyQuest3_Text_Filed, MSGBOX_DEFAULT
	release
	end

SurveyQuest3_EventScript_ClerkDone::
	msgbox SurveyQuest3_Text_Done, MSGBOX_DEFAULT
	release
	end

SurveyQuest3_Text_Ask:
	.string "FIELD CLERK: You're BYRON's surveyor?\nI need a reading for the SURVEY LOG.\pThere's a brine gauge out on\nthe coast road north.\pIt tracks salt creeping into the canal.\nRead it and come back to me.$"

SurveyQuest3_Text_Thanks:
	.string "That's the reading. BYRON will want\nthis one. Here, for your trouble.$"

SurveyQuest3_Text_Filed:
	.string "Filed in the SURVEY LOG. The CENTER\nboard keeps count of every report.$"

SurveyQuest3_Text_Done:
	.string "Your reading's on file. The ground\nkeeps moving, though.$"


CobaltreachTown_EventScript_FieldSupply::
	finditem ITEM_GREAT_BALL
	end
CobaltreachTown_FieldNote:
	.string "Hall lost property: an Ether\nrolled out of the examiner's\pbag. Nobody saw a thing.\nEverybody signed the slip.\pStart just outside the hall.\nWalk three steps west. Search\pthe next tile ahead.$"
