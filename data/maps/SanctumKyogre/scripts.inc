SanctumKyogre_MapScripts::
	.byte 0

SanctumKyogre_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_KYOGRE, SanctumKyogre_Text_WardenIntro, SanctumKyogre_Text_WardenDefeat
	msgbox SanctumKyogre_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumKyogre_Text_WardenIntro:
	.string "LARS: The Tide and Bedrock are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumKyogre_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumKyogre_Text_WardenPost:
	.string "The Kyogre will not wait\nforever. Walk softly.$"

SanctumKyogre_EventScript_Legend::
	lockall
	msgbox SanctumKyogre_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_KYOGRE, 65
	waitse
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumKyogre_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumKyogre_EventScript_Fainted
	releaseall
	end

SanctumKyogre_EventScript_Caught::
	setflag FLAG_LEG_KYOGRE
	removeobject 2
	msgbox SanctumKyogre_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumKyogre_EventScript_Fainted::
	setflag FLAG_LEG_KYOGRE
	removeobject 2
	msgbox SanctumKyogre_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumKyogre_Text_Presence:
	.string "The sea and the stone that the\nbasin split between them.$"

SanctumKyogre_Text_Caught:
	.string "The sanctum goes quiet. Kyogre\nchose to follow you.$"

SanctumKyogre_Text_Fainted:
	.string "Kyogre fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

