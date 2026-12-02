SanctumZeraora_MapScripts::
	.byte 0

SanctumZeraora_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_ZERAORA, SanctumZeraora_Text_WardenIntro, SanctumZeraora_Text_WardenDefeat
	msgbox SanctumZeraora_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumZeraora_Text_WardenIntro:
	.string "HARV: The Mythic Relics are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumZeraora_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumZeraora_Text_WardenPost:
	.string "The Zeraora will not wait\nforever. Walk softly.$"

SanctumZeraora_EventScript_Legend::
	lockall
	msgbox SanctumZeraora_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_ZERAORA, 72
	waitse
	playmoncry SPECIES_ZERAORA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumZeraora_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumZeraora_EventScript_Fainted
	releaseall
	end

SanctumZeraora_EventScript_Caught::
	setflag FLAG_LEG_ZERAORA
	removeobject 2
	msgbox SanctumZeraora_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumZeraora_EventScript_Fainted::
	setflag FLAG_LEG_ZERAORA
	removeobject 2
	msgbox SanctumZeraora_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumZeraora_Text_Presence:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

SanctumZeraora_Text_Caught:
	.string "The sanctum goes quiet.\nZeraora chose to follow you.$"

SanctumZeraora_Text_Fainted:
	.string "Zeraora fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

