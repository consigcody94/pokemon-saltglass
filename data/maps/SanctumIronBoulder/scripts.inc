SanctumIronBoulder_MapScripts::
	.byte 0

SanctumIronBoulder_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_IRON_BOULDER, SanctumIronBoulder_Text_WardenIntro, SanctumIronBoulder_Text_WardenDefeat
	msgbox SanctumIronBoulder_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumIronBoulder_Text_WardenIntro:
	.string "PRAKASH: The Ancient Rage are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumIronBoulder_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumIronBoulder_Text_WardenPost:
	.string "The Iron Boulder will not wait\nforever. Walk softly.$"

SanctumIronBoulder_EventScript_Legend::
	lockall
	msgbox SanctumIronBoulder_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_IRON_BOULDER, 68
	waitse
	playmoncry SPECIES_IRON_BOULDER, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumIronBoulder_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumIronBoulder_EventScript_Fainted
	releaseall
	end

SanctumIronBoulder_EventScript_Caught::
	setflag FLAG_LEG_IRON_BOULDER
	removeobject 2
	msgbox SanctumIronBoulder_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumIronBoulder_EventScript_Fainted::
	setflag FLAG_LEG_IRON_BOULDER
	removeobject 2
	msgbox SanctumIronBoulder_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumIronBoulder_Text_Presence:
	.string "Six paradox legends that\nwandered out of the Annex and\npicked fights with everything\pin the basin.$"

SanctumIronBoulder_Text_Caught:
	.string "The sanctum goes quiet. Iron\nBoulder chose to follow you.$"

SanctumIronBoulder_Text_Fainted:
	.string "Iron Boulder fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

