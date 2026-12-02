SanctumRegisteel_MapScripts::
	.byte 0

SanctumRegisteel_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_REGISTEEL, SanctumRegisteel_Text_WardenIntro, SanctumRegisteel_Text_WardenDefeat
	msgbox SanctumRegisteel_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumRegisteel_Text_WardenIntro:
	.string "HEINRICH: The The Six Plates\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumRegisteel_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumRegisteel_Text_WardenPost:
	.string "The Registeel will not wait\nforever. Walk softly.$"

SanctumRegisteel_EventScript_Legend::
	lockall
	msgbox SanctumRegisteel_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_REGISTEEL, 50
	waitse
	playmoncry SPECIES_REGISTEEL, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumRegisteel_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumRegisteel_EventScript_Fainted
	releaseall
	end

SanctumRegisteel_EventScript_Caught::
	setflag FLAG_LEG_REGISTEEL
	removeobject 2
	msgbox SanctumRegisteel_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumRegisteel_EventScript_Fainted::
	setflag FLAG_LEG_REGISTEEL
	removeobject 2
	msgbox SanctumRegisteel_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumRegisteel_Text_Presence:
	.string "Six golems of slag, ice,\nsteel, storm, dragon bone and\none that holds the others\ptogether.$"

SanctumRegisteel_Text_Caught:
	.string "The sanctum goes quiet.\nRegisteel chose to follow you.$"

SanctumRegisteel_Text_Fainted:
	.string "Registeel fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

