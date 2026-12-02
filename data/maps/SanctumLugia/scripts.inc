SanctumLugia_MapScripts::
	.byte 0

SanctumLugia_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_LUGIA, SanctumLugia_Text_WardenIntro, SanctumLugia_Text_WardenDefeat
	msgbox SanctumLugia_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumLugia_Text_WardenIntro:
	.string "MERAT: The Sky and Steam are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumLugia_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumLugia_Text_WardenPost:
	.string "The Lugia will not wait\nforever. Walk softly.$"

SanctumLugia_EventScript_Legend::
	lockall
	msgbox SanctumLugia_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_LUGIA, 58
	waitse
	playmoncry SPECIES_LUGIA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumLugia_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumLugia_EventScript_Fainted
	releaseall
	end

SanctumLugia_EventScript_Caught::
	setflag FLAG_LEG_LUGIA
	removeobject 2
	msgbox SanctumLugia_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumLugia_EventScript_Fainted::
	setflag FLAG_LEG_LUGIA
	removeobject 2
	msgbox SanctumLugia_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumLugia_Text_Presence:
	.string "Two wings above the steam\nplume.$"

SanctumLugia_Text_Caught:
	.string "The sanctum goes quiet. Lugia\nchose to follow you.$"

SanctumLugia_Text_Fainted:
	.string "Lugia fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

