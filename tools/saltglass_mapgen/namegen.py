#!/usr/bin/env python3
"""CSPRNG name generator for Pokemon Saltglass.

Draws person names from /usr/share/dict/propernames and place names from
geological roots using secrets.SystemRandom (/dev/urandom). Rejects stock
LLM names listed in BLOCKLIST.

Usage:
  python3 tools/saltglass_mapgen/namegen.py --count 10
  python3 tools/saltglass_mapgen/namegen.py --place 5
  python3 tools/saltglass_mapgen/namegen.py --check "some text with names"
"""
import argparse
import re
import secrets
import sys

BLOCKLIST = {
    "kaelen", "voss", "vance", "thorne", "vesper", "sylva", "lyra", "rowan",
    "cassian", "corvus", "aegis", "meridian", "cinderhollow", "ironspire",
    "elara", "seraphina", "lysander", "elias", "aria", "kael", "zephyr",
    "thorn", "ashford", "blackwood", "silas", "orion", "luna", "nyx",
}

PLACE_PREFIX = [
    "Silt", "Gorse", "Galena", "Pumice", "Cobalt", "Tal", "Sedge", "Marl",
    "Loam", "Pyrite", "Slag", "Peat", "Brine", "Flint", "Basalt", "Shale",
    "Gypsum", "Alum", "Chert", "Tuff", "Scoria", "Mica", "Ochre", "Umber",
    "Feld", "Cinder", "Ballast", "Fen", "Dross", "Quartz",
]
PLACE_SUFFIX = [
    "barrow", "ford", "reach", "terrace", "clock", "landing", "mills", "fell",
    "cut", "hollow", "wick", "marsh", "gate", "stead", "holm", "scar", "down",
    "mouth", "lode", "ridge",
]

_rng = secrets.SystemRandom()


def load_names(path="/usr/share/dict/propernames"):
    with open(path) as f:
        return [n.strip() for n in f if n.strip().isalpha() and len(n.strip()) >= 3]


def is_banned(name):
    return name.lower() in BLOCKLIST


def person(names):
    while True:
        n = _rng.choice(names)
        if not is_banned(n):
            return n


def full_person(names):
    return f"{person(names)} {person(names)}"


def place():
    while True:
        p = _rng.choice(PLACE_PREFIX) + _rng.choice(PLACE_SUFFIX)
        if not is_banned(p):
            return p


def check_text(text):
    words = re.findall(r"[A-Za-z']+", text)
    return sorted({w for w in words if is_banned(w)})


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--count", type=int, default=0, help="first names")
    ap.add_argument("--full", type=int, default=0, help="first+last names")
    ap.add_argument("--place", type=int, default=0, help="place names")
    ap.add_argument("--check", type=str, default=None, help="scan text for banned names")
    a = ap.parse_args()
    if a.check is not None:
        bad = check_text(a.check)
        if bad:
            print("BANNED:", ", ".join(bad))
            sys.exit(1)
        print("clean")
        return
    names = load_names()
    for _ in range(a.count):
        print(person(names))
    for _ in range(a.full):
        print(full_person(names))
    for _ in range(a.place):
        print(place())


if __name__ == "__main__":
    main()
