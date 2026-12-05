SiltbarrowTown_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SiltbarrowTown_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SiltbarrowTown_OnWarp
	.byte 0

SiltbarrowTown_OnWarp:
	map_script_2 VAR_OSTERRA_STORY_STATE, 0, SiltbarrowTown_EventScript_HidePlayer
	.2byte 0

SiltbarrowTown_EventScript_HidePlayer::
	hideobjectat OBJ_EVENT_ID_PLAYER, MAP_SILTBARROW_TOWN
	end

SiltbarrowTown_OnFrame:
	map_script_2 VAR_OSTERRA_STORY_STATE, 0, SiltbarrowTown_EventScript_Arrival
	.2byte 0

@ The salt-hauler comes in from the east, stops at the platform, and backs out the way it came
@ (single dead-end line). Object 8 = hopper, 9 = locomotive (leading, facing west), 10 = passenger coach.
SiltbarrowTown_EventScript_Arrival::
	lockall
	delay 30
	addobject 9
	playse SE_TRUCK_MOVE
	applymovement 9, SiltbarrowTown_Movement_LocoLead
	waitmovement 9
	addobject 10
	applymovement 9, SiltbarrowTown_Movement_LocoLead
	applymovement 10, SiltbarrowTown_Movement_LocoLead
	waitmovement 9
	addobject 8
	applymovement 8, SiltbarrowTown_Movement_TrainIn
	applymovement 9, SiltbarrowTown_Movement_TrainIn
	applymovement 10, SiltbarrowTown_Movement_TrainIn
	waitmovement 9
	special StopTrainSound
	playse SE_TRUCK_STOP
	waitse
	delay 20
	msgbox SiltbarrowTown_Text_Narration, MSGBOX_DEFAULT
	closemessage
	showobjectat OBJ_EVENT_ID_PLAYER, MAP_SILTBARROW_TOWN
	playse SE_LEDGE
	applymovement OBJ_EVENT_ID_PLAYER, SiltbarrowTown_Movement_StepOff
	waitmovement 0
	delay 30
	playse SE_TRUCK_MOVE
	applymovement 8, SiltbarrowTown_Movement_TrainOut
	applymovement 9, SiltbarrowTown_Movement_TrainOut
	applymovement 10, SiltbarrowTown_Movement_TrainOut
	waitmovement 9
	removeobject 8
	removeobject 9
	removeobject 10
	special StopTrainSound
	setflag FLAG_HIDE_SILT_TRAIN
	delay 20
	applymovement 1, SiltbarrowTown_Movement_VivekApproach
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, SiltbarrowTown_Movement_FaceLeft
	waitmovement 0
	msgbox SiltbarrowTown_Text_VivekWelcome, MSGBOX_DEFAULT
	setflag FLAG_SYS_B_DASH
	playfanfare MUS_OBTAIN_ITEM
	message SiltbarrowTown_Text_GotShoes
	waitmessage
	waitfanfare
	msgbox SiltbarrowTown_Text_VivekSendOff, MSGBOX_DEFAULT
	setvar VAR_OSTERRA_STORY_STATE, 1
	releaseall
	end

SiltbarrowTown_Movement_LocoLead:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

SiltbarrowTown_Movement_TrainIn:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_left
	walk_left
	walk_slow_left
	walk_slow_left
	step_end

SiltbarrowTown_Movement_StepOff:
	jump_up
	step_end

SiltbarrowTown_Movement_FaceLeft:
	face_left
	step_end

SiltbarrowTown_Movement_TrainOut:
	walk_slow_right
	walk_right
	walk_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	step_end

SiltbarrowTown_Movement_VivekApproach:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	face_right
	step_end

SiltbarrowTown_EventScript_Vivek::
	msgbox SiltbarrowTown_Text_VivekIdle, MSGBOX_NPC
	end

SiltbarrowTown_EventScript_Checkpoint::
	lock
	faceplayer
	msgbox SiltbarrowTown_Text_Checkpoint, MSGBOX_DEFAULT
	release
	end

SiltbarrowTown_EventScript_YardAide::
	lock
	faceplayer
	msgbox SiltbarrowTown_Text_YardAide, MSGBOX_DEFAULT
	release
	end

SiltbarrowTown_Text_Narration:
	.string "The night salt-hauler stops at\nSILTBARROW HALT.\pYou step down from the passenger\ncar with your bag. Brine dust\lsettles on the platform.\pSomewhere under the flats, the\nground hums.$"

SiltbarrowTown_Text_VivekWelcome:
	.string "VIVEK: You must be the new field\nsurveyor. I run the bunkhouse.\pPROF. BYRON is at the Field Station,\nnorth-west of the plaza.\pYou'll be doing a lot of walking\nout here. Take these.$"

SiltbarrowTown_Text_GotShoes:
	.string "{PLAYER} received the RUNNING SHOES!\nHold B to run.$"

SiltbarrowTown_Text_VivekSendOff:
	.string "Your bunk is the tall house to the\nwest. The PokeMon Center and Mart\lare up by the plaza.\pGo see the Professor first. The\nbrine gauges spiked last night.$"

SiltbarrowTown_Text_VivekIdle:
	.string "The Field Station is north-west.\nBYRON doesn't like waiting.$"

SiltbarrowTown_Text_Checkpoint:
	.string "PELLUCID TRUST CHECKPOINT.\nNo survey permit, no passage.\pField permits come from PROF.\nBYRON's station. Not from me.$"

SiltbarrowTown_Text_YardAide:
	.string "The Conservatory is closed to\nvisitors right now.\pThe Professor has to sign you in\nbefore you can choose a partner.$"

SiltbarrowTown_EventScript_Elder::
	msgbox SiltbarrowTown_EventScript_Elder_Text, MSGBOX_NPC
	end

SiltbarrowTown_EventScript_Elder_Text:
	.string "These flats were rice paddies once.\nThen the ground split open.$"

SiltbarrowTown_EventScript_Kid::
	msgbox SiltbarrowTown_EventScript_Kid_Text, MSGBOX_NPC
	end

SiltbarrowTown_EventScript_Kid_Text:
	.string "Did you come on the salt train?\nIt only runs at night!$"

SiltbarrowTown_EventScript_TownSign::
	msgbox SiltbarrowTown_EventScript_TownSign_Text, MSGBOX_SIGN
	goto_if_set FLAG_UNUSED_0x264, SiltbarrowTown_FieldNote_Done
	msgbox SiltbarrowTown_FieldNote, MSGBOX_SIGN
SiltbarrowTown_FieldNote_Done:
	end

SiltbarrowTown_EventScript_TownSign_Text:
	.string "SILTBARROW\nSurvey town on the salt flats$"

SiltbarrowTown_EventScript_HaltSign::
	msgbox SiltbarrowTown_EventScript_HaltSign_Text, MSGBOX_SIGN
	end

SiltbarrowTown_EventScript_HaltSign_Text:
	.string "SILTBARROW HALT\nSalt-hauler line, nights only$"

SiltbarrowTown_EventScript_StationSign::
	msgbox SiltbarrowTown_EventScript_StationSign_Text, MSGBOX_SIGN
	end

SiltbarrowTown_EventScript_StationSign_Text:
	.string "BYRON FIELD STATION\nConservatory gate: west road$"

SiltbarrowTown_EventScript_RailSign::
	msgbox SiltbarrowTown_EventScript_RailSign_Text, MSGBOX_SIGN
	end

SiltbarrowTown_EventScript_RailSign_Text:
	.string "Rails end here. Mind the brine.$"

SiltbarrowTown_EventScript_Keeper_paradox::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowTown_EventScript_Keeper_paradox_NotYet
	msgbox SiltbarrowTown_EventScript_Keeper_paradox_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_PARADOX
	release
	end

SiltbarrowTown_EventScript_Keeper_paradox_NotYet::
	msgbox SiltbarrowTown_EventScript_Keeper_paradox_Text_NotYet, MSGBOX_DEFAULT
	release
	end

SiltbarrowTown_EventScript_Keeper_paradox_Text_Tell:
	.string "SURVEYOR DONNIE: Past and\nfuture share a skin deep in\nGALENA SEAM CAVERN, where the\prift slows time. Find the\nstone. I told you nothing.$"

SiltbarrowTown_EventScript_Keeper_paradox_Text_NotYet:
	.string "SURVEYOR DONNIE: You want to\nhear about the Paradox Pair?\nNot yet. Come back when you\pcarry 8 badges.$"

SiltbarrowTown_EventScript_Keeper_relics::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowTown_EventScript_Keeper_relics_NotYet
	msgbox SiltbarrowTown_EventScript_Keeper_relics_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_RELICS
	release
	end

SiltbarrowTown_EventScript_Keeper_relics_NotYet::
	msgbox SiltbarrowTown_EventScript_Keeper_relics_Text_NotYet, MSGBOX_DEFAULT
	release
	end

SiltbarrowTown_EventScript_Keeper_relics_Text_Tell:
	.string "BYRON'S ASSISTANT: Since the\nHall of Fame bell rang, the\nfar corner of the CONSERVATORY\phas a stone that was not there\nbefore. I told you nothing.$"

SiltbarrowTown_EventScript_Keeper_relics_Text_NotYet:
	.string "BYRON'S ASSISTANT: You want to\nhear about the Mythic Relics?\nNot yet. Come back when the\pHall of Fame knows your name.$"

SurveyQuest1_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set 0x31, SurveyQuest1_EventScript_ClerkDone
	goto_if_set 0x30, SurveyQuest1_EventScript_ClerkReward
	msgbox SurveyQuest1_Text_Ask, MSGBOX_DEFAULT
	release
	end

SurveyQuest1_EventScript_ClerkReward::
	msgbox SurveyQuest1_Text_Thanks, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	setflag 0x31
	addvar VAR_SURVEY_FILED, 1
	msgbox SurveyQuest1_Text_Filed, MSGBOX_DEFAULT
	release
	end

SurveyQuest1_EventScript_ClerkDone::
	msgbox SurveyQuest1_Text_Done, MSGBOX_DEFAULT
	release
	end

SurveyQuest1_Text_Ask:
	.string "FIELD CLERK: You're BYRON's surveyor?\nI need a reading for the SURVEY LOG.\pThere's a brine gauge out on\nGORSEFORD TRAIL.\pIt tracks the ford's brine level.\nRead it and come back to me.$"

SurveyQuest1_Text_Thanks:
	.string "That's the reading. BYRON will want\nthis one. Here, for your trouble.$"

SurveyQuest1_Text_Filed:
	.string "Filed in the SURVEY LOG. The CENTER\nboard keeps count of every report.$"

SurveyQuest1_Text_Done:
	.string "Your reading's on file. The ground\nkeeps moving, though.$"

SurveyBoard_Text_Count:
	.string "SURVEY CLERK: BYRON's SURVEY LOG has\n{STR_VAR_1} of 8 field reports filed.\pEvery town has a FIELD CLERK who\nneeds a gauge read nearby.$"


SiltbarrowTown_EventScript_FieldSupply::
	finditem ITEM_POTION
	end
SiltbarrowTown_FieldNote:
	.string "Station kit: for bites on the\nballast. The porter keeps the\pspare dose under a sleeper.\pStart just outside the\nstation. Walk three steps\peast. Search the next tile\nahead.$"
