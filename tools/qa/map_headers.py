#!/usr/bin/env python3
"""Check the ROM loaded in mGBA against the linked game before using the QA warp.

Run with tools/qa/load.lua active and the player in control. Checks every Osterra
map by default; supply map names for a shorter run. Uses no save files.
"""
import argparse
import re
import struct
import time
from pathlib import Path

import play
import survey

ROOT = Path(__file__).resolve().parents[2]


def addr(name, symbol_map):
    match = re.search(r"^\s*(0x[0-9a-fA-F]+)\s+" + re.escape(name) + r"$", symbol_map, re.M)
    if not match:
        raise ValueError("missing symbol: " + name)
    return int(match[1], 16)


def read(addr, size):
    reply = play.cmd(f"RD {addr:x} {size}")
    if not reply.startswith("OK "):
        raise RuntimeError(reply)
    return bytes.fromhex(reply.split()[1])


def main():
    arg = argparse.ArgumentParser(description=__doc__)
    arg.add_argument("names", nargs="*")
    args = arg.parse_args()
    maps = survey.osterra_maps()
    wanted = set(args.names)
    if wanted - {m["name"] for m in maps}:
        arg.error("unknown Osterra map")
    rom = (ROOT / "pokeemerald.gba").read_bytes()
    symbols = (ROOT / "pokeemerald.map").read_text()
    hook, header, table = [addr(name, symbols) for name in ("gQaWarp", "gMapHeader", "gMapGroup_Osterra")]
    def linked(a,n):
        off = a - 0x08000000
        if off < 0 or off + n > len(rom):
            raise ValueError(f"not a linked ROM address: {a:#x}")
        return rom[off:off+n]
    for m in maps:
        entry=table+4*m["num"]
        expected=linked(entry,4)
        if read(entry,4)!=expected or read(int.from_bytes(expected,"little"),24)!=linked(int.from_bytes(expected,"little"),24):
            raise SystemExit("Loaded ROM differs from linked build. Open the matching ROM before warping.")
    previous = int.from_bytes(read(hook + 10, 2), "little")
    play.cmd(f"WR 16 {hook+10:x} 1")
    count = 0
    try:
        for m in maps:
            if wanted and m["name"] not in wanted: continue
            ptr = struct.unpack("<I",linked(table+4*m["num"],4))[0]
            expected = linked(ptr,24)
            if not survey.warp(hook,m["group"],m["num"],m["w"]//2,m["h"]//2):
                raise RuntimeError("warp timed out: " + m["name"])
            end = time.monotonic()+8
            while read(header,24)!=expected:
                if time.monotonic() >= end: raise RuntimeError("wrong map header: " + m["name"])
                time.sleep(.1)
            count+=1
    finally:
        play.cmd(f"WR 16 {hook+10:x} {previous:x}")
    print(f"{count} loaded map headers matched the linked ROM.")
if __name__=="__main__":
    main()
