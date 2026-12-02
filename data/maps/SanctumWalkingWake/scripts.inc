SanctumWalkingWake_MapScripts::
	.byte 0

SanctumWalkingWake_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_WALKING_WAKE, SanctumWalkingWake_Text_WardenIntro, SanctumWalkingWake_Text_WardenDefeat
	msgbox SanctumWalkingWake_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumWalkingWake_Text_WardenIntro:
	.string "MURPH: The Ancient Rage are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumWalkingWake_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumWalkingWake_Text_WardenPost:
	.string "The Walking Wake will not wait\nforever. Walk softly.$"

SanctumWalkingWake_EventScript_Legend::
	lockall
	msgbox SanctumWalkingWake_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_WALKING_WAKE, 68
	waitse
	playmoncry SPECIES_WALKING_WAKE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumWalkingWake_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumWalkingWake_EventScript_Fainted
	releaseall
	end

SanctumWalkingWake_EventScript_Caught::
	setflag FLAG_LEG_WALKING_WAKE
	removeobject 2
	msgbox SanctumWalkingWake_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumWalkingWake_EventScript_Fainted::
	setflag FLAG_LEG_WALKING_WAKE
	removeobject 2
	msgbox SanctumWalkingWake_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumWalkingWake_Text_Presence:
	.string "Six paradox legends that\nwandered out of the Annex and\npicked fights with everything\pin the basin.$"

SanctumWalkingWake_Text_Caught:
	.string "The sanctum goes quiet.\nWalking Wake chose to follow\nyou.$"

SanctumWalkingWake_Text_Fainted:
	.string "Walking Wake fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

