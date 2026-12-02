SanctumDarkrai_MapScripts::
	.byte 0

SanctumDarkrai_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_DARKRAI, SanctumDarkrai_Text_WardenIntro, SanctumDarkrai_Text_WardenDefeat
	msgbox SanctumDarkrai_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumDarkrai_Text_WardenIntro:
	.string "ANATOLY: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumDarkrai_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumDarkrai_Text_WardenPost:
	.string "The Darkrai will not wait\nforever. Walk softly.$"

SanctumDarkrai_EventScript_Legend::
	lockall
	msgbox SanctumDarkrai_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_DARKRAI, 72
	waitse
	playmoncry SPECIES_DARKRAI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumDarkrai_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumDarkrai_EventScript_Fainted
	releaseall
	end

SanctumDarkrai_EventScript_Caught::
	setflag FLAG_LEG_DARKRAI
	removeobject 2
	msgbox SanctumDarkrai_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumDarkrai_EventScript_Fainted::
	setflag FLAG_LEG_DARKRAI
	removeobject 2
	msgbox SanctumDarkrai_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumDarkrai_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumDarkrai_Text_Caught:
	.string "The sanctum goes quiet.\nDarkrai chose to follow you.$"

SanctumDarkrai_Text_Fainted:
	.string "Darkrai fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

