SanctumPhione_MapScripts::
	.byte 0

SanctumPhione_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_PHIONE, SanctumPhione_Text_WardenIntro, SanctumPhione_Text_WardenDefeat
	msgbox SanctumPhione_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumPhione_Text_WardenIntro:
	.string "IMA: The Mythic Relics are not\nyours to take. Many have come\nthrough here. Prove you are\pnot one more who leaves empty\nhanded.$"

SanctumPhione_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumPhione_Text_WardenPost:
	.string "The Phione will not wait\nforever. Walk softly.$"

SanctumPhione_EventScript_Legend::
	lockall
	msgbox SanctumPhione_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_PHIONE, 72
	waitse
	playmoncry SPECIES_PHIONE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumPhione_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumPhione_EventScript_Fainted
	releaseall
	end

SanctumPhione_EventScript_Caught::
	setflag FLAG_LEG_PHIONE
	removeobject 2
	msgbox SanctumPhione_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumPhione_EventScript_Fainted::
	setflag FLAG_LEG_PHIONE
	removeobject 2
	msgbox SanctumPhione_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumPhione_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumPhione_Text_Caught:
	.string "The sanctum goes quiet. Phione\nchose to follow you.$"

SanctumPhione_Text_Fainted:
	.string "Phione fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

