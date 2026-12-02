SanctumHoopa_MapScripts::
	.byte 0

SanctumHoopa_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_HOOPA, SanctumHoopa_Text_WardenIntro, SanctumHoopa_Text_WardenDefeat
	msgbox SanctumHoopa_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumHoopa_Text_WardenIntro:
	.string "HEATHER: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumHoopa_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumHoopa_Text_WardenPost:
	.string "The Hoopa will not wait\nforever. Walk softly.$"

SanctumHoopa_EventScript_Legend::
	lockall
	msgbox SanctumHoopa_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_HOOPA, 72
	waitse
	playmoncry SPECIES_HOOPA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumHoopa_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumHoopa_EventScript_Fainted
	releaseall
	end

SanctumHoopa_EventScript_Caught::
	setflag FLAG_LEG_HOOPA
	removeobject 2
	msgbox SanctumHoopa_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumHoopa_EventScript_Fainted::
	setflag FLAG_LEG_HOOPA
	removeobject 2
	msgbox SanctumHoopa_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumHoopa_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumHoopa_Text_Caught:
	.string "The sanctum goes quiet. Hoopa\nchose to follow you.$"

SanctumHoopa_Text_Fainted:
	.string "Hoopa fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

