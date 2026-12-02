SiltbarrowStation_MapScripts::
	.byte 0

SiltbarrowStation_EventScript_Warden::
	lock
	faceplayer
	goto_if_set FLAG_HARD_MODE_CAPS, SiltbarrowStation_EventScript_WardenOff
	msgbox SiltbarrowStation_Text_WardenOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowStation_EventScript_WardenEnd
	setflag FLAG_HARD_MODE_CAPS
	msgbox SiltbarrowStation_Text_WardenOn, MSGBOX_DEFAULT
	release
	end

SiltbarrowStation_EventScript_WardenOff::
	msgbox SiltbarrowStation_Text_WardenOfferOff, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowStation_EventScript_WardenEnd
	clearflag FLAG_HARD_MODE_CAPS
	msgbox SiltbarrowStation_Text_WardenOffDone, MSGBOX_DEFAULT
	release
	end

SiltbarrowStation_EventScript_WardenEnd::
	release
	end

SiltbarrowStation_Text_WardenOffer:
	.string "I'm the TRAIL WARDEN. Want the hard\nroad? Your team won't grow past the\plevel of the next GYM LEADER's ace\nuntil you earn the badge.\pTurn on the TRAIL WARDEN's rules?$"

SiltbarrowStation_Text_WardenOn:
	.string "Done. Earn every level out there.$"

SiltbarrowStation_Text_WardenOfferOff:
	.string "Level caps are on. Turn them off?$"

SiltbarrowStation_Text_WardenOffDone:
	.string "Caps are off. Train as you like.$"

SiltbarrowStation_EventScript_Stationmaster::
	msgbox SiltbarrowStation_EventScript_Stationmaster_Text, MSGBOX_NPC
	end

SiltbarrowStation_EventScript_Stationmaster_Text:
	.string "SILTBARROW HALT. End of the salt\nline, start of everything else.\pThe hauler comes in after dark,\nunloads, and backs out to the\lrefinery before dawn.$"

SiltbarrowStation_EventScript_Traveler::
	msgbox SiltbarrowStation_EventScript_Traveler_Text, MSGBOX_NPC
	end

SiltbarrowStation_EventScript_Traveler_Text:
	.string "I'm waiting on a crate of brine\ngauges for the Professor.\pThird night running. The train\nkeeps bringing salt instead.$"

