SanctumZacian_MapScripts::
	.byte 0

SanctumZacian_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_ZACIAN, SanctumZacian_Text_WardenIntro, SanctumZacian_Text_WardenDefeat
	msgbox SanctumZacian_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumZacian_Text_WardenIntro:
	.string "ALBERTO: The Heroes of the Old\nOath are not yours to take.\nMany have come through here.\pProve you are not one more who\nleaves empty handed.$"

SanctumZacian_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumZacian_Text_WardenPost:
	.string "The Zacian will not wait\nforever. Walk softly.$"

SanctumZacian_EventScript_Legend::
	lockall
	msgbox SanctumZacian_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_ZACIAN, 68
	waitse
	playmoncry SPECIES_ZACIAN, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumZacian_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumZacian_EventScript_Fainted
	releaseall
	end

SanctumZacian_EventScript_Caught::
	setflag FLAG_LEG_ZACIAN
	removeobject 2
	msgbox SanctumZacian_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumZacian_EventScript_Fainted::
	setflag FLAG_LEG_ZACIAN
	removeobject 2
	msgbox SanctumZacian_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumZacian_Text_Presence:
	.string "Sword, shield and the thing\nthat came before them both.$"

SanctumZacian_Text_Caught:
	.string "The sanctum goes quiet. Zacian\nchose to follow you.$"

SanctumZacian_Text_Fainted:
	.string "Zacian fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

