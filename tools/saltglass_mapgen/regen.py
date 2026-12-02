#!/usr/bin/env python3
"""Regenerate every generated asset in order. Run from the repo root:  python3 tools/saltglass_mapgen/regen.py"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
STEPS = ["../art/os_trees.py", "retheme.py", "legends.py", "trainers_spec.py", "sync_trainers.py", "legends.py",
         "encounters_spec.py", "gen_variants.py", "mapgen.py", "../art/region_map.py", "validate_world.py"]
for step in STEPS:
    print("==", step, flush=True)
    r = subprocess.run([sys.executable, os.path.normpath(os.path.join(HERE, step))])
    if r.returncode != 0:
        sys.exit(f"step failed: {step}")
print("regen ok")
