SanctumSuicune_MapScripts::
	.byte 0

SanctumSuicune_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_SUICUNE, SanctumSuicune_Text_WardenIntro, SanctumSuicune_Text_WardenDefeat
	msgbox SanctumSuicune_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumSuicune_Text_WardenIntro:
	.string "NOAM: The Rift Beasts are not\nyours to take. Many have come\nthrough here. Prove you are\pnot one more who leaves empty\nhanded.$"

SanctumSuicune_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumSuicune_Text_WardenPost:
	.string "The Suicune will not wait\nforever. Walk softly.$"

SanctumSuicune_EventScript_Legend::
	lockall
	msgbox SanctumSuicune_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_SUICUNE, 46
	waitse
	playmoncry SPECIES_SUICUNE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumSuicune_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumSuicune_EventScript_Fainted
	releaseall
	end

SanctumSuicune_EventScript_Caught::
	setflag FLAG_LEG_SUICUNE
	removeobject 2
	msgbox SanctumSuicune_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumSuicune_EventScript_Fainted::
	setflag FLAG_LEG_SUICUNE
	removeobject 2
	msgbox SanctumSuicune_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumSuicune_Text_Presence:
	.string "Three beasts that died in the\nfirst tremor and rose from the\nash.$"

SanctumSuicune_Text_Caught:
	.string "The sanctum goes quiet.\nSuicune chose to follow you.$"

SanctumSuicune_Text_Fainted:
	.string "Suicune fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

