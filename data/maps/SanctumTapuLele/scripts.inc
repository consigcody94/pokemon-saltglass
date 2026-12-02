SanctumTapuLele_MapScripts::
	.byte 0

SanctumTapuLele_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_TAPU_LELE, SanctumTapuLele_Text_WardenIntro, SanctumTapuLele_Text_WardenDefeat
	msgbox SanctumTapuLele_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumTapuLele_Text_WardenIntro:
	.string "LORIEN: The The Four Tapus are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumTapuLele_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumTapuLele_Text_WardenPost:
	.string "The Tapu Lele will not wait\nforever. Walk softly.$"

SanctumTapuLele_EventScript_Legend::
	lockall
	msgbox SanctumTapuLele_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_TAPU_LELE, 40
	waitse
	playmoncry SPECIES_TAPU_LELE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumTapuLele_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumTapuLele_EventScript_Fainted
	releaseall
	end

SanctumTapuLele_EventScript_Caught::
	setflag FLAG_LEG_TAPU_LELE
	removeobject 2
	msgbox SanctumTapuLele_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumTapuLele_EventScript_Fainted::
	setflag FLAG_LEG_TAPU_LELE
	removeobject 2
	msgbox SanctumTapuLele_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumTapuLele_Text_Presence:
	.string "Guardians of the four vents\nthat feed the basin: storm,\nbloom, grass and tide.$"

SanctumTapuLele_Text_Caught:
	.string "The sanctum goes quiet. Tapu\nLele chose to follow you.$"

SanctumTapuLele_Text_Fainted:
	.string "Tapu Lele fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

