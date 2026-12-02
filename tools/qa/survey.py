#!/usr/bin/env python3
"""Live map survey in mGBA (needs load.lua running and the game in the overworld).

For each Osterra map: warp through a grid of camera positions using the ROM's QA warp hook
(gQaWarp, address read from pokeemerald.map), screenshot each stop, and stitch a full in-game
image to qa/live/<Map>.png. Records maps that fail to load or land on the wrong map in
qa/live/report.json.  Usage: python3 tools/qa/survey.py [MapName ...]"""
import json
import os
import re
import shutil
import sys
import time

sys.path.insert(0, os.path.dirname(__file__))
from PIL import Image  # noqa: E402
import play  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "qa", "live")
VIEW_W, VIEW_H = 15, 10


def qa_addr():
    for line in open(os.path.join(ROOT, "pokeemerald.map")):
        if line.strip().endswith(" gQaWarp"):
            return int(line.split()[0], 16)
    raise SystemExit("gQaWarp not in pokeemerald.map")


def osterra_maps():
    groups = json.load(open(os.path.join(ROOT, "data", "maps", "map_groups.json")))
    order = groups["group_order"]
    gi = order.index("gMapGroup_Osterra")
    layouts = {l["id"]: l for l in json.load(open(os.path.join(ROOT, "data", "layouts", "layouts.json")))["layouts"] if "id" in l}
    out = []
    for num, name in enumerate(groups["gMapGroup_Osterra"]):
        m = json.load(open(os.path.join(ROOT, "data", "maps", name, "map.json")))
        L = layouts[m["layout"]]
        out.append(dict(name=name, group=gi, num=num, w=L["width"], h=L["height"]))
    return out


def rd16(a):
    for _ in range(5):
        r = play.cmd(f"RD {a:x} 2")
        parts = r.split()
        if len(parts) == 2 and parts[0] == "OK":
            b = bytes.fromhex(parts[1])
            return b[0] | (b[1] << 8)
        time.sleep(0.3)
    return -1


def warp(base, g, n, x, y, timeout=12.0):
    before = rd16(base + 8)
    play.cmd(f"WR 8 {base + 2:x} {g:x}")
    play.cmd(f"WR 8 {base + 3:x} {n:x}")
    play.cmd(f"WR 16 {base + 4:x} {x & 0xFFFF:x}")
    play.cmd(f"WR 16 {base + 6:x} {y & 0xFFFF:x}")
    play.cmd(f"WR 16 {base:x} 5157")
    t0 = time.time()
    while time.time() - t0 < timeout:
        if rd16(base + 8) != before:
            break
        time.sleep(0.1)
    else:
        return False
    play.press([("WAIT", 1, 120)])
    return True


def centers(n, view):
    if n <= view:
        return [n // 2]
    first, last = view // 2, n - (view - view // 2)
    k = (last - first + view - 1) // view
    return sorted({first + round(i * (last - first) / max(1, k)) for i in range(k + 1)})


def survey(maps, base):
    os.makedirs(OUT, exist_ok=True)
    rp = os.path.join(OUT, "report.json")
    report = json.load(open(rp)) if os.path.exists(rp) else {}
    play.cmd(f"WR 16 {base + 10:x} 1")      # no on-frame story scenes while surveying
    for m in maps:
        if m["name"] in report and not report[m["name"]] and os.path.exists(os.path.join(OUT, f"{m['name']}.png")):
            continue
        xs, ys = centers(m["w"], VIEW_W), centers(m["h"], VIEW_H)
        canvas = Image.new("RGB", (max(m["w"], VIEW_W) * 16, max(m["h"], VIEW_H) * 16), (0, 0, 0))
        problems = []
        for cy in ys:
            for cx in xs:
                if not warp(base, m["group"], m["num"], cx, cy):
                    problems.append(f"warp timeout at {cx},{cy} (crash or locked screen)")
                    play.cmd("SNAP")
                    shutil.copy(os.path.join(ROOT, "qa", "frames", "current.png"), os.path.join(OUT, f"{m['name']}_HANG.png"))
                    play.cmd("LOAD overworld")
                    play.press([("WAIT", 1, 60)])
                    play.cmd(f"WR 16 {base + 10:x} 1")
                    play.cmd(f"WR 16 {base:x} 0")
                    break
                st, ok = None, False
                for attempt in range(2):
                    t0 = time.time()
                    while time.time() - t0 < 8:
                        try:
                            st = play.state()
                        except Exception:
                            st = None
                        if isinstance(st, dict) and st.get("map") == [m["group"], m["num"]]:
                            ok = True
                            break
                        time.sleep(0.3)
                    if ok:
                        play.press([("WAIT", 1, 45)])
                        break
                    warp(base, m["group"], m["num"], cx, cy)
                if not ok:
                    problems.append(f"landed on {st.get('map') if isinstance(st, dict) else st} at {cx},{cy}")
                    continue
                play.cmd("SNAP")
                shot = Image.open(os.path.join(ROOT, "qa", "frames", "current.png")).convert("RGB")
                canvas.paste(shot, ((cx - 7) * 16, (cy - 4) * 16 - 8))
        canvas.save(os.path.join(OUT, f"{m['name']}.png"))
        report[m["name"]] = problems
        json.dump(report, open(rp, "w"), indent=1)
        print(m["name"], "OK" if not problems else problems, flush=True)


if __name__ == "__main__":
    maps = osterra_maps()
    if len(sys.argv) > 1:
        maps = [m for m in maps if m["name"] in sys.argv[1:]]
    survey(maps, qa_addr())
