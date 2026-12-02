@ Saltglass: shared scripts that used to live in pruned vanilla maps (Center nurse, Mart clerk).
@ Kept under their old labels because the Center and Mart templates' objects point at them.

OldaleTown_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_OLDALE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

@ Osterra Marts: stock grows with the badge count.
OldaleTown_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_ge VAR_RESULT, 6, Osterra_Mart_Tier4
	goto_if_ge VAR_RESULT, 4, Osterra_Mart_Tier3
	goto_if_ge VAR_RESULT, 2, Osterra_Mart_Tier2
	pokemart Osterra_Mart_Stock1
	goto Osterra_Mart_Done
Osterra_Mart_Tier2::
	pokemart Osterra_Mart_Stock2
	goto Osterra_Mart_Done
Osterra_Mart_Tier3::
	pokemart Osterra_Mart_Stock3
	goto Osterra_Mart_Done
Osterra_Mart_Tier4::
	pokemart Osterra_Mart_Stock4
Osterra_Mart_Done::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Osterra_Mart_Stock1:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	pokemartlistend

	.align 2
Osterra_Mart_Stock2:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	pokemartlistend

	.align 2
Osterra_Mart_Stock3:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_SUPER_REPEL
	pokemartlistend

	.align 2
Osterra_Mart_Stock4:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_MAX_REPEL
	pokemartlistend

	.include "data/saltglass_pruned_labels.inc"
