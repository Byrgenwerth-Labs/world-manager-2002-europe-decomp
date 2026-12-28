// SetMatchFitness (pmw/access.c, 48 bytes): 0 of 12 instructions differ, but what stood behind its last line with code is a guess
//
// OPEN: as SetConfidence(), which has the same instructions (184690, 184694, 1846AC) and the same room behind its last line with code: 164, and the
// next function begins on line 177. Without the statements at the end 12 of 12 instructions differ. What stood there can't be seen; the limit of 60
// is a guess after SetFitness(). Every number matches, and `if (Value < 0) { Value = 0; }` as well.
/*
================
SetMatchFitness

Only checks what it is given; nothing is stored
================
*/
void SetMatchFitness(short Player, short Value)
{
    if (Player < 0) {
        DebugEscape();
    }
    if (Player < ACTIVE_PLAYERS) {    // guess: two tests that nothing comes of
        if (Value > 60) {
            Value = 60;
        }
    }
}
