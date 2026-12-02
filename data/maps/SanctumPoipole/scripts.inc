SanctumPoipole_MapScripts::
	.byte 0

SanctumPoipole_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_POIPOLE, SanctumPoipole_Text_WardenIntro, SanctumPoipole_Text_WardenDefeat
	msgbox SanctumPoipole_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumPoipole_Text_WardenIntro:
	.string "MATTHIAS: The Ultra Beasts are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumPoipole_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumPoipole_Text_WardenPost:
	.string "The Poipole will not wait\nforever. Walk softly.$"

SanctumPoipole_EventScript_Legend::
	lockall
	msgbox SanctumPoipole_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_POIPOLE, 62
	waitse
	playmoncry SPECIES_POIPOLE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumPoipole_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumPoipole_EventScript_Fainted
	releaseall
	end

SanctumPoipole_EventScript_Caught::
	setflag FLAG_LEG_POIPOLE
	removeobject 2
	msgbox SanctumPoipole_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumPoipole_EventScript_Fainted::
	setflag FLAG_LEG_POIPOLE
	removeobject 2
	msgbox SanctumPoipole_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumPoipole_Text_Presence:
	.string "Creatures that fell through\nthe sky and never went home.$"

SanctumPoipole_Text_Caught:
	.string "The sanctum goes quiet.\nPoipole chose to follow you.$"

SanctumPoipole_Text_Fainted:
	.string "Poipole fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

