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
	setmetatile 11, 4, @DIM@, FALSE
	end

Night_Crew::
	lock
	faceplayer
! SHERRI'S CREW: Used to auction ferry berths here. Now we mostly auction terrible decisions.
	goto_if_set FLAG_NIGHT_SAMPLE, Night_Store
! See that striped locker? My spare Sluice Ball is under the brass catch. Take it fishing.
	goto Night_Bye
Night_Store:
? Need another Sluice Ball? We sell them at crew price.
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
! A brass float with two flood ports. The lid reads: TRIPLE PULL ON A FISHING LINE.
	giveitem ITEM_SLUICE_BALL
	goto_if_eq VAR_RESULT, FALSE, Night_Bye
	setflag FLAG_NIGHT_SAMPLE
	goto Night_Bye
Night_Empty:
	buffernumberstring STR_VAR_1, VAR_NIGHT_TOKENS
? Crew exchange: three ferry tokens for a Sluice Ball. Purse: {STR_VAR_1}. Trade?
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
! MIRIAM: For my final illusion, I shall dissolve into the glacier.
	playse SE_SWITCH
	fadescreen FADE_TO_BLACK
	removeobject 1
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BEAUTY
	addobject 1
	setflag FLAG_NIGHT_PAINT
	fadescreen FADE_FROM_BLACK
! A woman in rolled sleeves emerges, carrying the glacier sideways.|MIRIAM: Could you get the door? Iceberg coming through.
? MIRIAM: Is my left ear still blue?
	goto_if_eq VAR_RESULT, NO, Night_Ear
! MIRIAM: Good. We only sold seats on that side.
	goto Night_Elbows
Night_Ear:
! MIRIAM: The OTHER left ear. Stage left. My face has blocking.
Night_Elbows:
! MIRIAM: My first show, I only painted my face. One kid stood up and yelled: She's got elbows!|I paint both elbows now. That critic is not getting a sequel.
Night_Backstage:
	goto_if_unset FLAG_NIGHT_CLOTH, Night_Cue
	goto_if_set FLAG_NIGHT_SEAL, Night_Cue
! MIRIAM: My washcloth! Look, a perfect blue handprint. Stamp it on the Sluice mold. From now on your Sluice Balls open in stage blue.
	giveitem ITEM_SLUICE_BALL
	goto_if_eq VAR_RESULT, FALSE, Night_Bye
	setflag FLAG_NIGHT_SEAL
Night_Cue:
? Ring the rehearsal bell? Wait for Froslass to open her fan.
	goto_if_eq VAR_RESULT, NO, Night_Bye
	closemessage
	setvar VAR_0x8004, 2
	special NightShiftTable
	waitstate
	goto_if_ne VAR_RESULT, 2, Night_Bye
	setflag FLAG_NIGHT_SCORE
! MIRIAM: Froslass gets flowers. I get to return a rental glacier.
	goto Night_Bye
Night_Sink::
	lockall
	goto_if_set FLAG_NIGHT_CLOTH, Night_Dry
! Three drops of blue lead under the basin. A washcloth is stuck to the pipe. You wring it out.
	setflag FLAG_NIGHT_CLOTH
	playse SE_PIN
	goto Night_Bye
Night_Dry:
! The sink is clean. The kettle still has a blue thumb.
	goto Night_Bye
Night_Undertow::
	lockall
	buffernumberstring STR_VAR_1, VAR_NIGHT_TOKENS
! UNDERTOW / Purse: {STR_VAR_1} tokens.|Four glass chips pay one each. Three amber pay two. Two faults sink the pot. No replacements.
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
! No credit on the docks. Try the Lockmaster board. Each delivery earns a ferry token.
	goto Night_Bye
Night_Cap:
	goto_if_le VAR_NIGHT_TOKENS, 999, Night_Return
	setvar VAR_NIGHT_TOKENS, 999
Night_Return:
	return

Night_Lock::
	lockall
? LOCKMASTER / Tilt the model to slide the tug. Dock on D to earn a token. Play for free?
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
! One ferry token earned. Purse: {STR_VAR_1}. The dispatcher sets up the other lock.
	goto Night_Bye
Night_Ledger::
	lockall
	setflag FLAG_NIGHT_LEDGER
	goto_if_eq VAR_NIGHT_POWER, 3, Night_Carry
	goto_if_eq VAR_NIGHT_POWER, 1, Night_LedgerPump
	goto_if_eq VAR_NIGHT_POWER, 2, Night_LedgerWater
! DISPATCH: East gauge is freight, west is public. Both have been stamped CLINIC. Read both dials before throwing the middle lever.
Night_Property:
	goto_if_set FLAG_UNUSED_0x26C, Night_PropertyFound
! LOST: A diver's tide charm. His note reads: Start just outside the Mart door.|Two steps east, six south, one west. Still facing west? Search in front of your boots.
	goto Night_PropertyHall
Night_PropertyFound:
! LOST PROPERTY: Tide charm found. The diver has crossed out his map and drawn a little anchor.
Night_PropertyHall:
! The brass locker holds a fishing float. Blue drips at the stage sink mark Miriam's cloth.
	goto Night_Bye
Night_Carry:
! You shoulder the water cans and make the last delivery. Justin has chalked THANK YOU on the empties.|The return address is Route 5, care of Tareq at the checkpoint. If the road is open, try Marlmills.
	setvar VAR_NIGHT_POWER, 2
	playse SE_SUCCESS
	goto Night_Bye
Night_LedgerPump:
! Shift report: clinic line steady. Stage crew signed for lanterns.
	goto Night_Property
Night_LedgerWater:
! Shift report: cans delivered. Justin wants his empties back for the ward's windowsill garden.
	goto Night_Property
Night_GaugeA::
	lockall
	setflag FLAG_NIGHT_GAUGE_A
! WEST / Public intake. The needle dips each time the footlights blink.
	goto Night_Bye
Night_GaugeB::
	lockall
	setflag FLAG_NIGHT_GAUGE_B
! EAST / Freight circuit. A newer CLINIC label peels off in your hand.
	goto Night_Bye
Night_Lever::
	lockall
	goto_if_eq VAR_NIGHT_POWER, 1, Night_LedgerPump
	goto_if_eq VAR_NIGHT_POWER, 2, Night_LedgerWater
	goto_if_eq VAR_NIGHT_POWER, 3, Night_Fetch
	goto_if_unset FLAG_NIGHT_GAUGE_A, Night_Check
	goto_if_unset FLAG_NIGHT_GAUGE_B, Night_Check
	goto_if_unset FLAG_NIGHT_LEDGER, Night_Check
! One circuit until dawn. Power the public pump now, or keep the show lit and carry water?
	dynmultipush Night_PumpText, 0
	dynmultipush Night_CansText, 1
	dynmultipush Night_Leave, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, Night_Pump
	goto_if_ne VAR_RESULT, 1, Night_Bye
	setvar VAR_NIGHT_POWER, 3
Night_Fetch:
! The marquee blazes. Two full cans wait at dispatch, by the open ledger. Time to keep your promise.
	goto Night_Bye
Night_Pump:
	setvar VAR_NIGHT_POWER, 1
	playse SE_SWITCH
	setmetatile 11, 4, @DIM@, FALSE
	special DrawWholeMapView
! The pump catches. A row of bulbs goes out. Miriam raises a lantern. Froslass bows to the lantern.|A dispatch slip reads: Tareq collects ward post at the Route 5 checkpoint before it opens. Afterward, find him in Marlmills.
	goto Night_Bye
Night_Check:
! Unsigned switch order. Read both round gauges and the dispatch ledger first.
	goto Night_Bye
Night_PumpText:
	.string "Run public pump$"
Night_CansText:
	.string "Carry water$"

Night_Tareq::
	goto_if_set FLAG_NIGHT_TAREQ, Night_Return
	goto_if_eq VAR_NIGHT_POWER, 1, Night_TareqPump
	goto_if_ne VAR_NIGHT_POWER, 2, Night_Return
! TAREQ: Justin planted mint in one of your cans. Said hospital tea finally tastes like something.|He sent this for the runner.
	giveitem ITEM_FRESH_WATER
	goto Night_TareqGift
Night_TareqPump:
! TAREQ: Justin slept through the switch. First night I didn't have to count the seconds between clicks.|I kept this in case the ward lost power. You take it.
	giveitem ITEM_SUPER_POTION
Night_TareqGift:
	goto_if_eq VAR_RESULT, FALSE, Night_Bye
	setflag FLAG_NIGHT_TAREQ
	goto Night_Bye
Night_Gym::
	goto_if_unset FLAG_NIGHT_PAINT, Night_Return
	goto_if_set FLAG_NIGHT_GYM, Night_Return
! MIRIAM: Look who's on lights. Hands off the switches this time.
	setflag FLAG_NIGHT_GYM
	return
Night_Bye:
	release
	end

Night_Ghost::
	lock
	faceplayer
	playmoncry SPECIES_FROSLASS, CRY_MODE_NORMAL
! Froslass fans herself with the program. Someone has circled her name in blue pencil. Four times.
	goto Night_Bye
