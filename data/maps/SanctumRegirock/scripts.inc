SanctumRegirock_MapScripts::
	.byte 0

SanctumRegirock_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_REGIROCK, SanctumRegirock_Text_WardenIntro, SanctumRegirock_Text_WardenDefeat
	msgbox SanctumRegirock_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumRegirock_Text_WardenIntro:
	.string "MARSH: The The Six Plates are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumRegirock_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumRegirock_Text_WardenPost:
	.string "The Regirock will not wait\nforever. Walk softly.$"

SanctumRegirock_EventScript_Legend::
	lockall
	msgbox SanctumRegirock_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_REGIROCK, 50
	waitse
	playmoncry SPECIES_REGIROCK, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumRegirock_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumRegirock_EventScript_Fainted
	releaseall
	end

SanctumRegirock_EventScript_Caught::
	setflag FLAG_LEG_REGIROCK
	removeobject 2
	msgbox SanctumRegirock_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumRegirock_EventScript_Fainted::
	setflag FLAG_LEG_REGIROCK
	removeobject 2
	msgbox SanctumRegirock_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumRegirock_Text_Presence:
	.string "Six golems of slag, ice,\nsteel, storm, dragon bone and\none that holds the others\ptogether.$"

SanctumRegirock_Text_Caught:
	.string "The sanctum goes quiet.\nRegirock chose to follow you.$"

SanctumRegirock_Text_Fainted:
	.string "Regirock fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

