SanctumEternatus_MapScripts::
	.byte 0

SanctumEternatus_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_ETERNATUS, SanctumEternatus_Text_WardenIntro, SanctumEternatus_Text_WardenDefeat
	msgbox SanctumEternatus_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumEternatus_Text_WardenIntro:
	.string "SHYAM: The Heroes of the Old\nOath are not yours to take.\nMany have come through here.\pProve you are not one more who\nleaves empty handed.$"

SanctumEternatus_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumEternatus_Text_WardenPost:
	.string "The Eternatus will not wait\nforever. Walk softly.$"

SanctumEternatus_EventScript_Legend::
	lockall
	msgbox SanctumEternatus_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_ETERNATUS, 72
	waitse
	playmoncry SPECIES_ETERNATUS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumEternatus_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumEternatus_EventScript_Fainted
	releaseall
	end

SanctumEternatus_EventScript_Caught::
	setflag FLAG_LEG_ETERNATUS
	removeobject 2
	msgbox SanctumEternatus_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumEternatus_EventScript_Fainted::
	setflag FLAG_LEG_ETERNATUS
	removeobject 2
	msgbox SanctumEternatus_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumEternatus_Text_Presence:
	.string "Sword, shield and the thing\nthat came before them both.$"

SanctumEternatus_Text_Caught:
	.string "The sanctum goes quiet.\nEternatus chose to follow you.$"

SanctumEternatus_Text_Fainted:
	.string "Eternatus fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

