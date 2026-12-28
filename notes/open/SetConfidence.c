// SetConfidence (pmw/access.c, 48 bytes): 0 of 12 instructions differ, but what stood behind its last line with code is a guess
//
// OPEN: the original keeps Player in a saved register over DebugEscape() (184660, 184664) and reads it back at the end (18467C), though nothing
// uses it. Without a further statement 12 of 12 instructions differ. The compiler does that when Player is tested once more and a test of another
// value stands under that test, and nothing comes of either. The source has room for it: line 148 is the last one with code, and the next function
// begins on line 161, seven lines later than the gap between two functions here (six lines, as between GetConfidence() and GetMatchFitness()). The
// clamp below is a guess after SetGoals() and the others, which all keep Value within its bits; 31, five bits, is the number that NewAgent() gives
// (SetConfidence(Player, 31)), but any number matches, and so does `if (Value < 0) { Value = 0; }` alone. An empty `if (Player < ACTIVE_PLAYERS)`,
// `Value = 0;` under it, and the clamp without the test of Player each leave 8 of 12 instructions differing.
/*
================
SetConfidence

Only checks what it is given; nothing is stored
================
*/
void SetConfidence(short Player, short Value)
{
    if (Player < 0) {
        DebugEscape();
    }
    if (Player < ACTIVE_PLAYERS) {    // guess: two tests that nothing comes of
        if (Value > 31) {
            Value = 31;
        }
    }
}
