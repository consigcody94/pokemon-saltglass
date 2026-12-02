#!/usr/bin/env python3
"""Draw and register the Siltbarrow salt-hauler train (locomotive + hopper) as overworld objects.
Idempotent: python3 tools/art/train.py"""
import os
from PIL import Image, ImageDraw

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
PIC = os.path.join(ROOT, "graphics", "object_events", "pics", "misc")
PALF = os.path.join(ROOT, "graphics", "object_events", "palettes", "sg_train.pal")
PAL = [(255, 0, 255), (20, 22, 30), (48, 52, 64), (84, 90, 104), (128, 134, 148), (180, 186, 196), (236, 238, 240),
       (120, 44, 36), (172, 70, 52), (214, 112, 70), (240, 196, 96), (60, 110, 120), (96, 160, 168), (210, 230, 228),
       (90, 70, 52), (150, 120, 88)]
K, BLACK, DK, MID, LT, LT2, WHITE, RED, RED2, ORG, YEL, TEAL, TEAL2, SALT, BRN, BRN2 = range(16)


def wheels(d, xs, y):
    for x in xs:
        d.ellipse([x - 5, y - 5, x + 5, y + 5], fill=DK, outline=BLACK)
        d.ellipse([x - 2, y - 2, x + 2, y + 2], fill=LT)


def loco():
    im = Image.new("P", (64, 64), K)
    d = ImageDraw.Draw(im)
    d.rectangle([2, 52, 61, 55], fill=BLACK)                 # frame
    d.rectangle([4, 36, 40, 52], fill=TEAL, outline=BLACK)   # boiler
    d.rectangle([4, 36, 40, 39], fill=TEAL2)
    for x in (12, 22, 32):
        d.line([x, 36, x, 52], fill=DK)
    d.rectangle([40, 26, 60, 52], fill=RED, outline=BLACK)   # cab
    d.rectangle([44, 30, 55, 38], fill=SALT, outline=BLACK)  # window
    d.rectangle([38, 22, 62, 26], fill=DK, outline=BLACK)    # roof
    d.rectangle([8, 26, 14, 36], fill=DK, outline=BLACK)     # stack
    d.rectangle([7, 24, 15, 26], fill=BLACK)
    d.ellipse([0, 12, 14, 24], fill=LT2)                     # steam
    d.ellipse([10, 6, 22, 16], fill=WHITE)
    d.rectangle([0, 44, 4, 52], fill=YEL, outline=BLACK)     # lamp/cowcatcher
    d.polygon([(0, 55), (6, 50), (6, 55)], fill=DK)
    wheels(d, (12, 26, 48), 56)
    return im


def hopper():
    im = Image.new("P", (64, 64), K)
    d = ImageDraw.Draw(im)
    d.rectangle([1, 52, 62, 55], fill=BLACK)
    d.polygon([(4, 30), (59, 30), (54, 52), (9, 52)], fill=BRN, outline=BLACK)   # hopper body
    d.rectangle([4, 30, 59, 34], fill=BRN2, outline=BLACK)
    d.polygon([(8, 30), (16, 22), (28, 26), (38, 21), (50, 25), (56, 30)], fill=SALT, outline=LT)  # salt load
    for x in (18, 32, 46):
        d.line([x, 34, x - 2, 52], fill=BLACK)
    d.text((22, 38), "SG", fill=YEL)
    wheels(d, (12, 50), 56)
    return im


def coach():
    im = Image.new("P", (64, 64), K)
    d = ImageDraw.Draw(im)
    d.rectangle([1, 52, 62, 55], fill=BLACK)                    # underframe
    d.rectangle([2, 26, 61, 51], fill=TEAL, outline=BLACK)      # body
    d.rounded_rectangle([1, 20, 62, 28], radius=4, fill=DK, outline=BLACK)   # roof
    d.line([3, 21, 60, 21], fill=MID)
    d.rectangle([3, 44, 60, 46], fill=SALT)                     # cream waist stripe
    for x0 in (10, 24, 38):                                     # lit windows
        d.rectangle([x0, 31, x0 + 10, 40], fill=YEL, outline=BLACK)
        d.line([x0 + 5, 31, x0 + 5, 40], fill=ORG)
    d.ellipse([27, 33, 31, 38], fill=BRN)                       # passenger silhouette
    for x0 in (3, 52):                                          # end doors
        d.rectangle([x0, 30, x0 + 7, 50], fill=TEAL2, outline=BLACK)
        d.rectangle([x0 + 2, 32, x0 + 5, 37], fill=YEL)
    wheels(d, (14, 50), 56)
    return im


def ferry():
    """Salt ferry, bow to the left: red hull, cream deckhouse with lit portholes, teal funnel."""
    im = Image.new("P", (64, 64), K)
    d = ImageDraw.Draw(im)
    d.polygon([(0, 40), (63, 40), (60, 56), (8, 56)], fill=RED, outline=BLACK)      # hull
    d.rectangle([4, 40, 62, 43], fill=WHITE)                                       # gunwale
    d.line([9, 52, 59, 52], fill=RED2)                                             # waterline stripe
    d.line([10, 55, 58, 55], fill=TEAL2)
    for x in (16, 28, 40, 52):                                                     # portholes
        d.ellipse([x - 2, 45, x + 2, 49], fill=YEL, outline=BLACK)
    d.rectangle([22, 26, 56, 40], fill=SALT, outline=BLACK)                        # deckhouse
    d.rectangle([20, 24, 58, 27], fill=DK, outline=BLACK)                          # deckhouse roof
    for x0 in (26, 36, 46):
        d.rectangle([x0, 30, x0 + 6, 35], fill=TEAL2, outline=BLACK)
    d.rectangle([12, 32, 22, 40], fill=SALT, outline=BLACK)                        # bridge
    d.rectangle([14, 34, 20, 37], fill=TEAL2)
    d.rectangle([44, 10, 52, 24], fill=TEAL, outline=BLACK)                        # funnel
    d.rectangle([44, 14, 52, 17], fill=WHITE)
    d.ellipse([46, 2, 58, 10], fill=LT2)                                           # smoke
    d.line([6, 30, 6, 40], fill=DK); d.line([6, 30, 14, 32], fill=DK)            # bow mast + rope
    d.line([2, 58, 18, 58], fill=TEAL2); d.line([30, 60, 50, 60], fill=TEAL2)      # wake
    return im


def save(im, name):
    flat = []
    for c in PAL:
        flat += list(c)
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.save(os.path.join(PIC, name), bits=4)


def register():
    def edit(path, anchor, add, before=True, marker=None):
        s = open(path).read()
        if (marker or add) in s:
            return
        i = s.index(anchor)
        s = s[:i] + add + s[i:] if before else s[:i + len(anchor)] + add + s[i + len(anchor):]
        open(path, "w").write(s)

    base = os.path.join(ROOT, "src", "data", "object_events")
    edit(os.path.join(base, "object_event_graphics.h"), "const u32 gObjectEventPic_CableCar[]",
         'const u32 gObjectEventPic_SgTrainLoco[] = INCGFX_U32("graphics/object_events/pics/misc/sg_train_loco.png", ".4bpp");\n'
         'const u32 gObjectEventPic_SgTrainCar[] = INCGFX_U32("graphics/object_events/pics/misc/sg_train_car.png", ".4bpp");\n'
         'const u16 gObjectEventPal_SgTrain[] = INCGFX_U16("graphics/object_events/palettes/sg_train.pal", ".gbapal");\n')
    edit(os.path.join(base, "object_event_pic_tables.h"), "static const struct SpriteFrameImage sPicTable_CableCar[] = {",
         "static const struct SpriteFrameImage sPicTable_SgTrainLoco[] = {\n    obj_frame_tiles(gObjectEventPic_SgTrainLoco),\n};\n\n"
         "static const struct SpriteFrameImage sPicTable_SgTrainCar[] = {\n    obj_frame_tiles(gObjectEventPic_SgTrainCar),\n};\n\n")
    info = ""
    for n in ("SgTrainLoco", "SgTrainCar"):
        info += (f"const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{n} = {{\n    .tileTag = TAG_NONE,\n"
                 "    .paletteTag = OBJ_EVENT_PAL_TAG_SG_TRAIN,\n    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,\n"
                 "    .size = 2048,\n    .width = 64,\n    .height = 64,\n    .paletteSlot = PALSLOT_NPC_SPECIAL,\n"
                 "    .shadowSize = SHADOW_SIZE_M,\n    .inanimate = TRUE,\n    .tracks = TRACKS_NONE,\n"
                 "    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,\n    .oam = &gObjectEventBaseOam_64x64,\n"
                 "    .subspriteTables = sOamTables_64x64,\n    .anims = sAnimTable_Inanimate,\n"
                 f"    .images = sPicTable_{n},\n}};\n\n")
    edit(os.path.join(base, "object_event_graphics_info.h"), "const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_CableCar = {", info)
    edit(os.path.join(base, "object_event_graphics_info_pointers.h"), "extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_CableCar;",
         "extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SgTrainLoco;\n"
         "extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SgTrainCar;\n")
    edit(os.path.join(base, "object_event_graphics_info_pointers.h"), "    [OBJ_EVENT_GFX_CABLE_CAR] =",
         "    [OBJ_EVENT_GFX_SG_TRAIN_LOCO] =            &gObjectEventGraphicsInfo_SgTrainLoco,\n"
         "    [OBJ_EVENT_GFX_SG_TRAIN_CAR] =             &gObjectEventGraphicsInfo_SgTrainCar,\n")
    ev = os.path.join(ROOT, "include", "constants", "event_objects.h")
    edit(ev, "    NUM_OBJ_EVENT_GFX,", "    OBJ_EVENT_GFX_SG_TRAIN_LOCO,\n    OBJ_EVENT_GFX_SG_TRAIN_CAR,\n")
    edit(ev, "#define OBJ_EVENT_PAL_TAG_CABLE_CAR", "#define OBJ_EVENT_PAL_TAG_SG_TRAIN                0x1190\n")
    # passenger coach (added later; separate edits so the loco/car entries are not duplicated)
    edit(os.path.join(base, "object_event_graphics.h"), "const u32 gObjectEventPic_CableCar[]",
         'const u32 gObjectEventPic_SgTrainCoach[] = INCGFX_U32("graphics/object_events/pics/misc/sg_train_coach.png", ".4bpp");\n')
    edit(os.path.join(base, "object_event_pic_tables.h"), "static const struct SpriteFrameImage sPicTable_CableCar[] = {",
         "static const struct SpriteFrameImage sPicTable_SgTrainCoach[] = {\n    obj_frame_tiles(gObjectEventPic_SgTrainCoach),\n};\n\n")
    edit(os.path.join(base, "object_event_graphics_info.h"), "const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_CableCar = {",
         info.replace("SgTrainLoco", "SgTrainCoach").split("const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SgTrainCar")[0])
    edit(os.path.join(base, "object_event_graphics_info_pointers.h"), "extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_CableCar;",
         "extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SgTrainCoach;\n")
    edit(os.path.join(base, "object_event_graphics_info_pointers.h"), "    [OBJ_EVENT_GFX_CABLE_CAR] =",
         "    [OBJ_EVENT_GFX_SG_TRAIN_COACH] =           &gObjectEventGraphicsInfo_SgTrainCoach,\n")
    edit(ev, "    NUM_OBJ_EVENT_GFX,", "    OBJ_EVENT_GFX_SG_TRAIN_COACH,\n")
    # salt ferry (shares the train palette)
    edit(os.path.join(base, "object_event_graphics.h"), "const u32 gObjectEventPic_CableCar[]",
         'const u32 gObjectEventPic_SgFerry[] = INCGFX_U32("graphics/object_events/pics/misc/sg_ferry.png", ".4bpp");\n')
    edit(os.path.join(base, "object_event_pic_tables.h"), "static const struct SpriteFrameImage sPicTable_CableCar[] = {",
         "static const struct SpriteFrameImage sPicTable_SgFerry[] = {\n    obj_frame_tiles(gObjectEventPic_SgFerry),\n};\n\n")
    edit(os.path.join(base, "object_event_graphics_info.h"), "const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_CableCar = {",
         info.replace("SgTrainLoco", "SgFerry").replace("SHADOW_SIZE_M", "SHADOW_SIZE_NONE").split("const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SgTrainCar")[0])
    edit(os.path.join(base, "object_event_graphics_info_pointers.h"), "extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_CableCar;",
         "extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SgFerry;\n")
    edit(os.path.join(base, "object_event_graphics_info_pointers.h"), "    [OBJ_EVENT_GFX_CABLE_CAR] =",
         "    [OBJ_EVENT_GFX_SG_FERRY] =                 &gObjectEventGraphicsInfo_SgFerry,\n")
    edit(ev, "    NUM_OBJ_EVENT_GFX,", "    OBJ_EVENT_GFX_SG_FERRY,\n")
    edit(os.path.join(ROOT, "src", "event_object_movement.c"), "    {gObjectEventPal_CableCar,",
         "    {gObjectEventPal_SgTrain,               OBJ_EVENT_PAL_TAG_SG_TRAIN},\n")


if __name__ == "__main__":
    save(loco(), "sg_train_loco.png")
    save(hopper(), "sg_train_car.png")
    save(coach(), "sg_train_coach.png")
    save(ferry(), "sg_ferry.png")
    with open(PALF, "w") as f:
        f.write("JASC-PAL\n0100\n16\n" + "".join(f"{r} {g} {b}\n" for r, g, b in PAL))
    register()
    big = Image.new("RGB", (256, 64), (90, 160, 210))
    for i, n in enumerate(("sg_train_loco.png", "sg_train_coach.png", "sg_train_car.png", "sg_ferry.png")):
        im = Image.open(os.path.join(PIC, n)).convert("RGBA")
        px = im.load()
        for y in range(64):
            for x in range(64):
                if px[x, y][:3] == (255, 0, 255):
                    px[x, y] = (0, 0, 0, 0)
        big.paste(im, (i * 64, 0), im)
    big.resize((768, 192), Image.NEAREST).save(os.path.join(os.environ.get("PREVIEW_DIR", "/private/tmp/claude-501"), "train_preview.png"))
    print("train registered")
