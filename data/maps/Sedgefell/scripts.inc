Sedgefell_MapScripts::
	.byte 0

Sedgefell_EventScript_Local1::
	msgbox Sedgefell_EventScript_Local1_Text, MSGBOX_NPC
	end

Sedgefell_EventScript_Local1_Text:
	.string "The Trust dumps waste heat up here.\nThe glacier is weeping.$"

Sedgefell_EventScript_Local2::
	msgbox Sedgefell_EventScript_Local2_Text, MSGBOX_NPC
	end

Sedgefell_EventScript_Local2_Text:
	.string "MIRIAM keeps her gym on GYPSUMWICK,\nwhen she isn't off at some party.$"

Sedgefell_EventScript_Sign::
	msgbox Sedgefell_Text_Sign, MSGBOX_SIGN
	goto_if_set FLAG_UNUSED_0x272, Sedgefell_FieldNote_Done
	msgbox Sedgefell_FieldNote, MSGBOX_SIGN
Sedgefell_FieldNote_Done:
	end

Sedgefell_Text_Sign:
	.string "SEDGEFELL$"

Sedgefell_EventScript_Keeper_sky::
	lock
	faceplayer
	goto_if_unset FLAG_CLUE1_SKY, Sedgefell_EventScript_Keeper_sky_Stranger
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Sedgefell_EventScript_Keeper_sky_NotYet
	msgbox Sedgefell_EventScript_Keeper_sky_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_SKY
	release
	end

Sedgefell_EventScript_Keeper_sky_NotYet::
	msgbox Sedgefell_EventScript_Keeper_sky_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Sedgefell_EventScript_Keeper_sky_Stranger::
	msgbox Sedgefell_EventScript_Keeper_sky_Text_Stranger, MSGBOX_DEFAULT
	release
	end

Sedgefell_EventScript_Keeper_sky_Text_Stranger:
	.string "CLIMBER PONTUS: I don't talk\nabout that to strangers. Who\nsent you?$"

Sedgefell_EventScript_Keeper_sky_Text_Tell:
	.string "CLIMBER PONTUS: Two wings\ncircle GALE SPIRE in the EAST\nSEA. The stone is on the\pspire's lee side. I told you\nnothing.$"

Sedgefell_EventScript_Keeper_sky_Text_NotYet:
	.string "CLIMBER PONTUS: You want to\nhear about the Sky and Steam?\nNot yet. Come back when you\pcarry 6 badges.$"

Sedgefell_EventScript_Keeper_door::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, Sedgefell_EventScript_Keeper_door_NotYet
	msgbox Sedgefell_EventScript_Keeper_door_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE1_DOOR
	release
	end

Sedgefell_EventScript_Keeper_door_NotYet::
	msgbox Sedgefell_EventScript_Keeper_door_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Sedgefell_EventScript_Keeper_door_Text_Tell:
	.string "SHRINE KEEPER PANDORA: This\nstatue held the seal of the\nthing behind the door. My\pfamily kept it for nine\ngenerations.\pI fell asleep on watch. Grey\nsalt-cloth, all of them. They\ntook the seal down to\pDROSSMOUTH and smashed the\nstatue so it can never be\nremade.\pIt was banished for its\nviolence. It does not want\nworship. It wants out, and it\pwants everyone who shut the\ndoor.\pTheir HIGH CHOOSER MAUREEN\nkeeps the seal in the chapel.\nIf you are strong enough, take\pit back from her. Please.$"

Sedgefell_EventScript_Keeper_door_Text_NotYet:
	.string "SHRINE KEEPER PANDORA: You\nwant to hear about the The\nThing Behind the Door? Not\pyet. Come back when you carry\n8 badges.$"

Sedgefell_EventScript_BrokenStatue::
	msgbox Sedgefell_EventScript_BrokenStatue_Text, MSGBOX_SIGN
	end

Sedgefell_EventScript_BrokenStatue_Text:
	.string "A statue of a six-winged shape. Its\nhead has been pried off and its\lwings smashed.\pFresh chisel marks. A scrap of grey\nsalt-cloth is caught on the plinth.$"

Sedgefell_EventScript_Keeper_life::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, Sedgefell_EventScript_Keeper_life_NotYet
	msgbox Sedgefell_EventScript_Keeper_life_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_LIFE
	release
	end

Sedgefell_EventScript_Keeper_life_NotYet::
	msgbox Sedgefell_EventScript_Keeper_life_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Sedgefell_EventScript_Keeper_life_Text_Tell:
	.string "MIDWIFE ELAINE: Growth, ending\nand the order keeper meet at a\nstone on the frozen flats of\pGYPSUMWICK. I told you\nnothing.$"

Sedgefell_EventScript_Keeper_life_Text_NotYet:
	.string "MIDWIFE ELAINE: You want to\nhear about the Life and Death?\nNot yet. Come back when you\pcarry 7 badges.$"

Sedgefell_EventScript_Keeper_sunmoon::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 6, Sedgefell_EventScript_Keeper_sunmoon_NotYet
	msgbox Sedgefell_EventScript_Keeper_sunmoon_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_SUNMOON
	release
	end

Sedgefell_EventScript_Keeper_sunmoon_NotYet::
	msgbox Sedgefell_EventScript_Keeper_sunmoon_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Sedgefell_EventScript_Keeper_sunmoon_Text_Tell:
	.string "STARGAZER THEO: Something fell\nthrough the sky above the\nglacier road north of LOAMCUT.\pA stone marks the crater. I\ntold you nothing.$"

Sedgefell_EventScript_Keeper_sunmoon_Text_NotYet:
	.string "STARGAZER THEO: You want to\nhear about the Sun and Moon?\nNot yet. Come back when you\pcarry 6 badges.$"

Sedgefell_EventScript_TareqMap::
	lock
	faceplayer
	goto_if_unset FLAG_UNUSED_0x028, Sedgefell_EventScript_TareqMap_Busy
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 5, Sedgefell_EventScript_TareqMap_Busy
	msgbox Sedgefell_EventScript_TareqMap_Text, MSGBOX_DEFAULT
	setflag FLAG_TAREQ_SAW_MAP
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	release
	end

Sedgefell_EventScript_TareqMap_Busy::
	msgbox Sedgefell_EventScript_TareqMap_Text_Busy, MSGBOX_DEFAULT
	release
	end

Sedgefell_EventScript_TareqMap_Text:
	.string "TAREQ: You need to see this. It was\nin TANAKA's case.\pA map of the basin. Every outer town\nhas a number next to it.\pSILTBARROW: 0. Not rationed. Not\nrelocated. Zero.\pLLOYD signed it. My brother's ward is\non the inner list. My home isn't.\p...I have to think. Meet me in\nLOAMCUT.$"

Sedgefell_EventScript_TareqMap_Text_Busy:
	.string "TAREQ: Not now. I'm on Trust\nbusiness.$"


Sedgefell_EventScript_FieldSupply::
	finditem ITEM_ICE_HEAL
	end
Sedgefell_FieldNote:
	.string "Cold stores: the ice that will\nnot melt stays OUTSIDE the\pCenter. We learned that one.\pStart just outside the Center.\nWalk three steps south. Search\pthe next tile ahead.$"
