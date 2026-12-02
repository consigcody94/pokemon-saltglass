SanctumFezandipiti_MapScripts::
	.byte 0

SanctumFezandipiti_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_FEZANDIPITI, SanctumFezandipiti_Text_WardenIntro, SanctumFezandipiti_Text_WardenDefeat
	msgbox SanctumFezandipiti_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumFezandipiti_Text_WardenIntro:
	.string "BILL: The Treasures of the\nTide are not yours to take.\nMany have come through here.\pProve you are not one more who\nleaves empty handed.$"

SanctumFezandipiti_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumFezandipiti_Text_WardenPost:
	.string "The Fezandipiti will not wait\nforever. Walk softly.$"

SanctumFezandipiti_EventScript_Legend::
	lockall
	msgbox SanctumFezandipiti_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_FEZANDIPITI, 60
	waitse
	playmoncry SPECIES_FEZANDIPITI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumFezandipiti_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumFezandipiti_EventScript_Fainted
	releaseall
	end

SanctumFezandipiti_EventScript_Caught::
	setflag FLAG_LEG_FEZANDIPITI
	removeobject 2
	msgbox SanctumFezandipiti_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumFezandipiti_EventScript_Fainted::
	setflag FLAG_LEG_FEZANDIPITI
	removeobject 2
	msgbox SanctumFezandipiti_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumFezandipiti_Text_Presence:
	.string "Three thieves of the old canal\nand one masked mask-maker,\neach carrying a story of what\pthe Trust took from them.$"

SanctumFezandipiti_Text_Caught:
	.string "The sanctum goes quiet.\nFezandipiti chose to follow\nyou.$"

SanctumFezandipiti_Text_Fainted:
	.string "Fezandipiti fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

