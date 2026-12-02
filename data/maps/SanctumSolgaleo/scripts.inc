SanctumSolgaleo_MapScripts::
	.byte 0

SanctumSolgaleo_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_SOLGALEO, SanctumSolgaleo_Text_WardenIntro, SanctumSolgaleo_Text_WardenDefeat
	msgbox SanctumSolgaleo_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumSolgaleo_Text_WardenIntro:
	.string "DARREN: The Sun and Moon are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumSolgaleo_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumSolgaleo_Text_WardenPost:
	.string "The Solgaleo will not wait\nforever. Walk softly.$"

SanctumSolgaleo_EventScript_Legend::
	lockall
	msgbox SanctumSolgaleo_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_SOLGALEO, 62
	waitse
	playmoncry SPECIES_SOLGALEO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumSolgaleo_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumSolgaleo_EventScript_Fainted
	releaseall
	end

SanctumSolgaleo_EventScript_Caught::
	setflag FLAG_LEG_SOLGALEO
	removeobject 2
	msgbox SanctumSolgaleo_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumSolgaleo_EventScript_Fainted::
	setflag FLAG_LEG_SOLGALEO
	removeobject 2
	msgbox SanctumSolgaleo_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumSolgaleo_Text_Presence:
	.string "A cosmic child that fell\nthrough the rift ceiling, and\nthe two forms it takes.$"

SanctumSolgaleo_Text_Caught:
	.string "The sanctum goes quiet.\nSolgaleo chose to follow you.$"

SanctumSolgaleo_Text_Fainted:
	.string "Solgaleo fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

