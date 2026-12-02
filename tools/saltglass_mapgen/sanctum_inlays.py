"""Saltglass stonework: original inlaid floor motifs for the legendary chambers.
Append-only cave art; existing cave metatile IDs, collision and animation stay intact.
"""
from pathlib import Path
import struct
from PIL import Image, ImageDraw

FIRST_TILE, FIRST_META = 432, 414
SIGNS = ('tide','ember','root','star','vault','door')
FAMILIES = {'lakes':'tide','brine':'tide','tide':'tide','furnace':'ember','sunmoon':'star','time':'star','door':'door',
            'life':'root','treasures':'root','ruin':'vault','origin':'vault','forces':'tide','sky':'star','dream':'star'}
def motif(kind):
    im=Image.new('P',(16,16),0);d=ImageDraw.Draw(im)
    if kind=='edge':
        d.line([(0,7),(4,7),(6,5),(11,5),(13,7),(15,7)],fill=5)
        d.line([(0,8),(4,8),(6,6),(10,6)],fill=2);d.point((12,7),1)
    else:
        d.polygon([(7,0),(15,7),(8,15),(0,8)],fill=6,outline=7)
        d.line([(1,8),(7,2),(13,7)],fill=3)
        if kind=='tide':
            for y in (6,9):d.line([(3,y+1),(6,y+1),(8,y-1),(10,y-1),(12,y)],fill=1)
        elif kind=='ember':
            d.polygon([(8,3),(7,7),(5,6),(5,10),(8,12),(11,8),(10,6),(9,8)],fill=10);d.line([(8,8),(7,10),(8,11)],fill=1)
        elif kind=='root':
            d.line([(8,12),(8,6),(10,4)],fill=1);d.line([(8,9),(4,6)],fill=2);d.line([(8,9),(12,6)],fill=2)
        elif kind=='star':
            d.polygon([(8,3),(9,7),(12,8),(9,9),(8,12),(7,9),(4,8),(7,7)],fill=1)
        elif kind=='door':
            d.rectangle((5,4,10,11),fill=7,outline=10);d.line((6,5,6,10),fill=1);d.point((9,8),2)
        else:
            d.rectangle((5,5,10,10),outline=1);d.rectangle((7,7,8,8),fill=10)
    return im
def install(root):
    p=Path(root)/'data/tilesets/secondary/cave';src=Image.open(p/'tiles.png');sheet=Image.new('P',(128,232));sheet.putpalette(src.getpalette());sheet.paste(src.crop((0,0,128,216)))
    meta=(p/'metatiles.bin').read_bytes()[:FIRST_META*16];attr=(p/'metatile_attributes.bin').read_bytes()[:FIRST_META*2]
    for k,kind in enumerate((*SIGNS,'edge')):
        im=motif(kind);entries=[]
        for j in range(4):
            x=j%2*8;y=j//2*8;t=FIRST_TILE+k*4+j;sheet.paste(im.crop((x,y,x+8,y+8)),((t%16)*8,(t//16)*8));entries.append(0x6000|512+t)
        meta+=meta[16:24]+struct.pack('<4H',*entries);attr+=attr[2:4]
    sheet.save(p/'tiles.png',bits=4);(p/'metatiles.bin').write_bytes(meta);(p/'metatile_attributes.bin').write_bytes(attr)
def mark(blocks, floor, far, route, group):
    # The sigil goes in front of the encounter, not underneath its sprite.
    stone=512+FIRST_META+SIGNS.index(FAMILIES.get(group,'vault'))
    if len(route)>2:
        x,y=route[-2];blocks[y][x]=(blocks[y][x]&~1023)|stone
    for x,y in floor:
        if abs(x-far[0])+abs(y-far[1])==2 and (x,y) not in route and (blocks[y][x]&1023)==513:
            blocks[y][x]=(blocks[y][x]&~1023)|(512+FIRST_META+len(SIGNS))
if __name__=='__main__':install(Path(__file__).resolve().parents[2])
