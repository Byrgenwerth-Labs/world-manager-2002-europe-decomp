// JMN2Special (menus/j_mn2.c, 1432 bytes): 0 of 358 instructions differ, but the content of two statements can't be seen
//
// OPEN: what stood on the lines 1664 to 1668. Line 1664 calls PMW_GetPersonalityStat() for the selected player and divides by 178; of the division
// only the test of the divisor is left (149CB4 to 149CC0), and nothing uses the result. Behind it a comparison with -1 was dropped: its -1 is loaded
// on that line (149CB0) and used again on lines 1675 and 1677. What was compared and what followed can't be seen: a test of RunToX, DefRunToX,
// WhatsHerNameThen or of the result, with `TacticalPosition = 0;` under it, gives the same code, and so does the call's result times 10. Without the
// test 12 differ, with an empty one 12, with `TacticalPosition = TacticalPosition * 2;` under it 4, without the division 20. The two sqrt() calls
// above are the original's; what took their results can't be seen either, but a call as a statement matches. All that is left of it looks like the
// area that a player covers around his run.
/*
================
JMN2Special

Draws the tactics pitch diagram: each player's position marker, shirt number, attacking and defensive run arrows and feed arrows. For the selected
player the area that he covers is worked out as well, but not drawn.
================
*/
static void JMN2Special(short x, short y, short w, short h, short tabrow)
{
    short i;
    short j;
    short X;
    short Y;
    short RunToX;
    short RunToY;
    short DefRunToX;
    short DefRunToY;
    static const short PositionType2BrianOrder[] = { 2, 0, 3, 1 };    // unused in the original as well
    short TacticalPosition;
    short screenx1;
    short screenx2;
    short screeny1;
    short screeny2;
    static short angles[25];    // unused in the original as well
    short symbols[4];    // unused in the original as well
    short icon;

    if (TacticFlag.CoveragePlayer != -1) {
        DoColour(2, 0xB2B2B2);
        TacticalPosition = PMW_GetShirtNo(TacticFlag.CoveragePlayer) - 1;
        X = TacticCreation[TacticalPosition].HoldX;
        Y = TacticCreation[TacticalPosition].HoldY;
        RunToX = TacticCreation[TacticalPosition].RunToX;
        RunToY = TacticCreation[TacticalPosition].RunToY;
        DefRunToX = TacticCreation[TacticalPosition].DefRunToX;
        DefRunToY = TacticCreation[TacticalPosition].DefRunToY;

        if (RunToX == X && RunToY == Y) {
            RunToX = -1;
        }
        if (DefRunToX == X && DefRunToY == Y) {
            DefRunToX = -1;
        }

        if (RunToX >= 0) {
            sqrt((X - RunToX) * (X - RunToX) + (Y - RunToY) * (Y - RunToY));
        }
        if (DefRunToX >= 0) {
            sqrt((X - DefRunToX) * (X - DefRunToX) + (Y - DefRunToY) * (Y - DefRunToY));
        }

        TacticalPosition = PMW_GetPersonalityStat(TacticFlag.CoveragePlayer, STAT_SPIRIT) / 178;    // nothing reads it
        if (RunToX == -1) {
            TacticalPosition = 0;    // nothing reads it
        }

        screenx1 = X;
        screeny1 = Y;
        PitchSquare2ScreenCoords(&screenx1, &screeny1);

        StartClipping(405, 76, 204, 284);

        if (RunToX >= 0 || DefRunToX == -1) {
            if (RunToX == -1) {
                RunToX = X;
                RunToY = Y;
            }
            screenx2 = RunToX;
            screeny2 = RunToY;
            PitchSquare2ScreenCoords(&screenx2, &screeny2);
        }

        if (DefRunToX >= 0) {
            screenx2 = DefRunToX;
            screeny2 = DefRunToY;
            PitchSquare2ScreenCoords(&screenx2, &screeny2);
        }

        StopClipping();
    }

    DoColour(2, 0xCCCCCC);

    for (i = 0; i < 15; i++) {
        for (j = 0; j < 18; j++) {
            if (PlayerPositions[i][j] != -1) {
                X = i;
                Y = j;
                PitchSquare2ScreenCoords(&X, &Y);
                DoColour(1, FCOL_White);

                TacticalPosition = PMW_GetShirtNo(PlayerPositions[i][j]) - 1;
                RunToX = TacticCreation[TacticalPosition].RunToX;
                RunToY = TacticCreation[TacticalPosition].RunToY;
                if (RunToX >= 0) {
                    PitchSquare2ScreenCoords(&RunToX, &RunToY);
                    DoCurvedArrow(X, Y, RunToX - X, RunToY - Y, 0, i < 7);
                }

                DefRunToX = TacticCreation[TacticalPosition].DefRunToX;
                DefRunToY = TacticCreation[TacticalPosition].DefRunToY;
                if (DefRunToX >= 0) {
                    PitchSquare2ScreenCoords(&DefRunToX, &DefRunToY);
                    DoCurvedArrow(X, Y, DefRunToX - X, DefRunToY - Y, 0, i < 7);
                }

                if (TacticCreation[TacticalPosition].PlayerToFeed >= 0) {
                    RunToX = TacticCreation[TacticCreation[TacticalPosition].PlayerToFeed].HoldX;
                    RunToY = TacticCreation[TacticCreation[TacticalPosition].PlayerToFeed].HoldY;
                    PitchSquare2ScreenCoords(&RunToX, &RunToY);
                    DoCurvedArrow(X, Y, RunToX - X, RunToY - Y, 1, i < 7);
                    InflatableSphereOftenUsedInPopularSaturdayAfternoonPasstimeDrawingFunction(X, Y, RunToX, RunToY,
                            i < 7);
                } else if (TacticCreation[TacticalPosition].FeedAreaX >= 0) {
                    RunToX = TacticCreation[TacticalPosition].FeedAreaX;
                    RunToY = TacticCreation[TacticalPosition].FeedAreaY;
                    PitchSquare2ScreenCoords(&RunToX, &RunToY);
                    DoCurvedArrow(X, Y, RunToX - X, RunToY - Y, 0, i < 7);
                    InflatableSphereOftenUsedInPopularSaturdayAfternoonPasstimeDrawingFunction(X, Y, RunToX, RunToY,
                            i < 7);
                }

                switch (PMW_GetPositionType(PlayerPositions[i][j])) {
                case PTYPE_KPR:
                    icon = I_GreenPos;
                    break;
                case PTYPE_DEF:
                    icon = I_BluePos;
                    break;
                case PTYPE_MID:
                    icon = I_YellowPos;
                    break;
                case PTYPE_FWD:
                    icon = I_RedPos;
                    break;
                default:
                    icon = I_RedPos;
                    break;
                }

                DoGraphic(X, Y, icon, ALIGN_CENTRE);

                if (PlayerPositions[i][j] == WhatsHerNameThen) {
                    DoColour(1, FCOL_Yellow);
                } else {
                    DoColour(1, FCOL_Black);
                }

                DoNumber(X, Y, PMW_GetShirtNo(PlayerPositions[i][j]), ALIGN_CENTRE);
                DoColour(1, FCOL_Black);
            }
        }
    }

    DoColour(1, FCOL_White);
}
