SiltbarrowConservatory_MapScripts::
	.byte 0

SiltbarrowConservatory_EventScript_Pen_BULBASAUR::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_BULBASAUR, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_BULBASAUR
	msgbox SiltbarrowConservatory_Text_Region_KANTO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_BULBASAUR
	special GiveOsterraStarter
	removeobject 2
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_CHARMANDER::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_CHARMANDER, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_CHARMANDER
	msgbox SiltbarrowConservatory_Text_Region_KANTO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_CHARMANDER
	special GiveOsterraStarter
	removeobject 3
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_SQUIRTLE::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_SQUIRTLE
	msgbox SiltbarrowConservatory_Text_Region_KANTO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_SQUIRTLE
	special GiveOsterraStarter
	removeobject 4
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_CHIKORITA::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_CHIKORITA, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_CHIKORITA
	msgbox SiltbarrowConservatory_Text_Region_JOHTO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_CHIKORITA
	special GiveOsterraStarter
	removeobject 5
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_CYNDAQUIL::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_CYNDAQUIL, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_CYNDAQUIL
	msgbox SiltbarrowConservatory_Text_Region_JOHTO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_CYNDAQUIL
	special GiveOsterraStarter
	removeobject 6
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_TOTODILE::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_TOTODILE, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_TOTODILE
	msgbox SiltbarrowConservatory_Text_Region_JOHTO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_TOTODILE
	special GiveOsterraStarter
	removeobject 7
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_TREECKO::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_TREECKO, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_TREECKO
	msgbox SiltbarrowConservatory_Text_Region_HOENN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_TREECKO
	special GiveOsterraStarter
	removeobject 8
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_TORCHIC::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_TORCHIC, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_TORCHIC
	msgbox SiltbarrowConservatory_Text_Region_HOENN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_TORCHIC
	special GiveOsterraStarter
	removeobject 9
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_MUDKIP::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_MUDKIP, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_MUDKIP
	msgbox SiltbarrowConservatory_Text_Region_HOENN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_MUDKIP
	special GiveOsterraStarter
	removeobject 10
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_TURTWIG::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_TURTWIG, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_TURTWIG
	msgbox SiltbarrowConservatory_Text_Region_SINNOH, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_TURTWIG
	special GiveOsterraStarter
	removeobject 11
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_CHIMCHAR::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_CHIMCHAR, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_CHIMCHAR
	msgbox SiltbarrowConservatory_Text_Region_SINNOH, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_CHIMCHAR
	special GiveOsterraStarter
	removeobject 12
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_PIPLUP::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_PIPLUP, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_PIPLUP
	msgbox SiltbarrowConservatory_Text_Region_SINNOH, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_PIPLUP
	special GiveOsterraStarter
	removeobject 13
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_SNIVY::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_SNIVY, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_SNIVY
	msgbox SiltbarrowConservatory_Text_Region_UNOVA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_SNIVY
	special GiveOsterraStarter
	removeobject 14
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_TEPIG::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_TEPIG, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_TEPIG
	msgbox SiltbarrowConservatory_Text_Region_UNOVA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_TEPIG
	special GiveOsterraStarter
	removeobject 15
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_OSHAWOTT::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_OSHAWOTT, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_OSHAWOTT
	msgbox SiltbarrowConservatory_Text_Region_UNOVA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_OSHAWOTT
	special GiveOsterraStarter
	removeobject 16
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_CHESPIN::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_CHESPIN, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_CHESPIN
	msgbox SiltbarrowConservatory_Text_Region_KALOS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_CHESPIN
	special GiveOsterraStarter
	removeobject 17
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_FENNEKIN::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_FENNEKIN, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_FENNEKIN
	msgbox SiltbarrowConservatory_Text_Region_KALOS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_FENNEKIN
	special GiveOsterraStarter
	removeobject 18
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_FROAKIE::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_FROAKIE, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_FROAKIE
	msgbox SiltbarrowConservatory_Text_Region_KALOS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_FROAKIE
	special GiveOsterraStarter
	removeobject 19
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_ROWLET::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_ROWLET, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_ROWLET
	msgbox SiltbarrowConservatory_Text_Region_ALOLA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_ROWLET
	special GiveOsterraStarter
	removeobject 20
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_LITTEN::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_LITTEN, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_LITTEN
	msgbox SiltbarrowConservatory_Text_Region_ALOLA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_LITTEN
	special GiveOsterraStarter
	removeobject 21
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_POPPLIO::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_POPPLIO, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_POPPLIO
	msgbox SiltbarrowConservatory_Text_Region_ALOLA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_POPPLIO
	special GiveOsterraStarter
	removeobject 22
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_GROOKEY::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_GROOKEY, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_GROOKEY
	msgbox SiltbarrowConservatory_Text_Region_GALAR, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_GROOKEY
	special GiveOsterraStarter
	removeobject 23
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_SCORBUNNY::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_SCORBUNNY, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_SCORBUNNY
	msgbox SiltbarrowConservatory_Text_Region_GALAR, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_SCORBUNNY
	special GiveOsterraStarter
	removeobject 24
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_SOBBLE::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_SOBBLE, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_SOBBLE
	msgbox SiltbarrowConservatory_Text_Region_GALAR, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_SOBBLE
	special GiveOsterraStarter
	removeobject 25
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_SPRIGATITO::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_SPRIGATITO, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_SPRIGATITO
	msgbox SiltbarrowConservatory_Text_Region_PALDEA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_SPRIGATITO
	special GiveOsterraStarter
	removeobject 26
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_FUECOCO::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_FUECOCO, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_FUECOCO
	msgbox SiltbarrowConservatory_Text_Region_PALDEA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_FUECOCO
	special GiveOsterraStarter
	removeobject 27
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Pen_QUAXLY::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, SiltbarrowConservatory_EventScript_Taken
	playmoncry SPECIES_QUAXLY, CRY_MODE_NORMAL
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_QUAXLY
	msgbox SiltbarrowConservatory_Text_Region_PALDEA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Release
	setvar VAR_0x8004, SPECIES_QUAXLY
	special GiveOsterraStarter
	removeobject 28
	goto SiltbarrowConservatory_EventScript_Chosen

SiltbarrowConservatory_EventScript_Release::
	release
	end

SiltbarrowConservatory_EventScript_Taken::
	msgbox SiltbarrowConservatory_Text_Taken, MSGBOX_DEFAULT
	release
	end

SiltbarrowConservatory_EventScript_Chosen::
	playfanfare MUS_OBTAIN_ITEM
	message SiltbarrowConservatory_Text_Received
	waitmessage
	waitfanfare
	setflag FLAG_SYS_POKEMON_GET
	msgbox SiltbarrowConservatory_Text_TareqChallenge, MSGBOX_DEFAULT
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 0, SiltbarrowConservatory_EventScript_RivalGrass
	goto_if_eq VAR_OSTERRA_RIVAL_STARTER, 2, SiltbarrowConservatory_EventScript_RivalWater
	goto SiltbarrowConservatory_EventScript_RivalFire

SiltbarrowConservatory_EventScript_RivalGrass::
	trainerbattle_earlyrival TRAINER_TAREQ_LAB_GRASS, RIVAL_BATTLE_HEAL_AFTER | RIVAL_BATTLE_OFFSCREEN, SiltbarrowConservatory_Text_TareqDefeated, SiltbarrowConservatory_Text_TareqWon
	goto SiltbarrowConservatory_EventScript_AfterRival

SiltbarrowConservatory_EventScript_RivalFire::
	trainerbattle_earlyrival TRAINER_TAREQ_LAB_FIRE, RIVAL_BATTLE_HEAL_AFTER | RIVAL_BATTLE_OFFSCREEN, SiltbarrowConservatory_Text_TareqDefeated, SiltbarrowConservatory_Text_TareqWon
	goto SiltbarrowConservatory_EventScript_AfterRival

SiltbarrowConservatory_EventScript_RivalWater::
	trainerbattle_earlyrival TRAINER_TAREQ_LAB_WATER, RIVAL_BATTLE_HEAL_AFTER | RIVAL_BATTLE_OFFSCREEN, SiltbarrowConservatory_Text_TareqDefeated, SiltbarrowConservatory_Text_TareqWon
	goto SiltbarrowConservatory_EventScript_AfterRival

SiltbarrowConservatory_EventScript_AfterRival::
	special HealPlayerParty
	msgbox SiltbarrowConservatory_Text_TareqLeaves, MSGBOX_DEFAULT
	setflag FLAG_HIDE_SILTBARROW_TAREQ
	removeobject 29
	setvar VAR_SILTBARROW_STATE, 2
	release
	end

SiltbarrowConservatory_EventScript_Tareq::
	msgbox SiltbarrowConservatory_Text_TareqIdle, MSGBOX_NPC
	end

SiltbarrowConservatory_EventScript_Caretaker::
	msgbox SiltbarrowConservatory_EventScript_Caretaker_Text, MSGBOX_NPC
	end

SiltbarrowConservatory_EventScript_Caretaker_Text:
	.string "Every partner here came through\nthe Regional Exchange. Nine regions,\lthree each.\pGrass in the top row, fire in the\nmiddle, water by the pools. Walk\lup to the one that suits you.$"

SiltbarrowConservatory_Text_Region_KANTO:
	.string "A {STR_VAR_1} from KANTO.\nChoose this partner?$"

SiltbarrowConservatory_Text_Region_JOHTO:
	.string "A {STR_VAR_1} from JOHTO.\nChoose this partner?$"

SiltbarrowConservatory_Text_Region_HOENN:
	.string "A {STR_VAR_1} from HOENN.\nChoose this partner?$"

SiltbarrowConservatory_Text_Region_SINNOH:
	.string "A {STR_VAR_1} from SINNOH.\nChoose this partner?$"

SiltbarrowConservatory_Text_Region_UNOVA:
	.string "A {STR_VAR_1} from UNOVA.\nChoose this partner?$"

SiltbarrowConservatory_Text_Region_KALOS:
	.string "A {STR_VAR_1} from KALOS.\nChoose this partner?$"

SiltbarrowConservatory_Text_Region_ALOLA:
	.string "A {STR_VAR_1} from ALOLA.\nChoose this partner?$"

SiltbarrowConservatory_Text_Region_GALAR:
	.string "A {STR_VAR_1} from GALAR.\nChoose this partner?$"

SiltbarrowConservatory_Text_Region_PALDEA:
	.string "A {STR_VAR_1} from PALDEA.\nChoose this partner?$"

SiltbarrowConservatory_Text_Taken:
	.string "It's waiting for the next surveyor.$"

SiltbarrowConservatory_Text_Received:
	.string "{PLAYER} chose {STR_VAR_1}!$"

SiltbarrowConservatory_Text_TareqChallenge:
	.string "TAREQ: There you are. I ran here\nbefore dawn and picked mine first.\pByron says a surveyor's partner\nhas to be tested. So let's test it.$"

SiltbarrowConservatory_Text_TareqWon:
	.string "TAREQ: Easy, partner. First lesson\nover. Let me patch you both up.$"

SiltbarrowConservatory_Text_TareqDefeated:
	.string "...Not bad. Not bad at all.$"

SiltbarrowConservatory_Text_TareqLeaves:
	.string "TAREQ: The brine gauges at\nGALENABARROW spiked overnight.\pByron has a POKeDEX for you at the\nstation. I'm heading north first.$"

SiltbarrowConservatory_Text_TareqIdle:
	.string "TAREQ: Pick one already!$"

SiltbarrowConservatory_EventScript_Placard_KANTO::
	msgbox SiltbarrowConservatory_EventScript_Placard_KANTO_Text, MSGBOX_SIGN
	end

SiltbarrowConservatory_EventScript_Placard_KANTO_Text:
	.string "KANTO PARTNERS\nGrass, fire and water.$"

SiltbarrowConservatory_EventScript_Placard_JOHTO::
	msgbox SiltbarrowConservatory_EventScript_Placard_JOHTO_Text, MSGBOX_SIGN
	end

SiltbarrowConservatory_EventScript_Placard_JOHTO_Text:
	.string "JOHTO PARTNERS\nGrass, fire and water.$"

SiltbarrowConservatory_EventScript_Placard_HOENN::
	msgbox SiltbarrowConservatory_EventScript_Placard_HOENN_Text, MSGBOX_SIGN
	end

SiltbarrowConservatory_EventScript_Placard_HOENN_Text:
	.string "HOENN PARTNERS\nGrass, fire and water.$"

SiltbarrowConservatory_EventScript_Placard_SINNOH::
	msgbox SiltbarrowConservatory_EventScript_Placard_SINNOH_Text, MSGBOX_SIGN
	end

SiltbarrowConservatory_EventScript_Placard_SINNOH_Text:
	.string "SINNOH PARTNERS\nGrass, fire and water.$"

SiltbarrowConservatory_EventScript_Placard_UNOVA::
	msgbox SiltbarrowConservatory_EventScript_Placard_UNOVA_Text, MSGBOX_SIGN
	end

SiltbarrowConservatory_EventScript_Placard_UNOVA_Text:
	.string "UNOVA PARTNERS\nGrass, fire and water.$"

SiltbarrowConservatory_EventScript_Placard_KALOS::
	msgbox SiltbarrowConservatory_EventScript_Placard_KALOS_Text, MSGBOX_SIGN
	end

SiltbarrowConservatory_EventScript_Placard_KALOS_Text:
	.string "KALOS PARTNERS\nGrass, fire and water.$"

SiltbarrowConservatory_EventScript_Placard_ALOLA::
	msgbox SiltbarrowConservatory_EventScript_Placard_ALOLA_Text, MSGBOX_SIGN
	end

SiltbarrowConservatory_EventScript_Placard_ALOLA_Text:
	.string "ALOLA PARTNERS\nGrass, fire and water.$"

SiltbarrowConservatory_EventScript_Placard_GALAR::
	msgbox SiltbarrowConservatory_EventScript_Placard_GALAR_Text, MSGBOX_SIGN
	end

SiltbarrowConservatory_EventScript_Placard_GALAR_Text:
	.string "GALAR PARTNERS\nGrass, fire and water.$"

SiltbarrowConservatory_EventScript_Placard_PALDEA::
	msgbox SiltbarrowConservatory_EventScript_Placard_PALDEA_Text, MSGBOX_SIGN
	end

SiltbarrowConservatory_EventScript_Placard_PALDEA_Text:
	.string "PALDEA PARTNERS\nGrass, fire and water.$"

SiltbarrowConservatory_EventScript_Stone_relics::
	lock
	goto_if_unset FLAG_CLUE_RELICS, SiltbarrowConservatory_EventScript_Stone_relics_Sealed
	msgbox SiltbarrowConservatory_EventScript_Stone_relics_Text_Open, MSGBOX_DEFAULT
SiltbarrowConservatory_EventScript_Stone_relics_Pick::
	dynmultipush ChoosingHall_LegName_MEW, 84
	dynmultipush ChoosingHall_LegName_CELEBI, 85
	dynmultipush ChoosingHall_LegName_JIRACHI, 86
	dynmultipush ChoosingHall_LegName_DEOXYS, 87
	dynmultipush ChoosingHall_LegName_PHIONE, 88
	dynmultipush ChoosingHall_LegName_MANAPHY, 89
	dynmultipush ChoosingHall_LegName_DARKRAI, 90
	dynmultipush ChoosingHall_LegName_SHAYMIN, 91
	dynmultipush ChoosingHall_LegName_ARCEUS, 92
	dynmultipush ChoosingHall_LegName_VICTINI, 93
	dynmultipush ChoosingHall_LegName_KELDEO, 94
	dynmultipush ChoosingHall_LegName_MELOETTA, 95
	dynmultipush ChoosingHall_LegName_GENESECT, 96
	dynmultipush ChoosingHall_LegName_DIANCIE, 97
	dynmultipush ChoosingHall_LegName_HOOPA, 98
	dynmultipush ChoosingHall_LegName_VOLCANION, 99
	dynmultipush ChoosingHall_LegName_MAGEARNA, 100
	dynmultipush ChoosingHall_LegName_MARSHADOW, 101
	dynmultipush ChoosingHall_LegName_ZERAORA, 102
	dynmultipush ChoosingHall_LegName_MELTAN, 103
	dynmultipush ChoosingHall_LegName_MELMETAL, 104
	dynmultipush ChoosingHall_LegName_ZARUDE, 105
	dynmultipush ChoosingHall_LegName_PECHARUNT, 106
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, SiltbarrowConservatory_EventScript_Stone_relics_Done
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 84, SiltbarrowConservatory_EventScript_Stone_relics_Try_MEW
	goto_if_eq VAR_TEMP_0, 85, SiltbarrowConservatory_EventScript_Stone_relics_Try_CELEBI
	goto_if_eq VAR_TEMP_0, 86, SiltbarrowConservatory_EventScript_Stone_relics_Try_JIRACHI
	goto_if_eq VAR_TEMP_0, 87, SiltbarrowConservatory_EventScript_Stone_relics_Try_DEOXYS
	goto_if_eq VAR_TEMP_0, 88, SiltbarrowConservatory_EventScript_Stone_relics_Try_PHIONE
	goto_if_eq VAR_TEMP_0, 89, SiltbarrowConservatory_EventScript_Stone_relics_Try_MANAPHY
	goto_if_eq VAR_TEMP_0, 90, SiltbarrowConservatory_EventScript_Stone_relics_Try_DARKRAI
	goto_if_eq VAR_TEMP_0, 91, SiltbarrowConservatory_EventScript_Stone_relics_Try_SHAYMIN
	goto_if_eq VAR_TEMP_0, 92, SiltbarrowConservatory_EventScript_Stone_relics_Try_ARCEUS
	goto_if_eq VAR_TEMP_0, 93, SiltbarrowConservatory_EventScript_Stone_relics_Try_VICTINI
	goto_if_eq VAR_TEMP_0, 94, SiltbarrowConservatory_EventScript_Stone_relics_Try_KELDEO
	goto_if_eq VAR_TEMP_0, 95, SiltbarrowConservatory_EventScript_Stone_relics_Try_MELOETTA
	goto_if_eq VAR_TEMP_0, 96, SiltbarrowConservatory_EventScript_Stone_relics_Try_GENESECT
	goto_if_eq VAR_TEMP_0, 97, SiltbarrowConservatory_EventScript_Stone_relics_Try_DIANCIE
	goto_if_eq VAR_TEMP_0, 98, SiltbarrowConservatory_EventScript_Stone_relics_Try_HOOPA
	goto_if_eq VAR_TEMP_0, 99, SiltbarrowConservatory_EventScript_Stone_relics_Try_VOLCANION
	goto_if_eq VAR_TEMP_0, 100, SiltbarrowConservatory_EventScript_Stone_relics_Try_MAGEARNA
	goto_if_eq VAR_TEMP_0, 101, SiltbarrowConservatory_EventScript_Stone_relics_Try_MARSHADOW
	goto_if_eq VAR_TEMP_0, 102, SiltbarrowConservatory_EventScript_Stone_relics_Try_ZERAORA
	goto_if_eq VAR_TEMP_0, 103, SiltbarrowConservatory_EventScript_Stone_relics_Try_MELTAN
	goto_if_eq VAR_TEMP_0, 104, SiltbarrowConservatory_EventScript_Stone_relics_Try_MELMETAL
	goto_if_eq VAR_TEMP_0, 105, SiltbarrowConservatory_EventScript_Stone_relics_Try_ZARUDE
	goto_if_eq VAR_TEMP_0, 106, SiltbarrowConservatory_EventScript_Stone_relics_Try_PECHARUNT
	goto SiltbarrowConservatory_EventScript_Stone_relics_Done

SiltbarrowConservatory_EventScript_Stone_relics_Try_MEW::
	setvar VAR_0x8004, SPECIES_MEW
	goto_if_set FLAG_LEG_MEW, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_MEW, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_MEW, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_CELEBI::
	setvar VAR_0x8004, SPECIES_CELEBI
	goto_if_set FLAG_LEG_CELEBI, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_CELEBI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_CELEBI, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_JIRACHI::
	setvar VAR_0x8004, SPECIES_JIRACHI
	goto_if_set FLAG_LEG_JIRACHI, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_JIRACHI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_JIRACHI, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_DEOXYS::
	setvar VAR_0x8004, SPECIES_DEOXYS
	goto_if_set FLAG_LEG_DEOXYS, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_DEOXYS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_DEOXYS, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_PHIONE::
	setvar VAR_0x8004, SPECIES_PHIONE
	goto_if_set FLAG_LEG_PHIONE, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_PHIONE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_PHIONE, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_MANAPHY::
	setvar VAR_0x8004, SPECIES_MANAPHY
	goto_if_set FLAG_LEG_MANAPHY, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_MANAPHY, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_MANAPHY, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_DARKRAI::
	setvar VAR_0x8004, SPECIES_DARKRAI
	goto_if_set FLAG_LEG_DARKRAI, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_DARKRAI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_DARKRAI, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_SHAYMIN::
	setvar VAR_0x8004, SPECIES_SHAYMIN
	goto_if_set FLAG_LEG_SHAYMIN, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_SHAYMIN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_SHAYMIN, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_ARCEUS::
	setvar VAR_0x8004, SPECIES_ARCEUS
	goto_if_set FLAG_LEG_ARCEUS, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_ARCEUS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_ARCEUS, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_VICTINI::
	setvar VAR_0x8004, SPECIES_VICTINI
	goto_if_set FLAG_LEG_VICTINI, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_VICTINI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_VICTINI, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_KELDEO::
	setvar VAR_0x8004, SPECIES_KELDEO
	goto_if_set FLAG_LEG_KELDEO, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_KELDEO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_KELDEO, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_MELOETTA::
	setvar VAR_0x8004, SPECIES_MELOETTA
	goto_if_set FLAG_LEG_MELOETTA, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_MELOETTA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_MELOETTA, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_GENESECT::
	setvar VAR_0x8004, SPECIES_GENESECT
	goto_if_set FLAG_LEG_GENESECT, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_GENESECT, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_GENESECT, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_DIANCIE::
	setvar VAR_0x8004, SPECIES_DIANCIE
	goto_if_set FLAG_LEG_DIANCIE, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_DIANCIE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_DIANCIE, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_HOOPA::
	setvar VAR_0x8004, SPECIES_HOOPA
	goto_if_set FLAG_LEG_HOOPA, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_HOOPA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_HOOPA, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_VOLCANION::
	setvar VAR_0x8004, SPECIES_VOLCANION
	goto_if_set FLAG_LEG_VOLCANION, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_VOLCANION, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_VOLCANION, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_MAGEARNA::
	setvar VAR_0x8004, SPECIES_MAGEARNA
	goto_if_set FLAG_LEG_MAGEARNA, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_MAGEARNA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_MAGEARNA, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_MARSHADOW::
	setvar VAR_0x8004, SPECIES_MARSHADOW
	goto_if_set FLAG_LEG_MARSHADOW, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_MARSHADOW, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_MARSHADOW, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_ZERAORA::
	setvar VAR_0x8004, SPECIES_ZERAORA
	goto_if_set FLAG_LEG_ZERAORA, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_ZERAORA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_ZERAORA, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_MELTAN::
	setvar VAR_0x8004, SPECIES_MELTAN
	goto_if_set FLAG_LEG_MELTAN, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_MELTAN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_MELTAN, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_MELMETAL::
	setvar VAR_0x8004, SPECIES_MELMETAL
	goto_if_set FLAG_LEG_MELMETAL, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_MELMETAL, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_MELMETAL, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_ZARUDE::
	setvar VAR_0x8004, SPECIES_ZARUDE
	goto_if_set FLAG_LEG_ZARUDE, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_ZARUDE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_ZARUDE, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Try_PECHARUNT::
	setvar VAR_0x8004, SPECIES_PECHARUNT
	goto_if_set FLAG_LEG_PECHARUNT, SiltbarrowConservatory_EventScript_Stone_relics_Gone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 8, SiltbarrowConservatory_EventScript_Stone_relics_Need_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF
	msgbox ChoosingHall_Text_Enter_PECHARUNT, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SiltbarrowConservatory_EventScript_Stone_relics_Pick
	closemessage
	warp MAP_SANCTUM_PECHARUNT, 0
	waitstate
	end

SiltbarrowConservatory_EventScript_Stone_relics_Gone::
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, TRUE, SiltbarrowConservatory_EventScript_Stone_relics_Claimed
	msgbox ChoosingHall_Text_Lost, MSGBOX_DEFAULT
	goto SiltbarrowConservatory_EventScript_Stone_relics_Pick

SiltbarrowConservatory_EventScript_Stone_relics_Claimed::
	msgbox ChoosingHall_Text_Claimed, MSGBOX_DEFAULT
	goto SiltbarrowConservatory_EventScript_Stone_relics_Pick

SiltbarrowConservatory_EventScript_Stone_relics_NeedHoF::
	msgbox ChoosingHall_Text_NeedHallOfFame, MSGBOX_DEFAULT
	goto SiltbarrowConservatory_EventScript_Stone_relics_Pick

SiltbarrowConservatory_EventScript_Stone_relics_Sealed::
	msgbox SiltbarrowConservatory_EventScript_Stone_relics_Text_Sealed, MSGBOX_DEFAULT
SiltbarrowConservatory_EventScript_Stone_relics_Done::
	release
	end

SiltbarrowConservatory_EventScript_Stone_relics_Need_8::
	msgbox ChoosingHall_Text_Need_8, MSGBOX_DEFAULT
	goto SiltbarrowConservatory_EventScript_Stone_relics_Pick

SiltbarrowConservatory_EventScript_Stone_relics_Text_Sealed:
	.string "A cold triangle of stone. It does\nnot answer you.\pSomeone who knows its story might\nknow how to wake it.$"

SiltbarrowConservatory_EventScript_Stone_relics_Text_Open:
	.string "The stone remembers the Mythic\nRelics. It hums, and a way\nopens beneath it.$"


SiltbarrowConservatory_EventScript_FieldSupply::
	finditem ITEM_POKE_BALL
	end
