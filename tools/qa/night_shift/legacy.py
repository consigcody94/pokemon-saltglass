from base import *
if os.getenv('NIGHT_GAME'):
 start();approach(11,8,32,'SiltbarrowTown')
 close(14)
 assert flag(0x4b8)
 warp(29,15,'Talclock');tap(8);run(90)
 ids=list(bytes.fromhex(read(f'rd {sy["sCurrentStartMenuActions"]-0x2000000:x} {mem("sNumStartMenuActions",1)}')))
 for j in range(ids.index(5)):tap(32)
 tap()
 for j in range(30):tap();run(38)
 send('battery legacy.sav');read(f'rd {base:x} 1')
else:
 run(350);print(p.stdout.readline().strip());tap(8);run(150)
 for j in range(12):tap();run(30)
 print('prior field pickup',flag(0x4b8),'night flags',flag(0x4d6),flag(0x4d9),'power',var(0x40dc))
 assert flag(0x4b8)==1 and flag(0x4d6)==0 and flag(0x4d9)==0 and var(0x40dc)==0
 warp(29,15,'Talclock');run(32,16);run(200)
 assert word(hdr,4)==int.from_bytes(rom.read_bytes()[sy['TalclockSpecial0']-0x8000000:sy['TalclockSpecial0']-0x8000000+4],'little')
 print('Previous field release save entered Night Shift')
done()
