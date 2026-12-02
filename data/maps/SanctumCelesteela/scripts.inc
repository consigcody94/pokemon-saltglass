SanctumCelesteela_MapScripts::
	.byte 0

SanctumCelesteela_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_CELESTEELA, SanctumCelesteela_Text_WardenIntro, SanctumCelesteela_Text_WardenDefeat
	msgbox SanctumCelesteela_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumCelesteela_Text_WardenIntro:
	.string "JUHA: The Ultra Beasts are not\nyours to take. Many have come\nthrough here. Prove you are\pnot one more who leaves empty\nhanded.$"

SanctumCelesteela_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumCelesteela_Text_WardenPost:
	.string "The Celesteela will not wait\nforever. Walk softly.$"

SanctumCelesteela_EventScript_Legend::
	lockall
	msgbox SanctumCelesteela_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_CELESTEELA, 60
	waitse
	playmoncry SPECIES_CELESTEELA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumCelesteela_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumCelesteela_EventScript_Fainted
	releaseall
	end

SanctumCelesteela_EventScript_Caught::
	setflag FLAG_LEG_CELESTEELA
	removeobject 2
	msgbox SanctumCelesteela_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumCelesteela_EventScript_Fainted::
	setflag FLAG_LEG_CELESTEELA
	removeobject 2
	msgbox SanctumCelesteela_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumCelesteela_Text_Presence:
	.string "Creatures that fell through\nthe sky and never went home.$"

SanctumCelesteela_Text_Caught:
	.string "The sanctum goes quiet.\nCelesteela chose to follow\nyou.$"

SanctumCelesteela_Text_Fainted:
	.string "Celesteela fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

