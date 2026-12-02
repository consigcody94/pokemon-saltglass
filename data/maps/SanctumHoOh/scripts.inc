SanctumHoOh_MapScripts::
	.byte 0

SanctumHoOh_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_HO_OH, SanctumHoOh_Text_WardenIntro, SanctumHoOh_Text_WardenDefeat
	msgbox SanctumHoOh_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumHoOh_Text_WardenIntro:
	.string "VALENTIN: The Sky and Steam\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumHoOh_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumHoOh_Text_WardenPost:
	.string "The Ho-Oh will not wait\nforever. Walk softly.$"

SanctumHoOh_EventScript_Legend::
	lockall
	msgbox SanctumHoOh_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_HO_OH, 58
	waitse
	playmoncry SPECIES_HO_OH, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumHoOh_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumHoOh_EventScript_Fainted
	releaseall
	end

SanctumHoOh_EventScript_Caught::
	setflag FLAG_LEG_HO_OH
	removeobject 2
	msgbox SanctumHoOh_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumHoOh_EventScript_Fainted::
	setflag FLAG_LEG_HO_OH
	removeobject 2
	msgbox SanctumHoOh_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumHoOh_Text_Presence:
	.string "Two wings above the steam\nplume.$"

SanctumHoOh_Text_Caught:
	.string "The sanctum goes quiet. Ho-Oh\nchose to follow you.$"

SanctumHoOh_Text_Fainted:
	.string "Ho-Oh fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

