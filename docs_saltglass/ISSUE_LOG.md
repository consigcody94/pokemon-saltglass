# Saltglass issue log

Running log of bugs found while testing. Newest at the bottom. Status: OPEN, FIXED (verified in mGBA), FIXED-UNVERIFIED.

| # | Date | Issue | Cause | Fix | Status |
|---|------|-------|-------|-----|--------|
| 1 | 2026-12-01 | Shawn and Miriam battle pics never generated | Colab returned 503 Service Unavailable for L4 (G4 also 503 on all 3 tries earlier). Session cleaned up, nothing left running. | Generated on a Colab T4 with SDXL and Pixel Art XL, converted to indexed 64 px sprites and registered both trainers. | FIXED, both portraits displayed in mGBA battles |
| 2 | 2026-12-01 | VAR_UNUSED_0x404E picked for the trial door, but DexNav already uses it (DN_VAR_SPECIES) | Didn't check config/dexnav.h | VAR_SG_TRIAL moved to 0x4091 | FIXED |
| 3 | 2026-12-01 | QA save state qa/saves/overworld.ss was from an old build; loading it put the player on a deleted map group and mGBA closed | Stale test artifact | Deleted; fresh state made from a new game | FIXED |
| 4 | 2026-12-01 | Warping during the arrival train cutscene left the screen black | QA warp fired between intro script steps | QA scripts now wait for player control before warping (test tooling only, not a game bug) | FIXED |
| 5 | 2026-12-01 | Game crashes ("jumped to invalid address") entering Rift Descent at night | GetNightMusicFromTrack (src/overworld.c) read sNightMusicTable with no bounds check. Every Saltglass song is numbered past END_MUS, so at night it read garbage past the table and for the rift song picked a broken song. Any Saltglass map could hit this at night. | Bounds check: songs outside START_MUS..END_MUS skip the night lookup | FIXED (Rift Descent loads at night) |
| 6 | 2026-12-01 | Game crashes entering Saltglass Sub-Basin ("jumped to invalid address") | Engine stored map group/number as signed bytes (s8, max 127). Osterra has 227 maps, so the 99 maps numbered 128+ (most legendary sanctums, Rift Descent, Sub-Basin) looked up a garbage map header. Found with a crash-hook register dump (crash in InitTilesetAnimations) and a per-frame trace showing gMapHeader was garbage from the first load frame. Objects and layout were ruled out by bisecting. | Keep the unsigned map fields. Test the actual distributed candidate with matching symbols. Added tools/qa/map_headers.py to reject mismatched ROM map tables. | FIXED on the field release: all 227 live headers matched; both finale maps loaded |
| 7 | 2026-12-01 | Save states can't be reused across rebuilds (loading one after a rebuild crashes) | mGBA restores RAM pointers into the old ROM layout | Test procedure: new save state after every build (test tooling, not a game bug) | NOTED |
| 8 | 2026-12-01 | Item pickups not spread across routes, caves and towns | Not built yet | Added 30 visible supplies and 30 native hidden items across the exploration maps. | FIXED, Potion and hidden Antidote collected in mGBA |
| 9 | 2026-12-01 | No Master Ball story moment | Not built yet | Tareq offers the Order’s Master Ball after the player vents the Sub-Basin. The reward flag is set only after a successful transfer. | FIXED, reconciliation completed after the Steam-door trial in mGBA |
| 10 | 2026-12-02 | Picking Squirtle triggered a blue error screen before the first rival battle | The pen removes the selected starter, then a generic trainer reveal attempts movement on a missing field object | Use a scripted early rival encounter with no field reveal and recover after a loss | FIXED, fresh-game Squirtle advanced through Tareq to other battles |


## Test method notes
- Save states break after any rebuild. After each build: new game (tools/qa/newgame.sh), wait for player control, then SAVE.
- QA warps fired during a cutscene leave the game stuck; wait for control first.
- Crash triage that worked: mGBA Lua `callbacks:add('crashed', ...)` dumping registers and stack, then `arm-none-eabi-addr2line -f -e pokeemerald.elf` on stack return addresses; plus a per-frame trace of gMain.state (0x03006988) and gMapHeader (0x02001b2c).
