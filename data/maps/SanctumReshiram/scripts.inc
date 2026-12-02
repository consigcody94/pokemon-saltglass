SanctumReshiram_MapScripts::
	.byte 0

SanctumReshiram_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_RESHIRAM, SanctumReshiram_Text_WardenIntro, SanctumReshiram_Text_WardenDefeat
	msgbox SanctumReshiram_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumReshiram_Text_WardenIntro:
	.string "FAROUK: The Truth and Ideals\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumReshiram_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumReshiram_Text_WardenPost:
	.string "The Reshiram will not wait\nforever. Walk softly.$"

SanctumReshiram_EventScript_Legend::
	lockall
	msgbox SanctumReshiram_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_RESHIRAM, 64
	waitse
	playmoncry SPECIES_RESHIRAM, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumReshiram_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumReshiram_EventScript_Fainted
	releaseall
	end

SanctumReshiram_EventScript_Caught::
	setflag FLAG_LEG_RESHIRAM
	removeobject 2
	msgbox SanctumReshiram_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumReshiram_EventScript_Fainted::
	setflag FLAG_LEG_RESHIRAM
	removeobject 2
	msgbox SanctumReshiram_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumReshiram_Text_Presence:
	.string "Two dragons born from a single\nsplit in the crust, and the\nfrozen shell where they fit\ptogether.$"

SanctumReshiram_Text_Caught:
	.string "The sanctum goes quiet.\nReshiram chose to follow you.$"

SanctumReshiram_Text_Fainted:
	.string "Reshiram fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

