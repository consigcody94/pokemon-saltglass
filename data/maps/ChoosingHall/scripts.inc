ChoosingHall_MapScripts::
	.byte 0

ChoosingHall_EventScript_Registry::
	lock
	faceplayer
	msgbox ChoosingHall_Text_RegistryIntro, MSGBOX_DEFAULT
ChoosingHall_EventScript_PickGroup::
	dynmultipush ChoosingHall_GroupName_cranes, 0
	dynmultipush ChoosingHall_GroupName_beasts, 1
	dynmultipush ChoosingHall_GroupName_tide, 2
	dynmultipush ChoosingHall_GroupName_sky, 3
	dynmultipush ChoosingHall_GroupName_origin, 4
	dynmultipush ChoosingHall_GroupName_plates, 5
	dynmultipush ChoosingHall_GroupName_dream, 6
	dynmultipush ChoosingHall_GroupName_lakes, 7
	dynmultipush ChoosingHall_GroupName_time, 8
	dynmultipush ChoosingHall_GroupName_door, 9
	dynmultipush ChoosingHall_GroupName_furnace, 10
	dynmultipush ChoosingHall_GroupName_moon, 11
	dynmultipush ChoosingHall_GroupName_swords, 12
	dynmultipush ChoosingHall_GroupName_forces, 13
	dynmultipush ChoosingHall_GroupName_truth, 14
	dynmultipush ChoosingHall_GroupName_life, 15
	dynmultipush ChoosingHall_GroupName_tapus, 16
	dynmultipush ChoosingHall_GroupName_sunmoon, 17
	dynmultipush ChoosingHall_GroupName_nullproj, 18
	dynmultipush ChoosingHall_GroupName_beasts_ub, 19
	dynmultipush ChoosingHall_GroupName_heroes, 20
	dynmultipush ChoosingHall_GroupName_ruin, 21
	dynmultipush ChoosingHall_GroupName_paradox, 22
	dynmultipush ChoosingHall_GroupName_treasures, 23
	dynmultipush ChoosingHall_GroupName_terapagos, 24
	dynmultipush ChoosingHall_GroupName_paradox_ancient, 25
	dynmultipush ChoosingHall_GroupName_relics, 26
	dynmultistack 0, 0, FALSE, 8, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, ChoosingHall_EventScript_RegistryDone
	copyvar VAR_TEMP_1, VAR_RESULT
	goto_if_eq VAR_TEMP_1, 0, ChoosingHall_EventScript_Group_cranes
	goto_if_eq VAR_TEMP_1, 1, ChoosingHall_EventScript_Group_beasts
	goto_if_eq VAR_TEMP_1, 2, ChoosingHall_EventScript_Group_tide
	goto_if_eq VAR_TEMP_1, 3, ChoosingHall_EventScript_Group_sky
	goto_if_eq VAR_TEMP_1, 4, ChoosingHall_EventScript_Group_origin
	goto_if_eq VAR_TEMP_1, 5, ChoosingHall_EventScript_Group_plates
	goto_if_eq VAR_TEMP_1, 6, ChoosingHall_EventScript_Group_dream
	goto_if_eq VAR_TEMP_1, 7, ChoosingHall_EventScript_Group_lakes
	goto_if_eq VAR_TEMP_1, 8, ChoosingHall_EventScript_Group_time
	goto_if_eq VAR_TEMP_1, 9, ChoosingHall_EventScript_Group_door
	goto_if_eq VAR_TEMP_1, 10, ChoosingHall_EventScript_Group_furnace
	goto_if_eq VAR_TEMP_1, 11, ChoosingHall_EventScript_Group_moon
	goto_if_eq VAR_TEMP_1, 12, ChoosingHall_EventScript_Group_swords
	goto_if_eq VAR_TEMP_1, 13, ChoosingHall_EventScript_Group_forces
	goto_if_eq VAR_TEMP_1, 14, ChoosingHall_EventScript_Group_truth
	goto_if_eq VAR_TEMP_1, 15, ChoosingHall_EventScript_Group_life
	goto_if_eq VAR_TEMP_1, 16, ChoosingHall_EventScript_Group_tapus
	goto_if_eq VAR_TEMP_1, 17, ChoosingHall_EventScript_Group_sunmoon
	goto_if_eq VAR_TEMP_1, 18, ChoosingHall_EventScript_Group_nullproj
	goto_if_eq VAR_TEMP_1, 19, ChoosingHall_EventScript_Group_beasts_ub
	goto_if_eq VAR_TEMP_1, 20, ChoosingHall_EventScript_Group_heroes
	goto_if_eq VAR_TEMP_1, 21, ChoosingHall_EventScript_Group_ruin
	goto_if_eq VAR_TEMP_1, 22, ChoosingHall_EventScript_Group_paradox
	goto_if_eq VAR_TEMP_1, 23, ChoosingHall_EventScript_Group_treasures
	goto_if_eq VAR_TEMP_1, 24, ChoosingHall_EventScript_Group_terapagos
	goto_if_eq VAR_TEMP_1, 25, ChoosingHall_EventScript_Group_paradox_ancient
	goto_if_eq VAR_TEMP_1, 26, ChoosingHall_EventScript_Group_relics
	goto ChoosingHall_EventScript_RegistryDone

ChoosingHall_EventScript_Group_cranes::
	msgbox ChoosingHall_GroupLore_cranes, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_cranes, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_cranes:
	.string "The way to them is not on any\nmap. An old sailor on the\nTALCLOCK quay has watched the\psteam birds for fifty years.$"

ChoosingHall_EventScript_Group_beasts::
	msgbox ChoosingHall_GroupLore_beasts, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_beasts, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_beasts:
	.string "The way to them is not on any\nmap. A slag miner in\nCOBALTREACH swears he saw\pthree beasts run the fault at\nnight.$"

ChoosingHall_EventScript_Group_tide::
	msgbox ChoosingHall_GroupLore_tide, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_tide, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_tide:
	.string "The way to them is not on any\nmap. The Order in DROSSMOUTH\nteaches the story of sea and\pstone. Ask an acolyte.$"

ChoosingHall_EventScript_Group_sky::
	msgbox ChoosingHall_GroupLore_sky, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_sky, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_sky:
	.string "The way to them is not on any\nmap. The GYPSUMWICK lampkeeper\nhas logged two shapes that\pnever land.$"

ChoosingHall_EventScript_Group_origin::
	msgbox ChoosingHall_GroupLore_origin, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_origin, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_origin:
	.string "The way to them is not on any\nmap. An orderly in the\nMARLMILLS ward treats a\pscientist's nightmares about\nAnnex 9.$"

ChoosingHall_EventScript_Group_plates::
	msgbox ChoosingHall_GroupLore_plates, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_plates, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_plates:
	.string "The way to them is not on any\nmap. A scholar in GALENABARROW\nhas been reading braille\ptablets from the bore crews.$"

ChoosingHall_EventScript_Group_dream::
	msgbox ChoosingHall_GroupLore_dream, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_dream, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_dream:
	.string "The way to them is not on any\nmap. A smelter hand in\nMARLMILLS calls the two glints\pin the heat his luck.$"

ChoosingHall_EventScript_Group_lakes::
	msgbox ChoosingHall_GroupLore_lakes, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_lakes, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_lakes:
	.string "The way to them is not on any\nmap. The oldest woman in\nGALENABARROW still remembers\pthe three pits.$"

ChoosingHall_EventScript_Group_time::
	msgbox ChoosingHall_GroupLore_time, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_time, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_time:
	.string "The way to them is not on any\nmap. The PYRITEHOLLOW\narchivist knows why the\pBore-Locks keep time.$"

ChoosingHall_EventScript_Group_door::
	msgbox ChoosingHall_GroupLore_door, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_door, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_door:
	.string "The way to them is not on any\nmap. A shrine keeper in\nSEDGEFELL guarded something\pthe Order of the One Door\nwanted. Ask her what happened.$"

ChoosingHall_EventScript_Group_furnace::
	msgbox ChoosingHall_GroupLore_furnace, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_furnace, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_furnace:
	.string "The way to them is not on any\nmap. The bore foreman in\nLOAMCUT knows what the Trust\phas been tapping.$"

ChoosingHall_EventScript_Group_moon::
	msgbox ChoosingHall_GroupLore_moon, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_moon, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_moon:
	.string "The way to them is not on any\nmap. The night watchman in\nCOBALTREACH leaves salt out\pfor someone.$"

ChoosingHall_EventScript_Group_swords::
	msgbox ChoosingHall_GroupLore_swords, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_swords, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_swords:
	.string "The way to them is not on any\nmap. A union steward in\nSEDGELANDING still keeps the\pold Peatfire oath.$"

ChoosingHall_EventScript_Group_forces::
	msgbox ChoosingHall_GroupLore_forces, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_forces, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_forces:
	.string "The way to them is not on any\nmap. The forecaster in\nMARLMILLS keeps a log of\pstorms that make no sense.$"

ChoosingHall_EventScript_Group_truth::
	msgbox ChoosingHall_GroupLore_truth, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_truth, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_truth:
	.string "The way to them is not on any\nmap. The magistrate's aide in\nPYRITEHOLLOW has read the old\psplit-crust records.$"

ChoosingHall_EventScript_Group_life::
	msgbox ChoosingHall_GroupLore_life, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_life, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_life:
	.string "The way to them is not on any\nmap. The SEDGEFELL midwife\nsays the antlered one came the\pnight the town nearly died.$"

ChoosingHall_EventScript_Group_tapus::
	msgbox ChoosingHall_GroupLore_tapus, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_tapus, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_tapus:
	.string "The way to them is not on any\nmap. Ask the net mender in\nBASALTHOLM about the four\pvents.$"

ChoosingHall_EventScript_Group_sunmoon::
	msgbox ChoosingHall_GroupLore_sunmoon, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_sunmoon, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_sunmoon:
	.string "The way to them is not on any\nmap. A stargazer in SEDGEFELL\nsaw a star fall and not burn\pout.$"

ChoosingHall_EventScript_Group_nullproj::
	msgbox ChoosingHall_GroupLore_nullproj, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_nullproj, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_nullproj:
	.string "The way to them is not on any\nmap. A TALCLOCK dockhand\nunloaded a crate the Trust\pnever signed for.$"

ChoosingHall_EventScript_Group_beasts_ub::
	msgbox ChoosingHall_GroupLore_beasts_ub, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_beasts_ub, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_beasts_ub:
	.string "The way to them is not on any\nmap. A guest on the BASALTHOLM\nyacht claims she has seen\pcreatures from beyond the sky.$"

ChoosingHall_EventScript_Group_heroes::
	msgbox ChoosingHall_GroupLore_heroes, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_heroes, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_heroes:
	.string "The way to them is not on any\nmap. The shop steward in\nMARLMILLS knows who held the\pline in the old strikes.$"

ChoosingHall_EventScript_Group_ruin::
	msgbox ChoosingHall_GroupLore_ruin, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_ruin, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_ruin:
	.string "The way to them is not on any\nmap. The elder of GYPSUMWICK\nburied something he will only\pdescribe to strong trainers.$"

ChoosingHall_EventScript_Group_paradox::
	msgbox ChoosingHall_GroupLore_paradox, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_paradox, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_paradox:
	.string "The way to them is not on any\nmap. An old surveyor in\nSILTBARROW once lost a day in\pthe seam.$"

ChoosingHall_EventScript_Group_treasures::
	msgbox ChoosingHall_GroupLore_treasures, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_treasures, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_treasures:
	.string "The way to them is not on any\nmap. A widow in BASALTHOLM\nstill talks about the canal\pthieves.$"

ChoosingHall_EventScript_Group_terapagos::
	msgbox ChoosingHall_GroupLore_terapagos, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_terapagos, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_terapagos:
	.string "The way to them is not on any\nmap. A woman who left the\nOrder now lives quietly in\pPYRITEHOLLOW.$"

ChoosingHall_EventScript_Group_paradox_ancient::
	msgbox ChoosingHall_GroupLore_paradox_ancient, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_paradox_ancient, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_paradox_ancient:
	.string "The way to them is not on any\nmap. A LOAMCUT quarryman has\nscars from something that\pshould be extinct.$"

ChoosingHall_EventScript_Group_relics::
	msgbox ChoosingHall_GroupLore_relics, MSGBOX_DEFAULT
	msgbox ChoosingHall_Hint_relics, MSGBOX_DEFAULT
	goto ChoosingHall_EventScript_PickGroup

ChoosingHall_Hint_relics:
	.string "The way to them is not on any\nmap. Champions should ask\nPROF. BYRON's assistant in\pSILTBARROW what changed.$"

ChoosingHall_EventScript_RegistryDone::
	release
	end

ChoosingHall_EventScript_Archivist::
	lock
	faceplayer
	msgbox ChoosingHall_Text_ArchivistIntro, MSGBOX_DEFAULT
	setvar VAR_TEMP_2, 0
	call_if_set FLAG_LEG_ARTICUNO, ChoosingHall_EventScript_Check_ARTICUNO
	call_if_set FLAG_LEG_ZAPDOS, ChoosingHall_EventScript_Check_ZAPDOS
	call_if_set FLAG_LEG_MOLTRES, ChoosingHall_EventScript_Check_MOLTRES
	call_if_set FLAG_LEG_RAIKOU, ChoosingHall_EventScript_Check_RAIKOU
	call_if_set FLAG_LEG_ENTEI, ChoosingHall_EventScript_Check_ENTEI
	call_if_set FLAG_LEG_SUICUNE, ChoosingHall_EventScript_Check_SUICUNE
	call_if_set FLAG_LEG_LUGIA, ChoosingHall_EventScript_Check_LUGIA
	call_if_set FLAG_LEG_HO_OH, ChoosingHall_EventScript_Check_HO_OH
	call_if_set FLAG_LEG_MEWTWO, ChoosingHall_EventScript_Check_MEWTWO
	call_if_set FLAG_LEG_REGIROCK, ChoosingHall_EventScript_Check_REGIROCK
	call_if_set FLAG_LEG_REGICE, ChoosingHall_EventScript_Check_REGICE
	call_if_set FLAG_LEG_REGISTEEL, ChoosingHall_EventScript_Check_REGISTEEL
	call_if_set FLAG_LEG_REGIELEKI, ChoosingHall_EventScript_Check_REGIELEKI
	call_if_set FLAG_LEG_REGIDRAGO, ChoosingHall_EventScript_Check_REGIDRAGO
	call_if_set FLAG_LEG_REGIGIGAS, ChoosingHall_EventScript_Check_REGIGIGAS
	call_if_set FLAG_LEG_LATIAS, ChoosingHall_EventScript_Check_LATIAS
	call_if_set FLAG_LEG_LATIOS, ChoosingHall_EventScript_Check_LATIOS
	call_if_set FLAG_LEG_KYOGRE, ChoosingHall_EventScript_Check_KYOGRE
	call_if_set FLAG_LEG_GROUDON, ChoosingHall_EventScript_Check_GROUDON
	call_if_set FLAG_LEG_RAYQUAZA, ChoosingHall_EventScript_Check_RAYQUAZA
	call_if_set FLAG_LEG_UXIE, ChoosingHall_EventScript_Check_UXIE
	call_if_set FLAG_LEG_MESPRIT, ChoosingHall_EventScript_Check_MESPRIT
	call_if_set FLAG_LEG_AZELF, ChoosingHall_EventScript_Check_AZELF
	call_if_set FLAG_LEG_DIALGA, ChoosingHall_EventScript_Check_DIALGA
	call_if_set FLAG_LEG_PALKIA, ChoosingHall_EventScript_Check_PALKIA
	call_if_set FLAG_LEG_GIRATINA, ChoosingHall_EventScript_Check_GIRATINA
	call_if_set FLAG_LEG_HEATRAN, ChoosingHall_EventScript_Check_HEATRAN
	call_if_set FLAG_LEG_CRESSELIA, ChoosingHall_EventScript_Check_CRESSELIA
	call_if_set FLAG_LEG_COBALION, ChoosingHall_EventScript_Check_COBALION
	call_if_set FLAG_LEG_TERRAKION, ChoosingHall_EventScript_Check_TERRAKION
	call_if_set FLAG_LEG_VIRIZION, ChoosingHall_EventScript_Check_VIRIZION
	call_if_set FLAG_LEG_TORNADUS, ChoosingHall_EventScript_Check_TORNADUS
	call_if_set FLAG_LEG_THUNDURUS, ChoosingHall_EventScript_Check_THUNDURUS
	call_if_set FLAG_LEG_LANDORUS, ChoosingHall_EventScript_Check_LANDORUS
	call_if_set FLAG_LEG_RESHIRAM, ChoosingHall_EventScript_Check_RESHIRAM
	call_if_set FLAG_LEG_ZEKROM, ChoosingHall_EventScript_Check_ZEKROM
	call_if_set FLAG_LEG_KYUREM, ChoosingHall_EventScript_Check_KYUREM
	call_if_set FLAG_LEG_XERNEAS, ChoosingHall_EventScript_Check_XERNEAS
	call_if_set FLAG_LEG_YVELTAL, ChoosingHall_EventScript_Check_YVELTAL
	call_if_set FLAG_LEG_ZYGARDE, ChoosingHall_EventScript_Check_ZYGARDE
	call_if_set FLAG_LEG_TAPU_KOKO, ChoosingHall_EventScript_Check_TAPU_KOKO
	call_if_set FLAG_LEG_TAPU_LELE, ChoosingHall_EventScript_Check_TAPU_LELE
	call_if_set FLAG_LEG_TAPU_BULU, ChoosingHall_EventScript_Check_TAPU_BULU
	call_if_set FLAG_LEG_TAPU_FINI, ChoosingHall_EventScript_Check_TAPU_FINI
	call_if_set FLAG_LEG_COSMOG, ChoosingHall_EventScript_Check_COSMOG
	call_if_set FLAG_LEG_SOLGALEO, ChoosingHall_EventScript_Check_SOLGALEO
	call_if_set FLAG_LEG_LUNALA, ChoosingHall_EventScript_Check_LUNALA
	call_if_set FLAG_LEG_NECROZMA, ChoosingHall_EventScript_Check_NECROZMA
	call_if_set FLAG_LEG_TYPE_NULL, ChoosingHall_EventScript_Check_TYPE_NULL
	call_if_set FLAG_LEG_NIHILEGO, ChoosingHall_EventScript_Check_NIHILEGO
	call_if_set FLAG_LEG_BUZZWOLE, ChoosingHall_EventScript_Check_BUZZWOLE
	call_if_set FLAG_LEG_PHEROMOSA, ChoosingHall_EventScript_Check_PHEROMOSA
	call_if_set FLAG_LEG_XURKITREE, ChoosingHall_EventScript_Check_XURKITREE
	call_if_set FLAG_LEG_CELESTEELA, ChoosingHall_EventScript_Check_CELESTEELA
	call_if_set FLAG_LEG_KARTANA, ChoosingHall_EventScript_Check_KARTANA
	call_if_set FLAG_LEG_GUZZLORD, ChoosingHall_EventScript_Check_GUZZLORD
	call_if_set FLAG_LEG_POIPOLE, ChoosingHall_EventScript_Check_POIPOLE
	call_if_set FLAG_LEG_STAKATAKA, ChoosingHall_EventScript_Check_STAKATAKA
	call_if_set FLAG_LEG_BLACEPHALON, ChoosingHall_EventScript_Check_BLACEPHALON
	call_if_set FLAG_LEG_KUBFU, ChoosingHall_EventScript_Check_KUBFU
	call_if_set FLAG_LEG_ZACIAN, ChoosingHall_EventScript_Check_ZACIAN
	call_if_set FLAG_LEG_ZAMAZENTA, ChoosingHall_EventScript_Check_ZAMAZENTA
	call_if_set FLAG_LEG_ETERNATUS, ChoosingHall_EventScript_Check_ETERNATUS
	call_if_set FLAG_LEG_GLASTRIER, ChoosingHall_EventScript_Check_GLASTRIER
	call_if_set FLAG_LEG_SPECTRIER, ChoosingHall_EventScript_Check_SPECTRIER
	call_if_set FLAG_LEG_CALYREX, ChoosingHall_EventScript_Check_CALYREX
	call_if_set FLAG_LEG_ENAMORUS, ChoosingHall_EventScript_Check_ENAMORUS
	call_if_set FLAG_LEG_WO_CHIEN, ChoosingHall_EventScript_Check_WO_CHIEN
	call_if_set FLAG_LEG_CHIEN_PAO, ChoosingHall_EventScript_Check_CHIEN_PAO
	call_if_set FLAG_LEG_TING_LU, ChoosingHall_EventScript_Check_TING_LU
	call_if_set FLAG_LEG_CHI_YU, ChoosingHall_EventScript_Check_CHI_YU
	call_if_set FLAG_LEG_KORAIDON, ChoosingHall_EventScript_Check_KORAIDON
	call_if_set FLAG_LEG_MIRAIDON, ChoosingHall_EventScript_Check_MIRAIDON
	call_if_set FLAG_LEG_OKIDOGI, ChoosingHall_EventScript_Check_OKIDOGI
	call_if_set FLAG_LEG_MUNKIDORI, ChoosingHall_EventScript_Check_MUNKIDORI
	call_if_set FLAG_LEG_FEZANDIPITI, ChoosingHall_EventScript_Check_FEZANDIPITI
	call_if_set FLAG_LEG_OGERPON, ChoosingHall_EventScript_Check_OGERPON
	call_if_set FLAG_LEG_TERAPAGOS, ChoosingHall_EventScript_Check_TERAPAGOS
	call_if_set FLAG_LEG_WALKING_WAKE, ChoosingHall_EventScript_Check_WALKING_WAKE
	call_if_set FLAG_LEG_IRON_LEAVES, ChoosingHall_EventScript_Check_IRON_LEAVES
	call_if_set FLAG_LEG_GOUGING_FIRE, ChoosingHall_EventScript_Check_GOUGING_FIRE
	call_if_set FLAG_LEG_RAGING_BOLT, ChoosingHall_EventScript_Check_RAGING_BOLT
	call_if_set FLAG_LEG_IRON_BOULDER, ChoosingHall_EventScript_Check_IRON_BOULDER
	call_if_set FLAG_LEG_IRON_CROWN, ChoosingHall_EventScript_Check_IRON_CROWN
	call_if_set FLAG_LEG_MEW, ChoosingHall_EventScript_Check_MEW
	call_if_set FLAG_LEG_CELEBI, ChoosingHall_EventScript_Check_CELEBI
	call_if_set FLAG_LEG_JIRACHI, ChoosingHall_EventScript_Check_JIRACHI
	call_if_set FLAG_LEG_DEOXYS, ChoosingHall_EventScript_Check_DEOXYS
	call_if_set FLAG_LEG_PHIONE, ChoosingHall_EventScript_Check_PHIONE
	call_if_set FLAG_LEG_MANAPHY, ChoosingHall_EventScript_Check_MANAPHY
	call_if_set FLAG_LEG_DARKRAI, ChoosingHall_EventScript_Check_DARKRAI
	call_if_set FLAG_LEG_SHAYMIN, ChoosingHall_EventScript_Check_SHAYMIN
	call_if_set FLAG_LEG_ARCEUS, ChoosingHall_EventScript_Check_ARCEUS
	call_if_set FLAG_LEG_VICTINI, ChoosingHall_EventScript_Check_VICTINI
	call_if_set FLAG_LEG_KELDEO, ChoosingHall_EventScript_Check_KELDEO
	call_if_set FLAG_LEG_MELOETTA, ChoosingHall_EventScript_Check_MELOETTA
	call_if_set FLAG_LEG_GENESECT, ChoosingHall_EventScript_Check_GENESECT
	call_if_set FLAG_LEG_DIANCIE, ChoosingHall_EventScript_Check_DIANCIE
	call_if_set FLAG_LEG_HOOPA, ChoosingHall_EventScript_Check_HOOPA
	call_if_set FLAG_LEG_VOLCANION, ChoosingHall_EventScript_Check_VOLCANION
	call_if_set FLAG_LEG_MAGEARNA, ChoosingHall_EventScript_Check_MAGEARNA
	call_if_set FLAG_LEG_MARSHADOW, ChoosingHall_EventScript_Check_MARSHADOW
	call_if_set FLAG_LEG_ZERAORA, ChoosingHall_EventScript_Check_ZERAORA
	call_if_set FLAG_LEG_MELTAN, ChoosingHall_EventScript_Check_MELTAN
	call_if_set FLAG_LEG_MELMETAL, ChoosingHall_EventScript_Check_MELMETAL
	call_if_set FLAG_LEG_ZARUDE, ChoosingHall_EventScript_Check_ZARUDE
	call_if_set FLAG_LEG_PECHARUNT, ChoosingHall_EventScript_Check_PECHARUNT
	goto_if_eq VAR_TEMP_2, 0, ChoosingHall_EventScript_ArchivistNone
	dynmultistack 0, 0, FALSE, 8, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, ChoosingHall_EventScript_ArchivistDone
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 0, ChoosingHall_EventScript_Revive_ARTICUNO
	goto_if_eq VAR_TEMP_0, 1, ChoosingHall_EventScript_Revive_ZAPDOS
	goto_if_eq VAR_TEMP_0, 2, ChoosingHall_EventScript_Revive_MOLTRES
	goto_if_eq VAR_TEMP_0, 3, ChoosingHall_EventScript_Revive_RAIKOU
	goto_if_eq VAR_TEMP_0, 4, ChoosingHall_EventScript_Revive_ENTEI
	goto_if_eq VAR_TEMP_0, 5, ChoosingHall_EventScript_Revive_SUICUNE
	goto_if_eq VAR_TEMP_0, 6, ChoosingHall_EventScript_Revive_LUGIA
	goto_if_eq VAR_TEMP_0, 7, ChoosingHall_EventScript_Revive_HO_OH
	goto_if_eq VAR_TEMP_0, 8, ChoosingHall_EventScript_Revive_MEWTWO
	goto_if_eq VAR_TEMP_0, 9, ChoosingHall_EventScript_Revive_REGIROCK
	goto_if_eq VAR_TEMP_0, 10, ChoosingHall_EventScript_Revive_REGICE
	goto_if_eq VAR_TEMP_0, 11, ChoosingHall_EventScript_Revive_REGISTEEL
	goto_if_eq VAR_TEMP_0, 12, ChoosingHall_EventScript_Revive_REGIELEKI
	goto_if_eq VAR_TEMP_0, 13, ChoosingHall_EventScript_Revive_REGIDRAGO
	goto_if_eq VAR_TEMP_0, 14, ChoosingHall_EventScript_Revive_REGIGIGAS
	goto_if_eq VAR_TEMP_0, 15, ChoosingHall_EventScript_Revive_LATIAS
	goto_if_eq VAR_TEMP_0, 16, ChoosingHall_EventScript_Revive_LATIOS
	goto_if_eq VAR_TEMP_0, 17, ChoosingHall_EventScript_Revive_KYOGRE
	goto_if_eq VAR_TEMP_0, 18, ChoosingHall_EventScript_Revive_GROUDON
	goto_if_eq VAR_TEMP_0, 19, ChoosingHall_EventScript_Revive_RAYQUAZA
	goto_if_eq VAR_TEMP_0, 20, ChoosingHall_EventScript_Revive_UXIE
	goto_if_eq VAR_TEMP_0, 21, ChoosingHall_EventScript_Revive_MESPRIT
	goto_if_eq VAR_TEMP_0, 22, ChoosingHall_EventScript_Revive_AZELF
	goto_if_eq VAR_TEMP_0, 23, ChoosingHall_EventScript_Revive_DIALGA
	goto_if_eq VAR_TEMP_0, 24, ChoosingHall_EventScript_Revive_PALKIA
	goto_if_eq VAR_TEMP_0, 25, ChoosingHall_EventScript_Revive_GIRATINA
	goto_if_eq VAR_TEMP_0, 26, ChoosingHall_EventScript_Revive_HEATRAN
	goto_if_eq VAR_TEMP_0, 27, ChoosingHall_EventScript_Revive_CRESSELIA
	goto_if_eq VAR_TEMP_0, 28, ChoosingHall_EventScript_Revive_COBALION
	goto_if_eq VAR_TEMP_0, 29, ChoosingHall_EventScript_Revive_TERRAKION
	goto_if_eq VAR_TEMP_0, 30, ChoosingHall_EventScript_Revive_VIRIZION
	goto_if_eq VAR_TEMP_0, 31, ChoosingHall_EventScript_Revive_TORNADUS
	goto_if_eq VAR_TEMP_0, 32, ChoosingHall_EventScript_Revive_THUNDURUS
	goto_if_eq VAR_TEMP_0, 33, ChoosingHall_EventScript_Revive_LANDORUS
	goto_if_eq VAR_TEMP_0, 34, ChoosingHall_EventScript_Revive_RESHIRAM
	goto_if_eq VAR_TEMP_0, 35, ChoosingHall_EventScript_Revive_ZEKROM
	goto_if_eq VAR_TEMP_0, 36, ChoosingHall_EventScript_Revive_KYUREM
	goto_if_eq VAR_TEMP_0, 37, ChoosingHall_EventScript_Revive_XERNEAS
	goto_if_eq VAR_TEMP_0, 38, ChoosingHall_EventScript_Revive_YVELTAL
	goto_if_eq VAR_TEMP_0, 39, ChoosingHall_EventScript_Revive_ZYGARDE
	goto_if_eq VAR_TEMP_0, 40, ChoosingHall_EventScript_Revive_TAPU_KOKO
	goto_if_eq VAR_TEMP_0, 41, ChoosingHall_EventScript_Revive_TAPU_LELE
	goto_if_eq VAR_TEMP_0, 42, ChoosingHall_EventScript_Revive_TAPU_BULU
	goto_if_eq VAR_TEMP_0, 43, ChoosingHall_EventScript_Revive_TAPU_FINI
	goto_if_eq VAR_TEMP_0, 44, ChoosingHall_EventScript_Revive_COSMOG
	goto_if_eq VAR_TEMP_0, 45, ChoosingHall_EventScript_Revive_SOLGALEO
	goto_if_eq VAR_TEMP_0, 46, ChoosingHall_EventScript_Revive_LUNALA
	goto_if_eq VAR_TEMP_0, 47, ChoosingHall_EventScript_Revive_NECROZMA
	goto_if_eq VAR_TEMP_0, 48, ChoosingHall_EventScript_Revive_TYPE_NULL
	goto_if_eq VAR_TEMP_0, 49, ChoosingHall_EventScript_Revive_NIHILEGO
	goto_if_eq VAR_TEMP_0, 50, ChoosingHall_EventScript_Revive_BUZZWOLE
	goto_if_eq VAR_TEMP_0, 51, ChoosingHall_EventScript_Revive_PHEROMOSA
	goto_if_eq VAR_TEMP_0, 52, ChoosingHall_EventScript_Revive_XURKITREE
	goto_if_eq VAR_TEMP_0, 53, ChoosingHall_EventScript_Revive_CELESTEELA
	goto_if_eq VAR_TEMP_0, 54, ChoosingHall_EventScript_Revive_KARTANA
	goto_if_eq VAR_TEMP_0, 55, ChoosingHall_EventScript_Revive_GUZZLORD
	goto_if_eq VAR_TEMP_0, 56, ChoosingHall_EventScript_Revive_POIPOLE
	goto_if_eq VAR_TEMP_0, 57, ChoosingHall_EventScript_Revive_STAKATAKA
	goto_if_eq VAR_TEMP_0, 58, ChoosingHall_EventScript_Revive_BLACEPHALON
	goto_if_eq VAR_TEMP_0, 59, ChoosingHall_EventScript_Revive_KUBFU
	goto_if_eq VAR_TEMP_0, 60, ChoosingHall_EventScript_Revive_ZACIAN
	goto_if_eq VAR_TEMP_0, 61, ChoosingHall_EventScript_Revive_ZAMAZENTA
	goto_if_eq VAR_TEMP_0, 62, ChoosingHall_EventScript_Revive_ETERNATUS
	goto_if_eq VAR_TEMP_0, 63, ChoosingHall_EventScript_Revive_GLASTRIER
	goto_if_eq VAR_TEMP_0, 64, ChoosingHall_EventScript_Revive_SPECTRIER
	goto_if_eq VAR_TEMP_0, 65, ChoosingHall_EventScript_Revive_CALYREX
	goto_if_eq VAR_TEMP_0, 66, ChoosingHall_EventScript_Revive_ENAMORUS
	goto_if_eq VAR_TEMP_0, 67, ChoosingHall_EventScript_Revive_WO_CHIEN
	goto_if_eq VAR_TEMP_0, 68, ChoosingHall_EventScript_Revive_CHIEN_PAO
	goto_if_eq VAR_TEMP_0, 69, ChoosingHall_EventScript_Revive_TING_LU
	goto_if_eq VAR_TEMP_0, 70, ChoosingHall_EventScript_Revive_CHI_YU
	goto_if_eq VAR_TEMP_0, 71, ChoosingHall_EventScript_Revive_KORAIDON
	goto_if_eq VAR_TEMP_0, 72, ChoosingHall_EventScript_Revive_MIRAIDON
	goto_if_eq VAR_TEMP_0, 73, ChoosingHall_EventScript_Revive_OKIDOGI
	goto_if_eq VAR_TEMP_0, 74, ChoosingHall_EventScript_Revive_MUNKIDORI
	goto_if_eq VAR_TEMP_0, 75, ChoosingHall_EventScript_Revive_FEZANDIPITI
	goto_if_eq VAR_TEMP_0, 76, ChoosingHall_EventScript_Revive_OGERPON
	goto_if_eq VAR_TEMP_0, 77, ChoosingHall_EventScript_Revive_TERAPAGOS
	goto_if_eq VAR_TEMP_0, 78, ChoosingHall_EventScript_Revive_WALKING_WAKE
	goto_if_eq VAR_TEMP_0, 79, ChoosingHall_EventScript_Revive_IRON_LEAVES
	goto_if_eq VAR_TEMP_0, 80, ChoosingHall_EventScript_Revive_GOUGING_FIRE
	goto_if_eq VAR_TEMP_0, 81, ChoosingHall_EventScript_Revive_RAGING_BOLT
	goto_if_eq VAR_TEMP_0, 82, ChoosingHall_EventScript_Revive_IRON_BOULDER
	goto_if_eq VAR_TEMP_0, 83, ChoosingHall_EventScript_Revive_IRON_CROWN
	goto_if_eq VAR_TEMP_0, 84, ChoosingHall_EventScript_Revive_MEW
	goto_if_eq VAR_TEMP_0, 85, ChoosingHall_EventScript_Revive_CELEBI
	goto_if_eq VAR_TEMP_0, 86, ChoosingHall_EventScript_Revive_JIRACHI
	goto_if_eq VAR_TEMP_0, 87, ChoosingHall_EventScript_Revive_DEOXYS
	goto_if_eq VAR_TEMP_0, 88, ChoosingHall_EventScript_Revive_PHIONE
	goto_if_eq VAR_TEMP_0, 89, ChoosingHall_EventScript_Revive_MANAPHY
	goto_if_eq VAR_TEMP_0, 90, ChoosingHall_EventScript_Revive_DARKRAI
	goto_if_eq VAR_TEMP_0, 91, ChoosingHall_EventScript_Revive_SHAYMIN
	goto_if_eq VAR_TEMP_0, 92, ChoosingHall_EventScript_Revive_ARCEUS
	goto_if_eq VAR_TEMP_0, 93, ChoosingHall_EventScript_Revive_VICTINI
	goto_if_eq VAR_TEMP_0, 94, ChoosingHall_EventScript_Revive_KELDEO
	goto_if_eq VAR_TEMP_0, 95, ChoosingHall_EventScript_Revive_MELOETTA
	goto_if_eq VAR_TEMP_0, 96, ChoosingHall_EventScript_Revive_GENESECT
	goto_if_eq VAR_TEMP_0, 97, ChoosingHall_EventScript_Revive_DIANCIE
	goto_if_eq VAR_TEMP_0, 98, ChoosingHall_EventScript_Revive_HOOPA
	goto_if_eq VAR_TEMP_0, 99, ChoosingHall_EventScript_Revive_VOLCANION
	goto_if_eq VAR_TEMP_0, 100, ChoosingHall_EventScript_Revive_MAGEARNA
	goto_if_eq VAR_TEMP_0, 101, ChoosingHall_EventScript_Revive_MARSHADOW
	goto_if_eq VAR_TEMP_0, 102, ChoosingHall_EventScript_Revive_ZERAORA
	goto_if_eq VAR_TEMP_0, 103, ChoosingHall_EventScript_Revive_MELTAN
	goto_if_eq VAR_TEMP_0, 104, ChoosingHall_EventScript_Revive_MELMETAL
	goto_if_eq VAR_TEMP_0, 105, ChoosingHall_EventScript_Revive_ZARUDE
	goto_if_eq VAR_TEMP_0, 106, ChoosingHall_EventScript_Revive_PECHARUNT
	goto ChoosingHall_EventScript_ArchivistDone

ChoosingHall_EventScript_ArchivistNone::
	msgbox ChoosingHall_Text_ArchivistNone, MSGBOX_DEFAULT
ChoosingHall_EventScript_ArchivistDone::
	release
	end

ChoosingHall_EventScript_Check_ARTICUNO::
	setvar VAR_0x8004, SPECIES_ARTICUNO
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_ARTICUNO
	return

ChoosingHall_EventScript_Add_ARTICUNO::
	dynmultipush ChoosingHall_LegName_ARTICUNO, 0
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_ARTICUNO::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_ARTICUNO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_ARTICUNO
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_ZAPDOS::
	setvar VAR_0x8004, SPECIES_ZAPDOS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_ZAPDOS
	return

ChoosingHall_EventScript_Add_ZAPDOS::
	dynmultipush ChoosingHall_LegName_ZAPDOS, 1
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_ZAPDOS::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_ZAPDOS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_ZAPDOS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_MOLTRES::
	setvar VAR_0x8004, SPECIES_MOLTRES
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_MOLTRES
	return

ChoosingHall_EventScript_Add_MOLTRES::
	dynmultipush ChoosingHall_LegName_MOLTRES, 2
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_MOLTRES::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_MOLTRES, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_MOLTRES
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_RAIKOU::
	setvar VAR_0x8004, SPECIES_RAIKOU
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_RAIKOU
	return

ChoosingHall_EventScript_Add_RAIKOU::
	dynmultipush ChoosingHall_LegName_RAIKOU, 3
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_RAIKOU::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_RAIKOU, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_RAIKOU
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_ENTEI::
	setvar VAR_0x8004, SPECIES_ENTEI
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_ENTEI
	return

ChoosingHall_EventScript_Add_ENTEI::
	dynmultipush ChoosingHall_LegName_ENTEI, 4
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_ENTEI::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_ENTEI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_ENTEI
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_SUICUNE::
	setvar VAR_0x8004, SPECIES_SUICUNE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_SUICUNE
	return

ChoosingHall_EventScript_Add_SUICUNE::
	dynmultipush ChoosingHall_LegName_SUICUNE, 5
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_SUICUNE::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_SUICUNE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_SUICUNE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_LUGIA::
	setvar VAR_0x8004, SPECIES_LUGIA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_LUGIA
	return

ChoosingHall_EventScript_Add_LUGIA::
	dynmultipush ChoosingHall_LegName_LUGIA, 6
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_LUGIA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_LUGIA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_LUGIA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_HO_OH::
	setvar VAR_0x8004, SPECIES_HO_OH
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_HO_OH
	return

ChoosingHall_EventScript_Add_HO_OH::
	dynmultipush ChoosingHall_LegName_HO_OH, 7
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_HO_OH::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_HO_OH, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_HO_OH
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_MEWTWO::
	setvar VAR_0x8004, SPECIES_MEWTWO
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_MEWTWO
	return

ChoosingHall_EventScript_Add_MEWTWO::
	dynmultipush ChoosingHall_LegName_MEWTWO, 8
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_MEWTWO::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_MEWTWO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_MEWTWO
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_REGIROCK::
	setvar VAR_0x8004, SPECIES_REGIROCK
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_REGIROCK
	return

ChoosingHall_EventScript_Add_REGIROCK::
	dynmultipush ChoosingHall_LegName_REGIROCK, 9
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_REGIROCK::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_REGIROCK, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_REGIROCK
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_REGICE::
	setvar VAR_0x8004, SPECIES_REGICE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_REGICE
	return

ChoosingHall_EventScript_Add_REGICE::
	dynmultipush ChoosingHall_LegName_REGICE, 10
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_REGICE::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_REGICE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_REGICE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_REGISTEEL::
	setvar VAR_0x8004, SPECIES_REGISTEEL
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_REGISTEEL
	return

ChoosingHall_EventScript_Add_REGISTEEL::
	dynmultipush ChoosingHall_LegName_REGISTEEL, 11
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_REGISTEEL::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_REGISTEEL, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_REGISTEEL
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_REGIELEKI::
	setvar VAR_0x8004, SPECIES_REGIELEKI
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_REGIELEKI
	return

ChoosingHall_EventScript_Add_REGIELEKI::
	dynmultipush ChoosingHall_LegName_REGIELEKI, 12
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_REGIELEKI::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_REGIELEKI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_REGIELEKI
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_REGIDRAGO::
	setvar VAR_0x8004, SPECIES_REGIDRAGO
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_REGIDRAGO
	return

ChoosingHall_EventScript_Add_REGIDRAGO::
	dynmultipush ChoosingHall_LegName_REGIDRAGO, 13
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_REGIDRAGO::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_REGIDRAGO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_REGIDRAGO
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_REGIGIGAS::
	setvar VAR_0x8004, SPECIES_REGIGIGAS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_REGIGIGAS
	return

ChoosingHall_EventScript_Add_REGIGIGAS::
	dynmultipush ChoosingHall_LegName_REGIGIGAS, 14
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_REGIGIGAS::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_REGIGIGAS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_REGIGIGAS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_LATIAS::
	setvar VAR_0x8004, SPECIES_LATIAS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_LATIAS
	return

ChoosingHall_EventScript_Add_LATIAS::
	dynmultipush ChoosingHall_LegName_LATIAS, 15
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_LATIAS::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_LATIAS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_LATIAS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_LATIOS::
	setvar VAR_0x8004, SPECIES_LATIOS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_LATIOS
	return

ChoosingHall_EventScript_Add_LATIOS::
	dynmultipush ChoosingHall_LegName_LATIOS, 16
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_LATIOS::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_LATIOS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_LATIOS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_KYOGRE::
	setvar VAR_0x8004, SPECIES_KYOGRE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_KYOGRE
	return

ChoosingHall_EventScript_Add_KYOGRE::
	dynmultipush ChoosingHall_LegName_KYOGRE, 17
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_KYOGRE::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_KYOGRE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_KYOGRE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_GROUDON::
	setvar VAR_0x8004, SPECIES_GROUDON
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_GROUDON
	return

ChoosingHall_EventScript_Add_GROUDON::
	dynmultipush ChoosingHall_LegName_GROUDON, 18
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_GROUDON::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_GROUDON, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_GROUDON
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_RAYQUAZA::
	setvar VAR_0x8004, SPECIES_RAYQUAZA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_RAYQUAZA
	return

ChoosingHall_EventScript_Add_RAYQUAZA::
	dynmultipush ChoosingHall_LegName_RAYQUAZA, 19
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_RAYQUAZA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_RAYQUAZA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_RAYQUAZA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_UXIE::
	setvar VAR_0x8004, SPECIES_UXIE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_UXIE
	return

ChoosingHall_EventScript_Add_UXIE::
	dynmultipush ChoosingHall_LegName_UXIE, 20
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_UXIE::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_UXIE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_UXIE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_MESPRIT::
	setvar VAR_0x8004, SPECIES_MESPRIT
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_MESPRIT
	return

ChoosingHall_EventScript_Add_MESPRIT::
	dynmultipush ChoosingHall_LegName_MESPRIT, 21
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_MESPRIT::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_MESPRIT, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_MESPRIT
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_AZELF::
	setvar VAR_0x8004, SPECIES_AZELF
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_AZELF
	return

ChoosingHall_EventScript_Add_AZELF::
	dynmultipush ChoosingHall_LegName_AZELF, 22
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_AZELF::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_AZELF, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_AZELF
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_DIALGA::
	setvar VAR_0x8004, SPECIES_DIALGA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_DIALGA
	return

ChoosingHall_EventScript_Add_DIALGA::
	dynmultipush ChoosingHall_LegName_DIALGA, 23
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_DIALGA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_DIALGA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_DIALGA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_PALKIA::
	setvar VAR_0x8004, SPECIES_PALKIA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_PALKIA
	return

ChoosingHall_EventScript_Add_PALKIA::
	dynmultipush ChoosingHall_LegName_PALKIA, 24
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_PALKIA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_PALKIA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_PALKIA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_GIRATINA::
	setvar VAR_0x8004, SPECIES_GIRATINA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_GIRATINA
	return

ChoosingHall_EventScript_Add_GIRATINA::
	dynmultipush ChoosingHall_LegName_GIRATINA, 25
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_GIRATINA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_GIRATINA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_GIRATINA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_HEATRAN::
	setvar VAR_0x8004, SPECIES_HEATRAN
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_HEATRAN
	return

ChoosingHall_EventScript_Add_HEATRAN::
	dynmultipush ChoosingHall_LegName_HEATRAN, 26
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_HEATRAN::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_HEATRAN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_HEATRAN
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_CRESSELIA::
	setvar VAR_0x8004, SPECIES_CRESSELIA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_CRESSELIA
	return

ChoosingHall_EventScript_Add_CRESSELIA::
	dynmultipush ChoosingHall_LegName_CRESSELIA, 27
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_CRESSELIA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_CRESSELIA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_CRESSELIA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_COBALION::
	setvar VAR_0x8004, SPECIES_COBALION
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_COBALION
	return

ChoosingHall_EventScript_Add_COBALION::
	dynmultipush ChoosingHall_LegName_COBALION, 28
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_COBALION::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_COBALION, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_COBALION
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_TERRAKION::
	setvar VAR_0x8004, SPECIES_TERRAKION
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_TERRAKION
	return

ChoosingHall_EventScript_Add_TERRAKION::
	dynmultipush ChoosingHall_LegName_TERRAKION, 29
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_TERRAKION::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_TERRAKION, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_TERRAKION
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_VIRIZION::
	setvar VAR_0x8004, SPECIES_VIRIZION
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_VIRIZION
	return

ChoosingHall_EventScript_Add_VIRIZION::
	dynmultipush ChoosingHall_LegName_VIRIZION, 30
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_VIRIZION::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_VIRIZION, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_VIRIZION
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_TORNADUS::
	setvar VAR_0x8004, SPECIES_TORNADUS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_TORNADUS
	return

ChoosingHall_EventScript_Add_TORNADUS::
	dynmultipush ChoosingHall_LegName_TORNADUS, 31
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_TORNADUS::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_TORNADUS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_TORNADUS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_THUNDURUS::
	setvar VAR_0x8004, SPECIES_THUNDURUS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_THUNDURUS
	return

ChoosingHall_EventScript_Add_THUNDURUS::
	dynmultipush ChoosingHall_LegName_THUNDURUS, 32
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_THUNDURUS::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_THUNDURUS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_THUNDURUS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_LANDORUS::
	setvar VAR_0x8004, SPECIES_LANDORUS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_LANDORUS
	return

ChoosingHall_EventScript_Add_LANDORUS::
	dynmultipush ChoosingHall_LegName_LANDORUS, 33
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_LANDORUS::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_LANDORUS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_LANDORUS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_RESHIRAM::
	setvar VAR_0x8004, SPECIES_RESHIRAM
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_RESHIRAM
	return

ChoosingHall_EventScript_Add_RESHIRAM::
	dynmultipush ChoosingHall_LegName_RESHIRAM, 34
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_RESHIRAM::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_RESHIRAM, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_RESHIRAM
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_ZEKROM::
	setvar VAR_0x8004, SPECIES_ZEKROM
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_ZEKROM
	return

ChoosingHall_EventScript_Add_ZEKROM::
	dynmultipush ChoosingHall_LegName_ZEKROM, 35
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_ZEKROM::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_ZEKROM, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_ZEKROM
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_KYUREM::
	setvar VAR_0x8004, SPECIES_KYUREM
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_KYUREM
	return

ChoosingHall_EventScript_Add_KYUREM::
	dynmultipush ChoosingHall_LegName_KYUREM, 36
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_KYUREM::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_KYUREM, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_KYUREM
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_XERNEAS::
	setvar VAR_0x8004, SPECIES_XERNEAS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_XERNEAS
	return

ChoosingHall_EventScript_Add_XERNEAS::
	dynmultipush ChoosingHall_LegName_XERNEAS, 37
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_XERNEAS::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_XERNEAS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_XERNEAS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_YVELTAL::
	setvar VAR_0x8004, SPECIES_YVELTAL
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_YVELTAL
	return

ChoosingHall_EventScript_Add_YVELTAL::
	dynmultipush ChoosingHall_LegName_YVELTAL, 38
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_YVELTAL::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_YVELTAL, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_YVELTAL
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_ZYGARDE::
	setvar VAR_0x8004, SPECIES_ZYGARDE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_ZYGARDE
	return

ChoosingHall_EventScript_Add_ZYGARDE::
	dynmultipush ChoosingHall_LegName_ZYGARDE, 39
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_ZYGARDE::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_ZYGARDE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_ZYGARDE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_TAPU_KOKO::
	setvar VAR_0x8004, SPECIES_TAPU_KOKO
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_TAPU_KOKO
	return

ChoosingHall_EventScript_Add_TAPU_KOKO::
	dynmultipush ChoosingHall_LegName_TAPU_KOKO, 40
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_TAPU_KOKO::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_TAPU_KOKO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_TAPU_KOKO
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_TAPU_LELE::
	setvar VAR_0x8004, SPECIES_TAPU_LELE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_TAPU_LELE
	return

ChoosingHall_EventScript_Add_TAPU_LELE::
	dynmultipush ChoosingHall_LegName_TAPU_LELE, 41
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_TAPU_LELE::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_TAPU_LELE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_TAPU_LELE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_TAPU_BULU::
	setvar VAR_0x8004, SPECIES_TAPU_BULU
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_TAPU_BULU
	return

ChoosingHall_EventScript_Add_TAPU_BULU::
	dynmultipush ChoosingHall_LegName_TAPU_BULU, 42
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_TAPU_BULU::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_TAPU_BULU, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_TAPU_BULU
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_TAPU_FINI::
	setvar VAR_0x8004, SPECIES_TAPU_FINI
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_TAPU_FINI
	return

ChoosingHall_EventScript_Add_TAPU_FINI::
	dynmultipush ChoosingHall_LegName_TAPU_FINI, 43
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_TAPU_FINI::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_TAPU_FINI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_TAPU_FINI
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_COSMOG::
	setvar VAR_0x8004, SPECIES_COSMOG
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_COSMOG
	return

ChoosingHall_EventScript_Add_COSMOG::
	dynmultipush ChoosingHall_LegName_COSMOG, 44
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_COSMOG::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_COSMOG, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_COSMOG
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_SOLGALEO::
	setvar VAR_0x8004, SPECIES_SOLGALEO
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_SOLGALEO
	return

ChoosingHall_EventScript_Add_SOLGALEO::
	dynmultipush ChoosingHall_LegName_SOLGALEO, 45
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_SOLGALEO::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_SOLGALEO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_SOLGALEO
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_LUNALA::
	setvar VAR_0x8004, SPECIES_LUNALA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_LUNALA
	return

ChoosingHall_EventScript_Add_LUNALA::
	dynmultipush ChoosingHall_LegName_LUNALA, 46
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_LUNALA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_LUNALA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_LUNALA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_NECROZMA::
	setvar VAR_0x8004, SPECIES_NECROZMA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_NECROZMA
	return

ChoosingHall_EventScript_Add_NECROZMA::
	dynmultipush ChoosingHall_LegName_NECROZMA, 47
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_NECROZMA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_NECROZMA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_NECROZMA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_TYPE_NULL::
	setvar VAR_0x8004, SPECIES_TYPE_NULL
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_TYPE_NULL
	return

ChoosingHall_EventScript_Add_TYPE_NULL::
	dynmultipush ChoosingHall_LegName_TYPE_NULL, 48
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_TYPE_NULL::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_TYPE_NULL, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_TYPE_NULL
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_NIHILEGO::
	setvar VAR_0x8004, SPECIES_NIHILEGO
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_NIHILEGO
	return

ChoosingHall_EventScript_Add_NIHILEGO::
	dynmultipush ChoosingHall_LegName_NIHILEGO, 49
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_NIHILEGO::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_NIHILEGO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_NIHILEGO
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_BUZZWOLE::
	setvar VAR_0x8004, SPECIES_BUZZWOLE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_BUZZWOLE
	return

ChoosingHall_EventScript_Add_BUZZWOLE::
	dynmultipush ChoosingHall_LegName_BUZZWOLE, 50
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_BUZZWOLE::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_BUZZWOLE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_BUZZWOLE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_PHEROMOSA::
	setvar VAR_0x8004, SPECIES_PHEROMOSA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_PHEROMOSA
	return

ChoosingHall_EventScript_Add_PHEROMOSA::
	dynmultipush ChoosingHall_LegName_PHEROMOSA, 51
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_PHEROMOSA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_PHEROMOSA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_PHEROMOSA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_XURKITREE::
	setvar VAR_0x8004, SPECIES_XURKITREE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_XURKITREE
	return

ChoosingHall_EventScript_Add_XURKITREE::
	dynmultipush ChoosingHall_LegName_XURKITREE, 52
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_XURKITREE::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_XURKITREE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_XURKITREE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_CELESTEELA::
	setvar VAR_0x8004, SPECIES_CELESTEELA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_CELESTEELA
	return

ChoosingHall_EventScript_Add_CELESTEELA::
	dynmultipush ChoosingHall_LegName_CELESTEELA, 53
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_CELESTEELA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_CELESTEELA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_CELESTEELA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_KARTANA::
	setvar VAR_0x8004, SPECIES_KARTANA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_KARTANA
	return

ChoosingHall_EventScript_Add_KARTANA::
	dynmultipush ChoosingHall_LegName_KARTANA, 54
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_KARTANA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_KARTANA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_KARTANA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_GUZZLORD::
	setvar VAR_0x8004, SPECIES_GUZZLORD
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_GUZZLORD
	return

ChoosingHall_EventScript_Add_GUZZLORD::
	dynmultipush ChoosingHall_LegName_GUZZLORD, 55
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_GUZZLORD::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_GUZZLORD, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_GUZZLORD
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_POIPOLE::
	setvar VAR_0x8004, SPECIES_POIPOLE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_POIPOLE
	return

ChoosingHall_EventScript_Add_POIPOLE::
	dynmultipush ChoosingHall_LegName_POIPOLE, 56
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_POIPOLE::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_POIPOLE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_POIPOLE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_STAKATAKA::
	setvar VAR_0x8004, SPECIES_STAKATAKA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_STAKATAKA
	return

ChoosingHall_EventScript_Add_STAKATAKA::
	dynmultipush ChoosingHall_LegName_STAKATAKA, 57
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_STAKATAKA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_STAKATAKA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_STAKATAKA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_BLACEPHALON::
	setvar VAR_0x8004, SPECIES_BLACEPHALON
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_BLACEPHALON
	return

ChoosingHall_EventScript_Add_BLACEPHALON::
	dynmultipush ChoosingHall_LegName_BLACEPHALON, 58
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_BLACEPHALON::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_BLACEPHALON, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_BLACEPHALON
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_KUBFU::
	setvar VAR_0x8004, SPECIES_KUBFU
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_KUBFU
	return

ChoosingHall_EventScript_Add_KUBFU::
	dynmultipush ChoosingHall_LegName_KUBFU, 59
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_KUBFU::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_KUBFU, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_KUBFU
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_ZACIAN::
	setvar VAR_0x8004, SPECIES_ZACIAN
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_ZACIAN
	return

ChoosingHall_EventScript_Add_ZACIAN::
	dynmultipush ChoosingHall_LegName_ZACIAN, 60
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_ZACIAN::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_ZACIAN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_ZACIAN
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_ZAMAZENTA::
	setvar VAR_0x8004, SPECIES_ZAMAZENTA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_ZAMAZENTA
	return

ChoosingHall_EventScript_Add_ZAMAZENTA::
	dynmultipush ChoosingHall_LegName_ZAMAZENTA, 61
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_ZAMAZENTA::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_ZAMAZENTA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_ZAMAZENTA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_ETERNATUS::
	setvar VAR_0x8004, SPECIES_ETERNATUS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_ETERNATUS
	return

ChoosingHall_EventScript_Add_ETERNATUS::
	dynmultipush ChoosingHall_LegName_ETERNATUS, 62
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_ETERNATUS::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_ETERNATUS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_ETERNATUS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_GLASTRIER::
	setvar VAR_0x8004, SPECIES_GLASTRIER
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_GLASTRIER
	return

ChoosingHall_EventScript_Add_GLASTRIER::
	dynmultipush ChoosingHall_LegName_GLASTRIER, 63
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_GLASTRIER::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_GLASTRIER, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_GLASTRIER
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_SPECTRIER::
	setvar VAR_0x8004, SPECIES_SPECTRIER
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_SPECTRIER
	return

ChoosingHall_EventScript_Add_SPECTRIER::
	dynmultipush ChoosingHall_LegName_SPECTRIER, 64
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_SPECTRIER::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_SPECTRIER, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_SPECTRIER
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_CALYREX::
	setvar VAR_0x8004, SPECIES_CALYREX
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_CALYREX
	return

ChoosingHall_EventScript_Add_CALYREX::
	dynmultipush ChoosingHall_LegName_CALYREX, 65
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_CALYREX::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_CALYREX, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_CALYREX
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_ENAMORUS::
	setvar VAR_0x8004, SPECIES_ENAMORUS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_ENAMORUS
	return

ChoosingHall_EventScript_Add_ENAMORUS::
	dynmultipush ChoosingHall_LegName_ENAMORUS, 66
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_ENAMORUS::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_ENAMORUS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_ENAMORUS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_WO_CHIEN::
	setvar VAR_0x8004, SPECIES_WO_CHIEN
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_WO_CHIEN
	return

ChoosingHall_EventScript_Add_WO_CHIEN::
	dynmultipush ChoosingHall_LegName_WO_CHIEN, 67
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_WO_CHIEN::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_WO_CHIEN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_WO_CHIEN
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_CHIEN_PAO::
	setvar VAR_0x8004, SPECIES_CHIEN_PAO
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_CHIEN_PAO
	return

ChoosingHall_EventScript_Add_CHIEN_PAO::
	dynmultipush ChoosingHall_LegName_CHIEN_PAO, 68
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_CHIEN_PAO::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_CHIEN_PAO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_CHIEN_PAO
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_TING_LU::
	setvar VAR_0x8004, SPECIES_TING_LU
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_TING_LU
	return

ChoosingHall_EventScript_Add_TING_LU::
	dynmultipush ChoosingHall_LegName_TING_LU, 69
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_TING_LU::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_TING_LU, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_TING_LU
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_CHI_YU::
	setvar VAR_0x8004, SPECIES_CHI_YU
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_CHI_YU
	return

ChoosingHall_EventScript_Add_CHI_YU::
	dynmultipush ChoosingHall_LegName_CHI_YU, 70
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_CHI_YU::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_CHI_YU, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_CHI_YU
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_KORAIDON::
	setvar VAR_0x8004, SPECIES_KORAIDON
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_KORAIDON
	return

ChoosingHall_EventScript_Add_KORAIDON::
	dynmultipush ChoosingHall_LegName_KORAIDON, 71
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_KORAIDON::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_KORAIDON, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_KORAIDON
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_MIRAIDON::
	setvar VAR_0x8004, SPECIES_MIRAIDON
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_MIRAIDON
	return

ChoosingHall_EventScript_Add_MIRAIDON::
	dynmultipush ChoosingHall_LegName_MIRAIDON, 72
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_MIRAIDON::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_MIRAIDON, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_MIRAIDON
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_OKIDOGI::
	setvar VAR_0x8004, SPECIES_OKIDOGI
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_OKIDOGI
	return

ChoosingHall_EventScript_Add_OKIDOGI::
	dynmultipush ChoosingHall_LegName_OKIDOGI, 73
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_OKIDOGI::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_OKIDOGI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_OKIDOGI
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_MUNKIDORI::
	setvar VAR_0x8004, SPECIES_MUNKIDORI
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_MUNKIDORI
	return

ChoosingHall_EventScript_Add_MUNKIDORI::
	dynmultipush ChoosingHall_LegName_MUNKIDORI, 74
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_MUNKIDORI::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_MUNKIDORI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_MUNKIDORI
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_FEZANDIPITI::
	setvar VAR_0x8004, SPECIES_FEZANDIPITI
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_FEZANDIPITI
	return

ChoosingHall_EventScript_Add_FEZANDIPITI::
	dynmultipush ChoosingHall_LegName_FEZANDIPITI, 75
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_FEZANDIPITI::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_FEZANDIPITI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_FEZANDIPITI
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_OGERPON::
	setvar VAR_0x8004, SPECIES_OGERPON
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_OGERPON
	return

ChoosingHall_EventScript_Add_OGERPON::
	dynmultipush ChoosingHall_LegName_OGERPON, 76
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_OGERPON::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_OGERPON, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_OGERPON
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_TERAPAGOS::
	setvar VAR_0x8004, SPECIES_TERAPAGOS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_TERAPAGOS
	return

ChoosingHall_EventScript_Add_TERAPAGOS::
	dynmultipush ChoosingHall_LegName_TERAPAGOS, 77
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_TERAPAGOS::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_TERAPAGOS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_TERAPAGOS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_WALKING_WAKE::
	setvar VAR_0x8004, SPECIES_WALKING_WAKE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_WALKING_WAKE
	return

ChoosingHall_EventScript_Add_WALKING_WAKE::
	dynmultipush ChoosingHall_LegName_WALKING_WAKE, 78
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_WALKING_WAKE::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_WALKING_WAKE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_WALKING_WAKE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_IRON_LEAVES::
	setvar VAR_0x8004, SPECIES_IRON_LEAVES
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_IRON_LEAVES
	return

ChoosingHall_EventScript_Add_IRON_LEAVES::
	dynmultipush ChoosingHall_LegName_IRON_LEAVES, 79
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_IRON_LEAVES::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_IRON_LEAVES, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_IRON_LEAVES
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_GOUGING_FIRE::
	setvar VAR_0x8004, SPECIES_GOUGING_FIRE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_GOUGING_FIRE
	return

ChoosingHall_EventScript_Add_GOUGING_FIRE::
	dynmultipush ChoosingHall_LegName_GOUGING_FIRE, 80
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_GOUGING_FIRE::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_GOUGING_FIRE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_GOUGING_FIRE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_RAGING_BOLT::
	setvar VAR_0x8004, SPECIES_RAGING_BOLT
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_RAGING_BOLT
	return

ChoosingHall_EventScript_Add_RAGING_BOLT::
	dynmultipush ChoosingHall_LegName_RAGING_BOLT, 81
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_RAGING_BOLT::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_RAGING_BOLT, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_RAGING_BOLT
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_IRON_BOULDER::
	setvar VAR_0x8004, SPECIES_IRON_BOULDER
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_IRON_BOULDER
	return

ChoosingHall_EventScript_Add_IRON_BOULDER::
	dynmultipush ChoosingHall_LegName_IRON_BOULDER, 82
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_IRON_BOULDER::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_IRON_BOULDER, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_IRON_BOULDER
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_IRON_CROWN::
	setvar VAR_0x8004, SPECIES_IRON_CROWN
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_IRON_CROWN
	return

ChoosingHall_EventScript_Add_IRON_CROWN::
	dynmultipush ChoosingHall_LegName_IRON_CROWN, 83
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_IRON_CROWN::
	checkmoney 50000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_IRON_CROWN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 50000
	clearflag FLAG_LEG_IRON_CROWN
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_MEW::
	setvar VAR_0x8004, SPECIES_MEW
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_MEW
	return

ChoosingHall_EventScript_Add_MEW::
	dynmultipush ChoosingHall_LegName_MEW, 84
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_MEW::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_MEW, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_MEW
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_CELEBI::
	setvar VAR_0x8004, SPECIES_CELEBI
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_CELEBI
	return

ChoosingHall_EventScript_Add_CELEBI::
	dynmultipush ChoosingHall_LegName_CELEBI, 85
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_CELEBI::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_CELEBI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_CELEBI
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_JIRACHI::
	setvar VAR_0x8004, SPECIES_JIRACHI
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_JIRACHI
	return

ChoosingHall_EventScript_Add_JIRACHI::
	dynmultipush ChoosingHall_LegName_JIRACHI, 86
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_JIRACHI::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_JIRACHI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_JIRACHI
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_DEOXYS::
	setvar VAR_0x8004, SPECIES_DEOXYS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_DEOXYS
	return

ChoosingHall_EventScript_Add_DEOXYS::
	dynmultipush ChoosingHall_LegName_DEOXYS, 87
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_DEOXYS::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_DEOXYS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_DEOXYS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_PHIONE::
	setvar VAR_0x8004, SPECIES_PHIONE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_PHIONE
	return

ChoosingHall_EventScript_Add_PHIONE::
	dynmultipush ChoosingHall_LegName_PHIONE, 88
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_PHIONE::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_PHIONE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_PHIONE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_MANAPHY::
	setvar VAR_0x8004, SPECIES_MANAPHY
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_MANAPHY
	return

ChoosingHall_EventScript_Add_MANAPHY::
	dynmultipush ChoosingHall_LegName_MANAPHY, 89
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_MANAPHY::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_MANAPHY, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_MANAPHY
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_DARKRAI::
	setvar VAR_0x8004, SPECIES_DARKRAI
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_DARKRAI
	return

ChoosingHall_EventScript_Add_DARKRAI::
	dynmultipush ChoosingHall_LegName_DARKRAI, 90
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_DARKRAI::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_DARKRAI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_DARKRAI
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_SHAYMIN::
	setvar VAR_0x8004, SPECIES_SHAYMIN
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_SHAYMIN
	return

ChoosingHall_EventScript_Add_SHAYMIN::
	dynmultipush ChoosingHall_LegName_SHAYMIN, 91
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_SHAYMIN::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_SHAYMIN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_SHAYMIN
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_ARCEUS::
	setvar VAR_0x8004, SPECIES_ARCEUS
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_ARCEUS
	return

ChoosingHall_EventScript_Add_ARCEUS::
	dynmultipush ChoosingHall_LegName_ARCEUS, 92
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_ARCEUS::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_ARCEUS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_ARCEUS
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_VICTINI::
	setvar VAR_0x8004, SPECIES_VICTINI
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_VICTINI
	return

ChoosingHall_EventScript_Add_VICTINI::
	dynmultipush ChoosingHall_LegName_VICTINI, 93
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_VICTINI::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_VICTINI, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_VICTINI
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_KELDEO::
	setvar VAR_0x8004, SPECIES_KELDEO
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_KELDEO
	return

ChoosingHall_EventScript_Add_KELDEO::
	dynmultipush ChoosingHall_LegName_KELDEO, 94
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_KELDEO::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_KELDEO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_KELDEO
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_MELOETTA::
	setvar VAR_0x8004, SPECIES_MELOETTA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_MELOETTA
	return

ChoosingHall_EventScript_Add_MELOETTA::
	dynmultipush ChoosingHall_LegName_MELOETTA, 95
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_MELOETTA::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_MELOETTA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_MELOETTA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_GENESECT::
	setvar VAR_0x8004, SPECIES_GENESECT
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_GENESECT
	return

ChoosingHall_EventScript_Add_GENESECT::
	dynmultipush ChoosingHall_LegName_GENESECT, 96
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_GENESECT::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_GENESECT, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_GENESECT
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_DIANCIE::
	setvar VAR_0x8004, SPECIES_DIANCIE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_DIANCIE
	return

ChoosingHall_EventScript_Add_DIANCIE::
	dynmultipush ChoosingHall_LegName_DIANCIE, 97
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_DIANCIE::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_DIANCIE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_DIANCIE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_HOOPA::
	setvar VAR_0x8004, SPECIES_HOOPA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_HOOPA
	return

ChoosingHall_EventScript_Add_HOOPA::
	dynmultipush ChoosingHall_LegName_HOOPA, 98
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_HOOPA::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_HOOPA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_HOOPA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_VOLCANION::
	setvar VAR_0x8004, SPECIES_VOLCANION
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_VOLCANION
	return

ChoosingHall_EventScript_Add_VOLCANION::
	dynmultipush ChoosingHall_LegName_VOLCANION, 99
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_VOLCANION::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_VOLCANION, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_VOLCANION
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_MAGEARNA::
	setvar VAR_0x8004, SPECIES_MAGEARNA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_MAGEARNA
	return

ChoosingHall_EventScript_Add_MAGEARNA::
	dynmultipush ChoosingHall_LegName_MAGEARNA, 100
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_MAGEARNA::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_MAGEARNA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_MAGEARNA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_MARSHADOW::
	setvar VAR_0x8004, SPECIES_MARSHADOW
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_MARSHADOW
	return

ChoosingHall_EventScript_Add_MARSHADOW::
	dynmultipush ChoosingHall_LegName_MARSHADOW, 101
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_MARSHADOW::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_MARSHADOW, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_MARSHADOW
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_ZERAORA::
	setvar VAR_0x8004, SPECIES_ZERAORA
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_ZERAORA
	return

ChoosingHall_EventScript_Add_ZERAORA::
	dynmultipush ChoosingHall_LegName_ZERAORA, 102
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_ZERAORA::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_ZERAORA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_ZERAORA
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_MELTAN::
	setvar VAR_0x8004, SPECIES_MELTAN
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_MELTAN
	return

ChoosingHall_EventScript_Add_MELTAN::
	dynmultipush ChoosingHall_LegName_MELTAN, 103
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_MELTAN::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_MELTAN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_MELTAN
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_MELMETAL::
	setvar VAR_0x8004, SPECIES_MELMETAL
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_MELMETAL
	return

ChoosingHall_EventScript_Add_MELMETAL::
	dynmultipush ChoosingHall_LegName_MELMETAL, 104
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_MELMETAL::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_MELMETAL, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_MELMETAL
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_ZARUDE::
	setvar VAR_0x8004, SPECIES_ZARUDE
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_ZARUDE
	return

ChoosingHall_EventScript_Add_ZARUDE::
	dynmultipush ChoosingHall_LegName_ZARUDE, 105
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_ZARUDE::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_ZARUDE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_ZARUDE
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Check_PECHARUNT::
	setvar VAR_0x8004, SPECIES_PECHARUNT
	specialvar VAR_RESULT, OsterraSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_Add_PECHARUNT
	return

ChoosingHall_EventScript_Add_PECHARUNT::
	dynmultipush ChoosingHall_LegName_PECHARUNT, 106
	addvar VAR_TEMP_2, 1
	return

ChoosingHall_EventScript_Revive_PECHARUNT::
	checkmoney 150000
	goto_if_eq VAR_RESULT, FALSE, ChoosingHall_EventScript_NoMoney
	msgbox ChoosingHall_Text_Revive_PECHARUNT, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_ArchivistDone
	removemoney 150000
	clearflag FLAG_LEG_PECHARUNT
	msgbox ChoosingHall_Text_Revived, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_NoMoney::
	msgbox ChoosingHall_Text_NoMoney, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Doorkeeper::
	lock
	faceplayer
	goto_if_set FLAG_OOD_PICKED, ChoosingHall_EventScript_DoorkeeperDone
	specialvar VAR_RESULT, OsterraCountBadges
	goto_if_lt VAR_RESULT, 4, ChoosingHall_EventScript_DoorkeeperNotYet
	msgbox ChoosingHall_Text_DoorkeeperIntro, MSGBOX_DEFAULT
ChoosingHall_EventScript_DoorkeeperPick::
	dynmultipush ChoosingHall_LegName_KYOGRE, 17
	dynmultipush ChoosingHall_LegName_GROUDON, 18
	dynmultipush ChoosingHall_LegName_HEATRAN, 26
	dynmultipush ChoosingHall_LegName_RESHIRAM, 34
	dynmultipush ChoosingHall_LegName_ZEKROM, 35
	dynmultipush ChoosingHall_LegName_XERNEAS, 37
	dynmultipush ChoosingHall_LegName_YVELTAL, 38
	dynmultipush ChoosingHall_LegName_SOLGALEO, 45
	dynmultipush ChoosingHall_LegName_LUNALA, 46
	dynmultistack 0, 0, TRUE, 8, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_TEMP_0, VAR_RESULT
	goto_if_eq VAR_TEMP_0, 17, ChoosingHall_EventScript_Gift_KYOGRE
	goto_if_eq VAR_TEMP_0, 18, ChoosingHall_EventScript_Gift_GROUDON
	goto_if_eq VAR_TEMP_0, 26, ChoosingHall_EventScript_Gift_HEATRAN
	goto_if_eq VAR_TEMP_0, 34, ChoosingHall_EventScript_Gift_RESHIRAM
	goto_if_eq VAR_TEMP_0, 35, ChoosingHall_EventScript_Gift_ZEKROM
	goto_if_eq VAR_TEMP_0, 37, ChoosingHall_EventScript_Gift_XERNEAS
	goto_if_eq VAR_TEMP_0, 38, ChoosingHall_EventScript_Gift_YVELTAL
	goto_if_eq VAR_TEMP_0, 45, ChoosingHall_EventScript_Gift_SOLGALEO
	goto_if_eq VAR_TEMP_0, 46, ChoosingHall_EventScript_Gift_LUNALA
	goto ChoosingHall_EventScript_DoorkeeperPick

ChoosingHall_EventScript_Gift_KYOGRE::
	msgbox ChoosingHall_Text_Confirm_KYOGRE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_DoorkeeperPick
	givemon SPECIES_KYOGRE, 50
	setflag FLAG_OOD_PICKED
	setflag FLAG_LEG_KYOGRE
	msgbox ChoosingHall_Text_Gifted, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Gift_GROUDON::
	msgbox ChoosingHall_Text_Confirm_GROUDON, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_DoorkeeperPick
	givemon SPECIES_GROUDON, 50
	setflag FLAG_OOD_PICKED
	setflag FLAG_LEG_GROUDON
	msgbox ChoosingHall_Text_Gifted, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Gift_HEATRAN::
	msgbox ChoosingHall_Text_Confirm_HEATRAN, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_DoorkeeperPick
	givemon SPECIES_HEATRAN, 50
	setflag FLAG_OOD_PICKED
	setflag FLAG_LEG_HEATRAN
	msgbox ChoosingHall_Text_Gifted, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Gift_RESHIRAM::
	msgbox ChoosingHall_Text_Confirm_RESHIRAM, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_DoorkeeperPick
	givemon SPECIES_RESHIRAM, 50
	setflag FLAG_OOD_PICKED
	setflag FLAG_LEG_RESHIRAM
	msgbox ChoosingHall_Text_Gifted, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Gift_ZEKROM::
	msgbox ChoosingHall_Text_Confirm_ZEKROM, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_DoorkeeperPick
	givemon SPECIES_ZEKROM, 50
	setflag FLAG_OOD_PICKED
	setflag FLAG_LEG_ZEKROM
	msgbox ChoosingHall_Text_Gifted, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Gift_XERNEAS::
	msgbox ChoosingHall_Text_Confirm_XERNEAS, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_DoorkeeperPick
	givemon SPECIES_XERNEAS, 50
	setflag FLAG_OOD_PICKED
	setflag FLAG_LEG_XERNEAS
	msgbox ChoosingHall_Text_Gifted, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Gift_YVELTAL::
	msgbox ChoosingHall_Text_Confirm_YVELTAL, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_DoorkeeperPick
	givemon SPECIES_YVELTAL, 50
	setflag FLAG_OOD_PICKED
	setflag FLAG_LEG_YVELTAL
	msgbox ChoosingHall_Text_Gifted, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Gift_SOLGALEO::
	msgbox ChoosingHall_Text_Confirm_SOLGALEO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_DoorkeeperPick
	givemon SPECIES_SOLGALEO, 50
	setflag FLAG_OOD_PICKED
	setflag FLAG_LEG_SOLGALEO
	msgbox ChoosingHall_Text_Gifted, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_Gift_LUNALA::
	msgbox ChoosingHall_Text_Confirm_LUNALA, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChoosingHall_EventScript_DoorkeeperPick
	givemon SPECIES_LUNALA, 50
	setflag FLAG_OOD_PICKED
	setflag FLAG_LEG_LUNALA
	msgbox ChoosingHall_Text_Gifted, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_DoorkeeperDone::
	msgbox ChoosingHall_Text_DoorkeeperDone, MSGBOX_DEFAULT
	release
	end

ChoosingHall_EventScript_DoorkeeperNotYet::
	msgbox ChoosingHall_Text_DoorkeeperNotYet, MSGBOX_DEFAULT
	release
	end

ChoosingHall_Text_DoorkeeperIntro:
	.string "DOORKEEPER: The Order of the One\nDoor offers every guest one gift.\pPick one legend. Only one. The\nrest you must earn on your own.$"

ChoosingHall_Text_DoorkeeperNotYet:
	.string "DOORKEEPER: Return when you carry\nenough badges. The door opens for\nthe proven.$"

ChoosingHall_Text_DoorkeeperDone:
	.string "DOORKEEPER: You have chosen. A door\nonce opened does not open twice.$"

ChoosingHall_Text_Gifted:
	.string "The legend steps through the door\nand takes its place at your side.$"

ChoosingHall_Text_Confirm_KYOGRE:
	.string "Choose Kyogre? You may choose\nonly once.$"

ChoosingHall_Text_Confirm_GROUDON:
	.string "Choose Groudon? You may choose\nonly once.$"

ChoosingHall_Text_Confirm_HEATRAN:
	.string "Choose Heatran? You may choose\nonly once.$"

ChoosingHall_Text_Confirm_RESHIRAM:
	.string "Choose Reshiram? You may\nchoose only once.$"

ChoosingHall_Text_Confirm_ZEKROM:
	.string "Choose Zekrom? You may choose\nonly once.$"

ChoosingHall_Text_Confirm_XERNEAS:
	.string "Choose Xerneas? You may choose\nonly once.$"

ChoosingHall_Text_Confirm_YVELTAL:
	.string "Choose Yveltal? You may choose\nonly once.$"

ChoosingHall_Text_Confirm_SOLGALEO:
	.string "Choose Solgaleo? You may\nchoose only once.$"

ChoosingHall_Text_Confirm_LUNALA:
	.string "Choose Lunala? You may choose\nonly once.$"

ChoosingHall_Text_RegistryIntro:
	.string "REGISTRAR: This is the Hall of\nthe Chosen. We keep the roll of\nevery legend in the basin.\pTheir sanctums are sealed under\nstones all over OSTERRA. Name a\lgroup and I'll tell you who to ask.$"

ChoosingHall_GroupName_cranes:
	.string "Brine Cranes$"

ChoosingHall_GroupLore_cranes:
	.string "Three cranes nested in the old\naquifer vents. When the basin\nsplit, each took a vent: ice\pin the cold seep, storm in the\npressure stack, fire in the\nslag shaft.$"

ChoosingHall_GroupName_beasts:
	.string "Rift Beasts$"

ChoosingHall_GroupLore_beasts:
	.string "Three beasts that died in the\nfirst tremor and rose from the\nash. They run the fault lines\pat night and answer to no\nTrust sensor.$"

ChoosingHall_GroupName_tide:
	.string "Tide and Bedrock$"

ChoosingHall_GroupLore_tide:
	.string "The sea and the stone that the\nbasin split between them. The\nOrder of the One Door teaches\pthat whichever is chosen\ndecides how the rift ends.$"

ChoosingHall_GroupName_sky:
	.string "Sky and Steam$"

ChoosingHall_GroupLore_sky:
	.string "Two wings above the steam\nplume. One sings the water\ndown, one burns the sky clean,\pand neither will land for a\ncrowd.$"

ChoosingHall_GroupName_origin:
	.string "The Annex Project$"

ChoosingHall_GroupLore_origin:
	.string "Built in the Trust's sealed\nAnnex 9 from a titan's\nheartbeat. It escaped the labs\pand now guards the way back\nin.$"

ChoosingHall_GroupName_plates:
	.string "The Six Plates$"

ChoosingHall_GroupLore_plates:
	.string "Six golems of slag, ice,\nsteel, storm, dragon bone and\none that holds the others\ptogether. Pellucid's bore\ncrews buried them under the\nbasin floor.$"

ChoosingHall_GroupName_dream:
	.string "Dream Pair$"

ChoosingHall_GroupLore_dream:
	.string "A pair that sleeps in the heat\nshimmer over the smelters.\nWorkers see them as two glints\pof light and call it luck.$"

ChoosingHall_GroupName_lakes:
	.string "Lake Spirits$"

ChoosingHall_GroupLore_lakes:
	.string "Three spirits of knowledge,\nemotion and will, tied to the\nthree flooded pits the Trust\pnever drained.$"

ChoosingHall_GroupName_time:
	.string "Time and Space$"

ChoosingHall_GroupLore_time:
	.string "Dialga and Palkia hold the\nbasin together. The Bore-Locks\nonly keep time because they\pare leaning on both.$"

ChoosingHall_GroupName_door:
	.string "The Thing Behind the Door$"

ChoosingHall_GroupLore_door:
	.string "Banished for its violence, it\nwaits on the far side of the\nOne Door and hates the world\pthat shut it out. The Order of\nthe One Door worships it. They\nstole its seal and mean to let\pit through.$"

ChoosingHall_GroupName_furnace:
	.string "The Furnace Titan$"

ChoosingHall_GroupLore_furnace:
	.string "The titan the Trust has been\ntapping for thirty years. It\nis not asleep. It is waiting\pfor its keepers to run out of\nslack.$"

ChoosingHall_GroupName_moon:
	.string "Moon Warden$"

ChoosingHall_GroupLore_moon:
	.string "A warden that walks the night\nshift. Miners leave offerings\nof salt at her shaft mouth.$"

ChoosingHall_GroupName_swords:
	.string "Swords of Justice$"

ChoosingHall_GroupLore_swords:
	.string "Three knights of the old\nPeatfire oath: iron, stone and\nwood. They guard the unions'\plast three safehouses and test\nanyone who comes asking.$"

ChoosingHall_GroupName_forces:
	.string "Forces of Nature$"

ChoosingHall_GroupLore_forces:
	.string "Wind, thunder and soil, as old\nas the salt flats. The rupture\nwoke them and they have been\pquarrelling over the basin\nsince.$"

ChoosingHall_GroupName_truth:
	.string "Truth and Ideals$"

ChoosingHall_GroupLore_truth:
	.string "Two dragons born from a single\nsplit in the crust, and the\nfrozen shell where they fit\ptogether. Reshiram and Zekrom\nanswer only a trainer who has\nkept faith with both.$"

ChoosingHall_GroupName_life:
	.string "Life and Death$"

ChoosingHall_GroupLore_life:
	.string "Antlers of growth, wings of\nending, and the order keeper\nthat watches the balance. They\parrive when a settlement is\nabout to be lost or saved.$"

ChoosingHall_GroupName_tapus:
	.string "The Four Tapus$"

ChoosingHall_GroupLore_tapus:
	.string "Guardians of the four vents\nthat feed the basin: storm,\nbloom, grass and tide. Each\pguards a vent the Trust has\ntried to clamp.$"

ChoosingHall_GroupName_sunmoon:
	.string "Sun and Moon$"

ChoosingHall_GroupLore_sunmoon:
	.string "A cosmic child that fell\nthrough the rift ceiling, and\nthe two forms it takes.\pNecrozma is what is left when\nthe light is taken.$"

ChoosingHall_GroupName_nullproj:
	.string "Type: Null$"

ChoosingHall_GroupLore_nullproj:
	.string "The Trust's chimera project,\nbuilt to fight the unknown.\nIts mask is the only thing\pkeeping it from tearing itself\napart.$"

ChoosingHall_GroupName_beasts_ub:
	.string "Ultra Beasts$"

ChoosingHall_GroupLore_beasts_ub:
	.string "Creatures that fell through\nthe sky and never went home.\nEach of them found a different\pcorner of the rift and made it\ntheirs.$"

ChoosingHall_GroupName_heroes:
	.string "Heroes of the Old Oath$"

ChoosingHall_GroupLore_heroes:
	.string "Sword, shield and the thing\nthat came before them both.\nThe old unions say they stand\pwith whoever holds the line.$"

ChoosingHall_GroupName_ruin:
	.string "The Four Ruins$"

ChoosingHall_GroupLore_ruin:
	.string "Four sealed treasures: wood,\nblade, vessel and flame. A\ntown elder cut them from the\pfirst Bore-Lock and buried\nthem to keep the grid from\nusing them.$"

ChoosingHall_GroupName_paradox:
	.string "Paradox Pair$"

ChoosingHall_GroupLore_paradox:
	.string "Past and future in the same\nskin. They appear where the\nrift's time slows and the\pbasin keeps what it should\nhave forgotten.$"

ChoosingHall_GroupName_treasures:
	.string "Treasures of the Tide$"

ChoosingHall_GroupLore_treasures:
	.string "Three thieves of the old canal\nand one masked mask-maker,\neach carrying a story of what\pthe Trust took from them.$"

ChoosingHall_GroupName_terapagos:
	.string "The Stellar Shell$"

ChoosingHall_GroupLore_terapagos:
	.string "A crystalline shell at the\nbottom of the deepest bore,\nthe last piece the Order needs\pbefore its third and final\nchoice.$"

ChoosingHall_GroupName_paradox_ancient:
	.string "Ancient Rage$"

ChoosingHall_GroupLore_paradox_ancient:
	.string "Six paradox legends that\nwandered out of the Annex and\npicked fights with everything\pin the basin.$"

ChoosingHall_GroupName_relics:
	.string "Mythic Relics$"

ChoosingHall_GroupLore_relics:
	.string "Wonders that appeared after\nthe Hall of Fame bell rang:\ngifts, accidents and warnings\pfrom a world that is not done\nwith the basin.$"

ChoosingHall_LegName_ARTICUNO:
	.string "Articuno 3B$"

ChoosingHall_Text_Enter_ARTICUNO:
	.string "Enter the sanctum of Articuno?\nLevel 42 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_ARTICUNO:
	.string "Call back Articuno for 50000\ndollars?$"

ChoosingHall_LegName_ZAPDOS:
	.string "Zapdos 3B$"

ChoosingHall_Text_Enter_ZAPDOS:
	.string "Enter the sanctum of Zapdos?\nLevel 42 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_ZAPDOS:
	.string "Call back Zapdos for 50000\ndollars?$"

ChoosingHall_LegName_MOLTRES:
	.string "Moltres 3B$"

ChoosingHall_Text_Enter_MOLTRES:
	.string "Enter the sanctum of Moltres?\nLevel 42 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_MOLTRES:
	.string "Call back Moltres for 50000\ndollars?$"

ChoosingHall_LegName_RAIKOU:
	.string "Raikou 4B$"

ChoosingHall_Text_Enter_RAIKOU:
	.string "Enter the sanctum of Raikou?\nLevel 46 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_RAIKOU:
	.string "Call back Raikou for 50000\ndollars?$"

ChoosingHall_LegName_ENTEI:
	.string "Entei 4B$"

ChoosingHall_Text_Enter_ENTEI:
	.string "Enter the sanctum of Entei?\nLevel 46 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_ENTEI:
	.string "Call back Entei for 50000\ndollars?$"

ChoosingHall_LegName_SUICUNE:
	.string "Suicune 4B$"

ChoosingHall_Text_Enter_SUICUNE:
	.string "Enter the sanctum of Suicune?\nLevel 46 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_SUICUNE:
	.string "Call back Suicune for 50000\ndollars?$"

ChoosingHall_LegName_LUGIA:
	.string "Lugia 6B$"

ChoosingHall_Text_Enter_LUGIA:
	.string "Enter the sanctum of Lugia?\nLevel 58 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_LUGIA:
	.string "Call back Lugia for 50000\ndollars?$"

ChoosingHall_LegName_HO_OH:
	.string "Ho-Oh 6B$"

ChoosingHall_Text_Enter_HO_OH:
	.string "Enter the sanctum of Ho-Oh?\nLevel 58 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_HO_OH:
	.string "Call back Ho-Oh for 50000\ndollars?$"

ChoosingHall_LegName_MEWTWO:
	.string "Mewtwo 8B$"

ChoosingHall_Text_Enter_MEWTWO:
	.string "Enter the sanctum of Mewtwo?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_MEWTWO:
	.string "Call back Mewtwo for 50000\ndollars?$"

ChoosingHall_LegName_REGIROCK:
	.string "Regirock 5B$"

ChoosingHall_Text_Enter_REGIROCK:
	.string "Enter the sanctum of Regirock?\nLevel 50 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_REGIROCK:
	.string "Call back Regirock for 50000\ndollars?$"

ChoosingHall_LegName_REGICE:
	.string "Regice 5B$"

ChoosingHall_Text_Enter_REGICE:
	.string "Enter the sanctum of Regice?\nLevel 50 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_REGICE:
	.string "Call back Regice for 50000\ndollars?$"

ChoosingHall_LegName_REGISTEEL:
	.string "Registeel 5B$"

ChoosingHall_Text_Enter_REGISTEEL:
	.string "Enter the sanctum of\nRegisteel? Level 50 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_REGISTEEL:
	.string "Call back Registeel for 50000\ndollars?$"

ChoosingHall_LegName_REGIELEKI:
	.string "Regieleki 6B$"

ChoosingHall_Text_Enter_REGIELEKI:
	.string "Enter the sanctum of\nRegieleki? Level 56 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_REGIELEKI:
	.string "Call back Regieleki for 50000\ndollars?$"

ChoosingHall_LegName_REGIDRAGO:
	.string "Regidrago 6B$"

ChoosingHall_Text_Enter_REGIDRAGO:
	.string "Enter the sanctum of\nRegidrago? Level 56 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_REGIDRAGO:
	.string "Call back Regidrago for 50000\ndollars?$"

ChoosingHall_LegName_REGIGIGAS:
	.string "Regigigas 7B$"

ChoosingHall_Text_Enter_REGIGIGAS:
	.string "Enter the sanctum of\nRegigigas? Level 64 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_REGIGIGAS:
	.string "Call back Regigigas for 50000\ndollars?$"

ChoosingHall_LegName_LATIAS:
	.string "Latias 5B$"

ChoosingHall_Text_Enter_LATIAS:
	.string "Enter the sanctum of Latias?\nLevel 48 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_LATIAS:
	.string "Call back Latias for 50000\ndollars?$"

ChoosingHall_LegName_LATIOS:
	.string "Latios 5B$"

ChoosingHall_Text_Enter_LATIOS:
	.string "Enter the sanctum of Latios?\nLevel 48 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_LATIOS:
	.string "Call back Latios for 50000\ndollars?$"

ChoosingHall_LegName_KYOGRE:
	.string "Kyogre 7B$"

ChoosingHall_Text_Enter_KYOGRE:
	.string "Enter the sanctum of Kyogre?\nLevel 65 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_KYOGRE:
	.string "Call back Kyogre for 50000\ndollars?$"

ChoosingHall_LegName_GROUDON:
	.string "Groudon 7B$"

ChoosingHall_Text_Enter_GROUDON:
	.string "Enter the sanctum of Groudon?\nLevel 65 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_GROUDON:
	.string "Call back Groudon for 50000\ndollars?$"

ChoosingHall_LegName_RAYQUAZA:
	.string "Rayquaza 8B$"

ChoosingHall_Text_Enter_RAYQUAZA:
	.string "Enter the sanctum of Rayquaza?\nLevel 70 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_RAYQUAZA:
	.string "Call back Rayquaza for 50000\ndollars?$"

ChoosingHall_LegName_UXIE:
	.string "Uxie 3B$"

ChoosingHall_Text_Enter_UXIE:
	.string "Enter the sanctum of Uxie?\nLevel 38 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_UXIE:
	.string "Call back Uxie for 50000\ndollars?$"

ChoosingHall_LegName_MESPRIT:
	.string "Mesprit 3B$"

ChoosingHall_Text_Enter_MESPRIT:
	.string "Enter the sanctum of Mesprit?\nLevel 38 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_MESPRIT:
	.string "Call back Mesprit for 50000\ndollars?$"

ChoosingHall_LegName_AZELF:
	.string "Azelf 3B$"

ChoosingHall_Text_Enter_AZELF:
	.string "Enter the sanctum of Azelf?\nLevel 38 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_AZELF:
	.string "Call back Azelf for 50000\ndollars?$"

ChoosingHall_LegName_DIALGA:
	.string "Dialga 8B$"

ChoosingHall_Text_Enter_DIALGA:
	.string "Enter the sanctum of Dialga?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_DIALGA:
	.string "Call back Dialga for 50000\ndollars?$"

ChoosingHall_LegName_PALKIA:
	.string "Palkia 8B$"

ChoosingHall_Text_Enter_PALKIA:
	.string "Enter the sanctum of Palkia?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_PALKIA:
	.string "Call back Palkia for 50000\ndollars?$"

ChoosingHall_LegName_GIRATINA:
	.string "Giratina 8B$"

ChoosingHall_Text_Enter_GIRATINA:
	.string "The stolen seal is broken.\nFace Giratina at level 75?$"

ChoosingHall_Text_Revive_GIRATINA:
	.string "Call back Giratina for 50000\ndollars?$"

ChoosingHall_LegName_HEATRAN:
	.string "Heatran 6B$"

ChoosingHall_Text_Enter_HEATRAN:
	.string "Enter the sanctum of Heatran?\nLevel 60 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_HEATRAN:
	.string "Call back Heatran for 50000\ndollars?$"

ChoosingHall_LegName_CRESSELIA:
	.string "Cresselia 4B$"

ChoosingHall_Text_Enter_CRESSELIA:
	.string "Enter the sanctum of\nCresselia? Level 44 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_CRESSELIA:
	.string "Call back Cresselia for 50000\ndollars?$"

ChoosingHall_LegName_COBALION:
	.string "Cobalion 4B$"

ChoosingHall_Text_Enter_COBALION:
	.string "Enter the sanctum of Cobalion?\nLevel 45 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_COBALION:
	.string "Call back Cobalion for 50000\ndollars?$"

ChoosingHall_LegName_TERRAKION:
	.string "Terrakion 4B$"

ChoosingHall_Text_Enter_TERRAKION:
	.string "Enter the sanctum of\nTerrakion? Level 45 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_TERRAKION:
	.string "Call back Terrakion for 50000\ndollars?$"

ChoosingHall_LegName_VIRIZION:
	.string "Virizion 4B$"

ChoosingHall_Text_Enter_VIRIZION:
	.string "Enter the sanctum of Virizion?\nLevel 45 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_VIRIZION:
	.string "Call back Virizion for 50000\ndollars?$"

ChoosingHall_LegName_TORNADUS:
	.string "Tornadus 5B$"

ChoosingHall_Text_Enter_TORNADUS:
	.string "Enter the sanctum of Tornadus?\nLevel 52 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_TORNADUS:
	.string "Call back Tornadus for 50000\ndollars?$"

ChoosingHall_LegName_THUNDURUS:
	.string "Thundurus 5B$"

ChoosingHall_Text_Enter_THUNDURUS:
	.string "Enter the sanctum of\nThundurus? Level 52 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_THUNDURUS:
	.string "Call back Thundurus for 50000\ndollars?$"

ChoosingHall_LegName_LANDORUS:
	.string "Landorus 5B$"

ChoosingHall_Text_Enter_LANDORUS:
	.string "Enter the sanctum of Landorus?\nLevel 52 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_LANDORUS:
	.string "Call back Landorus for 50000\ndollars?$"

ChoosingHall_LegName_RESHIRAM:
	.string "Reshiram 7B$"

ChoosingHall_Text_Enter_RESHIRAM:
	.string "Enter the sanctum of Reshiram?\nLevel 64 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_RESHIRAM:
	.string "Call back Reshiram for 50000\ndollars?$"

ChoosingHall_LegName_ZEKROM:
	.string "Zekrom 7B$"

ChoosingHall_Text_Enter_ZEKROM:
	.string "Enter the sanctum of Zekrom?\nLevel 64 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_ZEKROM:
	.string "Call back Zekrom for 50000\ndollars?$"

ChoosingHall_LegName_KYUREM:
	.string "Kyurem 7B$"

ChoosingHall_Text_Enter_KYUREM:
	.string "Enter the sanctum of Kyurem?\nLevel 66 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_KYUREM:
	.string "Call back Kyurem for 50000\ndollars?$"

ChoosingHall_LegName_XERNEAS:
	.string "Xerneas 7B$"

ChoosingHall_Text_Enter_XERNEAS:
	.string "Enter the sanctum of Xerneas?\nLevel 66 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_XERNEAS:
	.string "Call back Xerneas for 50000\ndollars?$"

ChoosingHall_LegName_YVELTAL:
	.string "Yveltal 7B$"

ChoosingHall_Text_Enter_YVELTAL:
	.string "Enter the sanctum of Yveltal?\nLevel 66 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_YVELTAL:
	.string "Call back Yveltal for 50000\ndollars?$"

ChoosingHall_LegName_ZYGARDE:
	.string "Zygarde 8B$"

ChoosingHall_Text_Enter_ZYGARDE:
	.string "Enter the sanctum of Zygarde?\nLevel 70 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_ZYGARDE:
	.string "Call back Zygarde for 50000\ndollars?$"

ChoosingHall_LegName_TAPU_KOKO:
	.string "Tapu Koko 3B$"

ChoosingHall_Text_Enter_TAPU_KOKO:
	.string "Enter the sanctum of Tapu\nKoko? Level 40 awaits, behind\na Warden.$"

ChoosingHall_Text_Revive_TAPU_KOKO:
	.string "Call back Tapu Koko for 50000\ndollars?$"

ChoosingHall_LegName_TAPU_LELE:
	.string "Tapu Lele 3B$"

ChoosingHall_Text_Enter_TAPU_LELE:
	.string "Enter the sanctum of Tapu\nLele? Level 40 awaits, behind\na Warden.$"

ChoosingHall_Text_Revive_TAPU_LELE:
	.string "Call back Tapu Lele for 50000\ndollars?$"

ChoosingHall_LegName_TAPU_BULU:
	.string "Tapu Bulu 3B$"

ChoosingHall_Text_Enter_TAPU_BULU:
	.string "Enter the sanctum of Tapu\nBulu? Level 40 awaits, behind\na Warden.$"

ChoosingHall_Text_Revive_TAPU_BULU:
	.string "Call back Tapu Bulu for 50000\ndollars?$"

ChoosingHall_LegName_TAPU_FINI:
	.string "Tapu Fini 3B$"

ChoosingHall_Text_Enter_TAPU_FINI:
	.string "Enter the sanctum of Tapu\nFini? Level 40 awaits, behind\na Warden.$"

ChoosingHall_Text_Revive_TAPU_FINI:
	.string "Call back Tapu Fini for 50000\ndollars?$"

ChoosingHall_LegName_COSMOG:
	.string "Cosmog 6B$"

ChoosingHall_Text_Enter_COSMOG:
	.string "Enter the sanctum of Cosmog?\nLevel 55 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_COSMOG:
	.string "Call back Cosmog for 50000\ndollars?$"

ChoosingHall_LegName_SOLGALEO:
	.string "Solgaleo 6B$"

ChoosingHall_Text_Enter_SOLGALEO:
	.string "Enter the sanctum of Solgaleo?\nLevel 62 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_SOLGALEO:
	.string "Call back Solgaleo for 50000\ndollars?$"

ChoosingHall_LegName_LUNALA:
	.string "Lunala 6B$"

ChoosingHall_Text_Enter_LUNALA:
	.string "Enter the sanctum of Lunala?\nLevel 62 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_LUNALA:
	.string "Call back Lunala for 50000\ndollars?$"

ChoosingHall_LegName_NECROZMA:
	.string "Necrozma 8B$"

ChoosingHall_Text_Enter_NECROZMA:
	.string "Enter the sanctum of Necrozma?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_NECROZMA:
	.string "Call back Necrozma for 50000\ndollars?$"

ChoosingHall_LegName_TYPE_NULL:
	.string "Type: Null 4B$"

ChoosingHall_Text_Enter_TYPE_NULL:
	.string "Enter the sanctum of Type:\nNull? Level 45 awaits, behind\na Warden.$"

ChoosingHall_Text_Revive_TYPE_NULL:
	.string "Call back Type: Null for 50000\ndollars?$"

ChoosingHall_LegName_NIHILEGO:
	.string "Nihilego 7B$"

ChoosingHall_Text_Enter_NIHILEGO:
	.string "Enter the sanctum of Nihilego?\nLevel 60 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_NIHILEGO:
	.string "Call back Nihilego for 50000\ndollars?$"

ChoosingHall_LegName_BUZZWOLE:
	.string "Buzzwole 7B$"

ChoosingHall_Text_Enter_BUZZWOLE:
	.string "Enter the sanctum of Buzzwole?\nLevel 60 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_BUZZWOLE:
	.string "Call back Buzzwole for 50000\ndollars?$"

ChoosingHall_LegName_PHEROMOSA:
	.string "Pheromosa 7B$"

ChoosingHall_Text_Enter_PHEROMOSA:
	.string "Enter the sanctum of\nPheromosa? Level 60 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_PHEROMOSA:
	.string "Call back Pheromosa for 50000\ndollars?$"

ChoosingHall_LegName_XURKITREE:
	.string "Xurkitree 7B$"

ChoosingHall_Text_Enter_XURKITREE:
	.string "Enter the sanctum of\nXurkitree? Level 60 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_XURKITREE:
	.string "Call back Xurkitree for 50000\ndollars?$"

ChoosingHall_LegName_CELESTEELA:
	.string "Celesteela 7B$"

ChoosingHall_Text_Enter_CELESTEELA:
	.string "Enter the sanctum of\nCelesteela? Level 60 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_CELESTEELA:
	.string "Call back Celesteela for 50000\ndollars?$"

ChoosingHall_LegName_KARTANA:
	.string "Kartana 7B$"

ChoosingHall_Text_Enter_KARTANA:
	.string "Enter the sanctum of Kartana?\nLevel 60 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_KARTANA:
	.string "Call back Kartana for 50000\ndollars?$"

ChoosingHall_LegName_GUZZLORD:
	.string "Guzzlord 7B$"

ChoosingHall_Text_Enter_GUZZLORD:
	.string "Enter the sanctum of Guzzlord?\nLevel 64 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_GUZZLORD:
	.string "Call back Guzzlord for 50000\ndollars?$"

ChoosingHall_LegName_POIPOLE:
	.string "Poipole 7B$"

ChoosingHall_Text_Enter_POIPOLE:
	.string "Enter the sanctum of Poipole?\nLevel 62 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_POIPOLE:
	.string "Call back Poipole for 50000\ndollars?$"

ChoosingHall_LegName_STAKATAKA:
	.string "Stakataka 7B$"

ChoosingHall_Text_Enter_STAKATAKA:
	.string "Enter the sanctum of\nStakataka? Level 62 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_STAKATAKA:
	.string "Call back Stakataka for 50000\ndollars?$"

ChoosingHall_LegName_BLACEPHALON:
	.string "Blacephalon 7B$"

ChoosingHall_Text_Enter_BLACEPHALON:
	.string "Enter the sanctum of\nBlacephalon? Level 62 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_BLACEPHALON:
	.string "Call back Blacephalon for\n50000 dollars?$"

ChoosingHall_LegName_KUBFU:
	.string "Kubfu 6B$"

ChoosingHall_Text_Enter_KUBFU:
	.string "Enter the sanctum of Kubfu?\nLevel 52 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_KUBFU:
	.string "Call back Kubfu for 50000\ndollars?$"

ChoosingHall_LegName_ZACIAN:
	.string "Zacian 8B$"

ChoosingHall_Text_Enter_ZACIAN:
	.string "Enter the sanctum of Zacian?\nLevel 68 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_ZACIAN:
	.string "Call back Zacian for 50000\ndollars?$"

ChoosingHall_LegName_ZAMAZENTA:
	.string "Zamazenta 8B$"

ChoosingHall_Text_Enter_ZAMAZENTA:
	.string "Enter the sanctum of\nZamazenta? Level 68 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_ZAMAZENTA:
	.string "Call back Zamazenta for 50000\ndollars?$"

ChoosingHall_LegName_ETERNATUS:
	.string "Eternatus 8B$"

ChoosingHall_Text_Enter_ETERNATUS:
	.string "Enter the sanctum of\nEternatus? Level 72 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_ETERNATUS:
	.string "Call back Eternatus for 50000\ndollars?$"

ChoosingHall_LegName_GLASTRIER:
	.string "Glastrier 7B$"

ChoosingHall_Text_Enter_GLASTRIER:
	.string "Enter the sanctum of\nGlastrier? Level 62 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_GLASTRIER:
	.string "Call back Glastrier for 50000\ndollars?$"

ChoosingHall_LegName_SPECTRIER:
	.string "Spectrier 7B$"

ChoosingHall_Text_Enter_SPECTRIER:
	.string "Enter the sanctum of\nSpectrier? Level 62 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_SPECTRIER:
	.string "Call back Spectrier for 50000\ndollars?$"

ChoosingHall_LegName_CALYREX:
	.string "Calyrex 7B$"

ChoosingHall_Text_Enter_CALYREX:
	.string "Enter the sanctum of Calyrex?\nLevel 66 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_CALYREX:
	.string "Call back Calyrex for 50000\ndollars?$"

ChoosingHall_LegName_ENAMORUS:
	.string "Enamorus 6B$"

ChoosingHall_Text_Enter_ENAMORUS:
	.string "Enter the sanctum of Enamorus?\nLevel 60 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_ENAMORUS:
	.string "Call back Enamorus for 50000\ndollars?$"

ChoosingHall_LegName_WO_CHIEN:
	.string "Wo Chien 6B$"

ChoosingHall_Text_Enter_WO_CHIEN:
	.string "Enter the sanctum of Wo Chien?\nLevel 58 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_WO_CHIEN:
	.string "Call back Wo Chien for 50000\ndollars?$"

ChoosingHall_LegName_CHIEN_PAO:
	.string "Chien Pao 6B$"

ChoosingHall_Text_Enter_CHIEN_PAO:
	.string "Enter the sanctum of Chien\nPao? Level 58 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_CHIEN_PAO:
	.string "Call back Chien Pao for 50000\ndollars?$"

ChoosingHall_LegName_TING_LU:
	.string "Ting Lu 6B$"

ChoosingHall_Text_Enter_TING_LU:
	.string "Enter the sanctum of Ting Lu?\nLevel 58 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_TING_LU:
	.string "Call back Ting Lu for 50000\ndollars?$"

ChoosingHall_LegName_CHI_YU:
	.string "Chi Yu 6B$"

ChoosingHall_Text_Enter_CHI_YU:
	.string "Enter the sanctum of Chi Yu?\nLevel 58 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_CHI_YU:
	.string "Call back Chi Yu for 50000\ndollars?$"

ChoosingHall_LegName_KORAIDON:
	.string "Koraidon 8B$"

ChoosingHall_Text_Enter_KORAIDON:
	.string "Enter the sanctum of Koraidon?\nLevel 70 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_KORAIDON:
	.string "Call back Koraidon for 50000\ndollars?$"

ChoosingHall_LegName_MIRAIDON:
	.string "Miraidon 8B$"

ChoosingHall_Text_Enter_MIRAIDON:
	.string "Enter the sanctum of Miraidon?\nLevel 70 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_MIRAIDON:
	.string "Call back Miraidon for 50000\ndollars?$"

ChoosingHall_LegName_OKIDOGI:
	.string "Okidogi 6B$"

ChoosingHall_Text_Enter_OKIDOGI:
	.string "Enter the sanctum of Okidogi?\nLevel 60 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_OKIDOGI:
	.string "Call back Okidogi for 50000\ndollars?$"

ChoosingHall_LegName_MUNKIDORI:
	.string "Munkidori 6B$"

ChoosingHall_Text_Enter_MUNKIDORI:
	.string "Enter the sanctum of\nMunkidori? Level 60 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_MUNKIDORI:
	.string "Call back Munkidori for 50000\ndollars?$"

ChoosingHall_LegName_FEZANDIPITI:
	.string "Fezandipiti 6B$"

ChoosingHall_Text_Enter_FEZANDIPITI:
	.string "Enter the sanctum of\nFezandipiti? Level 60 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_FEZANDIPITI:
	.string "Call back Fezandipiti for\n50000 dollars?$"

ChoosingHall_LegName_OGERPON:
	.string "Ogerpon 6B$"

ChoosingHall_Text_Enter_OGERPON:
	.string "Enter the sanctum of Ogerpon?\nLevel 60 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_OGERPON:
	.string "Call back Ogerpon for 50000\ndollars?$"

ChoosingHall_LegName_TERAPAGOS:
	.string "Terapagos 8B$"

ChoosingHall_Text_Enter_TERAPAGOS:
	.string "Enter the sanctum of\nTerapagos? Level 72 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_TERAPAGOS:
	.string "Call back Terapagos for 50000\ndollars?$"

ChoosingHall_LegName_WALKING_WAKE:
	.string "Walking Wake 8B$"

ChoosingHall_Text_Enter_WALKING_WAKE:
	.string "Enter the sanctum of Walking\nWake? Level 68 awaits, behind\na Warden.$"

ChoosingHall_Text_Revive_WALKING_WAKE:
	.string "Call back Walking Wake for\n50000 dollars?$"

ChoosingHall_LegName_IRON_LEAVES:
	.string "Iron Leaves 8B$"

ChoosingHall_Text_Enter_IRON_LEAVES:
	.string "Enter the sanctum of Iron\nLeaves? Level 68 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_IRON_LEAVES:
	.string "Call back Iron Leaves for\n50000 dollars?$"

ChoosingHall_LegName_GOUGING_FIRE:
	.string "Gouging Fire 8B$"

ChoosingHall_Text_Enter_GOUGING_FIRE:
	.string "Enter the sanctum of Gouging\nFire? Level 68 awaits, behind\na Warden.$"

ChoosingHall_Text_Revive_GOUGING_FIRE:
	.string "Call back Gouging Fire for\n50000 dollars?$"

ChoosingHall_LegName_RAGING_BOLT:
	.string "Raging Bolt 8B$"

ChoosingHall_Text_Enter_RAGING_BOLT:
	.string "Enter the sanctum of Raging\nBolt? Level 68 awaits, behind\na Warden.$"

ChoosingHall_Text_Revive_RAGING_BOLT:
	.string "Call back Raging Bolt for\n50000 dollars?$"

ChoosingHall_LegName_IRON_BOULDER:
	.string "Iron Boulder 8B$"

ChoosingHall_Text_Enter_IRON_BOULDER:
	.string "Enter the sanctum of Iron\nBoulder? Level 68 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_IRON_BOULDER:
	.string "Call back Iron Boulder for\n50000 dollars?$"

ChoosingHall_LegName_IRON_CROWN:
	.string "Iron Crown 8B$"

ChoosingHall_Text_Enter_IRON_CROWN:
	.string "Enter the sanctum of Iron\nCrown? Level 68 awaits, behind\na Warden.$"

ChoosingHall_Text_Revive_IRON_CROWN:
	.string "Call back Iron Crown for 50000\ndollars?$"

ChoosingHall_LegName_MEW:
	.string "Mew HoF$"

ChoosingHall_Text_Enter_MEW:
	.string "Enter the sanctum of Mew?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_MEW:
	.string "Call back Mew for 150000\ndollars?$"

ChoosingHall_LegName_CELEBI:
	.string "Celebi HoF$"

ChoosingHall_Text_Enter_CELEBI:
	.string "Enter the sanctum of Celebi?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_CELEBI:
	.string "Call back Celebi for 150000\ndollars?$"

ChoosingHall_LegName_JIRACHI:
	.string "Jirachi HoF$"

ChoosingHall_Text_Enter_JIRACHI:
	.string "Enter the sanctum of Jirachi?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_JIRACHI:
	.string "Call back Jirachi for 150000\ndollars?$"

ChoosingHall_LegName_DEOXYS:
	.string "Deoxys HoF$"

ChoosingHall_Text_Enter_DEOXYS:
	.string "Enter the sanctum of Deoxys?\nLevel 76 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_DEOXYS:
	.string "Call back Deoxys for 150000\ndollars?$"

ChoosingHall_LegName_PHIONE:
	.string "Phione HoF$"

ChoosingHall_Text_Enter_PHIONE:
	.string "Enter the sanctum of Phione?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_PHIONE:
	.string "Call back Phione for 150000\ndollars?$"

ChoosingHall_LegName_MANAPHY:
	.string "Manaphy HoF$"

ChoosingHall_Text_Enter_MANAPHY:
	.string "Enter the sanctum of Manaphy?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_MANAPHY:
	.string "Call back Manaphy for 150000\ndollars?$"

ChoosingHall_LegName_DARKRAI:
	.string "Darkrai HoF$"

ChoosingHall_Text_Enter_DARKRAI:
	.string "Enter the sanctum of Darkrai?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_DARKRAI:
	.string "Call back Darkrai for 150000\ndollars?$"

ChoosingHall_LegName_SHAYMIN:
	.string "Shaymin HoF$"

ChoosingHall_Text_Enter_SHAYMIN:
	.string "Enter the sanctum of Shaymin?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_SHAYMIN:
	.string "Call back Shaymin for 150000\ndollars?$"

ChoosingHall_LegName_ARCEUS:
	.string "Arceus HoF$"

ChoosingHall_Text_Enter_ARCEUS:
	.string "Enter the sanctum of Arceus?\nLevel 85 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_ARCEUS:
	.string "Call back Arceus for 150000\ndollars?$"

ChoosingHall_LegName_VICTINI:
	.string "Victini HoF$"

ChoosingHall_Text_Enter_VICTINI:
	.string "Enter the sanctum of Victini?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_VICTINI:
	.string "Call back Victini for 150000\ndollars?$"

ChoosingHall_LegName_KELDEO:
	.string "Keldeo HoF$"

ChoosingHall_Text_Enter_KELDEO:
	.string "Enter the sanctum of Keldeo?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_KELDEO:
	.string "Call back Keldeo for 150000\ndollars?$"

ChoosingHall_LegName_MELOETTA:
	.string "Meloetta HoF$"

ChoosingHall_Text_Enter_MELOETTA:
	.string "Enter the sanctum of Meloetta?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_MELOETTA:
	.string "Call back Meloetta for 150000\ndollars?$"

ChoosingHall_LegName_GENESECT:
	.string "Genesect HoF$"

ChoosingHall_Text_Enter_GENESECT:
	.string "Enter the sanctum of Genesect?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_GENESECT:
	.string "Call back Genesect for 150000\ndollars?$"

ChoosingHall_LegName_DIANCIE:
	.string "Diancie HoF$"

ChoosingHall_Text_Enter_DIANCIE:
	.string "Enter the sanctum of Diancie?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_DIANCIE:
	.string "Call back Diancie for 150000\ndollars?$"

ChoosingHall_LegName_HOOPA:
	.string "Hoopa HoF$"

ChoosingHall_Text_Enter_HOOPA:
	.string "Enter the sanctum of Hoopa?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_HOOPA:
	.string "Call back Hoopa for 150000\ndollars?$"

ChoosingHall_LegName_VOLCANION:
	.string "Volcanion HoF$"

ChoosingHall_Text_Enter_VOLCANION:
	.string "Enter the sanctum of\nVolcanion? Level 72 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_VOLCANION:
	.string "Call back Volcanion for 150000\ndollars?$"

ChoosingHall_LegName_MAGEARNA:
	.string "Magearna HoF$"

ChoosingHall_Text_Enter_MAGEARNA:
	.string "Enter the sanctum of Magearna?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_MAGEARNA:
	.string "Call back Magearna for 150000\ndollars?$"

ChoosingHall_LegName_MARSHADOW:
	.string "Marshadow HoF$"

ChoosingHall_Text_Enter_MARSHADOW:
	.string "Enter the sanctum of\nMarshadow? Level 72 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_MARSHADOW:
	.string "Call back Marshadow for 150000\ndollars?$"

ChoosingHall_LegName_ZERAORA:
	.string "Zeraora HoF$"

ChoosingHall_Text_Enter_ZERAORA:
	.string "Enter the sanctum of Zeraora?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_ZERAORA:
	.string "Call back Zeraora for 150000\ndollars?$"

ChoosingHall_LegName_MELTAN:
	.string "Meltan HoF$"

ChoosingHall_Text_Enter_MELTAN:
	.string "Enter the sanctum of Meltan?\nLevel 72 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_MELTAN:
	.string "Call back Meltan for 150000\ndollars?$"

ChoosingHall_LegName_MELMETAL:
	.string "Melmetal HoF$"

ChoosingHall_Text_Enter_MELMETAL:
	.string "Enter the sanctum of Melmetal?\nLevel 78 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_MELMETAL:
	.string "Call back Melmetal for 150000\ndollars?$"

ChoosingHall_LegName_ZARUDE:
	.string "Zarude HoF$"

ChoosingHall_Text_Enter_ZARUDE:
	.string "Enter the sanctum of Zarude?\nLevel 75 awaits, behind a\nWarden.$"

ChoosingHall_Text_Revive_ZARUDE:
	.string "Call back Zarude for 150000\ndollars?$"

ChoosingHall_LegName_PECHARUNT:
	.string "Pecharunt HoF$"

ChoosingHall_Text_Enter_PECHARUNT:
	.string "Enter the sanctum of\nPecharunt? Level 75 awaits,\nbehind a Warden.$"

ChoosingHall_Text_Revive_PECHARUNT:
	.string "Call back Pecharunt for 150000\ndollars?$"

ChoosingHall_Text_Need_3:
	.string "The way is shut. Come back\nwith 3 badges.$"

ChoosingHall_Text_Need_4:
	.string "The way is shut. Come back\nwith 4 badges.$"

ChoosingHall_Text_Need_5:
	.string "The way is shut. Come back\nwith 5 badges.$"

ChoosingHall_Text_Need_6:
	.string "The way is shut. Come back\nwith 6 badges.$"

ChoosingHall_Text_Need_7:
	.string "The way is shut. Come back\nwith 7 badges.$"

ChoosingHall_Text_Need_8:
	.string "The way is shut. Come back\nwith 8 badges.$"

ChoosingHall_Text_Lost:
	.string "That legend faded. See the\nArchivist if you want it back.$"

ChoosingHall_Text_Claimed:
	.string "That legend already follows you.$"

ChoosingHall_Text_NeedHallOfFame:
	.string "Only a Hall of Fame trainer may\nenter that sanctum.$"

ChoosingHall_Text_ArchivistIntro:
	.string "ARCHIVIST: Every legend that\nfades leaves a mark. I can call\nit back, for a fee.$"

ChoosingHall_Text_ArchivistNone:
	.string "Nothing has faded that you did\nnot already claim.$"

ChoosingHall_Text_Revived:
	.string "It is done. The sanctum is open\nonce more.$"

ChoosingHall_Text_NoMoney:
	.string "You do not have the fee.$"

