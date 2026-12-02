DrossmouthSpecial0_MapScripts::
	.byte 0

DrossmouthSpecial0_EventScript_Maureen::
	lock
	faceplayer
	goto_if_defeated TRAINER_OST_MAUREEN, DrossmouthSpecial0_EventScript_MaureenAfter
	goto_if_unset FLAG_CLUE1_DOOR, DrossmouthSpecial0_EventScript_MaureenCalm
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, DrossmouthSpecial0_EventScript_MaureenCalm
	goto_if_not_defeated TRAINER_OST_BARRETT, DrossmouthSpecial0_EventScript_MaureenWardens
	goto_if_not_defeated TRAINER_OST_VINCE, DrossmouthSpecial0_EventScript_MaureenWardens
	msgbox DrossmouthSpecial0_Text_MaureenConfront, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_OST_MAUREEN, DrossmouthSpecial0_Text_MaureenDefeat
	msgbox DrossmouthSpecial0_Text_MaureenYield, MSGBOX_DEFAULT
	setflag FLAG_CLUE_DOOR
	release
	end

DrossmouthSpecial0_EventScript_MaureenCalm::
	msgbox DrossmouthSpecial0_Text_MaureenCalm, MSGBOX_DEFAULT
	release
	end

DrossmouthSpecial0_EventScript_MaureenWardens::
	msgbox DrossmouthSpecial0_Text_MaureenWardens, MSGBOX_DEFAULT
	release
	end

DrossmouthSpecial0_EventScript_MaureenAfter::
	msgbox DrossmouthSpecial0_Text_MaureenAfter, MSGBOX_DEFAULT
	release
	end

DrossmouthSpecial0_Text_MaureenCalm:
	.string "MAUREEN: Every guest chooses one.\nThe Doorkeeper in the CHOOSING\lHALL holds your gift.\pChoose well. A door opened does not\nopen twice.$"

DrossmouthSpecial0_Text_MaureenWardens:
	.string "MAUREEN: You know about the seal.\nHow tiresome.\pMy Wardens BARRETT and VINCE stand\noutside. Get past them first.$"

DrossmouthSpecial0_Text_MaureenConfront:
	.string "MAUREEN: So the shrine keeper sent\nyou. She guarded a cage and called\lit a shrine.\pBehind the One Door waits the only\nguest worth choosing. It was shut\lout for being honest about hate.\pChoose it with us, or choose to\nstop me. Those are the doors.$"

DrossmouthSpecial0_Text_MaureenDefeat:
	.string "...The door does not care who\nopens it.$"

DrossmouthSpecial0_Text_MaureenYield:
	.string "MAUREEN: Take the seal, then. The\nstone outside the chapel will\lanswer it.\pOpen the door and you will see\nwhat we saw. Then you will kneel.$"

DrossmouthSpecial0_Text_MaureenAfter:
	.string "MAUREEN: You hold the seal now.\nThe door is yours to open, or not.$"

