from base import *
start()
image=rom.read_bytes()
for index,name in enumerate(names):
    m=json.loads((r/'data/maps'/name/'map.json').read_text())
    entry=next(iter(m['warp_events']),{'x':8,'y':8})
    warp(entry['x'],entry['y'],name)
    off=sy[name]-0x08000000
    assert bytes.fromhex(read(f'rd {hdr:x} 24'))==image[off:off+24],name
print(f'{len(names)} live map headers matched')
done()
