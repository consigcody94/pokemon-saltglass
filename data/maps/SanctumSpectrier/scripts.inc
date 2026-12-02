SanctumSpectrier_MapScripts::
	.byte 0

SanctumSpectrier_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_SPECTRIER, SanctumSpectrier_Text_WardenIntro, SanctumSpectrier_Text_WardenDefeat
	msgbox SanctumSpectrier_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumSpectrier_Text_WardenIntro:
	.string "RAKHAL: The Heroes of the Old\nOath are not yours to take.\nMany have come through here.\pProve you are not one more who\nleaves empty handed.$"

SanctumSpectrier_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumSpectrier_Text_WardenPost:
	.string "The Spectrier will not wait\nforever. Walk softly.$"

SanctumSpectrier_EventScript_Legend::
	lockall
	msgbox SanctumSpectrier_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_SPECTRIER, 62
	waitse
	playmoncry SPECIES_SPECTRIER, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumSpectrier_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumSpectrier_EventScript_Fainted
	releaseall
	end

SanctumSpectrier_EventScript_Caught::
	setflag FLAG_LEG_SPECTRIER
	removeobject 2
	msgbox SanctumSpectrier_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumSpectrier_EventScript_Fainted::
	setflag FLAG_LEG_SPECTRIER
	removeobject 2
	msgbox SanctumSpectrier_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumSpectrier_Text_Presence:
	.string "Sword, shield and the thing\nthat came before them both.$"

SanctumSpectrier_Text_Caught:
	.string "The sanctum goes quiet.\nSpectrier chose to follow you.$"

SanctumSpectrier_Text_Fainted:
	.string "Spectrier fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

