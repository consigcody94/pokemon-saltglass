BasaltholmYachtCabins_MapScripts::
	.byte 0

BasaltholmYachtCabins_EventScript_Margaret::
	trainerbattle_single TRAINER_OST_MARGARET, BasaltholmYachtCabins_EventScript_MargaretIntro, BasaltholmYachtCabins_EventScript_MargaretDefeat
	msgbox BasaltholmYachtCabins_EventScript_MargaretPost, MSGBOX_AUTOCLOSE
	end

BasaltholmYachtCabins_EventScript_MargaretIntro:
	.string "MARGARET: A private cabin is private.\nI'll make an exception for a duel.$"

BasaltholmYachtCabins_EventScript_MargaretDefeat:
	.string "How rude. How thrilling.$"

BasaltholmYachtCabins_EventScript_MargaretPost:
	.string "I'll be telling everyone about this\nat brunch.$"

BasaltholmYachtCabins_EventScript_Nigel::
	trainerbattle_single TRAINER_OST_NIGEL, BasaltholmYachtCabins_EventScript_NigelIntro, BasaltholmYachtCabins_EventScript_NigelDefeat
	msgbox BasaltholmYachtCabins_EventScript_NigelPost, MSGBOX_AUTOCLOSE
	end

BasaltholmYachtCabins_EventScript_NigelIntro:
	.string "NIGEL: I collect rare things. You'd\nbe the first rare trainer.$"

BasaltholmYachtCabins_EventScript_NigelDefeat:
	.string "...Not for sale, I see.$"

BasaltholmYachtCabins_EventScript_NigelPost:
	.string "Eight badges would make you priceless.$"

BasaltholmYachtCabins_EventScript_Evelyn::
	trainerbattle_single TRAINER_OST_EVELYN, BasaltholmYachtCabins_EventScript_EvelynIntro, BasaltholmYachtCabins_EventScript_EvelynDefeat
	msgbox BasaltholmYachtCabins_EventScript_EvelynPost, MSGBOX_AUTOCLOSE
	end

BasaltholmYachtCabins_EventScript_EvelynIntro:
	.string "EVELYN: The VIP suite is for winners.\nLet's find out which one of us that is.$"

BasaltholmYachtCabins_EventScript_EvelynDefeat:
	.string "Then the suite is yours. For now.$"

BasaltholmYachtCabins_EventScript_EvelynPost:
	.string "Champions drink here. One day,\nmaybe you.$"

