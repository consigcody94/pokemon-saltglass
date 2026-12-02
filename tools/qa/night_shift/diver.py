"""Play the ledger clue with real GBA inputs and only one starting warp per map."""
from base import *
def pos():return struct.unpack('<hh',bytes.fromhex(read(f'rd {sb():x} 4')))
def walk(k,goal):
 for _ in range(110):
  if pos()==goal:break
  run(1,k)
 run(24)
 assert pos()==goal,('walked to',pos(),'expected',goal)
def bag():
 a=mem('gBagPockets',4)-0x2000000
 return list(struct.iter_unpack('<HH',bytes.fromhex(read(f'rd {a:x} 120'))))
def readledger(stage,expected):
 approach(1,8)
 snapshots=[]
 for i in range(20):
  run(24)
  buf=bytes.fromhex(read(f'rd {sy["gStringVar4"]-0x2000000:x} 256')).split(b'\xff')[0]
  txt=''.join(chr(b-187+65) if 187<=b<=212 else chr(b-213+97) if 213<=b<=238 else ' ' for b in buf)
  txt=' '.join(txt.split())
  if txt not in snapshots:snapshots.append(txt)
  tap(1)
 assert any(expected.lower() in t.lower() for t in snapshots),(stage,snapshots)
 print(stage,snapshots,flush=True)
 close(5)
try:
 start()
 readledger('before','Two steps east')
 warp(34,15,'Talclock')
 assert pos()==(34,15) and not flag(0x26c)
 for k,goal in [(128,(36,15)),(32,(36,21)),(64,(35,21))]:walk(k,goal)
 tap();close(12)
 assert flag(0x26c)==1 and 427 in dict(bag()),('cache not received',pos(),flag(0x26c),bag())
 after=bag();tap();close(5);assert bag()==after
 print('Diver clue: E2 S6 W1 from outside Mart; A finds Mystic Water once',flush=True)
 readledger('after','Tide charm found')
finally: done()
