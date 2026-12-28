// PickSpareShirts (pmw/managers.c, 520 bytes): 16 of 130 instructions differ
//
// OPEN: the difference is in registers and in one jump. Two addresses that the compiler gives up a register for are loaded into others (17F278,
// 17F298, 17F2B4), and the code for shirt 1 shares its last call with that for shirts 12 to 16 (17F2F4), where ours shares it with that for 2 to 11.
// Tried, alone and in 550 combinations: types and order of the locals that the records do not have, the numbers 6 and shirt - 2 in a local or not,
// the tests of the first loop nested, joined or with continue, the call results in player or found, one test behind the three calls, SetShirt in each
// branch, break for return, the order of the branches.
/*
================
PickSpareShirts

Gives the shirts 1 to 16 that nobody in Squad[] wears to the best players without one. When two players have the same number, the second one gives it
back. NoSubs and PickMode aren't used.
================
*/
void PickSpareShirts(short Club, short NoSubs, short PickMode, short Comp)
{
    short player;
    short found;
    short shirt;
    short tactic;    // our name
    short style;     // our name
    int type;        // our name
    int side;        // our name

    style = 6;
    tactic = GetTactic(Club);
    for (shirt = 1; shirt < 17; shirt++) {
        found = 0;
        for (player = 0; player < SquadSize; player++) {
            if (Squad[player] >= 0) {
                if (GetShirt(Squad[player]) == shirt) {
                    if (found == 0) {
                        found = 1;
                    } else {
                        SetShirt(Squad[player], 0);
                    }
                }
            }
        }

        if (found == 0) {
            if (shirt == 1) {
                found = FindBestPlayer(POSITION_KEEPER, 3, Club, 0, 0, 0, Comp);
                if (found == -1) {
                    return;
                }
            } else if (shirt < 12) {
                player = shirt - 2;
                side = TacticStyle[tactic].Tactic[style].Layout[player].PlayerSide;
                type = TacticStyle[tactic].Tactic[style].Layout[player].PlayerType;
                found = FindBestPlayer(type, side, Club, 0, 0, 0, Comp);
                if (found == -1) {
                    return;
                }
            } else {
                found = FindBestPlayer(rand() % 13, 0, Club, 1, 0, 0, Comp);
                if (found == -1) {
                    return;
                }
            }
            SetShirt(found, shirt);
        }
    }
}
