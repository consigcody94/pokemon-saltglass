#!/usr/bin/env python3
"""Compile Osterra's building art with Porytiles into data/tilesets/secondary/osterra_buildings/.

Porytiles works on a throwaway mini-project (WS) so it never rewrites the game's C sources:
  1. copy the files Porytiles reads (fieldmap headers, tileset headers, vanilla General primary),
  2. register an empty secondary gTileset_SgBuildings paired with gTileset_General and import both,
  3. write its porytiles_src: middle.png = graphics/osterra/buildings/middle.png (tools/art/os_buildings.py),
     bottom.png = General's grass under every building cell (so towns keep their own grass colour),
     attributes.csv = doors get MB_NON_ANIMATED_DOOR,
  4. compile into secondary palettes 6-10 (rails/station keep 11/12 in Siltbarrow),
  5. copy tiles.png, metatiles.bin, metatile_attributes.bin, palettes/06-10.pal and cells.json to the repo.
Needs porytiles 2.x (/Volumes/USB/tools/bin/porytiles).  Run: python3 tools/saltglass_mapgen/porytiles_build.py
"""
import json
import os
import shutil
import subprocess

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
WS = os.environ.get("SG_PORYTILES_WS", "/Volumes/USB/cache/saltglass_porytiles")
PT = os.environ.get("PORYTILES", "/Volumes/USB/tools/bin/porytiles")
ART = os.path.join(ROOT, "graphics", "osterra", "buildings")
OUT = os.path.join(ROOT, "data", "tilesets", "secondary", "osterra_buildings")
TRANSPARENT = (255, 0, 254, 255)
CONFIG = """fieldmap:
  metatile_attribute_size: 2
tileset:
  extrinsic_transparency: [255, 0, 254]
  animations:
    palette_resolution_strategy: palette-00
    key_frame_resolution_strategy: mangle
    wire_anim_code: false
"""


def run(*args):
    r = subprocess.run([PT, *args, "-C", WS], capture_output=True, text=True)
    if r.returncode:
        tail = "\n".join(l for l in (r.stdout + r.stderr).splitlines() if l.strip("│ "))[-3000:]
        raise SystemExit(f"porytiles {' '.join(args)} failed:\n{tail}")
    return r.stdout


def _workspace():
    if os.path.exists(WS):
        shutil.rmtree(WS)
    for rel in ("include/fieldmap.h", "include/global.fieldmap.h", "include/tileset_anims.h", "src/fieldmap.c",
                "src/tileset_anims.c", "src/graphics.c", "src/data/tilesets/headers.h", "src/data/tilesets/graphics.h",
                "src/data/tilesets/metatiles.h", "include/constants/metatile_behaviors.h"):
        os.makedirs(os.path.dirname(os.path.join(WS, rel)), exist_ok=True)
        shutil.copy(os.path.join(ROOT, rel), os.path.join(WS, rel))
    os.makedirs(os.path.join(WS, "porytiles"))
    open(os.path.join(WS, "porytiles", "config.yaml"), "w").write(CONFIG)


def setup_secondary(sym, folder, primary_sym, primary_folder):
    """Fresh workspace with the vanilla primary imported and an empty stub secondary gTileset_<sym>
    paired with it; returns the secondary's folder (its porytiles_src is ready to be overwritten)."""
    _workspace()
    shutil.copytree(os.path.join(ROOT, "data", "tilesets", "primary", primary_folder),
                    os.path.join(WS, "data", "tilesets", "primary", primary_folder))
    d = os.path.join(WS, "data", "tilesets", "secondary", folder)
    os.makedirs(os.path.join(d, "palettes"))
    im = Image.new("P", (128, 8), 0)
    im.putpalette([0, 0, 0] * 256)
    im.save(os.path.join(d, "tiles.png"))
    open(os.path.join(d, "metatiles.bin"), "wb").write(bytes(16))
    open(os.path.join(d, "metatile_attributes.bin"), "wb").write(bytes(2))
    for i in range(16):
        open(os.path.join(d, "palettes", "%02d.pal" % i), "w").write("JASC-PAL\n0100\n16\n" + "0 0 0\n" * 16)
    t = os.path.join(WS, "src", "data", "tilesets")
    with open(os.path.join(t, "graphics.h"), "a") as f:
        f.write(f'\nconst u32 gTilesetTiles_{sym}[] = INCGFX_U32("data/tilesets/secondary/{folder}/tiles.png", '
                f'".4bpp.fastSmol", "-num_tiles 1 -Wnum_tiles");\n\nconst u16 gTilesetPalettes_{sym}[][16] =\n{{\n'
                + "".join(f'    INCGFX_U16("data/tilesets/secondary/{folder}/palettes/%02d.pal", ".gbapal"),\n' % i for i in range(16))
                + "};\n")
    with open(os.path.join(t, "metatiles.h"), "a") as f:
        f.write(f'\nconst u16 gMetatiles_{sym}[] = INCBIN_U16("data/tilesets/secondary/{folder}/metatiles.bin");\n'
                f'const u16 gMetatileAttributes_{sym}[] = INCBIN_U16("data/tilesets/secondary/{folder}/metatile_attributes.bin");\n')
    with open(os.path.join(t, "headers.h"), "a") as f:
        f.write(f"\nconst struct Tileset gTileset_{sym} =\n{{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n"
                f"    .tiles = gTilesetTiles_{sym},\n    .palettes = gTilesetPalettes_{sym},\n"
                f"    .metatiles = gMetatiles_{sym},\n    .metatileAttributes = gMetatileAttributes_{sym},\n"
                "    .callback = NULL,\n};\n")
    run("import-tileset", primary_sym)
    run("import-tileset", f"gTileset_{sym}", "--primary-pairing-mode", "manual", "--primary-pairing-partners", primary_sym)
    return d


def setup():
    return setup_secondary("SgBuildings", "sg_buildings", "gTileset_General", "general")


def write_src(d):
    src = os.path.join(d, "porytiles_src")
    art = Image.open(os.path.join(ART, "middle.png")).convert("RGBA")
    cells = json.load(open(os.path.join(ART, "cells.json")))["cells"]
    gen_mid = Image.open(os.path.join(WS, "data", "tilesets", "primary", "general", "porytiles_src", "middle.png")).convert("RGBA")
    grass = gen_mid.crop((16, 0, 32, 16))                       # General metatile 1 (plain grass)
    W, H = 128, art.height
    bottom = Image.new("RGBA", (W, H), TRANSPARENT)
    middle = Image.new("RGBA", (W, H), TRANSPARENT)
    top = Image.new("RGBA", (W, H), TRANSPARENT)
    rows = ["id,behavior"]
    for name, c in cells.items():
        ox, oy = c["origin"]
        for j in range(c["h"]):
            for i in range(c["w"]):
                bottom.paste(grass, ((ox + i) * 16, (oy + j) * 16))
        dx, dy = c["door"]
        rows.append(f"{(oy + dy) * 8 + ox + dx},MB_NON_ANIMATED_DOOR")
    px = art.load()
    for y in range(H):
        for x in range(W):
            if px[x, y][3]:
                middle.putpixel((x, y), px[x, y][:3] + (255,))
    bottom.save(os.path.join(src, "bottom.png"))
    middle.save(os.path.join(src, "middle.png"))
    top.save(os.path.join(src, "top.png"))
    open(os.path.join(src, "attributes.csv"), "w").write("\n".join(rows) + "\n")
    return cells


def main():
    d = setup()
    cells = write_src(d)
    run("compile-tileset", "gTileset_SgBuildings", "--num-pals-total", "11", "--primary-pairing-mode", "manual",
        "--primary-pairing-partners", "gTileset_General")
    if os.path.exists(OUT):
        shutil.rmtree(OUT)
    os.makedirs(os.path.join(OUT, "palettes"))
    b = os.path.join(d, "porytiles_bin")
    for f in ("tiles.png", "metatiles.bin", "metatile_attributes.bin"):
        shutil.copy(os.path.join(b, f), os.path.join(OUT, f))
    for k in range(6, 11):
        shutil.copy(os.path.join(b, "palettes", "%02d.pal" % k), os.path.join(OUT, "palettes", "%02d.pal" % k))
    import struct
    m = open(os.path.join(OUT, "metatiles.bin"), "rb").read()
    used = {struct.unpack_from("<H", m, i)[0] >> 12 for i in range(0, len(m), 2)
            if struct.unpack_from("<H", m, i)[0] & 0x3FF >= 512}
    assert used <= set(range(6, 11)), f"buildings must use secondary palettes 6-10, used {sorted(used)}"
    shutil.copy(os.path.join(ART, "cells.json"), os.path.join(OUT, "cells.json"))
    ntiles = 1 + max((struct.unpack_from("<H", m, i)[0] & 0x3FF) - 512 for i in range(0, len(m), 2))
    nmeta = os.path.getsize(os.path.join(OUT, "metatiles.bin")) // 16
    print(f"osterra_buildings: {nmeta} metatiles, tile sheet {ntiles} slots")


if __name__ == "__main__":
    main()
