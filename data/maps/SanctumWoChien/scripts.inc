SanctumWoChien_MapScripts::
	.byte 0

SanctumWoChien_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_WO_CHIEN, SanctumWoChien_Text_WardenIntro, SanctumWoChien_Text_WardenDefeat
	msgbox SanctumWoChien_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumWoChien_Text_WardenIntro:
	.string "LENORA: The The Four Ruins are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumWoChien_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumWoChien_Text_WardenPost:
	.string "The Wo Chien will not wait\nforever. Walk softly.$"

SanctumWoChien_EventScript_Legend::
	lockall
	msgbox SanctumWoChien_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_WO_CHIEN, 58
	waitse
	playmoncry SPECIES_WO_CHIEN, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumWoChien_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumWoChien_EventScript_Fainted
	releaseall
	end

SanctumWoChien_EventScript_Caught::
	setflag FLAG_LEG_WO_CHIEN
	removeobject 2
	msgbox SanctumWoChien_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumWoChien_EventScript_Fainted::
	setflag FLAG_LEG_WO_CHIEN
	removeobject 2
	msgbox SanctumWoChien_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumWoChien_Text_Presence:
	.string "Four sealed treasures: wood,\nblade, vessel and flame.$"

SanctumWoChien_Text_Caught:
	.string "The sanctum goes quiet. Wo\nChien chose to follow you.$"

SanctumWoChien_Text_Fainted:
	.string "Wo Chien fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

