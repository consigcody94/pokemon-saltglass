SanctumMewtwo_MapScripts::
	.byte 0

SanctumMewtwo_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_MEWTWO, SanctumMewtwo_Text_WardenIntro, SanctumMewtwo_Text_WardenDefeat
	msgbox SanctumMewtwo_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumMewtwo_Text_WardenIntro:
	.string "ARCHIE: The The Annex Project\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumMewtwo_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumMewtwo_Text_WardenPost:
	.string "The Mewtwo will not wait\nforever. Walk softly.$"

SanctumMewtwo_EventScript_Legend::
	lockall
	msgbox SanctumMewtwo_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_MEWTWO, 72
	waitse
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumMewtwo_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumMewtwo_EventScript_Fainted
	releaseall
	end

SanctumMewtwo_EventScript_Caught::
	setflag FLAG_LEG_MEWTWO
	removeobject 2
	msgbox SanctumMewtwo_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumMewtwo_EventScript_Fainted::
	setflag FLAG_LEG_MEWTWO
	removeobject 2
	msgbox SanctumMewtwo_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumMewtwo_Text_Presence:
	.string "Built in the Trust's sealed\nAnnex 9 from a titan's\nheartbeat.$"

SanctumMewtwo_Text_Caught:
	.string "The sanctum goes quiet. Mewtwo\nchose to follow you.$"

SanctumMewtwo_Text_Fainted:
	.string "Mewtwo fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

