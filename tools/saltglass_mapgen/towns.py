"""Hand-designed Osterra town layouts built with kit.Canvas (no vanilla town layouts).

Each compose_* returns (layout_id, info) where info has door coordinates, gap positions and spots
for NPCs. Run directly to (re)build the layouts:  python3 tools/saltglass_mapgen/towns.py
"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import kit  # noqa: E402

STARTER_ORDER = [  # 9 regions x (grass, fire, water)
    ("BULBASAUR", "CHARMANDER", "SQUIRTLE"), ("CHIKORITA", "CYNDAQUIL", "TOTODILE"),
    ("TREECKO", "TORCHIC", "MUDKIP"), ("TURTWIG", "CHIMCHAR", "PIPLUP"),
    ("SNIVY", "TEPIG", "OSHAWOTT"), ("CHESPIN", "FENNEKIN", "FROAKIE"),
    ("ROWLET", "LITTEN", "POPPLIO"), ("GROOKEY", "SCORBUNNY", "SOBBLE"),
    ("SPRIGATITO", "FUECOCO", "QUAXLY"),
]
REGION_NAMES = ["KANTO", "JOHTO", "HOENN", "SINNOH", "UNOVA", "KALOS", "ALOLA", "GALAR", "PALDEA"]


def compose_siltbarrow():
    """Salt-flat survey town: Siltbarrow Halt station in the south-east (building, platform, buffer
    stop, one track running off the east edge), plaza with a brine pool in the middle, Field Station
    to the north-west, Conservatory gate west, Trust checkpoint north. 44 wide so the track runs past
    the camera's reach and the arriving train comes in from offscreen."""
    import rails
    import station
    W = 44
    c = kit.Canvas(W, 28, seed=101)
    c.border(gaps=[("N", 16, 2), ("W", 13, 2), ("E", 24, 2)])
    # roads: north gate -> plaza -> west gate; plaza -> station platform
    c.road([(16, 0), (16, 12)])
    c.road([(0, 13), (24, 13)])
    c.road([(22, 13), (22, 21)])
    c.path_rect(13, 10, 21, 16)            # town plaza
    # buildings
    c.stamp("lab", 3, 4, "station")         # Byron Field Station (7x5)
    c.road([(7, 9), (7, 13)])
    c.stamp("center", 19, 4, "center")
    c.road([(20, 8), (20, 10)])
    c.stamp("mart", 25, 4, "mart")
    c.road([(26, 8), (26, 12)])
    c.road([(21, 11), (27, 11)])
    c.stamp("house_tall", 4, 17, "bunkhouse")   # surveyor bunkhouse
    c.road([(7, 22), (7, 24)])
    c.road([(7, 24), (22, 24)])
    c.stamp("house_small", 12, 19, "tareq")
    c.road([(13, 23), (13, 24)])
    c.stamp("house_wide", 27, 13, "resident")
    # Siltbarrow Halt: station house, platform, track, buffer stop, fence
    def put(x, y, name, coll):
        c.put(x, y, station.ID[name], collision=coll)
        c.blocked.add((x, y))
    for j in range(station.BLD_H):
        for i in range(station.BLD_W):
            door = (i == station.DOOR_COL and j == station.BLD_H - 1)
            put(24 + i, 18 + j, f"bld_{i}_{j}", 0 if door else 1)
    c.doors["halt"] = (24 + station.DOOR_COL, 18 + station.BLD_H - 1)
    for x in range(24, 34):
        put(x, 22, "platform", 0)
        put(x, 23, "edge", 0)
    put(32, 22, "bench_l", 1)
    put(33, 22, "bench_r", 1)
    put(24, 24, "buffer", 1)
    for x in range(25, W):
        c.put(x, 24, rails.RAIL, collision=1)
        c.blocked.add((x, 24))
    for x in range(24, W):
        put(x, 25, "fence", 1)
    # salt-scrub wood closing off the east strip the track runs through
    c.forest(32, 2, W - 2, 22, density=1.0)
    c.forest(34, 22, W - 2, 24, density=1.0)
    # brine pool in the plaza and flower beds
    c.pond(17, 14, 4, 2)
    c.flower_patches(3)
    for x, y in ((15, 9), (21, 21), (9, 12)):
        c.sign(x, y)
    lid = c.save("SiltbarrowTown", "gTileset_OsterraSiltGeneral", "gTileset_OsterraSiltPetalburg")
    return lid, dict(doors=c.doors, north_gap=16, west_gap=13, halt=(31, 22), canvas=c)


def compose_conservatory():
    """Starter Conservatory: 27 pens (9 regions x grass/fire/water) in a walled garden west of town.
    Region columns are 7 tiles apart so at most ~6 starters are on screen at once: each species
    sprite needs its own palette and the GBA has only 16 sprite palette slots."""
    import station
    STEP = 7
    W = 4 + 9 * STEP + 6
    c = kit.Canvas(W, 22, seed=202)
    c.border(gaps=[("E", 13, 2)])
    c.road([(W - 8, 13), (W - 1, 13)])      # entrance from town
    c.path_rect(4, 3, W - 5, 4)             # north promenade
    c.path_rect(4, 17, W - 5, 18)           # south promenade
    pens = {}
    for i, trio in enumerate(STARTER_ORDER):
        x = 4 + i * STEP
        c.path_rect(x, 3, x + 1, 18)        # aisle beside the pens
        for r, sp in enumerate(trio):
            py = 6 + r * 4
            pens[sp] = (x + 2, py + 1)
            if r == 2:
                # water starters stand on grass in front of a little pool (never on the water,
                # or the player cannot talk to them)
                c.pond(x + 2, py - 1, 2, 1)
            elif r == 1:
                for j in range(3):          # fire starters on scorched ground
                    for k in range(2):
                        c.put(x + 2 + k, py + j, station.ID["scorch"])
                        c.blocked.add((x + 2 + k, py + j))
            else:
                for j in range(3):          # grass starters in tall grass
                    for k in range(2):
                        c.put(x + 2 + k, py + j, kit.TALL)
                        c.blocked.add((x + 2 + k, py + j))
        # planted bed between region columns
        if i < 8:
            c.forest(x + 4, 6, x + 7, 16, density=0.6)
    c.path_rect(W - 6, 3, W - 5, 18)        # east aisle joins the entrance road
    for i in range(9):
        c.sign(4 + i * STEP + 2, 5)         # region placard above each column
    lid = c.save("SiltbarrowConservatory", "gTileset_OsterraSiltGeneral", "gTileset_OsterraSiltPetalburg")
    return lid, dict(pens=pens, east_gap=13, canvas=c)


if __name__ == "__main__":
    for f in (compose_siltbarrow, compose_conservatory):
        lid, info = f()
        print(lid, {k: v for k, v in info.items() if k != "canvas"})
