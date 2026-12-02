SanctumCalyrex_MapScripts::
	.byte 0

SanctumCalyrex_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_CALYREX, SanctumCalyrex_Text_WardenIntro, SanctumCalyrex_Text_WardenDefeat
	msgbox SanctumCalyrex_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumCalyrex_Text_WardenIntro:
	.string "JULIET: The Heroes of the Old\nOath are not yours to take.\nMany have come through here.\pProve you are not one more who\nleaves empty handed.$"

SanctumCalyrex_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumCalyrex_Text_WardenPost:
	.string "The Calyrex will not wait\nforever. Walk softly.$"

SanctumCalyrex_EventScript_Legend::
	lockall
	msgbox SanctumCalyrex_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_CALYREX, 66
	waitse
	playmoncry SPECIES_CALYREX, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumCalyrex_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumCalyrex_EventScript_Fainted
	releaseall
	end

SanctumCalyrex_EventScript_Caught::
	setflag FLAG_LEG_CALYREX
	removeobject 2
	msgbox SanctumCalyrex_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumCalyrex_EventScript_Fainted::
	setflag FLAG_LEG_CALYREX
	removeobject 2
	msgbox SanctumCalyrex_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumCalyrex_Text_Presence:
	.string "Sword, shield and the thing\nthat came before them both.$"

SanctumCalyrex_Text_Caught:
	.string "The sanctum goes quiet.\nCalyrex chose to follow you.$"

SanctumCalyrex_Text_Fainted:
	.string "Calyrex fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

