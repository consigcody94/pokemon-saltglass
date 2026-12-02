SanctumCresselia_MapScripts::
	.byte 0

SanctumCresselia_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_CRESSELIA, SanctumCresselia_Text_WardenIntro, SanctumCresselia_Text_WardenDefeat
	msgbox SanctumCresselia_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumCresselia_Text_WardenIntro:
	.string "CARY: The Moon Warden are not\nyours to take. Many have come\nthrough here. Prove you are\pnot one more who leaves empty\nhanded.$"

SanctumCresselia_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumCresselia_Text_WardenPost:
	.string "The Cresselia will not wait\nforever. Walk softly.$"

SanctumCresselia_EventScript_Legend::
	lockall
	msgbox SanctumCresselia_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_CRESSELIA, 44
	waitse
	playmoncry SPECIES_CRESSELIA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumCresselia_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumCresselia_EventScript_Fainted
	releaseall
	end

SanctumCresselia_EventScript_Caught::
	setflag FLAG_LEG_CRESSELIA
	removeobject 2
	msgbox SanctumCresselia_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumCresselia_EventScript_Fainted::
	setflag FLAG_LEG_CRESSELIA
	removeobject 2
	msgbox SanctumCresselia_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumCresselia_Text_Presence:
	.string "A warden that walks the night\nshift.$"

SanctumCresselia_Text_Caught:
	.string "The sanctum goes quiet.\nCresselia chose to follow you.$"

SanctumCresselia_Text_Fainted:
	.string "Cresselia fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

