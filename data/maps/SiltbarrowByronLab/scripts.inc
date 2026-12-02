SiltbarrowByronLab_MapScripts::
	.byte 0

SiltbarrowByronLab_EventScript_Byron::
	lock
	faceplayer
	goto_if_eq VAR_SILTBARROW_STATE, 3, SiltbarrowByronLab_EventScript_ByronDone
	goto_if_eq VAR_SILTBARROW_STATE, 2, SiltbarrowByronLab_EventScript_ByronGifts
	goto_if_eq VAR_SILTBARROW_STATE, 1, SiltbarrowByronLab_EventScript_ByronReminder
	msgbox SiltbarrowByronLab_Text_ByronIntro, MSGBOX_DEFAULT
	setflag FLAG_HIDE_SILT_YARD_GUARD
	setvar VAR_SILTBARROW_STATE, 1
	release
	end

SiltbarrowByronLab_EventScript_ByronReminder::
	msgbox SiltbarrowByronLab_Text_ByronReminder, MSGBOX_DEFAULT
	release
	end

SiltbarrowByronLab_EventScript_ByronGifts::
	msgbox SiltbarrowByronLab_Text_ByronGifts, MSGBOX_DEFAULT
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_UNUSED_0x024
	setflag FLAG_UNUSED_0x025
	playfanfare MUS_OBTAIN_ITEM
	message SiltbarrowByronLab_Text_GotDex
	waitmessage
	waitfanfare
	msgbox SiltbarrowByronLab_Text_CoreIntro, MSGBOX_DEFAULT
	giveitem ITEM_TERA_ORB
	setflag FLAG_TERA_ORB_CHARGED
	msgbox SiltbarrowByronLab_Text_ShareIntro, MSGBOX_DEFAULT
	giveitem ITEM_EXP_SHARE
	setflag FLAG_EXP_SHARE_ON
	giveitem ITEM_POKE_BALL, 5
	giveitem ITEM_POTION, 3
	msgbox SiltbarrowByronLab_Text_Permit, MSGBOX_DEFAULT
	setflag FLAG_HIDE_SILT_CHECKPOINT
	setvar VAR_SILTBARROW_STATE, 3
	setvar VAR_OSTERRA_STORY_STATE, 3
	release
	end

SiltbarrowByronLab_EventScript_ByronDone::
	msgbox SiltbarrowByronLab_Text_ByronDone, MSGBOX_DEFAULT
	release
	end

SiltbarrowByronLab_Text_ByronIntro:
	.string "I'm HEIDI BYRON. I used to sign the\nTrust's seepage reports.\pThen I read what was in them. Now I\nmeasure the ground myself.\pA surveyor needs a partner. Behind\nthis station is the CONSERVATORY.\pPartners from all nine regions live\nthere. I've signed you in. Take the\lwest road and choose one.$"

SiltbarrowByronLab_Text_ByronReminder:
	.string "The Conservatory is down the west\nroad. Take your time choosing.$"

SiltbarrowByronLab_Text_ByronGifts:
	.string "Tareq tested you already? Good.\nThat boy never waits for anyone.\pThis is your POKeDEX. It also has\na DEXNAV for tracking wild Pokemon.$"

SiltbarrowByronLab_Text_GotDex:
	.string "{PLAYER} received the POKeDEX!$"

SiltbarrowByronLab_Text_CoreIntro:
	.string "And this. A SALTGLASS CORE, cut\nfrom the basin floor.\pIn battle it can CRYSTALLIZE a\nPOKeMON into a new type. Once.\pAny POKeMON CENTER will recharge\nit. The gym leaders carry them too.$"

SiltbarrowByronLab_Text_ShareIntro:
	.string "Last thing. An EXP. SHARE, so the\nwhole team learns from every fight.\pSwitch it off in your BAG if you\nwant a harder road.$"

SiltbarrowByronLab_Text_Permit:
	.string "And your SURVEY PERMIT. The Trust\nguards at the north gate will let\lyou through now.\pGALENABARROW's wells are drying\nup. Find out why.$"

SiltbarrowByronLab_Text_ByronDone:
	.string "North through the checkpoint, then\nup GORSEFORD TRAIL. Be careful.$"

SiltbarrowByronLab_EventScript_Aide::
	msgbox SiltbarrowByronLab_EventScript_Aide_Text, MSGBOX_NPC
	end

SiltbarrowByronLab_EventScript_Aide_Text:
	.string "The CORE SOUNDER logs fault\npressure under every BORE-LOCK.$"

