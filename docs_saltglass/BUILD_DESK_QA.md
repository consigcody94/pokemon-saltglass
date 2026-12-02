# Night Shift release checks | December 2, 2026

The published-source ROM completed the Night Shift field suite in mGBA. It traversed the Talclock doorway in both directions, played both Lockmaster boards, redeemed the tokens and tested a practice round, a paid Undertow win and a fault. It collected Miriam’s cloth, unlocked the blue seal, hit the rehearsal cue and followed the diver’s directions to a single Mystic Water pickup. Dispatch crossed the item off afterward.

The unread gauges blocked the power lever. Both resolved routes produced their own Tareq reward. The gameplay follow-up ran again with the rival battle unplayed. Tareq now finishes his gift conversation and returns control. Speaking to him again reaches his original rival introduction on either route. The Sluice Ball sample survived a full pocket and could be claimed after making space. A save and cold boot retained the water route, and a disposable prior-build battery save entered the exchange with its existing field pickup and the quest unstarted. The player's battery file was not used.

All 227 Osterra maps loaded with their expected map headers. This checks map loading, not every NPC or every possible campaign path.

## Native suite

The full mGBA battle and engine run reported 6,081 entries: 5,659 passed, 1 unexpected failure, 18 marked known-failing, 393 TODO, 9 expected failures and 1 unmet assumption. The assumption is a Gen 3 popup layout test. Saltglass uses Gen 5 popups.

The unexpected failure was a test expectation: Galena Shear received the Sheer Force bonus for its removable Defense drop, but the upstream move list expected no bonus. Added all three Saltglass signature moves with removable secondary effects to the test’s explicit list. Reran the entire Gen 9 Sheer Force case and it passed. This last change was test-only. The other cases were not rerun after it.

Native Sluice Ball tests verified the fishing bonus, ordinary land odds, the ball ID stored on capture and continued play after a failed throw. For build and test commands, see the [README](../README.md).
