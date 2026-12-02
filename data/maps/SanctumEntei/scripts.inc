SanctumEntei_MapScripts::
	.byte 0

SanctumEntei_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_ENTEI, SanctumEntei_Text_WardenIntro, SanctumEntei_Text_WardenDefeat
	msgbox SanctumEntei_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumEntei_Text_WardenIntro:
	.string "CYNTHIA: The Rift Beasts are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumEntei_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumEntei_Text_WardenPost:
	.string "The Entei will not wait\nforever. Walk softly.$"

SanctumEntei_EventScript_Legend::
	lockall
	msgbox SanctumEntei_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_ENTEI, 46
	waitse
	playmoncry SPECIES_ENTEI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumEntei_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumEntei_EventScript_Fainted
	releaseall
	end

SanctumEntei_EventScript_Caught::
	setflag FLAG_LEG_ENTEI
	removeobject 2
	msgbox SanctumEntei_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumEntei_EventScript_Fainted::
	setflag FLAG_LEG_ENTEI
	removeobject 2
	msgbox SanctumEntei_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumEntei_Text_Presence:
	.string "Three beasts that died in the\nfirst tremor and rose from the\nash.$"

SanctumEntei_Text_Caught:
	.string "The sanctum goes quiet. Entei\nchose to follow you.$"

SanctumEntei_Text_Fainted:
	.string "Entei fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

