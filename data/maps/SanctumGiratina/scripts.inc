SanctumGiratina_MapScripts::
	.byte 0

SanctumGiratina_EventScript_BrokenSeal::
	msgbox SanctumGiratina_Text_BrokenSeal, MSGBOX_SIGN
	end

SanctumGiratina_Text_BrokenSeal:
	.string "A black key snapped off in the\nlock. From this side, the door\nhas no handle.$"

SanctumGiratina_EventScript_Legend::
	lockall
	msgbox SanctumGiratina_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_GIRATINA, 75
	waitse
	playmoncry SPECIES_GIRATINA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumGiratina_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumGiratina_EventScript_Fainted
	releaseall
	end

SanctumGiratina_EventScript_Caught::
	setflag FLAG_LEG_GIRATINA
	removeobject 2
	msgbox SanctumGiratina_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumGiratina_EventScript_Fainted::
	setflag FLAG_LEG_GIRATINA
	removeobject 2
	msgbox SanctumGiratina_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumGiratina_Text_Presence:
	.string "Banished for its violence, it\nwaits on the far side of the\nOne Door and hates the world\pthat shut it out.$"

SanctumGiratina_Text_Caught:
	.string "The sanctum goes quiet.\nGiratina chose to follow you.$"

SanctumGiratina_Text_Fainted:
	.string "Giratina fades into the stone.\nThe Archivist in the Choosing\nHall can call it back, for a\pprice.$"

