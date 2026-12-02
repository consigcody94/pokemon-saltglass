SanctumLatios_MapScripts::
	.byte 0

SanctumLatios_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_LATIOS, SanctumLatios_Text_WardenIntro, SanctumLatios_Text_WardenDefeat
	msgbox SanctumLatios_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumLatios_Text_WardenIntro:
	.string "HARRIS: The Dream Pair are not\nyours to take. Many have come\nthrough here. Prove you are\pnot one more who leaves empty\nhanded.$"

SanctumLatios_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumLatios_Text_WardenPost:
	.string "The Latios will not wait\nforever. Walk softly.$"

SanctumLatios_EventScript_Legend::
	lockall
	msgbox SanctumLatios_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_LATIOS, 48
	waitse
	playmoncry SPECIES_LATIOS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumLatios_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumLatios_EventScript_Fainted
	releaseall
	end

SanctumLatios_EventScript_Caught::
	setflag FLAG_LEG_LATIOS
	removeobject 2
	msgbox SanctumLatios_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumLatios_EventScript_Fainted::
	setflag FLAG_LEG_LATIOS
	removeobject 2
	msgbox SanctumLatios_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumLatios_Text_Presence:
	.string "A pair that sleeps in the heat\nshimmer over the smelters.$"

SanctumLatios_Text_Caught:
	.string "The sanctum goes quiet. Latios\nchose to follow you.$"

SanctumLatios_Text_Fainted:
	.string "Latios fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

