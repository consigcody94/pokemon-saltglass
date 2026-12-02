SanctumYveltal_MapScripts::
	.byte 0

SanctumYveltal_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_YVELTAL, SanctumYveltal_Text_WardenIntro, SanctumYveltal_Text_WardenDefeat
	msgbox SanctumYveltal_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumYveltal_Text_WardenIntro:
	.string "JENNIE: The Life and Death are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumYveltal_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumYveltal_Text_WardenPost:
	.string "The Yveltal will not wait\nforever. Walk softly.$"

SanctumYveltal_EventScript_Legend::
	lockall
	msgbox SanctumYveltal_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_YVELTAL, 66
	waitse
	playmoncry SPECIES_YVELTAL, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumYveltal_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumYveltal_EventScript_Fainted
	releaseall
	end

SanctumYveltal_EventScript_Caught::
	setflag FLAG_LEG_YVELTAL
	removeobject 2
	msgbox SanctumYveltal_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumYveltal_EventScript_Fainted::
	setflag FLAG_LEG_YVELTAL
	removeobject 2
	msgbox SanctumYveltal_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumYveltal_Text_Presence:
	.string "Antlers of growth, wings of\nending, and the order keeper\nthat watches the balance.$"

SanctumYveltal_Text_Caught:
	.string "The sanctum goes quiet.\nYveltal chose to follow you.$"

SanctumYveltal_Text_Fainted:
	.string "Yveltal fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

