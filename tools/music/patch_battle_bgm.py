#!/usr/bin/env python3
"""Point rival, Elite Four and Champion battles at the Osterra battle themes (idempotent)."""
import os
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
p = os.path.join(ROOT, "src", "pokemon.c")
s = open(p).read()
pairs = [
    ("        case TRAINER_CLASS_CHAMPION:\n            return MUS_VS_CHAMPION;", "        case TRAINER_CLASS_CHAMPION:\n            return MUS_SG_FINAL_BATTLE;"),
    ("        case TRAINER_CLASS_ELITE_FOUR:\n            return MUS_VS_ELITE_FOUR;", "        case TRAINER_CLASS_ELITE_FOUR:\n            return MUS_SG_ELITE_BATTLE;"),
    ("                return MUS_VS_TRAINER;\n            return MUS_VS_RIVAL;", "                return MUS_VS_TRAINER;\n            return MUS_SG_RIVAL_BATTLE;"),
]
for a, b in pairs:
    if a in s:
        s = s.replace(a, b, 1)
open(p, "w").write(s)
print("battle bgm patched:", sum(b in s for _, b in pairs), "of", len(pairs))
