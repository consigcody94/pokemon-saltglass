SanctumKartana_MapScripts::
	.byte 0

SanctumKartana_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_KARTANA, SanctumKartana_Text_WardenIntro, SanctumKartana_Text_WardenDefeat
	msgbox SanctumKartana_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumKartana_Text_WardenIntro:
	.string "MARCO: The Ultra Beasts are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumKartana_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumKartana_Text_WardenPost:
	.string "The Kartana will not wait\nforever. Walk softly.$"

SanctumKartana_EventScript_Legend::
	lockall
	msgbox SanctumKartana_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_KARTANA, 60
	waitse
	playmoncry SPECIES_KARTANA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumKartana_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumKartana_EventScript_Fainted
	releaseall
	end

SanctumKartana_EventScript_Caught::
	setflag FLAG_LEG_KARTANA
	removeobject 2
	msgbox SanctumKartana_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumKartana_EventScript_Fainted::
	setflag FLAG_LEG_KARTANA
	removeobject 2
	msgbox SanctumKartana_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumKartana_Text_Presence:
	.string "Creatures that fell through\nthe sky and never went home.$"

SanctumKartana_Text_Caught:
	.string "The sanctum goes quiet.\nKartana chose to follow you.$"

SanctumKartana_Text_Fainted:
	.string "Kartana fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

