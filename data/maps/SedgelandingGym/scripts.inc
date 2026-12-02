SedgelandingGym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SedgelandingGym_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SedgelandingGym_OnWarp
	.byte 0

SedgelandingGym_OnTransition:
	special RotatingGate_InitPuzzle
	setflag FLAG_TEMP_HIDE_FOLLOWER @ Hide follower bc of rotating gates
	end

SedgelandingGym_OnWarp:
	map_script_2 VAR_TEMP_0, VAR_TEMP_0, SedgelandingGym_EventScript_InitRotatingGates
	.2byte 0

@ NOTE: This rotating gate puzzle makes use of VAR_TEMP_0 - VAR_TEMP_3
SedgelandingGym_EventScript_InitRotatingGates::
	special RotatingGate_InitPuzzleAndGraphics
	end

SedgelandingGym_EventScript_Winona::
	trainerbattle_single TRAINER_LEADER_SHAWN, SedgelandingGym_Text_WinonaIntro, SedgelandingGym_Text_WinonaDefeat, SedgelandingGym_EventScript_WinonaDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, SedgelandingGym_EventScript_WinonaRematch
	goto_if_unset FLAG_RECEIVED_TM_AERIAL_ACE, SedgelandingGym_EventScript_GiveAerialAce2
	msgbox SedgelandingGym_Text_WinonaPostBattle, MSGBOX_DEFAULT
	release
	end

SedgelandingGym_EventScript_WinonaDefeated::
	message SedgelandingGym_Text_ReceivedFeatherBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox SedgelandingGym_Text_ExplainFeatherBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_FORTREE_GYM
	setflag FLAG_BADGE06_GET
	setvar VAR_0x8008, 6
	call Common_EventScript_SetGymTrainers
	call SedgelandingGym_EventScript_GiveAerialAce
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox SedgelandingGym_Text_RegisteredWinona, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WINONA_MATCH_CALL
	setvar VAR_SCOTT_FORTREE_CALL_STEP_COUNTER, 0
	setflag FLAG_SCOTT_CALL_FORTREE_GYM
	release
	end

SedgelandingGym_EventScript_GiveAerialAce2::
	giveitem ITEM_TM_AERIAL_ACE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox SedgelandingGym_Text_ExplainAerialAce, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_AERIAL_ACE
	release
	end

SedgelandingGym_EventScript_GiveAerialAce::
	giveitem ITEM_TM_AERIAL_ACE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox SedgelandingGym_Text_ExplainAerialAce, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_AERIAL_ACE
	return

SedgelandingGym_EventScript_WinonaRematch::
	trainerbattle_rematch_double TRAINER_LEADER_SHAWN, SedgelandingGym_Text_WinonaPreRematch, SedgelandingGym_Text_WinonaRematchDefeat, SedgelandingGym_Text_WinonaRematchNeedTwoMons
	msgbox SedgelandingGym_Text_WinonaPostRematch, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_EventScript_Jared::
	trainerbattle_single TRAINER_OST_PANDORA, SedgelandingGym_Text_JaredIntro, SedgelandingGym_Text_JaredDefeat
	msgbox SedgelandingGym_Text_JaredPostBattle, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_EventScript_Edwardo::
	trainerbattle_single TRAINER_OST_FRANCES, SedgelandingGym_Text_EdwardoIntro, SedgelandingGym_Text_EdwardoDefeat
	msgbox SedgelandingGym_Text_EdwardoPostBattle, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_EventScript_Flint::
	trainerbattle_single TRAINER_OST_SEHYO, SedgelandingGym_Text_FlintIntro, SedgelandingGym_Text_FlintDefeat
	msgbox SedgelandingGym_Text_FlintPostBattle, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_EventScript_Ashley::
	trainerbattle_single TRAINER_OST_SHANE, SedgelandingGym_Text_AshleyIntro, SedgelandingGym_Text_AshleyDefeat
	msgbox SedgelandingGym_Text_AshleyPostBattle, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_EventScript_Humberto::
	trainerbattle_single TRAINER_OST_ERNST, SedgelandingGym_Text_HumbertoIntro, SedgelandingGym_Text_HumbertoDefeat
	msgbox SedgelandingGym_Text_HumbertoPostBattle, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_EventScript_Darius::
	trainerbattle_single TRAINER_OST_NICOLETTE, SedgelandingGym_Text_DariusIntro, SedgelandingGym_Text_DariusDefeat
	msgbox SedgelandingGym_Text_DariusPostBattle, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, SedgelandingGym_EventScript_GymGuidePostVictory
	msgbox SedgelandingGym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

SedgelandingGym_EventScript_GymGuidePostVictory::
	msgbox SedgelandingGym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

SedgelandingGym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, SedgelandingGym_EventScript_GymStatueCertified
	goto SedgelandingGym_EventScript_GymStatue
	end

SedgelandingGym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, SedgelandingGym_EventScript_GymStatueCertified
	goto SedgelandingGym_EventScript_GymStatue
	end

SedgelandingGym_EventScript_GymStatueCertified::
	msgbox SedgelandingGym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

SedgelandingGym_EventScript_GymStatue::
	msgbox SedgelandingGym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

SedgelandingGym_Text_GymGuideAdvice:
	.string "Yo, how's it going, CHAMPION-\n"
	.string "bound {PLAYER}?\p"
	.string "FORTREE GYM LEADER WINONA is\n"
	.string "a master of FLYING-type POKéMON.\p"
	.string "She's waiting at the back of this GYM,\n"
	.string "behind the rotating doors.\p"
	.string "She's waiting for new challengers\n"
	.string "who are trying to take wing!\p"
	.string "Okay, go for it!$"

SedgelandingGym_Text_GymGuidePostVictory:
	.string "You did it!\n"
	.string "You've achieved liftoff!$"

SedgelandingGym_Text_JaredIntro:
	.string "Behold the elegant battle style of\n"
	.string "BIRD POKéMON!$"

SedgelandingGym_Text_JaredDefeat:
	.string "You…\n"
	.string "You're strong…$"

SedgelandingGym_Text_JaredPostBattle:
	.string "A TRAINER has to be smart to keep\n"
	.string "up with unexpected turns of events.\p"
	.string "Do you have the smarts to get to\n"
	.string "our LEADER?$"

SedgelandingGym_Text_EdwardoIntro:
	.string "The lovers of BIRD POKéMON aspire\n"
	.string "to join this GYM.\p"
	.string "As a member of the FORTREE GYM,\n"
	.string "I'm not allowed to lose!$"

SedgelandingGym_Text_EdwardoDefeat:
	.string "It was too much of a load for me\n"
	.string "to bear…$"

SedgelandingGym_Text_EdwardoPostBattle:
	.string "The world is huge, and there are\n"
	.string "countless tough TRAINERS.\p"
	.string "I'm going to keep training and make\n"
	.string "myself even stronger.$"

SedgelandingGym_Text_FlintIntro:
	.string "There's no need for WINONA, our GYM\n"
	.string "LEADER, to deal with you!\p"
	.string "I'm plenty good enough for you!$"

SedgelandingGym_Text_FlintDefeat:
	.string "WINONA, I…\n"
	.string "I lost!$"

SedgelandingGym_Text_FlintPostBattle:
	.string "WINONA is cute and she's strong.\n"
	.string "She's the ultimate LEADER!\p"
	.string "Blush…$"

SedgelandingGym_Text_AshleyIntro:
	.string "WINONA taught me personally!\n"
	.string "You can't beat me easily!$"

SedgelandingGym_Text_AshleyDefeat:
	.string "I was beaten…$"

SedgelandingGym_Text_AshleyPostBattle:
	.string "Thanks to WINONA, the people of\n"
	.string "FORTREE can live without fear.$"

SedgelandingGym_Text_HumbertoIntro:
	.string "When WINONA takes to battle, her face\n"
	.string "shines with beautiful determination…\p"
	.string "I'm not letting you witness that\n"
	.string "lovely sight!$"

SedgelandingGym_Text_HumbertoDefeat:
	.string "Urk!\n"
	.string "I couldn't stop you.$"

SedgelandingGym_Text_HumbertoPostBattle:
	.string "You'd better watch it!\n"
	.string "Don't get distracted staring at WINONA\l"
	.string "or you'll go crashing down in a heap!$"

SedgelandingGym_Text_DariusIntro:
	.string "You'd better know that there are all\n"
	.string "sorts of FLYING-type POKéMON.\p"
	.string "You do know that, right?$"

SedgelandingGym_Text_DariusDefeat:
	.string "You seem to know your stuff!$"

SedgelandingGym_Text_DariusPostBattle:
	.string "Sure, you beat me all right.\n"
	.string "But you'd better watch it! Our LEADER\l"
	.string "WINONA's POKéMON are all business.$"

SedgelandingGym_Text_WinonaIntro:
	.string "I am WINONA. I am the LEADER of\n"
	.string "the FORTREE POKéMON GYM.\p"
	.string "I have become one with BIRD POKéMON\n"
	.string "and have soared the skies…\p"
	.string "However grueling the battle, we have\n"
	.string "triumphed with grace…\p"
	.string "Witness the elegant choreography\n"
	.string "of BIRD POKéMON and I!$"

SedgelandingGym_Text_WinonaDefeat:
	.string "Never before have I seen a TRAINER\n"
	.string "command POKéMON with more grace\l"
	.string "than I…\p"
	.string "In recognition of your prowess,\n"
	.string "I present to you this GYM BADGE.$"

SedgelandingGym_Text_ReceivedFeatherBadge:
	.string "{PLAYER} received the FEATHER BADGE\n"
	.string "from WINONA.$"

SedgelandingGym_Text_ExplainFeatherBadgeTakeThis:
	.string "With the FEATHER BADGE, all POKéMON up\n"
	.string "to LV 70, even those received through\l"
	.string "trades, will obey your every command.\p"
	.string "You will also be able to use\n"
	.string "the HM move FLY outside of battle.\p"
	.string "And this…\n"
	.string "This is a gift from me.$"

SedgelandingGym_Text_ExplainAerialAce:
	.string "TM40 contains AERIAL ACE.\p"
	.string "Its speed…\n"
	.string "No POKéMON should be able to avoid it.\p"
	.string "… … … … … …$"

SedgelandingGym_Text_RegisteredWinona:
	.string "Registered GYM LEADER WINONA\n"
	.string "in the POKéNAV.$"

SedgelandingGym_Text_WinonaPostBattle:
	.string "Though I fell to you, I will remain\n"
	.string "devoted to BIRD POKéMON.$"

SedgelandingGym_Text_GymStatue:
	.string "FORTREE CITY POKéMON GYM$"

SedgelandingGym_Text_GymStatueCertified:
	.string "FORTREE CITY POKéMON GYM\p"
	.string "WINONA'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

SedgelandingGym_Text_WinonaPreRematch:
	.string "WINONA: We humans can never escape\n"
	.string "gravity's pull on the ground.\p"
	.string "But by striving for excellence,\n"
	.string "we have the power to soar!\p"
	.string "You have scaled the pinnacle as\n"
	.string "the reigning CHAMPION.\p"
	.string "Please, allow me to see your power\n"
	.string "at full flight!$"

SedgelandingGym_Text_WinonaRematchDefeat:
	.string "I failed to reach your height again…$"

SedgelandingGym_Text_WinonaPostRematch:
	.string "WINONA: Even though I have lost,\n"
	.string "the wings of my heart remain unbroken.\p"
	.string "I can rise and soar again and\n"
	.string "yet again.\p"
	.string "I am convinced of it!$"

SedgelandingGym_Text_WinonaRematchNeedTwoMons:
	.string "WINONA: We humans can never escape\n"
	.string "gravity's pull on the ground.\p"
	.string "But by striving for excellence,\n"
	.string "we have the power to soar!\p"
	.string "You have scaled the pinnacle as\n"
	.string "the reigning CHAMPION.\p"
	.string "Please, allow me to see your power\n"
	.string "at full flight!\p"
	.string "Oh, no… Do you have but one\n"
	.string "POKéMON with you?\p"
	.string "Please return with two POKéMON\n"
	.string "at the very least.$"

SedgelandingGym_EventScript_OstLeader::
	trainerbattle_single TRAINER_LEADER_SHAWN, SedgelandingGym_Text_OstIntro, SedgelandingGym_Text_OstDefeat, SedgelandingGym_EventScript_OstDefeated, NO_MUSIC
	msgbox SedgelandingGym_Text_OstPost, MSGBOX_DEFAULT
	release
	end

SedgelandingGym_EventScript_OstDefeated::
	message SedgelandingGym_Text_OstBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE04_GET
	setflag FLAG_DEFEATED_FORTREE_GYM
	giveitem ITEM_TM_SLUDGE_BOMB
	msgbox SedgelandingGym_Text_OstPost, MSGBOX_DEFAULT
	release
	end

SedgelandingGym_EventScript_OstGuide::
	msgbox SedgelandingGym_Text_OstGuide, MSGBOX_NPC
	end

SedgelandingGym_EventScript_OstStatue::
	msgbox SedgelandingGym_Text_OstStatue, MSGBOX_SIGN
	end

SedgelandingGym_Text_OstIntro:
	.string "I am SHAWN. The bog feeds everything that is patient.\pNothing in my bog grows alone.$"

SedgelandingGym_Text_OstDefeat:
	.string "Look at that. New growth.$"

SedgelandingGym_Text_OstBadge:
	.string "{PLAYER} received badge number 4\nfrom SHAWN!$"

SedgelandingGym_Text_OstPost:
	.string "Put that TM to work out there.$"

SedgelandingGym_Text_OstGuide:
	.string "Push a gate at its tip to turn it.\nThe post in the middle stays put.$"

SedgelandingGym_Text_OstStatue:
	.string "SEDGELANDING POKeMON GYM\nLEADER: SHAWN$"

SedgelandingGym_EventScript_PANDORA::
	trainerbattle_single TRAINER_OST_PANDORA, SedgelandingGym_Text_PANDORAIntro, SedgelandingGym_Text_PANDORADefeat
	msgbox SedgelandingGym_Text_PANDORAPost, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_Text_PANDORAIntro:
	.string "SHAWN's floor is half the fight.\nI'm the other half.$"

SedgelandingGym_Text_PANDORADefeat:
	.string "Fair enough.$"

SedgelandingGym_Text_PANDORAPost:
	.string "Poison and Grass. Plan for both.$"

SedgelandingGym_EventScript_SEHYO::
	trainerbattle_single TRAINER_OST_SEHYO, SedgelandingGym_Text_SEHYOIntro, SedgelandingGym_Text_SEHYODefeat
	msgbox SedgelandingGym_Text_SEHYOPost, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_Text_SEHYOIntro:
	.string "SHAWN's floor is half the fight.\nI'm the other half.$"

SedgelandingGym_Text_SEHYODefeat:
	.string "Fair enough.$"

SedgelandingGym_Text_SEHYOPost:
	.string "Poison and Grass. Plan for both.$"

SedgelandingGym_EventScript_SHANE::
	trainerbattle_single TRAINER_OST_SHANE, SedgelandingGym_Text_SHANEIntro, SedgelandingGym_Text_SHANEDefeat
	msgbox SedgelandingGym_Text_SHANEPost, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_Text_SHANEIntro:
	.string "SHAWN's floor is half the fight.\nI'm the other half.$"

SedgelandingGym_Text_SHANEDefeat:
	.string "Fair enough.$"

SedgelandingGym_Text_SHANEPost:
	.string "Poison and Grass. Plan for both.$"

SedgelandingGym_EventScript_FRANCES::
	trainerbattle_single TRAINER_OST_FRANCES, SedgelandingGym_Text_FRANCESIntro, SedgelandingGym_Text_FRANCESDefeat
	msgbox SedgelandingGym_Text_FRANCESPost, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_Text_FRANCESIntro:
	.string "SHAWN's floor is half the fight.\nI'm the other half.$"

SedgelandingGym_Text_FRANCESDefeat:
	.string "Fair enough.$"

SedgelandingGym_Text_FRANCESPost:
	.string "Poison and Grass. Plan for both.$"

SedgelandingGym_EventScript_ERNST::
	trainerbattle_single TRAINER_OST_ERNST, SedgelandingGym_Text_ERNSTIntro, SedgelandingGym_Text_ERNSTDefeat
	msgbox SedgelandingGym_Text_ERNSTPost, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_Text_ERNSTIntro:
	.string "SHAWN's floor is half the fight.\nI'm the other half.$"

SedgelandingGym_Text_ERNSTDefeat:
	.string "Fair enough.$"

SedgelandingGym_Text_ERNSTPost:
	.string "Poison and Grass. Plan for both.$"

SedgelandingGym_EventScript_NICOLETTE::
	trainerbattle_single TRAINER_OST_NICOLETTE, SedgelandingGym_Text_NICOLETTEIntro, SedgelandingGym_Text_NICOLETTEDefeat
	msgbox SedgelandingGym_Text_NICOLETTEPost, MSGBOX_AUTOCLOSE
	end

SedgelandingGym_Text_NICOLETTEIntro:
	.string "SHAWN's floor is half the fight.\nI'm the other half.$"

SedgelandingGym_Text_NICOLETTEDefeat:
	.string "Fair enough.$"

SedgelandingGym_Text_NICOLETTEPost:
	.string "Poison and Grass. Plan for both.$"

