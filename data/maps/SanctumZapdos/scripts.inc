SanctumZapdos_MapScripts::
	.byte 0

SanctumZapdos_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_ZAPDOS, SanctumZapdos_Text_WardenIntro, SanctumZapdos_Text_WardenDefeat
	msgbox SanctumZapdos_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumZapdos_Text_WardenIntro:
	.string "BUTLER: The Brine Cranes are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumZapdos_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumZapdos_Text_WardenPost:
	.string "The Zapdos will not wait\nforever. Walk softly.$"

SanctumZapdos_EventScript_Legend::
	lockall
	msgbox SanctumZapdos_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_ZAPDOS, 42
	waitse
	playmoncry SPECIES_ZAPDOS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumZapdos_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumZapdos_EventScript_Fainted
	releaseall
	end

SanctumZapdos_EventScript_Caught::
	setflag FLAG_LEG_ZAPDOS
	removeobject 2
	msgbox SanctumZapdos_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumZapdos_EventScript_Fainted::
	setflag FLAG_LEG_ZAPDOS
	removeobject 2
	msgbox SanctumZapdos_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumZapdos_Text_Presence:
	.string "Three cranes nested in the old\naquifer vents.$"

SanctumZapdos_Text_Caught:
	.string "The sanctum goes quiet. Zapdos\nchose to follow you.$"

SanctumZapdos_Text_Fainted:
	.string "Zapdos fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

