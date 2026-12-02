SanctumRayquaza_MapScripts::
	.byte 0

SanctumRayquaza_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_RAYQUAZA, SanctumRayquaza_Text_WardenIntro, SanctumRayquaza_Text_WardenDefeat
	msgbox SanctumRayquaza_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumRayquaza_Text_WardenIntro:
	.string "OMAR: The Tide and Bedrock are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumRayquaza_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumRayquaza_Text_WardenPost:
	.string "The Rayquaza will not wait\nforever. Walk softly.$"

SanctumRayquaza_EventScript_Legend::
	lockall
	msgbox SanctumRayquaza_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_RAYQUAZA, 70
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumRayquaza_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumRayquaza_EventScript_Fainted
	releaseall
	end

SanctumRayquaza_EventScript_Caught::
	setflag FLAG_LEG_RAYQUAZA
	removeobject 2
	msgbox SanctumRayquaza_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumRayquaza_EventScript_Fainted::
	setflag FLAG_LEG_RAYQUAZA
	removeobject 2
	msgbox SanctumRayquaza_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumRayquaza_Text_Presence:
	.string "The sea and the stone that the\nbasin split between them.$"

SanctumRayquaza_Text_Caught:
	.string "The sanctum goes quiet.\nRayquaza chose to follow you.$"

SanctumRayquaza_Text_Fainted:
	.string "Rayquaza fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

