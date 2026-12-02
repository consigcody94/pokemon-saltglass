SanctumStakataka_MapScripts::
	.byte 0

SanctumStakataka_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_STAKATAKA, SanctumStakataka_Text_WardenIntro, SanctumStakataka_Text_WardenDefeat
	msgbox SanctumStakataka_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumStakataka_Text_WardenIntro:
	.string "SYED: The Ultra Beasts are not\nyours to take. Many have come\nthrough here. Prove you are\pnot one more who leaves empty\nhanded.$"

SanctumStakataka_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumStakataka_Text_WardenPost:
	.string "The Stakataka will not wait\nforever. Walk softly.$"

SanctumStakataka_EventScript_Legend::
	lockall
	msgbox SanctumStakataka_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_STAKATAKA, 62
	waitse
	playmoncry SPECIES_STAKATAKA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumStakataka_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumStakataka_EventScript_Fainted
	releaseall
	end

SanctumStakataka_EventScript_Caught::
	setflag FLAG_LEG_STAKATAKA
	removeobject 2
	msgbox SanctumStakataka_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumStakataka_EventScript_Fainted::
	setflag FLAG_LEG_STAKATAKA
	removeobject 2
	msgbox SanctumStakataka_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumStakataka_Text_Presence:
	.string "Creatures that fell through\nthe sky and never went home.$"

SanctumStakataka_Text_Caught:
	.string "The sanctum goes quiet.\nStakataka chose to follow you.$"

SanctumStakataka_Text_Fainted:
	.string "Stakataka fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

