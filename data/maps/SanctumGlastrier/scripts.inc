SanctumGlastrier_MapScripts::
	.byte 0

SanctumGlastrier_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_GLASTRIER, SanctumGlastrier_Text_WardenIntro, SanctumGlastrier_Text_WardenDefeat
	msgbox SanctumGlastrier_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumGlastrier_Text_WardenIntro:
	.string "GUILLERMO: The Heroes of the\nOld Oath are not yours to\ntake. Many have come through\phere. Prove you are not one\nmore who leaves empty handed.$"

SanctumGlastrier_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumGlastrier_Text_WardenPost:
	.string "The Glastrier will not wait\nforever. Walk softly.$"

SanctumGlastrier_EventScript_Legend::
	lockall
	msgbox SanctumGlastrier_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_GLASTRIER, 62
	waitse
	playmoncry SPECIES_GLASTRIER, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumGlastrier_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumGlastrier_EventScript_Fainted
	releaseall
	end

SanctumGlastrier_EventScript_Caught::
	setflag FLAG_LEG_GLASTRIER
	removeobject 2
	msgbox SanctumGlastrier_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumGlastrier_EventScript_Fainted::
	setflag FLAG_LEG_GLASTRIER
	removeobject 2
	msgbox SanctumGlastrier_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumGlastrier_Text_Presence:
	.string "Sword, shield and the thing\nthat came before them both.$"

SanctumGlastrier_Text_Caught:
	.string "The sanctum goes quiet.\nGlastrier chose to follow you.$"

SanctumGlastrier_Text_Fainted:
	.string "Glastrier fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

