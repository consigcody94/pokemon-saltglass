from field import *
start()
warp(29,15,'Talclock');run(32,16);run(190)
check(word(hdr,4),int.from_bytes(rom.read_bytes()[sy['TalclockSpecial0']-0x8000000:sy['TalclockSpecial0']-0x8000000+4],'little'),'walk-in doorway')
warp(7,4);pic('exchange')
approach(8,8);clear();check(flag(0x4d9),1,'crew sample')
approach(14,4);clear();check(flag(0x4d7),1,'washcloth')
approach(12,4);table();pic('cue');check(flag(0x4d6),1,'Miriam reveal');check(flag(0x4d8),1,'blue seal')
tap();tap();clear()
approach(12,4);table()
for _ in range(70):
 q=gamebuf()
 if 144<=q[6]<196:break
 run(1)
tap();pic('encore');tap();clear();check(flag(0x4de),1,'on-time cue')
for index,route in enumerate([[64,32,128],[64,16,128,32,64,16],[64,32,128]]):
 approach(6,4);table();pic('lockmaster')
 tap(route[0]);tap(1)
 for k in route:tap(k)
 pic('docked');tap();clear();check(var(0x40db),index+1,'dock purse')
approach(8,8)
for _ in range(16):
 if task('Task_HandleYesNoInput'):break
 tap()
tap();clear();check(var(0x40db),0,'redemption')
# Earn two live tokens, then compare banked payout to the live pot.
for route in [[64,16,128,32,64,16],[64,32,128]]:
 approach(6,4);table()
 for k in route:tap(k)
 tap();clear()
menusafe(2,4,0);check(active(),True,'free game');pic('undertow');tap(1);tap();clear();check(var(0x40db),2,'practice preserves purse')
menusafe(2,4,1);check(active(),True,'paid game');check(var(0x40db),0,'two-token stake');snap('paid');tap();q=gamebuf()
for delay in range(1,33):
 if q[5]!=1:break
 restore('paid');run(delay);tap();q=gamebuf()
assert q[5]!=1 and q[4]>0,'could not exercise a nonempty bank'
pot=q[4];tap(1);tap();clear();check(var(0x40db),pot,'bank payout')
restore('paid')
for _ in range(9):
 tap()
 if gamebuf()[5]==1:break
check(gamebuf()[5],1,'fault drawn');tap();clear();check(var(0x40db),0,'fault forfeits pot')
approach(13,8);clear();check(var(0x40dc),0,'unread gauges protect lever')
for x,f in [(12,0x4da),(14,0x4db),(1,0x4dc)]:
 approach(x,8);clear();check(flag(f),1,'dispatch reading')
snap('switch')
for action in (0,1):
 if action:restore('switch')
 menusafe(13,8,action);clear();check(var(0x40dc),3 if action else 1,'switch')
 if action:
  approach(1,8);clear();check(var(0x40dc),2,'water delivery')
 warp(7,4);pic('water' if action else 'pump')
 check(flag(0x28),0,'Tareq battle still available before gift')
 approach(19,15,16,'Marlmills');pic('tareqwater' if action else 'tareqpump');clear();check(flag(0x4dd),1,'Tareq accepts branch')
 check((35 if action else 29) in pouch(),True,'branch-specific bag gift')
 check(flag(0x28),0,'gift leaves the separate battle unplayed')
 snap('resolved')
 # A second deliberate conversation still reaches the original rival encounter.
 approach(19,15,16,'Marlmills')
 raw=bytes.fromhex(read(f'rd {sy["gStringVar4"]-0x2000000:x} 240'))
 assert bytes(0xbb+ord(c)-65 for c in 'TANAKA') in raw,'missing Tareq rival introduction'
 restore('resolved')
print('Night Shift field playthrough complete',flush=True)
done()
