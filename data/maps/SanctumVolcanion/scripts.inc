SanctumVolcanion_MapScripts::
	.byte 0

SanctumVolcanion_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_VOLCANION, SanctumVolcanion_Text_WardenIntro, SanctumVolcanion_Text_WardenDefeat
	msgbox SanctumVolcanion_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumVolcanion_Text_WardenIntro:
	.string "LAURIANNE: The Mythic Relics\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumVolcanion_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumVolcanion_Text_WardenPost:
	.string "The Volcanion will not wait\nforever. Walk softly.$"

SanctumVolcanion_EventScript_Legend::
	lockall
	msgbox SanctumVolcanion_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_VOLCANION, 72
	waitse
	playmoncry SPECIES_VOLCANION, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumVolcanion_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumVolcanion_EventScript_Fainted
	releaseall
	end

SanctumVolcanion_EventScript_Caught::
	setflag FLAG_LEG_VOLCANION
	removeobject 2
	msgbox SanctumVolcanion_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumVolcanion_EventScript_Fainted::
	setflag FLAG_LEG_VOLCANION
	removeobject 2
	msgbox SanctumVolcanion_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumVolcanion_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumVolcanion_Text_Caught:
	.string "The sanctum goes quiet.\nVolcanion chose to follow you.$"

SanctumVolcanion_Text_Fainted:
	.string "Volcanion fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

