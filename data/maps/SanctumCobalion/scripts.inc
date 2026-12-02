SanctumCobalion_MapScripts::
	.byte 0

SanctumCobalion_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_COBALION, SanctumCobalion_Text_WardenIntro, SanctumCobalion_Text_WardenDefeat
	msgbox SanctumCobalion_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumCobalion_Text_WardenIntro:
	.string "DANNY: The Swords of Justice\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumCobalion_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumCobalion_Text_WardenPost:
	.string "The Cobalion will not wait\nforever. Walk softly.$"

SanctumCobalion_EventScript_Legend::
	lockall
	msgbox SanctumCobalion_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_COBALION, 45
	waitse
	playmoncry SPECIES_COBALION, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumCobalion_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumCobalion_EventScript_Fainted
	releaseall
	end

SanctumCobalion_EventScript_Caught::
	setflag FLAG_LEG_COBALION
	removeobject 2
	msgbox SanctumCobalion_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumCobalion_EventScript_Fainted::
	setflag FLAG_LEG_COBALION
	removeobject 2
	msgbox SanctumCobalion_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumCobalion_Text_Presence:
	.string "Three knights of the old\nPeatfire oath: iron, stone and\nwood.$"

SanctumCobalion_Text_Caught:
	.string "The sanctum goes quiet.\nCobalion chose to follow you.$"

SanctumCobalion_Text_Fainted:
	.string "Cobalion fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

