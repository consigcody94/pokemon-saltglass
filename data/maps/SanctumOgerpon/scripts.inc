SanctumOgerpon_MapScripts::
	.byte 0

SanctumOgerpon_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_OGERPON, SanctumOgerpon_Text_WardenIntro, SanctumOgerpon_Text_WardenDefeat
	msgbox SanctumOgerpon_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumOgerpon_Text_WardenIntro:
	.string "MAHMOUD: The Treasures of the\nTide are not yours to take.\nMany have come through here.\pProve you are not one more who\nleaves empty handed.$"

SanctumOgerpon_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumOgerpon_Text_WardenPost:
	.string "The Ogerpon will not wait\nforever. Walk softly.$"

SanctumOgerpon_EventScript_Legend::
	lockall
	msgbox SanctumOgerpon_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_OGERPON, 60
	waitse
	playmoncry SPECIES_OGERPON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumOgerpon_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumOgerpon_EventScript_Fainted
	releaseall
	end

SanctumOgerpon_EventScript_Caught::
	setflag FLAG_LEG_OGERPON
	removeobject 2
	msgbox SanctumOgerpon_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumOgerpon_EventScript_Fainted::
	setflag FLAG_LEG_OGERPON
	removeobject 2
	msgbox SanctumOgerpon_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumOgerpon_Text_Presence:
	.string "Three thieves of the old canal\nand one masked mask-maker,\neach carrying a story of what\pthe Trust took from them.$"

SanctumOgerpon_Text_Caught:
	.string "The sanctum goes quiet.\nOgerpon chose to follow you.$"

SanctumOgerpon_Text_Fainted:
	.string "Ogerpon fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

