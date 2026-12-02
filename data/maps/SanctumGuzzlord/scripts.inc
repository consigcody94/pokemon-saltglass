SanctumGuzzlord_MapScripts::
	.byte 0

SanctumGuzzlord_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_GUZZLORD, SanctumGuzzlord_Text_WardenIntro, SanctumGuzzlord_Text_WardenDefeat
	msgbox SanctumGuzzlord_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumGuzzlord_Text_WardenIntro:
	.string "AMARTH: The Ultra Beasts are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumGuzzlord_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumGuzzlord_Text_WardenPost:
	.string "The Guzzlord will not wait\nforever. Walk softly.$"

SanctumGuzzlord_EventScript_Legend::
	lockall
	msgbox SanctumGuzzlord_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_GUZZLORD, 64
	waitse
	playmoncry SPECIES_GUZZLORD, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumGuzzlord_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumGuzzlord_EventScript_Fainted
	releaseall
	end

SanctumGuzzlord_EventScript_Caught::
	setflag FLAG_LEG_GUZZLORD
	removeobject 2
	msgbox SanctumGuzzlord_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumGuzzlord_EventScript_Fainted::
	setflag FLAG_LEG_GUZZLORD
	removeobject 2
	msgbox SanctumGuzzlord_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumGuzzlord_Text_Presence:
	.string "Creatures that fell through\nthe sky and never went home.$"

SanctumGuzzlord_Text_Caught:
	.string "The sanctum goes quiet.\nGuzzlord chose to follow you.$"

SanctumGuzzlord_Text_Fainted:
	.string "Guzzlord fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

