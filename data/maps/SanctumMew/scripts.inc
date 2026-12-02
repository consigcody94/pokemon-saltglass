SanctumMew_MapScripts::
	.byte 0

SanctumMew_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_MEW, SanctumMew_Text_WardenIntro, SanctumMew_Text_WardenDefeat
	msgbox SanctumMew_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumMew_Text_WardenIntro:
	.string "JITENDRA: The Mythic Relics\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumMew_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumMew_Text_WardenPost:
	.string "The Mew will not wait forever.\nWalk softly.$"

SanctumMew_EventScript_Legend::
	lockall
	msgbox SanctumMew_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_MEW, 72
	waitse
	playmoncry SPECIES_MEW, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumMew_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumMew_EventScript_Fainted
	releaseall
	end

SanctumMew_EventScript_Caught::
	setflag FLAG_LEG_MEW
	removeobject 2
	msgbox SanctumMew_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumMew_EventScript_Fainted::
	setflag FLAG_LEG_MEW
	removeobject 2
	msgbox SanctumMew_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumMew_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumMew_Text_Caught:
	.string "The sanctum goes quiet. Mew\nchose to follow you.$"

SanctumMew_Text_Fainted:
	.string "Mew fades into the stone. The\nArchivist in the Choosing Hall\ncan call it back, for a price.$"

