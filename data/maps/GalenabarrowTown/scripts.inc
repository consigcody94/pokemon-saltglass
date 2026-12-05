GalenabarrowTown_MapScripts::
	.byte 0

GalenabarrowTown_EventScript_Miner::
	msgbox GalenabarrowTown_EventScript_Miner_Text, MSGBOX_NPC
	end

GalenabarrowTown_EventScript_Miner_Text:
	.string "The cisterns are bone dry.\pMARGOT has the whole quarry crew\nlooking for the cause.$"

GalenabarrowTown_EventScript_Woman::
	msgbox GalenabarrowTown_EventScript_Woman_Text, MSGBOX_NPC
	end

GalenabarrowTown_EventScript_Woman_Text:
	.string "We cut stone here for thirty\nyears. Water was never the\nproblem.$"

GalenabarrowTown_EventScript_TownSign::
	msgbox GalenabarrowTown_EventScript_TownSign_Text, MSGBOX_SIGN
	goto_if_set FLAG_UNUSED_0x267, GalenabarrowTown_FieldNote_Done
	msgbox GalenabarrowTown_FieldNote, MSGBOX_SIGN
GalenabarrowTown_FieldNote_Done:
	end

GalenabarrowTown_EventScript_TownSign_Text:
	.string "GALENABARROW\nQuarry town. Gym: MARGOT$"

GalenabarrowTown_EventScript_MineSign::
	msgbox GalenabarrowTown_EventScript_MineSign_Text, MSGBOX_SIGN
	end

GalenabarrowTown_EventScript_MineSign_Text:
	.string "GALENA SEAM WORKS\nAuthorized crews only$"

GalenabarrowTown_EventScript_GymGuard::
	msgbox GalenabarrowTown_EventScript_GymGuard_Text, MSGBOX_NPC
	end

GalenabarrowTown_EventScript_GymGuard_Text:
	.string "The gym is shut. MARGOT is down\nthe mine, hunting for the leak.\pTry the GALENA SEAM WORKS.\nThe clamp is somewhere in there.$"

GalenabarrowTown_EventScript_Keeper_plates::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, GalenabarrowTown_EventScript_Keeper_plates_NotYet
	msgbox GalenabarrowTown_EventScript_Keeper_plates_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE1_PLATES
	release
	end

GalenabarrowTown_EventScript_Keeper_plates_NotYet::
	msgbox GalenabarrowTown_EventScript_Keeper_plates_Text_NotYet, MSGBOX_DEFAULT
	release
	end

GalenabarrowTown_EventScript_Keeper_plates_Text_Tell:
	.string "SCHOLAR RENU: The The Six\nPlates? I only know half of\nit. Find CLERK BRENT in\pPYRITEHOLLOW and say I sent\nyou.$"

GalenabarrowTown_EventScript_Keeper_plates_Text_NotYet:
	.string "SCHOLAR RENU: You want to hear\nabout the The Six Plates? Not\nyet. Come back when you carry\p5 badges.$"

GalenabarrowTown_EventScript_Keeper_lakes::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, GalenabarrowTown_EventScript_Keeper_lakes_NotYet
	msgbox GalenabarrowTown_EventScript_Keeper_lakes_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_LAKES
	release
	end

GalenabarrowTown_EventScript_Keeper_lakes_NotYet::
	msgbox GalenabarrowTown_EventScript_Keeper_lakes_Text_NotYet, MSGBOX_DEFAULT
	release
	end

GalenabarrowTown_EventScript_Keeper_lakes_Text_Tell:
	.string "GRAN KUSUM: Three pits flooded\nin the bog west of\nSEDGELANDING. The stone there\phums when you think too hard.\nI told you nothing.$"

GalenabarrowTown_EventScript_Keeper_lakes_Text_NotYet:
	.string "GRAN KUSUM: You want to hear\nabout the Lake Spirits? Not\nyet. Come back when you carry\p3 badges.$"

SurveyQuest2_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set 0x33, SurveyQuest2_EventScript_ClerkDone
	goto_if_set 0x32, SurveyQuest2_EventScript_ClerkReward
	msgbox SurveyQuest2_Text_Ask, MSGBOX_DEFAULT
	release
	end

SurveyQuest2_EventScript_ClerkReward::
	msgbox SurveyQuest2_Text_Thanks, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP
	setflag 0x33
	addvar VAR_SURVEY_FILED, 1
	msgbox SurveyQuest2_Text_Filed, MSGBOX_DEFAULT
	release
	end

SurveyQuest2_EventScript_ClerkDone::
	msgbox SurveyQuest2_Text_Done, MSGBOX_DEFAULT
	release
	end

SurveyQuest2_Text_Ask:
	.string "FIELD CLERK: You're BYRON's surveyor?\nI need a reading for the SURVEY LOG.\pThere's a brine gauge out on\nPUMICE TERRACE.\pIt tracks ash in the terrace springs.\nRead it and come back to me.$"

SurveyQuest2_Text_Thanks:
	.string "That's the reading. BYRON will want\nthis one. Here, for your trouble.$"

SurveyQuest2_Text_Filed:
	.string "Filed in the SURVEY LOG. The CENTER\nboard keeps count of every report.$"

SurveyQuest2_Text_Done:
	.string "Your reading's on file. The ground\nkeeps moving, though.$"


GalenabarrowTown_EventScript_FieldSupply::
	finditem ITEM_ESCAPE_ROPE
	end
GalenabarrowTown_FieldNote:
	.string "Miner's tally: rope at the\nseam mouth. A spare Great Ball\pfell off the last shop order.\pStart just outside the Mart.\nWalk three steps east. Search\pthe next tile ahead.$"
