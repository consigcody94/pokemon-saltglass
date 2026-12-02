# Pokemon Saltglass: handoff (Claude -> agy), 2026-12-01

Fan ROM on `rh-hideout/pokeemerald-expansion`, region **Osterra**. Taken over from agy session
`0c642fc2` after its swarm died on 429 quota errors. Story bible (with the Legendary Codex) is in
`docs_saltglass/story_bible.md` and in agy's brain folder for that session. Live dashboard:
https://claude.ai/artifact/7DGbJ5NcLuA57Yv4iv88Gr

## Current local release: The Night Shift

Use `dist/pokemon-saltglass.gba`. [The Night Shift guide](docs_saltglass/NIGHT_SHIFT.md) covers the Talclock ferry exchange, casino, Miriam, new ball, power routes, and test results. The previous playable ROM is archived in `dist/recovery/pre-night-shift-2026-12-02.gba.gz`. Keep the player's own battery save separate.

## Previous local release: December 2

Use `dist/pokemon-saltglass.gba`. See [field release and playtest](docs_saltglass/FIELD_RELEASE_2026-12-02.md) for the new gameplay, tested paths and remaining campaign checks. Archived session summaries below describe earlier builds. The map-128 report is closed on the distributed build, all 227 live headers matched, and the new starter, portraits, item pickups and Master Ball scene are included. Use the matched ROM and link map with `python3 tools/qa/map_headers.py` for future live surveys.

## Build

```bash
export TC=/Volumes/USB/toolchains/arm-gnu-toolchain-15.3.rel2/arm-gnu-toolchain-15.3.rel2-darwin-arm64-arm-none-eabi
export PATH=$TC/bin:$PATH PKG_CONFIG_PATH=/opt/homebrew/lib/pkgconfig
python3 tools/saltglass_mapgen/regen.py          # regenerates every generated map, layout, trainer, flag, encounter
make -j8 TOOLCHAIN=$TC                           # -> pokeemerald.gba
```

Music (only when `tools/music_src/*.mid` change):
`PYTHONPATH=/Volumes/USB/cache/pylibs python3 tools/music/register_songs.py`

Never hand-edit generated folders under `data/maps/<Osterra map>` or `data/layouts/<Osterra map>`:
edit the generators in `tools/saltglass_mapgen/` and rerun `regen.py`.

## What is built (compiles clean)

Current ROM: `dist/pokemon-saltglass.gba` (built 2026-12-01, 25.4 of 32 MB used).


- **206 Osterra maps**, all composed (no vanilla layouts outdoors, in caves or in houses):
  10 towns, 10 routes, 3 seas with 7 legend islands + ferry from Talclock, Galena Seam Cavern,
  the Choosing Hall, 107 sanctum caves, generated house interiors.
- **Per-town palettes** (`retheme.py`): Siltbarrow salt-white, Gorseford ochre, Galenabarrow quarry
  grey, Pumice ash, Cobaltreach cobalt with slag pools, plus 9 more themes for Acts 2-3 and the sea.
- **Opening**: arrive by salt-hauler train at Siltbarrow Halt, Vivek gives Running Shoes, Byron
  signs you into the **Starter Conservatory** (27 pens, every starter from Gen 1-9, pick by walking
  up to it), Tareq battles with the type counter, Byron gives Pokedex + DexNav + survey permit,
  Trust checkpoint opens. Siltbarrow has its own Center and Mart.
- **8 gyms** (Margot, Rajiv, Sherri, Shawn, Paul, Arnold, Jingbai, Ozan), Elite Four + Champion
  Alvin Lloyd, Hall of Fame. Surf unlocks with badge 3 (Talclock), HM Surf from Sherri.
- **All 107 legendaries/mythicals**: Choosing Hall Registry (badge gates, Hall of Fame for
  mythicals), a Warden per sanctum, catch-or-lose, Archivist revive for money. The **Order of the One
  Door** (cult whose creed is picking ONE legendary): the Doorkeeper gifts one of nine at Lv 50 after
  4 badges. Drossmouth chapel with High Chooser Maureen, Barrett and Vince.
- **3 Osterrian variants** (Torkoal Fire/Steel, Breloom Grass/Poison, Lanturn Water/Fire) and
  3 signature moves (Galena Shear, Slag Vent, Trust Surge).
- **26 music tracks** made on Colab (MusicGen -> basic-pitch -> GBA MIDI) for towns, routes, sea,
  caves, gym, rival, Elite Four, Champion, legend battles.
- **21 custom trainer sprites** made on Colab (SDXL + pixel-art LoRA -> 64x64 GBA), for leaders,
  E4, Champion, rival, Trust, Peatfire, the Order, Wardens.
- Followers (HGSS style), NPC followers, DexNav enabled.

## Session 2 additions (2026-12-01)

- **Opening**: Byron's intro is a radio call on the night train (salt-flat dusk backdrop,
  `tools/art/speech_bg.py`). New title backdrop with pulsing saltglass crystals and the train
  (`tools/art/title_scene.py`). Emerald's truck intro is gone; text speed defaults to Fast.
- **Train + station**: loco, passenger coach and salt hopper (`tools/art/train.py`) arrive from the
  east, stop at Siltbarrow Halt and back out. Station building, platform, buffer stop and picket
  fence are custom metatiles appended to the Silt tileset (`station.py`, `rails.py`, via `retheme.py`).
  Siltbarrow is 44 wide so the track runs past the camera.
- **Characters**: new boy/girl players and rival Tareq (`tools/art/player_sprites.py`,
  `player_pics.py`; concepts in `art_brief/out/`). Overworld sheets are palette recolours of
  Brendan/May; Tareq (`OBJ_EVENT_GFX_SG_TAREQ`) and Prof. Heidi Byron (`OBJ_EVENT_GFX_SG_BYRON`) are
  new NPC sprites. Owner confirmed the professor stays Heidi Byron.
- **Map clean-up**: forest edge tiles (`Canvas.bake_tree_edges`), door paths and flower beds
  (`connect_doors`, `garden_doors`), tree rings instead of random singles, full Mart roof,
  Conservatory pens (tall grass / scorched ground / pool, starters never on water), Cobaltreach slag
  pools are solid and not surfable.
- **Live QA**: the ROM has a dormant warp hook (`gQaWarp` in `src/overworld.c`); `tools/qa/survey.py`
  warps through every Osterra map in mGBA and stitches in-game images to `qa/live/`.
  `tools/qa/newgame.sh` plays a fresh new game to the first map.
- **Water towns** (`routes.compose_isle_town`, `world2.TOWNS` style "isle"): BASALTHOLM (gym 3,
  SHERRI, Sootopolis ice-floor puzzle) and GYPSUMWICK (gym 6, ARNOLD, Dewford dark-room puzzle, snow).
  Talclock and Sedgefell no longer have gyms. Reach them by the Talclock ferry (menu: Basaltholm any
  time, open seas after badge 3, Gypsumwick after badge 5) or by Surf: each town's north edge
  connects to the West/East Sea map. A docked ferry boat sprite (`OBJ_EVENT_GFX_SG_FERRY`,
  `tools/art/train.py`) sits at every pier; departures play SE_SHIP. Gypsumwick's gym door has a
  guard until badge 5. Fly flags `FLAG_VISITED_BASALTHOLM/GYPSUMWICK` (0x4B/0x4C); both are on the
  region map as island towns (`tools/art/region_map.py` ISLE_TOWNS).
- **Research**: `docs_saltglass/research_github_improvements.md` (GitHub/upstream options, ranked top 10).
- **Vehicles** (`tools/art/vehicles.py`, run after `train.py`): redrawn steam train (loco, coach, salt hopper), salt ferry, motor yacht and a two-object cruise liner (`SG_CRUISE_BOW` + `SG_CRUISE_STERN` 4 tiles right). Liner and yacht are moored in Basaltholm's south harbor.
- **Party yacht quest** (`world2.YACHT_TRAINERS`, `_yacht_maps`): gym 6 leader is now MIRIAM (namegen; replaced ARNOLD, battle pic is a recoloured Glacia, overworld `SG_MIRIAM`). After badge 5 her gym guard says she is partying on the yacht off Basaltholm. A bouncer by the yacht lets 5-badge trainers aboard (`BasaltholmYacht` deck from SSTidalCorridor, `BasaltholmYachtCabins` from SSTidalRooms). Beat host OSKAR (Lv 51-53), talk to MIRIAM, `FLAG_GYM6_LEADER_BACK` (0x2D) opens her gym. Five optional rich trainers (Lv 57-62, Full Restores) are the badge-7 challenge. Live-checked: deck, Miriam dialogue, deckhand back to shore, bouncer gate. Not yet played: the battles and the full hand-in.
- **Osterra buildings via Porytiles** (2026-12-01): every outdoor building is original Osterra art: 3 houses, Center (coral dome, colours protected from town recolours), Mart (indigo awning), gym (granite hall), lab (roof garden). `tools/art/os_buildings.py` draws them (textures repeat on the 8 px grid so tiles dedupe; each building <= 15 colours) -> `tools/saltglass_mapgen/porytiles_build.py` compiles with Porytiles 2.0.0 (`/Volumes/USB/tools/bin/porytiles`) in a throwaway workspace (`/Volumes/USB/cache/saltglass_porytiles`, never touches the game's C files) into palettes 6-10 -> `data/tilesets/secondary/osterra_buildings/` -> `buildings_merge.py` writes each town secondary from it in `retheme.py`. Emerald's Petalburg content is no longer in any Osterra secondary (nothing used it once the stamps changed). Ids: buildings 512-727, rail 728, station 729+; Silt secondary 450/512 tiles, others 352. All `kit.STAMPS` building footprints and door columns are unchanged; doors are MB_NON_ANIMATED_DOOR (no door animation). Verified in mGBA: house, Center (in and out), gym. Rerun art + porytiles_build.py only when the art changes. Porytiles 2.0.0 quirks: create-tileset crashes and vanilla Petalburg will not round-trip, so the workspace imports an empty stub secondary. Still Emerald: primary-tileset props (trees, signs, flowers, fences, water).
- **Legendaries spread out** (`tools/saltglass_mapgen/legend_sites.py`, 2026-12-02): each of the 26 legend groups has a triangle stone (OBJ_EVENT_GFX_DEOXYS_TRIANGLE) somewhere in the world (sea islands, routes, towns, Galena Seam Cavern, Pellucid Hall, the Conservatory). It stays sealed until the player talks to that group's keeper NPC in another town; 9 groups need two keepers in order. Badge/HoF gates still apply. Sanctum ladders now return to their stone. The Choosing Hall Registrar is a codex that only names the first keeper; Archivist and Doorkeeper unchanged. Flags FLAG_CLUE*_<GROUP> follow the legend flags in flags_legends.h. Spoiler table: `docs_saltglass/legend_guide.md`. Giratina is the Order of the One Door's god ('door' group, Lv 75): broken statue + SHRINE KEEPER PANDORA in Sedgefell give FLAG_CLUE1_DOOR; beating HIGH CHOOSER MAUREEN (new trainer, Lv 71-74, Drossmouth chapel, after Barrett and Vince and 8 badges) sets FLAG_CLUE_DOOR. Keeper names come from namegen.py. Checked in mGBA: sealed stone and keeper badge gate. Not yet played: a full keeper -> stone -> sanctum run.
- **Also this session**: skip-intro option (gender + name only), 10 modern features (EXP Share,
  Saltglass Core Tera, night encounters, level caps, type display, weather, Survey Log errands,
  imported puzzle gyms, Fly, visible wild Pokemon), unique character sprites (`tools/art/characters.py`)
  and Osterra recolours of every interior/NPC/trainer palette (`tools/art/osterra_recolor.py`).

## Not done / for agy (image work was reserved for agy)

1. **Tile art**: buildings and props are Emerald shapes in new palettes. Custom building/prop
   tiles per town would finish the "not Emerald" look. Region Town Map screen and title screen are
   still Hoenn art; MAPSEC positions on the region map are placeholders.
2. **Sprites**: Osterrian variants reuse base species art (need recolored front/back/icon/overworld);
   Shawn and the player need sprites (generated ones were unusable); NPC overworld sprites are stock.
3. **Interiors**: Centers/Marts are the standard layouts; gyms reuse Rustboro/Dewford layouts with
   new trainers; no gym puzzles yet.
4. **Story gaps**: the Rift Descent / Saltglass Sub-Basin finale dungeon (Heatran/Volcanion
   equalization), the three Pick-One Trials, Tareq's Act 3 defection and reconciliation are
   designed in the bible but not scripted. Fly destinations and the new-game default respawn need
   checking.
5. **Music**: transcriptions are uneven; some tracks are thin. Re-generate or hand-tune MIDI.
6. **Testing**: live map survey in progress (see Live QA). Use mGBA on port 18825 only (never 18805,
   that is the emerald-stream kit).
7. Vanilla Hoenn/Kanto maps are still in the ROM (unreachable). Pruning them frees space.

## Session 3 status (2026-12-01, stopped by owner)
- Act 3 built: tools/saltglass_mapgen/story_act3.py (Tareq map scene in Sedgefell, defection in Loamcut, Rift Descent with 4 Trust guards, Saltglass Sub-Basin trial doors + two valves + Tareq reconciliation, Victory Road gate now FLAG_SUB_BASIN_CLEARED, champion epilogue by trial door). Flags 0x2E/0x2F/0x4D/0x4E/0x4F/0x54, VAR_SG_TRIAL 0x4091.
- Fixed: night-music table out-of-bounds crash (src/overworld.c GetNightMusicFromTrack).
- OPEN, blocking: maps numbered 128+ in gMapGroup_Osterra (99 maps: most sanctums, Rift Descent, Sub-Basin) load a garbage header. Map numbers were s8; switched to u8 in WarpData and warp helpers, but map 128 still fails. See docs_saltglass/ISSUE_LOG.md #6 for the trace method and next steps.
- Not done: Act 3 untested in game (blocked by the above), Shawn/Miriam battle pics (Colab 503), item spread across all maps, Master Ball story scene, items 33-37, 40, 42.
- Full issue log: docs_saltglass/ISSUE_LOG.md

## Rules the owner set

- Names come from `tools/saltglass_mapgen/namegen.py` (urandom), never stock LLM names.
- No em dashes in game text. Delete test ROMs, logs and renders when done with them.
- Image generation goes to agy; Claude may use Colab for generation (stop sessions after).
- Anything that sends, posts or publishes needs the owner's explicit yes.

## Key files

| What | Where |
|---|---|
| Generators | `tools/saltglass_mapgen/` (`regen.py` runs all) |
| World data | `world_spec.py`, `siltbarrow_spec.py`, `act1_layouts.py`, `world2.py`, `legends.py`, `legendaries_spec.py` |
| Layout kits | `kit.py` (outdoor), `cave.py`, `interior.py`, `routes.py`, `towns.py`, `retheme.py` |
| Trainers | `trainers_spec.py` -> `src/data/osterra/trainers.party` -> `sync_trainers.py` |
| Music | `tools/music/` + `tools/music_src/*.mid`; Colab scripts in `tools/colab/` |
| Art | `tools/art/import_trainer_pics.py`; sprites `graphics/trainers/front_pics/sg_*.png` |
| Renders | `tools/saltglass_mapgen/render_tiles.py`, `render_world.py` (write to `qa/renders/`, delete after use) |
