SanctumTerapagos_MapScripts::
	.byte 0

SanctumTerapagos_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_TERAPAGOS, SanctumTerapagos_Text_WardenIntro, SanctumTerapagos_Text_WardenDefeat
	msgbox SanctumTerapagos_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumTerapagos_Text_WardenIntro:
	.string "MEHRDAD: The The Stellar Shell\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumTerapagos_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumTerapagos_Text_WardenPost:
	.string "The Terapagos will not wait\nforever. Walk softly.$"

SanctumTerapagos_EventScript_Legend::
	lockall
	msgbox SanctumTerapagos_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_TERAPAGOS, 72
	waitse
	playmoncry SPECIES_TERAPAGOS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumTerapagos_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumTerapagos_EventScript_Fainted
	releaseall
	end

SanctumTerapagos_EventScript_Caught::
	setflag FLAG_LEG_TERAPAGOS
	removeobject 2
	msgbox SanctumTerapagos_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumTerapagos_EventScript_Fainted::
	setflag FLAG_LEG_TERAPAGOS
	removeobject 2
	msgbox SanctumTerapagos_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumTerapagos_Text_Presence:
	.string "A crystalline shell at the\nbottom of the deepest bore,\nthe last piece the Order needs\pbefore its third and final\nchoice.$"

SanctumTerapagos_Text_Caught:
	.string "The sanctum goes quiet.\nTerapagos chose to follow you.$"

SanctumTerapagos_Text_Fainted:
	.string "Terapagos fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

