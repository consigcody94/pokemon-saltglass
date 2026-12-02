SanctumRegidrago_MapScripts::
	.byte 0

SanctumRegidrago_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_REGIDRAGO, SanctumRegidrago_Text_WardenIntro, SanctumRegidrago_Text_WardenDefeat
	msgbox SanctumRegidrago_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumRegidrago_Text_WardenIntro:
	.string "SANCHE: The The Six Plates are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumRegidrago_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumRegidrago_Text_WardenPost:
	.string "The Regidrago will not wait\nforever. Walk softly.$"

SanctumRegidrago_EventScript_Legend::
	lockall
	msgbox SanctumRegidrago_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_REGIDRAGO, 56
	waitse
	playmoncry SPECIES_REGIDRAGO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumRegidrago_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumRegidrago_EventScript_Fainted
	releaseall
	end

SanctumRegidrago_EventScript_Caught::
	setflag FLAG_LEG_REGIDRAGO
	removeobject 2
	msgbox SanctumRegidrago_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumRegidrago_EventScript_Fainted::
	setflag FLAG_LEG_REGIDRAGO
	removeobject 2
	msgbox SanctumRegidrago_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumRegidrago_Text_Presence:
	.string "Six golems of slag, ice,\nsteel, storm, dragon bone and\none that holds the others\ptogether.$"

SanctumRegidrago_Text_Caught:
	.string "The sanctum goes quiet.\nRegidrago chose to follow you.$"

SanctumRegidrago_Text_Fainted:
	.string "Regidrago fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

