SanctumLandorus_MapScripts::
	.byte 0

SanctumLandorus_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_LANDORUS, SanctumLandorus_Text_WardenIntro, SanctumLandorus_Text_WardenDefeat
	msgbox SanctumLandorus_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumLandorus_Text_WardenIntro:
	.string "PRICE: The Forces of Nature\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumLandorus_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumLandorus_Text_WardenPost:
	.string "The Landorus will not wait\nforever. Walk softly.$"

SanctumLandorus_EventScript_Legend::
	lockall
	msgbox SanctumLandorus_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_LANDORUS, 52
	waitse
	playmoncry SPECIES_LANDORUS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumLandorus_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumLandorus_EventScript_Fainted
	releaseall
	end

SanctumLandorus_EventScript_Caught::
	setflag FLAG_LEG_LANDORUS
	removeobject 2
	msgbox SanctumLandorus_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumLandorus_EventScript_Fainted::
	setflag FLAG_LEG_LANDORUS
	removeobject 2
	msgbox SanctumLandorus_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumLandorus_Text_Presence:
	.string "Wind, thunder and soil, as old\nas the salt flats.$"

SanctumLandorus_Text_Caught:
	.string "The sanctum goes quiet.\nLandorus chose to follow you.$"

SanctumLandorus_Text_Fainted:
	.string "Landorus fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

