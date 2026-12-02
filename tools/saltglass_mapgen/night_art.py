"""Build the exchange as one illustrated set, then deduplicate its GBA tiles."""
from pathlib import Path
import struct,json
from PIL import Image,ImageDraw,ImageFont
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'data/tilesets/secondary/night_shift'
COL=['070b1e','101a32','182b43','28465a','285c64','337c77','53aaa0','98dfc1','563454','824560','af5168','eb927b','875b48','b68457','e4bc77','fff0ba']
def generate():
 OUT.mkdir(exist_ok=True);(OUT/'palettes').mkdir(exist_ok=True)
 pal=[tuple(bytes.fromhex(c)) for c in COL]
 def canvas(w,h,c=1):
  im=Image.new('P',(w,h),c);im.putpalette(bytes(sum(map(list,pal),[])));return im
 w,h=16,10;im=canvas(w*16,h*16);d=ImageDraw.Draw(im);rect=d.rectangle;line=d.line
 for y in range(0,160,8):
  for x in range(-16+(y%16)*2,256,32):
   rect((x,y,x+30,y+6),fill=3 if y%16 else 2);line((x+2,y+1,x+12,y+1),fill=3)
 rect((0,0,255,29),fill=1);rect((0,26,255,29),fill=12);line((0,26,255,26),fill=14)
 for x in range(4,256,16):
  rect((x,4,x+9,20),fill=2,outline=3);line((x+1,19,x+8,12),fill=4)
 def plate(x,y,w,label):
  rect((x,y,x+w,y+12),fill=1,outline=13)
  font=ImageFont.load_default(size=9);d.fontmode='1'
  d.text((x+w//2,y+6),label,fill=15,font=font,anchor='mm')
  for xx in (x+2,x+w-2):d.point((xx,y+2),14)
 plate(5,8,70,'UNDERTOW');plate(83,8,74,'LOCKMASTER')
 # Painted glacier stage, with scalloped velvet, footlights and timber apron.
 rect((163,1,251,61),fill=4,outline=13)
 for i in range(12):d.point((166+(i*29)%83,4+(i*7)%20),7)
 d.polygon([(167,39),(186,18),(194,25),(204,9),(225,38),(236,23),(249,40)],fill=6)
 d.polygon([(186,18),(180,29),(187,25),(193,29)],fill=7)
 d.polygon([(204,9),(196,25),(204,20),(212,25)],fill=15)
 for x in range(165,251,7):
  d.polygon([(x,1),(x+7,1),(x+6,8),(x+2,12),(x,9)],fill=9,outline=8)
 for x in (164,244):
  rect((x,1,x+6,38),fill=8);line((x+3,3,x+4,35),fill=10);line((x,27,x+6,27),fill=14)
 for y in range(40,66,6):
  rect((163,y,251,y+4),fill=12);line((164,y,250,y),fill=13)
 rect((161,63,253,68),fill=8)
 for x in range(165,253,10):rect((x,63,x+3,64),fill=15)
 # Oval felt and brass chip wells.
 for x in (9,85):
  d.rounded_rectangle((x,46,x+53,69),radius=7,fill=1)
  d.rounded_rectangle((x,43,x+53,66),radius=7,fill=12,outline=13)
  d.rounded_rectangle((x+3,46,x+50,62),radius=5,fill=4,outline=6)
 for x,c in [(15,7),(21,14),(27,10)]:
  for dy in (3,1,-1):d.ellipse((x,52+dy,x+4,55+dy),fill=c,outline=2);d.line((x+1,52+dy,x+3,52+dy),fill=c)
 # A compass rose and inlaid pips mark the dealer's side.
 d.polygon([(48,48),(50,53),(55,55),(50,56),(48,61),(46,56),(41,55),(46,53)],fill=6)
 d.point((48,55),15)
 for i in range(4):line((96+8*i,49,96+8*i,59),fill=5)
 for y in (50,55,60):line((93,y,127,y),fill=6)
 d.polygon([(97,53),(108,53),(106,56),(100,56)],fill=14)
 rect((101,50,104,52),fill=15)
 # Riveted arch supports and footlights around the stage.
 for x in (2,76,157):
  rect((x,1,x+3,29),fill=12);line((x,2,x,28),fill=13)
  for y in (4,21):d.point((x+1,y),15)
 # Runner links door, tables and the stage.
 for x,y,ww,hh in [(64,75,32,84),(64,77,144,15)]:
  rect((x,y,x+ww-1,y+hh-1),fill=8,outline=13);rect((x+2,y+2,x+ww-3,y+hh-3),outline=9)
 for x in range(72,202,16):d.polygon([(x,84),(x+2,82),(x+4,84),(x+2,86)],fill=13)
 for y in range(102,154,12):d.polygon([(78,y),(80,y-2),(82,y),(80,y+2)],fill=13)
 # Pump console with two separate calibrated faces and a red bypass lever.
 rect((191,108,240,125),fill=1,outline=13)
 for x in (200,232):
  d.ellipse((x-6,110,x+6,122),fill=13,outline=2);d.ellipse((x-4,111,x+4,120),fill=15)
  line((x,117,x+(3 if x==200 else -3),113),fill=8)
 line((215,120,219,112),fill=13,width=2);rect((217,111,221,113),fill=10)
 # Enamel wash basin and a trail of paint.
 rect((225,48,240,60),fill=2,outline=13);d.ellipse((227,49,238,56),fill=6,outline=7)
 for x,y in ((226,61),(222,65),(224,69)):rect((x,y,x+1,y+1),fill=6)
 # Ledger and tackle locker.
 rect((11,109,30,126),fill=12,outline=13);rect((14,111,27,119),fill=15);line((20,112,20,118),fill=13)
 rect((126,109,146,125),fill=4,outline=13);line((127,115,145,115),fill=7);rect((135,115,138,118),fill=14)
 tiles=[];tileids={};meta=[];metaids={};rows=[]
 def cell(tile,attr=0):
  ids=[]
  for a,b in [(0,0),(8,0),(0,8),(8,8)]:
   sub=tile.crop((a,b,a+8,b+8));k=sub.tobytes()
   if k not in tileids:tileids[k]=len(tiles);tiles.append(sub)
   ids.append(0x6000+512+tileids[k])
  key=tuple(ids)+(attr,)
  if key not in metaids:metaids[key]=len(meta);meta.append(key)
  return 512+metaids[key]
 attrs=(ROOT/'data/tilesets/secondary/osterra_interior/metatile_attributes.bin').read_bytes()
 def attr(idx):return struct.unpack_from('<H',attrs,(idx-512)*2)[0]
 for y in range(h):
  row=[]
  for x in range(w):
   exit_=y==9 and x in (4,5)
   wall=y<2 or (y==3 and (x in (1,2,3,5,6,7,8,14))) or (y==7 and x in (1,8,12,13,14)) or (y==9 and not exit_)
   row.append(cell(im.crop((x*16,y*16,x*16+16,y*16+16)),attr(658 if exit_ else 515))|0x3000|(0x400 if wall else 0))
  rows.append(row)
 dark=canvas(16,16);border=cell(dark,attr(515))
 # A real unlit section of the stage fascia.
 dim=[]
 for x,y in [(x,y) for x in range(10,16) for y in (3,4)]+[(x,0) for x in range(5,10)]:
  tile=im.crop((16*x,16*y,16*x+16,16*y+16))
  remap={15:3,14:3,13:2} if y==0 else {15:3,14:3}
  tile.putdata([remap.get(v,v) for v in tile.getdata()])
  dim.append((x,y,cell(tile,attr(515)),(rows[y][x]>>10)&3))
 assert len(tiles)<=512 and len(meta)<=512
 sheet=canvas(128,8*((len(tiles)+15)//16),0)
 for i,t in enumerate(tiles):sheet.paste(t,(i%16*8,i//16*8))
 sheet.save(OUT/'tiles.png',bits=4)
 (OUT/'metatiles.bin').write_bytes(b''.join(struct.pack('<8H',*m[:4],0,0,0,0) for m in meta))
 (OUT/'metatile_attributes.bin').write_bytes(b''.join(struct.pack('<H',m[4]) for m in meta))
 (OUT/'palettes'/'06.pal').write_text('JASC-PAL\n0100\n16\n'+''.join('%d %d %d\n'%c for c in pal))
 hdr=(ROOT/'src/data/tilesets/osterra_interior.h').read_text().replace('OsterraInterior','NightShift').replace('osterra_interior','night_shift').replace('interiors.py','night_art.py').replace('num_tiles 392','num_tiles '+str(len(tiles)))
 import re
 hdr=re.sub('palettes/[0-9][0-9].pal','palettes/06.pal',hdr)
 (ROOT/'src/data/tilesets/night_shift.h').write_text(hdr)
 return rows,border,dim
