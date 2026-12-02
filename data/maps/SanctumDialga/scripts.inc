SanctumDialga_MapScripts::
	.byte 0

SanctumDialga_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_DIALGA, SanctumDialga_Text_WardenIntro, SanctumDialga_Text_WardenDefeat
	msgbox SanctumDialga_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumDialga_Text_WardenIntro:
	.string "ROSS: The Time and Space are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumDialga_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumDialga_Text_WardenPost:
	.string "The Dialga will not wait\nforever. Walk softly.$"

SanctumDialga_EventScript_Legend::
	lockall
	msgbox SanctumDialga_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_DIALGA, 72
	waitse
	playmoncry SPECIES_DIALGA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumDialga_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumDialga_EventScript_Fainted
	releaseall
	end

SanctumDialga_EventScript_Caught::
	setflag FLAG_LEG_DIALGA
	removeobject 2
	msgbox SanctumDialga_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumDialga_EventScript_Fainted::
	setflag FLAG_LEG_DIALGA
	removeobject 2
	msgbox SanctumDialga_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumDialga_Text_Presence:
	.string "Dialga and Palkia hold the\nbasin together.$"

SanctumDialga_Text_Caught:
	.string "The sanctum goes quiet. Dialga\nchose to follow you.$"

SanctumDialga_Text_Fainted:
	.string "Dialga fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

