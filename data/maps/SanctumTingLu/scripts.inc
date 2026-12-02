SanctumTingLu_MapScripts::
	.byte 0

SanctumTingLu_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_TING_LU, SanctumTingLu_Text_WardenIntro, SanctumTingLu_Text_WardenDefeat
	msgbox SanctumTingLu_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumTingLu_Text_WardenIntro:
	.string "DOMINICK: The The Four Ruins\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumTingLu_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumTingLu_Text_WardenPost:
	.string "The Ting Lu will not wait\nforever. Walk softly.$"

SanctumTingLu_EventScript_Legend::
	lockall
	msgbox SanctumTingLu_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_TING_LU, 58
	waitse
	playmoncry SPECIES_TING_LU, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumTingLu_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumTingLu_EventScript_Fainted
	releaseall
	end

SanctumTingLu_EventScript_Caught::
	setflag FLAG_LEG_TING_LU
	removeobject 2
	msgbox SanctumTingLu_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumTingLu_EventScript_Fainted::
	setflag FLAG_LEG_TING_LU
	removeobject 2
	msgbox SanctumTingLu_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumTingLu_Text_Presence:
	.string "Four sealed treasures: wood,\nblade, vessel and flame.$"

SanctumTingLu_Text_Caught:
	.string "The sanctum goes quiet. Ting\nLu chose to follow you.$"

SanctumTingLu_Text_Fainted:
	.string "Ting Lu fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

