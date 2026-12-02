SanctumZekrom_MapScripts::
	.byte 0

SanctumZekrom_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_ZEKROM, SanctumZekrom_Text_WardenIntro, SanctumZekrom_Text_WardenDefeat
	msgbox SanctumZekrom_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumZekrom_Text_WardenIntro:
	.string "BENSON: The Truth and Ideals\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumZekrom_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumZekrom_Text_WardenPost:
	.string "The Zekrom will not wait\nforever. Walk softly.$"

SanctumZekrom_EventScript_Legend::
	lockall
	msgbox SanctumZekrom_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_ZEKROM, 64
	waitse
	playmoncry SPECIES_ZEKROM, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumZekrom_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumZekrom_EventScript_Fainted
	releaseall
	end

SanctumZekrom_EventScript_Caught::
	setflag FLAG_LEG_ZEKROM
	removeobject 2
	msgbox SanctumZekrom_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumZekrom_EventScript_Fainted::
	setflag FLAG_LEG_ZEKROM
	removeobject 2
	msgbox SanctumZekrom_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumZekrom_Text_Presence:
	.string "Two dragons born from a single\nsplit in the crust, and the\nfrozen shell where they fit\ptogether.$"

SanctumZekrom_Text_Caught:
	.string "The sanctum goes quiet. Zekrom\nchose to follow you.$"

SanctumZekrom_Text_Fainted:
	.string "Zekrom fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

