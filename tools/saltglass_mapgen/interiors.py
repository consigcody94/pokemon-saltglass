"""Osterra interiors on an original Porytiles tileset (gTileset_OsterraInterior, paired with gTileset_Building).

Art lives in tools/art/os_interiors.py. Every metatile is a (base, piece, cell, behaviour) key:
  base     16x16 floor/wall background chosen by the cell's position in the room
  piece    furniture cell drawn on top (or none)
  behaviour metatile behaviour (counter, PC, exit mat, escalator...)

Centers and Marts copy the vanilla rooms' collision, elevation and behaviour cell for cell
(vanilla_rooms.json) and only change the art, so nurse/heal effect/PC/escalator/shop scripts keep working.
Houses are composed from house pieces.

  python3 tools/saltglass_mapgen/interiors.py build   # catalog -> Porytiles -> data/tilesets/secondary/osterra_interior
Used at regen time by interior.py (houses) and apply_rooms() (Centers, Marts) via catalog.json.
"""
import json
import os
import random
import re
import shutil
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, "tools", "art"))
OUT = os.path.join(ROOT, "data", "tilesets", "secondary", "osterra_interior")
CATALOG = os.path.join(OUT, "catalog.json")
VR = json.load(open(os.path.join(HERE, "vanilla_rooms.json")))
NORMAL = "MB_NORMAL"
WARP_MAT = "MB_SOUTH_ARROW_WARP"

# ---------------------------------------------------------------- rooms (vanilla geometry, Osterra art)
# pieces: (name, x, y). Bases: rows < 2 are wall (0 top, 1 face); row 2 is the base row; others floor.
ROOMS = {
    "OsterraCenter1F": dict(vanilla="OldaleTown_PokemonCenter_1F", floor="tile", pieces=[
        ("c_plant", 1, 0), ("c_shelf", 2, 0), ("c_machine", 5, 0), ("c_emblem", 7, 0), ("c_pc", 10, 0), ("c_map", 11, 0),
        ("c_desk", 4, 2), ("c_desk", 8, 2), ("c_desk", 9, 2),
        ("c_counter_l", 4, 3), ("c_counter_m", 5, 3), ("c_counter_m", 6, 3), ("c_counter_m", 7, 3), ("c_counter_m", 8, 3),
        ("c_counter_r", 9, 3), ("c_stool", 1, 3), ("c_stool", 2, 3), ("c_mosaic", 5, 4), ("c_stairs_up", 0, 5),
        ("c_table", 11, 6), ("c_stool", 10, 7), ("c_mat", 6, 8)]),
    "OsterraCenter2F": dict(vanilla="OldaleTown_PokemonCenter_2F", floor="tile", pieces=[
        ("c_pillar", 3, 0), ("c_pillar", 8, 0), ("c_pillar", 12, 0), ("c_door", 5, 0), ("c_door", 9, 0),
        ("c_counter_l", 0, 3), ("c_counter_m", 1, 3), ("c_counter_m", 2, 3), ("c_counter_m", 3, 3), ("c_counter_r", 4, 3),
        ("c_desk", 5, 3), ("c_counter_l", 6, 3), ("c_counter_r", 7, 3), ("c_desk", 8, 3), ("c_desk", 9, 3),
        ("c_counter_l", 10, 3), ("c_counter_r", 11, 3), ("c_desk", 12, 3), ("c_board", 8, 4), ("c_board", 12, 4),
        ("c_stairs_down", 0, 5), ("c_potplant", 5, 9), ("c_potplant", 6, 9), ("c_potplant", 9, 9), ("c_potplant", 10, 9),
        ("c_stool", 4, 9), ("c_stool", 7, 9), ("c_stool", 8, 9), ("c_stool", 11, 9), ("c_stool", 12, 9)]),
    "OsterraMart": dict(vanilla="OldaleTown_Mart", floor="tile", pieces=[
        ("m_clock", 1, 0), ("m_wallshelf", 3, 0), ("m_counter_v", 2, 2), ("m_counter_v", 2, 3), ("m_counter_c", 2, 4),
        ("m_counter_h", 0, 4), ("m_counter_h", 1, 4), ("m_shelf", 6, 4), ("m_shelf1", 10, 4), ("m_plant", 10, 3),
        ("m_mat", 3, 7)]),
}
TEMPLATE_ROOM = {"OldaleTown_PokemonCenter_1F": "OsterraCenter1F", "OldaleTown_PokemonCenter_2F": "OsterraCenter2F",
                 "OldaleTown_Mart": "OsterraMart"}
# auto-skinned rooms: vanilla geometry, Osterra art chosen from the shape of each furniture block
AUTO = {"OsterraLab": ("LittlerootTown_ProfessorBirchsLab", "tile"), "OsterraHall": ("Route116_TunnelersRestHouse", "floor"),
        "OsterraYachtDeck": ("SSTidalCorridor", "floor"), "OsterraYachtCabins": ("SSTidalRooms", "floor")}
TEMPLATE_ROOM.update({v[0]: k for k, v in AUTO.items()})
DOORISH = ("DOOR", "WARP", "ESCALATOR", "LADDER", "STAIRS")


def vanilla_room(template):
    """(w, h, cells[y][x] = [collision, elevation, behaviour name]) for any vanilla room template."""
    import kit
    import render_tiles as RT
    m = json.load(open(os.path.join(kit.template_dir(template), "map.json")))
    l = kit._LAY[m["layout"]]
    names = _behaviour_names()
    raw = open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read()
    w, h = l["width"], l["height"]
    pa = open(os.path.join(RT.folder_for(l["primary_tileset"]), "metatile_attributes.bin"), "rb").read()
    sa = open(os.path.join(RT.folder_for(l["secondary_tileset"]), "metatile_attributes.bin"), "rb").read()
    cells = []
    for y in range(h):
        row = []
        for x in range(w):
            v = struct.unpack_from("<H", raw, (y * w + x) * 2)[0]
            mid_ = v & 0x3FF
            at, i = (pa, mid_) if mid_ < 512 else (sa, mid_ - 512)
            bh = struct.unpack_from("<H", at, i * 2)[0] & 0xFF if i * 2 + 2 <= len(at) else 0
            row.append([(v >> 10) & 3, (v >> 12) & 15, names.get(bh, NORMAL)])
        cells.append(row)
    return w, h, cells


_BN = None


def _behaviour_names():
    global _BN
    if _BN is None:
        src = open(os.path.join(ROOT, "include", "constants", "metatile_behaviors.h")).read()
        body = src[src.index("enum"):]
        body = body[body.index("{") + 1:body.index("}")]
        _BN, v = {}, -1
        for line in body.split("\n"):
            line = re.sub(r"//.*", "", line).strip().rstrip(",")
            mm = re.match(r"(MB_\w+)\s*(?:=\s*(\w+))?", line)
            if mm:
                v = int(mm.group(2), 0) if mm.group(2) else v + 1
                _BN[v] = mm.group(1)
    return _BN


def auto_cells(rname):
    template, floor = AUTO[rname]
    w, h, V = vanilla_room(template)
    wall_rows = 0
    while wall_rows < h and all(V[wall_rows][x][0] for x in range(w)):
        wall_rows += 1
    wall_rows = max(1, min(wall_rows, 3))
    cell = {}
    for y in range(h):
        for x in range(w):
            col, elev, beh = V[y][x]
            if y < wall_rows:
                base = "wall_top" if y == 0 else "wall_face"
            elif y == wall_rows:
                base = floor + "_base"
            else:
                base = floor
            cell[(x, y)] = [base, None, beh, col, elev]
    # furniture blocks: connected solid cells below the wall rows
    seen = set()
    for y in range(wall_rows, h):
        for x in range(w):
            if (x, y) in seen or not V[y][x][0]:
                continue
            blob, q = [], [(x, y)]
            seen.add((x, y))
            while q:
                cx, cy = q.pop()
                blob.append((cx, cy))
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    n = (cx + dx, cy + dy)
                    if 0 <= n[0] < w and wall_rows <= n[1] < h and n not in seen and V[n[1]][n[0]][0]:
                        seen.add(n)
                        q.append(n)
            xs, ys = [p[0] for p in blob], [p[1] for p in blob]
            bx, by, bw, bh = min(xs), min(ys), max(xs) - min(xs) + 1, max(ys) - min(ys) + 1
            edge = bx == 0 or by == wall_rows or bx + bw == w or by + bh == h
            if len(blob) >= 16:
                style = "partition"
            elif any("PC" in V[p[1]][p[0]][2] or "SHELF" in V[p[1]][p[0]][2] for p in blob):
                style = "console"
            elif bh >= 2 and bw <= 2 and edge:
                style = "cabinet"
            elif bh == 1 and bw == 1:
                style = "pot"
            else:
                style = "desk"
            for (px, py) in blob:
                if style == "partition":        # periodic texture: reuse one 2x3 tile set
                    i, j = px - bx, py - by
                    cell[(px, py)][1] = ("auto_partition_2x3", i % 2, 0 if j == 0 else (2 if j == bh - 1 else 1))
                else:
                    cell[(px, py)][1] = (f"auto_{style}_{bw}x{bh}", px - bx, py - by)
    # door-like behaviours on walls or partitions get a door drawn in
    for (x, y), c in cell.items():
        if any(k in c[2] for k in DOORISH) and c[2] != WARP_MAT and (y < wall_rows or (c[1] and "partition" in c[1][0])):
            c[1] = ("auto_door_1x1", 0, 0)
    return w, h, cell

# ---------------------------------------------------------------- houses
WALL_PIECES = ["window", "bookshelf", "dresser", "kitchen", "fireplace", "clock", "window"]
SOLID = {"window": 1, "bookshelf": 1, "dresser": 1, "kitchen": 1, "fireplace": 1, "clock": 1, "bed": 1, "table": 1,
         "chair": 0, "rug": 0, "plant": 1, "crate": 1, "mat": 0}


def base_for(x, y, w, h, floor):
    if y == 0:
        return "wall_top"
    if y == 1:
        return "wall_face"
    if y == 2:
        return floor + "_base"
    if x == 0 and floor == "floor":
        return "floor_shadow"
    return floor


# ---------------------------------------------------------------- catalog
def _piece_size(name):
    if name.startswith("auto_"):
        bw, bh = name.rsplit("_", 1)[1].split("x")
        return int(bw), int(bh)
    import os_interiors as OI
    a = OI.PIECES[name][0]()
    return a.w // 16, a.h // 16


def piece_art(name):
    import os_interiors as OI
    if name.startswith("auto_"):
        _a, style, size = name.split("_")
        bw, bh = (int(v) for v in size.split("x"))
        return OI.auto_piece(style, bw, bh).im
    return OI.PIECES[name][0]().im


def room_cells(rname):
    if rname in AUTO:
        return auto_cells(rname)
    R = ROOMS[rname]
    V = VR[R["vanilla"]]
    w, h = V["w"], V["h"]
    cell = {}
    for y in range(h):
        for x in range(w):
            col, elev, beh = V["cells"][y][x]
            cell[(x, y)] = [base_for(x, y, w, h, R["floor"]), None, beh, col, elev]
    for name, px, py in R["pieces"]:
        pw, ph = _piece_size(name)
        for j in range(ph):
            for i in range(pw):
                if (px + i, py + j) in cell:
                    cell[(px + i, py + j)][1] = (name, i, j)
    return w, h, cell


def catalog_keys():
    keys = []
    seen = set()

    def add(k):
        if k not in seen:
            seen.add(k)
            keys.append(k)
    for b in ("void", "wall_top", "wall_face", "floor", "floor_base", "floor_shadow", "tile", "tile_base"):
        add((b, None, NORMAL))
    for rname in list(ROOMS) + list(AUTO):
        w, h, cell = room_cells(rname)
        for y in range(h):
            for x in range(w):
                base, piece, beh, _c, _e = cell[(x, y)]
                add((base, piece, beh))
    # house pieces: wall pieces sit on rows 0-1, floor pieces on plain floor
    for name in WALL_PIECES + ["bed", "table", "chair", "rug", "plant", "crate", "mat"]:
        pw, ph = _piece_size(name)
        for j in range(ph):
            for i in range(pw):
                if name in WALL_PIECES:
                    base = ("wall_top", "wall_face")[j] if j < 2 else "floor"
                else:
                    base = "floor"
                add((base, (name, i, j), WARP_MAT if name == "mat" else NORMAL))
    return keys


def key_str(k):
    base, piece, beh = k
    return f"{base}|{'' if piece is None else '%s,%d,%d' % piece}|{beh}"


def load_catalog():
    return json.load(open(CATALOG))


def mid(cat, base, piece, beh):
    return cat["ids"][key_str((base, piece, beh))]


# ---------------------------------------------------------------- layouts
def _write_layout(name, w, h, rows, border_id, ldir_name=None):
    import kit
    d = os.path.join(ROOT, "data", "layouts", ldir_name or name)
    os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, "map.bin"), "wb") as f:
        for row in rows:
            f.write(struct.pack("<%dH" % w, *row))
    with open(os.path.join(d, "border.bin"), "wb") as f:
        f.write(struct.pack("<4H", *((border_id | (1 << 10) | (3 << 12)),) * 4))
    lid = "LAYOUT_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).upper()
    j = json.load(open(kit.LAYOUTS_JSON))
    entry = {"id": lid, "name": f"{name}_Layout", "width": w, "height": h, "primary_tileset": "gTileset_Building",
             "secondary_tileset": "gTileset_OsterraInterior", "border_filepath": f"data/layouts/{ldir_name or name}/border.bin",
             "blockdata_filepath": f"data/layouts/{ldir_name or name}/map.bin", "layout_version": "emerald"}
    j["layouts"] = [l for l in j["layouts"] if l["id"] != lid] + [entry]
    json.dump(j, open(kit.LAYOUTS_JSON, "w"), indent=2)
    kit._LAY[lid] = entry
    return lid


def write_rooms():
    cat = load_catalog()
    out = {}
    for rname in list(ROOMS) + list(AUTO):
        w, h, cell = room_cells(rname)
        rows = []
        for y in range(h):
            row = []
            for x in range(w):
                base, piece, beh, col, elev = cell[(x, y)]
                row.append(mid(cat, base, piece, beh) | (col << 10) | (elev << 12))
            rows.append(row)
        out[rname] = _write_layout(rname, w, h, rows, mid(cat, "void", None, NORMAL))
    return out


def apply_rooms(MAPS):
    """Centers and Marts use the Osterra room layouts (same geometry as their vanilla templates)."""
    lids = write_rooms()
    n = 0
    for m in MAPS:
        r = TEMPLATE_ROOM.get(m.get("template"))
        if r and not m.get("layout"):
            m["layout"] = lids[r]
            n += 1
    return n


def compose_house(name, seed):
    cat = load_catalog()
    rng = random.Random(seed)
    w, h = rng.randrange(10, 15), rng.randrange(8, 11)
    cells = {(x, y): [base_for(x, y, w, h, "floor"), None, NORMAL, 1 if y < 2 else 0] for y in range(h) for x in range(w)}
    used = {(x, y) for y in range(2) for x in range(w)}

    def place(name_, x0, y0):
        pw, ph = _piece_size(name_)
        if x0 < 0 or y0 < 0 or x0 + pw > w or y0 + ph > h:
            return False
        if name_ not in WALL_PIECES and any((x0 + i, y0 + j) in used for i in range(pw) for j in range(ph)):
            return False
        for j in range(ph):
            for i in range(pw):
                c = cells[(x0 + i, y0 + j)]
                c[1] = (name_, i, j)
                if name_ == "mat":
                    c[2] = WARP_MAT
                if name_ not in WALL_PIECES:
                    c[3] = SOLID[name_]
                used.add((x0 + i, y0 + j))
        return True
    # back wall: two to four wall pieces with gaps, never over the door column area
    x = rng.randrange(0, 2)
    pieces = WALL_PIECES[:]
    rng.shuffle(pieces)
    for p in pieces:
        pw, _ = _piece_size(p)
        if x + pw > w:
            break
        place(p, x, 0)
        x += pw + rng.randrange(1, 3)
    # exit mat bottom middle
    dx = w // 2 - 1
    place("mat", dx, h - 1)
    # furniture: beds, a table set, a rug, plants and storage, in varied spots
    left = rng.random() < 0.5
    place("bed", 1 if left else w - 3, 3)
    if w >= 12 and rng.random() < 0.6:
        place("bed", 4 if left else w - 6, 3)
    for _ in range(8):
        tx, ty = rng.randrange(2, w - 3), rng.randrange(4, h - 3)
        if place("table", tx, ty):
            if rng.random() < 0.8:
                place("chair", tx - 1, ty + 1)
            if rng.random() < 0.8:
                place("chair", tx + 2, ty + 1)
            break
    if rng.random() < 0.75:
        for _ in range(8):
            if place("rug", rng.randrange(1, w - 3), rng.randrange(3, h - 3)):
                break
    for cx, cy in rng.sample([(w - 1, h - 1), (1, h - 1), (w - 1, 3), (1, h - 2), (w - 1, h - 2)], 3):
        place(rng.choice(["plant", "plant", "crate"]), cx, cy)
    rows = []
    for y in range(h):
        rows.append([mid(cat, *cells[(x, y)][:3]) | (cells[(x, y)][3] << 10) | (3 << 12) for x in range(w)])
    lid = _write_layout(name, w, h, rows, mid(cat, "void", None, NORMAL))
    spots = [(x, y) for y in range(3, h - 2) for x in range(1, w - 1) if (x, y) not in used and not cells[(x, y)][3]]
    rng.shuffle(spots)
    return lid, dict(door=[(dx, h - 1), (dx + 1, h - 1)], spots=spots[:6])


# ---------------------------------------------------------------- tileset build (Porytiles)
def build():
    import os_interiors as OI
    from PIL import Image
    import porytiles_build as PB
    keys = catalog_keys()
    rows = (len(keys) + 7) // 8
    TR = PB.TRANSPARENT
    bottom = Image.new("RGBA", (128, rows * 16), TR)
    middle = Image.new("RGBA", (128, rows * 16), TR)
    bases = {n: f().im for n, f in OI.BASES.items()}
    pieces = {}
    for k, (base, piece, beh) in enumerate(keys):
        x, y = (k % 8) * 16, (k // 8) * 16
        bottom.paste(bases[base].convert("RGBA"), (x, y))
        if piece:
            name, i, j = piece
            if name not in pieces:
                pieces[name] = piece_art(name)
            crop = pieces[name].crop((i * 16, j * 16, i * 16 + 16, j * 16 + 16))
            px = crop.load()
            for yy in range(16):
                for xx in range(16):
                    if px[xx, yy][3]:
                        middle.putpixel((x + xx, y + yy), px[xx, yy][:3] + (255,))
    attrs = ["id,behavior"] + [f"{k},{beh}" for k, (_b, _p, beh) in enumerate(keys) if beh != NORMAL]
    d = PB.setup_secondary("SgInterior", "sg_interior", "gTileset_Building", "building")
    src = os.path.join(d, "porytiles_src")
    bottom.save(os.path.join(src, "bottom.png"))
    middle.save(os.path.join(src, "middle.png"))
    Image.new("RGBA", (128, rows * 16), TR).save(os.path.join(src, "top.png"))
    open(os.path.join(src, "attributes.csv"), "w").write("\n".join(attrs) + "\n")
    PB.run("compile-tileset", "gTileset_SgInterior", "--num-pals-total", "13", "--primary-pairing-mode", "manual",
           "--primary-pairing-partners", "gTileset_Building")
    b = os.path.join(d, "porytiles_bin")
    if os.path.exists(OUT):
        shutil.rmtree(OUT)
    os.makedirs(os.path.join(OUT, "palettes"))
    for f in ("tiles.png", "metatiles.bin", "metatile_attributes.bin"):
        shutil.copy(os.path.join(b, f), os.path.join(OUT, f))
    _nibble(os.path.join(OUT, "tiles.png"))
    for k in range(16):
        shutil.copy(os.path.join(b, "palettes", "%02d.pal" % k), os.path.join(OUT, "palettes", "%02d.pal" % k))
    m = open(os.path.join(OUT, "metatiles.bin"), "rb").read()
    ntiles = 1 + max((struct.unpack_from("<H", m, i)[0] & 0x3FF) - 512 for i in range(0, len(m), 2))
    json.dump({"ids": {key_str(k): 512 + i for i, k in enumerate(keys)}, "num_tiles": ntiles},
              open(CATALOG, "w"), indent=0)
    write_header(ntiles)
    print(f"osterra_interior: {len(keys)} metatiles, {ntiles} tiles")


def _nibble(path):
    """Porytiles stores palette*16+colour in the index; the game (and our tools) read only the colour."""
    from PIL import Image
    im = Image.open(path)
    pal = im.getpalette()
    out = im.point(lambda v: v & 0xF)
    out.putpalette(pal[:48] if pal else [0] * 48)
    out.save(path)


def write_header(ntiles):
    hdr = os.path.join(ROOT, "src", "data", "tilesets", "osterra_interior.h")
    pals = "\n".join('    INCGFX_U16("data/tilesets/secondary/osterra_interior/palettes/%02d.pal", ".gbapal"),' % i for i in range(16))
    open(hdr, "w").write(f"""// Auto-generated by tools/saltglass_mapgen/interiors.py. Do not edit.
const u16 ALIGNED(4) gTilesetPalettes_OsterraInterior[][16] =
{{
{pals}
}};
const u32 gTilesetTiles_OsterraInterior[] = INCGFX_U32("data/tilesets/secondary/osterra_interior/tiles.png", ".4bpp.fastSmol", "-num_tiles {ntiles} -Wnum_tiles");
const u16 gMetatiles_OsterraInterior[] = INCBIN_U16("data/tilesets/secondary/osterra_interior/metatiles.bin");
const u16 gMetatileAttributes_OsterraInterior[] = INCBIN_U16("data/tilesets/secondary/osterra_interior/metatile_attributes.bin");
const struct Tileset gTileset_OsterraInterior =
{{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_OsterraInterior,
    .palettes = gTilesetPalettes_OsterraInterior,
    .metatiles = gMetatiles_OsterraInterior,
    .metatileAttributes = gMetatileAttributes_OsterraInterior,
    .callback = NULL,
}};
""")
    tc = os.path.join(ROOT, "src", "tilesets.c")
    s = open(tc).read()
    inc = '#include "data/tilesets/osterra_interior.h"\n'
    if inc not in s:
        anchor = '#include "data/tilesets/osterra_tilesets.h"\n'
        s = s.replace(anchor, anchor + inc) if anchor in s else s + inc
        open(tc, "w").write(s)


if __name__ == "__main__":
    if sys.argv[1:] == ["build"]:
        build()
