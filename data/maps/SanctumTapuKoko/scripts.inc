SanctumTapuKoko_MapScripts::
	.byte 0

SanctumTapuKoko_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_TAPU_KOKO, SanctumTapuKoko_Text_WardenIntro, SanctumTapuKoko_Text_WardenDefeat
	msgbox SanctumTapuKoko_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumTapuKoko_Text_WardenIntro:
	.string "CAROLINE: The The Four Tapus\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumTapuKoko_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumTapuKoko_Text_WardenPost:
	.string "The Tapu Koko will not wait\nforever. Walk softly.$"

SanctumTapuKoko_EventScript_Legend::
	lockall
	msgbox SanctumTapuKoko_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_TAPU_KOKO, 40
	waitse
	playmoncry SPECIES_TAPU_KOKO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumTapuKoko_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumTapuKoko_EventScript_Fainted
	releaseall
	end

SanctumTapuKoko_EventScript_Caught::
	setflag FLAG_LEG_TAPU_KOKO
	removeobject 2
	msgbox SanctumTapuKoko_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumTapuKoko_EventScript_Fainted::
	setflag FLAG_LEG_TAPU_KOKO
	removeobject 2
	msgbox SanctumTapuKoko_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumTapuKoko_Text_Presence:
	.string "Guardians of the four vents\nthat feed the basin: storm,\nbloom, grass and tide.$"

SanctumTapuKoko_Text_Caught:
	.string "The sanctum goes quiet. Tapu\nKoko chose to follow you.$"

SanctumTapuKoko_Text_Fainted:
	.string "Tapu Koko fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

