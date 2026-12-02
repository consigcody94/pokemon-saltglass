SanctumRegigigas_MapScripts::
	.byte 0

SanctumRegigigas_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_REGIGIGAS, SanctumRegigigas_Text_WardenIntro, SanctumRegigigas_Text_WardenDefeat
	msgbox SanctumRegigigas_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumRegigigas_Text_WardenIntro:
	.string "MYSORE: The The Six Plates are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumRegigigas_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumRegigigas_Text_WardenPost:
	.string "The Regigigas will not wait\nforever. Walk softly.$"

SanctumRegigigas_EventScript_Legend::
	lockall
	msgbox SanctumRegigigas_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_REGIGIGAS, 64
	waitse
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumRegigigas_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumRegigigas_EventScript_Fainted
	releaseall
	end

SanctumRegigigas_EventScript_Caught::
	setflag FLAG_LEG_REGIGIGAS
	removeobject 2
	msgbox SanctumRegigigas_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumRegigigas_EventScript_Fainted::
	setflag FLAG_LEG_REGIGIGAS
	removeobject 2
	msgbox SanctumRegigigas_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumRegigigas_Text_Presence:
	.string "Six golems of slag, ice,\nsteel, storm, dragon bone and\none that holds the others\ptogether.$"

SanctumRegigigas_Text_Caught:
	.string "The sanctum goes quiet.\nRegigigas chose to follow you.$"

SanctumRegigigas_Text_Fainted:
	.string "Regigigas fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

