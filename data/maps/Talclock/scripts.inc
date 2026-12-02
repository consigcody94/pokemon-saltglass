Talclock_MapScripts::
	.byte 0

Talclock_EventScript_Local1::
	msgbox Talclock_EventScript_Local1_Text, MSGBOX_NPC
	end

Talclock_EventScript_Local1_Text:
	.string "The Trust holds back desalination\nmembranes until we cede the tariffs.$"

Talclock_EventScript_Local2::
	msgbox Talclock_EventScript_Local2_Text, MSGBOX_NPC
	end

Talclock_EventScript_Local2_Text:
	.string "SHERRI runs the gym out on\nBASALTHOLM. The ferry's on the pier.$"

Talclock_EventScript_Sign::
	msgbox Talclock_Text_Sign, MSGBOX_SIGN
	end

Talclock_Text_Sign:
	.string "TALCLOCK\pNight Shift at the ferry exchange.\nFive paces west of the Mart.$"

Talclock_EventScript_Ferry::
	lock
	faceplayer
	msgbox Talclock_Text_FerryAsk, MSGBOX_DEFAULT
	dynmultipush Talclock_Text_FerryBasaltholm, 0
	dynmultipush Talclock_Text_FerryWest, 1
	dynmultipush Talclock_Text_FerrySouth, 2
	dynmultipush Talclock_Text_FerryEast, 3
	dynmultipush Talclock_Text_FerryGypsumwick, 4
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Talclock_EventScript_FerryBye
	goto_if_eq VAR_RESULT, 0, Talclock_EventScript_FerryToBasaltholm
	goto_if_unset FLAG_BADGE03_GET, Talclock_EventScript_FerryClosed
	goto_if_eq VAR_RESULT, 1, Talclock_EventScript_FerryToWest
	goto_if_eq VAR_RESULT, 2, Talclock_EventScript_FerryToSouth
	goto_if_eq VAR_RESULT, 3, Talclock_EventScript_FerryToEast
	goto_if_unset FLAG_BADGE05_GET, Talclock_EventScript_FerryIce
	goto Talclock_EventScript_FerryToGypsumwick

Talclock_EventScript_FerryClosed::
	msgbox Talclock_Text_FerryClosed, MSGBOX_DEFAULT
	release
	end

Talclock_EventScript_FerryIce::
	msgbox Talclock_Text_FerryIce, MSGBOX_DEFAULT
	release
	end

Talclock_EventScript_FerryBye::
	release
	end

Talclock_EventScript_FerryToBasaltholm::
	msgbox Talclock_Text_FerryGo, MSGBOX_DEFAULT
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_BASALTHOLM, 23, 35
	waitstate
	end

Talclock_Text_FerryBasaltholm:
	.string "Basaltholm$"

Talclock_EventScript_FerryToGypsumwick::
	msgbox Talclock_Text_FerryGo, MSGBOX_DEFAULT
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_GYPSUMWICK, 23, 35
	waitstate
	end

Talclock_Text_FerryGypsumwick:
	.string "Gypsumwick$"

Talclock_EventScript_FerryToWest::
	msgbox Talclock_Text_FerryGo, MSGBOX_DEFAULT
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_OSTERRA_SEA_WEST, 54, 40
	waitstate
	end

Talclock_EventScript_FerryToSouth::
	msgbox Talclock_Text_FerryGo, MSGBOX_DEFAULT
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_OSTERRA_SEA_SOUTH, 54, 40
	waitstate
	end

Talclock_EventScript_FerryToEast::
	msgbox Talclock_Text_FerryGo, MSGBOX_DEFAULT
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_OSTERRA_SEA_EAST, 54, 40
	waitstate
	end

Talclock_Text_FerryAsk:
	.string "CAPTAIN: The salt ferry runs to the\nisland towns and the open seas.$"

Talclock_Text_FerryWest:
	.string "West Sea$"

Talclock_Text_FerrySouth:
	.string "South Sea$"

Talclock_Text_FerryEast:
	.string "East Sea$"

Talclock_Text_FerryClosed:
	.string "CAPTAIN: Open water needs SURF.\nWin SHERRI's badge in BASALTHOLM\lfirst and I'll take you anywhere.$"

Talclock_Text_FerryGo:
	.string "All aboard!$"

Talclock_Text_FerryIce:
	.string "CAPTAIN: GYPSUMWICK is iced in.\nThe channel opens once you hold\lfive badges.$"

Talclock_EventScript_Keeper_cranes::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, Talclock_EventScript_Keeper_cranes_NotYet
	msgbox Talclock_EventScript_Keeper_cranes_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_CRANES
	release
	end

Talclock_EventScript_Keeper_cranes_NotYet::
	msgbox Talclock_EventScript_Keeper_cranes_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Talclock_EventScript_Keeper_cranes_Text_Tell:
	.string "OLD METIN: The cranes nest\nwhere the atoll steams, out on\nthe WEST SEA. Find the stone\pabove the vents. I told you\nnothing.$"

Talclock_EventScript_Keeper_cranes_Text_NotYet:
	.string "OLD METIN: You want to hear\nabout the Brine Cranes? Not\nyet. Come back when you carry\p3 badges.$"

Talclock_EventScript_Keeper_tide::
	lock
	faceplayer
	goto_if_unset FLAG_CLUE1_TIDE, Talclock_EventScript_Keeper_tide_Stranger
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, Talclock_EventScript_Keeper_tide_NotYet
	msgbox Talclock_EventScript_Keeper_tide_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_TIDE
	release
	end

Talclock_EventScript_Keeper_tide_NotYet::
	msgbox Talclock_EventScript_Keeper_tide_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Talclock_EventScript_Keeper_tide_Stranger::
	msgbox Talclock_EventScript_Keeper_tide_Text_Stranger, MSGBOX_DEFAULT
	release
	end

Talclock_EventScript_Keeper_tide_Text_Stranger:
	.string "DIVER NAIM: I don't talk about\nthat to strangers. Who sent\nyou?$"

Talclock_EventScript_Keeper_tide_Text_Tell:
	.string "DIVER NAIM: Sea and stone\nfought at TITAN REEF in the\nSOUTH SEA. The stone on the\preef decides which of them\nwakes. I told you nothing.$"

Talclock_EventScript_Keeper_tide_Text_NotYet:
	.string "DIVER NAIM: You want to hear\nabout the Tide and Bedrock?\nNot yet. Come back when you\pcarry 7 badges.$"

Talclock_EventScript_Keeper_nullproj::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, Talclock_EventScript_Keeper_nullproj_NotYet
	msgbox Talclock_EventScript_Keeper_nullproj_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_NULLPROJ
	release
	end

Talclock_EventScript_Keeper_nullproj_NotYet::
	msgbox Talclock_EventScript_Keeper_nullproj_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Talclock_EventScript_Keeper_nullproj_Text_Tell:
	.string "DOCKHAND JOCK: The Trust\nburied its chimera crate\nbehind the MARLMILLS grid\pyard. The stone marks the\nhatch. I told you nothing.$"

Talclock_EventScript_Keeper_nullproj_Text_NotYet:
	.string "DOCKHAND JOCK: You want to\nhear about the Type: Null? Not\nyet. Come back when you carry\p4 badges.$"

Talclock_EventScript_Stone_treasures::
	lock
	goto_if_unset FLAG_CLUE_TREASURES, Talclock_EventScript_Stone_treasures_Sealed
	msgbox Talclock_EventScript_Stone_treasures_Text_Open, MSGBOX_DEFAULT
Talclock_EventScript_Stone_treasures_Pick::
	dynmultipush ChoosingHall_LegName_OKIDOGI, 73
	dynmultipush ChoosingHall_LegName_MUNKIDORI, 74
	dynmultipush ChoosingHall_LegName_FEZANDIPITI, 75
	dynmultipush ChoosingHall_LegName_OGERPON, 76
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Talclock_EventScript_Stone_treasures_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 73, Talclock_EventScript_Stone_treasures_Try_OKIDOGI
	goto_if_eq VAR_TEMP_0, 74, Talclock_EventScript_Stone_treasures_Try_MUNKIDORI
	goto_if_eq VAR_TEMP_0, 75, Talclock_EventScript_Stone_treasures_Try_FEZANDIPITI
	goto_if_eq VAR_TEMP_0, 76, Talclock_EventScript_Stone_treasures_Try_OGERPON
	goto Talclock_EventScript_Stone_treasures_Done

Talclock_EventScript_Stone_treasures_Try_OKIDOGI::
	setvar VAR_0x8004, SPECIES_OKIDOGI
	goto_if_set FLAG_LEG_OKIDOGI, Talclock_EventScript_Stone_treasures_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Talclock_EventScript_Stone_treasures_Need_6
	msgbox ChoosingHall_Text_Enter_OKIDOGI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Talclock_EventScript_Stone_treasures_Pick
	closemessage
	warp MAP_SANCTUM_OKIDOGI, 0
	waitstate
	end

Talclock_EventScript_Stone_treasures_Try_MUNKIDORI::
	setvar VAR_0x8004, SPECIES_MUNKIDORI
	goto_if_set FLAG_LEG_MUNKIDORI, Talclock_EventScript_Stone_treasures_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Talclock_EventScript_Stone_treasures_Need_6
	msgbox ChoosingHall_Text_Enter_MUNKIDORI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Talclock_EventScript_Stone_treasures_Pick
	closemessage
	warp MAP_SANCTUM_MUNKIDORI, 0
	waitstate
	end

Talclock_EventScript_Stone_treasures_Try_FEZANDIPITI::
	setvar VAR_0x8004, SPECIES_FEZANDIPITI
	goto_if_set FLAG_LEG_FEZANDIPITI, Talclock_EventScript_Stone_treasures_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Talclock_EventScript_Stone_treasures_Need_6
	msgbox ChoosingHall_Text_Enter_FEZANDIPITI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Talclock_EventScript_Stone_treasures_Pick
	closemessage
	warp MAP_SANCTUM_FEZANDIPITI, 0
	waitstate
	end

Talclock_EventScript_Stone_treasures_Try_OGERPON::
	setvar VAR_0x8004, SPECIES_OGERPON
	goto_if_set FLAG_LEG_OGERPON, Talclock_EventScript_Stone_treasures_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Talclock_EventScript_Stone_treasures_Need_6
	msgbox ChoosingHall_Text_Enter_OGERPON, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Talclock_EventScript_Stone_treasures_Pick
	closemessage
	warp MAP_SANCTUM_OGERPON, 0
	waitstate
	end

Talclock_EventScript_Stone_treasures_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, Talclock_EventScript_Stone_treasures_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto Talclock_EventScript_Stone_treasures_Pick

Talclock_EventScript_Stone_treasures_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto Talclock_EventScript_Stone_treasures_Pick

Talclock_EventScript_Stone_treasures_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto Talclock_EventScript_Stone_treasures_Pick

Talclock_EventScript_Stone_treasures_Sealed::
	msgbox Talclock_EventScript_Stone_treasures_Text_Sealed, MSGBOX_DEFAULT
Talclock_EventScript_Stone_treasures_Done::
	release
	end

Talclock_EventScript_Stone_treasures_Need_6::
	msgbox ChoosingHall_Text_Need_6, MSGBOX_DEFAULT
	goto Talclock_EventScript_Stone_treasures_Pick

Talclock_EventScript_Stone_treasures_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

Talclock_EventScript_Stone_treasures_Text_Open:
	.string "The stone remembers the\nTreasures of the Tide. It\nhums, and a way opens beneath\pit.$"

SurveyQuest4_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set 0x37, SurveyQuest4_EventScript_ClerkDone
	goto_if_set 0x36, SurveyQuest4_EventScript_ClerkReward
	msgbox SurveyQuest4_Text_Ask, MSGBOX_DEFAULT
	release
	end

SurveyQuest4_EventScript_ClerkReward::
	msgbox SurveyQuest4_Text_Thanks, MSGBOX_DEFAULT
	giveitem ITEM_WATER_STONE
	setflag 0x37
	addvar VAR_SURVEY_FILED, 1
	msgbox SurveyQuest4_Text_Filed, MSGBOX_DEFAULT
	release
	end

SurveyQuest4_EventScript_ClerkDone::
	msgbox SurveyQuest4_Text_Done, MSGBOX_DEFAULT
	release
	end

SurveyQuest4_Text_Ask:
	.string "FIELD CLERK: You're BYRON's surveyor?\nI need a reading for the SURVEY LOG.\pThere's a brine gauge out on\nthe bog road east.\pIt tracks how fast the tide pools drain.\nRead it and come back to me.$"

SurveyQuest4_Text_Thanks:
	.string "That's the reading. BYRON will want\nthis one. Here, for your trouble.$"

SurveyQuest4_Text_Filed:
	.string "Filed in the SURVEY LOG. The CENTER\nboard keeps count of every report.$"

SurveyQuest4_Text_Done:
	.string "Your reading's on file. The ground\nkeeps moving, though.$"


Talclock_EventScript_FieldSupply::
	finditem ITEM_DIVE_BALL
	end
