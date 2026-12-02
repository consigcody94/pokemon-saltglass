SanctumMeltan_MapScripts::
	.byte 0

SanctumMeltan_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_MELTAN, SanctumMeltan_Text_WardenIntro, SanctumMeltan_Text_WardenDefeat
	msgbox SanctumMeltan_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumMeltan_Text_WardenIntro:
	.string "LOUIQA: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumMeltan_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumMeltan_Text_WardenPost:
	.string "The Meltan will not wait\nforever. Walk softly.$"

SanctumMeltan_EventScript_Legend::
	lockall
	msgbox SanctumMeltan_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_MELTAN, 72
	waitse
	playmoncry SPECIES_MELTAN, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumMeltan_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumMeltan_EventScript_Fainted
	releaseall
	end

SanctumMeltan_EventScript_Caught::
	setflag FLAG_LEG_MELTAN
	removeobject 2
	msgbox SanctumMeltan_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumMeltan_EventScript_Fainted::
	setflag FLAG_LEG_MELTAN
	removeobject 2
	msgbox SanctumMeltan_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumMeltan_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumMeltan_Text_Caught:
	.string "The sanctum goes quiet. Meltan\nchose to follow you.$"

SanctumMeltan_Text_Fainted:
	.string "Meltan fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

