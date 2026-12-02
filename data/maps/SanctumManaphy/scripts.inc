SanctumManaphy_MapScripts::
	.byte 0

SanctumManaphy_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_MANAPHY, SanctumManaphy_Text_WardenIntro, SanctumManaphy_Text_WardenDefeat
	msgbox SanctumManaphy_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumManaphy_Text_WardenIntro:
	.string "CELESTE: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumManaphy_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumManaphy_Text_WardenPost:
	.string "The Manaphy will not wait\nforever. Walk softly.$"

SanctumManaphy_EventScript_Legend::
	lockall
	msgbox SanctumManaphy_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_MANAPHY, 72
	waitse
	playmoncry SPECIES_MANAPHY, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumManaphy_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumManaphy_EventScript_Fainted
	releaseall
	end

SanctumManaphy_EventScript_Caught::
	setflag FLAG_LEG_MANAPHY
	removeobject 2
	msgbox SanctumManaphy_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumManaphy_EventScript_Fainted::
	setflag FLAG_LEG_MANAPHY
	removeobject 2
	msgbox SanctumManaphy_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumManaphy_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumManaphy_Text_Caught:
	.string "The sanctum goes quiet.\nManaphy chose to follow you.$"

SanctumManaphy_Text_Fainted:
	.string "Manaphy fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

