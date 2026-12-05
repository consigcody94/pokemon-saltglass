"""One visible supply and one hidden find per exploration map. Slot IDs are save data: never renumber."""

SUPPLIES = {
    "SiltbarrowTown": (0, (11, 9), "POTION", (31, 22), "ANTIDOTE"),
    "SiltbarrowConservatory": (1, (18, 5), "POKE_BALL", (54, 16), "ORAN_BERRY"),
    "GorsefordTrail": (2, (9, 18), "REPEL", (19, 38), "PARALYZE_HEAL"),
    "GalenabarrowTown": (3, (27, 9), "ESCAPE_ROPE", (32, 19), "GREAT_BALL"),
    "GalenaSeamCavern": (4, (16, 6), "SUPER_POTION", (31, 20), "HARD_STONE"),
    "PumiceTerrace": (5, (15, 8), "BURN_HEAL", (48, 14), "CHARCOAL"),
    "CobaltreachTown": (6, (6, 12), "GREAT_BALL", (26, 9), "ETHER"),
    "OsterraRoute3": (7, (13, 16), "SUPER_REPEL", (16, 33), "PEARL"),
    "Talclock": (8, (19, 31), "DIVE_BALL", (34, 21), "MYSTIC_WATER"),
    "OsterraRoute4": (9, (15, 8), "NET_BALL", (45, 16), "BIG_MUSHROOM"),
    "Sedgelanding": (10, (12, 11), "FULL_HEAL", (23, 12), "MIRACLE_SEED"),
    "OsterraRoute5": (11, (15, 9), "HYPER_POTION", (39, 16), "REVIVE"),
    "Marlmills": (12, (22, 12), "MAGNET", (47, 26), "MAX_ETHER"),
    "OsterraRoute8": (13, (15, 8), "ULTRA_BALL", (45, 14), "THUNDER_STONE"),
    "Sedgefell": (14, (24, 10), "ICE_HEAL", (19, 17), "NEVER_MELT_ICE"),
    "OsterraRoute9": (15, (11, 16), "MAX_REPEL", (20, 32), "ICE_STONE"),
    "Loamcut": (16, (26, 14), "MAX_POTION", (9, 10), "METAL_COAT"),
    "SlagRoad": (17, (9, 13), "FULL_RESTORE", (21, 26), "FIRE_STONE"),
    "Pyritehollow": (18, (22, 22), "TIMER_BALL", (30, 26), "NUGGET"),
    "OsterraRoute6": (19, (9, 12), "DUSK_BALL", (18, 33), "STAR_PIECE"),
    "PellucidHall": (20, (30, 9), "LUXURY_BALL", (9, 8), "PP_UP"),
    "Drossmouth": (21, (18, 26), "DUSK_BALL", (19, 13), "SPELL_TAG"),
    "Basaltholm": (22, (22, 31), "NET_BALL", (23, 13), "BIG_PEARL"),
    "Gypsumwick": (23, (16, 16), "MAX_REPEL", (27, 17), "MOON_STONE"),
    "OsterraSeaWest": (24, (11, 6), "DIVE_BALL", (51, 37), "HEART_SCALE"),
    "OsterraSeaSouth": (25, (14, 14), "MAX_REVIVE", (51, 37), "WATER_STONE"),
    "OsterraSeaEast": (26, (14, 16), "ULTRA_BALL", (51, 37), "BIG_PEARL"),
    "RiftDescent": (27, (11, 11), "MAX_POTION", (21, 15), "ELIXIR"),
    "SaltglassSubBasin": (28, (10, 4), "FULL_RESTORE", (21, 14), "MAX_ETHER"),
    "VictoryRoad": (29, (5, 14), "MAX_REVIVE", (14, 29), "RARE_CANDY"),
}


def place(m):
    """Return the item script. Append objects last to keep local NPC IDs stable."""
    if m["name"] not in SUPPLIES:
        return ""
    slot, (x, y), item, (hx, hy), hidden = SUPPLIES[m["name"]]
    occupied = {(e["x"], e["y"]) for key in ("object_events", "coord_events", "bg_events", "warp_events") for e in m[key]}
    if occupied.intersection(((x, y), (hx, hy))):
        raise ValueError(f"{m['name']}: field supply overlaps another event")
    label = m["name"] + "_EventScript_FieldSupply"
    m["object_events"].append(dict(graphics_id="OBJ_EVENT_GFX_ITEM_BALL", x=x, y=y, elevation=3,
        movement_type="MOVEMENT_TYPE_NONE", movement_range_x=0, movement_range_y=0,
        trainer_type="TRAINER_TYPE_NONE", trainer_sight_or_berry_tree_id="0", script=label,
        flag=f"FLAG_UNUSED_0x{0x4B8 + slot:03X}"))
    m["bg_events"].append(dict(type="hidden_item", x=hx, y=hy, elevation=3, item="ITEM_" + hidden,
        flag=f"FLAG_UNUSED_0x{0x264 + slot:03X}", quantity="1", underfoot=False))
    return f"\n{label}::\n\tfinditem ITEM_{item}\n\tend\n"
