SanctumMunkidori_MapScripts::
	.byte 0

SanctumMunkidori_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_MUNKIDORI, SanctumMunkidori_Text_WardenIntro, SanctumMunkidori_Text_WardenDefeat
	msgbox SanctumMunkidori_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumMunkidori_Text_WardenIntro:
	.string "ROD: The Treasures of the Tide\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumMunkidori_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumMunkidori_Text_WardenPost:
	.string "The Munkidori will not wait\nforever. Walk softly.$"

SanctumMunkidori_EventScript_Legend::
	lockall
	msgbox SanctumMunkidori_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_MUNKIDORI, 60
	waitse
	playmoncry SPECIES_MUNKIDORI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumMunkidori_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumMunkidori_EventScript_Fainted
	releaseall
	end

SanctumMunkidori_EventScript_Caught::
	setflag FLAG_LEG_MUNKIDORI
	removeobject 2
	msgbox SanctumMunkidori_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumMunkidori_EventScript_Fainted::
	setflag FLAG_LEG_MUNKIDORI
	removeobject 2
	msgbox SanctumMunkidori_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumMunkidori_Text_Presence:
	.string "Three thieves of the old canal\nand one masked mask-maker,\neach carrying a story of what\pthe Trust took from them.$"

SanctumMunkidori_Text_Caught:
	.string "The sanctum goes quiet.\nMunkidori chose to follow you.$"

SanctumMunkidori_Text_Fainted:
	.string "Munkidori fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

