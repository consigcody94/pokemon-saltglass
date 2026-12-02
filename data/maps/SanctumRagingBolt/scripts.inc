SanctumRagingBolt_MapScripts::
	.byte 0

SanctumRagingBolt_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_RAGING_BOLT, SanctumRagingBolt_Text_WardenIntro, SanctumRagingBolt_Text_WardenDefeat
	msgbox SanctumRagingBolt_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumRagingBolt_Text_WardenIntro:
	.string "RANDAL: The Ancient Rage are\nnot yours to take. Many have\ncome through here. Prove you\pare not one more who leaves\nempty handed.$"

SanctumRagingBolt_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumRagingBolt_Text_WardenPost:
	.string "The Raging Bolt will not wait\nforever. Walk softly.$"

SanctumRagingBolt_EventScript_Legend::
	lockall
	msgbox SanctumRagingBolt_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_RAGING_BOLT, 68
	waitse
	playmoncry SPECIES_RAGING_BOLT, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumRagingBolt_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumRagingBolt_EventScript_Fainted
	releaseall
	end

SanctumRagingBolt_EventScript_Caught::
	setflag FLAG_LEG_RAGING_BOLT
	removeobject 2
	msgbox SanctumRagingBolt_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumRagingBolt_EventScript_Fainted::
	setflag FLAG_LEG_RAGING_BOLT
	removeobject 2
	msgbox SanctumRagingBolt_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumRagingBolt_Text_Presence:
	.string "Six paradox legends that\nwandered out of the Annex and\npicked fights with everything\pin the basin.$"

SanctumRagingBolt_Text_Caught:
	.string "The sanctum goes quiet. Raging\nBolt chose to follow you.$"

SanctumRagingBolt_Text_Fainted:
	.string "Raging Bolt fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

