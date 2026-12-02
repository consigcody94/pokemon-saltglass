# Pokémon Saltglass: Osterra field release
December 2, 2026

Open the GBA file in mGBA. Start a new game for the cleanest first run. Keep a copy of an existing battery save before switching builds. Old emulator save states contain addresses from the previous ROM and should not be loaded.

## What changed
- Tareq's starter battle now works from the Conservatory pens. Previously the battle tried to animate an object that had already been removed. The first spar can end without costing you the story if your starter loses.
- Thirty exploration maps have a visible supply and a hidden item each. Early finds help you stay on the road; later ones include evolution items, recovery supplies and a Rare Candy. The 107 legendary chambers stay focused on their encounters.
- The Sub-Basin valves now have pressure dials. After the trial and both valves, talk to Tareq for the Order's Master Ball. He keeps it if your bag is full.
- Giratina is the Order of the One Door's god. Pandora witnessed the theft of its seal. Maureen holds it. There is no protective Warden in Giratina's chamber.
- Shawn and Miriam have original battle portraits. Osterrian Torkoal, Breloom and Lanturn have regional battle, follower and icon colors, with separate shiny palettes.
- Legendary chambers have stone inlays near their encounters. The Sanctum and Rift Descent now have original eight-bar scores sharing a melodic phrase. Six puzzle gyms give room-specific clues. The field atlas includes both offshore towns.

## What was played and checked
- A fresh mGBA core ran the actual release candidate. Its QA warp visited all 227 Osterra maps and compared each live map header with the linked ROM. All matched, including 128 through 226. The prior distributed ROM and the debugger's linked ROM were different builds.
- Selected Squirtle, advanced through Tareq's battle, and entered both Shawn's and Miriam's battles. Each displayed the new portrait and sent out the correct opening Pokémon.
- Tested the Steam door, trying exhaust too early, intake, exhaust, and Tareq's completed reward. Collected a visible Potion and a hidden Antidote. Read the Gorseford gauge and filed its survey.
- With badge prerequisites supplied in an isolated test game, followed the Lake Spirits keeper to the stone, entered Uxie's sanctum and returned to Sedgelanding. A separate fixture opened Maureen's battle; Oskar's yacht battle was also opened. These checks exercised the encounters, not campaign-length battle balance.
- The map generator's validator passed all 227 maps. The Colab T4 portrait job terminated after returning its images. The ROM was not published.

## Broader playtest
This is a playable local release, not a completed start-to-Champion playthrough. A continuous campaign run, player-side Terastallization, the Fly menu round trip, level-cap behavior at a badge boundary, and long-run difficulty remain outside the checks above. Gym geometry still uses the imported puzzles, and some outdoor props and background NPCs retain their Emerald shapes.
