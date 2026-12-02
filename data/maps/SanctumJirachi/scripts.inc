SanctumJirachi_MapScripts::
	.byte 0

SanctumJirachi_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_JIRACHI, SanctumJirachi_Text_WardenIntro, SanctumJirachi_Text_WardenDefeat
	msgbox SanctumJirachi_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumJirachi_Text_WardenIntro:
	.string "GUNNAR: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumJirachi_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumJirachi_Text_WardenPost:
	.string "The Jirachi will not wait\nforever. Walk softly.$"

SanctumJirachi_EventScript_Legend::
	lockall
	msgbox SanctumJirachi_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_JIRACHI, 72
	waitse
	playmoncry SPECIES_JIRACHI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumJirachi_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumJirachi_EventScript_Fainted
	releaseall
	end

SanctumJirachi_EventScript_Caught::
	setflag FLAG_LEG_JIRACHI
	removeobject 2
	msgbox SanctumJirachi_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumJirachi_EventScript_Fainted::
	setflag FLAG_LEG_JIRACHI
	removeobject 2
	msgbox SanctumJirachi_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumJirachi_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumJirachi_Text_Caught:
	.string "The sanctum goes quiet.\nJirachi chose to follow you.$"

SanctumJirachi_Text_Fainted:
	.string "Jirachi fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

