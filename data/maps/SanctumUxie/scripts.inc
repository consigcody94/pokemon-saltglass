SanctumUxie_MapScripts::
	.byte 0

SanctumUxie_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_UXIE, SanctumUxie_Text_WardenIntro, SanctumUxie_Text_WardenDefeat
	msgbox SanctumUxie_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumUxie_Text_WardenIntro:
	.string "TOUFIC: The Lake Spirits are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumUxie_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumUxie_Text_WardenPost:
	.string "The Uxie will not wait\nforever. Walk softly.$"

SanctumUxie_EventScript_Legend::
	lockall
	msgbox SanctumUxie_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_UXIE, 38
	waitse
	playmoncry SPECIES_UXIE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumUxie_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumUxie_EventScript_Fainted
	releaseall
	end

SanctumUxie_EventScript_Caught::
	setflag FLAG_LEG_UXIE
	removeobject 2
	msgbox SanctumUxie_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumUxie_EventScript_Fainted::
	setflag FLAG_LEG_UXIE
	removeobject 2
	msgbox SanctumUxie_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumUxie_Text_Presence:
	.string "Three spirits of knowledge,\nemotion and will, tied to the\nthree flooded pits the Trust\pnever drained.$"

SanctumUxie_Text_Caught:
	.string "The sanctum goes quiet. Uxie\nchose to follow you.$"

SanctumUxie_Text_Fainted:
	.string "Uxie fades into the stone. The\nArchivist in the Choosing Hall\ncan call it back, for a price.$"

