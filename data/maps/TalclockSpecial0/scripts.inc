TalclockSpecial0_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Night_Cast
	map_script MAP_SCRIPT_ON_LOAD, Night_Lights
	.byte 0
Night_Cast:
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SG_MIRIAM
	goto_if_unset FLAG_NIGHT_PAINT, Night_End
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BEAUTY
Night_End:
	end
Night_Lights:
	goto_if_ne VAR_NIGHT_POWER, 1, Night_End
Night_Dim:
	setmetatile 10, 3, 620, 0
	setmetatile 10, 4, 621, 0
	setmetatile 11, 3, 622, 0
	setmetatile 11, 4, 623, 0
	setmetatile 12, 3, 624, 0
	setmetatile 12, 4, 625, 0
	setmetatile 13, 3, 626, 0
	setmetatile 13, 4, 627, 0
	setmetatile 14, 3, 628, 1
	setmetatile 14, 4, 629, 0
	setmetatile 15, 3, 630, 0
	setmetatile 15, 4, 631, 0
	setmetatile 5, 0, 632, 1
	setmetatile 6, 0, 633, 1
	setmetatile 7, 0, 634, 1
	setmetatile 8, 0, 635, 1
	setmetatile 9, 0, 636, 1
	end

Night_Crew::
	lock
	faceplayer
	msgbox Night_Text0, MSGBOX_DEFAULT
	goto_if_set FLAG_NIGHT_SAMPLE, Night_Store
	msgbox Night_Text1, MSGBOX_DEFAULT
	goto Night_Bye
Night_Store:
	msgbox Night_Text2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Night_Bye
	pokemart Night_Stock
	goto Night_Bye
	.align 2
Night_Stock:
	.2byte ITEM_SLUICE_BALL
	.2byte ITEM_NONE
Night_Locker::
	lockall
	goto_if_set FLAG_NIGHT_SAMPLE, Night_Empty
	msgbox Night_Text3, MSGBOX_DEFAULT
	giveitem ITEM_SLUICE_BALL
	goto_if_eq VAR_RESULT, FALSE, Night_Bye
	setflag FLAG_NIGHT_SAMPLE
	goto Night_Bye
Night_Empty:
	buffernumberstring STR_VAR_1, VAR_NIGHT_TOKENS
	msgbox Night_Text4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Night_Bye
	goto_if_lt VAR_NIGHT_TOKENS, 3, Night_Broke
	giveitem ITEM_SLUICE_BALL
	goto_if_eq VAR_RESULT, FALSE, Night_Bye
	subvar VAR_NIGHT_TOKENS, 3
	goto Night_Bye

Night_Miriam::
	lock
	faceplayer
	goto_if_set FLAG_NIGHT_PAINT, Night_Backstage
	msgbox Night_Text5, MSGBOX_DEFAULT
	playse SE_SWITCH
	fadescreen FADE_TO_BLACK
	removeobject 1
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BEAUTY
	addobject 1
	setflag FLAG_NIGHT_PAINT
	fadescreen FADE_FROM_BLACK
	msgbox Night_Text6, MSGBOX_DEFAULT
	msgbox Night_Text7, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Night_Ear
	msgbox Night_Text8, MSGBOX_DEFAULT
	goto Night_Elbows
Night_Ear:
	msgbox Night_Text9, MSGBOX_DEFAULT
Night_Elbows:
	msgbox Night_Text10, MSGBOX_DEFAULT
Night_Backstage:
	goto_if_unset FLAG_NIGHT_CLOTH, Night_Cue
	goto_if_set FLAG_NIGHT_SEAL, Night_Cue
	msgbox Night_Text11, MSGBOX_DEFAULT
	giveitem ITEM_SLUICE_BALL
	goto_if_eq VAR_RESULT, FALSE, Night_Bye
	setflag FLAG_NIGHT_SEAL
Night_Cue:
	msgbox Night_Text12, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Night_Bye
	closemessage
	setvar VAR_0x8004, 2
	special NightShiftTable
	waitstate
	goto_if_ne VAR_RESULT, 2, Night_Bye
	setflag FLAG_NIGHT_SCORE
	msgbox Night_Text13, MSGBOX_DEFAULT
	goto Night_Bye
Night_Sink::
	lockall
	goto_if_set FLAG_NIGHT_CLOTH, Night_Dry
	msgbox Night_Text14, MSGBOX_DEFAULT
	setflag FLAG_NIGHT_CLOTH
	playse SE_PIN
	goto Night_Bye
Night_Dry:
	msgbox Night_Text15, MSGBOX_DEFAULT
	goto Night_Bye
Night_Undertow::
	lockall
	buffernumberstring STR_VAR_1, VAR_NIGHT_TOKENS
	msgbox Night_Text16, MSGBOX_DEFAULT
	dynmultipush Night_Free, 0
	dynmultipush Night_Bet, 1
	dynmultipush Night_Leave, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, Night_Practice
	goto_if_ne VAR_RESULT, 1, Night_Bye
	goto_if_lt VAR_NIGHT_TOKENS, 2, Night_Broke
	subvar VAR_NIGHT_TOKENS, 2
	setvar VAR_0x8006, 1
	goto Night_Deal
Night_Practice:
	setvar VAR_0x8006, 0
Night_Deal:
	closemessage
	setvar VAR_0x8004, 0
	special NightShiftTable
	waitstate
	goto_if_eq VAR_0x8006, 0, Night_Bye
	Night_PayLoop:
	goto_if_eq VAR_RESULT, 0, Night_Paid
	addvar VAR_NIGHT_TOKENS, 1
	subvar VAR_RESULT, 1
	goto Night_PayLoop
Night_Paid:
	call Night_Cap
	goto Night_Bye
Night_Free:
	.string "Practice$"
Night_Bet:
	.string "Stake 2 tokens$"
Night_Leave:
	.string "Leave$"
Night_Broke:
	msgbox Night_Text17, MSGBOX_DEFAULT
	goto Night_Bye
Night_Cap:
	goto_if_le VAR_NIGHT_TOKENS, 999, Night_Return
	setvar VAR_NIGHT_TOKENS, 999
Night_Return:
	return

Night_Lock::
	lockall
	msgbox Night_Text18, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Night_Bye
	closemessage
	setvar VAR_0x8004, 1
	copyvar VAR_0x8005, VAR_NIGHT_BOARD
	special NightShiftTable
	waitstate
	goto_if_eq VAR_RESULT, 0, Night_Bye
	addvar VAR_NIGHT_BOARD, 1
	addvar VAR_NIGHT_TOKENS, 1
	call Night_Cap
	buffernumberstring STR_VAR_1, VAR_NIGHT_TOKENS
	msgbox Night_Text19, MSGBOX_DEFAULT
	goto Night_Bye
Night_Ledger::
	lockall
	setflag FLAG_NIGHT_LEDGER
	goto_if_eq VAR_NIGHT_POWER, 3, Night_Carry
	goto_if_eq VAR_NIGHT_POWER, 1, Night_LedgerPump
	goto_if_eq VAR_NIGHT_POWER, 2, Night_LedgerWater
	msgbox Night_Text20, MSGBOX_DEFAULT
Night_Property:
	goto_if_set FLAG_UNUSED_0x26C, Night_PropertyFound
	msgbox Night_Text21, MSGBOX_DEFAULT
	goto Night_PropertyHall
Night_PropertyFound:
	msgbox Night_Text22, MSGBOX_DEFAULT
Night_PropertyHall:
	msgbox Night_Text23, MSGBOX_DEFAULT
	goto Night_Bye
Night_Carry:
	msgbox Night_Text24, MSGBOX_DEFAULT
	setvar VAR_NIGHT_POWER, 2
	playse SE_SUCCESS
	goto Night_Bye
Night_LedgerPump:
	msgbox Night_Text25, MSGBOX_DEFAULT
	goto Night_Property
Night_LedgerWater:
	msgbox Night_Text26, MSGBOX_DEFAULT
	goto Night_Property
Night_GaugeA::
	lockall
	setflag FLAG_NIGHT_GAUGE_A
	msgbox Night_Text27, MSGBOX_DEFAULT
	goto Night_Bye
Night_GaugeB::
	lockall
	setflag FLAG_NIGHT_GAUGE_B
	msgbox Night_Text28, MSGBOX_DEFAULT
	goto Night_Bye
Night_Lever::
	lockall
	goto_if_eq VAR_NIGHT_POWER, 1, Night_LedgerPump
	goto_if_eq VAR_NIGHT_POWER, 2, Night_LedgerWater
	goto_if_eq VAR_NIGHT_POWER, 3, Night_Fetch
	goto_if_unset FLAG_NIGHT_GAUGE_A, Night_Check
	goto_if_unset FLAG_NIGHT_GAUGE_B, Night_Check
	goto_if_unset FLAG_NIGHT_LEDGER, Night_Check
	msgbox Night_Text29, MSGBOX_DEFAULT
	dynmultipush Night_PumpText, 0
	dynmultipush Night_CansText, 1
	dynmultipush Night_Leave, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, Night_Pump
	goto_if_ne VAR_RESULT, 1, Night_Bye
	setvar VAR_NIGHT_POWER, 3
Night_Fetch:
	msgbox Night_Text30, MSGBOX_DEFAULT
	goto Night_Bye
Night_Pump:
	setvar VAR_NIGHT_POWER, 1
	playse SE_SWITCH
	setmetatile 10, 3, 620, 0
	setmetatile 10, 4, 621, 0
	setmetatile 11, 3, 622, 0
	setmetatile 11, 4, 623, 0
	setmetatile 12, 3, 624, 0
	setmetatile 12, 4, 625, 0
	setmetatile 13, 3, 626, 0
	setmetatile 13, 4, 627, 0
	setmetatile 14, 3, 628, 1
	setmetatile 14, 4, 629, 0
	setmetatile 15, 3, 630, 0
	setmetatile 15, 4, 631, 0
	setmetatile 5, 0, 632, 1
	setmetatile 6, 0, 633, 1
	setmetatile 7, 0, 634, 1
	setmetatile 8, 0, 635, 1
	setmetatile 9, 0, 636, 1
	special DrawWholeMapView
	msgbox Night_Text31, MSGBOX_DEFAULT
	goto Night_Bye
Night_Check:
	msgbox Night_Text32, MSGBOX_DEFAULT
	goto Night_Bye
Night_PumpText:
	.string "Run public pump$"
Night_CansText:
	.string "Carry water$"

Night_Tareq::
	goto_if_set FLAG_NIGHT_TAREQ, Night_Return
	goto_if_eq VAR_NIGHT_POWER, 1, Night_TareqPump
	goto_if_ne VAR_NIGHT_POWER, 2, Night_Return
	msgbox Night_Text33, MSGBOX_DEFAULT
	giveitem ITEM_FRESH_WATER
	goto Night_TareqGift
Night_TareqPump:
	msgbox Night_Text34, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_POTION
Night_TareqGift:
	goto_if_eq VAR_RESULT, FALSE, Night_Bye
	setflag FLAG_NIGHT_TAREQ
	goto Night_Bye
Night_Gym::
	goto_if_unset FLAG_NIGHT_PAINT, Night_Return
	goto_if_set FLAG_NIGHT_GYM, Night_Return
	msgbox Night_Text35, MSGBOX_DEFAULT
	setflag FLAG_NIGHT_GYM
	return
Night_Bye:
	release
	end

Night_Ghost::
	lock
	faceplayer
	playmoncry SPECIES_FROSLASS, CRY_MODE_NORMAL
	msgbox Night_Text36, MSGBOX_DEFAULT
	goto Night_Bye
Night_Text0:
	.string "SHERRI'S CREW: Used to auction\nferry berths here. Now we mostly\pauction terrible decisions.$"
Night_Text1:
	.string "See that striped locker? My\nspare Sluice Ball is under the\pbrass catch. Take it fishing.$"
Night_Text2:
	.string "Need another Sluice Ball? We\nsell them at crew price.$"
Night_Text3:
	.string "A brass float with two flood\nports. The lid reads: TRIPLE\pPULL ON A FISHING LINE.$"
Night_Text4:
	.string "Crew exchange: three ferry\ntokens for a Sluice Ball. Purse:\p{STR_VAR_1}. Trade?$"
Night_Text5:
	.string "MIRIAM: For my final illusion, I\nshall dissolve into the glacier.$"
Night_Text6:
	.string "A woman in rolled sleeves\nemerges, carrying the glacier\psideways.\pMIRIAM: Could you get the door?\nIceberg coming through.$"
Night_Text7:
	.string "MIRIAM: Is my left ear still\nblue?$"
Night_Text8:
	.string "MIRIAM: Good. We only sold seats\non that side.$"
Night_Text9:
	.string "MIRIAM: The OTHER left ear.\nStage left. My face has\pblocking.$"
Night_Text10:
	.string "MIRIAM: My first show, I only\npainted my face. One kid stood\pup and yelled: She's got elbows!\pI paint both elbows now. That\ncritic is not getting a sequel.$"
Night_Text11:
	.string "MIRIAM: My washcloth! Look, a\nperfect blue handprint. Stamp it\pon the Sluice mold. From now on\nyour Sluice Balls open in stage\pblue.$"
Night_Text12:
	.string "Ring the rehearsal bell? Wait\nfor Froslass to open her fan.$"
Night_Text13:
	.string "MIRIAM: Froslass gets flowers. I\nget to return a rental glacier.$"
Night_Text14:
	.string "Three drops of blue lead under\nthe basin. A washcloth is stuck\pto the pipe. You wring it out.$"
Night_Text15:
	.string "The sink is clean. The kettle\nstill has a blue thumb.$"
Night_Text16:
	.string "UNDERTOW / Purse: {STR_VAR_1}\ntokens.\pFour glass chips pay one each.\nThree amber pay two. Two faults\psink the pot. No replacements.$"
Night_Text17:
	.string "No credit on the docks. Try the\nLockmaster board. Each delivery\pearns a ferry token.$"
Night_Text18:
	.string "LOCKMASTER / Tilt the model to\nslide the tug. Dock on D to earn\pa token. Play for free?$"
Night_Text19:
	.string "One ferry token earned. Purse:\n{STR_VAR_1}. The dispatcher sets\pup the other lock.$"
Night_Text20:
	.string "DISPATCH: East gauge is freight,\nwest is public. Both have been\pstamped CLINIC. Read both dials\nbefore throwing the middle\plever.$"
Night_Text21:
	.string "LOST: A diver's tide charm. His\nnote reads: Start just outside\pthe Mart door.\pTwo steps east, six south, one\nwest. Still facing west? Search\pin front of your boots.$"
Night_Text22:
	.string "LOST PROPERTY: Tide charm found.\nThe diver has crossed out his\pmap and drawn a little anchor.$"
Night_Text23:
	.string "The brass locker holds a fishing\nfloat. Blue drips at the stage\psink mark Miriam's cloth.$"
Night_Text24:
	.string "You shoulder the water cans and\nmake the last delivery. Justin\phas chalked THANK YOU on the\nempties.\pThe return address is Route 5,\ncare of Tareq at the checkpoint.\pIf the road is open, try\nMarlmills.$"
Night_Text25:
	.string "Shift report: clinic line\nsteady. Stage crew signed for\planterns.$"
Night_Text26:
	.string "Shift report: cans delivered.\nJustin wants his empties back\pfor the ward's windowsill\ngarden.$"
Night_Text27:
	.string "WEST / Public intake. The needle\ndips each time the footlights\pblink.$"
Night_Text28:
	.string "EAST / Freight circuit. A newer\nCLINIC label peels off in your\phand.$"
Night_Text29:
	.string "One circuit until dawn. Power\nthe public pump now, or keep the\pshow lit and carry water?$"
Night_Text30:
	.string "The marquee blazes. Two full\ncans wait at dispatch, by the\popen ledger. Time to keep your\npromise.$"
Night_Text31:
	.string "The pump catches. A row of bulbs\ngoes out. Miriam raises a\plantern. Froslass bows to the\nlantern.\pA dispatch slip reads: Tareq\ncollects ward post at the Route\p5 checkpoint before it opens.\nAfterward, find him in\pMarlmills.$"
Night_Text32:
	.string "Unsigned switch order. Read both\nround gauges and the dispatch\pledger first.$"
Night_Text33:
	.string "TAREQ: Justin planted mint in\none of your cans. Said hospital\ptea finally tastes like\nsomething.\pHe sent this for the runner.$"
Night_Text34:
	.string "TAREQ: Justin slept through the\nswitch. First night I didn't\phave to count the seconds\nbetween clicks.\pI kept this in case the ward\nlost power. You take it.$"
Night_Text35:
	.string "MIRIAM: Look who's on lights.\nHands off the switches this\ptime.$"
Night_Text36:
	.string "Froslass fans herself with the\nprogram. Someone has circled her\pname in blue pencil. Four times.$"
