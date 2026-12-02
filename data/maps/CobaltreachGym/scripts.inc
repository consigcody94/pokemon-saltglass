CobaltreachGym_MapScripts::
	.byte 0

CobaltreachGym_EventScript_Rajiv::
	trainerbattle_single TRAINER_LEADER_RAJIV, CobaltreachGym_Text_RajivIntro, CobaltreachGym_Text_RajivDefeat, CobaltreachGym_EventScript_RajivDefeated, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_OVERHEAT, CobaltreachGym_EventScript_GiveTM
	msgbox CobaltreachGym_Text_RajivPost, MSGBOX_DEFAULT
	release
	end

CobaltreachGym_EventScript_RajivDefeated::
	message CobaltreachGym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox CobaltreachGym_Text_BadgeInfo, MSGBOX_DEFAULT
	setflag FLAG_BADGE02_GET
	setvar VAR_OSTERRA_STORY_STATE, 9
	goto CobaltreachGym_EventScript_GiveTM
	end

CobaltreachGym_EventScript_GiveTM::
	giveitem ITEM_TM_FLAMETHROWER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_OVERHEAT
	msgbox CobaltreachGym_Text_ExplainTM, MSGBOX_DEFAULT
	release
	end

CobaltreachGym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, CobaltreachGym_EventScript_GymGuideDone
	msgbox CobaltreachGym_Text_GuideAdvice, MSGBOX_DEFAULT
	release
	end

CobaltreachGym_EventScript_GymGuideDone::
	msgbox CobaltreachGym_Text_GuideDone, MSGBOX_DEFAULT
	release
	end

CobaltreachGym_EventScript_Mwa::
	trainerbattle_single TRAINER_OST_MWA, CobaltreachGym_Text_MwaIntro, CobaltreachGym_Text_MwaDefeat
	msgbox CobaltreachGym_Text_MwaPost, MSGBOX_AUTOCLOSE
	end

CobaltreachGym_Text_MwaIntro:
	.string "The foundry floor is no place\nfor a visitor.$"

CobaltreachGym_Text_MwaDefeat:
	.string "Cooled right off.$"

CobaltreachGym_Text_MwaPost:
	.string "Rajiv counts every ingot twice.$"

CobaltreachGym_EventScript_Karen::
	trainerbattle_single TRAINER_OST_KAREN, CobaltreachGym_Text_KarenIntro, CobaltreachGym_Text_KarenDefeat
	msgbox CobaltreachGym_Text_KarenPost, MSGBOX_AUTOCLOSE
	end

CobaltreachGym_Text_KarenIntro:
	.string "I tune the casting molds. I\ncan tune you too.$"

CobaltreachGym_Text_KarenDefeat:
	.string "Cracked down the middle.$"

CobaltreachGym_Text_KarenPost:
	.string "Watch for Steel in his team.$"

CobaltreachGym_EventScript_Srinivasan::
	trainerbattle_single TRAINER_OST_SRINIVASAN, CobaltreachGym_Text_SrinivasanIntro, CobaltreachGym_Text_SrinivasanDefeat
	msgbox CobaltreachGym_Text_SrinivasanPost, MSGBOX_AUTOCLOSE
	end

CobaltreachGym_Text_SrinivasanIntro:
	.string "I stoke the furnace. I do not\nlose heat.$"

CobaltreachGym_Text_SrinivasanDefeat:
	.string "I lost my heat.$"

CobaltreachGym_Text_SrinivasanPost:
	.string "Water puts the fire out. So does\nlosing to a rookie.$"

CobaltreachGym_Text_RajivIntro:
	.string "I am RAJIV. I run the smelter\nand the shift roster.\pThe Trust wants my workers to\nstay inside the lines. I said no.\pProve you can hold the line\nwhen the pressure rises.$"

CobaltreachGym_Text_RajivDefeat:
	.string "Good. You held.$"

CobaltreachGym_Text_ReceivedBadge:
	.string "{PLAYER} received the SLAG BADGE\nfrom RAJIV!$"

CobaltreachGym_Text_BadgeInfo:
	.string "The SLAG BADGE lets Pokemon up\nto level 22 obey you without\nquestion.\pTake this. Use it well.$"

CobaltreachGym_Text_ExplainTM:
	.string "That is FLAMETHROWER. Watch the\nblast radius around Steel types.$"

CobaltreachGym_Text_RajivPost:
	.string "TALCLOCK is the next stop.\nThe Trust is locking it down.$"

CobaltreachGym_Text_GuideAdvice:
	.string "Fire and Steel, hot and hard.\nWater and Ground are your friends.$"

CobaltreachGym_Text_GuideDone:
	.string "Two badges! The basin needs more\nlike you.$"

