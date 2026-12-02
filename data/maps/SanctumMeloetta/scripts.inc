SanctumMeloetta_MapScripts::
	.byte 0

SanctumMeloetta_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_MELOETTA, SanctumMeloetta_Text_WardenIntro, SanctumMeloetta_Text_WardenDefeat
	msgbox SanctumMeloetta_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumMeloetta_Text_WardenIntro:
	.string "NIKOLAI: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumMeloetta_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumMeloetta_Text_WardenPost:
	.string "The Meloetta will not wait\nforever. Walk softly.$"

SanctumMeloetta_EventScript_Legend::
	lockall
	msgbox SanctumMeloetta_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_MELOETTA, 72
	waitse
	playmoncry SPECIES_MELOETTA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumMeloetta_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumMeloetta_EventScript_Fainted
	releaseall
	end

SanctumMeloetta_EventScript_Caught::
	setflag FLAG_LEG_MELOETTA
	removeobject 2
	msgbox SanctumMeloetta_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumMeloetta_EventScript_Fainted::
	setflag FLAG_LEG_MELOETTA
	removeobject 2
	msgbox SanctumMeloetta_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumMeloetta_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumMeloetta_Text_Caught:
	.string "The sanctum goes quiet.\nMeloetta chose to follow you.$"

SanctumMeloetta_Text_Fainted:
	.string "Meloetta fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

