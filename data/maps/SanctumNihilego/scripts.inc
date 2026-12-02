SanctumNihilego_MapScripts::
	.byte 0

SanctumNihilego_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_NIHILEGO, SanctumNihilego_Text_WardenIntro, SanctumNihilego_Text_WardenDefeat
	msgbox SanctumNihilego_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumNihilego_Text_WardenIntro:
	.string "SUSAN: The Ultra Beasts are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumNihilego_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumNihilego_Text_WardenPost:
	.string "The Nihilego will not wait\nforever. Walk softly.$"

SanctumNihilego_EventScript_Legend::
	lockall
	msgbox SanctumNihilego_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_NIHILEGO, 60
	waitse
	playmoncry SPECIES_NIHILEGO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumNihilego_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumNihilego_EventScript_Fainted
	releaseall
	end

SanctumNihilego_EventScript_Caught::
	setflag FLAG_LEG_NIHILEGO
	removeobject 2
	msgbox SanctumNihilego_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumNihilego_EventScript_Fainted::
	setflag FLAG_LEG_NIHILEGO
	removeobject 2
	msgbox SanctumNihilego_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumNihilego_Text_Presence:
	.string "Creatures that fell through\nthe sky and never went home.$"

SanctumNihilego_Text_Caught:
	.string "The sanctum goes quiet.\nNihilego chose to follow you.$"

SanctumNihilego_Text_Fainted:
	.string "Nihilego fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

