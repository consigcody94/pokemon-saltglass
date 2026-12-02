SanctumGenesect_MapScripts::
	.byte 0

SanctumGenesect_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_GENESECT, SanctumGenesect_Text_WardenIntro, SanctumGenesect_Text_WardenDefeat
	msgbox SanctumGenesect_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumGenesect_Text_WardenIntro:
	.string "DONNA: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumGenesect_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumGenesect_Text_WardenPost:
	.string "The Genesect will not wait\nforever. Walk softly.$"

SanctumGenesect_EventScript_Legend::
	lockall
	msgbox SanctumGenesect_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_GENESECT, 72
	waitse
	playmoncry SPECIES_GENESECT, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumGenesect_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumGenesect_EventScript_Fainted
	releaseall
	end

SanctumGenesect_EventScript_Caught::
	setflag FLAG_LEG_GENESECT
	removeobject 2
	msgbox SanctumGenesect_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumGenesect_EventScript_Fainted::
	setflag FLAG_LEG_GENESECT
	removeobject 2
	msgbox SanctumGenesect_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumGenesect_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumGenesect_Text_Caught:
	.string "The sanctum goes quiet.\nGenesect chose to follow you.$"

SanctumGenesect_Text_Fainted:
	.string "Genesect fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

