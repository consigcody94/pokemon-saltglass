SanctumKoraidon_MapScripts::
	.byte 0

SanctumKoraidon_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_KORAIDON, SanctumKoraidon_Text_WardenIntro, SanctumKoraidon_Text_WardenDefeat
	msgbox SanctumKoraidon_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumKoraidon_Text_WardenIntro:
	.string "HILLEL: The Paradox Pair are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumKoraidon_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumKoraidon_Text_WardenPost:
	.string "The Koraidon will not wait\nforever. Walk softly.$"

SanctumKoraidon_EventScript_Legend::
	lockall
	msgbox SanctumKoraidon_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_KORAIDON, 70
	waitse
	playmoncry SPECIES_KORAIDON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumKoraidon_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumKoraidon_EventScript_Fainted
	releaseall
	end

SanctumKoraidon_EventScript_Caught::
	setflag FLAG_LEG_KORAIDON
	removeobject 2
	msgbox SanctumKoraidon_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumKoraidon_EventScript_Fainted::
	setflag FLAG_LEG_KORAIDON
	removeobject 2
	msgbox SanctumKoraidon_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumKoraidon_Text_Presence:
	.string "Past and future in the same\nskin.$"

SanctumKoraidon_Text_Caught:
	.string "The sanctum goes quiet.\nKoraidon chose to follow you.$"

SanctumKoraidon_Text_Fainted:
	.string "Koraidon fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

