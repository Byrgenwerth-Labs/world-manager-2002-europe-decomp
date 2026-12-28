// GetTacticPosTextByCalculation (funcs.c, 1136 bytes): 0 of 284 instructions differ, but how it returns 2576 is a guess
//
// OPEN: with a plain `return 2576;` 7 of 284 instructions differ: the compiler turns the test of line 7152 around and puts the number into the
// branch, while the original has the test, and a jump of its own for line 7153 (10BF64 to 10BF70). It does so when the number goes through a
// variable. TempCol, which the lines above use for something else, matches; nothing shows which variable it was or why. Also tried, without a
// match: `if`s in other orders and nestings (6 to 95 instructions), a conditional expression (38 to 43), a switch (43), one return for all three
// numbers (44), int Counter (19), the areas as one chain of `else if` (7).
/*
================
GetTacticPosTextByCalculation

The same as GetTacticPosText() for a formation, by where the player stands: HoldY counts from his own goal, 0 to 17, HoldX across the pitch, 0 to 14.
Nothing is returned for a player further out or in front.
================
*/
short GetTacticPosTextByCalculation(short formation, short Position)
{
    short Col, Row;
    short TempCol, TempRow;
    short PosFlag;
    short i;
    PlayerTacticsT *TacticPosition;

    PosFlag = 0;

    if (Position < 0) {
        return -1;
    }
    if (Position == 0) {
        return 2563;
    }
    if (Position >= 11) {
        return Position + 2566;
    }

    TacticPosition = GetHumanTacticData(formation);
    Col = TacticPosition[Position].HoldX;
    Row = TacticPosition[Position].HoldY;

    // the middle of the defence: which of them stand in front of him, and which behind
    if (Row >= 0 && Row < 6 && Col >= 4 && Col < 11) {
        short Counter;

        Counter = 0;
        for (i = 1; i < 11; i++) {
            TempRow = TacticPosition[i].HoldY;
            TempCol = TacticPosition[i].HoldX;
            if (TempRow >= 0 && TempRow < 6 && TempCol >= 4 && TempCol < 11) {
                if (TempRow > Row) {
                    Counter--;
                }
                if (TempRow < Row) {
                    Counter++;
                }
                if (TempRow == Row && i != Position) {
                    return 2566;
                }
            }
        }
        if (Counter >= 2) {
            TempCol = 2576;
            return TempCol;
        } else if (Counter < 0) {
            return 2567;
        } else {
            return 2566;
        }
    }

    // one side of the defence
    if (Row >= 0 && Row < 7 && Col >= 0 && Col < 4) {
        if (Col >= 2) {
            PosFlag = 1;
        } else {
            for (i = 1; i < 11; i++) {
                TempCol = TacticPosition[i].HoldX;
                TempRow = TacticPosition[i].HoldY;
                if (TempCol >= 0 && TempCol < 2 && TempRow >= 6 && TempRow <= 10) {
                    PosFlag = 1;
                }
                if (TempCol >= 0 && TempCol < 4 && TempRow >= 11 && TempRow <= 17) {
                    PosFlag = 1;
                }
            }
        }
        if (PosFlag == 1) {
            return 2564;
        } else {
            return 2568;
        }
    }

    // the other side of the defence
    if (Row >= 0 && Row < 7 && Col >= 11 && Col < 15) {
        if (Col < 13) {
            PosFlag = 1;
        } else {
            for (i = 1; i < 11; i++) {
                TempCol = TacticPosition[i].HoldX;
                TempRow = TacticPosition[i].HoldY;
                if (TempCol >= 13 && TempCol < 15 && TempRow >= 6 && TempRow <= 10) {
                    PosFlag = 1;
                }
                if (TempCol >= 11 && TempCol < 15 && TempRow >= 11 && TempRow <= 17) {
                    PosFlag = 1;
                }
            }
        }
        if (PosFlag == 1) {
            return 2565;
        } else {
            return 2569;
        }
    }

    // the midfield
    if (Row >= 6 && Row < 11 && Col >= 4 && Col < 11) {
        if (Row < 8) {
            return 2570;
        } else if (Row >= 10) {
            return 2572;
        } else {
            return 2571;
        }
    }

    if (Row >= 6 && Row < 12 && Col >= 0 && Col < 4) {
        if (Col < 2) {
            for (i = 1; i < 11; i++) {
                TempCol = TacticPosition[i].HoldX;
                if (TempCol >= 0 && TempCol < 4 && i != Position) {
                    PosFlag = 1;
                }
            }
            if (PosFlag == 1) {
                return 2574;
            } else {
                return 2568;
            }
        } else {
            return 1775;
        }
    }

    if (Row >= 6 && Row < 12 && Col >= 11 && Col < 15) {
        if (Col >= 13) {
            for (i = 1; i < 11; i++) {
                TempCol = TacticPosition[i].HoldX;
                if (TempCol >= 11 && TempCol < 15 && i != Position) {
                    PosFlag = 1;
                }
            }
            if (PosFlag == 1) {
                return 2575;
            } else {
                return 2569;
            }
        } else {
            return 1774;
        }
    }

    // the attack
    if (Row >= 11 && Row < 18 && Col >= 4 && Col < 11) {
        return 2573;
    }
    if (Row >= 12 && Row < 18 && Col >= 0 && Col < 4) {
        return 2574;
    }
    if (Row >= 12 && Row < 18 && Col >= 11 && Col < 17) {
        return 2575;
    }
}
