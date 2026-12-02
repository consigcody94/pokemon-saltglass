SanctumTapuBulu_MapScripts::
	.byte 0

SanctumTapuBulu_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_TAPU_BULU, SanctumTapuBulu_Text_WardenIntro, SanctumTapuBulu_Text_WardenDefeat
	msgbox SanctumTapuBulu_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumTapuBulu_Text_WardenIntro:
	.string "ROLAND: The The Four Tapus are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumTapuBulu_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumTapuBulu_Text_WardenPost:
	.string "The Tapu Bulu will not wait\nforever. Walk softly.$"

SanctumTapuBulu_EventScript_Legend::
	lockall
	msgbox SanctumTapuBulu_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_TAPU_BULU, 40
	waitse
	playmoncry SPECIES_TAPU_BULU, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumTapuBulu_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumTapuBulu_EventScript_Fainted
	releaseall
	end

SanctumTapuBulu_EventScript_Caught::
	setflag FLAG_LEG_TAPU_BULU
	removeobject 2
	msgbox SanctumTapuBulu_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumTapuBulu_EventScript_Fainted::
	setflag FLAG_LEG_TAPU_BULU
	removeobject 2
	msgbox SanctumTapuBulu_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumTapuBulu_Text_Presence:
	.string "Guardians of the four vents\nthat feed the basin: storm,\nbloom, grass and tide.$"

SanctumTapuBulu_Text_Caught:
	.string "The sanctum goes quiet. Tapu\nBulu chose to follow you.$"

SanctumTapuBulu_Text_Fainted:
	.string "Tapu Bulu fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

