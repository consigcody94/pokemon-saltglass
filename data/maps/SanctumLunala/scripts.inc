SanctumLunala_MapScripts::
	.byte 0

SanctumLunala_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_LUNALA, SanctumLunala_Text_WardenIntro, SanctumLunala_Text_WardenDefeat
	msgbox SanctumLunala_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumLunala_Text_WardenIntro:
	.string "NORBERT: The Sun and Moon are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumLunala_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumLunala_Text_WardenPost:
	.string "The Lunala will not wait\nforever. Walk softly.$"

SanctumLunala_EventScript_Legend::
	lockall
	msgbox SanctumLunala_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_LUNALA, 62
	waitse
	playmoncry SPECIES_LUNALA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumLunala_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumLunala_EventScript_Fainted
	releaseall
	end

SanctumLunala_EventScript_Caught::
	setflag FLAG_LEG_LUNALA
	removeobject 2
	msgbox SanctumLunala_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumLunala_EventScript_Fainted::
	setflag FLAG_LEG_LUNALA
	removeobject 2
	msgbox SanctumLunala_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumLunala_Text_Presence:
	.string "A cosmic child that fell\nthrough the rift ceiling, and\nthe two forms it takes.$"

SanctumLunala_Text_Caught:
	.string "The sanctum goes quiet. Lunala\nchose to follow you.$"

SanctumLunala_Text_Fainted:
	.string "Lunala fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

