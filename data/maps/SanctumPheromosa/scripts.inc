SanctumPheromosa_MapScripts::
	.byte 0

SanctumPheromosa_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_PHEROMOSA, SanctumPheromosa_Text_WardenIntro, SanctumPheromosa_Text_WardenDefeat
	msgbox SanctumPheromosa_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumPheromosa_Text_WardenIntro:
	.string "BERTRAND: The Ultra Beasts are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumPheromosa_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumPheromosa_Text_WardenPost:
	.string "The Pheromosa will not wait\nforever. Walk softly.$"

SanctumPheromosa_EventScript_Legend::
	lockall
	msgbox SanctumPheromosa_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_PHEROMOSA, 60
	waitse
	playmoncry SPECIES_PHEROMOSA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumPheromosa_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumPheromosa_EventScript_Fainted
	releaseall
	end

SanctumPheromosa_EventScript_Caught::
	setflag FLAG_LEG_PHEROMOSA
	removeobject 2
	msgbox SanctumPheromosa_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumPheromosa_EventScript_Fainted::
	setflag FLAG_LEG_PHEROMOSA
	removeobject 2
	msgbox SanctumPheromosa_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumPheromosa_Text_Presence:
	.string "Creatures that fell through\nthe sky and never went home.$"

SanctumPheromosa_Text_Caught:
	.string "The sanctum goes quiet.\nPheromosa chose to follow you.$"

SanctumPheromosa_Text_Fainted:
	.string "Pheromosa fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

