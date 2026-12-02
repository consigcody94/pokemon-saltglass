SanctumShaymin_MapScripts::
	.byte 0

SanctumShaymin_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_SHAYMIN, SanctumShaymin_Text_WardenIntro, SanctumShaymin_Text_WardenDefeat
	msgbox SanctumShaymin_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumShaymin_Text_WardenIntro:
	.string "TAMMY: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumShaymin_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumShaymin_Text_WardenPost:
	.string "The Shaymin will not wait\nforever. Walk softly.$"

SanctumShaymin_EventScript_Legend::
	lockall
	msgbox SanctumShaymin_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_SHAYMIN, 72
	waitse
	playmoncry SPECIES_SHAYMIN, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumShaymin_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumShaymin_EventScript_Fainted
	releaseall
	end

SanctumShaymin_EventScript_Caught::
	setflag FLAG_LEG_SHAYMIN
	removeobject 2
	msgbox SanctumShaymin_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumShaymin_EventScript_Fainted::
	setflag FLAG_LEG_SHAYMIN
	removeobject 2
	msgbox SanctumShaymin_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumShaymin_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumShaymin_Text_Caught:
	.string "The sanctum goes quiet.\nShaymin chose to follow you.$"

SanctumShaymin_Text_Fainted:
	.string "Shaymin fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

