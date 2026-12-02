"""Legendary Codex for Pokemon Saltglass: every legendary, sub-legendary, paradox legend,
Ultra Beast and mythical, each with a sanctum, a Warden, a story group, and a gate.

Rules (all enforced by gen_legendaries.py):
  * One Sanctum map per species, reached only through the Registry in the Choosing Hall.
  * A Warden (high-level trainer with 5 Pokemon) blocks the path to the legendary.
  * The legendary is a wild battle at or above the gate's level cap. Catch it, or it is gone.
  * If it faints or is lost, it vanishes from the Sanctum. The Archivist can call it back
    for money, so a failed attempt is a setback, not a permanent loss.
  * Badge gates (and Hall of Fame for mythicals) decide when the Registry opens each Sanctum.
"""

# (group id, title, lore shown at the Registry)
GROUPS = [
    ("cranes", "Brine Cranes",
     "Three cranes nested in the old aquifer vents. When the basin split, each took a vent: ice in the cold seep, storm in the pressure stack, fire in the slag shaft."),
    ("beasts", "Rift Beasts",
     "Three beasts that died in the first tremor and rose from the ash. They run the fault lines at night and answer to no Trust sensor."),
    ("tide", "Tide and Bedrock",
     "The sea and the stone that the basin split between them. The Order of the One Door teaches that whichever is chosen decides how the rift ends."),
    ("sky", "Sky and Steam",
     "Two wings above the steam plume. One sings the water down, one burns the sky clean, and neither will land for a crowd."),
    ("origin", "The Annex Project",
     "Built in the Trust's sealed Annex 9 from a titan's heartbeat. It escaped the labs and now guards the way back in."),
    ("plates", "The Six Plates",
     "Six golems of slag, ice, steel, storm, dragon bone and one that holds the others together. Pellucid's bore crews buried them under the basin floor."),
    ("dream", "Dream Pair",
     "A pair that sleeps in the heat shimmer over the smelters. Workers see them as two glints of light and call it luck."),
    ("lakes", "Lake Spirits",
     "Three spirits of knowledge, emotion and will, tied to the three flooded pits the Trust never drained."),
    ("time", "Time and Space",
     "Dialga and Palkia hold the basin together. The Bore-Locks only keep time because they are leaning on both."),
    ("door", "The Thing Behind the Door",
     "Banished for its violence, it waits on the far side of the One Door and hates the world that shut it out. The Order of the One Door worships it. They stole its seal and mean to let it through."),
    ("furnace", "The Furnace Titan",
     "The titan the Trust has been tapping for thirty years. It is not asleep. It is waiting for its keepers to run out of slack."),
    ("moon", "Moon Warden",
     "A warden that walks the night shift. Miners leave offerings of salt at her shaft mouth."),
    ("swords", "Swords of Justice",
     "Three knights of the old Peatfire oath: iron, stone and wood. They guard the unions' last three safehouses and test anyone who comes asking."),
    ("forces", "Forces of Nature",
     "Wind, thunder and soil, as old as the salt flats. The rupture woke them and they have been quarrelling over the basin since."),
    ("truth", "Truth and Ideals",
     "Two dragons born from a single split in the crust, and the frozen shell where they fit together. Reshiram and Zekrom answer only a trainer who has kept faith with both."),
    ("life", "Life and Death",
     "Antlers of growth, wings of ending, and the order keeper that watches the balance. They arrive when a settlement is about to be lost or saved."),
    ("tapus", "The Four Tapus",
     "Guardians of the four vents that feed the basin: storm, bloom, grass and tide. Each guards a vent the Trust has tried to clamp."),
    ("sunmoon", "Sun and Moon",
     "A cosmic child that fell through the rift ceiling, and the two forms it takes. Necrozma is what is left when the light is taken."),
    ("nullproj", "Type: Null",
     "The Trust's chimera project, built to fight the unknown. Its mask is the only thing keeping it from tearing itself apart."),
    ("beasts_ub", "Ultra Beasts",
     "Creatures that fell through the sky and never went home. Each of them found a different corner of the rift and made it theirs."),
    ("heroes", "Heroes of the Old Oath",
     "Sword, shield and the thing that came before them both. The old unions say they stand with whoever holds the line."),
    ("regis", "The Three Regis Lost",
     "Rock, ice and steel keepers sealed in a vault under the salt flats. Three braille tablets above the door spell out the answer."),
    ("ruin", "The Four Ruins",
     "Four sealed treasures: wood, blade, vessel and flame. A town elder cut them from the first Bore-Lock and buried them to keep the grid from using them."),
    ("paradox", "Paradox Pair",
     "Past and future in the same skin. They appear where the rift's time slows and the basin keeps what it should have forgotten."),
    ("treasures", "Treasures of the Tide",
     "Three thieves of the old canal and one masked mask-maker, each carrying a story of what the Trust took from them."),
    ("terapagos", "The Stellar Shell",
     "A crystalline shell at the bottom of the deepest bore, the last piece the Order needs before its third and final choice."),
    ("paradox_ancient", "Ancient Rage",
     "Six paradox legends that wandered out of the Annex and picked fights with everything in the basin."),
    ("relics", "Mythic Relics",
     "Wonders that appeared after the Hall of Fame bell rang: gifts, accidents and warnings from a world that is not done with the basin."),
]

# (group, species const, level, badges required, mythic?)
# Badges 0..8 gate when the Registry opens the Sanctum. Mythical entries also need the Hall of Fame.
ROWS = [
    ("cranes", "ARTICUNO", 42, 3), ("cranes", "ZAPDOS", 42, 3), ("cranes", "MOLTRES", 42, 3),
    ("beasts", "RAIKOU", 46, 4), ("beasts", "ENTEI", 46, 4), ("beasts", "SUICUNE", 46, 4),
    ("sky", "LUGIA", 58, 6), ("sky", "HO_OH", 58, 6),
    ("origin", "MEWTWO", 72, 8),
    ("plates", "REGIROCK", 50, 5), ("plates", "REGICE", 50, 5), ("plates", "REGISTEEL", 50, 5),
    ("plates", "REGIELEKI", 56, 6), ("plates", "REGIDRAGO", 56, 6), ("plates", "REGIGIGAS", 64, 7),
    ("dream", "LATIAS", 48, 5), ("dream", "LATIOS", 48, 5),
    ("tide", "KYOGRE", 65, 7), ("tide", "GROUDON", 65, 7), ("tide", "RAYQUAZA", 70, 8),
    ("lakes", "UXIE", 38, 3), ("lakes", "MESPRIT", 38, 3), ("lakes", "AZELF", 38, 3),
    ("time", "DIALGA", 72, 8), ("time", "PALKIA", 72, 8),
    ("door", "GIRATINA", 75, 8),
    ("furnace", "HEATRAN", 60, 6),
    ("moon", "CRESSELIA", 44, 4),
    ("swords", "COBALION", 45, 4), ("swords", "TERRAKION", 45, 4), ("swords", "VIRIZION", 45, 4),
    ("forces", "TORNADUS", 52, 5), ("forces", "THUNDURUS", 52, 5), ("forces", "LANDORUS", 52, 5),
    ("truth", "RESHIRAM", 64, 7), ("truth", "ZEKROM", 64, 7), ("truth", "KYUREM", 66, 7),
    ("life", "XERNEAS", 66, 7), ("life", "YVELTAL", 66, 7), ("life", "ZYGARDE", 70, 8),
    ("tapus", "TAPU_KOKO", 40, 3), ("tapus", "TAPU_LELE", 40, 3), ("tapus", "TAPU_BULU", 40, 3), ("tapus", "TAPU_FINI", 40, 3),
    ("sunmoon", "COSMOG", 55, 6), ("sunmoon", "SOLGALEO", 62, 6), ("sunmoon", "LUNALA", 62, 6), ("sunmoon", "NECROZMA", 72, 8),
    ("nullproj", "TYPE_NULL", 45, 4),
    ("beasts_ub", "NIHILEGO", 60, 7), ("beasts_ub", "BUZZWOLE", 60, 7), ("beasts_ub", "PHEROMOSA", 60, 7),
    ("beasts_ub", "XURKITREE", 60, 7), ("beasts_ub", "CELESTEELA", 60, 7), ("beasts_ub", "KARTANA", 60, 7),
    ("beasts_ub", "GUZZLORD", 64, 7), ("beasts_ub", "POIPOLE", 62, 7), ("beasts_ub", "STAKATAKA", 62, 7),
    ("beasts_ub", "BLACEPHALON", 62, 7),
    ("heroes", "KUBFU", 52, 6), ("heroes", "ZACIAN", 68, 8), ("heroes", "ZAMAZENTA", 68, 8), ("heroes", "ETERNATUS", 72, 8),
    ("heroes", "GLASTRIER", 62, 7), ("heroes", "SPECTRIER", 62, 7), ("heroes", "CALYREX", 66, 7), ("heroes", "ENAMORUS", 60, 6),
    ("ruin", "WO_CHIEN", 58, 6), ("ruin", "CHIEN_PAO", 58, 6), ("ruin", "TING_LU", 58, 6), ("ruin", "CHI_YU", 58, 6),
    ("paradox", "KORAIDON", 70, 8), ("paradox", "MIRAIDON", 70, 8),
    ("treasures", "OKIDOGI", 60, 6), ("treasures", "MUNKIDORI", 60, 6), ("treasures", "FEZANDIPITI", 60, 6), ("treasures", "OGERPON", 60, 6),
    ("terapagos", "TERAPAGOS", 72, 8),
    ("paradox_ancient", "WALKING_WAKE", 68, 8), ("paradox_ancient", "IRON_LEAVES", 68, 8),
    ("paradox_ancient", "GOUGING_FIRE", 68, 8), ("paradox_ancient", "RAGING_BOLT", 68, 8),
    ("paradox_ancient", "IRON_BOULDER", 68, 8), ("paradox_ancient", "IRON_CROWN", 68, 8),
]

# Mythicals: 8 badges + Hall of Fame, very high level.
MYTHICAL = [
    "MEW", "CELEBI", "JIRACHI", "DEOXYS", "PHIONE", "MANAPHY", "DARKRAI", "SHAYMIN", "ARCEUS",
    "VICTINI", "KELDEO", "MELOETTA", "GENESECT", "DIANCIE", "HOOPA", "VOLCANION", "MAGEARNA",
    "MARSHADOW", "ZERAORA", "MELTAN", "MELMETAL", "ZARUDE", "PECHARUNT",
]
MYTHIC_LEVELS = {"ARCEUS": 85, "MELMETAL": 78, "DEOXYS": 76, "ZARUDE": 75, "PECHARUNT": 75}

ROWS += [("relics", s, MYTHIC_LEVELS.get(s, 72), 8) for s in MYTHICAL]
MYTHIC_SET = set(MYTHICAL)

# species constant corrections (spec name -> real SPECIES_ suffix)
ALIAS = {"FEZANDIPITI": "FEZANDIPITI", "HO_OH": "HO_OH"}

# ---- Warden teams: pools of strong, fully evolved Pokemon per type
POOL = {
    "NORMAL": ["Snorlax", "Blissey", "Tauros", "Kangaskhan", "Porygon2", "Ursaring", "Slaking"],
    "FIRE": ["Charizard", "Arcanine", "Blaziken", "Infernape", "Typhlosion", "Magmortar", "Talonflame"],
    "WATER": ["Gyarados", "Starmie", "Milotic", "Swampert", "Vaporeon", "Kingdra", "Gastrodon"],
    "ELECTRIC": ["Jolteon", "Electivire", "Manectric", "Ampharos", "Luxray", "Magnezone", "Raichu"],
    "GRASS": ["Venusaur", "Sceptile", "Roserade", "Tangrowth", "Torterra", "Leafeon", "Ludicolo"],
    "ICE": ["Glaceon", "Weavile", "Mamoswine", "Abomasnow", "Lapras", "Walrein", "Glalie"],
    "FIGHTING": ["Machamp", "Lucario", "Hitmonlee", "Conkeldurr", "Heracross", "Hariyama", "Toxicroak"],
    "POISON": ["Crobat", "Toxicroak", "Nidoking", "Muk", "Drapion", "Weezing", "Skuntank"],
    "GROUND": ["Garchomp", "Donphan", "Excadrill", "Nidoqueen", "Rhyperior", "Hippowdon", "Flygon"],
    "FLYING": ["Pidgeot", "Skarmory", "Dragonite", "Staraptor", "Altaria", "Honchkrow", "Noivern"],
    "PSYCHIC": ["Alakazam", "Espeon", "Gardevoir", "Metagross", "Slowbro", "Reuniclus", "Xatu"],
    "BUG": ["Scizor", "Heracross", "Volcarona", "Yanmega", "Forretress", "Pinsir", "Vespiquen"],
    "ROCK": ["Tyranitar", "Golem", "Rampardos", "Aggron", "Gigalith", "Probopass", "Carracosta"],
    "GHOST": ["Gengar", "Dusknoir", "Chandelure", "Mismagius", "Jellicent", "Banette", "Cofagrigus"],
    "DRAGON": ["Dragonite", "Salamence", "Hydreigon", "Haxorus", "Goodra", "Flygon", "Garchomp"],
    "DARK": ["Tyranitar", "Umbreon", "Houndoom", "Absol", "Weavile", "Honchkrow", "Krookodile"],
    "STEEL": ["Metagross", "Scizor", "Aggron", "Lucario", "Bastiodon", "Excadrill", "Magnezone"],
    "FAIRY": ["Gardevoir", "Togekiss", "Sylveon", "Clefable", "Azumarill", "Florges", "Hatterene"],
}
WARDEN_LOOK = {  # type -> (class, pic)
    "DRAGON": ("Dragon Tamer", "Dragon Tamer"), "PSYCHIC": ("Psychic", "Psychic M"),
    "GHOST": ("Hex Maniac", "Hex Maniac"), "FIGHTING": ("Black Belt", "Black Belt"),
    "ROCK": ("Ruin Maniac", "Ruin Maniac"), "GROUND": ("Ruin Maniac", "Ruin Maniac"),
}
DEFAULT_LOOK = [("Cooltrainer", "Cooltrainer M"), ("Cooltrainer", "Cooltrainer F"), ("Expert", "Expert M"), ("Expert", "Expert F")]

# Resurrection price at the Archivist (Pokedollars)
PRICE = 50000
PRICE_MYTHIC = 150000

# The Order of the One Door gifts ONE of these (level 50, needs PICK_ONE_BADGES badges). Choosing marks that sanctum Claimed.
PICK_ONE = ["HEATRAN", "GROUDON", "KYOGRE", "RESHIRAM", "ZEKROM", "XERNEAS", "YVELTAL", "SOLGALEO", "LUNALA"]
PICK_ONE_BADGES = 4
