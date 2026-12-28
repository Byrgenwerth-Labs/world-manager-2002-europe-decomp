// StoreFixture (pmw/fixture.c, 284 bytes): 0 of 71 instructions differ, but what stood behind its last statement is a guess
//
// OPEN: without the tests at the end 11 of 71 instructions differ, all by the register alone: slot and Competition are exchanged, and the mask of
// AET (18B5A0) is one register further. The compiler gives these registers when slot is used in a test that stands under another test, behind the
// last statement, and nothing comes of either. The source has room for it: the last line with code is 1281, and the next function begins on line
// 1289, three lines later than the gap between two functions here. What was tested can't be seen: a test of slot under one of slot or of
// Competition matches, and so does one of Date under one of slot, with any number. A single test, the same with `&&` or `||`, and the tests in
// front of the first store don't match (6 to 24 of 71). Also tried: the stores in another order, a pointer to the entry, int slot, HomeScore and
// AwayScore set to -1, a member set twice.
/*
================
StoreFixture

Enters a match, behind the others of the same day. Date is the number of the day; Competition is one of FIXTURE_...
================
*/
void StoreFixture(short Date, short Competition, short Home, short Away, short Venue)
{
    short slot;

    slot = FindSpareFixtureSlot(Date);
    ShuffleFixtureSlot(slot);
    if (Competition < FIXTURE_PICK_SQUAD) {
        printf("illegal competition type '%d'\n", Competition);
        DebugEscape();
    }
    FixtureInfo[slot].FixtureDate = Date;
    FixtureInfo[slot].Competition = Competition;
    FixtureInfo[slot].HomeTeam = Home;
    FixtureInfo[slot].AwayTeam = Away;
    FixtureInfo[slot].HomeScore = SCORE_NONE;
    FixtureInfo[slot].AwayScore = SCORE_NONE;
    FixtureInfo[slot].Venue = Venue;
    FixtureInfo[slot].AET = 0;
    FixtureInfo[slot].Penalties = 0;
    if (slot < MAX_FIXTURES) {    // guess: two tests that nothing comes of
        if (slot < 0) {
            slot = 0;
        }
    }
}
