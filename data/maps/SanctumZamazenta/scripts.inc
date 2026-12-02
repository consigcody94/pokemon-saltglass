SanctumZamazenta_MapScripts::
	.byte 0

SanctumZamazenta_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_ZAMAZENTA, SanctumZamazenta_Text_WardenIntro, SanctumZamazenta_Text_WardenDefeat
	msgbox SanctumZamazenta_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumZamazenta_Text_WardenIntro:
	.string "EDMUND: The Heroes of the Old\nOath are not yours to take.\nMany have come through here.\pProve you are not one more who\nleaves empty handed.$"

SanctumZamazenta_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumZamazenta_Text_WardenPost:
	.string "The Zamazenta will not wait\nforever. Walk softly.$"

SanctumZamazenta_EventScript_Legend::
	lockall
	msgbox SanctumZamazenta_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_ZAMAZENTA, 68
	waitse
	playmoncry SPECIES_ZAMAZENTA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumZamazenta_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumZamazenta_EventScript_Fainted
	releaseall
	end

SanctumZamazenta_EventScript_Caught::
	setflag FLAG_LEG_ZAMAZENTA
	removeobject 2
	msgbox SanctumZamazenta_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumZamazenta_EventScript_Fainted::
	setflag FLAG_LEG_ZAMAZENTA
	removeobject 2
	msgbox SanctumZamazenta_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumZamazenta_Text_Presence:
	.string "Sword, shield and the thing\nthat came before them both.$"

SanctumZamazenta_Text_Caught:
	.string "The sanctum goes quiet.\nZamazenta chose to follow you.$"

SanctumZamazenta_Text_Fainted:
	.string "Zamazenta fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

