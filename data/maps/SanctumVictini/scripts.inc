SanctumVictini_MapScripts::
	.byte 0

SanctumVictini_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_VICTINI, SanctumVictini_Text_WardenIntro, SanctumVictini_Text_WardenDefeat
	msgbox SanctumVictini_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumVictini_Text_WardenIntro:
	.string "SHEL: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumVictini_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumVictini_Text_WardenPost:
	.string "The Victini will not wait\nforever. Walk softly.$"

SanctumVictini_EventScript_Legend::
	lockall
	msgbox SanctumVictini_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_VICTINI, 72
	waitse
	playmoncry SPECIES_VICTINI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumVictini_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumVictini_EventScript_Fainted
	releaseall
	end

SanctumVictini_EventScript_Caught::
	setflag FLAG_LEG_VICTINI
	removeobject 2
	msgbox SanctumVictini_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumVictini_EventScript_Fainted::
	setflag FLAG_LEG_VICTINI
	removeobject 2
	msgbox SanctumVictini_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumVictini_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumVictini_Text_Caught:
	.string "The sanctum goes quiet.\nVictini chose to follow you.$"

SanctumVictini_Text_Fainted:
	.string "Victini fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

