// highlite.c -- automatic highlight replays during a match

#include "common.h"

static short LogicFrameHighlightCountdown = -1;
short IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[2];

/*
================
CancelHighlights

Turns off automatic highlight replays and clears any pending highlight countdown
================
*/
void CancelHighlights(void)
{
    short i;

    for (i = 0; i < 2; i++) {
        IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[i] = 0;
    }
    LogicFrameHighlightCountdown = -1;
}

/*
================
ActivateHighLight

Starts the countdown to a highlight replay if the event matches the chosen highlight setting.
Event 0 is a goal and event 1 a near miss; others never start one. The countdown is half the given number of frames.
================
*/
void ActivateHighLight(short FlamingFlamboyantFlamingos, short IWannaBranBabyWayne)
{
    if ((FlamingFlamboyantFlamingos == 0 &&
            (IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[0] ||
            IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[1])) ||
            (FlamingFlamboyantFlamingos == 1 &&
            IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[1])) {
        LogicFrameHighlightCountdown = IWannaBranBabyWayne / 2;
    }
}

/*
================
TimeForHighlight

Counts down a pending highlight replay each logic frame and starts the replay when the countdown expires
================
*/
void TimeForHighlight(void)
{
    if (LogicFrameHighlightCountdown >= 0) {
        if (--LogicFrameHighlightCountdown == -1) {
            StartReplay = 1;
            ReplayStyle = 4;
        }
    }
}

/*
================
NextHighlightOption

Steps the highlight replay setting forward through goals and near misses, goals only, and off
================
*/
void NextHighlightOption(void)
{
    if (IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[0] &
            IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[1]) {
        IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[1] = 0;
    } else if (IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[0]) {
        IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[0] = 0;
    } else {
        IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[0] =
                IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[1] = 1;
    }
}

/*
================
PreviousHighlightOption

Steps the highlight replay setting back through goals and near misses, goals only, and off
================
*/
void PreviousHighlightOption(void)
{
    if (IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[0] &
            IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[1]) {
        IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[0] =
                IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[1] = 0;
    } else if (IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[0]) {
        IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[1] = 1;
    } else {
        IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[0] = 1;
    }
}

/*
================
WhichHighlightOption

Returns the active highlight replay setting: 0 for off, 1 for goals and near misses, or 2 for goals only
================
*/
short WhichHighlightOption(void)
{
    if (IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[0] &
            IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[1]) {
        return 1;
    }
    if (IOpenedMyBoxOfCornflakesThisMorningAndGuessWhatFellOut[0]) {
        return 2;
    }
    return 0;
}
