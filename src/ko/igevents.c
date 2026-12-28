// igevents.c -- reporting events from other matches in the bottom panel during a match

#include "common.h"

static void CreateEventString(short event_no);
static short MonitorOtherGames2(short minute_no);

short GenerateIGEvents;
long DisplayPredictEventNo;
static long IGEventCounter;

/*
================
CreateEventString

Formats a recorded event from another match and shows it in the bottom panel. Does nothing when in-game events are switched off.
================
*/
static void CreateEventString(short event_no)
{
    char buff[128];
    char IGEventString[256];

    if (!GenerateIGEvents) {
        return;
    }

    sprintf(IGEventString, "%s %d  %s %d  ",
            IGMatches[IGEvents[event_no].MatchNumber].TeamNames[0],
            IGEvents[event_no].CurrentScores[0],
            IGMatches[IGEvents[event_no].MatchNumber].TeamNames[1],
            IGEvents[event_no].CurrentScores[1]);

    if (IGShowAggregateScores) {
        sprintf(buff, "(%d-%d)  ",
                IGMatches[IGEvents[event_no].MatchNumber].LastLegScores[0] + IGEvents[event_no].CurrentScores[0],
                IGMatches[IGEvents[event_no].MatchNumber].LastLegScores[1] + IGEvents[event_no].CurrentScores[1]);
        strcat(IGEventString, buff);
    }

    strcat(IGEventString, IGEvents[event_no].PlayerName);

    switch (IGEvents[event_no].Event) {
    case 1:
        sprintf(buff, "  %d", IGEvents[event_no].Time);
        break;
    case 2:
        sprintf(buff, "  %d %s", IGEvents[event_no].Time, GetTextAddr(630));
        break;
    case 3:
        sprintf(buff, "  %d %s", IGEvents[event_no].Time, GetTextAddr(698));
        break;
    case 4:
        sprintf(buff, "  %s %d", GetTextAddr(632), IGEvents[event_no].Time);
        break;
    case 5:
        sprintf(buff, "  %s %d", GetTextAddr(631), IGEvents[event_no].Time);
        break;
    case 6:
        sprintf(buff, "  %s %d", GetTextAddr(699), IGEvents[event_no].Time);
        break;
    case 7:
        buff[0] = '\0';
        break;
    default:
        ExitPrintf("ERROR:DisplayEvent2 default case hit, event=%d", IGEvents[event_no].Event);
        break;
    }

    strcat(IGEventString, buff);
    strcpy(PM2001BottomPanelStr, IGEventString);
    PM2001BottomPanelActive = 1;
    PM2001BottomPanelTimer = InterruptCounter;
}

/*
================
MonitorOtherGames2

The next event from another match whose minute has been reached; -1 if none is due yet
================
*/
static short MonitorOtherGames2(short minute_no)
{
    if (IGEventCounter < NumIGEvents && minute_no >= IGEvents[IGEventCounter].Time) {
        return IGEventCounter++;
    }
    return -1;
}

/*
================
ProcessIgPredict

Checks for a due event from another match and puts it on the bottom panel when the panel is free
================
*/
void ProcessIgPredict(void)
{
    if (PM2001BottomPanelActive) {
        return;
    }

    if (NumIGEvents > 0) {
        DisplayPredictEventNo = MonitorOtherGames2(GetTimeSeconds() / 60);

        if (DisplayPredictEventNo != -1) {
            CreateEventString(DisplayPredictEventNo);
        }
    }
}

/*
================
InitEvents

Resets the other-match event ticker for the start of a match
================
*/
void InitEvents(void)
{
    DisplayPredictEventNo = -1;
    if (NumIGEvents > 0) {
        IGEventCounter = 0;
    }
}
