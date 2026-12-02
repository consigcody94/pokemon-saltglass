SanctumArceus_MapScripts::
	.byte 0

SanctumArceus_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_ARCEUS, SanctumArceus_Text_WardenIntro, SanctumArceus_Text_WardenDefeat
	msgbox SanctumArceus_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumArceus_Text_WardenIntro:
	.string "EILEEN: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumArceus_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumArceus_Text_WardenPost:
	.string "The Arceus will not wait\nforever. Walk softly.$"

SanctumArceus_EventScript_Legend::
	lockall
	msgbox SanctumArceus_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_ARCEUS, 85
	waitse
	playmoncry SPECIES_ARCEUS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumArceus_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumArceus_EventScript_Fainted
	releaseall
	end

SanctumArceus_EventScript_Caught::
	setflag FLAG_LEG_ARCEUS
	removeobject 2
	msgbox SanctumArceus_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumArceus_EventScript_Fainted::
	setflag FLAG_LEG_ARCEUS
	removeobject 2
	msgbox SanctumArceus_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumArceus_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumArceus_Text_Caught:
	.string "The sanctum goes quiet. Arceus\nchose to follow you.$"

SanctumArceus_Text_Fainted:
	.string "Arceus fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

