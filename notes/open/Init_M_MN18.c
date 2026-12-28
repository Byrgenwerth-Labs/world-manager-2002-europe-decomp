// Init_M_MN18 (menus/m_mn18.c, 4372 bytes): 26 of 1093 instructions differ, all by their place on the stack
//
// OPEN: the original keeps nine addresses at other places of the stack (1528 to 1552 from the stack pointer). The compiler gives these places in
// the order of a table whose size depends on the number of instructions at that point, and with 6 to 12 instructions more that leave no code (`k =
// 1;`, six to twelve times, in front of the closing brace) every place is the original's; with 2, 4 or 14 to 40 it is not. So statements stood
// somewhere in the function that the compiler dropped. The numbers of the lines have room for them in front of the `if` in both loops that sort the
// goals (272 and 273, 293 and 294), behind `if (ManOfMatch == -1)` (374 to 378) and inside `if (ManOfMatch >= 0)` in front of the sprintf (381).
// Nothing around these places shows what they were. Also tried: the flag set in front of the test for a goal (it is right: 41 instead of 26 differ
// without it) and GetLocalPlayerNameNo() with a declaration (111 differ).
/*
================
Init_M_MN18

Sets up the summary of the last match: the score, the scorers and sent-off players of each side, the man of the match, and the figures behind the
comparison bars
================
*/
void Init_M_MN18(void)
{
    short shit1;
    short shit2;
    short ManOfMatch;
    short i;
    short j;
    short Team1Count;
    short Team2Count;
    short GoalList[2][30][10];
    short RedCardList[2][15];
    short MissedPenList[2][15];    // nothing reads it
    static char Num[2][20];
    short k;
    short HowMany;
    short HowMany1;
    short HowMany2;
    short temp[30];
    short tempplayerno;
    short Players[2][30];    // nothing reads it
    bool Flag;

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Done);

        for (i = 0; i < 20; i++) {
            PCVar1[i] = GetTextAddr(-1);
            PCVar2[i] = GetTextAddr(-1);
        }
    }

    for (i = 0; i < 15; i++) {
        RedCardList[0][i] = -1;
        RedCardList[1][i] = -1;
        MissedPenList[0][i] = -1;
        MissedPenList[1][i] = -1;
    }

    for (i = 0; i < 30; i++) {
        GoalDisplay[0][i].playerno = -1;
        GoalDisplay[1][i].playerno = -1;

        for (j = 0; j < 10; j++) {
            GoalList[0][i][j] = -1;
            GoalList[1][i][j] = -1;
            GoalDisplay[0][i].time[j] = -1;
            GoalDisplay[1][i].time[j] = -1;
        }
    }

    SetLastHumanMatchSlotNo();
    GameInfo = GetEnterInfo();
    ExitInfo = GetExitInfo();

    HomeR = GameInfo->TeamInfo[0].PrimaryShirtCols[0].r;
    HomeG = GameInfo->TeamInfo[0].PrimaryShirtCols[0].g;
    HomeB = GameInfo->TeamInfo[0].PrimaryShirtCols[0].b;
    HomeR2 = GameInfo->TeamInfo[0].PrimaryShirtCols[1].r;
    HomeG2 = GameInfo->TeamInfo[0].PrimaryShirtCols[1].g;
    HomeB2 = GameInfo->TeamInfo[0].PrimaryShirtCols[1].b;

    AwayR = GameInfo->TeamInfo[1].PrimaryShirtCols[0].r;
    AwayG = GameInfo->TeamInfo[1].PrimaryShirtCols[0].g;
    AwayB = GameInfo->TeamInfo[1].PrimaryShirtCols[0].b;
    AwayR2 = GameInfo->TeamInfo[1].PrimaryShirtCols[1].r;
    AwayG2 = GameInfo->TeamInfo[1].PrimaryShirtCols[1].g;
    AwayB2 = GameInfo->TeamInfo[1].PrimaryShirtCols[1].b;

    Var1[0] = GetCompetitionNameRound(PMW_GetCompetition(LastHumanMatchSlotNo), &shit1, &shit2);

    Var1[3] = FixtureInfo[LastHumanMatchSlotNo].HomeScore;
    Var1[4] = FixtureInfo[LastHumanMatchSlotNo].AwayScore;

    if (GameInfo->PlayOptions.AwayGoalsRule != OFF) {
        sprintf(Num[0], "%s (%d)", GameInfo->TeamInfo[0].Name,
                GameInfo->TeamInfo[0].OldGoals + FixtureInfo[LastHumanMatchSlotNo].HomeScore);
        PCVar4[0] = Num[0];
        sprintf(Num[1], "%s (%d)", GameInfo->TeamInfo[1].Name,
                GameInfo->TeamInfo[1].OldGoals + FixtureInfo[LastHumanMatchSlotNo].AwayScore);
        PCVar4[1] = Num[1];
    } else {
        sprintf(Num[0], "%s", GameInfo->TeamInfo[0].Name);
        PCVar4[0] = Num[0];
        sprintf(Num[1], "%s", GameInfo->TeamInfo[1].Name);
        PCVar4[1] = Num[1];
    }

    HowMany1 = 0;
    HowMany2 = 0;
    for (i = 0; i < 200; i++) {
        short Team;
        short Player;

        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_NULL) {
            break;
        }

        if (ExitInfo->GameEvents[i].Team == 0) {
            Team = 0;
            HowMany = HowMany1;
        } else {
            Team = 1;
            HowMany = HowMany2;
        }

        Flag = FALSE;
        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_GOAL) {
            Player = ExitInfo->GameEvents[i].Player;

            for (k = 0; k < 29; k++) {
                if (GoalDisplay[Team][k].playerno == Player) {
                    Flag = TRUE;
                    for (j = 0; j < 10; j++) {
                        if (GoalDisplay[Team][k].time[j] == -1) {
                            GoalDisplay[Team][k].time[j] = ExitInfo->GameEvents[i].Time;
                            break;
                        }
                    }
                }
            }

            if (!Flag) {
                for (j = 0; j < 10; j++) {
                    if (GoalDisplay[Team][HowMany].time[j] == -1) {
                        GoalList[Team][Player][j] = ExitInfo->GameEvents[i].Time;
                        GoalDisplay[Team][HowMany].playerno = Player;
                        GoalDisplay[Team][HowMany].time[j] = ExitInfo->GameEvents[i].Time;
                        break;
                    }
                }

                if (Team == 0) {
                    HowMany1++;
                } else {
                    HowMany2++;
                }
            }
        }

        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_RED_CARD) {
            Player = ExitInfo->GameEvents[i].Player - Team * 16;
            RedCardList[Team][Player] = ExitInfo->GameEvents[i].Time;
        }

        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_YELLOW_CARD) {
            Player = ExitInfo->GameEvents[i].Player - Team * 16;
            // a second yellow card sends the player off
            if (RedCardList[Team][Player] == -2) {
                RedCardList[Team][Player] = ExitInfo->GameEvents[i].Time;
            } else {
                RedCardList[Team][Player] = -2;
            }
        }

        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_MISSED_PEN) {
            Player = ExitInfo->GameEvents[i].Player - Team * 16;
            MissedPenList[Team][Player] = ExitInfo->GameEvents[i].Time;
        }
    }

    for (k = 0; k < 30; k++) {
        Players[0][k] = -1;
        Players[1][k] = -1;
    }

    for (k = 0; k < HowMany1 - 1; k++) {
        for (i = k + 1; i < HowMany1; i++) {
            if (GoalDisplay[0][k].time[0] > GoalDisplay[0][i].time[0]) {
                tempplayerno = GoalDisplay[0][k].playerno;
                GoalDisplay[0][k].playerno = GoalDisplay[0][i].playerno;
                GoalDisplay[0][i].playerno = tempplayerno;

                for (j = 0; j < 10; j++) {
                    temp[j] = GoalList[0][k][j];    // BUG: GoalList is sorted by player, not by k: it had to be GoalDisplay[0][k].time[j]
                    GoalDisplay[0][k].time[j] = GoalDisplay[0][i].time[j];
                    GoalDisplay[0][i].time[j] = temp[j];
                }
            }
        }
    }

    for (k = 0; k < HowMany2 - 1; k++) {
        for (i = k + 1; i < HowMany2; i++) {
            if (GoalDisplay[1][k].time[0] > GoalDisplay[1][i].time[0]) {
                tempplayerno = GoalDisplay[1][k].playerno;
                GoalDisplay[1][k].playerno = GoalDisplay[1][i].playerno;
                GoalDisplay[1][i].playerno = tempplayerno;

                for (j = 0; j < 10; j++) {
                    temp[j] = GoalList[1][k][j];    // BUG: as above
                    GoalDisplay[1][k].time[j] = GoalDisplay[1][i].time[j];
                    GoalDisplay[1][i].time[j] = temp[j];
                }
            }
        }
    }

    for (i = 0, Team1Count = 0, Team2Count = 0; i < 30; i++) {
        if (GoalDisplay[0][i].playerno != -1) {
            if (GoalDisplay[0][i].playerno >= 16) {
                sprintf(String1[Team1Count], "%s %s %d", GetTextAddr(698),
                        GetLocalPlayerNameNo(GoalDisplay[0][i].playerno), GoalDisplay[0][i].time[0]);
            } else {
                sprintf(String1[Team1Count], "%s %d",
                        GetLocalPlayerNameNo(GoalDisplay[0][i].playerno), GoalDisplay[0][i].time[0]);
            }
            for (j = 1; j < 10; j++) {
                if (GoalDisplay[0][i].time[j] == -1) {
                    break;
                }
                sprintf(String1[Team1Count], "%s,%d", String1[Team1Count], GoalDisplay[0][i].time[j]);
            }
            PCVar1[Team1Count] = String1[Team1Count];
            Team1Count++;
        }

        if (GoalDisplay[1][i].playerno != -1) {
            if (GoalDisplay[1][i].playerno < 15) {    // BUG: an own goal of the other team's last player, 15, isn't marked as one
                sprintf(String2[Team2Count], "%s %s %d", GetTextAddr(698),
                        GetLocalPlayerNameNo(GoalDisplay[1][i].playerno), GoalDisplay[1][i].time[0]);
            } else {
                sprintf(String2[Team2Count], "%s %d",
                        GetLocalPlayerNameNo(GoalDisplay[1][i].playerno), GoalDisplay[1][i].time[0]);
            }
            for (j = 1; j < 10; j++) {
                if (GoalDisplay[1][i].time[j] == -1) {
                    break;
                }
                sprintf(String2[Team2Count], "%s,%d", String2[Team2Count], GoalDisplay[1][i].time[j]);
            }
            PCVar2[Team2Count] = String2[Team2Count];
            Team2Count++;
        }
    }

    for (i = 0; i < 15; i++) {
        if (RedCardList[0][i] >= 0) {
            sprintf(String1[Team1Count], "%s %s %d", GetTextAddr(632), GetLocalPlayerNameNo(i), RedCardList[0][i]);
            PCVar1[Team1Count] = String1[Team1Count];
            Team1Count++;
        }
        if (RedCardList[1][i] >= 0) {
            sprintf(String2[Team2Count], "%s %s %d", GetTextAddr(632), GetLocalPlayerNameNo(i + 16), RedCardList[1][i]);
            PCVar2[Team2Count] = String2[Team2Count];
            Team2Count++;
        }
    }

    if (Team1Count > Team2Count) {
        SetMenuTableRows(Team1Count);
    } else {
        SetMenuTableRows(Team2Count);
    }

    team_info = &ExitInfo->TeamReturn[0];
    ManOfMatch = team_info->ManOfMatch;

    if (ManOfMatch == -1) {
        team_info = &ExitInfo->TeamReturn[1];
        ManOfMatch = team_info->ManOfMatch;
    }

    if (ManOfMatch >= 0) {
        sprintf(String3[0], "%s: %s", GetTextAddr(917), GetTextAddr(PMW_GetPlayerNameNo(ManOfMatch)));
    } else {
        sprintf(String3[0], "%s: ", GetTextAddr(917));
    }

    sprintf(String3[1], "%s: %d", GetTextAddr(1333), MatchAttendance);

    PCVar3[0] = String3[0];
    PCVar3[1] = String3[1];

    team_info = &ExitInfo->TeamReturn[0];
    team_info2 = &ExitInfo->TeamReturn[1];

    PossesionA = (team_info->Possession * 100) / (team_info->Possession + team_info2->Possession);
    PossesionB = 100 - PossesionA;

    sprintf(String4[0], "%d %s", PossesionA, GetTextAddr(620));
    sprintf(String4[1], "%d %s", PossesionB, GetTextAddr(620));
    PCVar3[2] = String4[0];
    PCVar3[3] = String4[1];

    ShotsA = team_info->ShotsOnTarget + team_info->ShotsOffTarget;
    ShotsB = team_info2->ShotsOnTarget + team_info2->ShotsOffTarget;

    Var2[0] = ShotsA;
    Var2[1] = ShotsB;

    ShotsOnA = team_info->ShotsOnTarget;
    ShotsOnB = team_info2->ShotsOnTarget;

    Var2[2] = ShotsOnA;
    Var2[3] = ShotsOnB;

    CornersA = team_info->Corners;
    CornersB = team_info2->Corners;

    Var2[4] = CornersA;
    Var2[5] = CornersB;
}
