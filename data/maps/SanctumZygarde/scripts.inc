SanctumZygarde_MapScripts::
	.byte 0

SanctumZygarde_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_ZYGARDE, SanctumZygarde_Text_WardenIntro, SanctumZygarde_Text_WardenDefeat
	msgbox SanctumZygarde_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumZygarde_Text_WardenIntro:
	.string "LIZA: The Life and Death are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumZygarde_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumZygarde_Text_WardenPost:
	.string "The Zygarde will not wait\nforever. Walk softly.$"

SanctumZygarde_EventScript_Legend::
	lockall
	msgbox SanctumZygarde_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_ZYGARDE, 70
	waitse
	playmoncry SPECIES_ZYGARDE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumZygarde_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumZygarde_EventScript_Fainted
	releaseall
	end

SanctumZygarde_EventScript_Caught::
	setflag FLAG_LEG_ZYGARDE
	removeobject 2
	msgbox SanctumZygarde_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumZygarde_EventScript_Fainted::
	setflag FLAG_LEG_ZYGARDE
	removeobject 2
	msgbox SanctumZygarde_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumZygarde_Text_Presence:
	.string "Antlers of growth, wings of\nending, and the order keeper\nthat watches the balance.$"

SanctumZygarde_Text_Caught:
	.string "The sanctum goes quiet.\nZygarde chose to follow you.$"

SanctumZygarde_Text_Fainted:
	.string "Zygarde fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

