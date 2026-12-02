# Pokemon Saltglass: 8-Gym Story Bible & Osterra Region Spec

> [!IMPORTANT]
> **Creative Canon & Zero-Trope Naming:** Every character, town, and faction name in **Pokemon Saltglass** was rolled via `secrets.SystemRandom()` (`/dev/urandom`) against `/usr/share/dict/propernames` and geological roots. All `/swarm` workers must also draw minor route-trainer names from `tools/saltglass_mapgen/namegen.py` rather than defaulting to stock LLM names.

---

## 1. High Concept & World Premise

Thirty years before the game begins, a deep-crust geothermal rupture split the basin of the **Osterra Region**, flooding coastal aquifers with caustic brine-ash that hardens on contact with air into translucent **Saltglass**. While lowland farms withered, the fracture exposed rich subterranean seams of high-density thermal ore.

Out of the emergency rationing rose the **Pellucid Trust**, an infrastructure combine directed by **Alvin Lloyd**. Pellucid built eight pressurized **Bore-Locks** pinned directly into Osterra's provincial fault lines. Publicly, the Bore-Locks stabilize seismic pressure and pipe clean desalinated water and power to Osterra's urban core. Privately, Lloyd's inner board is over-throttling the Bore-Locks to harvest bio-thermal output from dormant titans (**Heatran** and **Volcanion** trapped beneath the Saltglass Basin), knowingly salting outer towns into dead flats to keep metropolitan industrial yields high.

Fighting them in the dark is **Peatfire**, an underground sabotage union led by **Giles Francois**, a former League finalist whose home anchorage was written off during an unreported Bore-Lock venting trial. Peatfire cells cut Pellucid pipelines to relieve pressure on frontier water tables, even when sudden pressure drops threaten town clinics and smelters.

### Third Faction: The Order of the One Door (corrected 2026-12-01)

Not a cult named "Choose a Legendary": a cult whose whole creed is **picking one legendary**. The Order believes the rupture opened a door for the legends, that a door can be walked through only once, and that every guest must choose which legend to take through it. Pellucid wants the titans as fuel and Peatfire wants them left alone; the Order wants each trainer to **choose exactly one**, and to earn the rest the hard way. Names rolled with `namegen.py` (`/dev/urandom`):

- **High Chooser Maureen**, founder, a former Pellucid Trust seismologist who logged the first titan heartbeat under the basin.
- **Barrett** (Warden of the First Door) and **Vince** (Warden of the Second Door), her lieutenants.
- Base: **Drossmouth**, a half-sunken slag-pit settlement in Act 2. Members wear grey salt-cloth and say "pick a door".
- **Gameplay hook (built):** the **Doorkeeper** in the Choosing Hall gives the player **one** legendary at level 50, once, after 4 badges, from nine: Heatran, Groudon, Kyogre, Reshiram, Zekrom, Xerneas, Yveltal, Solgaleo, Lunala. The choice marks that legend's sanctum Claimed. The other 98 legends must be earned in their sanctums.
- **Pick-One Trials (Act 2 and 3 story beats):** at three points the Order forces a choice among three vents; the unchosen two seal, and the choice changes the epilogue.
- Tone: unnerving, calm, polite. They never shout. Barrett and Vince battle you only after you decline a choice.
- **The three vents:** Heatran ("Furnace Door"), Volcanion ("Steam Door"), Groudon ("Bedrock Door").

### Narrative Pillars
1. **Grounded Stakes, No Cartoon Villains:** Every Pellucid Trust inspector has a real spreadsheet justification (keeping core hospital grids and desalination plants running); every Peatfire saboteur risks civilian collateral damage.
2. **Gym Leaders as Municipal Superintendents:** Osterra's eight Gym Leaders run local quarries, foundries, locks, and observatories caught between Pellucid supply contracts and their neighbors' survival.
3. **Pragmatic Rival Arc:** Your rival **Tareq** signs on with the **Pellucid Junior Inspectorate** after Badge 1, not out of spite, but because Pellucid's company clinic in Marlmills is the only facility treating his younger brother **Justin** for brine-lung.

---

## 2. Principal Cast (`/dev/urandom` + `/usr/share/dict/propernames` Roll)

| Character | Role | Profile & Arc |
|---|---|---|
| **Player** | Byron's Field Surveyor | 17-year-old apprentice surveyor newly stationed in **Siltbarrow**. Carries the **Core Sounder** prototype capable of logging true fault pressure beneath each Bore-Lock. |
| **Prof. Heidi Byron** | Disbarred Hydrologist | Former Pellucid Trust Chief Hydrologist fired five years ago for refusing to sign falsified brine-seepage reports. Runs an independent field station in Siltbarrow. |
| **Tareq** | Primary Rival | Sharp, pragmatic local from Siltbarrow's lower flats. Enlists in the Pellucid Inspectorate to pay for his brother **Justin**'s treatment. Pivots from friendly competitor to conflicted company enforcer before defecting in Act 3. |
| **Vivek** | Siltbarrow Caretaker | Runs the surveyor bunkhouse in Siltbarrow; outfits you with Running Shoes and field rations on morning one. |
| **Alvin Lloyd** | Pellucid Trust Director | Chief architect of the Bore-Lock grid. Soft-spoken actuary convinced sacrificing the outer 20% of Osterra is the only arithmetic that saves the inner 80%. |
| **Commander Tanaka** | Pellucid Field Chief | Act 1-2 antagonist overseeing Bore-Lock security detachments; views outer settlements as replaceable buffer zones. |
| **Inspector Wolfgang** | Pellucid Act 1 Sub-Boss | Mid-level Trust engineer clamping the Galena Seam spring in Act 1; reluctant bureaucrat forced to battle when you unseal Galenabarrow's water supply. |
| **Giles Francois** | Peatfire Coordinator | Underground union tactician introduced via his field runner **Saad** in Act 1 before leading the Mire summit in Act 2. |
| **Saad** | Peatfire Field Runner | Wounded courier who crosses your path on Gorseford Trail and later attempts a risky valve bypass at Cobaltreach. |

---

## 3. Complete 8-Gym & League Campaign Outline

```mermaid
flowchart TD
    A["Act 1 (Badges 1-2): Frontier Salinization\nSiltbarrow -> Galenabarrow -> Cobaltreach"] --> B["Act 2 (Badges 3-5): The Rationed Grid\nTalclock -> Sedgelanding -> Marlmills"]
    B --> C["Act 3 (Badges 6-8): Bore-Lock Criticality\nSedgefell -> Loamcut -> Pyritehollow"]
    C --> D["Finale: Saltglass Sub-Basin & Osterra League\nVent the Core -> Tareq Reconciliation -> Elite Four & Alvin Lloyd"]
```

### Full 8-Gym Progression Table

| Badge | Town | Leader & Civic Role | Type Specialty | Level Cap | Story Beat |
|---|---|---|---|---|---|
| **1. Galena Badge** | Galenabarrow | **Margot** (Quarry Master) | Rock | Lv. 15 | Inspector Wolfgang clamps Galena Seam Cavern, drying Galenabarrow's cisterns. Margot backs you once Byron's Core Sounder proves the clamp is artificial. |
| **2. Slag Badge** | Cobaltreach | **Rajiv** (Smelter Superintendent) | Fire / Steel | Lv. 22 | Tareq debuts in Pellucid Inspectorate coat; Peatfire runner Saad nearly ruptures Bore-Lock 1's coolant main; Rajiv tests your grit before granting passage inland. |
| **3. Sluice Badge** | Talclock | **Sherri** (Lockkeeper Chief) | Water / Ice | Lv. 30 | Pellucid withholds desalination membranes unless Talclock cedes harbor tariffs. |
| **4. Peat Badge** | Sedgelanding | **Shawn** (Bog Botanist) | Poison / Grass | Lv. 37 | Peatfire safehouse hidden in bioluminescent reed-bogs; first direct parley with Giles Francois. |
| **5. Busbar Badge** | Marlmills | **Paul** (Grid Dispatcher) | Electric / Psychic | Lv. 44 | Osterra's bright industrial hub where Justin is hospitalized; Tareq is promoted to Commander Tanaka's aide. |
| **6. Rime Badge** | Sedgefell | **Arnold** (Glacier Warden) | Ice / Ghost | Lv. 51 | Waste-heat dumping thaws highland barrows; Tareq uncovers Lloyd's contingency map writing off Siltbarrow. |
| **7. Overburden Badge** | Loamcut | **Jingbai** (Deep-Bore Foreman) | Ground / Dragon | Lv. 58 | Sub-crust drilling rig holding Volcanion in thermal lock; Tareq tears off his Trust badge and fights beside you. |
| **8. Pyrite Badge** | Pyritehollow | **Ozan** (Bastion Magistrate) | Dark / Steel | Lv. 64 | Final warden trial before descending into the Saltglass Sub-Basin to equalize Heatran and Volcanion without blacking out Osterra's hospitals. |
| **League Finale** | Pellucid Hall | **Elite Four + Alvin Lloyd** | Mixed Competitive | Lv. 72 | Full 6v6 Showdown-AI sets culminating in Director Alvin Lloyd's Sovereign Team and Osterra's grid compact epilogue. |

---

## 4. Starters, Osterrian Regional Variants & Signature Moves

### 4.1 Starter Trio (Basin Frontier)
Configured in `src/starter_choose.c` with regional level-up evolutions so final forms evolve naturally in single-player:
1. **Turtwig** (`SPECIES_TURTWIG` -> Grotle Lv. 18 -> **Torterra** Lv. 32, `Grass/Ground`)
2. **Cyndaquil** (`SPECIES_CYNDAQUIL` -> Quilava Lv. 14 -> **Hisuian Typhlosion** `SPECIES_TYPHLOSION_HISUI` Lv. 36, `Fire/Ghost`)
3. **Oshawott** (`SPECIES_OSHAWOTT` -> Dewott Lv. 17 -> **Hisuian Samurott** `SPECIES_SAMUROTT_HISUI` Lv. 36, `Water/Dark`)

### 4.2 Custom Osterrian Regional Variants (`SPECIES_CUSTOM_START` Block)
Implemented with custom `.pal` / `.png` recolored sprite sheets compiled via `gbagfx`, original Pokédex entries, bespoke base stats, and custom learnsets:

| Constant | Name & Typing | Base Stats (HP/Atk/Def/SpA/SpD/Spe) | Abilities | Palette & Lore |
|---|---|---|---|---|
| `SPECIES_TORKOAL_OSTERRA` | **Osterrian Torkoal** (`Fire/Steel`) | `70 / 75 / 145 / 90 / 85 / 20` (BST 485) | `White Smoke` / `Shell Armor` / HA: `Earth Eater` | Cobalt-slag shell veined with glowing amber saltglass; smelts brine-ash into pig iron. **Rajiv**'s Gym 2 Ace. |
| `SPECIES_BRELOOM_OSTERRA` | **Osterrian Breloom** (`Grass/Poison`) | `65 / 120 / 80 / 60 / 65 / 70` (BST 460) | `Effect Spore` / `Poison Heal` / HA: `Technician` | Slate-purple cap dusted in caustic salt-spores thriving across Pumice Terrace vents. |
| `SPECIES_LANTURN_OSTERRA` | **Osterrian Lanturn** (`Water/Fire`) | `115 / 50 / 68 / 86 / 86 / 65` (BST 470) | `Water Absorb` / `Flash Fire` / HA: `Illuminate` | Deep brine-vent angler with copper-crimson lure; obtainable in Cobaltreach Medbay & Supply via in-game trade/quest. |

### 4.3 Custom Signature Moves (`src/data/moves_info.h`)
1. **`MOVE_GALENA_SHEAR`** (`Rock`, Physical, 75 BP, 100% Acc, 15 PP): High critical-hit ratio (+1 stage) + 20% target Defense drop. Signature move of **Margot** (Gym 1).
2. **`MOVE_SLAG_VENT`** (`Fire`, Special, 75 BP, 100% Acc, 15 PP): Superheated slag wave that guaranteed lowers target Speed by 1 stage. Signature move of **Rajiv's Osterrian Torkoal** (Gym 2).
3. **`MOVE_TRUST_SURGE`** (`Steel`, Special, 80 BP, 100% Acc, 10 PP): High-voltage bore-conduit pulse with 20% paralysis chance. Signature move of **Inspector Wolfgang** & **Commander Tanaka**.

---

## 5. Act 1 World Atlas & Scene-by-Scene Script Specification (Phase 1 Build)

Act 1 comprises **12 custom maps** organized into three non-overlapping geographical clusters with balanced Gen 1-9 wild encounter tables and Showdown-formatted `.party` trainers.

```mermaid
flowchart LR
    subgraph ClusterA["Cluster A: Siltbarrow & Gorseford"]
        SH["Siltbarrow\nSurveyor Bunkhouse"] --> ST["Siltbarrow Town"]
        BL["Byron Hydrology Lab"] <--> ST
        ST -->|"North"| GT["Gorseford Trail\n(Route 1)"]
    end
    subgraph ClusterB["Cluster B: Galenabarrow"]
        GT -->|"North"| GB["Galenabarrow Town"]
        GB <--> GCM["Galenabarrow\nCenter & Mart"]
        GB <-->|"Mine Mouth"| GSC["Galena Seam Cavern\n(Dungeon)"]
        GB <--> GG["Galenabarrow Gym\n(Badge 1: Margot)"]
    end
    subgraph ClusterC["Cluster C: Cobaltreach"]
        GB -->|"East"| PT["Pumice Terrace\n(Route 2 + Tareq 2)"]
        PT -->|"East"| CR["Cobaltreach Town"]
        CR <--> CCM["Cobaltreach\nMedbay & Supply"]
        CR <--> CG["Cobaltreach Gym\n(Badge 2: Rajiv)"]
    end
```

### Scene-by-Scene Act 1 Progression
1. **Cold Open (`MAP_SILTBARROW_HOUSE`):**
   - A borehole tremor rattles the bunkhouse window. Caretaker **Vivek** hands you **Running Shoes** (`FLAG_SYS_B_DASH` active from minute one) and tells you **Tareq** already ran to Prof. Heidi Byron's station after the brine gauges spiked overnight.
2. **The Brine Telemetry (`MAP_SILTBARROW_BYRON_LAB`):**
   - **Prof. Heidi Byron** and **Tareq** examine pressure readings from Galenabarrow's spring. Byron entrusts you with her **Core Sounder** key item and lets you choose one of three acclimated starters (**Turtwig**, **Cyndaquil**, **Oshawott**).
   - **Rival Battle 1 (`TRAINER_TAREQ_LAB_*`):** Lv. 5 counter-starter battle inside the lab, followed by Pokédex (`FLAG_SYS_POKEDEX_GET`), 5 Poké Balls, and 3 Potions.
3. **Gorseford Trail (`MAP_GORSEFORD_TRAIL`):**
   - Curated wild table: Rookidee, Poochyena, Lotad, Tadbulb, Nacli, Shinx (Lv. 2-5).
   - Mid-trail scripted beat: injured Peatfire runner **Saad** drops a Pellucid pressure-clamp work order while evading Trust scouts, tipping you off that Galenabarrow's dry wells aren't natural.
   - Two introductory route trainers with CSPRNG-rolled names from `namegen.py`.
4. **Galenabarrow & Galena Seam Cavern (`MAP_GALENABARROW_TOWN` & `MAP_GALENA_SEAM_CAVERN`):**
   - Galenabarrow's Gym is closed while **Margot** inspects empty cisterns. Inside **Galena Seam Cavern** (wild Roggenrola, Zubat, Aron, Paldean Wooper, rare 5% **Osterrian Torkoal**, Lv. 6-10), you catch **Inspector Wolfgang** bolting a Pellucid throttle clamp onto the town spring.
   - **Boss Battle (`TRAINER_TRUST_WOLFGANG`):** Lv. 11 Magnemite, Lv. 12 Pawniard (`MOVE_TRUST_SURGE`). Beating Wolfgang releases the clamp; Margot arrives, verifies your Core Sounder log, and opens Galenabarrow Gym.
5. **Gym 1: Quarry Master Margot (`MAP_GALENABARROW_GYM`):**
   - Two Rock-type quarry hands + **Margot** (`TRAINER_LEADER_MARGOT`): Lv. 13 Nacli, Lv. 14 Anorith, Lv. 15 Hisuian Growlithe @ Oran Berry (`MOVE_GALENA_SHEAR`, Rock Tomb, Ember, Bite).
   - Rewards **Galena Badge** (`FLAG_BADGE01_GET`), TM Rock Tomb, and opens the east gate to Pumice Terrace.
6. **Pumice Terrace & Tareq's Enlistment (`MAP_PUMICE_TERRACE`):**
   - Salt-crust scrubland (wild Numel, Wattrel, Mudbray, Houndour, **Osterrian Breloom**, Lv. 11-16) with 4 trainers.
   - **Rival Battle 2 (`TRAINER_TAREQ_PUMICE_*`):** Tareq stops you wearing a new **Pellucid Junior Inspector** coat. He admits he signed a three-year Trust contract so **Justin** gets admitted to Marlmills Respiratory Ward. Team: Lv. 16 Corvisquire/Rookidee, Lv. 16 Elekid/Houndour, Lv. 18 Evolved Counter-Starter (Grotle / Quilava / Dewott).
7. **Cobaltreach Standoff & Gym 2 (`MAP_COBALTREACH_TOWN` & `MAP_COBALTREACH_GYM`):**
   - Outside Bore-Lock 1, **Commander Tanaka** corners Peatfire's **Saad** near a coolant junction. Smelter Superintendent **Rajiv** steps between them, barring Trust troops from locking down his workers' district.
   - Inside `MAP_COBALTREACH_CENTER_MART`, an off-shift vent diver offers **Osterrian Lanturn** (`SPECIES_LANTURN_OSTERRA`, Lv. 18) to surveyors who cleared Galena Seam Cavern.
   - **Gym 2: Superintendent Rajiv (`MAP_COBALTREACH_GYM`):** Three foundry trainers + **Rajiv** (`TRAINER_LEADER_RAJIV`): Lv. 19 Charcadet, Lv. 20 Tinkatuff, Lv. 22 **Osterrian Torkoal** @ Sitrus Berry (`MOVE_SLAG_VENT`, Iron Defense, Body Press, Clear Smog).
   - Rewards **Slag Badge** (`FLAG_BADGE02_GET`) and triggers Prof. Heidi Byron's urgent radio call warning that Pellucid just ordered a full lock-down at **Talclock**, closing Act 1 and teeing up Act 2.


---

## 7. The Legendary Codex (added 2026-12-01)

Every legendary, sub-legendary, Ultra Beast, paradox legend and mythical in Gens 1 to 9 is in the game: **107 species**. Rules:

- Each one lives in its own **Sanctum**, reached only through the **Registry** in the **Choosing Hall** (the Order of the One Door's records house, entered from a door in Cobaltreach).
- A **Warden** (5 Pokemon, 4 levels below the legend, ace +2) blocks the path. The Warden battles when you walk in and cannot be skipped.
- The legend is a wild battle at or above the gate level. Catch it or lose it. If it faints, it fades; the **Archivist** in the same hall calls it back for $50000 ($150000 for mythicals), so a failed attempt is a setback, not permanent.
- Gates: badges 3 to 8 open sanctums in tiers; mythicals need all 8 badges **and** the Hall of Fame.
- Story: each group has its own lore (below), told at the Registry and tied to the rupture, the Pellucid Trust, Peatfire and the Cult.

| Group | Legend | Level | Needs |
|---|---|---|---|
| Brine Cranes | Articuno | 42 | 3 badges |
| Brine Cranes | Zapdos | 42 | 3 badges |
| Brine Cranes | Moltres | 42 | 3 badges |
| Rift Beasts | Raikou | 46 | 4 badges |
| Rift Beasts | Entei | 46 | 4 badges |
| Rift Beasts | Suicune | 46 | 4 badges |
| Sky and Steam | Lugia | 58 | 6 badges |
| Sky and Steam | Ho-Oh | 58 | 6 badges |
| The Annex Project | Mewtwo | 72 | 8 badges |
| The Six Plates | Regirock | 50 | 5 badges |
| The Six Plates | Regice | 50 | 5 badges |
| The Six Plates | Registeel | 50 | 5 badges |
| The Six Plates | Regieleki | 56 | 6 badges |
| The Six Plates | Regidrago | 56 | 6 badges |
| The Six Plates | Regigigas | 64 | 7 badges |
| Dream Pair | Latias | 48 | 5 badges |
| Dream Pair | Latios | 48 | 5 badges |
| Tide and Bedrock | Kyogre | 65 | 7 badges |
| Tide and Bedrock | Groudon | 65 | 7 badges |
| Tide and Bedrock | Rayquaza | 70 | 8 badges |
| Lake Spirits | Uxie | 38 | 3 badges |
| Lake Spirits | Mesprit | 38 | 3 badges |
| Lake Spirits | Azelf | 38 | 3 badges |
| Time, Space and the Reverse | Dialga | 72 | 8 badges |
| Time, Space and the Reverse | Palkia | 72 | 8 badges |
| Time, Space and the Reverse | Giratina | 72 | 8 badges |
| The Furnace Titan | Heatran | 60 | 6 badges |
| Moon Warden | Cresselia | 44 | 4 badges |
| Swords of Justice | Cobalion | 45 | 4 badges |
| Swords of Justice | Terrakion | 45 | 4 badges |
| Swords of Justice | Virizion | 45 | 4 badges |
| Forces of Nature | Tornadus | 52 | 5 badges |
| Forces of Nature | Thundurus | 52 | 5 badges |
| Forces of Nature | Landorus | 52 | 5 badges |
| Truth and Ideals | Reshiram | 64 | 7 badges |
| Truth and Ideals | Zekrom | 64 | 7 badges |
| Truth and Ideals | Kyurem | 66 | 7 badges |
| Life and Death | Xerneas | 66 | 7 badges |
| Life and Death | Yveltal | 66 | 7 badges |
| Life and Death | Zygarde | 70 | 8 badges |
| The Four Tapus | Tapu Koko | 40 | 3 badges |
| The Four Tapus | Tapu Lele | 40 | 3 badges |
| The Four Tapus | Tapu Bulu | 40 | 3 badges |
| The Four Tapus | Tapu Fini | 40 | 3 badges |
| Sun and Moon | Cosmog | 55 | 6 badges |
| Sun and Moon | Solgaleo | 62 | 6 badges |
| Sun and Moon | Lunala | 62 | 6 badges |
| Sun and Moon | Necrozma | 72 | 8 badges |
| Type: Null | Type: Null | 45 | 4 badges |
| Ultra Beasts | Nihilego | 60 | 7 badges |
| Ultra Beasts | Buzzwole | 60 | 7 badges |
| Ultra Beasts | Pheromosa | 60 | 7 badges |
| Ultra Beasts | Xurkitree | 60 | 7 badges |
| Ultra Beasts | Celesteela | 60 | 7 badges |
| Ultra Beasts | Kartana | 60 | 7 badges |
| Ultra Beasts | Guzzlord | 64 | 7 badges |
| Ultra Beasts | Poipole | 62 | 7 badges |
| Ultra Beasts | Stakataka | 62 | 7 badges |
| Ultra Beasts | Blacephalon | 62 | 7 badges |
| Heroes of the Old Oath | Kubfu | 52 | 6 badges |
| Heroes of the Old Oath | Zacian | 68 | 8 badges |
| Heroes of the Old Oath | Zamazenta | 68 | 8 badges |
| Heroes of the Old Oath | Eternatus | 72 | 8 badges |
| Heroes of the Old Oath | Glastrier | 62 | 7 badges |
| Heroes of the Old Oath | Spectrier | 62 | 7 badges |
| Heroes of the Old Oath | Calyrex | 66 | 7 badges |
| Heroes of the Old Oath | Enamorus | 60 | 6 badges |
| The Four Ruins | Wo Chien | 58 | 6 badges |
| The Four Ruins | Chien Pao | 58 | 6 badges |
| The Four Ruins | Ting Lu | 58 | 6 badges |
| The Four Ruins | Chi Yu | 58 | 6 badges |
| Paradox Pair | Koraidon | 70 | 8 badges |
| Paradox Pair | Miraidon | 70 | 8 badges |
| Treasures of the Tide | Okidogi | 60 | 6 badges |
| Treasures of the Tide | Munkidori | 60 | 6 badges |
| Treasures of the Tide | Fezandipiti | 60 | 6 badges |
| Treasures of the Tide | Ogerpon | 60 | 6 badges |
| The Stellar Shell | Terapagos | 72 | 8 badges |
| Ancient Rage | Walking Wake | 68 | 8 badges |
| Ancient Rage | Iron Leaves | 68 | 8 badges |
| Ancient Rage | Gouging Fire | 68 | 8 badges |
| Ancient Rage | Raging Bolt | 68 | 8 badges |
| Ancient Rage | Iron Boulder | 68 | 8 badges |
| Ancient Rage | Iron Crown | 68 | 8 badges |
| Mythic Relics | Mew | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Celebi | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Jirachi | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Deoxys | 76 | 8 badges + Hall of Fame |
| Mythic Relics | Phione | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Manaphy | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Darkrai | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Shaymin | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Arceus | 85 | 8 badges + Hall of Fame |
| Mythic Relics | Victini | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Keldeo | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Meloetta | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Genesect | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Diancie | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Hoopa | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Volcanion | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Magearna | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Marshadow | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Zeraora | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Meltan | 72 | 8 badges + Hall of Fame |
| Mythic Relics | Melmetal | 78 | 8 badges + Hall of Fame |
| Mythic Relics | Zarude | 75 | 8 badges + Hall of Fame |
| Mythic Relics | Pecharunt | 75 | 8 badges + Hall of Fame |

### Group lore

**Brine Cranes.** Three cranes nested in the old aquifer vents. When the basin split, each took a vent: ice in the cold seep, storm in the pressure stack, fire in the slag shaft.

**Rift Beasts.** Three beasts that died in the first tremor and rose from the ash. They run the fault lines at night and answer to no Trust sensor.

**Tide and Bedrock.** The sea and the stone that the basin split between them. The Cult teaches that whichever is chosen decides how the rift ends.

**Sky and Steam.** Two wings above the steam plume. One sings the water down, one burns the sky clean, and neither will land for a crowd.

**The Annex Project.** Built in the Trust's sealed Annex 9 from a titan's heartbeat. It escaped the labs and now guards the way back in.

**The Six Plates.** Six golems of slag, ice, steel, storm, dragon bone and one that holds the others together. Pellucid's bore crews buried them under the basin floor.

**Dream Pair.** A pair that sleeps in the heat shimmer over the smelters. Workers see them as two glints of light and call it luck.

**Lake Spirits.** Three spirits of knowledge, emotion and will, tied to the three flooded pits the Trust never drained.

**Time, Space and the Reverse.** Dialga and Palkia hold the basin together; Giratina holds what fell out of it. The Bore-Locks only keep time because they are leaning on all three.

**The Furnace Titan.** The titan the Trust has been tapping for thirty years. It is not asleep. It is waiting for its keepers to run out of slack.

**Moon Warden.** A warden that walks the night shift. Miners leave offerings of salt at her shaft mouth.

**Swords of Justice.** Three knights of the old Peatfire oath: iron, stone and wood. They guard the unions' last three safehouses and test anyone who comes asking.

**Forces of Nature.** Wind, thunder and soil, as old as the salt flats. The rupture woke them and they have been quarrelling over the basin since.

**Truth and Ideals.** Two dragons born from a single split in the crust, and the frozen shell where they fit together. Reshiram and Zekrom answer only a trainer who has kept faith with both.

**Life and Death.** Antlers of growth, wings of ending, and the order keeper that watches the balance. They arrive when a settlement is about to be lost or saved.

**The Four Tapus.** Guardians of the four vents that feed the basin: storm, bloom, grass and tide. Each guards a vent the Trust has tried to clamp.

**Sun and Moon.** A cosmic child that fell through the rift ceiling, and the two forms it takes. Necrozma is what is left when the light is taken.

**Type: Null.** The Trust's chimera project, built to fight the unknown. Its mask is the only thing keeping it from tearing itself apart.

**Ultra Beasts.** Creatures that fell through the sky and never went home. Each of them found a different corner of the rift and made it theirs.

**Heroes of the Old Oath.** Sword, shield and the thing that came before them both. The old unions say they stand with whoever holds the line.

**The Three Regis Lost.** Rock, ice and steel keepers sealed in a vault under the salt flats. Three braille tablets above the door spell out the answer.

**The Four Ruins.** Four sealed treasures: wood, blade, vessel and flame. A town elder cut them from the first Bore-Lock and buried them to keep the grid from using them.

**Paradox Pair.** Past and future in the same skin. They appear where the rift's time slows and the basin keeps what it should have forgotten.

**Treasures of the Tide.** Three thieves of the old canal and one masked mask-maker, each carrying a story of what the Trust took from them.

**The Stellar Shell.** A crystalline shell at the bottom of the deepest bore, the last piece the Cult needs before its third and final choice.

**Ancient Rage.** Six paradox legends that wandered out of the Annex and picked fights with everything in the basin.

**Mythic Relics.** Wonders that appeared after the Hall of Fame bell rang: gifts, accidents and warnings from a world that is not done with the basin.
