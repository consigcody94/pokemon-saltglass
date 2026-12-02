SanctumChienPao_MapScripts::
	.byte 0

SanctumChienPao_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_CHIEN_PAO, SanctumChienPao_Text_WardenIntro, SanctumChienPao_Text_WardenDefeat
	msgbox SanctumChienPao_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumChienPao_Text_WardenIntro:
	.string "CARISA: The The Four Ruins are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumChienPao_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumChienPao_Text_WardenPost:
	.string "The Chien Pao will not wait\nforever. Walk softly.$"

SanctumChienPao_EventScript_Legend::
	lockall
	msgbox SanctumChienPao_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_CHIEN_PAO, 58
	waitse
	playmoncry SPECIES_CHIEN_PAO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumChienPao_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumChienPao_EventScript_Fainted
	releaseall
	end

SanctumChienPao_EventScript_Caught::
	setflag FLAG_LEG_CHIEN_PAO
	removeobject 2
	msgbox SanctumChienPao_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumChienPao_EventScript_Fainted::
	setflag FLAG_LEG_CHIEN_PAO
	removeobject 2
	msgbox SanctumChienPao_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumChienPao_Text_Presence:
	.string "Four sealed treasures: wood,\nblade, vessel and flame.$"

SanctumChienPao_Text_Caught:
	.string "The sanctum goes quiet. Chien\nPao chose to follow you.$"

SanctumChienPao_Text_Fainted:
	.string "Chien Pao fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

