SanctumIronLeaves_MapScripts::
	.byte 0

SanctumIronLeaves_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_IRON_LEAVES, SanctumIronLeaves_Text_WardenIntro, SanctumIronLeaves_Text_WardenDefeat
	msgbox SanctumIronLeaves_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumIronLeaves_Text_WardenIntro:
	.string "TODD: The Ancient Rage are not\nyours to take. Many have come\nthrough here. Prove you are\pnot one more who leaves empty\nhanded.$"

SanctumIronLeaves_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumIronLeaves_Text_WardenPost:
	.string "The Iron Leaves will not wait\nforever. Walk softly.$"

SanctumIronLeaves_EventScript_Legend::
	lockall
	msgbox SanctumIronLeaves_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_IRON_LEAVES, 68
	waitse
	playmoncry SPECIES_IRON_LEAVES, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumIronLeaves_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumIronLeaves_EventScript_Fainted
	releaseall
	end

SanctumIronLeaves_EventScript_Caught::
	setflag FLAG_LEG_IRON_LEAVES
	removeobject 2
	msgbox SanctumIronLeaves_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumIronLeaves_EventScript_Fainted::
	setflag FLAG_LEG_IRON_LEAVES
	removeobject 2
	msgbox SanctumIronLeaves_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumIronLeaves_Text_Presence:
	.string "Six paradox legends that\nwandered out of the Annex and\npicked fights with everything\pin the basin.$"

SanctumIronLeaves_Text_Caught:
	.string "The sanctum goes quiet. Iron\nLeaves chose to follow you.$"

SanctumIronLeaves_Text_Fainted:
	.string "Iron Leaves fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

