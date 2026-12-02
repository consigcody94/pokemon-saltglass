SanctumTornadus_MapScripts::
	.byte 0

SanctumTornadus_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_TORNADUS, SanctumTornadus_Text_WardenIntro, SanctumTornadus_Text_WardenDefeat
	msgbox SanctumTornadus_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumTornadus_Text_WardenIntro:
	.string "MAHMOUD: The Forces of Nature\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumTornadus_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumTornadus_Text_WardenPost:
	.string "The Tornadus will not wait\nforever. Walk softly.$"

SanctumTornadus_EventScript_Legend::
	lockall
	msgbox SanctumTornadus_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_TORNADUS, 52
	waitse
	playmoncry SPECIES_TORNADUS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumTornadus_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumTornadus_EventScript_Fainted
	releaseall
	end

SanctumTornadus_EventScript_Caught::
	setflag FLAG_LEG_TORNADUS
	removeobject 2
	msgbox SanctumTornadus_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumTornadus_EventScript_Fainted::
	setflag FLAG_LEG_TORNADUS
	removeobject 2
	msgbox SanctumTornadus_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumTornadus_Text_Presence:
	.string "Wind, thunder and soil, as old\nas the salt flats.$"

SanctumTornadus_Text_Caught:
	.string "The sanctum goes quiet.\nTornadus chose to follow you.$"

SanctumTornadus_Text_Fainted:
	.string "Tornadus fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

