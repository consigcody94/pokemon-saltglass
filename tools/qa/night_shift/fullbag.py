from field import *
start();warp(8,8)
def bagbase():return word(sy['gBagPockets']-0x2000000+8,4)-0x2000000
a=bagbase()
# The item and quantity fields are isolated to the emulator's disposable bag.
for i in range(16):
 send(f'wr {a+i*4:x} {i+1:x}');send(f'wr {a+i*4+1:x} 0')
approach(8,8);clear();check(flag(0x4d9),0,'full pocket keeps sample in locker')
a=bagbase();send(f'wr {a:x} 0');approach(8,8);clear();check(flag(0x4d9),1,'free slot retries sample');check(874 in pouch(1),True,'native ball in pocket')
warp(4,8);run(32,32);run(150)
check(word(hdr,4),int.from_bytes(rom.read_bytes()[sy['Talclock']-0x8000000:sy['Talclock']-0x8000000+4],'little'),'walk out to Talclock')
done()
