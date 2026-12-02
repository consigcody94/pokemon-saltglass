SanctumTerrakion_MapScripts::
	.byte 0

SanctumTerrakion_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_TERRAKION, SanctumTerrakion_Text_WardenIntro, SanctumTerrakion_Text_WardenDefeat
	msgbox SanctumTerrakion_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumTerrakion_Text_WardenIntro:
	.string "DANNIE: The Swords of Justice\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumTerrakion_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumTerrakion_Text_WardenPost:
	.string "The Terrakion will not wait\nforever. Walk softly.$"

SanctumTerrakion_EventScript_Legend::
	lockall
	msgbox SanctumTerrakion_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_TERRAKION, 45
	waitse
	playmoncry SPECIES_TERRAKION, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumTerrakion_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumTerrakion_EventScript_Fainted
	releaseall
	end

SanctumTerrakion_EventScript_Caught::
	setflag FLAG_LEG_TERRAKION
	removeobject 2
	msgbox SanctumTerrakion_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumTerrakion_EventScript_Fainted::
	setflag FLAG_LEG_TERRAKION
	removeobject 2
	msgbox SanctumTerrakion_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumTerrakion_Text_Presence:
	.string "Three knights of the old\nPeatfire oath: iron, stone and\nwood.$"

SanctumTerrakion_Text_Caught:
	.string "The sanctum goes quiet.\nTerrakion chose to follow you.$"

SanctumTerrakion_Text_Fainted:
	.string "Terrakion fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

