SanctumRegieleki_MapScripts::
	.byte 0

SanctumRegieleki_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_REGIELEKI, SanctumRegieleki_Text_WardenIntro, SanctumRegieleki_Text_WardenDefeat
	msgbox SanctumRegieleki_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumRegieleki_Text_WardenIntro:
	.string "RANJIT: The The Six Plates are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumRegieleki_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumRegieleki_Text_WardenPost:
	.string "The Regieleki will not wait\nforever. Walk softly.$"

SanctumRegieleki_EventScript_Legend::
	lockall
	msgbox SanctumRegieleki_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_REGIELEKI, 56
	waitse
	playmoncry SPECIES_REGIELEKI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumRegieleki_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumRegieleki_EventScript_Fainted
	releaseall
	end

SanctumRegieleki_EventScript_Caught::
	setflag FLAG_LEG_REGIELEKI
	removeobject 2
	msgbox SanctumRegieleki_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumRegieleki_EventScript_Fainted::
	setflag FLAG_LEG_REGIELEKI
	removeobject 2
	msgbox SanctumRegieleki_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumRegieleki_Text_Presence:
	.string "Six golems of slag, ice,\nsteel, storm, dragon bone and\none that holds the others\ptogether.$"

SanctumRegieleki_Text_Caught:
	.string "The sanctum goes quiet.\nRegieleki chose to follow you.$"

SanctumRegieleki_Text_Fainted:
	.string "Regieleki fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

