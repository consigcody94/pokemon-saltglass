#!/usr/bin/env python3
"""Osterra trainer definitions. Writes src/data/osterra/trainers.party.

Run:  python3 tools/saltglass_mapgen/trainers_spec.py && python3 tools/saltglass_mapgen/sync_trainers.py
Names were rolled with namegen.py (/dev/urandom); do not swap in stock names.
"""
import os

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "src", "data", "osterra", "trainers.party")

DEF_IVS = "IVs: 8 HP / 8 Atk / 8 Def / 8 SpA / 8 SpD / 8 Spe"
BOSS_IVS = "IVs: 20 HP / 20 Atk / 20 Def / 20 SpA / 20 SpD / 20 Spe"


def mon(species, level, item=None, moves=(), ivs=DEF_IVS, ability=None):
    head = species + (f" @ {item}" if item else "")
    lines = [head]
    if ability:
        lines.append(f"Ability: {ability}")
    lines += [f"Level: {level}", ivs]
    lines += [f"- {m}" for m in moves]
    return "\n".join(lines)


def trainer(tid, name, cls, pic, gender, party, ai="Check Bad Move", items=None):
    music = "Female" if gender == "Female" else "Male"
    head = [f"=== {tid} ===", f"Name: {name}", f"Class: {cls}", f"Pic: {pic}", f"Gender: {gender}", f"Music: {music}"]
    if items:
        head.append(f"Items: {items}")
    head += ["Double Battle: No", f"AI: {ai}"]
    return "\n".join(head) + "\n\n" + "\n\n".join(party) + "\n"


T = []

# ---- Rival Tareq: lab fight (player Grass -> FIRE, Fire -> WATER, Water -> GRASS)
for tag, sp in (("GRASS", "Turtwig"), ("FIRE", "Cyndaquil"), ("WATER", "Oshawott")):
    T.append(trainer(f"TRAINER_TAREQ_LAB_{tag}", "TAREQ", "Rival", "Sg Tareq", "Male", [mon(sp, 5)],
                     ai="Check Bad Move / Try To Faint / Force Setup First Turn"))

# ---- Gorseford Trail
T.append(trainer("TRAINER_OST_BEA", "BEA", "Lass", "Lass", "Female", [mon("Lotad", 3), mon("Nacli", 3)]))
T.append(trainer("TRAINER_OST_PHILIP", "PHILIP", "Youngster", "Youngster", "Male", [mon("Poochyena", 4)]))

# ---- Galena Seam Cavern: Pellucid Trust guards and Inspector Wolfgang
T.append(trainer("TRAINER_OST_ROBERTO", "ROBERTO", "Pkmn Trainer 1", "Cooltrainer M", "Male",
                 [mon("Magnemite", 9), mon("Rookidee", 9)]))
T.append(trainer("TRAINER_TRUST_WOLFGANG", "WOLFGANG", "Pkmn Trainer 1", "Sg Wolfgang", "Male",
                 [mon("Magnemite", 11, moves=("Thunder Wave", "Spark", "Tackle", "Metal Sound"), ivs=BOSS_IVS),
                  mon("Pawniard", 12, moves=("Trust Surge", "Metal Claw", "Leer", "Scratch"), ivs=BOSS_IVS)],
                 ai="Check Bad Move / Try To Faint", items="Potion"))

# ---- Galenabarrow Gym (Margot, Rock)
T.append(trainer("TRAINER_OST_NICOLAS", "NICOLAS", "Hiker", "Hiker", "Male", [mon("Nacli", 12), mon("Roggenrola", 12)]))
T.append(trainer("TRAINER_OST_JERALD", "JERALD", "Youngster", "Youngster", "Male", [mon("Rolycoly", 12), mon("Aron", 12)]))
T.append(trainer("TRAINER_OST_PRATT", "PRATT", "Hiker", "Hiker", "Male", [mon("Geodude", 13)]))
T.append(trainer("TRAINER_LEADER_MARGOT", "MARGOT", "Leader", "Sg Margot", "Female",
                 [mon("Nacli", 13, moves=("Rock Tomb", "Tackle", "Harden", "Smack Down"), ivs=BOSS_IVS),
                  mon("Anorith", 14, moves=("Rock Tomb", "Scratch", "Harden", "Water Gun"), ivs=BOSS_IVS),
                  mon("Growlithe", 15, "Oran Berry", moves=("Galena Shear", "Rock Tomb", "Ember", "Bite"), ivs=BOSS_IVS)],
                 ai="Basic Trainer", items="Potion / Potion"))

# ---- Pumice Terrace
T.append(trainer("TRAINER_OST_SRIKANTH", "SRIKANTH", "Hiker", "Hiker", "Male", [mon("Numel", 12), mon("Mudbray", 12)]))
T.append(trainer("TRAINER_OST_STEPHANIE", "STEPHANIE", "Lass", "Lass", "Female", [mon("Wattrel", 13), mon("Houndour", 13)]))
T.append(trainer("TRAINER_OST_MOSUR", "MOSUR", "Youngster", "Youngster", "Male", [mon("Shinx", 14)]))
T.append(trainer("TRAINER_OST_JACOB", "JACOB", "Camper", "Camper", "Male", [mon("Poochyena", 13), mon("Numel", 14)]))
for tag, sp in (("GRASS", "Grotle"), ("FIRE", "Quilava"), ("WATER", "Dewott")):
    T.append(trainer(f"TRAINER_TAREQ_PUMICE_{tag}", "TAREQ", "Rival", "Sg Tareq", "Male",
                     [mon("Rookidee", 16), mon("Elekid", 16), mon(sp, 18)],
                     ai="Check Bad Move / Try To Faint / Force Setup First Turn", items="Potion"))

# ---- Cobaltreach Gym (Rajiv, Fire/Steel)
T.append(trainer("TRAINER_OST_MWA", "MWA", "Black Belt", "Black Belt", "Female", [mon("Charcadet", 19), mon("Numel", 19)]))
T.append(trainer("TRAINER_OST_KAREN", "KAREN", "Lass", "Lass", "Female", [mon("Tinkatink", 20), mon("Magby", 20)]))
T.append(trainer("TRAINER_OST_SRINIVASAN", "SRINIVASAN", "Hiker", "Hiker", "Male", [mon("Slugma", 20), mon("Aron", 20)]))
T.append(trainer("TRAINER_LEADER_RAJIV", "RAJIV", "Leader", "Sg Rajiv", "Male",
                 [mon("Charcadet", 19, moves=("Ember", "Clear Smog", "Fire Spin", "Night Shade"), ivs=BOSS_IVS),
                  mon("Tinkatuff", 20, moves=("Metal Sound", "Fairy Wind", "Iron Defense", "Hammer Arm"), ivs=BOSS_IVS),
                  mon("Torkoal-Osterra", 22, "Sitrus Berry", moves=("Slag Vent", "Iron Defense", "Body Press", "Clear Smog"), ivs=BOSS_IVS)],
                 ai="Basic Trainer", items="Potion / Potion"))


import legends  # noqa: E402
legends.add_trainers(T, trainer, mon)
import world2  # noqa: E402
world2.add_trainers(T, trainer, mon)
import story_act3  # noqa: E402
story_act3.add_trainers(T, trainer, mon)


# Saltglass Crystallization (Terastal): each boss's ace crystallizes into their signature type.
BOSS_TERA = {
    "TRAINER_LEADER_MARGOT": "Rock", "TRAINER_LEADER_RAJIV": "Fire", "TRAINER_LEADER_SHERRI": "Water",
    "TRAINER_LEADER_SHAWN": "Grass", "TRAINER_LEADER_PAUL": "Electric", "TRAINER_LEADER_MIRIAM": "Ghost",
    "TRAINER_LEADER_JINGBAI": "Ground", "TRAINER_LEADER_OZAN": "Dark", "TRAINER_OST_E4_ERNEST": "Ice",
    "TRAINER_OST_E4_JOYCE": "Ghost", "TRAINER_OST_E4_HEINZ": "Steel", "TRAINER_OST_E4_ISIDORE": "Dragon",
    "TRAINER_OST_CHAMPION_ALVIN": "Rock",
}


def add_boss_tera(blocks):
    out = []
    for b in blocks:
        tid = b.split(" ===", 1)[0].replace("=== ", "").strip()
        if tid in BOSS_TERA and "Tera Type" not in b:
            parts = b.rstrip("\n").split("\n\n")
            lines = parts[-1].split("\n")
            i = next(k for k, l in enumerate(lines) if l.startswith("Level:"))
            lines.insert(i + 1, f"Tera Type: {BOSS_TERA[tid]}")
            parts[-1] = "\n".join(lines)
            b = "\n\n".join(parts) + "\n"
        out.append(b)
    return out


SMART = ("TRAINER_LEADER_", "TRAINER_OST_E4_", "TRAINER_OST_CHAMPION", "TRAINER_OST_WARDEN_", "TRAINER_TAREQ_",
         "TRAINER_OST_MAUREEN", "TRAINER_OST_TANAKA", "TRAINER_OST_BARRETT", "TRAINER_OST_VINCE", "TRAINER_OST_OSKAR")


def smart_bosses(blocks):
    """Leaders, Elite Four, champion, rival, Wardens and story bosses switch, predict and time Tera well."""
    import re as _re
    out = []
    for b in blocks:
        tid = b.split("\n", 1)[0].strip("= ")
        if tid.startswith(SMART):
            b = _re.sub(r"^AI: .*$", "AI: Smart Trainer", b, count=1, flags=_re.M)
        out.append(b)
    return out


def main():
    global T
    T = smart_bosses(add_boss_tera(T))
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, "w") as f:
        f.write("\n".join(T))
    print(f"wrote {len(T)} trainers")


if __name__ == "__main__":
    main()
