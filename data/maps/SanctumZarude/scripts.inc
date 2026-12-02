SanctumZarude_MapScripts::
	.byte 0

SanctumZarude_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_ZARUDE, SanctumZarude_Text_WardenIntro, SanctumZarude_Text_WardenDefeat
	msgbox SanctumZarude_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumZarude_Text_WardenIntro:
	.string "SARAH: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumZarude_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumZarude_Text_WardenPost:
	.string "The Zarude will not wait\nforever. Walk softly.$"

SanctumZarude_EventScript_Legend::
	lockall
	msgbox SanctumZarude_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_ZARUDE, 75
	waitse
	playmoncry SPECIES_ZARUDE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumZarude_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumZarude_EventScript_Fainted
	releaseall
	end

SanctumZarude_EventScript_Caught::
	setflag FLAG_LEG_ZARUDE
	removeobject 2
	msgbox SanctumZarude_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumZarude_EventScript_Fainted::
	setflag FLAG_LEG_ZARUDE
	removeobject 2
	msgbox SanctumZarude_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumZarude_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumZarude_Text_Caught:
	.string "The sanctum goes quiet. Zarude\nchose to follow you.$"

SanctumZarude_Text_Fainted:
	.string "Zarude fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

