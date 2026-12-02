SanctumKubfu_MapScripts::
	.byte 0

SanctumKubfu_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_KUBFU, SanctumKubfu_Text_WardenIntro, SanctumKubfu_Text_WardenDefeat
	msgbox SanctumKubfu_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumKubfu_Text_WardenIntro:
	.string "STACEY: The Heroes of the Old\nOath are not yours to take.\nMany have come through here.\pProve you are not one more who\nleaves empty handed.$"

SanctumKubfu_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumKubfu_Text_WardenPost:
	.string "The Kubfu will not wait\nforever. Walk softly.$"

SanctumKubfu_EventScript_Legend::
	lockall
	msgbox SanctumKubfu_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_KUBFU, 52
	waitse
	playmoncry SPECIES_KUBFU, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumKubfu_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumKubfu_EventScript_Fainted
	releaseall
	end

SanctumKubfu_EventScript_Caught::
	setflag FLAG_LEG_KUBFU
	removeobject 2
	msgbox SanctumKubfu_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumKubfu_EventScript_Fainted::
	setflag FLAG_LEG_KUBFU
	removeobject 2
	msgbox SanctumKubfu_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumKubfu_Text_Presence:
	.string "Sword, shield and the thing\nthat came before them both.$"

SanctumKubfu_Text_Caught:
	.string "The sanctum goes quiet. Kubfu\nchose to follow you.$"

SanctumKubfu_Text_Fainted:
	.string "Kubfu fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

