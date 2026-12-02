BasaltholmGym_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BasaltholmGym_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, BasaltholmGym_OnResume
	map_script MAP_SCRIPT_ON_LOAD, BasaltholmGym_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, BasaltholmGym_OnTransition
	.byte 0

BasaltholmGym_OnTransition:
	setvar VAR_ICE_STEP_COUNT, 1
	end

BasaltholmGym_OnResume:
	setstepcallback STEP_CB_SOOTOPOLIS_ICE
	end

BasaltholmGym_OnLoad:
	call BasaltholmGym_EventScript_CheckSetStairMetatiles
	special SetSootopolisGymCrackedIceMetatiles
	end

BasaltholmGym_EventScript_CheckSetStairMetatiles::
	goto_if_lt VAR_ICE_STEP_COUNT, 8, BasaltholmGym_EventScript_StopCheckingStairs  @ All stairs ice
	goto_if_lt VAR_ICE_STEP_COUNT, 28, BasaltholmGym_EventScript_OpenFirstStairs
	goto_if_lt VAR_ICE_STEP_COUNT, 67, BasaltholmGym_EventScript_OpenFirstAndSecondStairs
	setmetatile 8, 4, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 5, METATILE_SootopolisGym_Stairs, FALSE
BasaltholmGym_EventScript_OpenFirstAndSecondStairs::
	setmetatile 8, 10, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 11, METATILE_SootopolisGym_Stairs, FALSE
BasaltholmGym_EventScript_OpenFirstStairs::
	setmetatile 8, 15, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 16, METATILE_SootopolisGym_Stairs, FALSE
BasaltholmGym_EventScript_StopCheckingStairs::
	return

BasaltholmGym_OnFrame:
	map_script_2 VAR_ICE_STEP_COUNT, 8, BasaltholmGym_EventScript_UnlockFirstStairs
	map_script_2 VAR_ICE_STEP_COUNT, 28, BasaltholmGym_EventScript_UnlockSecondStairs
	map_script_2 VAR_ICE_STEP_COUNT, 67, BasaltholmGym_EventScript_UnlockThirdStairs
	map_script_2 VAR_ICE_STEP_COUNT, 0, BasaltholmGym_EventScript_FallThroughIce
	.2byte 0

BasaltholmGym_EventScript_UnlockFirstStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call BasaltholmGym_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

BasaltholmGym_EventScript_UnlockSecondStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call BasaltholmGym_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

BasaltholmGym_EventScript_UnlockThirdStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call BasaltholmGym_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

BasaltholmGym_EventScript_FallThroughIce::
	lockall
	delay 20
	applymovement LOCALID_PLAYER, BasaltholmGym_Movement_FallThroughIce
	waitmovement 0
	playse SE_FALL
	delay 60
	warphole MAP_BASALTHOLM_GYM_B1_F
	waitstate
	end

BasaltholmGym_Movement_FallThroughIce:
	set_invisible
	step_end

BasaltholmGym_EventScript_Juan::
	trainerbattle_single TRAINER_LEADER_SHERRI, BasaltholmGym_Text_JuanIntro, BasaltholmGym_Text_JuanDefeat, BasaltholmGym_EventScript_JuanDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, BasaltholmGym_EventScript_JuanRematch
	goto_if_unset FLAG_RECEIVED_TM_WATER_PULSE, BasaltholmGym_EventScript_GiveWaterPulse2
	goto_if_unset FLAG_BADGE06_GET, BasaltholmGym_EventScript_GoGetFortreeBadge
	msgbox BasaltholmGym_Text_JuanPostBattle, MSGBOX_DEFAULT
	release
	end

BasaltholmGym_EventScript_JuanDefeated::
	message BasaltholmGym_Text_ReceivedRainBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox BasaltholmGym_Text_ExplainRainBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_SOOTOPOLIS_GYM
	setflag FLAG_BADGE08_GET
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE
	setvar VAR_SOOTOPOLIS_CITY_STATE, 6
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_MAN_1
	setvar VAR_0x8008, 8
	call Common_EventScript_SetGymTrainers
	call BasaltholmGym_EventScript_GiveWaterPulse
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox BasaltholmGym_Text_RegisteredJuan, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_JUAN_MATCH_CALL
	release
	end

BasaltholmGym_EventScript_GiveWaterPulse::
	giveitem ITEM_TM_WATER_PULSE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox BasaltholmGym_Text_ExplainWaterPulse, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	return

BasaltholmGym_EventScript_GiveWaterPulse2::
	giveitem ITEM_TM_WATER_PULSE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox BasaltholmGym_Text_ExplainWaterPulse, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	release
	end

BasaltholmGym_EventScript_GoGetFortreeBadge::
	msgbox BasaltholmGym_Text_GoGetFortreeBadge, MSGBOX_DEFAULT
	release
	end

BasaltholmGym_EventScript_JuanRematch::
	trainerbattle_rematch_double TRAINER_LEADER_SHERRI, BasaltholmGym_Text_JuanPreRematch, BasaltholmGym_Text_JuanRematchDefeat, BasaltholmGym_Text_JuanRematchNeedTwoMons
	msgbox BasaltholmGym_Text_JuanPostRematch, MSGBOX_AUTOCLOSE
	end

BasaltholmGym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SOOTOPOLIS_GYM, BasaltholmGym_EventScript_GymGuidePostVictory
	msgbox BasaltholmGym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

BasaltholmGym_EventScript_GymGuidePostVictory::
	msgbox BasaltholmGym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

BasaltholmGym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, BasaltholmGym_EventScript_GymStatueCertified
	goto BasaltholmGym_EventScript_GymStatue
	end

BasaltholmGym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, BasaltholmGym_EventScript_GymStatueCertified
	goto BasaltholmGym_EventScript_GymStatue
	end

BasaltholmGym_EventScript_GymStatueCertified::
	msgbox BasaltholmGym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

BasaltholmGym_EventScript_GymStatue::
	msgbox BasaltholmGym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

BasaltholmGym_Text_GymGuideAdvice:
	.string "Yo! How's it going, CHAMPION-\n"
	.string "bound {PLAYER}?\p"
	.string "SOOTOPOLIS's GYM LEADER JUAN is\n"
	.string "a master of WATER-type POKéMON.\p"
	.string "And, to get to JUAN, an icy floor\n"
	.string "will hamper your progress…\p"
	.string "Listen, I'm sorry, but that's all the\n"
	.string "advice that I have for you.\p"
	.string "The rest of the way, you have to\n"
	.string "go for it yourself!$"

BasaltholmGym_Text_GymGuidePostVictory:
	.string "Yow! You've beaten even JUAN, who\n"
	.string "was supposedly the best in all HOENN!\p"
	.string "Okay! Check out your TRAINER CARD.\p"
	.string "If you've gotten all the BADGES, you're\n"
	.string "set for the POKéMON LEAGUE challenge!$"

BasaltholmGym_Text_JuanIntro:
	.string "Let me ask you.\n"
	.string "Did you know?\l"
	.string "Ah, I should not be so coy.\p"
	.string "It was I who taught WALLACE everything\n"
	.string "there is to know about POKéMON.\p"
	.string "Once, I had given up my position as\n"
	.string "the GYM LEADER.\p"
	.string "In my place, I had entrusted WALLACE\n"
	.string "with the GYM.\p"
	.string "However, a compelling reason arose for\n"
	.string "me to make a comeback.\p"
	.string "Ah, but enough chatter.\n"
	.string "Let us begin our match, shall we?\p"
	.string "Please, you shall bear witness to\n"
	.string "our artistry.\p"
	.string "A grand illusion of water sculpted\n"
	.string "by POKéMON and myself!$"

@ NOTE: This defeat text actually causes a buffer overflow. It's about 50 bytes too long for
@ the gDisplayedStringBattle buffer that it's put into, and it stomps all over the gBattleTextBuffs
@ after, as well as the otherwise unused array after that. One wonders if that's the reason for
@ the existence of that unused array of ints.
BasaltholmGym_Text_JuanDefeat:
	.string "Ahahaha, excellent!\n"
	.string "Very well, you are the winner.\p"
	.string "From you, I sense the brilliant shine\n"
	.string "of skill that will overcome all.\p"
	.string "However, compared with me or even\n"
	.string "WALLACE, you are lacking in elegance.\p"
	.string "Perhaps I should make you a loan\n"
	.string "of my outfit?\p"
	.string "… … … … … …\n"
	.string "… … … … … …\p"
	.string "Hahaha, I merely jest!\p"
	.string "Rather than my clothes, I shall reward\n"
	.string "you with this, the RAIN BADGE!$"

BasaltholmGym_Text_ReceivedRainBadge:
	.string "{PLAYER} received the RAIN BADGE\n"
	.string "from JUAN.$"

BasaltholmGym_Text_ExplainRainBadgeTakeThis:
	.string "Having the RAIN BADGE shall assure you\n"
	.string "the full obedience of all your POKéMON\l"
	.string "to your every command.\p"
	.string "The RAIN BADGE also allows the use\n"
	.string "of the HM move WATERFALL to scale\l"
	.string "walls of cascading water.\p"
	.string "And, so that you never forget the\n"
	.string "battle we shared, take this…$"

BasaltholmGym_Text_ExplainWaterPulse:
	.string "The TECHNICAL MACHINE I handed you\n"
	.string "contains WATER PULSE.\p"
	.string "In use, it will occasionally confuse\n"
	.string "the target with ultrasonic waves.\p"
	.string "… … … … … …$"

BasaltholmGym_Text_RegisteredJuan:
	.string "Registered GYM LEADER JUAN\n"
	.string "in the POKéNAV.$"

BasaltholmGym_Text_JuanPostBattle:
	.string "The TRAINERS who have gathered all\n"
	.string "the GYM BADGES of HOENN should make\l"
	.string "way to the ultimate destination.\p"
	.string "The POKéMON LEAGUE.\p"
	.string "Travel to the easternmost reaches\n"
	.string "of HOENN, to the island EVER GRANDE.\p"
	.string "There, you shall find the POKéMON\n"
	.string "LEAGUE.$"

BasaltholmGym_Text_GoGetFortreeBadge:
	.string "There remains but one BADGE to\n"
	.string "obtain in HOENN.\p"
	.string "If you wish to challenge the POKéMON\n"
	.string "LEAGUE, you must obtain the last\l"
	.string "BADGE from the GYM in FORTREE.$"

BasaltholmGym_Text_GymStatue:
	.string "SOOTOPOLIS CITY POKéMON GYM$"

BasaltholmGym_Text_GymStatueCertified:
	.string "SOOTOPOLIS CITY POKéMON GYM\p"
	.string "JUAN'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

BasaltholmGym_Text_JuanPreRematch:
	.string "JUAN: Ah, this GYM had returned to its\n"
	.string "usual state of serenity…\p"
	.string "But our young typhoon has returned\n"
	.string "to put us to the test again!\p"
	.string "Well, my friend, most certainly!\p"
	.string "I shall be delighted to dance with you\n"
	.string "as often as you wish!$"

BasaltholmGym_Text_JuanRematchDefeat:
	.string "Ahahaha, you are the winner!\n"
	.string "You have defeated me again!$"

BasaltholmGym_Text_JuanPostRematch:
	.string "JUAN: If I told you to become my\n"
	.string "apprentice, you will refuse, I am sure.\p"
	.string "I would like to make a gift of my coat\n"
	.string "to you.\p"
	.string "But again, you will refuse.\n"
	.string "I imagine that to be so.\p"
	.string "And that, my friend, is a certain sign\n"
	.string "of nobility!$"

BasaltholmGym_Text_JuanRematchNeedTwoMons:
	.string "JUAN: Ah, this GYM had returned to its\n"
	.string "usual state of serenity…\p"
	.string "But our young typhoon has returned\n"
	.string "to put us to the test again!\p"
	.string "Well, my friend, most certainly!\n"
	.string "I shall be delighted to dance with you…\p"
	.string "Ah, no, no, no.\n"
	.string "You have with you but one POKéMON.\p"
	.string "I wish that you would return with\n"
	.string "two, perhaps more, POKéMON, please.$"


BasaltholmGym_EventScript_OstLeader::
	trainerbattle_single TRAINER_LEADER_SHERRI, BasaltholmGym_Text_OstIntro, BasaltholmGym_Text_OstDefeat, BasaltholmGym_EventScript_OstDefeated, NO_MUSIC
	msgbox BasaltholmGym_Text_OstPost, MSGBOX_DEFAULT
	release
	end

BasaltholmGym_EventScript_OstDefeated::
	message BasaltholmGym_Text_OstBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE03_GET
	setflag FLAG_DEFEATED_SOOTOPOLIS_GYM
	giveitem ITEM_TM_WATER_PULSE
	giveitem ITEM_HM_SURF
	msgbox BasaltholmGym_Text_OstPost, MSGBOX_DEFAULT
	release
	end

BasaltholmGym_EventScript_OstGuide::
	msgbox BasaltholmGym_Text_OstGuide, MSGBOX_NPC
	end

BasaltholmGym_EventScript_OstStatue::
	msgbox BasaltholmGym_Text_OstStatue, MSGBOX_SIGN
	end

BasaltholmGym_Text_OstIntro:
	.string "I am SHERRI. I keep the locks that keep this harbor alive.\pHear that crack? Stand your ground.$"

BasaltholmGym_Text_OstDefeat:
	.string "Even the tide gives ground.$"

BasaltholmGym_Text_OstBadge:
	.string "{PLAYER} received badge number 3\nfrom SHERRI!$"

BasaltholmGym_Text_OstPost:
	.string "Put that TM to work out there.$"

BasaltholmGym_Text_OstGuide:
	.string "Cross every thin ice tile once.\nSave the stairs for last.$"

BasaltholmGym_Text_OstStatue:
	.string "BASALTHOLM POKeMON GYM\nLEADER: SHERRI$"

