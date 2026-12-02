#!/usr/bin/env python3
"""Convert tools/music_src/*.mid into GBA songs and register them.

For each track: midi_to_gba.py -> sound/songs/midi/mus_sg_<name>.mid, a line in midi.cfg,
a `song` line in song_table.inc, and a MUS_SG_<NAME> constant in songs.h (ids appended after the
last phoneme song). Idempotent. Run from the repo root:
  PYTHONPATH=/Volumes/USB/cache/pylibs python3 tools/music/register_songs.py
"""
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SRC = os.path.join(ROOT, "tools", "music_src")
MID = os.path.join(ROOT, "sound", "songs", "midi")
CFG = os.path.join(MID, "midi.cfg")
TABLE = os.path.join(ROOT, "sound", "song_table.inc")
SONGS_H = os.path.join(ROOT, "include", "constants", "songs.h")

# name: (bpm, drum style, volume)
TRACKS = {
    "siltbarrow": (100, "light", 80), "lab": (90, "none", 70), "gorseford": (120, "march", 80),
    "galenabarrow": (105, "march", 80), "cavern": (80, "none", 70), "pumice": (115, "light", 78),
    "cobaltreach": (110, "drive", 82), "gym": (150, "drive", 90), "sanctum": (70, "none", 70),
    "legend_battle": (165, "drive", 95),
    "talclock": (108, "light", 80), "sedgelanding": (92, "light", 76), "marlmills": (125, "drive", 82),
    "sedgefell": (78, "none", 72), "loamcut": (100, "march", 82), "pyritehollow": (112, "march", 84),
    "league": (130, "drive", 88), "route_sea": (118, "light", 80), "island": (85, "none", 72),
    "rift_dungeon": (88, "none", 78), "rival_battle": (160, "drive", 92), "cult_theme": (76, "none", 72),
    "route_north": (122, "march", 80), "elite_battle": (170, "drive", 94), "final_battle": (175, "drive", 96),
    "credits": (95, "light", 78), "title": (112, "march", 86),
}


def main():
    cfg = open(CFG).read()
    table = open(TABLE).read()
    songs_h = open(SONGS_H).read()
    last = max(int(x) for x in re.findall(r"#define \w+\s+(\d+)\s*$", songs_h, re.M) if int(x) < 0x7000)
    nxt = last + 1
    have = {m.group(1): int(m.group(2)) for m in re.finditer(r"#define (MUS_SG_\w+)\s+(\d+)", songs_h)}
    if have:
        nxt = max(have.values()) + 1
    done = []
    for name, (bpm, style, vol) in TRACKS.items():
        src = os.path.join(SRC, f"{name}.mid")
        if not os.path.exists(src):
            continue
        song = f"mus_sg_{name}"
        dst = os.path.join(MID, f"{song}.mid")
        if name in ("sanctum", "rift_dungeon"):
            from saltglass_scores import score
            score(name, dst)
        else:
            subprocess.run([sys.executable, os.path.join(ROOT, "tools", "music", "midi_to_gba.py"), src, dst, str(bpm), style],
                           check=True)
        line = f"{song}.mid:".ljust(31) + f"-E -R50 -G_cycling -V{vol:03d}\n"
        if f"{song}.mid:" not in cfg:
            cfg += line
        const = f"MUS_SG_{name.upper()}"
        if const not in have:
            tbl_line = f"\tsong {song}, MUSIC_PLAYER_BGM, 0\n"
            table = table.replace("\n\t.align 2\ndummy_song_header:", "\n" + tbl_line.rstrip("\n") + "\n\n\t.align 2\ndummy_song_header:", 1)
            songs_h = songs_h.replace("#define MUS_ROUTE118", f"#define {const:<27} {nxt}\n\n#define MUS_ROUTE118", 1)
            have[const] = nxt
            nxt += 1
        done.append(const)
    open(CFG, "w").write(cfg)
    open(TABLE, "w").write(table)
    open(SONGS_H, "w").write(songs_h)
    print("registered:", ", ".join(done))


if __name__ == "__main__":
    main()
