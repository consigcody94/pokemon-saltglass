SanctumKeldeo_MapScripts::
	.byte 0

SanctumKeldeo_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_KELDEO, SanctumKeldeo_Text_WardenIntro, SanctumKeldeo_Text_WardenDefeat
	msgbox SanctumKeldeo_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumKeldeo_Text_WardenIntro:
	.string "ISABELLE: The Mythic Relics\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumKeldeo_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumKeldeo_Text_WardenPost:
	.string "The Keldeo will not wait\nforever. Walk softly.$"

SanctumKeldeo_EventScript_Legend::
	lockall
	msgbox SanctumKeldeo_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_KELDEO, 72
	waitse
	playmoncry SPECIES_KELDEO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumKeldeo_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumKeldeo_EventScript_Fainted
	releaseall
	end

SanctumKeldeo_EventScript_Caught::
	setflag FLAG_LEG_KELDEO
	removeobject 2
	msgbox SanctumKeldeo_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumKeldeo_EventScript_Fainted::
	setflag FLAG_LEG_KELDEO
	removeobject 2
	msgbox SanctumKeldeo_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumKeldeo_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumKeldeo_Text_Caught:
	.string "The sanctum goes quiet. Keldeo\nchose to follow you.$"

SanctumKeldeo_Text_Fainted:
	.string "Keldeo fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

