SanctumThundurus_MapScripts::
	.byte 0

SanctumThundurus_EventScript_Warden::
	trainerbattle_single TRAINER_OST_WARDEN_THUNDURUS, SanctumThundurus_Text_WardenIntro, SanctumThundurus_Text_WardenDefeat
	msgbox SanctumThundurus_Text_WardenPost, MSGBOX_AUTOCLOSE
	end

SanctumThundurus_Text_WardenIntro:
	.string "SPYROS: The Forces of Nature\nare not yours to take. Many\nhave come through here. Prove\pyou are not one more who\nleaves empty handed.$"

SanctumThundurus_Text_WardenDefeat:
	.string "...Then go. It is waiting.$"

SanctumThundurus_Text_WardenPost:
	.string "The Thundurus will not wait\nforever. Walk softly.$"

SanctumThundurus_EventScript_Legend::
	lockall
	msgbox SanctumThundurus_Text_Presence, MSGBOX_DEFAULT
	setwildbattle SPECIES_THUNDURUS, 52
	waitse
	playmoncry SPECIES_THUNDURUS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SanctumThundurus_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SanctumThundurus_EventScript_Fainted
	releaseall
	end

SanctumThundurus_EventScript_Caught::
	setflag FLAG_LEG_THUNDURUS
	removeobject 2
	msgbox SanctumThundurus_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SanctumThundurus_EventScript_Fainted::
	setflag FLAG_LEG_THUNDURUS
	removeobject 2
	msgbox SanctumThundurus_Text_Fainted, MSGBOX_DEFAULT
	releaseall
	end

SanctumThundurus_Text_Presence:
	.string "Wind, thunder and soil, as old\nas the salt flats.$"

SanctumThundurus_Text_Caught:
	.string "The sanctum goes quiet.\nThundurus chose to follow you.$"

SanctumThundurus_Text_Fainted:
	.string "Thundurus fades into the\nstone. The Archivist in the\nChoosing Hall can call it\pback, for a price.$"

