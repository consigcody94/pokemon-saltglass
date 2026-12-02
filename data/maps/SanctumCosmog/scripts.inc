SanctumCosmog_MapScripts::
	.byte 0

SanctumCosmog_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_COSMOG, SanctumCosmog_Text_WardenIntro, SanctumCosmog_Text_WardenDefeat
	msgbox SanctumCosmog_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumCosmog_Text_WardenIntro:
	.string "LEADS: The Sun and Moon are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumCosmog_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumCosmog_Text_WardenPost:
	.string "The Cosmog will not wait\nforever. Walk softly.$"

SanctumCosmog_EventScript_Legend::
	lockall
	msgbox SanctumCosmog_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_COSMOG, 55
	waitse
	playmoncry SPECIES_COSMOG, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumCosmog_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumCosmog_EventScript_Fainted
	releaseall
	end

SanctumCosmog_EventScript_Caught::
	setflag FLAG_LEG_COSMOG
	removeobject 2
	msgbox SanctumCosmog_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumCosmog_EventScript_Fainted::
	setflag FLAG_LEG_COSMOG
	removeobject 2
	msgbox SanctumCosmog_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumCosmog_Text_Presence:
	.string "A cosmic child that fell\nthrough the rift ceiling, and\nthe two forms it takes.$"

SanctumCosmog_Text_Caught:
	.string "The sanctum goes quiet. Cosmog\nchose to follow you.$"

SanctumCosmog_Text_Fainted:
	.string "Cosmog fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

