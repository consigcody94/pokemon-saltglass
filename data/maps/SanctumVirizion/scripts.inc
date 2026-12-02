SanctumVirizion_MapScripts::
	.byte 0

SanctumVirizion_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_VIRIZION, SanctumVirizion_Text_WardenIntro, SanctumVirizion_Text_WardenDefeat
	msgbox SanctumVirizion_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumVirizion_Text_WardenIntro:
	.string "LINLEY: The Swords of Justice\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumVirizion_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumVirizion_Text_WardenPost:
	.string "The Virizion will not wait\nforever. Walk softly.$"

SanctumVirizion_EventScript_Legend::
	lockall
	msgbox SanctumVirizion_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_VIRIZION, 45
	waitse
	playmoncry SPECIES_VIRIZION, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumVirizion_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumVirizion_EventScript_Fainted
	releaseall
	end

SanctumVirizion_EventScript_Caught::
	setflag FLAG_LEG_VIRIZION
	removeobject 2
	msgbox SanctumVirizion_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumVirizion_EventScript_Fainted::
	setflag FLAG_LEG_VIRIZION
	removeobject 2
	msgbox SanctumVirizion_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumVirizion_Text_Presence:
	.string "Three knights of the old\nPeatfire oath: iron, stone and\nwood.$"

SanctumVirizion_Text_Caught:
	.string "The sanctum goes quiet.\nVirizion chose to follow you.$"

SanctumVirizion_Text_Fainted:
	.string "Virizion fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

