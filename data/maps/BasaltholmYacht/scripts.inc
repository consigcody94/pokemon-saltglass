BasaltholmYacht_MapScripts::
	.byte 0

BasaltholmYacht_EventScript_Oskar::
	trainerbattle_single TRAINER_OST_OSKAR, BasaltholmYacht_EventScript_OskarIntro, BasaltholmYacht_EventScript_OskarDefeat
	msgbox BasaltholmYacht_EventScript_OskarPost, MSGBOX_AUTOCLOSE
	end

BasaltholmYacht_EventScript_OskarIntro:
	.string "OSKAR: My yacht, my party, my rules.\nRule one: nobody leaves with MIRIAM.$"

BasaltholmYacht_EventScript_OskarDefeat:
	.string "...Fine. Take her. Rule one is void.$"

BasaltholmYacht_EventScript_OskarPost:
	.string "Rule two is still dessert at midnight.$"

BasaltholmYacht_EventScript_Geoffrey::
	trainerbattle_single TRAINER_OST_GEOFFREY, BasaltholmYacht_EventScript_GeoffreyIntro, BasaltholmYacht_EventScript_GeoffreyDefeat
	msgbox BasaltholmYacht_EventScript_GeoffreyPost, MSGBOX_AUTOCLOSE
	end

BasaltholmYacht_EventScript_GeoffreyIntro:
	.string "GEOFFREY: Daddy bought me this team.\nDaddy has excellent taste.$"

BasaltholmYacht_EventScript_GeoffreyDefeat:
	.string "I'll just buy a better one.$"

BasaltholmYacht_EventScript_GeoffreyPost:
	.string "Come back after your seventh badge.\nI'll have upgraded by then.$"

BasaltholmYacht_EventScript_Patricia::
	trainerbattle_single TRAINER_OST_PATRICIA, BasaltholmYacht_EventScript_PatriciaIntro, BasaltholmYacht_EventScript_PatriciaDefeat
	msgbox BasaltholmYacht_EventScript_PatriciaPost, MSGBOX_AUTOCLOSE
	end

BasaltholmYacht_EventScript_PatriciaIntro:
	.string "PATRICIA: You're blocking the sunset.\nBattle me or move.$"

BasaltholmYacht_EventScript_PatriciaDefeat:
	.string "Ugh. You win. Move anyway.$"

BasaltholmYacht_EventScript_PatriciaPost:
	.string "The light off the salt flats is\nworth the whole trip.$"

BasaltholmYacht_EventScript_Miriam::
	lock
	faceplayer
	goto_if_not_defeated TRAINER_OST_OSKAR, BasaltholmYacht_EventScript_MiriamParty
	msgbox BasaltholmYacht_Text_MiriamDeal, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_GYM6_LEADER_BACK
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	msgbox BasaltholmYacht_Text_MiriamGone, MSGBOX_DEFAULT
	release
	end

BasaltholmYacht_EventScript_MiriamParty::
	msgbox BasaltholmYacht_Text_MiriamParty, MSGBOX_DEFAULT
	release
	end

BasaltholmYacht_EventScript_Deckhand::
	msgbox BasaltholmYacht_Text_Deckhand, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BasaltholmYacht_EventScript_DeckhandStay
	closemessage
	warp MAP_BASALTHOLM, 33, 31
	waitstate
	end

BasaltholmYacht_EventScript_DeckhandStay::
	release
	end

BasaltholmYacht_Text_MiriamParty:
	.string "MIRIAM: Gym? What gym? It's summer\non the deck and winter at home.\pOSKAR says nobody leaves his\nparty early. Beat him and maybe\lI'll think about it.$"

BasaltholmYacht_Text_MiriamDeal:
	.string "MIRIAM: You actually beat OSKAR?\nAll right, all right. A deal's a deal.\pMeet me at the GYPSUMWICK GYM.\nAnd bring a coat.$"

BasaltholmYacht_Text_MiriamGone:
	.string "MIRIAM caught the next tender\nback to GYPSUMWICK.$"

BasaltholmYacht_Text_Deckhand:
	.string "DECKHAND: Gangway's down. Back to\nBASALTHOLM?$"

BasaltholmYacht_EventScript_Guest0::
	msgbox BasaltholmYacht_EventScript_Guest0_Text, MSGBOX_NPC
	end

BasaltholmYacht_EventScript_Guest0_Text:
	.string "This party has been going for\nthree days. Nobody knows why.$"

BasaltholmYacht_EventScript_Guest1::
	msgbox BasaltholmYacht_EventScript_Guest1_Text, MSGBOX_NPC
	end

BasaltholmYacht_EventScript_Guest1_Text:
	.string "The buffet is all salt-cured fish.\nThis is still the best night ever.$"

BasaltholmYacht_EventScript_Keeper_beasts_ub::
	lock
	faceplayer
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 7, BasaltholmYacht_EventScript_Keeper_beasts_ub_NotYet
	msgbox BasaltholmYacht_EventScript_Keeper_beasts_ub_Text_Tell, MSGBOX_DEFAULT
	setflag FLAG_CLUE_BEASTS_UB
	release
	end

BasaltholmYacht_EventScript_Keeper_beasts_ub_NotYet::
	msgbox BasaltholmYacht_EventScript_Keeper_beasts_ub_Text_NotYet, MSGBOX_DEFAULT
	release
	end

BasaltholmYacht_EventScript_Keeper_beasts_ub_Text_Tell:
	.string "STARGUEST SABRINA: The things\nfrom beyond the sky gather at\na stone on the FROST SKERRIES\pin the WEST SEA. I told you\nnothing.$"

BasaltholmYacht_EventScript_Keeper_beasts_ub_Text_NotYet:
	.string "STARGUEST SABRINA: You want to\nhear about the Ultra Beasts?\nNot yet. Come back when you\pcarry 7 badges.$"

