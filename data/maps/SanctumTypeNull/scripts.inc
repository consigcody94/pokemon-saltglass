SanctumTypeNull_MapScripts::
	.byte 0

SanctumTypeNull_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_TYPE_NULL, SanctumTypeNull_Text_WardenIntro, SanctumTypeNull_Text_WardenDefeat
	msgbox SanctumTypeNull_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumTypeNull_Text_WardenIntro:
	.string "ARCHIE: The Type: Null are not\nyours to take. Many have come\nthrough here. Prove you are\pnot one more who leaves empty\nhanded.$"

SanctumTypeNull_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumTypeNull_Text_WardenPost:
	.string "The Type: Null will not wait\nforever. Walk softly.$"

SanctumTypeNull_EventScript_Legend::
	lockall
	msgbox SanctumTypeNull_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_TYPE_NULL, 45
	waitse
	playmoncry SPECIES_TYPE_NULL, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumTypeNull_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumTypeNull_EventScript_Fainted
	releaseall
	end

SanctumTypeNull_EventScript_Caught::
	setflag FLAG_LEG_TYPE_NULL
	removeobject 2
	msgbox SanctumTypeNull_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumTypeNull_EventScript_Fainted::
	setflag FLAG_LEG_TYPE_NULL
	removeobject 2
	msgbox SanctumTypeNull_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumTypeNull_Text_Presence:
	.string "The Trust's chimera project,\nbuilt to fight the unknown.$"

SanctumTypeNull_Text_Caught:
	.string "The sanctum goes quiet. Type:\nNull chose to follow you.$"

SanctumTypeNull_Text_Fainted:
	.string "Type: Null fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

