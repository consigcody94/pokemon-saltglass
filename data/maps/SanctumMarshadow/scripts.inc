SanctumMarshadow_MapScripts::
	.byte 0

SanctumMarshadow_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_MARSHADOW, SanctumMarshadow_Text_WardenIntro, SanctumMarshadow_Text_WardenDefeat
	msgbox SanctumMarshadow_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumMarshadow_Text_WardenIntro:
	.string "SHANKAR: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumMarshadow_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumMarshadow_Text_WardenPost:
	.string "The Marshadow will not wait\nforever. Walk softly.$"

SanctumMarshadow_EventScript_Legend::
	lockall
	msgbox SanctumMarshadow_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_MARSHADOW, 72
	waitse
	playmoncry SPECIES_MARSHADOW, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumMarshadow_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumMarshadow_EventScript_Fainted
	releaseall
	end

SanctumMarshadow_EventScript_Caught::
	setflag FLAG_LEG_MARSHADOW
	removeobject 2
	msgbox SanctumMarshadow_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumMarshadow_EventScript_Fainted::
	setflag FLAG_LEG_MARSHADOW
	removeobject 2
	msgbox SanctumMarshadow_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumMarshadow_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumMarshadow_Text_Caught:
	.string "The sanctum goes quiet.\nMarshadow chose to follow you.$"

SanctumMarshadow_Text_Fainted:
	.string "Marshadow fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

