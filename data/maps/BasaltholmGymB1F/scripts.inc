BasaltholmGymB1F_MapScripts::
	.byte 0

BasaltholmGymB1F_EventScript_Andrea::
	trainerbattle_single TRAINER_OST_GAIL, BasaltholmGymB1F_Text_AndreaIntro, BasaltholmGymB1F_Text_AndreaDefeat
	msgbox BasaltholmGymB1F_Text_AndreaPostBattle, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_EventScript_Crissy::
	trainerbattle_single TRAINER_OST_LESLIE, BasaltholmGymB1F_Text_CrissyIntro, BasaltholmGymB1F_Text_CrissyDefeat
	msgbox BasaltholmGymB1F_Text_CrissyPostBattle, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_EventScript_Brianna::
	trainerbattle_single TRAINER_OST_SRIVATSAN, BasaltholmGymB1F_Text_BriannaIntro, BasaltholmGymB1F_Text_BriannaDefeat
	msgbox BasaltholmGymB1F_Text_BriannaPostBattle, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_EventScript_Connie::
	trainerbattle_single TRAINER_OST_GLYNN, BasaltholmGymB1F_Text_ConnieIntro, BasaltholmGymB1F_Text_ConnieDefeat
	msgbox BasaltholmGymB1F_Text_ConniePostBattle, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_EventScript_Bridget::
	trainerbattle_single TRAINER_OST_DION, BasaltholmGymB1F_Text_BridgetIntro, BasaltholmGymB1F_Text_BridgetDefeat
	msgbox BasaltholmGymB1F_Text_BridgetPostBattle, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_EventScript_Olivia::
	trainerbattle_single TRAINER_OST_LISA, BasaltholmGymB1F_Text_OliviaIntro, BasaltholmGymB1F_Text_OliviaDefeat
	msgbox BasaltholmGymB1F_Text_OliviaPostBattle, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_EventScript_Tiffany::
	trainerbattle_single TRAINER_OST_DAREN, BasaltholmGymB1F_Text_TiffanyIntro, BasaltholmGymB1F_Text_TiffanyDefeat
	msgbox BasaltholmGymB1F_Text_TiffanyPostBattle, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_EventScript_Bethany::
	trainerbattle_single TRAINER_OST_SHARAN, BasaltholmGymB1F_Text_BethanyIntro, BasaltholmGymB1F_Text_BethanyDefeat
	msgbox BasaltholmGymB1F_Text_BethanyPostBattle, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_EventScript_Annika::
	trainerbattle_single TRAINER_OST_NAOMI, BasaltholmGymB1F_Text_AnnikaIntro, BasaltholmGymB1F_Text_AnnikaDefeat
	msgbox BasaltholmGymB1F_Text_AnnikaPostBattle, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_EventScript_Daphne::
	trainerbattle_single TRAINER_OST_ROY, BasaltholmGymB1F_Text_DaphneIntro, BasaltholmGymB1F_Text_DaphneDefeat
	msgbox BasaltholmGymB1F_Text_DaphnePostBattle, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_Text_AndreaIntro:
	.string "I'll show you the sublime techniques\n"
	.string "I learned from our LEADER JUAN!$"

BasaltholmGymB1F_Text_AndreaDefeat:
	.string "Please forgive me, JUAN…$"

BasaltholmGymB1F_Text_AndreaPostBattle:
	.string "Watch what happens if you crack all\n"
	.string "the floor tiles.$"

BasaltholmGymB1F_Text_CrissyIntro:
	.string "You came all the way here, but you won't\n"
	.string "get to see JUAN.\p"
	.string "Not if you lose to me, you won't!$"

BasaltholmGymB1F_Text_CrissyDefeat:
	.string "You're strong!\n"
	.string "I was fooled by your cute looks!$"

BasaltholmGymB1F_Text_CrissyPostBattle:
	.string "You might be good enough to avoid\n"
	.string "being wiped out in one hit by JUAN.$"

BasaltholmGymB1F_Text_DaphneIntro:
	.string "The sight of JUAN conducting\n"
	.string "a battle…\p"
	.string "The very beauty of it compelled me to\n"
	.string "become a TRAINER.$"

BasaltholmGymB1F_Text_DaphneDefeat:
	.string "You battled with more beauty than\n"
	.string "I could muster…$"

BasaltholmGymB1F_Text_DaphnePostBattle:
	.string "The grace you bring to battle is\n"
	.string "fabulous.\p"
	.string "Oh… I'm so fortunate to have found\n"
	.string "POKéMON.$"

BasaltholmGymB1F_Text_ConnieIntro:
	.string "I should teach you how harsh battles\n"
	.string "can be.$"

BasaltholmGymB1F_Text_ConnieDefeat:
	.string "Oh.\n"
	.string "You're strong.$"

BasaltholmGymB1F_Text_ConniePostBattle:
	.string "I'll tell you something good.\p"
	.string "If you want to reach JUAN, you\n"
	.string "need to walk on each floor tile once.$"

BasaltholmGymB1F_Text_BridgetIntro:
	.string "The POKéMON GYM of the highest level\n"
	.string "in the HOENN region…\p"
	.string "That's the SOOTOPOLIS GYM.$"

BasaltholmGymB1F_Text_BridgetDefeat:
	.string "What a high level you are!$"

BasaltholmGymB1F_Text_BridgetPostBattle:
	.string "Rather than being satisfied by being\n"
	.string "in a strong GYM, I imagine training in\l"
	.string "other places will make you stronger.\l"
	.string "But above all, it looks more fun.$"

BasaltholmGymB1F_Text_OliviaIntro:
	.string "I train my POKéMON together with\n"
	.string "JUAN.\p"
	.string "Don't think I'm a pushover.$"

BasaltholmGymB1F_Text_OliviaDefeat:
	.string "I was beaten…$"

BasaltholmGymB1F_Text_OliviaPostBattle:
	.string "I think you have potential.\n"
	.string "Why don't you stay and train with us?$"

BasaltholmGymB1F_Text_TiffanyIntro:
	.string "A graceful glide across the ice while\n"
	.string "crossing no lines…\p"
	.string "A TRAINER putting on that performance\n"
	.string "would be elegantly beautiful!$"

BasaltholmGymB1F_Text_TiffanyDefeat:
	.string "Well, excuse me?!$"

BasaltholmGymB1F_Text_TiffanyPostBattle:
	.string "This is really obvious, but how strong\n"
	.string "you are as a TRAINER has nothing to do\l"
	.string "with how young or old you are.$"

BasaltholmGymB1F_Text_BethanyIntro:
	.string "When I'm with my POKéMON, the time\n"
	.string "flies by before you can say, “Oops!”$"

BasaltholmGymB1F_Text_BethanyDefeat:
	.string "Oops!$"

BasaltholmGymB1F_Text_BethanyPostBattle:
	.string "I wish I could forget about lost causes\n"
	.string "before I can manage an “Oops!”$"

BasaltholmGymB1F_Text_AnnikaIntro:
	.string "I can battle with really rare POKéMON\n"
	.string "if you'd like.$"

BasaltholmGymB1F_Text_AnnikaDefeat:
	.string "Oh, there now! Did you have a good look\n"
	.string "at my POKéMON?$"

BasaltholmGymB1F_Text_AnnikaPostBattle:
	.string "I came to this GYM because JUAN\n"
	.string "praised me for my darling POKéMON.\p"
	.string "Oh, if only I'd met JUAN years ago\n"
	.string "when I was younger…$"

BasaltholmGymB1F_Text_BriannaIntro:
	.string "Giggle…\n"
	.string "Your grim look is so charming.$"

BasaltholmGymB1F_Text_BriannaDefeat:
	.string "Oh, dear.\n"
	.string "I went much too easy on you.$"

BasaltholmGymB1F_Text_BriannaPostBattle:
	.string "You couldn't lay a finger on JUAN,\n"
	.string "I'm sure. Giggle…$"


BasaltholmGymB1F_EventScript_GAIL::
	trainerbattle_single TRAINER_OST_GAIL, BasaltholmGymB1F_Text_GAILIntro, BasaltholmGymB1F_Text_GAILDefeat
	msgbox BasaltholmGymB1F_Text_GAILPost, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_Text_GAILIntro:
	.string "SHERRI's floor is half the fight.\nI'm the other half.$"

BasaltholmGymB1F_Text_GAILDefeat:
	.string "Fair enough.$"

BasaltholmGymB1F_Text_GAILPost:
	.string "Water and Ice. Plan for both.$"

BasaltholmGymB1F_EventScript_GLYNN::
	trainerbattle_single TRAINER_OST_GLYNN, BasaltholmGymB1F_Text_GLYNNIntro, BasaltholmGymB1F_Text_GLYNNDefeat
	msgbox BasaltholmGymB1F_Text_GLYNNPost, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_Text_GLYNNIntro:
	.string "SHERRI's floor is half the fight.\nI'm the other half.$"

BasaltholmGymB1F_Text_GLYNNDefeat:
	.string "Fair enough.$"

BasaltholmGymB1F_Text_GLYNNPost:
	.string "Water and Ice. Plan for both.$"

BasaltholmGymB1F_EventScript_SRIVATSAN::
	trainerbattle_single TRAINER_OST_SRIVATSAN, BasaltholmGymB1F_Text_SRIVATSANIntro, BasaltholmGymB1F_Text_SRIVATSANDefeat
	msgbox BasaltholmGymB1F_Text_SRIVATSANPost, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_Text_SRIVATSANIntro:
	.string "SHERRI's floor is half the fight.\nI'm the other half.$"

BasaltholmGymB1F_Text_SRIVATSANDefeat:
	.string "Fair enough.$"

BasaltholmGymB1F_Text_SRIVATSANPost:
	.string "Water and Ice. Plan for both.$"

BasaltholmGymB1F_EventScript_DION::
	trainerbattle_single TRAINER_OST_DION, BasaltholmGymB1F_Text_DIONIntro, BasaltholmGymB1F_Text_DIONDefeat
	msgbox BasaltholmGymB1F_Text_DIONPost, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_Text_DIONIntro:
	.string "SHERRI's floor is half the fight.\nI'm the other half.$"

BasaltholmGymB1F_Text_DIONDefeat:
	.string "Fair enough.$"

BasaltholmGymB1F_Text_DIONPost:
	.string "Water and Ice. Plan for both.$"

BasaltholmGymB1F_EventScript_DAREN::
	trainerbattle_single TRAINER_OST_DAREN, BasaltholmGymB1F_Text_DARENIntro, BasaltholmGymB1F_Text_DARENDefeat
	msgbox BasaltholmGymB1F_Text_DARENPost, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_Text_DARENIntro:
	.string "SHERRI's floor is half the fight.\nI'm the other half.$"

BasaltholmGymB1F_Text_DARENDefeat:
	.string "Fair enough.$"

BasaltholmGymB1F_Text_DARENPost:
	.string "Water and Ice. Plan for both.$"

BasaltholmGymB1F_EventScript_SHARAN::
	trainerbattle_single TRAINER_OST_SHARAN, BasaltholmGymB1F_Text_SHARANIntro, BasaltholmGymB1F_Text_SHARANDefeat
	msgbox BasaltholmGymB1F_Text_SHARANPost, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_Text_SHARANIntro:
	.string "SHERRI's floor is half the fight.\nI'm the other half.$"

BasaltholmGymB1F_Text_SHARANDefeat:
	.string "Fair enough.$"

BasaltholmGymB1F_Text_SHARANPost:
	.string "Water and Ice. Plan for both.$"

BasaltholmGymB1F_EventScript_LESLIE::
	trainerbattle_single TRAINER_OST_LESLIE, BasaltholmGymB1F_Text_LESLIEIntro, BasaltholmGymB1F_Text_LESLIEDefeat
	msgbox BasaltholmGymB1F_Text_LESLIEPost, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_Text_LESLIEIntro:
	.string "SHERRI's floor is half the fight.\nI'm the other half.$"

BasaltholmGymB1F_Text_LESLIEDefeat:
	.string "Fair enough.$"

BasaltholmGymB1F_Text_LESLIEPost:
	.string "Water and Ice. Plan for both.$"

BasaltholmGymB1F_EventScript_LISA::
	trainerbattle_single TRAINER_OST_LISA, BasaltholmGymB1F_Text_LISAIntro, BasaltholmGymB1F_Text_LISADefeat
	msgbox BasaltholmGymB1F_Text_LISAPost, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_Text_LISAIntro:
	.string "SHERRI's floor is half the fight.\nI'm the other half.$"

BasaltholmGymB1F_Text_LISADefeat:
	.string "Fair enough.$"

BasaltholmGymB1F_Text_LISAPost:
	.string "Water and Ice. Plan for both.$"

BasaltholmGymB1F_EventScript_ROY::
	trainerbattle_single TRAINER_OST_ROY, BasaltholmGymB1F_Text_ROYIntro, BasaltholmGymB1F_Text_ROYDefeat
	msgbox BasaltholmGymB1F_Text_ROYPost, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_Text_ROYIntro:
	.string "SHERRI's floor is half the fight.\nI'm the other half.$"

BasaltholmGymB1F_Text_ROYDefeat:
	.string "Fair enough.$"

BasaltholmGymB1F_Text_ROYPost:
	.string "Water and Ice. Plan for both.$"

BasaltholmGymB1F_EventScript_NAOMI::
	trainerbattle_single TRAINER_OST_NAOMI, BasaltholmGymB1F_Text_NAOMIIntro, BasaltholmGymB1F_Text_NAOMIDefeat
	msgbox BasaltholmGymB1F_Text_NAOMIPost, MSGBOX_AUTOCLOSE
	end

BasaltholmGymB1F_Text_NAOMIIntro:
	.string "SHERRI's floor is half the fight.\nI'm the other half.$"

BasaltholmGymB1F_Text_NAOMIDefeat:
	.string "Fair enough.$"

BasaltholmGymB1F_Text_NAOMIPost:
	.string "Water and Ice. Plan for both.$"

