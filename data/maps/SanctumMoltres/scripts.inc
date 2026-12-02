SanctumMoltres_MapScripts::
	.byte 0

SanctumMoltres_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_MOLTRES, SanctumMoltres_Text_WardenIntro, SanctumMoltres_Text_WardenDefeat
	msgbox SanctumMoltres_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumMoltres_Text_WardenIntro:
	.string "MURTHY: The Brine Cranes are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumMoltres_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumMoltres_Text_WardenPost:
	.string "The Moltres will not wait\nforever. Walk softly.$"

SanctumMoltres_EventScript_Legend::
	lockall
	msgbox SanctumMoltres_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_MOLTRES, 42
	waitse
	playmoncry SPECIES_MOLTRES, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumMoltres_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumMoltres_EventScript_Fainted
	releaseall
	end

SanctumMoltres_EventScript_Caught::
	setflag FLAG_LEG_MOLTRES
	removeobject 2
	msgbox SanctumMoltres_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumMoltres_EventScript_Fainted::
	setflag FLAG_LEG_MOLTRES
	removeobject 2
	msgbox SanctumMoltres_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumMoltres_Text_Presence:
	.string "Three cranes nested in the old\naquifer vents.$"

SanctumMoltres_Text_Caught:
	.string "The sanctum goes quiet.\nMoltres chose to follow you.$"

SanctumMoltres_Text_Fainted:
	.string "Moltres fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

