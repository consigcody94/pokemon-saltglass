RiftDescent_MapScripts::
	.byte 0

RiftDescent_EventScript_Sedat::
	trainerbattle_single TRAINER_OST_SEDAT, RiftDescent_EventScript_SedatIntro, RiftDescent_EventScript_SedatDefeat
	msgbox RiftDescent_EventScript_SedatPost, MSGBOX_AUTOCLOSE
	end

RiftDescent_EventScript_SedatIntro:
	.string "SEDAT: Trust crews only past the\nlift. Turn around.$"

RiftDescent_EventScript_SedatDefeat:
	.string "The director won't like this.$"

RiftDescent_EventScript_SedatPost:
	.string "The core's past safe limits. If you\nvent it wrong, the grid goes dark.$"

RiftDescent_EventScript_Orville::
	trainerbattle_single TRAINER_OST_ORVILLE, RiftDescent_EventScript_OrvilleIntro, RiftDescent_EventScript_OrvilleDefeat
	msgbox RiftDescent_EventScript_OrvillePost, MSGBOX_AUTOCLOSE
	end

RiftDescent_EventScript_OrvilleIntro:
	.string "ORVILLE: Trust crews only past the\nlift. Turn around.$"

RiftDescent_EventScript_OrvilleDefeat:
	.string "The director won't like this.$"

RiftDescent_EventScript_OrvillePost:
	.string "The core's past safe limits. If you\nvent it wrong, the grid goes dark.$"

RiftDescent_EventScript_Tricia::
	trainerbattle_single TRAINER_OST_TRICIA, RiftDescent_EventScript_TriciaIntro, RiftDescent_EventScript_TriciaDefeat
	msgbox RiftDescent_EventScript_TriciaPost, MSGBOX_AUTOCLOSE
	end

RiftDescent_EventScript_TriciaIntro:
	.string "TRICIA: Trust crews only past the\nlift. Turn around.$"

RiftDescent_EventScript_TriciaDefeat:
	.string "The director won't like this.$"

RiftDescent_EventScript_TriciaPost:
	.string "The core's past safe limits. If you\nvent it wrong, the grid goes dark.$"

RiftDescent_EventScript_Celeste::
	trainerbattle_single TRAINER_OST_CELESTE, RiftDescent_EventScript_CelesteIntro, RiftDescent_EventScript_CelesteDefeat
	msgbox RiftDescent_EventScript_CelestePost, MSGBOX_AUTOCLOSE
	end

RiftDescent_EventScript_CelesteIntro:
	.string "CELESTE: Trust crews only past the\nlift. Turn around.$"

RiftDescent_EventScript_CelesteDefeat:
	.string "The director won't like this.$"

RiftDescent_EventScript_CelestePost:
	.string "The core's past safe limits. If you\nvent it wrong, the grid goes dark.$"


RiftDescent_EventScript_FieldSupply::
	finditem ITEM_MAX_POTION
	end
