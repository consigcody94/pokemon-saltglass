GalenabarrowGym_MapScripts::
	.byte 0

GalenabarrowGym_EventScript_Margot::
	trainerbattle_single TRAINER_LEADER_MARGOT, GalenabarrowGym_Text_MargotIntro, GalenabarrowGym_Text_MargotDefeat, GalenabarrowGym_EventScript_MargotDefeated, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_ROCK_TOMB, GalenabarrowGym_EventScript_GiveTM
	msgbox GalenabarrowGym_Text_MargotPost, MSGBOX_DEFAULT
	release
	end

GalenabarrowGym_EventScript_MargotDefeated::
	message GalenabarrowGym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox GalenabarrowGym_Text_BadgeInfo, MSGBOX_DEFAULT
	setflag FLAG_BADGE01_GET
	setvar VAR_OSTERRA_STORY_STATE, 6
	goto GalenabarrowGym_EventScript_GiveTM
	end

GalenabarrowGym_EventScript_GiveTM::
	giveitem ITEM_TM_ROCK_TOMB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_ROCK_TOMB
	msgbox GalenabarrowGym_Text_ExplainTM, MSGBOX_DEFAULT
	release
	end

GalenabarrowGym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, GalenabarrowGym_EventScript_GymGuideDone
	msgbox GalenabarrowGym_Text_GuideAdvice, MSGBOX_DEFAULT
	release
	end

GalenabarrowGym_EventScript_GymGuideDone::
	msgbox GalenabarrowGym_Text_GuideDone, MSGBOX_DEFAULT
	release
	end

GalenabarrowGym_EventScript_StatueLeft::
GalenabarrowGym_EventScript_StatueRight::
	msgbox GalenabarrowGym_Text_Statue, MSGBOX_SIGN
	end

GalenabarrowGym_EventScript_Nicolas::
	trainerbattle_single TRAINER_OST_NICOLAS, GalenabarrowGym_Text_NicolasIntro, GalenabarrowGym_Text_NicolasDefeat
	msgbox GalenabarrowGym_Text_NicolasPost, MSGBOX_AUTOCLOSE
	end

GalenabarrowGym_Text_NicolasIntro:
	.string "Quarry hands fight dirty.\nGood luck.$"

GalenabarrowGym_Text_NicolasDefeat:
	.string "Dusted.$"

GalenabarrowGym_Text_NicolasPost:
	.string "MARGOT teaches us to wait for\nthe stone to show its grain.$"

GalenabarrowGym_EventScript_Jerald::
	trainerbattle_single TRAINER_OST_JERALD, GalenabarrowGym_Text_JeraldIntro, GalenabarrowGym_Text_JeraldDefeat
	msgbox GalenabarrowGym_Text_JeraldPost, MSGBOX_AUTOCLOSE
	end

GalenabarrowGym_Text_JeraldIntro:
	.string "Rock beats a lot of things!$"

GalenabarrowGym_Text_JeraldDefeat:
	.string "Rock beat me instead.$"

GalenabarrowGym_Text_JeraldPost:
	.string "Grass and water. Remember those.$"

GalenabarrowGym_EventScript_Pratt::
	trainerbattle_single TRAINER_OST_PRATT, GalenabarrowGym_Text_PrattIntro, GalenabarrowGym_Text_PrattDefeat
	msgbox GalenabarrowGym_Text_PrattPost, MSGBOX_AUTOCLOSE
	end

GalenabarrowGym_Text_PrattIntro:
	.string "I cut stone all day. I can\nhandle you.$"

GalenabarrowGym_Text_PrattDefeat:
	.string "Cut down to size.$"

GalenabarrowGym_Text_PrattPost:
	.string "Beat MARGOT and the east road\nopens for you.$"

GalenabarrowGym_Text_MargotIntro:
	.string "I am MARGOT. I run the quarry\nand this gym.\pYou cleared the clamp off my\nspring. I owe you for that.\pBut the badge is earned in here.\nShow me your grain.$"

GalenabarrowGym_Text_MargotDefeat:
	.string "Solid. Not a flaw in it.$"

GalenabarrowGym_Text_ReceivedBadge:
	.string "{PLAYER} received the GALENA BADGE\nfrom MARGOT!$"

GalenabarrowGym_Text_BadgeInfo:
	.string "The GALENA BADGE raises your\nPokemon's attack and lets you\nuse CUT outside battle.\pThe Trust will be back. Take\nthis too.$"

GalenabarrowGym_Text_ExplainTM:
	.string "That is ROCK TOMB. It slows what\nit hits with falling stone.\pHead west to PUMICE TERRACE.\nCOBALTREACH is beyond it.$"

GalenabarrowGym_Text_MargotPost:
	.string "West is the way to COBALTREACH.\nRAJIV runs a hot gym. Be ready.$"

GalenabarrowGym_Text_GuideAdvice:
	.string "Rock types hit hard but fall to\nWater and Grass.\pNacli, Anorith, and a Growlithe.\nWatch her Rock Tomb.$"

GalenabarrowGym_Text_GuideDone:
	.string "You did it! That clamp was no\nmatch for you.$"

GalenabarrowGym_Text_Statue:
	.string "GALENABARROW GYM\nQuarry Master MARGOT's hall$"

