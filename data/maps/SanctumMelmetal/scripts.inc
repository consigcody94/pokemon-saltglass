SanctumMelmetal_MapScripts::
	.byte 0

SanctumMelmetal_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_MELMETAL, SanctumMelmetal_Text_WardenIntro, SanctumMelmetal_Text_WardenDefeat
	msgbox SanctumMelmetal_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumMelmetal_Text_WardenIntro:
	.string "STEFAN: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumMelmetal_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumMelmetal_Text_WardenPost:
	.string "The Melmetal will not wait\nforever. Walk softly.$"

SanctumMelmetal_EventScript_Legend::
	lockall
	msgbox SanctumMelmetal_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_MELMETAL, 78
	waitse
	playmoncry SPECIES_MELMETAL, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumMelmetal_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumMelmetal_EventScript_Fainted
	releaseall
	end

SanctumMelmetal_EventScript_Caught::
	setflag FLAG_LEG_MELMETAL
	removeobject 2
	msgbox SanctumMelmetal_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumMelmetal_EventScript_Fainted::
	setflag FLAG_LEG_MELMETAL
	removeobject 2
	msgbox SanctumMelmetal_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumMelmetal_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumMelmetal_Text_Caught:
	.string "The sanctum goes quiet.\nMelmetal chose to follow you.$"

SanctumMelmetal_Text_Fainted:
	.string "Melmetal fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

