// gameinfo.c -- what a match is told before it starts and hands back when it is over

#include "common.h"

extern short Stats[6][6];
short PS22001ChangeToScannerQWatch = -1;
PlayerTacticsT TrainingTeamATactics[11];
PlayerTacticsT TrainingTeamBTactics[11];
short BeenTraining;
KO_StatsT KO_Stats[2];
IGMatchT IGMatches[600];
IGEventT IGEvents[224];
long NumIGEvents;
short IGShowAggregateScores;
short NumMatchesFound;
short QuickWatch;
short GameMode;
short PS22001ScannerQWatch;
short GameOption;
static EnterGameInfoT EnterGameInfo;
static ExitGameInfoT ExitGameInfo;
short TunnocksRealMilkChocolateCaramelWaferBiscuits;

/*
================
RunAMatch

Plays one match, or shows a saved replay. What `In` leads to isn't read: the match looks at GetEnterInfo() itself.
================
*/
ExitGameInfoT *RunAMatch(EnterGameInfoT *In, short ReplayViewing)
{
    ExitGameInfoT *Out;

    if (ReplayViewing) {
        ReplayStyle = 3;
    } else {
        ReplayStyle = 0;
    }

    Out = &ExitGameInfo;
    KO_PlayAMatch();
    return Out;
}

/*
================
GetEnterInfo
================
*/
EnterGameInfoT *GetEnterInfo(void)
{
    return &EnterGameInfo;
}

/*
================
GetExitInfo
================
*/
ExitGameInfoT *GetExitInfo(void)
{
    return &ExitGameInfo;
}

/*
================
CreateEnterInfo

All bits are set, so what a caller forgets has a value that is easy to see
================
*/
EnterGameInfoT *CreateEnterInfo(void)
{
    EnterGameInfoT *Info;

    Info = &EnterGameInfo;
    memset(Info, 0xFF, sizeof(*Info));
    return Info;
}

/*
================
CopyTacticsToGameInfo

Gives both teams of a match their tactics: the player's own team its three arrangements, any other team the number of its manager's tactic and style
================
*/
void CopyTacticsToGameInfo(EnterGameInfoT *GameInfo, short TempHome, short TempAway)
{
    short i, j, k;
    short tactic;

    for (i = 0; i < 2; i++) {
        if (GameInfo->TeamInfo[i].HumanManaged != OFF) {
            GameInfo->TeamInfo[i].TacticNumber = HumanTacticNumber;
            GameInfo->TeamInfo[i].TacticApproach = HumanTacticApproach;

            for (k = 0; k < 3; k++) {
                for (j = 0; j < 11; j++) {
                    GameInfo->TeamInfo[i].TeamTactics[k][j] = HumanTactics[k][j];
                }
            }
        } else {
            if (i == 0) {
                tactic = PMW_GetTactic(PMW_FindManager(TempHome)) * 5 + PMW_GetStyle(PMW_FindManager(TempHome));
            } else {
                tactic = PMW_GetTactic(PMW_FindManager(TempAway)) * 5 + PMW_GetStyle(PMW_FindManager(TempAway));
            }
            GameInfo->TeamInfo[i].TacticNumber = tactic;
            GameInfo->TeamInfo[i].TacticApproach = 0;
        }
    }
}

/*
================
HowWasGoalScored

Nobody calls it. The kind of shot that led to a goal, 0 to 11, as one of the seven ways 2 to 8. For any other number the result isn't set.
================
*/
short HowWasGoalScored(short goal_type)
{
    short how;

    switch (goal_type) {
    case 0:
    case 5:
        how = 2;
        break;
    case 1:
    case 4:
    case 6:
    case 7:
        how = 3;
        break;
    case 2:
        how = 8;
        break;
    case 3:
        how = 5;
        break;
    case 8:
        how = 6;
        break;
    case 9:
    case 10:
        how = 4;
        break;
    case 11:
        how = 7;
        break;
    }
    return how;
}

/*
================
straws_temp_go_to_watch_game_function

Shows a match in 3D whose events have been worked out before
================
*/
void straws_temp_go_to_watch_game_function(void)
{
    BarraDeCargamiento();
    CodeMatchEvents();
    SetupReplay();
    RunAMatch(&EnterGameInfo, 0);
}

/*
================
Football_SetupTacticData

Puts a team's chosen tactic in use for the eleven players on the pitch. Numbers from 40 on are the team's own tactics.
================
*/
void Football_SetupTacticData(short Team)
{
    EnterGameInfoT *Enter;

    Enter = GetEnterInfo();

    if (Enter->PlayOptions.WindCondition == 1) {
        if (Team == 0) {
            if (Enter->TeamInfo[Team].TacticNumber < 40) {
                GetComputerTactics(InGameTactics[Team], Enter->TeamInfo[Team].TacticNumber);
            } else {
                memcpy(InGameTactics[Team], TrainingTeamATactics, sizeof(InGameTactics[Team]));
            }
        } else {
            if (Enter->TeamInfo[Team].TacticNumber < 40) {
                GetComputerTactics(InGameTactics[Team], Enter->TeamInfo[Team].TacticNumber);
            } else {
                memcpy(InGameTactics[Team], TrainingTeamBTactics, sizeof(InGameTactics[Team]));
            }
        }
    } else {
        if (Enter->TeamInfo[Team].TacticNumber < 40) {
            GetComputerTactics(InGameTactics[Team], Enter->TeamInfo[Team].TacticNumber);
        } else {
            memcpy(InGameTactics[Team], Enter->TeamInfo[Team].TeamTactics[Enter->TeamInfo[Team].TacticNumber - 40],
                    sizeof(InGameTactics[Team]));
        }
    }
}
