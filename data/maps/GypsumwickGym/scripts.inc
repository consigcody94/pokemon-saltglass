GypsumwickGym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GypsumwickGym_OnTransition
	.byte 0

GypsumwickGym_OnTransition:
	call GypsumwickGym_EventScript_SetFlashLevel
	end

GypsumwickGym_EventScript_SetFlashLevel::
	goto_if_defeated TRAINER_LEADER_MIRIAM, GypsumwickGym_EventScript_SetLightsOn
	call GypsumwickGym_EventScript_CountTrainersDefeated
	copyvar VAR_0x8001, VAR_0x8000
	goto_if_eq VAR_0x8000, 0, GypsumwickGym_EventScript_SetFlashLevel7
	goto_if_eq VAR_0x8000, 1, GypsumwickGym_EventScript_SetFlashLevel6
	goto_if_eq VAR_0x8000, 2, GypsumwickGym_EventScript_SetFlashLevel5
	goto_if_eq VAR_0x8000, 3, GypsumwickGym_EventScript_SetFlashLevel4
	goto_if_eq VAR_0x8000, 4, GypsumwickGym_EventScript_SetFlashLevel3
	goto_if_eq VAR_0x8000, 5, GypsumwickGym_EventScript_SetFlashLevel2
	goto GypsumwickGym_EventScript_SetFlashLevel1

GypsumwickGym_EventScript_SetLightsOn::
	setflashlevel 0
	return

@ Brightest
GypsumwickGym_EventScript_SetFlashLevel1::
	setflashlevel 1
	return

GypsumwickGym_EventScript_SetFlashLevel2::
	setflashlevel 2
	return

GypsumwickGym_EventScript_SetFlashLevel3::
	setflashlevel 3
	return

GypsumwickGym_EventScript_SetFlashLevel4::
	setflashlevel 4
	return

GypsumwickGym_EventScript_SetFlashLevel5::
	setflashlevel 5
	return

GypsumwickGym_EventScript_SetFlashLevel6::
	setflashlevel 6
	return

@ Darkest
GypsumwickGym_EventScript_SetFlashLevel7::
	setflashlevel 7
	return

GypsumwickGym_EventScript_BrightenRoom::
	call GypsumwickGym_EventScript_CountTrainersDefeated
	nop1
	goto_if_eq VAR_0x8000, VAR_0x8001, GypsumwickGym_EventScript_NoLightChange
	copyvar VAR_0x8001, VAR_0x8000
	goto_if_eq VAR_0x8000, 1, GypsumwickGym_EventScript_AnimateFlash1Trainer
	goto_if_eq VAR_0x8000, 2, GypsumwickGym_EventScript_AnimateFlash2Trainers
	goto_if_eq VAR_0x8000, 3, GypsumwickGym_EventScript_AnimateFlash3Trainers
	goto_if_eq VAR_0x8000, 4, GypsumwickGym_EventScript_AnimateFlash4Trainers
	goto_if_eq VAR_0x8000, 5, GypsumwickGym_EventScript_AnimateFlash5Trainers
	goto_if_eq VAR_0x8000, 6, GypsumwickGym_EventScript_AnimateFlash6Trainers

GypsumwickGym_EventScript_NoLightChange::
	return

@ NOTE: A little confusingly, a larger animateflash param value is a smaller flash radius
GypsumwickGym_EventScript_AnimateFlash1Trainer::
	playse SE_SWITCH
	animateflash 6
	call GypsumwickGym_EventScript_SetFlashLevel
	return

GypsumwickGym_EventScript_AnimateFlash2Trainers::
	playse SE_SWITCH
	animateflash 5
	call GypsumwickGym_EventScript_SetFlashLevel
	return

GypsumwickGym_EventScript_AnimateFlash3Trainers::
	playse SE_SWITCH
	animateflash 4
	call GypsumwickGym_EventScript_SetFlashLevel
	return

GypsumwickGym_EventScript_AnimateFlash4Trainers::
	playse SE_SWITCH
	animateflash 3
	call GypsumwickGym_EventScript_SetFlashLevel
	return

GypsumwickGym_EventScript_AnimateFlash5Trainers::
	playse SE_SWITCH
	animateflash 2
	call GypsumwickGym_EventScript_SetFlashLevel
	return

GypsumwickGym_EventScript_AnimateFlash6Trainers::
	playse SE_SWITCH
	animateflash 1
	call GypsumwickGym_EventScript_SetFlashLevel
	return

GypsumwickGym_EventScript_AnimateFlashFullBrightness::
	playse SE_SWITCH
	animateflash 0
	call GypsumwickGym_EventScript_SetFlashLevel
	return

GypsumwickGym_EventScript_CountTrainersDefeated::
	setvar VAR_0x8000, 0
	goto_if_not_defeated TRAINER_OST_STEPHAN, GypsumwickGym_EventScript_CheckJocelyn
	addvar VAR_0x8000, 1
GypsumwickGym_EventScript_CheckJocelyn::
	goto_if_not_defeated TRAINER_OST_TERUYUKI, GypsumwickGym_EventScript_CheckLaura
	addvar VAR_0x8000, 1
GypsumwickGym_EventScript_CheckLaura::
	goto_if_not_defeated TRAINER_OST_CLARA, GypsumwickGym_EventScript_CheckBrenden
	addvar VAR_0x8000, 1
GypsumwickGym_EventScript_CheckBrenden::
	goto_if_not_defeated TRAINER_OST_ALEXIS, GypsumwickGym_EventScript_CheckCristian
	addvar VAR_0x8000, 1
GypsumwickGym_EventScript_CheckCristian::
	goto_if_not_defeated TRAINER_OST_TERRI, GypsumwickGym_EventScript_CheckLilith
	addvar VAR_0x8000, 1
GypsumwickGym_EventScript_CheckLilith::
	goto_if_not_defeated TRAINER_OST_PRATAP, GypsumwickGym_EventScript_StopCountingTrainers
	addvar VAR_0x8000, 1
GypsumwickGym_EventScript_StopCountingTrainers::
	return

GypsumwickGym_EventScript_Brawly::
	trainerbattle_single TRAINER_LEADER_MIRIAM, GypsumwickGym_Text_BrawlyIntro, GypsumwickGym_Text_BrawlyDefeat, GypsumwickGym_EventScript_BrawlyDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, GypsumwickGym_EventScript_BrawlyRematch
	goto_if_unset FLAG_RECEIVED_TM_BULK_UP, GypsumwickGym_EventScript_GiveBulkUp2
	msgbox GypsumwickGym_Text_BrawlyPostBattle, MSGBOX_DEFAULT
	release
	end

GypsumwickGym_EventScript_BrawlyDefeated::
	call GypsumwickGym_EventScript_AnimateFlashFullBrightness
	message GypsumwickGym_Text_ReceivedKnuckleBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox GypsumwickGym_Text_KnuckleBadgeInfoTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_DEWFORD_GYM
	setflag FLAG_BADGE02_GET
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	setvar VAR_0x8008, 2
	call Common_EventScript_SetGymTrainers
	call GypsumwickGym_EventScript_GiveBulkUp
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox GypsumwickGym_Text_RegisteredBrawly, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_BRAWLY_MATCH_CALL
	setvar VAR_ROXANNE_CALL_STEP_COUNTER, 0
	setflag FLAG_ENABLE_ROXANNE_FIRST_CALL
	release
	end

GypsumwickGym_EventScript_GiveBulkUp::
	giveitem ITEM_TM_BULK_UP
	goto_if_eq VAR_RESULT, 0, Common_EventScript_BagIsFull
	msgbox GypsumwickGym_Text_ExplainBulkUp, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_BULK_UP
	return

GypsumwickGym_EventScript_GiveBulkUp2:
	giveitem ITEM_TM_BULK_UP
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	msgbox GypsumwickGym_Text_ExplainBulkUp, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_BULK_UP
	release
	end

GypsumwickGym_EventScript_BrawlyRematch::
	trainerbattle_rematch_double TRAINER_LEADER_MIRIAM, GypsumwickGym_Text_BrawlyPreRematch, GypsumwickGym_Text_BrawlyRematchDefeat, GypsumwickGym_Text_BrawlyRematchNeedTwoMons
	msgbox GypsumwickGym_Text_BrawlyPostRematch, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_EventScript_Takao::
	trainerbattle_single TRAINER_OST_STEPHAN, GypsumwickGym_Text_TakaoIntro, GypsumwickGym_Text_TakaoDefeat, GypsumwickGym_EventScript_TakaoBrightenRoom
	msgbox GypsumwickGym_Text_TakaoPostBattle, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_EventScript_TakaoBrightenRoom::
	call GypsumwickGym_EventScript_BrightenRoom
	release
	end

GypsumwickGym_EventScript_Jocelyn::
	trainerbattle_single TRAINER_OST_TERUYUKI, GypsumwickGym_Text_JocelynIntro, GypsumwickGym_Text_JocelynDefeat, GypsumwickGym_EventScript_JocelynBrightenRoom
	msgbox GypsumwickGym_Text_JocelynPostBattle, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_EventScript_JocelynBrightenRoom::
	call GypsumwickGym_EventScript_BrightenRoom
	release
	end

GypsumwickGym_EventScript_Laura::
	trainerbattle_single TRAINER_OST_CLARA, GypsumwickGym_Text_LauraIntro, GypsumwickGym_Text_LauraDefeat, GypsumwickGym_EventScript_LauraBrightenRoom
	msgbox GypsumwickGym_Text_LauraPostBattle, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_EventScript_LauraBrightenRoom::
	call GypsumwickGym_EventScript_BrightenRoom
	release
	end

GypsumwickGym_EventScript_Brenden::
	trainerbattle_single TRAINER_OST_ALEXIS, GypsumwickGym_Text_BrendenIntro, GypsumwickGym_Text_BrendenDefeat, GypsumwickGym_EventScript_BrendenBrightenRoom
	msgbox GypsumwickGym_Text_BrendenPostBattle, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_EventScript_BrendenBrightenRoom::
	call GypsumwickGym_EventScript_BrightenRoom
	release
	end

GypsumwickGym_EventScript_Cristian::
	trainerbattle_single TRAINER_OST_TERRI, GypsumwickGym_Text_CristianIntro, GypsumwickGym_Text_CristianDefeat, GypsumwickGym_EventScript_CristianBrightenRoom
	msgbox GypsumwickGym_Text_CristianPostBattle, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_EventScript_CristianBrightenRoom::
	call GypsumwickGym_EventScript_BrightenRoom
	release
	end

GypsumwickGym_EventScript_Lilith::
	trainerbattle_single TRAINER_OST_PRATAP, GypsumwickGym_Text_LilithIntro, GypsumwickGym_Text_LilithDefeat, GypsumwickGym_EventScript_LilithBrightenRoom
	msgbox GypsumwickGym_Text_LilithPostBattle, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_EventScript_LilithBrightenRoom::
	call GypsumwickGym_EventScript_BrightenRoom
	release
	end

GypsumwickGym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_DEWFORD_GYM, GypsumwickGym_EventScript_GymGuidePostVictory
	msgbox GypsumwickGym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

GypsumwickGym_EventScript_GymGuidePostVictory::
	msgbox GypsumwickGym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

GypsumwickGym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, GypsumwickGym_EventScript_GymStatueCertified
	goto GypsumwickGym_EventScript_GymStatue
	end

GypsumwickGym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, GypsumwickGym_EventScript_GymStatueCertified
	goto GypsumwickGym_EventScript_GymStatue
	end

GypsumwickGym_EventScript_GymStatueCertified::
	msgbox GypsumwickGym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

GypsumwickGym_EventScript_GymStatue::
	msgbox GypsumwickGym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

GypsumwickGym_Text_GymGuideAdvice:
	.string "Hey, how's it going, CHAMPION-\n"
	.string "bound {PLAYER}?\p"
	.string "DEWFORD's GYM LEADER BRAWLY commands\n"
	.string "FIGHTING-type POKéMON.\p"
	.string "Going against him with NORMAL-type\n"
	.string "POKéMON is asking for trouble.\p"
	.string "FIGHTING POKéMON will lay a serious\n"
	.string "smack down on NORMAL POKéMON,\l"
	.string "so be careful!\p"
	.string "What's worse, the GYM is as dark as\n"
	.string "the ocean floor.\p"
	.string "But it will get brighter after defeating\n"
	.string "the TRAINERS in your way.\p"
	.string "Hey, okay, go for it!$"

GypsumwickGym_Text_GymGuidePostVictory:
	.string "Whoah! It's turned too bright in here!\p"
	.string "Your future is bright, too!$"

GypsumwickGym_Text_TakaoIntro:
	.string "Might is right!\n"
	.string "Come on!$"

GypsumwickGym_Text_TakaoDefeat:
	.string "Not enough power…$"

GypsumwickGym_Text_TakaoPostBattle:
	.string "Your skill overcame my strength!\n"
	.string "Your technique is commendable!$"

GypsumwickGym_Text_JocelynIntro:
	.string "There's no need for BRAWLY to be\n"
	.string "involved!\p"
	.string "I'll crush you!$"

GypsumwickGym_Text_JocelynDefeat:
	.string "But… How?\n"
	.string "How could I lose so easily?$"

GypsumwickGym_Text_JocelynPostBattle:
	.string "I'm not going to waste this loss.\n"
	.string "I'll use it to motivate me to train!\p"
	.string "One day I'll become a GYM LEADER…\p"
	.string "No, I'll become the POKéMON LEAGUE\n"
	.string "CHAMPION!$"

GypsumwickGym_Text_LauraIntro:
	.string "Don't you dare brush me off!\n"
	.string "It's not my fault if you cry!$"

GypsumwickGym_Text_LauraDefeat:
	.string "Waaaaaaah!\n"
	.string "I lost!$"

GypsumwickGym_Text_LauraPostBattle:
	.string "I battle in the dark to make my heart\n"
	.string "stronger.\p"
	.string "But because it's so dark, I can never\n"
	.string "see BRAWLY's face…$"

GypsumwickGym_Text_LilithIntro:
	.string "Ufufu…\n"
	.string "Are you stumbling around in the dark?$"

GypsumwickGym_Text_LilithDefeat:
	.string "Oh, you…\n"
	.string "I don't want to know you!$"

GypsumwickGym_Text_LilithPostBattle:
	.string "You deserve to stay lost and end up\n"
	.string "back at the entrance again!$"

GypsumwickGym_Text_BrendenIntro:
	.string "I'll show you the gumption of\n"
	.string "a sailing man!$"

GypsumwickGym_Text_BrendenDefeat:
	.string "How'd this happen?\n"
	.string "It's not like me to lose this way!$"

GypsumwickGym_Text_BrendenPostBattle:
	.string "Oh, aye! You're worthy of seeing\n"
	.string "our GYM LEADER.$"

GypsumwickGym_Text_CristianIntro:
	.string "If you mean to pass, it has to be\n"
	.string "through me!$"

GypsumwickGym_Text_CristianDefeat:
	.string "Grrrrr!\n"
	.string "Vastly overpowered!$"

GypsumwickGym_Text_CristianPostBattle:
	.string "You win!\n"
	.string "Go after that BADGE!$"

GypsumwickGym_Text_BrawlyIntro:
	.string "I'm BRAWLY!\n"
	.string "DEWFORD's GYM LEADER!\p"
	.string "I've been churned in the rough waves\n"
	.string "of these parts, and I've grown tough\l"
	.string "in the pitch-black cave!\p"
	.string "So you wanted to challenge me?\n"
	.string "Let me see what you're made of!$"

GypsumwickGym_Text_BrawlyDefeat:
	.string "Whoah, wow! You made a much bigger\n"
	.string "splash than I expected!\p"
	.string "You swamped me!\p"
	.string "Okay, you've got me.\n"
	.string "Take this GYM BADGE!$"

GypsumwickGym_Text_ReceivedKnuckleBadge:
	.string "{PLAYER} received the KNUCKLE BADGE\n"
	.string "from BRAWLY.$"

GypsumwickGym_Text_KnuckleBadgeInfoTakeThis:
	.string "The KNUCKLE BADGE makes all POKéMON\n"
	.string "up to Level 30, even those you get in\l"
	.string "trades, obey without question.\p"
	.string "And, you'll be able to use the HM move\n"
	.string "FLASH outside of battle.\p"
	.string "If you'd like, use this TECHNICAL\n"
	.string "MACHINE, too.$"

GypsumwickGym_Text_ExplainBulkUp:
	.string "That TM08 contains BULK UP.\p"
	.string "It's a move that raises both ATTACK\n"
	.string "and DEFENSE stats.\p"
	.string "… … … … … …$"

GypsumwickGym_Text_RegisteredBrawly:
	.string "Registered GYM LEADER BRAWLY\n"
	.string "in the POKéNAV.$"

GypsumwickGym_Text_BrawlyPostBattle:
	.string "I can see your talent becoming a giant\n"
	.string "wave to cause a storm of astonishment\l"
	.string "among TRAINERS one day!$"

GypsumwickGym_Text_GymStatue:
	.string "DEWFORD TOWN POKéMON GYM$"

GypsumwickGym_Text_GymStatueCertified:
	.string "DEWFORD TOWN POKéMON GYM\p"
	.string "BRAWLY'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

GypsumwickGym_Text_BrawlyPreRematch:
	.string "BRAWLY: A wave may draw back, but it\n"
	.string "always returns to the shore.\p"
	.string "A giant wave of a talent like you…\n"
	.string "I knew you would return!\p"
	.string "Show me how much higher\n"
	.string "you've gone!$"

GypsumwickGym_Text_BrawlyRematchDefeat:
	.string "Wow!\n"
	.string "Swamped again!$"

GypsumwickGym_Text_BrawlyPostRematch:
	.string "BRAWLY: Battling is vast and it's deep.\n"
	.string "You can't see the bottom.\l"
	.string "It's just like the sea of HOENN!$"

GypsumwickGym_Text_BrawlyRematchNeedTwoMons:
	.string "BRAWLY: A wave may draw back, but it\n"
	.string "always returns to the shore.\p"
	.string "A giant wave of a talent like you…\n"
	.string "I knew you would return!\p"
	.string "Oh? You only have one POKéMON\n"
	.string "that can battle.\p"
	.string "I'm sorry, but I'd like you to come back\n"
	.string "with at least two POKéMON.$"

GypsumwickGym_EventScript_OstLeader::
	call Night_Gym
	trainerbattle_single TRAINER_LEADER_MIRIAM, GypsumwickGym_Text_OstIntro, GypsumwickGym_Text_OstDefeat, GypsumwickGym_EventScript_OstDefeated, NO_MUSIC
	msgbox GypsumwickGym_Text_OstPost, MSGBOX_DEFAULT
	release
	end

GypsumwickGym_EventScript_OstDefeated::
	message GypsumwickGym_Text_OstBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE06_GET
	setflag FLAG_DEFEATED_DEWFORD_GYM
	giveitem ITEM_TM_SHADOW_BALL
	giveitem ITEM_HM_FLY
	msgbox GypsumwickGym_Text_OstPost, MSGBOX_DEFAULT
	release
	end

GypsumwickGym_EventScript_OstGuide::
	msgbox GypsumwickGym_Text_OstGuide, MSGBOX_NPC
	end

GypsumwickGym_EventScript_OstStatue::
	msgbox GypsumwickGym_Text_OstStatue, MSGBOX_SIGN
	end

GypsumwickGym_Text_OstIntro:
	.string "I am MIRIAM. The glacier remembers everyone who crossed it.\pNow put out the light. Listen.$"

GypsumwickGym_Text_OstDefeat:
	.string "Still here when the dark lifts.$"

GypsumwickGym_Text_OstBadge:
	.string "{PLAYER} received badge number 6\nfrom MIRIAM!$"

GypsumwickGym_Text_OstPost:
	.string "Put that TM to work out there.$"

GypsumwickGym_Text_OstGuide:
	.string "Beat a trainer to widen your light.\nRemember the way back.$"

GypsumwickGym_Text_OstStatue:
	.string "GYPSUMWICK POKeMON GYM\nLEADER: MIRIAM$"

GypsumwickGym_EventScript_STEPHAN::
	trainerbattle_single TRAINER_OST_STEPHAN, GypsumwickGym_Text_STEPHANIntro, GypsumwickGym_Text_STEPHANDefeat
	msgbox GypsumwickGym_Text_STEPHANPost, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_Text_STEPHANIntro:
	.string "MIRIAM's floor is half the fight.\nI'm the other half.$"

GypsumwickGym_Text_STEPHANDefeat:
	.string "Fair enough.$"

GypsumwickGym_Text_STEPHANPost:
	.string "Ice and Ghost. Plan for both.$"

GypsumwickGym_EventScript_TERUYUKI::
	trainerbattle_single TRAINER_OST_TERUYUKI, GypsumwickGym_Text_TERUYUKIIntro, GypsumwickGym_Text_TERUYUKIDefeat
	msgbox GypsumwickGym_Text_TERUYUKIPost, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_Text_TERUYUKIIntro:
	.string "MIRIAM's floor is half the fight.\nI'm the other half.$"

GypsumwickGym_Text_TERUYUKIDefeat:
	.string "Fair enough.$"

GypsumwickGym_Text_TERUYUKIPost:
	.string "Ice and Ghost. Plan for both.$"

GypsumwickGym_EventScript_CLARA::
	trainerbattle_single TRAINER_OST_CLARA, GypsumwickGym_Text_CLARAIntro, GypsumwickGym_Text_CLARADefeat
	msgbox GypsumwickGym_Text_CLARAPost, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_Text_CLARAIntro:
	.string "MIRIAM's floor is half the fight.\nI'm the other half.$"

GypsumwickGym_Text_CLARADefeat:
	.string "Fair enough.$"

GypsumwickGym_Text_CLARAPost:
	.string "Ice and Ghost. Plan for both.$"

GypsumwickGym_EventScript_TERRI::
	trainerbattle_single TRAINER_OST_TERRI, GypsumwickGym_Text_TERRIIntro, GypsumwickGym_Text_TERRIDefeat
	msgbox GypsumwickGym_Text_TERRIPost, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_Text_TERRIIntro:
	.string "MIRIAM's floor is half the fight.\nI'm the other half.$"

GypsumwickGym_Text_TERRIDefeat:
	.string "Fair enough.$"

GypsumwickGym_Text_TERRIPost:
	.string "Ice and Ghost. Plan for both.$"

GypsumwickGym_EventScript_PRATAP::
	trainerbattle_single TRAINER_OST_PRATAP, GypsumwickGym_Text_PRATAPIntro, GypsumwickGym_Text_PRATAPDefeat
	msgbox GypsumwickGym_Text_PRATAPPost, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_Text_PRATAPIntro:
	.string "MIRIAM's floor is half the fight.\nI'm the other half.$"

GypsumwickGym_Text_PRATAPDefeat:
	.string "Fair enough.$"

GypsumwickGym_Text_PRATAPPost:
	.string "Ice and Ghost. Plan for both.$"

GypsumwickGym_EventScript_ALEXIS::
	trainerbattle_single TRAINER_OST_ALEXIS, GypsumwickGym_Text_ALEXISIntro, GypsumwickGym_Text_ALEXISDefeat
	msgbox GypsumwickGym_Text_ALEXISPost, MSGBOX_AUTOCLOSE
	end

GypsumwickGym_Text_ALEXISIntro:
	.string "MIRIAM's floor is half the fight.\nI'm the other half.$"

GypsumwickGym_Text_ALEXISDefeat:
	.string "Fair enough.$"

GypsumwickGym_Text_ALEXISPost:
	.string "Ice and Ghost. Plan for both.$"

