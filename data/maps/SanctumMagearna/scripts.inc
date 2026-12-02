SanctumMagearna_MapScripts::
	.byte 0

SanctumMagearna_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_MAGEARNA, SanctumMagearna_Text_WardenIntro, SanctumMagearna_Text_WardenDefeat
	msgbox SanctumMagearna_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumMagearna_Text_WardenIntro:
	.string "LEONARD: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumMagearna_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumMagearna_Text_WardenPost:
	.string "The Magearna will not wait\nforever. Walk softly.$"

SanctumMagearna_EventScript_Legend::
	lockall
	msgbox SanctumMagearna_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_MAGEARNA, 72
	waitse
	playmoncry SPECIES_MAGEARNA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumMagearna_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumMagearna_EventScript_Fainted
	releaseall
	end

SanctumMagearna_EventScript_Caught::
	setflag FLAG_LEG_MAGEARNA
	removeobject 2
	msgbox SanctumMagearna_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumMagearna_EventScript_Fainted::
	setflag FLAG_LEG_MAGEARNA
	removeobject 2
	msgbox SanctumMagearna_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumMagearna_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumMagearna_Text_Caught:
	.string "The sanctum goes quiet.\nMagearna chose to follow you.$"

SanctumMagearna_Text_Fainted:
	.string "Magearna fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

