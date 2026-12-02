SanctumMesprit_MapScripts::
	.byte 0

SanctumMesprit_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_MESPRIT, SanctumMesprit_Text_WardenIntro, SanctumMesprit_Text_WardenDefeat
	msgbox SanctumMesprit_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumMesprit_Text_WardenIntro:
	.string "ELAINE: The Lake Spirits are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumMesprit_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumMesprit_Text_WardenPost:
	.string "The Mesprit will not wait\nforever. Walk softly.$"

SanctumMesprit_EventScript_Legend::
	lockall
	msgbox SanctumMesprit_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_MESPRIT, 38
	waitse
	playmoncry SPECIES_MESPRIT, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumMesprit_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumMesprit_EventScript_Fainted
	releaseall
	end

SanctumMesprit_EventScript_Caught::
	setflag FLAG_LEG_MESPRIT
	removeobject 2
	msgbox SanctumMesprit_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumMesprit_EventScript_Fainted::
	setflag FLAG_LEG_MESPRIT
	removeobject 2
	msgbox SanctumMesprit_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumMesprit_Text_Presence:
	.string "Three spirits of knowledge,\nemotion and will, tied to the\nthree flooded pits the Trust\pnever drained.$"

SanctumMesprit_Text_Caught:
	.string "The sanctum goes quiet.\nMesprit chose to follow you.$"

SanctumMesprit_Text_Fainted:
	.string "Mesprit fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

