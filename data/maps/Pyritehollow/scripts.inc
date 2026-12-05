Pyritehollow_MapScripts::
	.byte 0

Pyritehollow_EventScript_Local1::
	msgbox Pyritehollow_EventScript_Local1_Text, MSGBOX_NPC
	end

Pyritehollow_EventScript_Local1_Text:
	.string "Nobody enters the League without\neight badges. The bastion sees to it.$"

Pyritehollow_EventScript_Local2::
	msgbox Pyritehollow_EventScript_Local2_Text, MSGBOX_NPC
	end

Pyritehollow_EventScript_Local2_Text:
	.string "The magistrate never smiles.$"

Pyritehollow_EventScript_Sign::
	msgbox Pyritehollow_Text_Sign, MSGBOX_SIGN
	goto_if_set FLAG_UNUSED_0x276, Pyritehollow_FieldNote_Done
	msgbox Pyritehollow_FieldNote, MSGBOX_SIGN
Pyritehollow_FieldNote_Done:
	end

Pyritehollow_Text_Sign:
	.string "PYRITEHOLLOW$"

Pyritehollow_EventScript_Keeper_plates::
	lock
	faceplayer
	goto_if_unset FLAG_CLUE1_PLATES, Pyritehollow_EventScript_Keeper_plates_Stranger
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, Pyritehollow_EventScript_Keeper_plates_NotYet
	msgbox Pyritehollow_EventScript_Keeper_plates_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_PLATES
	release
	end

Pyritehollow_EventScript_Keeper_plates_NotYet::
	msgbox Pyritehollow_EventScript_Keeper_plates_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Pyritehollow_EventScript_Keeper_plates_Stranger::
	msgbox Pyritehollow_EventScript_Keeper_plates_Text_Stranger, MSGBOX_DEFAULT
	release
	end

Pyritehollow_EventScript_Keeper_plates_Text_Stranger:
	.string "CLERK BRENT: I don't talk\nabout that to strangers. Who\nsent you?$"

Pyritehollow_EventScript_Keeper_plates_Text_Tell:
	.string "CLERK BRENT: The vault door is\na stone in the salt flats of\nGORSEFORD TRAIL, west of the\ppath. Six golems wait below. I\ntold you nothing.$"

Pyritehollow_EventScript_Keeper_plates_Text_NotYet:
	.string "CLERK BRENT: You want to hear\nabout the The Six Plates? Not\nyet. Come back when you carry\p5 badges.$"

Pyritehollow_EventScript_Keeper_time::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Pyritehollow_EventScript_Keeper_time_NotYet
	msgbox Pyritehollow_EventScript_Keeper_time_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE1_TIME
	release
	end

Pyritehollow_EventScript_Keeper_time_NotYet::
	msgbox Pyritehollow_EventScript_Keeper_time_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Pyritehollow_EventScript_Keeper_time_Text_Tell:
	.string "ARCHIVIST RAJESH: The Time and\nSpace? I only know half of it.\nFind CHOOSER IRWIN in\pDROSSMOUTH and say I sent you.$"

Pyritehollow_EventScript_Keeper_time_Text_NotYet:
	.string "ARCHIVIST RAJESH: You want to\nhear about the Time and Space?\nNot yet. Come back when you\pcarry 8 badges.$"

Pyritehollow_EventScript_Keeper_truth::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, Pyritehollow_EventScript_Keeper_truth_NotYet
	msgbox Pyritehollow_EventScript_Keeper_truth_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE1_TRUTH
	release
	end

Pyritehollow_EventScript_Keeper_truth_NotYet::
	msgbox Pyritehollow_EventScript_Keeper_truth_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Pyritehollow_EventScript_Keeper_truth_Text_Tell:
	.string "AIDE KAYVAN: The Truth and\nIdeals? I only know half of\nit. Find HERMIT PER in\pGYPSUMWICK and say I sent you.$"

Pyritehollow_EventScript_Keeper_truth_Text_NotYet:
	.string "AIDE KAYVAN: You want to hear\nabout the Truth and Ideals?\nNot yet. Come back when you\pcarry 7 badges.$"

Pyritehollow_EventScript_Stone_heroes::
	lock
	goto_if_unset FLAG_CLUE_HEROES, Pyritehollow_EventScript_Stone_heroes_Sealed
	msgbox Pyritehollow_EventScript_Stone_heroes_Text_Open, MSGBOX_DEFAULT
Pyritehollow_EventScript_Stone_heroes_Pick::
	dynmultipush ChoosingHall_LegName_KUBFU, 59
	dynmultipush ChoosingHall_LegName_ZACIAN, 60
	dynmultipush ChoosingHall_LegName_ZAMAZENTA, 61
	dynmultipush ChoosingHall_LegName_ETERNATUS, 62
	dynmultipush ChoosingHall_LegName_GLASTRIER, 63
	dynmultipush ChoosingHall_LegName_SPECTRIER, 64
	dynmultipush ChoosingHall_LegName_CALYREX, 65
	dynmultipush ChoosingHall_LegName_ENAMORUS, 66
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Pyritehollow_EventScript_Stone_heroes_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 59, Pyritehollow_EventScript_Stone_heroes_Try_KUBFU
	goto_if_eq VAR_TEMP_0, 60, Pyritehollow_EventScript_Stone_heroes_Try_ZACIAN
	goto_if_eq VAR_TEMP_0, 61, Pyritehollow_EventScript_Stone_heroes_Try_ZAMAZENTA
	goto_if_eq VAR_TEMP_0, 62, Pyritehollow_EventScript_Stone_heroes_Try_ETERNATUS
	goto_if_eq VAR_TEMP_0, 63, Pyritehollow_EventScript_Stone_heroes_Try_GLASTRIER
	goto_if_eq VAR_TEMP_0, 64, Pyritehollow_EventScript_Stone_heroes_Try_SPECTRIER
	goto_if_eq VAR_TEMP_0, 65, Pyritehollow_EventScript_Stone_heroes_Try_CALYREX
	goto_if_eq VAR_TEMP_0, 66, Pyritehollow_EventScript_Stone_heroes_Try_ENAMORUS
	goto Pyritehollow_EventScript_Stone_heroes_Done

Pyritehollow_EventScript_Stone_heroes_Try_KUBFU::
	setvar VAR_0x8004, SPECIES_KUBFU
	goto_if_set FLAG_LEG_KUBFU, Pyritehollow_EventScript_Stone_heroes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Pyritehollow_EventScript_Stone_heroes_Need_6
	msgbox ChoosingHall_Text_Enter_KUBFU, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Pyritehollow_EventScript_Stone_heroes_Pick
	closemessage
	warp MAP_SANCTUM_KUBFU, 0
	waitstate
	end

Pyritehollow_EventScript_Stone_heroes_Try_ZACIAN::
	setvar VAR_0x8004, SPECIES_ZACIAN
	goto_if_set FLAG_LEG_ZACIAN, Pyritehollow_EventScript_Stone_heroes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Pyritehollow_EventScript_Stone_heroes_Need_8
	msgbox ChoosingHall_Text_Enter_ZACIAN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Pyritehollow_EventScript_Stone_heroes_Pick
	closemessage
	warp MAP_SANCTUM_ZACIAN, 0
	waitstate
	end

Pyritehollow_EventScript_Stone_heroes_Try_ZAMAZENTA::
	setvar VAR_0x8004, SPECIES_ZAMAZENTA
	goto_if_set FLAG_LEG_ZAMAZENTA, Pyritehollow_EventScript_Stone_heroes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Pyritehollow_EventScript_Stone_heroes_Need_8
	msgbox ChoosingHall_Text_Enter_ZAMAZENTA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Pyritehollow_EventScript_Stone_heroes_Pick
	closemessage
	warp MAP_SANCTUM_ZAMAZENTA, 0
	waitstate
	end

Pyritehollow_EventScript_Stone_heroes_Try_ETERNATUS::
	setvar VAR_0x8004, SPECIES_ETERNATUS
	goto_if_set FLAG_LEG_ETERNATUS, Pyritehollow_EventScript_Stone_heroes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Pyritehollow_EventScript_Stone_heroes_Need_8
	msgbox ChoosingHall_Text_Enter_ETERNATUS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Pyritehollow_EventScript_Stone_heroes_Pick
	closemessage
	warp MAP_SANCTUM_ETERNATUS, 0
	waitstate
	end

Pyritehollow_EventScript_Stone_heroes_Try_GLASTRIER::
	setvar VAR_0x8004, SPECIES_GLASTRIER
	goto_if_set FLAG_LEG_GLASTRIER, Pyritehollow_EventScript_Stone_heroes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, Pyritehollow_EventScript_Stone_heroes_Need_7
	msgbox ChoosingHall_Text_Enter_GLASTRIER, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Pyritehollow_EventScript_Stone_heroes_Pick
	closemessage
	warp MAP_SANCTUM_GLASTRIER, 0
	waitstate
	end

Pyritehollow_EventScript_Stone_heroes_Try_SPECTRIER::
	setvar VAR_0x8004, SPECIES_SPECTRIER
	goto_if_set FLAG_LEG_SPECTRIER, Pyritehollow_EventScript_Stone_heroes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, Pyritehollow_EventScript_Stone_heroes_Need_7
	msgbox ChoosingHall_Text_Enter_SPECTRIER, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Pyritehollow_EventScript_Stone_heroes_Pick
	closemessage
	warp MAP_SANCTUM_SPECTRIER, 0
	waitstate
	end

Pyritehollow_EventScript_Stone_heroes_Try_CALYREX::
	setvar VAR_0x8004, SPECIES_CALYREX
	goto_if_set FLAG_LEG_CALYREX, Pyritehollow_EventScript_Stone_heroes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, Pyritehollow_EventScript_Stone_heroes_Need_7
	msgbox ChoosingHall_Text_Enter_CALYREX, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Pyritehollow_EventScript_Stone_heroes_Pick
	closemessage
	warp MAP_SANCTUM_CALYREX, 0
	waitstate
	end

Pyritehollow_EventScript_Stone_heroes_Try_ENAMORUS::
	setvar VAR_0x8004, SPECIES_ENAMORUS
	goto_if_set FLAG_LEG_ENAMORUS, Pyritehollow_EventScript_Stone_heroes_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Pyritehollow_EventScript_Stone_heroes_Need_6
	msgbox ChoosingHall_Text_Enter_ENAMORUS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Pyritehollow_EventScript_Stone_heroes_Pick
	closemessage
	warp MAP_SANCTUM_ENAMORUS, 0
	waitstate
	end

Pyritehollow_EventScript_Stone_heroes_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, Pyritehollow_EventScript_Stone_heroes_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto Pyritehollow_EventScript_Stone_heroes_Pick

Pyritehollow_EventScript_Stone_heroes_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto Pyritehollow_EventScript_Stone_heroes_Pick

Pyritehollow_EventScript_Stone_heroes_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto Pyritehollow_EventScript_Stone_heroes_Pick

Pyritehollow_EventScript_Stone_heroes_Sealed::
	msgbox Pyritehollow_EventScript_Stone_heroes_Text_Sealed, MSGBOX_DEFAULT
Pyritehollow_EventScript_Stone_heroes_Done::
	release
	end

Pyritehollow_EventScript_Stone_heroes_Need_6::
	msgbox ChoosingHall_Text_Need_6, MSGBOX_DEFAULT
	goto Pyritehollow_EventScript_Stone_heroes_Pick

Pyritehollow_EventScript_Stone_heroes_Need_7::
	msgbox ChoosingHall_Text_Need_7, MSGBOX_DEFAULT
	goto Pyritehollow_EventScript_Stone_heroes_Pick

Pyritehollow_EventScript_Stone_heroes_Need_8::
	msgbox ChoosingHall_Text_Need_8, MSGBOX_DEFAULT
	goto Pyritehollow_EventScript_Stone_heroes_Pick

Pyritehollow_EventScript_Stone_heroes_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

Pyritehollow_EventScript_Stone_heroes_Text_Open:
	.string "The stone remembers the Heroes\nof the Old Oath. It hums, and\na way opens beneath it.$"

Pyritehollow_EventScript_Keeper_terapagos::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Pyritehollow_EventScript_Keeper_terapagos_NotYet
	msgbox Pyritehollow_EventScript_Keeper_terapagos_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE1_TERAPAGOS
	release
	end

Pyritehollow_EventScript_Keeper_terapagos_NotYet::
	msgbox Pyritehollow_EventScript_Keeper_terapagos_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Pyritehollow_EventScript_Keeper_terapagos_Text_Tell:
	.string "DEFECTOR MARSHA: The The\nStellar Shell? I only know\nhalf of it. Find BORE DIVER\pCOLLIN in BASALTHOLM and say I\nsent you.$"

Pyritehollow_EventScript_Keeper_terapagos_Text_NotYet:
	.string "DEFECTOR MARSHA: You want to\nhear about the The Stellar\nShell? Not yet. Come back when\pyou carry 8 badges.$"

Pyritehollow_EventScript_BoreLift::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Pyritehollow_EventScript_BoreLift_No
	msgbox Pyritehollow_EventScript_BoreLift_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Pyritehollow_EventScript_BoreLift_Bye
	closemessage
	warp MAP_RIFT_DESCENT, 0
	waitstate
	end

Pyritehollow_EventScript_BoreLift_No::
	msgbox Pyritehollow_EventScript_BoreLift_Text_No, MSGBOX_DEFAULT
Pyritehollow_EventScript_BoreLift_Bye::
	release
	end

Pyritehollow_EventScript_BoreLift_Text:
	.string "LIFT OPERATOR: The bore lift goes\nstraight down the RIFT DESCENT.\pThe core under OSTERRA is building\npressure. Somebody has to vent it.\pGoing down?$"

Pyritehollow_EventScript_BoreLift_Text_No:
	.string "LIFT OPERATOR: Bastion orders. Only\na trainer with eight badges rides.$"

SurveyQuest8_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set 0x3F, SurveyQuest8_EventScript_ClerkDone
	goto_if_set 0x3E, SurveyQuest8_EventScript_ClerkReward
	msgbox SurveyQuest8_Text_Ask, MSGBOX_DEFAULT
	release
	end

SurveyQuest8_EventScript_ClerkReward::
	msgbox SurveyQuest8_Text_Thanks, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_PATCH
	setflag 0x3F
	addvar VAR_SURVEY_FILED, 1
	msgbox SurveyQuest8_Text_Filed, MSGBOX_DEFAULT
	release
	end

SurveyQuest8_EventScript_ClerkDone::
	msgbox SurveyQuest8_Text_Done, MSGBOX_DEFAULT
	release
	end

SurveyQuest8_Text_Ask:
	.string "FIELD CLERK: You're BYRON's surveyor?\nI need a reading for the SURVEY LOG.\pThere's a brine gauge out on\nthe pyrite road south.\pIt tracks crystal growth on the rocks.\nRead it and come back to me.$"

SurveyQuest8_Text_Thanks:
	.string "That's the reading. BYRON will want\nthis one. Here, for your trouble.$"

SurveyQuest8_Text_Filed:
	.string "Filed in the SURVEY LOG. The CENTER\nboard keeps count of every report.$"

SurveyQuest8_Text_Done:
	.string "Your reading's on file. The ground\nkeeps moving, though.$"


Pyritehollow_EventScript_FieldSupply::
	finditem ITEM_TIMER_BALL
	end
Pyritehollow_FieldNote:
	.string "Assay office: one nugget\nmissing. The clerk blames the\pslope. The slope declined to\ncomment.\pStart just outside the Mart.\nWalk three steps east. Search\pthe next tile ahead.$"
