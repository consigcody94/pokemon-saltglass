SanctumXerneas_MapScripts::
	.byte 0

SanctumXerneas_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_XERNEAS, SanctumXerneas_Text_WardenIntro, SanctumXerneas_Text_WardenDefeat
	msgbox SanctumXerneas_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumXerneas_Text_WardenIntro:
	.string "COLIN: The Life and Death are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumXerneas_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumXerneas_Text_WardenPost:
	.string "The Xerneas will not wait\nforever. Walk softly.$"

SanctumXerneas_EventScript_Legend::
	lockall
	msgbox SanctumXerneas_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_XERNEAS, 66
	waitse
	playmoncry SPECIES_XERNEAS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumXerneas_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumXerneas_EventScript_Fainted
	releaseall
	end

SanctumXerneas_EventScript_Caught::
	setflag FLAG_LEG_XERNEAS
	removeobject 2
	msgbox SanctumXerneas_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumXerneas_EventScript_Fainted::
	setflag FLAG_LEG_XERNEAS
	removeobject 2
	msgbox SanctumXerneas_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumXerneas_Text_Presence:
	.string "Antlers of growth, wings of\nending, and the order keeper\nthat watches the balance.$"

SanctumXerneas_Text_Caught:
	.string "The sanctum goes quiet.\nXerneas chose to follow you.$"

SanctumXerneas_Text_Fainted:
	.string "Xerneas fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

