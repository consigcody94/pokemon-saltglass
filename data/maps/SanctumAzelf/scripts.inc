SanctumAzelf_MapScripts::
	.byte 0

SanctumAzelf_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_AZELF, SanctumAzelf_Text_WardenIntro, SanctumAzelf_Text_WardenDefeat
	msgbox SanctumAzelf_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumAzelf_Text_WardenIntro:
	.string "PETER: The Lake Spirits are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumAzelf_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumAzelf_Text_WardenPost:
	.string "The Azelf will not wait\nforever. Walk softly.$"

SanctumAzelf_EventScript_Legend::
	lockall
	msgbox SanctumAzelf_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_AZELF, 38
	waitse
	playmoncry SPECIES_AZELF, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumAzelf_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumAzelf_EventScript_Fainted
	releaseall
	end

SanctumAzelf_EventScript_Caught::
	setflag FLAG_LEG_AZELF
	removeobject 2
	msgbox SanctumAzelf_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumAzelf_EventScript_Fainted::
	setflag FLAG_LEG_AZELF
	removeobject 2
	msgbox SanctumAzelf_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumAzelf_Text_Presence:
	.string "Three spirits of knowledge,\nemotion and will, tied to the\nthree flooded pits the Trust\pnever drained.$"

SanctumAzelf_Text_Caught:
	.string "The sanctum goes quiet. Azelf\nchose to follow you.$"

SanctumAzelf_Text_Fainted:
	.string "Azelf fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

