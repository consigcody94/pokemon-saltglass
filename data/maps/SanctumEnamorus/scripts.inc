SanctumEnamorus_MapScripts::
	.byte 0

SanctumEnamorus_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_ENAMORUS, SanctumEnamorus_Text_WardenIntro, SanctumEnamorus_Text_WardenDefeat
	msgbox SanctumEnamorus_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumEnamorus_Text_WardenIntro:
	.string "PABLO: The Heroes of the Old\nOath are not yours to take.\nMany have come through here.\pProve you are not one more who\nleaves empty handed.$"

SanctumEnamorus_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumEnamorus_Text_WardenPost:
	.string "The Enamorus will not wait\nforever. Walk softly.$"

SanctumEnamorus_EventScript_Legend::
	lockall
	msgbox SanctumEnamorus_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_ENAMORUS, 60
	waitse
	playmoncry SPECIES_ENAMORUS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumEnamorus_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumEnamorus_EventScript_Fainted
	releaseall
	end

SanctumEnamorus_EventScript_Caught::
	setflag FLAG_LEG_ENAMORUS
	removeobject 2
	msgbox SanctumEnamorus_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumEnamorus_EventScript_Fainted::
	setflag FLAG_LEG_ENAMORUS
	removeobject 2
	msgbox SanctumEnamorus_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumEnamorus_Text_Presence:
	.string "Sword, shield and the thing\nthat came before them both.$"

SanctumEnamorus_Text_Caught:
	.string "The sanctum goes quiet.\nEnamorus chose to follow you.$"

SanctumEnamorus_Text_Fainted:
	.string "Enamorus fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

