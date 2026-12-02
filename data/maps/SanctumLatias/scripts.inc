SanctumLatias_MapScripts::
	.byte 0

SanctumLatias_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_LATIAS, SanctumLatias_Text_WardenIntro, SanctumLatias_Text_WardenDefeat
	msgbox SanctumLatias_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumLatias_Text_WardenIntro:
	.string "JESUS: The Dream Pair are not\nyours to take. Many have come\nthrough here. Prove you are\pnot one more who leaves empty\nhanded.$"

SanctumLatias_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumLatias_Text_WardenPost:
	.string "The Latias will not wait\nforever. Walk softly.$"

SanctumLatias_EventScript_Legend::
	lockall
	msgbox SanctumLatias_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_LATIAS, 48
	waitse
	playmoncry SPECIES_LATIAS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumLatias_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumLatias_EventScript_Fainted
	releaseall
	end

SanctumLatias_EventScript_Caught::
	setflag FLAG_LEG_LATIAS
	removeobject 2
	msgbox SanctumLatias_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumLatias_EventScript_Fainted::
	setflag FLAG_LEG_LATIAS
	removeobject 2
	msgbox SanctumLatias_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumLatias_Text_Presence:
	.string "A pair that sleeps in the heat\nshimmer over the smelters.$"

SanctumLatias_Text_Caught:
	.string "The sanctum goes quiet. Latias\nchose to follow you.$"

SanctumLatias_Text_Fainted:
	.string "Latias fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

