SanctumNecrozma_MapScripts::
	.byte 0

SanctumNecrozma_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_NECROZMA, SanctumNecrozma_Text_WardenIntro, SanctumNecrozma_Text_WardenDefeat
	msgbox SanctumNecrozma_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumNecrozma_Text_WardenIntro:
	.string "CHRISTOPHE: The Sun and Moon\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumNecrozma_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumNecrozma_Text_WardenPost:
	.string "The Necrozma will not wait\nforever. Walk softly.$"

SanctumNecrozma_EventScript_Legend::
	lockall
	msgbox SanctumNecrozma_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_NECROZMA, 72
	waitse
	playmoncry SPECIES_NECROZMA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumNecrozma_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumNecrozma_EventScript_Fainted
	releaseall
	end

SanctumNecrozma_EventScript_Caught::
	setflag FLAG_LEG_NECROZMA
	removeobject 2
	msgbox SanctumNecrozma_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumNecrozma_EventScript_Fainted::
	setflag FLAG_LEG_NECROZMA
	removeobject 2
	msgbox SanctumNecrozma_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumNecrozma_Text_Presence:
	.string "A cosmic child that fell\nthrough the rift ceiling, and\nthe two forms it takes.$"

SanctumNecrozma_Text_Caught:
	.string "The sanctum goes quiet.\nNecrozma chose to follow you.$"

SanctumNecrozma_Text_Fainted:
	.string "Necrozma fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

