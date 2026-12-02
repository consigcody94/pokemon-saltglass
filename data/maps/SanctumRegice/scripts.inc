SanctumRegice_MapScripts::
	.byte 0

SanctumRegice_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_REGICE, SanctumRegice_Text_WardenIntro, SanctumRegice_Text_WardenDefeat
	msgbox SanctumRegice_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumRegice_Text_WardenIntro:
	.string "THIERRY: The The Six Plates\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumRegice_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumRegice_Text_WardenPost:
	.string "The Regice will not wait\nforever. Walk softly.$"

SanctumRegice_EventScript_Legend::
	lockall
	msgbox SanctumRegice_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_REGICE, 50
	waitse
	playmoncry SPECIES_REGICE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumRegice_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumRegice_EventScript_Fainted
	releaseall
	end

SanctumRegice_EventScript_Caught::
	setflag FLAG_LEG_REGICE
	removeobject 2
	msgbox SanctumRegice_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumRegice_EventScript_Fainted::
	setflag FLAG_LEG_REGICE
	removeobject 2
	msgbox SanctumRegice_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumRegice_Text_Presence:
	.string "Six golems of slag, ice,\nsteel, storm, dragon bone and\none that holds the others\ptogether.$"

SanctumRegice_Text_Caught:
	.string "The sanctum goes quiet. Regice\nchose to follow you.$"

SanctumRegice_Text_Fainted:
	.string "Regice fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

