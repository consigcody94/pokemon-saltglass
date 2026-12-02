SanctumRaikou_MapScripts::
	.byte 0

SanctumRaikou_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_RAIKOU, SanctumRaikou_Text_WardenIntro, SanctumRaikou_Text_WardenDefeat
	msgbox SanctumRaikou_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumRaikou_Text_WardenIntro:
	.string "PABLO: The Rift Beasts are not\nyours to take. Many have come\nthrough here. Prove you are\pnot one more who leaves empty\nhanded.$"

SanctumRaikou_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumRaikou_Text_WardenPost:
	.string "The Raikou will not wait\nforever. Walk softly.$"

SanctumRaikou_EventScript_Legend::
	lockall
	msgbox SanctumRaikou_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_RAIKOU, 46
	waitse
	playmoncry SPECIES_RAIKOU, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumRaikou_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumRaikou_EventScript_Fainted
	releaseall
	end

SanctumRaikou_EventScript_Caught::
	setflag FLAG_LEG_RAIKOU
	removeobject 2
	msgbox SanctumRaikou_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumRaikou_EventScript_Fainted::
	setflag FLAG_LEG_RAIKOU
	removeobject 2
	msgbox SanctumRaikou_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumRaikou_Text_Presence:
	.string "Three beasts that died in the\nfirst tremor and rose from the\nash.$"

SanctumRaikou_Text_Caught:
	.string "The sanctum goes quiet. Raikou\nchose to follow you.$"

SanctumRaikou_Text_Fainted:
	.string "Raikou fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

