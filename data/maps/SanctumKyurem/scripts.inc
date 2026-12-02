SanctumKyurem_MapScripts::
	.byte 0

SanctumKyurem_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_KYUREM, SanctumKyurem_Text_WardenIntro, SanctumKyurem_Text_WardenDefeat
	msgbox SanctumKyurem_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumKyurem_Text_WardenIntro:
	.string "LILA: The Truth and Ideals are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumKyurem_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumKyurem_Text_WardenPost:
	.string "The Kyurem will not wait\nforever. Walk softly.$"

SanctumKyurem_EventScript_Legend::
	lockall
	msgbox SanctumKyurem_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_KYUREM, 66
	waitse
	playmoncry SPECIES_KYUREM, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumKyurem_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumKyurem_EventScript_Fainted
	releaseall
	end

SanctumKyurem_EventScript_Caught::
	setflag FLAG_LEG_KYUREM
	removeobject 2
	msgbox SanctumKyurem_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumKyurem_EventScript_Fainted::
	setflag FLAG_LEG_KYUREM
	removeobject 2
	msgbox SanctumKyurem_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumKyurem_Text_Presence:
	.string "Two dragons born from a single\nsplit in the crust, and the\nfrozen shell where they fit\ptogether.$"

SanctumKyurem_Text_Caught:
	.string "The sanctum goes quiet. Kyurem\nchose to follow you.$"

SanctumKyurem_Text_Fainted:
	.string "Kyurem fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

