SanctumTapuFini_MapScripts::
	.byte 0

SanctumTapuFini_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_TAPU_FINI, SanctumTapuFini_Text_WardenIntro, SanctumTapuFini_Text_WardenDefeat
	msgbox SanctumTapuFini_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumTapuFini_Text_WardenIntro:
	.string "ELIJAH: The The Four Tapus are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumTapuFini_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumTapuFini_Text_WardenPost:
	.string "The Tapu Fini will not wait\nforever. Walk softly.$"

SanctumTapuFini_EventScript_Legend::
	lockall
	msgbox SanctumTapuFini_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_TAPU_FINI, 40
	waitse
	playmoncry SPECIES_TAPU_FINI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumTapuFini_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumTapuFini_EventScript_Fainted
	releaseall
	end

SanctumTapuFini_EventScript_Caught::
	setflag FLAG_LEG_TAPU_FINI
	removeobject 2
	msgbox SanctumTapuFini_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumTapuFini_EventScript_Fainted::
	setflag FLAG_LEG_TAPU_FINI
	removeobject 2
	msgbox SanctumTapuFini_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumTapuFini_Text_Presence:
	.string "Guardians of the four vents\nthat feed the basin: storm,\nbloom, grass and tide.$"

SanctumTapuFini_Text_Caught:
	.string "The sanctum goes quiet. Tapu\nFini chose to follow you.$"

SanctumTapuFini_Text_Fainted:
	.string "Tapu Fini fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

