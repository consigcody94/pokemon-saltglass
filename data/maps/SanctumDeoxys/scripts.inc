SanctumDeoxys_MapScripts::
	.byte 0

SanctumDeoxys_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_DEOXYS, SanctumDeoxys_Text_WardenIntro, SanctumDeoxys_Text_WardenDefeat
	msgbox SanctumDeoxys_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumDeoxys_Text_WardenIntro:
	.string "KIKKI: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumDeoxys_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumDeoxys_Text_WardenPost:
	.string "The Deoxys will not wait\nforever. Walk softly.$"

SanctumDeoxys_EventScript_Legend::
	lockall
	msgbox SanctumDeoxys_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_DEOXYS, 76
	waitse
	playmoncry SPECIES_DEOXYS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumDeoxys_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumDeoxys_EventScript_Fainted
	releaseall
	end

SanctumDeoxys_EventScript_Caught::
	setflag FLAG_LEG_DEOXYS
	removeobject 2
	msgbox SanctumDeoxys_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumDeoxys_EventScript_Fainted::
	setflag FLAG_LEG_DEOXYS
	removeobject 2
	msgbox SanctumDeoxys_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumDeoxys_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumDeoxys_Text_Caught:
	.string "The sanctum goes quiet. Deoxys\nchose to follow you.$"

SanctumDeoxys_Text_Fainted:
	.string "Deoxys fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

