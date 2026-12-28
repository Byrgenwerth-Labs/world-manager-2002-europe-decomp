// predict3.c -- the events of the matches that are worked out beside this one

#include "common.h"

static void SwapMatchEvents(MatchEventT *event1, MatchEventT *event2);

MatchEventT MatchEvent[224];
short EventCounter;
short ResultsFromMonitoredGames[600];

/*
================
SortOtherMatchEvents

Sorts the events of the matches that were worked out by their minute, and those of one minute by their number
================
*/
void SortOtherMatchEvents(void)
{
    short i;
    short j;

    for (i = 0; i < MatchEventNo - 1; i++) {
        for (j = i + 1; j < MatchEventNo; j++) {
            if (MatchEvent[j].Time < MatchEvent[i].Time) {
                SwapMatchEvents(&MatchEvent[j], &MatchEvent[i]);
            } else if (MatchEvent[j].Time == MatchEvent[i].Time) {
                if (MatchEvent[j].IncidentNo < MatchEvent[i].IncidentNo) {
                    SwapMatchEvents(&MatchEvent[j], &MatchEvent[i]);
                }
            }
        }
    }
}

/*
================
SwapMatchEvents

Lets two events change places
================
*/
static void SwapMatchEvents(MatchEventT *event1, MatchEventT *event2)
{
    MatchEventT temp;

    temp = *event1;
    *event1 = *event2;
    *event2 = temp;
}

/*
================
MonitorOtherGames

Goes on to the next event of the other matches if it has happened by this minute and may be reported. 1 if there was one. Nothing in the game calls it.
================
*/
short MonitorOtherGames(short minute_no)
{
    if (EventCounter < MatchEventNo && minute_no >= MatchEvent[EventCounter].Time) {
        if (MatchEvent[EventCounter].NotReported) {
            return FALSE;
        }

        EventCounter++;
        return TRUE;
    }

    return FALSE;
}
