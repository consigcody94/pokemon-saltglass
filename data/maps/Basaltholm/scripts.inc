Basaltholm_MapScripts::
	.byte 0

Basaltholm_EventScript_Local1::
	msgbox Basaltholm_EventScript_Local1_Text, MSGBOX_NPC
	end

Basaltholm_EventScript_Local1_Text:
	.string "The whole town sits on one basalt\nplug. The sea does the rest.$"

Basaltholm_EventScript_Local2::
	msgbox Basaltholm_EventScript_Local2_Text, MSGBOX_NPC
	end

Basaltholm_EventScript_Local2_Text:
	.string "Fish at dawn, fight at noon.\nThat's BASALTHOLM.$"

Basaltholm_EventScript_Sign::
	msgbox Basaltholm_Text_Sign, MSGBOX_SIGN
	goto_if_set FLAG_UNUSED_0x27A, Basaltholm_FieldNote_Done
	msgbox Basaltholm_FieldNote, MSGBOX_SIGN
Basaltholm_FieldNote_Done:
	end

Basaltholm_Text_Sign:
	.string "BASALTHOLM$"

Basaltholm_EventScript_Captain::
	msgbox Basaltholm_Text_Captain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Basaltholm_EventScript_CaptainStay
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_TALCLOCK, 20, 28
	waitstate
	end

Basaltholm_EventScript_CaptainStay::
	release
	end

Basaltholm_Text_Captain:
	.string "CAPTAIN: Back to TALCLOCK?$"

Basaltholm_EventScript_Bouncer::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE05_GET, Basaltholm_EventScript_BouncerNo
	msgbox Basaltholm_Text_BouncerYes, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Basaltholm_EventScript_BouncerBye
	closemessage
	playse SE_SHIP
	warp MAP_BASALTHOLM_YACHT, 8
	waitstate
	end

Basaltholm_EventScript_BouncerNo::
	msgbox Basaltholm_Text_BouncerNo, MSGBOX_DEFAULT
	release
	end

Basaltholm_EventScript_BouncerBye::
	release
	end

Basaltholm_Text_BouncerNo:
	.string "BOUNCER: Private party on the yacht.\nTrainers with five badges or more.\pCome back when you're somebody.$"

Basaltholm_Text_BouncerYes:
	.string "BOUNCER: Five badges? You're on the\nlist. Fair warning, these folks\lbattle with serious money.\pHead aboard?$"

Basaltholm_EventScript_Keeper_tapus::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 3, Basaltholm_EventScript_Keeper_tapus_NotYet
	msgbox Basaltholm_EventScript_Keeper_tapus_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_TAPUS
	release
	end

Basaltholm_EventScript_Keeper_tapus_NotYet::
	msgbox Basaltholm_EventScript_Keeper_tapus_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Basaltholm_EventScript_Keeper_tapus_Text_Tell:
	.string "NETTER HWA: Four vents feed\nthe BRINE ISLES in the WEST\nSEA. The guardians answer the\pstone in the middle. I told\nyou nothing.$"

Basaltholm_EventScript_Keeper_tapus_Text_NotYet:
	.string "NETTER HWA: You want to hear\nabout the The Four Tapus? Not\nyet. Come back when you carry\p3 badges.$"

Basaltholm_EventScript_Keeper_treasures::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Basaltholm_EventScript_Keeper_treasures_NotYet
	msgbox Basaltholm_EventScript_Keeper_treasures_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_TREASURES
	release
	end

Basaltholm_EventScript_Keeper_treasures_NotYet::
	msgbox Basaltholm_EventScript_Keeper_treasures_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Basaltholm_EventScript_Keeper_treasures_Text_Tell:
	.string "CANAL WIDOW PAM: The canal\nthieves stashed their masks\nbehind TALCLOCK's old lock\phouse. The stone keeps the\nstash. I told you nothing.$"

Basaltholm_EventScript_Keeper_treasures_Text_NotYet:
	.string "CANAL WIDOW PAM: You want to\nhear about the Treasures of\nthe Tide? Not yet. Come back\pwhen you carry 6 badges.$"

Basaltholm_EventScript_Keeper_terapagos::
	lock
	faceplayer
	goto_if_unset FLAG_CLUE1_TERAPAGOS, Basaltholm_EventScript_Keeper_terapagos_Stranger
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Basaltholm_EventScript_Keeper_terapagos_NotYet
	msgbox Basaltholm_EventScript_Keeper_terapagos_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_TERAPAGOS
	release
	end

Basaltholm_EventScript_Keeper_terapagos_NotYet::
	msgbox Basaltholm_EventScript_Keeper_terapagos_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Basaltholm_EventScript_Keeper_terapagos_Stranger::
	msgbox Basaltholm_EventScript_Keeper_terapagos_Text_Stranger, MSGBOX_DEFAULT
	release
	end

Basaltholm_EventScript_Keeper_terapagos_Text_Stranger:
	.string "BORE DIVER COLLIN: I don't\ntalk about that to strangers.\nWho sent you?$"

Basaltholm_EventScript_Keeper_terapagos_Text_Tell:
	.string "BORE DIVER COLLIN: The stellar\nshell lies under the deepest\nbore, reached from a stone in\pthe southeast of DROSSMOUTH. I\ntold you nothing.$"

Basaltholm_EventScript_Keeper_terapagos_Text_NotYet:
	.string "BORE DIVER COLLIN: You want to\nhear about the The Stellar\nShell? Not yet. Come back when\pyou carry 8 badges.$"


Basaltholm_EventScript_FieldSupply::
	finditem ITEM_NET_BALL
	end
Basaltholm_FieldNote:
	.string "Net menders' ledger: one pearl\nunder the paving. Pay the\pfinder, not the gull.\pStart just outside the Mart.\nWalk three steps west. Search\pthe next tile ahead.$"
