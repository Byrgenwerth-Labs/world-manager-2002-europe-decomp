// ps2event.c -- what happens in the other matches of the day, for the match that is shown

#include "common.h"

static int MatchTeamNumbers[600][2];

/*
================
CodeMatchEvents

Hands the goals and red cards of the matches that were worked out beside this one to the match, which shows them as they happen: the sorted events with
the names of players and teams. A match that isn't in the list yet is entered.
================
*/
void CodeMatchEvents(void)
{
    long i;
    long j;

    NumMatchesFound = MonitoredMatches;
    SortOtherMatchEvents();

    for (i = 0; i < MatchEventNo; i++) {
        IGEvents[i].Event = MatchEvent[i].Event;
        IGEvents[i].Time = MatchEvent[i].Time;
        RemoveAccentsIfNecessary_strncpy(IGEvents[i].PlayerName, PMW_GetPlayerSurnameStr(MatchEvent[i].PlayerNo), 19);

        if (MatchEvent[i].TeamVenue == 0) {
            IGEvents[i].CurrentScores[0] = MatchEvent[i].Score;
            IGEvents[i].CurrentScores[1] = MatchEvent[i].OppoScore;
        } else {
            IGEvents[i].CurrentScores[0] = MatchEvent[i].OppoScore;
            IGEvents[i].CurrentScores[1] = MatchEvent[i].Score;
        }

        for (j = 0; j < NumMatchesFound; j++) {
            if (MatchEvent[i].Team == MatchTeamNumbers[j][0] || MatchEvent[i].Team == MatchTeamNumbers[j][1]) {
                break;
            }
        }

        if (j < NumMatchesFound) {
            IGEvents[i].MatchNumber = j;
        } else {
            printf("Coding NEW match %d\n", NumMatchesFound);

            if (MatchEvent[i].TeamVenue == 0) {
                RemoveAccentsIfNecessary_strncpy(IGMatches[NumMatchesFound].TeamNames[0], PMW_GetTeamNameStr(MatchEvent[i].Team), 20);
                RemoveAccentsIfNecessary_strncpy(IGMatches[NumMatchesFound].TeamNames[1], PMW_GetTeamNameStr(MatchEvent[i].OppoTeam), 20);
                IGMatches[NumMatchesFound].LastLegScores[0] = MatchEvent[i].AggScore;
                IGMatches[NumMatchesFound].LastLegScores[1] = MatchEvent[i].OppoAggScore;

                MatchTeamNumbers[NumMatchesFound][0] = MatchEvent[i].Team;
                MatchTeamNumbers[NumMatchesFound][1] = MatchEvent[i].OppoTeam;
            } else {
                RemoveAccentsIfNecessary_strncpy(IGMatches[NumMatchesFound].TeamNames[0], PMW_GetTeamNameStr(MatchEvent[i].OppoTeam), 20);
                RemoveAccentsIfNecessary_strncpy(IGMatches[NumMatchesFound].TeamNames[1], PMW_GetTeamNameStr(MatchEvent[i].Team), 20);
                IGMatches[NumMatchesFound].LastLegScores[0] = MatchEvent[i].OppoAggScore;
                IGMatches[NumMatchesFound].LastLegScores[1] = MatchEvent[i].AggScore;

                MatchTeamNumbers[NumMatchesFound][0] = MatchEvent[i].OppoTeam;
                MatchTeamNumbers[NumMatchesFound][1] = MatchEvent[i].Team;
            }

            IGEvents[i].MatchNumber = NumMatchesFound++;
        }
    }

    NumIGEvents = i;
    IGShowAggregateScores = flag.SecondLeg;
}

/*
================
CodeMatch

Enters a match that is played at the same time: the names of the teams and the goals of the first leg. The events that follow find it by the teams.
================
*/
void CodeMatch(short num, short home_team, short away_team, short home_old_goals, short away_old_goals)
{
    printf("Coding match %d\n", num);
    RemoveAccentsIfNecessary_strncpy(IGMatches[num].TeamNames[0], PMW_GetTeamNameStr(home_team), 20);
    RemoveAccentsIfNecessary_strncpy(IGMatches[num].TeamNames[1], PMW_GetTeamNameStr(away_team), 20);
    IGMatches[num].LastLegScores[0] = home_old_goals;
    IGMatches[num].LastLegScores[1] = away_old_goals;
    MatchTeamNumbers[num][0] = home_team;
    MatchTeamNumbers[num][1] = away_team;
    printf("Last leg scores (%d-%d)\n", home_old_goals, away_old_goals);
}
