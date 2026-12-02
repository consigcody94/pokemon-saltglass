SanctumMiraidon_MapScripts::
	.byte 0

SanctumMiraidon_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_MIRAIDON, SanctumMiraidon_Text_WardenIntro, SanctumMiraidon_Text_WardenDefeat
	msgbox SanctumMiraidon_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumMiraidon_Text_WardenIntro:
	.string "CATHY: The Paradox Pair are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumMiraidon_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumMiraidon_Text_WardenPost:
	.string "The Miraidon will not wait\nforever. Walk softly.$"

SanctumMiraidon_EventScript_Legend::
	lockall
	msgbox SanctumMiraidon_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_MIRAIDON, 70
	waitse
	playmoncry SPECIES_MIRAIDON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumMiraidon_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumMiraidon_EventScript_Fainted
	releaseall
	end

SanctumMiraidon_EventScript_Caught::
	setflag FLAG_LEG_MIRAIDON
	removeobject 2
	msgbox SanctumMiraidon_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumMiraidon_EventScript_Fainted::
	setflag FLAG_LEG_MIRAIDON
	removeobject 2
	msgbox SanctumMiraidon_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumMiraidon_Text_Presence:
	.string "Past and future in the same\nskin.$"

SanctumMiraidon_Text_Caught:
	.string "The sanctum goes quiet.\nMiraidon chose to follow you.$"

SanctumMiraidon_Text_Fainted:
	.string "Miraidon fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

