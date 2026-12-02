SanctumHeatran_MapScripts::
	.byte 0

SanctumHeatran_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_HEATRAN, SanctumHeatran_Text_WardenIntro, SanctumHeatran_Text_WardenDefeat
	msgbox SanctumHeatran_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumHeatran_Text_WardenIntro:
	.string "KANTHAN: The The Furnace Titan\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumHeatran_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumHeatran_Text_WardenPost:
	.string "The Heatran will not wait\nforever. Walk softly.$"

SanctumHeatran_EventScript_Legend::
	lockall
	msgbox SanctumHeatran_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_HEATRAN, 60
	waitse
	playmoncry SPECIES_HEATRAN, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumHeatran_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumHeatran_EventScript_Fainted
	releaseall
	end

SanctumHeatran_EventScript_Caught::
	setflag FLAG_LEG_HEATRAN
	removeobject 2
	msgbox SanctumHeatran_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumHeatran_EventScript_Fainted::
	setflag FLAG_LEG_HEATRAN
	removeobject 2
	msgbox SanctumHeatran_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumHeatran_Text_Presence:
	.string "The titan the Trust has been\ntapping for thirty years.$"

SanctumHeatran_Text_Caught:
	.string "The sanctum goes quiet.\nHeatran chose to follow you.$"

SanctumHeatran_Text_Fainted:
	.string "Heatran fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

