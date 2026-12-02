import sys,json,subprocess,pathlib,re,struct,os
r=pathlib.Path(os.getenv('NIGHT_GAME',pathlib.Path(__file__).resolve().parents[3])).resolve();rom=r/'pokeemerald.gba'
nm=os.getenv('ARM_NM','arm-none-eabi-nm')
symbols=subprocess.check_output([nm,'-n',r/'pokeemerald.elf'],text=True)
sy={n:int(a,16) for a,n in re.findall(r'^([\da-f]+) \w (\w+)$',symbols,re.M)}
rom_image=rom.read_bytes()
g=json.loads((r/'data/maps/map_groups.json').read_text());names=g['gMapGroup_Osterra'];gi=g['group_order'].index('gMapGroup_Osterra')
base=sy['gQaWarp']-0x2000000;hdr=sy['gMapHeader']-0x2000000
p=subprocess.Popen(['./core',str(rom),os.getenv('NIGHT_BATTERY','/dev/null')],text=True,stdin=subprocess.PIPE,stdout=subprocess.PIPE,env=os.environ.copy())
def send(s):p.stdin.write(s+'\n');p.stdin.flush()
def read(s):send(s);return p.stdout.readline().strip()
def run(fr,k=0):send(f'run {fr} {k:x}')
def tap(k=256):run(3,k);run(27)
def word(a,n=2):return int.from_bytes(bytes.fromhex(read(f'rd {a:x} {n}')),'little')
def mem(n,size=2):return word(sy[n]-0x2000000,size)
def sb():return int(read(f'sb {sy["gSaveBlock1Ptr"]-0x3000000:x}'),16)
def flag(i):return (word(sb()+0x1270+i//8,1)>>(i%8))&1
def var(i):return word(sb()+0x13e0+(i-0x4000)*2)
def pic(n):send(f'pic {n}.ppm');read(f'rd {base:x} 1')
def warp(x,y,m='TalclockSpecial0'):
 for off,v in [(2,gi),(3,names.index(m)),(4,x),(6,y),(0,87),(1,81)]:send(f'wr {base+off:x} {v:x}')
 run(270)
 assert word(base,2)==0,(m,x,y,"warp not accepted")
 assert word(hdr,4)==int.from_bytes(rom_image[sy[m]-0x8000000:sy[m]-0x8000000+4],'little'),m
def approach(x,y,k=16,m='TalclockSpecial0'):
 warp(x,y,m);run(2,k);run(16);tap();run(60)
def task(label):
 # Look for the table task in the engine task array.
 raw=bytes.fromhex(read(f'ri {sy["gTasks"]-0x3000000:x} {40*16}'))
 return any(raw[i+4] and int.from_bytes(raw[i:i+4],'little')==sy[label]+1 for i in range(0,len(raw),40))
def active():return task("Play")
def table():
 for _ in range(75):
  if active():return
  tap();run(35)
 pic('table-failure');raise RuntimeError('table failed to open')
def close(n=12):
 for j in range(n):tap(1);run(30)
def start():
 send(pathlib.Path(__file__).with_name('fresh_start.txt').read_text());print(p.stdout.readline().strip(),flush=True)
 read(f'rd {base:x} 1')
def done():p.stdin.close();p.wait()
