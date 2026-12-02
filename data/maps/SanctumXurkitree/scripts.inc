SanctumXurkitree_MapScripts::
	.byte 0

SanctumXurkitree_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_XURKITREE, SanctumXurkitree_Text_WardenIntro, SanctumXurkitree_Text_WardenDefeat
	msgbox SanctumXurkitree_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumXurkitree_Text_WardenIntro:
	.string "CATHERINE: The Ultra Beasts\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumXurkitree_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumXurkitree_Text_WardenPost:
	.string "The Xurkitree will not wait\nforever. Walk softly.$"

SanctumXurkitree_EventScript_Legend::
	lockall
	msgbox SanctumXurkitree_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_XURKITREE, 60
	waitse
	playmoncry SPECIES_XURKITREE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumXurkitree_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumXurkitree_EventScript_Fainted
	releaseall
	end

SanctumXurkitree_EventScript_Caught::
	setflag FLAG_LEG_XURKITREE
	removeobject 2
	msgbox SanctumXurkitree_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumXurkitree_EventScript_Fainted::
	setflag FLAG_LEG_XURKITREE
	removeobject 2
	msgbox SanctumXurkitree_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumXurkitree_Text_Presence:
	.string "Creatures that fell through\nthe sky and never went home.$"

SanctumXurkitree_Text_Caught:
	.string "The sanctum goes quiet.\nXurkitree chose to follow you.$"

SanctumXurkitree_Text_Fainted:
	.string "Xurkitree fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

