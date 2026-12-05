<p align="center">
  <img src="docs_saltglass/readme/banner.png" alt="Pokémon Saltglass: a Game Boy Advance RPG set in Osterra" width="100%">
</p>

<p align="center">
  <img alt="Platform: Game Boy Advance" src="https://img.shields.io/badge/platform-Game%20Boy%20Advance-111d2c?style=flat-square&labelColor=2d404a">
  <img alt="Built on pokeemerald-expansion" src="https://img.shields.io/badge/engine-pokeemerald--expansion-99c7bb?style=flat-square&labelColor=2d404a">
  <img alt="Region: Osterra" src="https://img.shields.io/badge/region-Osterra-f7ddb1?style=flat-square&labelColor=2d404a">
  <img alt="Fan project" src="https://img.shields.io/badge/fan%20project-non--commercial-779d98?style=flat-square&labelColor=2d404a">
</p>

<p align="center">
  <a href="#the-story">The story</a> ·
  <a href="#play-the-night-shift">The Night Shift</a> ·
  <a href="#the-region">The region</a> ·
  <a href="#build-your-own-copy">Build</a> ·
  <a href="#test">Test</a> ·
  <a href="#credits">Credits</a>
</p>

---

## The story

Thirty years ago a geothermal rupture split the basin of **Osterra**. Caustic brine-ash flooded the coast and hardened in the air into translucent **saltglass**. Out of the rationing rose the **Pellucid Trust**, which pinned eight pressurized **Bore-Locks** into the fault lines. They keep the city's water and hospitals running. They are also slowly salting the outer towns into dead flats.

You are a seventeen-year-old field surveyor posted to **Siltbarrow**, carrying a prototype **Core Sounder** that can read the true pressure under every Bore-Lock. Your rival **Tareq** signs on with the Trust's Junior Inspectorate for the most ordinary reason there is: the company clinic in Marlmills is the only place treating his brother. Underground, the **Peatfire** union cuts pipelines to save the water tables. And in a half-sunken slag pit, the calm, polite **Order of the One Door** asks every trainer the same question: which legend will you walk through with?

Nobody in Osterra is a cartoon villain. Every inspector has a spreadsheet and every saboteur has a clinic downstream.

## Play the Night Shift

<p align="center">
  <img src="docs_saltglass/readme/gameplay.png" alt="Six screenshots: the Talclock ferry exchange, the Undertow table, the Lockmaster puzzle, the Blue Hour, the Sluice Ball and Tareq in Marlmills" width="100%">
</p>

Five paces west of the Talclock Mart is the old ferry exchange, and after dark it runs a shift of its own.

| | |
|---|---|
| **Undertow** | Stake two ferry tokens and draw glass and amber chips from the bag. Bank before the faults come up. The table shows every chip left and the exact chance of a fault. |
| **Lockmaster** | Tilt the board with the D-pad and slide the tug until it stops on D. Two shift boards alternate, and B undoes a move. |
| **The Blue Hour** | Miriam and Froslass are rehearsing. Ring the bell the moment the fan opens. |
| **Sluice Ball** | A brass-and-teal lock float with a 3× catch rate on a fishing line. Three ferry tokens buy one at the brass locker. |
| **The power switch** | Read the ledger and both gauges, then choose. Both choices leave a different shift report, and Tareq remembers which one you made. |

Nothing in the story requires a wager. The full walkthrough is the [Night Shift guide](docs_saltglass/NIGHT_SHIFT.md).

<p align="center">
  <img src="docs_saltglass/readme/night-shift-screens.png" alt="The Night Shift: ferry exchange, Undertow, Lockmaster, The Blue Hour, crew issue and Marlmills" width="72%">
</p>

## The region

<p align="center">
  <img src="docs_saltglass/Osterra-field-atlas.png" alt="Field atlas of Osterra showing thirteen settlements from Siltbarrow to Gypsumwick" width="100%">
</p>

Thirteen settlements across three seas, from the salt flats of Siltbarrow to Pellucid Hall at the top of the grid, and 227 maps in all. Some of the region's Pokémon have adapted to the brine: meet the Osterrian forms and two of the Gym Leaders below.

<p align="center">
  <img src="docs_saltglass/readme/osterra-gym-leaders.png" alt="Gym Leaders Shawn of Sedgelanding (Grass) and Miriam of Gypsumwick (Ghost)" width="49%">
  <img src="docs_saltglass/readme/osterrian-forms.png" alt="Osterrian regional forms" width="49%">
</p>

More: the [story bible](docs_saltglass/story_bible.md) and the [legend guide](docs_saltglass/legend_guide.md).

## Build your own copy

This repository holds source and original assets only. It contains no commercial ROM, no game image and no saves.

Install the [host tools and ARM toolchain](INSTALL.md), then run from the repository root:

```sh
./tools/setup-multiboot.sh
make -j8
```

The setup script downloads the original engine's three small link-cable payloads at a pinned upstream revision. It does not need a commercial ROM or a save. The resulting local game image is `pokeemerald.gba`. Game images, player saves and emulator states are excluded from this repository.

**Saves:** back up your battery save, keep its filename paired with the ROM, and use the game's own Save command. Emulator save states belong to the ROM build that created them.

## Test

```sh
python3 tools/saltglass_mapgen/validate_world.py
python3 tools/qa/test_night_clue.py
make -j8 check
MGBA_CORE=/absolute/path/to/mgba_libretro.dylib tools/qa/night_shift/run.sh
```

Use the matching libretro `.so` on Linux. The field suite requires a locally built ROM and ELF, a C compiler, Python 3 and `arm-none-eabi-nm` on PATH. It creates disposable saves in a temporary directory. Set `LEGACY_BUILD` to a previous Saltglass build directory to include the battery-save migration test.

The field suite plays the casino and both power routes and checks all 227 Osterra map headers. The native suite includes Sluice Ball capture, failure and storage regressions.

## Where things live

| Path | What it is |
|---|---|
| `docs_saltglass/` | Story bible, Night Shift guide, legend guide, field atlas, release notes |
| `tools/saltglass_mapgen/` | The Osterra world generator, scene scripts and world validator |
| `tools/qa/` | Emulator-driven field tests and regression suites |
| `src/night_shift.c` | Undertow and Lockmaster table logic |
| `FEATURES.md` | Everything the underlying engine provides |

## Credits

Saltglass is built on [pokeemerald-expansion](https://github.com/rh-hideout/pokeemerald-expansion) by RHH and its contributors, which is built on the [pret pokeemerald](https://github.com/pret/pokeemerald) decompilation. Their names are in [CREDITS.md](CREDITS.md).

Pokémon Saltglass is a non-commercial fan project. It is not affiliated with, endorsed by or sponsored by Nintendo, Game Freak, Creatures or The Pokémon Company. Pokémon and all related names are trademarks of their respective owners.
