from base import *
def state():return int(read(f'ri {sy["sGlobalScriptContextStatus"]-0x3000000:x} 1'),16)
def clear():
 for i in range(70):
  if state()==2:break
  tap(1);run(20)
 assert state()==2,('text not closed',state())
def menu(d=0):
 for i in range(24):
  if task('Task_HandleMultichoiceInput') or task('Task_HandleScrollingMultichoiceInput'):break
  tap()
 else:raise RuntimeError('no menu')
 run(20)
 for i in range(d):tap(32)
 tap()
def check(v,expected,label):
 print(label,v,flush=True);assert v==expected,(label,v,expected)
# Local ELF symbols can share a spelling. Only use the one in the table object's linked region.
region=re.search(r'\.sbss\s+0x(\w+)\s+0x(\w+) src/night_shift.o',(r/'pokeemerald.map').read_text())
region_start,region_size=(int(v,16) for v in region.groups())
game_addr=next(a for a in (int(x,16) for x in re.findall(r'^([0-9a-f]+) b sGame$',symbols,re.M)) if region_start<=a<region_start+region_size)
def gamebuf():return bytes.fromhex(read(f'rd {game_addr-0x2000000:x} 10'))
def pouch(i=0):
 a=mem('gBagPockets',4) if not i else word(sy['gBagPockets']-0x2000000+i*8,4)
 raw=bytes.fromhex(read(f'rd {a-0x2000000:x} {120 if i==0 else 64}'))
 return [v[0] for v in struct.iter_unpack('<HH',raw)]
def menusafe(x,y,choice):approach(x,y);menu(choice);run(35)
def snap(n):send(f'save {n}.state');read(f'rd {base:x} 1')
def restore(n):send(f'load {n}.state');read(f'rd {base:x} 1')
def setflag_qa(i):
 a=sb()+0x1270+i//8;send(f'wr {a:x} {word(a,1)|(1<<(i%8)):x}')
