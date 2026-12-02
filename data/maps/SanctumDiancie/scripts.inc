SanctumDiancie_MapScripts::
	.byte 0

SanctumDiancie_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_DIANCIE, SanctumDiancie_Text_WardenIntro, SanctumDiancie_Text_WardenDefeat
	msgbox SanctumDiancie_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumDiancie_Text_WardenIntro:
	.string "KIMBERLY: The Mythic Relics\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumDiancie_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumDiancie_Text_WardenPost:
	.string "The Diancie will not wait\nforever. Walk softly.$"

SanctumDiancie_EventScript_Legend::
	lockall
	msgbox SanctumDiancie_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_DIANCIE, 72
	waitse
	playmoncry SPECIES_DIANCIE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumDiancie_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumDiancie_EventScript_Fainted
	releaseall
	end

SanctumDiancie_EventScript_Caught::
	setflag FLAG_LEG_DIANCIE
	removeobject 2
	msgbox SanctumDiancie_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumDiancie_EventScript_Fainted::
	setflag FLAG_LEG_DIANCIE
	removeobject 2
	msgbox SanctumDiancie_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumDiancie_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumDiancie_Text_Caught:
	.string "The sanctum goes quiet.\nDiancie chose to follow you.$"

SanctumDiancie_Text_Fainted:
	.string "Diancie fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

