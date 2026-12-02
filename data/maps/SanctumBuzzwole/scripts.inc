SanctumBuzzwole_MapScripts::
	.byte 0

SanctumBuzzwole_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_BUZZWOLE, SanctumBuzzwole_Text_WardenIntro, SanctumBuzzwole_Text_WardenDefeat
	msgbox SanctumBuzzwole_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumBuzzwole_Text_WardenIntro:
	.string "PART: The Ultra Beasts are not\nyours to take. Many have come\nthrough here. Prove you are\pnot one more who leaves empty\nhanded.$"

SanctumBuzzwole_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumBuzzwole_Text_WardenPost:
	.string "The Buzzwole will not wait\nforever. Walk softly.$"

SanctumBuzzwole_EventScript_Legend::
	lockall
	msgbox SanctumBuzzwole_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_BUZZWOLE, 60
	waitse
	playmoncry SPECIES_BUZZWOLE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumBuzzwole_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumBuzzwole_EventScript_Fainted
	releaseall
	end

SanctumBuzzwole_EventScript_Caught::
	setflag FLAG_LEG_BUZZWOLE
	removeobject 2
	msgbox SanctumBuzzwole_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumBuzzwole_EventScript_Fainted::
	setflag FLAG_LEG_BUZZWOLE
	removeobject 2
	msgbox SanctumBuzzwole_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumBuzzwole_Text_Presence:
	.string "Creatures that fell through\nthe sky and never went home.$"

SanctumBuzzwole_Text_Caught:
	.string "The sanctum goes quiet.\nBuzzwole chose to follow you.$"

SanctumBuzzwole_Text_Fainted:
	.string "Buzzwole fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

