SanctumIronCrown_MapScripts::
	.byte 0

SanctumIronCrown_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_IRON_CROWN, SanctumIronCrown_Text_WardenIntro, SanctumIronCrown_Text_WardenDefeat
	msgbox SanctumIronCrown_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumIronCrown_Text_WardenIntro:
	.string "BRIAN: The Ancient Rage are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumIronCrown_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumIronCrown_Text_WardenPost:
	.string "The Iron Crown will not wait\nforever. Walk softly.$"

SanctumIronCrown_EventScript_Legend::
	lockall
	msgbox SanctumIronCrown_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_IRON_CROWN, 68
	waitse
	playmoncry SPECIES_IRON_CROWN, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumIronCrown_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumIronCrown_EventScript_Fainted
	releaseall
	end

SanctumIronCrown_EventScript_Caught::
	setflag FLAG_LEG_IRON_CROWN
	removeobject 2
	msgbox SanctumIronCrown_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumIronCrown_EventScript_Fainted::
	setflag FLAG_LEG_IRON_CROWN
	removeobject 2
	msgbox SanctumIronCrown_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumIronCrown_Text_Presence:
	.string "Six paradox legends that\nwandered out of the Annex and\npicked fights with everything\pin the basin.$"

SanctumIronCrown_Text_Caught:
	.string "The sanctum goes quiet. Iron\nCrown chose to follow you.$"

SanctumIronCrown_Text_Fainted:
	.string "Iron Crown fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

