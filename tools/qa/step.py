#!/usr/bin/env python3
"""Run key steps then snapshot.  step.py "A*3:40 DOWN:10 WAIT:120"  (KEY[*n][:settle])
Writes qa/frames/view.png (3x) and prints the state."""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from PIL import Image  # noqa: E402
import play  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
seq = []
for tok in " ".join(sys.argv[1:]).split():
    key, _, settle = tok.partition(":")
    key, _, n = key.partition("*")
    for _ in range(int(n or 1)):
        if key == "WAIT":
            seq.append(("WAIT", 1, int(settle or 60)))
        else:
            seq.append((key, 4 if key in ("A", "B", "START", "SELECT") else 16, int(settle or 20)))
r = play.press(seq) if seq else play.cmd("SNAP")
if not seq:
    pass
im = Image.open(os.path.join(ROOT, "qa", "frames", "current.png"))
im.resize((im.width * 3, im.height * 3), Image.NEAREST).save(os.path.join(ROOT, "qa", "frames", "view.png"))
print(json.dumps(play.state()))
