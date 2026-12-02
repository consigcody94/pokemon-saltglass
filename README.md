# Pokémon Saltglass

A custom Game Boy Advance RPG set in Osterra, built on [pokeemerald-expansion](https://github.com/rh-hideout/pokeemerald-expansion). The [Night Shift guide](docs_saltglass/NIGHT_SHIFT.md) takes you through Talclock’s ferry exchange, its two casino tables, Miriam’s stage act and the decision Tareq remembers.

## Build your own copy

Install the [host tools and ARM toolchain](INSTALL.md), then run from the repository root:

```sh
./tools/setup-multiboot.sh
make -j8
```

The setup script downloads the original engine’s three small link-cable payloads at a pinned upstream revision. It does not need a commercial ROM or a save. The resulting local game image is `pokeemerald.gba`. Game images, player saves and emulator states are excluded from this repository.

## Test

```sh
python3 tools/saltglass_mapgen/validate_world.py
python3 tools/qa/test_night_clue.py
make -j8 check
MGBA_CORE=/absolute/path/to/mgba_libretro.dylib tools/qa/night_shift/run.sh
```

Use the matching libretro .so on Linux. The field suite requires a locally built ROM and ELF, a C compiler, Python 3 and `arm-none-eabi-nm` on PATH. It creates disposable saves in a temporary directory. Set `LEGACY_BUILD` to a previous Saltglass build directory to include the battery-save migration test. The field suite plays the casino and both power routes and checks all 227 Osterra map headers. The native suite includes Sluice Ball capture, failure and storage regressions.

[Story bible](docs_saltglass/story_bible.md) · [Field atlas](docs_saltglass/Osterra-field-atlas.png) · [Credits](CREDITS.md)
