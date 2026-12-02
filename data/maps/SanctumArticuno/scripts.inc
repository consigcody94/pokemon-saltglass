SanctumArticuno_MapScripts::
	.byte 0

SanctumArticuno_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_ARTICUNO, SanctumArticuno_Text_WardenIntro, SanctumArticuno_Text_WardenDefeat
	msgbox SanctumArticuno_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumArticuno_Text_WardenIntro:
	.string "CARLO: The Brine Cranes are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumArticuno_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumArticuno_Text_WardenPost:
	.string "The Articuno will not wait\nforever. Walk softly.$"

SanctumArticuno_EventScript_Legend::
	lockall
	msgbox SanctumArticuno_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_ARTICUNO, 42
	waitse
	playmoncry SPECIES_ARTICUNO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumArticuno_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumArticuno_EventScript_Fainted
	releaseall
	end

SanctumArticuno_EventScript_Caught::
	setflag FLAG_LEG_ARTICUNO
	removeobject 2
	msgbox SanctumArticuno_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumArticuno_EventScript_Fainted::
	setflag FLAG_LEG_ARTICUNO
	removeobject 2
	msgbox SanctumArticuno_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumArticuno_Text_Presence:
	.string "Three cranes nested in the old\naquifer vents.$"

SanctumArticuno_Text_Caught:
	.string "The sanctum goes quiet.\nArticuno chose to follow you.$"

SanctumArticuno_Text_Fainted:
	.string "Articuno fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

