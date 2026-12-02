# The Night Shift at Talclock
December 2, 2026

Five paces west of the Talclock Mart is the old ferry exchange. Walk through the door. The tables are on the left, Miriam and Froslass are onstage to the right, and the dispatch desk is by the entrance.

**Undertow.** Practice costs nothing. In a paid round, stake two ferry tokens. A draws a chip, B banks. Four glass chips pay one each, three amber chips pay two each, and two faults take the unbanked pot. The table shows the remaining chips and the chance of a fault. No chip returns to the bag during the round.

**Lockmaster.** Tilt the board with the D-pad. The tug slides until it hits a wall or reef. Stop on D to earn one token. B undoes a move. Start leaves. The two shift boards alternate after a delivery. Three tokens buy a Sluice Ball at the brass locker. Nothing in the story requires a wager.

**The Blue Hour.** Talk to Miriam before ringing the rehearsal bell. Her blue skin is stage paint. At the bell, press A when Froslass opens her fan. A closed fan means wait for the next pass. The sink, the locker and the dispatch ledger are all worth examining. The dispatch ledger also holds the diver’s directions. Recover his tide charm and the entry changes to a hand-drawn anchor. The washcloth unlocks a blue release flash for Sluice Balls; it does not increase the catch bonus.

**Sluice Ball.** Take the free sample, then visit the sailor for spares. This brass-and-teal lock float has a 3× catch multiplier in fishing encounters, and the ordinary 1× multiplier otherwise. The engine's special Ultra Beast rule still applies. The free sample waits if the pocket is full.

**The power switch.** Read the ledger and both round gauges, then examine the lever between them. If you pledge to carry water, return to dispatch to deliver it. Both choices leave a different shift report. Look for Tareq in Marlmills afterward. His gift is a conversation of its own. If you have not battled him yet, speak to him again when you are ready.

## Saves

Back up your battery save, keep its filename paired with the ROM, and choose Continue. Use the game's own Save command. Emulator save states belong to the ROM build that created them.

## Build and test

Build from the complete private source using the [repository instructions](../README.md). The scene script lives in `tools/saltglass_mapgen/night_shift.inc`, the exchange artwork in `night_art.py`, and the table controls in `src/night_shift.c`. The Sluice Ball uses item ID 874 and ball ID 28. Existing layout and item IDs are unchanged.

Field testing used the actual GBA image in mGBA. The player walked through the town doorway and back. The tests played both Lockmaster boards, undo, token redemption, Undertow practice, stake deduction, banking and a fault. They collected the sample and washcloth, unlocked the blue seal, rang the cue on time, completed both power routes and inspected Tareq's branch-specific bag rewards. A full ball pocket left the sample available for a retry. The field-release battery save test retained a collected item while starting the new quest in its untouched state. A second cold boot retained the water route, blue seal and Tareq's acknowledgment.

Native battle tests measured catching odds of 50 on land and 150 while fishing under the same test conditions. The captured Pokémon stored the Sluice Ball ID. A failed throw continued into the next turn. The world validator checked all 227 Osterra maps.
