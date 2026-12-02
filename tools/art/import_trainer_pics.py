#!/usr/bin/env python3
"""Turn Colab SDXL portraits into GBA trainer front pics and register them.

For each character: pick the variant whose figure is a single large blob (not a sprite sheet),
crop to the figure, fit into 64x64, quantize to 15 colors + transparent index 0, write
graphics/trainers/front_pics/sg_<name>.png, and register TRAINER_PIC_SG_<NAME>.
Usage: python3 tools/art/import_trainer_pics.py <dir with name_0.png name_1.png ...>
"""
import glob
import os
import re
import sys

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "graphics", "trainers", "front_pics")
CONST = os.path.join(ROOT, "include", "constants", "trainers.h")
GFX = os.path.join(ROOT, "src", "data", "graphics", "trainers.h")
KEY = (99, 255, 99)  # transparent key colour (palette index 0)


def mask_of(im):
    w, h = im.size
    px = im.load()
    bg = px[2, 2]
    m = Image.new("L", im.size, 0)
    mp = m.load()
    for y in range(h):
        for x in range(w):
            r, g, b = px[x, y]
            if abs(r - bg[0]) + abs(g - bg[1]) + abs(b - bg[2]) > 60:
                mp[x, y] = 255
    return m


def blob_score(im):
    small = im.convert("RGB").resize((128, 128))
    m = mask_of(small)
    bbox = m.getbbox()
    if not bbox:
        return 0
    filled = sum(1 for v in m.getdata() if v)
    bw, bh = bbox[2] - bbox[0], bbox[3] - bbox[1]
    # a single standing figure: tall bbox, moderate fill, not spanning the whole canvas width
    return (bh / 128) * (1 - abs(bw / 128 - 0.45)) * (filled / (bw * bh + 1))


def convert(src, dst):
    im = Image.open(src).convert("RGB")
    small = im.resize((256, 256), Image.LANCZOS)
    m = mask_of(small)
    bbox = m.getbbox() or (0, 0, 256, 256)
    fig = small.crop(bbox)
    fm = m.crop(bbox)
    scale = 60 / max(fig.size)
    nw, nh = max(1, round(fig.size[0] * scale)), max(1, round(fig.size[1] * scale))
    fig = fig.resize((nw, nh), Image.LANCZOS)
    fm = fm.resize((nw, nh), Image.NEAREST)
    canvas = Image.new("RGB", (64, 64), KEY)
    ox, oy = (64 - nw) // 2, 64 - nh - 1
    canvas.paste(fig, (ox, oy), fm)
    # quantize figure colours to 15, keep the key colour at index 0
    q = canvas.quantize(colors=16, method=Image.MEDIANCUT)
    pal = q.getpalette()[:48]
    cols = [tuple(pal[i * 3:i * 3 + 3]) for i in range(16)]
    key_i = min(range(16), key=lambda i: sum(abs(a - b) for a, b in zip(cols[i], KEY)))
    order = [key_i] + [i for i in range(16) if i != key_i]
    remap = {old: new for new, old in enumerate(order)}
    out = Image.new("P", (64, 64))
    newpal = []
    for old in order:
        newpal += list(cols[old])
    out.putpalette(newpal + [0] * (768 - len(newpal)))
    out.putdata([remap[p] for p in q.getdata()])
    out.save(dst, bits=4)


def register(names):
    c = open(CONST).read()
    g = open(GFX).read()
    for n in names:
        const = f"TRAINER_PIC_SG_{n.upper()}"
        sym = "Sg" + "".join(w.capitalize() for w in n.split("_"))
        if const not in c:
            c = c.replace("    TRAINER_PIC_COUNT,", f"    {const},\n    TRAINER_PIC_COUNT,", 1)
        if f"gTrainerFrontPic_{sym}[]" not in g:
            decl = (f'const u32 gTrainerFrontPic_{sym}[] = INCGFX_U32("graphics/trainers/front_pics/sg_{n}.png", ".4bpp.smol");\n'
                    f'const u16 gTrainerPalette_{sym}[] = INCGFX_U16("graphics/trainers/front_pics/sg_{n}.png", ".gbapal");\n')
            anchor = "const u32 gTrainerFrontPic_LeaderRoxanne[]"
            g = g.replace(anchor, decl + anchor, 1)
            entry = (f"    [{const}] =\n    {{\n        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_{sym}, gTrainerPalette_{sym}),\n    }},\n")
            i = g.rstrip().rfind("};")
            g = g[:i] + entry + g[i:]
    open(CONST, "w").write(c)
    open(GFX, "w").write(g)


def main(d):
    by = {}
    for f in glob.glob(os.path.join(d, "*_[0-9].png")):
        n = re.sub(r"_\d\.png$", "", os.path.basename(f))
        by.setdefault(n, []).append(f)
    done = []
    for n, files in sorted(by.items()):
        best = max(files, key=lambda f: blob_score(Image.open(f)))
        convert(best, os.path.join(OUT, f"sg_{n}.png"))
        done.append(n)
    register(done)
    print("imported:", ", ".join(done))


if __name__ == "__main__":
    main(sys.argv[1])
