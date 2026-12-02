#!/usr/bin/env python3
"""Saltglass player and rival sprites.

- Overworld: recolours the Brendan/May overworld palettes (every sheet: walk, run, bikes, surf,
  fishing...) to the new boy/girl designs, plus their water-reflection palettes.
- Tareq: a new 16x32 overworld NPC (OBJ_EVENT_GFX_SG_TAREQ) drawn from the walking frames with his
  own palette, and his trainer pic.
- Trainer pics: new front pics from concept art (art_brief/out/*.png|jpg), and the battle back pic
  recoloured by role and re-indexed onto the new front-pic palette (front and back share it).

Run: python3 tools/art/player_sprites.py [boy] [girl] [rival]   (default: whichever concepts exist)"""
import os
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(__file__))
import player_pics  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
G = os.path.join(ROOT, "graphics")
OWPAL = os.path.join(G, "object_events", "palettes")
ART = os.path.join(ROOT, "art_brief", "out")

# role recolours by palette index (Brendan-style and May-style palettes), None = keep
BOY = {5: (92, 98, 104), 6: (70, 76, 82), 7: (50, 54, 60), 8: (30, 32, 38), 9: (122, 84, 54),
       14: (168, 122, 82), 10: (240, 176, 64), 11: (184, 118, 40), 12: (70, 176, 168), 13: (36, 112, 114)}
GIRL = {5: (70, 160, 160), 6: (28, 80, 86), 7: (220, 104, 56), 8: (140, 54, 36), 9: (246, 172, 122),
        10: (238, 140, 84), 11: (196, 88, 48), 12: (222, 110, 44), 13: (160, 66, 30)}
TAREQ = {1: (176, 120, 84), 2: (150, 98, 66), 3: (120, 76, 50), 4: (84, 52, 36), 5: (110, 120, 132),
         6: (84, 92, 104), 7: (52, 56, 64), 8: (28, 30, 36), 9: (44, 40, 44), 14: (80, 76, 80),
         10: (236, 200, 48), 11: (176, 140, 24), 12: (60, 64, 72), 13: (40, 42, 48)}


def read_pal(p):
    L = open(p).read().split("\n")[3:19]
    return [tuple(int(v) for v in l.split()) for l in L]


def write_pal(p, cols):
    with open(p, "w") as f:
        f.write("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in cols))


def recolour(cols, roles):
    return [roles.get(i, c) for i, c in enumerate(cols)]


def reflect(cols):
    return [cols[0]] + [tuple(int(a * 0.62 + b * 0.38) for a, b in zip(c, (60, 100, 160))) for c in cols[1:]]


def orig(name):
    """Pristine copy of a file we overwrite, kept next to it as <name>.orig (first run only)."""
    o = name + ".orig"
    if not os.path.exists(o):
        import shutil
        shutil.copy(name, o)
    return o


def overworld(who, roles):
    p = os.path.join(OWPAL, f"{who}.pal")
    base = read_pal(orig(p))
    new = recolour(base, roles)
    write_pal(p, new)
    write_pal(os.path.join(OWPAL, f"{who}_reflection.pal"), reflect(new))


def back_pic(who, roles, front_pal):
    """Recolour the battle back pic by role, then index it onto the new front palette."""
    p = os.path.join(G, "trainers", "back_pics", f"{who}.png")
    src = Image.open(orig(p))
    pal = src.getpalette()[:48]
    cols = recolour([tuple(pal[i * 3:i * 3 + 3]) for i in range(16)], roles)
    def nearest(c):
        return min(range(1, 16), key=lambda k: sum((a - b) ** 2 for a, b in zip(c, front_pal[k])))
    lut = [0] + [nearest(cols[i]) for i in range(1, 16)]
    out = Image.new("P", src.size)
    flat = []
    for c in front_pal:
        flat += list(c)
    out.putpalette(flat + [0] * (768 - len(flat)))
    out.putdata([lut[v] for v in src.get_flattened_data()] if hasattr(src, "get_flattened_data") else [lut[v] for v in src.getdata()])
    out.save(p, bits=4)


def front_pic(concept, dst_png, dst_pal=None, keep=1.0):
    tmp = os.path.join(ART, "_src.png")
    Image.open(concept).convert("RGB").save(tmp)
    player_pics.convert(tmp, dst_png, keep)
    os.remove(tmp)
    im = Image.open(dst_png)
    pal = im.getpalette()[:48]
    cols = [tuple(pal[i * 3:i * 3 + 3]) for i in range(16)]
    if dst_pal:
        write_pal(dst_pal, cols)
    return cols


def concept(name):
    for ext in ("png", "jpg"):
        f = os.path.join(ART, f"{name}.{ext}")
        if os.path.exists(f):
            return f
    return None


BYRON = {5: (176, 142, 104), 6: (84, 62, 46), 7: (156, 74, 46), 8: (98, 44, 30), 9: (224, 200, 164),
         10: (204, 164, 84), 11: (140, 104, 48), 12: (150, 110, 76), 13: (108, 78, 52)}


def npc_overworld(sym, const, tag, base, roles):
    """A 16x32 NPC (OBJ_EVENT_GFX_<const>) made from <base>'s walking frames with its own palette."""
    src = Image.open(orig(os.path.join(G, "object_events", "pics", "people", base, "walking.png")))
    fname = const.lower()
    cols = recolour(read_pal(orig(os.path.join(OWPAL, f"{base}.pal"))), roles)
    flat = []
    for c in cols:
        flat += list(c)
    im = src.copy()
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.save(os.path.join(G, "object_events", "pics", "people", f"{fname}.png"), bits=4)
    write_pal(os.path.join(OWPAL, f"{fname}.pal"), cols)
    register_npc(sym, const, fname, tag)


def tareq_overworld():
    src = Image.open(orig(os.path.join(G, "object_events", "pics", "people", "brendan", "walking.png")))
    dst = os.path.join(G, "object_events", "pics", "people", "sg_tareq.png")
    cols = recolour(read_pal(orig(os.path.join(OWPAL, "brendan.pal"))), TAREQ)
    flat = []
    for c in cols:
        flat += list(c)
    im = src.copy()
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.save(dst, bits=4)
    write_pal(os.path.join(OWPAL, "sg_tareq.pal"), cols)
    register_tareq()


def register_tareq():
    register_npc("SgTareq", "SG_TAREQ", "sg_tareq", 0x1191)


def register_npc(sym, const, fname, tag):
    def edit(path, anchor, add):
        s = open(path).read()
        if add.strip().split("\n")[0] in s:
            return
        i = s.index(anchor)
        open(path, "w").write(s[:i] + add + s[i:])
    base = os.path.join(ROOT, "src", "data", "object_events")
    edit(os.path.join(base, "object_event_graphics.h"), "const u32 gObjectEventPic_CableCar[]",
         f'const u32 gObjectEventPic_{sym}[] = INCGFX_U32("graphics/object_events/pics/people/{fname}.png", ".4bpp", "-mwidth 2 -mheight 4");\n'
         f'const u16 gObjectEventPal_{sym}[] = INCGFX_U16("graphics/object_events/palettes/{fname}.pal", ".gbapal");\n')
    edit(os.path.join(base, "object_event_pic_tables.h"), "static const struct SpriteFrameImage sPicTable_CableCar[] = {",
         f"static const struct SpriteFrameImage sPicTable_{sym}[] = {{\n    overworld_ascending_frames(gObjectEventPic_{sym}, 2, 4),\n}};\n\n")
    edit(os.path.join(base, "object_event_graphics_info.h"), "const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_CableCar = {",
         f"const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{sym} = {{\n    .tileTag = TAG_NONE,\n"
         f"    .paletteTag = OBJ_EVENT_PAL_TAG_{const},\n    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,\n"
         "    .size = 256,\n    .width = 16,\n    .height = 32,\n    .paletteSlot = PALSLOT_NPC_SPECIAL,\n"
         "    .shadowSize = SHADOW_SIZE_M,\n    .inanimate = FALSE,\n    .tracks = TRACKS_FOOT,\n"
         "    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,\n    .oam = &gObjectEventBaseOam_16x32,\n"
         f"    .subspriteTables = sOamTables_16x32,\n    .anims = sAnimTable_Standard,\n    .images = sPicTable_{sym},\n}};\n\n")
    ptr = os.path.join(base, "object_event_graphics_info_pointers.h")
    edit(ptr, "extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_CableCar;",
         f"extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{sym};\n")
    edit(ptr, "    [OBJ_EVENT_GFX_CABLE_CAR] =", f"    [OBJ_EVENT_GFX_{const}] = &gObjectEventGraphicsInfo_{sym},\n")
    ev = os.path.join(ROOT, "include", "constants", "event_objects.h")
    edit(ev, "    NUM_OBJ_EVENT_GFX,", f"    OBJ_EVENT_GFX_{const},\n")
    edit(ev, "#define OBJ_EVENT_PAL_TAG_CABLE_CAR", f"#define OBJ_EVENT_PAL_TAG_{const} 0x{tag:04X}\n")
    edit(os.path.join(ROOT, "src", "event_object_movement.c"), "    {gObjectEventPal_CableCar,",
         f"    {{gObjectEventPal_{sym}, OBJ_EVENT_PAL_TAG_{const}}},\n")


def main(which):
    tp = os.path.join(G, "trainers")
    if "boy" in which and concept("boy"):
        overworld("brendan", BOY)
        orig(os.path.join(tp, "front_pics", "brendan.png")); orig(os.path.join(tp, "palettes", "brendan.pal"))
        cols = front_pic(concept("boy"), os.path.join(tp, "front_pics", "brendan.png"), os.path.join(tp, "palettes", "brendan.pal"))
        back_pic("brendan", BOY, cols)
        print("boy done")
    if "girl" in which and concept("girl"):
        overworld("may", GIRL)
        orig(os.path.join(tp, "front_pics", "may.png")); orig(os.path.join(tp, "palettes", "may.pal"))
        cols = front_pic(concept("girl"), os.path.join(tp, "front_pics", "may.png"), os.path.join(tp, "palettes", "may.pal"))
        back_pic("may", GIRL, cols)
        print("girl done")
    if "byron" in which:
        npc_overworld("SgByron", "SG_BYRON", 0x1192, "may", BYRON)
        print("byron done")
    if "rival" in which and concept("rival"):
        orig(os.path.join(tp, "front_pics", "sg_tareq.png"))
        front_pic(concept("rival"), os.path.join(tp, "front_pics", "sg_tareq.png"))
        tareq_overworld()
        print("rival done")


if __name__ == "__main__":
    main(sys.argv[1:] or ["boy", "girl", "rival"])
