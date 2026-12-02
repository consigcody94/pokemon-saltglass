SanctumBlacephalon_MapScripts::
	.byte 0

SanctumBlacephalon_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_BLACEPHALON, SanctumBlacephalon_Text_WardenIntro, SanctumBlacephalon_Text_WardenDefeat
	msgbox SanctumBlacephalon_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumBlacephalon_Text_WardenIntro:
	.string "TERESA: The Ultra Beasts are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumBlacephalon_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumBlacephalon_Text_WardenPost:
	.string "The Blacephalon will not wait\nforever. Walk softly.$"

SanctumBlacephalon_EventScript_Legend::
	lockall
	msgbox SanctumBlacephalon_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_BLACEPHALON, 62
	waitse
	playmoncry SPECIES_BLACEPHALON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumBlacephalon_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumBlacephalon_EventScript_Fainted
	releaseall
	end

SanctumBlacephalon_EventScript_Caught::
	setflag FLAG_LEG_BLACEPHALON
	removeobject 2
	msgbox SanctumBlacephalon_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumBlacephalon_EventScript_Fainted::
	setflag FLAG_LEG_BLACEPHALON
	removeobject 2
	msgbox SanctumBlacephalon_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumBlacephalon_Text_Presence:
	.string "Creatures that fell through\nthe sky and never went home.$"

SanctumBlacephalon_Text_Caught:
	.string "The sanctum goes quiet.\nBlacephalon chose to follow\nyou.$"

SanctumBlacephalon_Text_Fainted:
	.string "Blacephalon fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

