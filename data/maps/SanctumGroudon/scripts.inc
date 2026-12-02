SanctumGroudon_MapScripts::
	.byte 0

SanctumGroudon_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_GROUDON, SanctumGroudon_Text_WardenIntro, SanctumGroudon_Text_WardenDefeat
	msgbox SanctumGroudon_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumGroudon_Text_WardenIntro:
	.string "SCOTT: The Tide and Bedrock\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumGroudon_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumGroudon_Text_WardenPost:
	.string "The Groudon will not wait\nforever. Walk softly.$"

SanctumGroudon_EventScript_Legend::
	lockall
	msgbox SanctumGroudon_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_GROUDON, 65
	waitse
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumGroudon_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumGroudon_EventScript_Fainted
	releaseall
	end

SanctumGroudon_EventScript_Caught::
	setflag FLAG_LEG_GROUDON
	removeobject 2
	msgbox SanctumGroudon_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumGroudon_EventScript_Fainted::
	setflag FLAG_LEG_GROUDON
	removeobject 2
	msgbox SanctumGroudon_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumGroudon_Text_Presence:
	.string "The sea and the stone that the\nbasin split between them.$"

SanctumGroudon_Text_Caught:
	.string "The sanctum goes quiet.\nGroudon chose to follow you.$"

SanctumGroudon_Text_Fainted:
	.string "Groudon fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

