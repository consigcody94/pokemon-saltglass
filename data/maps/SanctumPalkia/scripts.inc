SanctumPalkia_MapScripts::
	.byte 0

SanctumPalkia_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_PALKIA, SanctumPalkia_Text_WardenIntro, SanctumPalkia_Text_WardenDefeat
	msgbox SanctumPalkia_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumPalkia_Text_WardenIntro:
	.string "MARIOU: The Time and Space are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumPalkia_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumPalkia_Text_WardenPost:
	.string "The Palkia will not wait\nforever. Walk softly.$"

SanctumPalkia_EventScript_Legend::
	lockall
	msgbox SanctumPalkia_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_PALKIA, 72
	waitse
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumPalkia_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumPalkia_EventScript_Fainted
	releaseall
	end

SanctumPalkia_EventScript_Caught::
	setflag FLAG_LEG_PALKIA
	removeobject 2
	msgbox SanctumPalkia_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumPalkia_EventScript_Fainted::
	setflag FLAG_LEG_PALKIA
	removeobject 2
	msgbox SanctumPalkia_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumPalkia_Text_Presence:
	.string "Dialga and Palkia hold the\nbasin together.$"

SanctumPalkia_Text_Caught:
	.string "The sanctum goes quiet. Palkia\nchose to follow you.$"

SanctumPalkia_Text_Fainted:
	.string "Palkia fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

