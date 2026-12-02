#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
rev=4a6cb621cced5164604468efd84ab07fe3640f7d
for blob in mb_berry_fix mb_colosseum mb_ereader; do
    target="data/$blob.gba"
    if [ ! -s "$target" ]; then
        curl --fail --location --retry 2 "https://raw.githubusercontent.com/rh-hideout/pokeemerald-expansion/$rev/$target" --output "$target.part"
        mv "$target.part" "$target"
    fi
done
