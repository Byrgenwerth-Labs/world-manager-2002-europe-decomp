// SetUpFinalists (pmw/fixture.c, 1392 bytes): 106 of 348 instructions differ, most by the register alone
//
// OPEN: the original keeps `i * 8` in a register through the function ($s7, 189F18) and loads the numbers 12 and 120 anew in every round of the
// loop over the matches (189FDC, 18A00C); ours keeps 120 in that register and `i * 8` on the stack. The local size is ours: the loop on line 610
// tests whether 3 is 0 (18A160), as with a size that is a variable, like that of GetGroupTable(), of which this function is a copy. Without it 195
// of 348 instructions differ. With the type of the match in a local as well 120 is loaded as in the original, but then 12 gets the register: 121;
// with 15 in a local, too, 63, but then 15 is loaded in every round, which the original doesn't do. Also tried: a local for the group, the two
// conditions nested, joined and with `continue`, `+= 1` and written-out additions, team set in front of the zeros, in the `for` or twice, the
// group's own list as in GetGroupTable() (355 instructions instead of 348), int and long locals; and 100 combinations of these by a script, none
// below 106.
/*
================
SetUpFinalists

Works out the tables of the eight groups of the World Cup, and who has come first and second in each
================
*/
void SetUpFinalists(void)
{
    short i;
    short j;
    short k;
    short team;
    short swap;
    short diff1;
    short diff2;
    short size = 4;    // our name

    for (i = 0; i < 8; i++) {
        QuarterFinalists[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        SemiFinalists[i] = -1;
    }
    for (i = 0; i < 2; i++) {
        Finalists[i] = -1;
    }

    for (i = 0; i < 8; i++) {
        for (j = 0; j < size; j++) {
            GroupInfo[j].Played = 0;
            GroupInfo[j].Points = 0;
            GroupInfo[j].For = 0;
            GroupInfo[j].Against = 0;
            GroupInfo[j].Won = 0;
            GroupInfo[j].Drawn = 0;
            GroupInfo[j].Lost = 0;
            team = WorldCupGroup[i][j];
            for (k = 0; k < 366; k++) {
                if (FixtureInfo[k].HomeScore != SCORE_NONE && FixtureInfo[k].AwayScore != SCORE_NONE) {
                    if (FixtureInfo[k].Competition == FIXTURE_WORLDCUP_GROUP) {
                        if (FixtureInfo[k].HomeTeam == team) {
                            GroupInfo[j].Played++;
                            GroupInfo[j].For += FixtureInfo[k].HomeScore;
                            GroupInfo[j].Against += FixtureInfo[k].AwayScore;
                            if (FixtureInfo[k].HomeScore > FixtureInfo[k].AwayScore) {
                                GroupInfo[j].Points += 3;
                                GroupInfo[j].Won++;
                            } else if (FixtureInfo[k].HomeScore == FixtureInfo[k].AwayScore) {
                                GroupInfo[j].Points += 1;
                                GroupInfo[j].Drawn++;
                            } else {
                                GroupInfo[j].Lost++;
                            }
                        } else if (FixtureInfo[k].AwayTeam == team) {
                            GroupInfo[j].Played++;
                            GroupInfo[j].For += FixtureInfo[k].AwayScore;
                            GroupInfo[j].Against += FixtureInfo[k].HomeScore;
                            if (FixtureInfo[k].AwayScore > FixtureInfo[k].HomeScore) {
                                GroupInfo[j].Points += 3;
                                GroupInfo[j].Won++;
                            } else if (FixtureInfo[k].HomeScore == FixtureInfo[k].AwayScore) {
                                GroupInfo[j].Points += 1;
                                GroupInfo[j].Drawn++;
                            } else {
                                GroupInfo[j].Lost++;
                            }
                        }
                    }
                }
            }
        }

        for (j = 0; j < size; j++) {
            for (k = 0; k < size - 1; k++) {
                swap = 0;
                if (GroupInfo[k].Points < GroupInfo[k + 1].Points) {
                    swap = 1;
                } else if (GroupInfo[k].Points == GroupInfo[k + 1].Points) {
                    diff1 = GroupInfo[k].For - GroupInfo[k].Against;
                    diff2 = GroupInfo[k + 1].For - GroupInfo[k + 1].Against;
                    if (diff1 < diff2) {
                        swap = 1;
                    } else if (diff2 == diff1) {
                        if (GroupInfo[k].For < GroupInfo[k + 1].For) {
                            swap = 1;
                        }
                    }
                }
                if (swap) {
                    swap = GroupInfo[k].For;
                    GroupInfo[k].For = GroupInfo[k + 1].For;
                    GroupInfo[k + 1].For = swap;

                    swap = GroupInfo[k].Against;
                    GroupInfo[k].Against = GroupInfo[k + 1].Against;
                    GroupInfo[k + 1].Against = swap;

                    swap = GroupInfo[k].Played;
                    GroupInfo[k].Played = GroupInfo[k + 1].Played;
                    GroupInfo[k + 1].Played = swap;

                    swap = GroupInfo[k].Points;
                    GroupInfo[k].Points = GroupInfo[k + 1].Points;
                    GroupInfo[k + 1].Points = swap;

                    swap = GroupInfo[k].Won;
                    GroupInfo[k].Won = GroupInfo[k + 1].Won;
                    GroupInfo[k + 1].Won = swap;

                    swap = GroupInfo[k].Drawn;
                    GroupInfo[k].Drawn = GroupInfo[k + 1].Drawn;
                    GroupInfo[k + 1].Drawn = swap;

                    swap = GroupInfo[k].Lost;
                    GroupInfo[k].Lost = GroupInfo[k + 1].Lost;
                    GroupInfo[k + 1].Lost = swap;

                    swap = WorldCupGroup[i][k];
                    WorldCupGroup[i][k] = WorldCupGroup[i][k + 1];
                    WorldCupGroup[i][k + 1] = swap;
                }
            }
        }
        FinalistsWinners[i] = WorldCupGroup[i][0];
        FinalistsRunners[i] = WorldCupGroup[i][1];
    }
}
