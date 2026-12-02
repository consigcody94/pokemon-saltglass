from base import *
run(350);print(p.stdout.readline().strip(),flush=True);tap(8);run(130)
for _ in range(12):tap();run(30)
pic('coldboot');print('save flags',flag(0x4d6),flag(0x4d8),flag(0x4dd),'power',var(0x40dc))
assert flag(0x4d6) and flag(0x4d8) and flag(0x4dd) and var(0x40dc)==2
warp(8,8);approach(8,8);pic('returnlocker');print('Cold boot and return to exchange passed');done()
