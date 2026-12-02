PellucidHallLeague_MapScripts::
	.byte 0

PellucidHallLeague_EventScript_E0::
	trainerbattle_single TRAINER_OST_E4_ERNEST, PellucidHallLeague_Text_E0Intro, PellucidHallLeague_Text_E0Defeat
	msgbox PellucidHallLeague_Text_E0Post, MSGBOX_AUTOCLOSE
	end

PellucidHallLeague_Text_E0Intro:
	.string "ERNEST of the ELITE FOUR.\nOnly the best pass this hall.$"

PellucidHallLeague_Text_E0Defeat:
	.string "Go on. The next one waits.$"

PellucidHallLeague_Text_E0Post:
	.string "The Director waits at the end.$"

PellucidHallLeague_EventScript_E1::
	trainerbattle_single TRAINER_OST_E4_JOYCE, PellucidHallLeague_Text_E1Intro, PellucidHallLeague_Text_E1Defeat
	msgbox PellucidHallLeague_Text_E1Post, MSGBOX_AUTOCLOSE
	end

PellucidHallLeague_Text_E1Intro:
	.string "JOYCE of the ELITE FOUR.\nOnly the best pass this hall.$"

PellucidHallLeague_Text_E1Defeat:
	.string "Go on. The next one waits.$"

PellucidHallLeague_Text_E1Post:
	.string "The Director waits at the end.$"

PellucidHallLeague_EventScript_E2::
	trainerbattle_single TRAINER_OST_E4_HEINZ, PellucidHallLeague_Text_E2Intro, PellucidHallLeague_Text_E2Defeat
	msgbox PellucidHallLeague_Text_E2Post, MSGBOX_AUTOCLOSE
	end

PellucidHallLeague_Text_E2Intro:
	.string "HEINZ of the ELITE FOUR.\nOnly the best pass this hall.$"

PellucidHallLeague_Text_E2Defeat:
	.string "Go on. The next one waits.$"

PellucidHallLeague_Text_E2Post:
	.string "The Director waits at the end.$"

PellucidHallLeague_EventScript_E3::
	trainerbattle_single TRAINER_OST_E4_ISIDORE, PellucidHallLeague_Text_E3Intro, PellucidHallLeague_Text_E3Defeat
	msgbox PellucidHallLeague_Text_E3Post, MSGBOX_AUTOCLOSE
	end

PellucidHallLeague_Text_E3Intro:
	.string "ISIDORE of the ELITE FOUR.\nOnly the best pass this hall.$"

PellucidHallLeague_Text_E3Defeat:
	.string "Go on. The next one waits.$"

PellucidHallLeague_Text_E3Post:
	.string "The Director waits at the end.$"

PellucidHallLeague_EventScript_Champion::
	lockall
	trainerbattle_single TRAINER_OST_CHAMPION_ALVIN, PellucidHallLeague_Text_ChampIntro, PellucidHallLeague_Text_ChampDefeat, PellucidHallLeague_EventScript_ChampDefeated, NO_MUSIC
	releaseall
	end

PellucidHallLeague_EventScript_ChampDefeated::
	msgbox PellucidHallLeague_Text_ChampAfter, MSGBOX_DEFAULT
	call PellucidHallLeague_EventScript_TrialEpilogue
	special HealPlayerParty
	dofieldeffect FLDEFF_HALL_OF_FAME_RECORD
	waitfieldeffect FLDEFF_HALL_OF_FAME_RECORD
	delay 40
	call EverGrandeCity_HallOfFame_EventScript_SetGameClearFlags
	setrespawn HEAL_LOCATION_SILTBARROW_TOWN
	fadescreenspeed FADE_TO_BLACK, 24
	special GameClear
	releaseall
	end

PellucidHallLeague_Text_ChampIntro:
	.string "ALVIN LLOYD: I wrote the numbers\nthat decided which towns would live.\pProve to me the arithmetic is\nwrong. I would like to be wrong.$"

PellucidHallLeague_Text_ChampDefeat:
	.string "...Then I was wrong.$"

PellucidHallLeague_Text_ChampAfter:
	.string "The grid compact will be rewritten.\nEvery town gets a vote.\pCongratulations, Champion of\nOSTERRA.$"

PellucidHallLeague_EventScript_TrialEpilogue::
	goto_if_eq VAR_SG_TRIAL, 1, PellucidHallLeague_EventScript_EpFurnace
	goto_if_eq VAR_SG_TRIAL, 2, PellucidHallLeague_EventScript_EpSteam
	goto_if_eq VAR_SG_TRIAL, 3, PellucidHallLeague_EventScript_EpBedrock
	return

PellucidHallLeague_EventScript_EpFurnace::
	msgbox PellucidHallLeague_Text_EpFurnace, MSGBOX_DEFAULT
	return

PellucidHallLeague_EventScript_EpSteam::
	msgbox PellucidHallLeague_Text_EpSteam, MSGBOX_DEFAULT
	return

PellucidHallLeague_EventScript_EpBedrock::
	msgbox PellucidHallLeague_Text_EpBedrock, MSGBOX_DEFAULT
	return

PellucidHallLeague_Text_EpFurnace:
	.string "LLOYD: You took the FURNACE DOOR.\nYou walked into the heat on purpose.\pThe new compact will be built the\nsame way. Hot, fast and honest.$"

PellucidHallLeague_Text_EpSteam:
	.string "LLOYD: You took the STEAM DOOR.\nWater and fire, arguing.\pThat is what a vote is. I'll get\nused to the noise.$"

PellucidHallLeague_Text_EpBedrock:
	.string "LLOYD: You took the BEDROCK DOOR.\nThe slow, old way down.\pThen we rebuild from the bottom.\nEvery outer town first.$"

