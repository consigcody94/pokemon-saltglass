SanctumPecharunt_MapScripts::
	.byte 0

SanctumPecharunt_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_PECHARUNT, SanctumPecharunt_Text_WardenIntro, SanctumPecharunt_Text_WardenDefeat
	msgbox SanctumPecharunt_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumPecharunt_Text_WardenIntro:
	.string "JAY: The Mythic Relics are not\nyours to take. Many have come\nthrough here. Prove you are\pnot one more who leaves empty\nhanded.$"

SanctumPecharunt_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumPecharunt_Text_WardenPost:
	.string "The Pecharunt will not wait\nforever. Walk softly.$"

SanctumPecharunt_EventScript_Legend::
	lockall
	msgbox SanctumPecharunt_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_PECHARUNT, 75
	waitse
	playmoncry SPECIES_PECHARUNT, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumPecharunt_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumPecharunt_EventScript_Fainted
	releaseall
	end

SanctumPecharunt_EventScript_Caught::
	setflag FLAG_LEG_PECHARUNT
	removeobject 2
	msgbox SanctumPecharunt_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumPecharunt_EventScript_Fainted::
	setflag FLAG_LEG_PECHARUNT
	removeobject 2
	msgbox SanctumPecharunt_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumPecharunt_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumPecharunt_Text_Caught:
	.string "The sanctum goes quiet.\nPecharunt chose to follow you.$"

SanctumPecharunt_Text_Fainted:
	.string "Pecharunt fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

