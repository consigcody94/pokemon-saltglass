SanctumChiYu_MapScripts::
	.byte 0

SanctumChiYu_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_CHI_YU, SanctumChiYu_Text_WardenIntro, SanctumChiYu_Text_WardenDefeat
	msgbox SanctumChiYu_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumChiYu_Text_WardenIntro:
	.string "VICKY: The The Four Ruins are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumChiYu_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumChiYu_Text_WardenPost:
	.string "The Chi Yu will not wait\nforever. Walk softly.$"

SanctumChiYu_EventScript_Legend::
	lockall
	msgbox SanctumChiYu_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_CHI_YU, 58
	waitse
	playmoncry SPECIES_CHI_YU, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumChiYu_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumChiYu_EventScript_Fainted
	releaseall
	end

SanctumChiYu_EventScript_Caught::
	setflag FLAG_LEG_CHI_YU
	removeobject 2
	msgbox SanctumChiYu_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumChiYu_EventScript_Fainted::
	setflag FLAG_LEG_CHI_YU
	removeobject 2
	msgbox SanctumChiYu_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumChiYu_Text_Presence:
	.string "Four sealed treasures: wood,\nblade, vessel and flame.$"

SanctumChiYu_Text_Caught:
	.string "The sanctum goes quiet. Chi Yu\nchose to follow you.$"

SanctumChiYu_Text_Fainted:
	.string "Chi Yu fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

