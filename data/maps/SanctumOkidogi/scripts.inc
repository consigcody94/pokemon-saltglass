SanctumOkidogi_MapScripts::
	.byte 0

SanctumOkidogi_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_OKIDOGI, SanctumOkidogi_Text_WardenIntro, SanctumOkidogi_Text_WardenDefeat
	msgbox SanctumOkidogi_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumOkidogi_Text_WardenIntro:
	.string "HIENZ: The Treasures of the\nTide are not yours to take.\nMany have come through here.\pProve you are not one more who\nleaves empty handed.$"

SanctumOkidogi_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumOkidogi_Text_WardenPost:
	.string "The Okidogi will not wait\nforever. Walk softly.$"

SanctumOkidogi_EventScript_Legend::
	lockall
	msgbox SanctumOkidogi_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_OKIDOGI, 60
	waitse
	playmoncry SPECIES_OKIDOGI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumOkidogi_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumOkidogi_EventScript_Fainted
	releaseall
	end

SanctumOkidogi_EventScript_Caught::
	setflag FLAG_LEG_OKIDOGI
	removeobject 2
	msgbox SanctumOkidogi_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumOkidogi_EventScript_Fainted::
	setflag FLAG_LEG_OKIDOGI
	removeobject 2
	msgbox SanctumOkidogi_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumOkidogi_Text_Presence:
	.string "Three thieves of the old canal\nand one masked mask-maker,\neach carrying a story of what\pthe Trust took from them.$"

SanctumOkidogi_Text_Caught:
	.string "The sanctum goes quiet.\nOkidogi chose to follow you.$"

SanctumOkidogi_Text_Fainted:
	.string "Okidogi fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

