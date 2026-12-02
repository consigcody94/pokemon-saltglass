SanctumGougingFire_MapScripts::
	.byte 0

SanctumGougingFire_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_GOUGING_FIRE, SanctumGougingFire_Text_WardenIntro, SanctumGougingFire_Text_WardenDefeat
	msgbox SanctumGougingFire_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumGougingFire_Text_WardenIntro:
	.string "WILLIE: The Ancient Rage are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumGougingFire_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumGougingFire_Text_WardenPost:
	.string "The Gouging Fire will not wait\nforever. Walk softly.$"

SanctumGougingFire_EventScript_Legend::
	lockall
	msgbox SanctumGougingFire_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_GOUGING_FIRE, 68
	waitse
	playmoncry SPECIES_GOUGING_FIRE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumGougingFire_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumGougingFire_EventScript_Fainted
	releaseall
	end

SanctumGougingFire_EventScript_Caught::
	setflag FLAG_LEG_GOUGING_FIRE
	removeobject 2
	msgbox SanctumGougingFire_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumGougingFire_EventScript_Fainted::
	setflag FLAG_LEG_GOUGING_FIRE
	removeobject 2
	msgbox SanctumGougingFire_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumGougingFire_Text_Presence:
	.string "Six paradox legends that\nwandered out of the Annex and\npicked fights with everything\pin the basin.$"

SanctumGougingFire_Text_Caught:
	.string "The sanctum goes quiet.\nGouging Fire chose to follow\nyou.$"

SanctumGougingFire_Text_Fainted:
	.string "Gouging Fire fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

