// IG_P_PauseMenu (martmenu/p_pause.c, 3832 bytes): 0 of 958 instructions differ, but two start values that nothing reads are guesses
//
// OPEN: what stood in the place of the start values of Team1Count and Team2Count. Without them 43 of 958 instructions differ, all of them by the
// place on the stack where an address is kept: the original gives these places in another order. The compiler takes the order from a table whose size
// is half the number of instructions that it has at that point (its own dumps show it). Ours has 479 lines there, the original's order comes with
// 481: it had two to five instructions more, which it dropped later. A start value for two of the locals gives that: Team1Count and Team2Count, or i
// and j, or Team in the loop over the events. One for Team1Count alone isn't enough. So it can't be seen what the instructions were; lines 463 to 473
// and 632 to 672, which have no code, have room for more than that. Other forms of the conditions, of the counters and of the last loop change
// nothing.
/*
================
IG_P_PauseMenu

Runs the in-game pause menu, showing the time, the score and both sides' goals, missed penalties, red cards and substitutions
================
*/
void IG_P_PauseMenu(void)
{
    short HomeScore;
    short AwayScore;
    short HomeAgg;
    short AwayAgg;
    static char TimeText[5];
    short GoalList[2][30][10];
    short RedCardList[2][15];
    short SubList[2][15][2];
    short MissedPenList[2][15];
    short Team1Count = 0;    // guess
    short Team2Count = 0;    // guess
    short i;
    short j;

    GameInfo = GetEnterInfo();
    ExitInfo = GetExitInfo();

    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;

    RightPanelViewing = 0;

    Var1[18] = 0;
    Var1[19] = 0;
    Var1[20] = 0;
    Var1[21] = 0;
    Var1[22] = 0;
    Var1[23] = 0;

    if (GameInfo->PlayOptions.WindCondition == 1) {
        Var1[49] = 261;
        Var1[48] = 261;
    } else {
        if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged == OFF) {
            Var1[49] = 1557;
            Var1[48] = 261;
        } else if (GameInfo->TeamInfo[1].HumanManaged != OFF && GameInfo->TeamInfo[0].HumanManaged == OFF) {
            Var1[49] = 261;
            Var1[48] = 1557;
        } else if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged != OFF) {
            Var1[49] = 261;
            Var1[48] = 261;
        }
    }

    for (i = 0; i < 15; i++) {
        RedCardList[0][i] = -1;
        RedCardList[1][i] = -1;
        SubList[0][i][0] = -1;
        SubList[0][i][1] = -1;
        SubList[1][i][0] = -1;
        SubList[1][i][1] = -1;
        MissedPenList[0][i] = -1;
        MissedPenList[1][i] = -1;
    }

    for (i = 0; i < 30; i++) {
        for (j = 0; j < 10; j++) {
            GoalList[0][i][j] = -1;
            GoalList[1][i][j] = -1;
        }
    }

    for (i = 0; i < 21; i++) {
        PCVar1[i] = GetTextAddr(-1);
        PCVar2[i] = GetTextAddr(-1);
        PCVar3[i] = GetTextAddr(-1);
        PCVar4[i] = GetTextAddr(-1);
    }

    sprintf(TimeText, "%d %s", GetTimeSeconds() / 60, GetTextAddr(1448));
    PCVar1[2] = TimeText;

    Football_GetScore(&HomeScore, &AwayScore, &HomeAgg, &AwayAgg);
    PCVar1[0] = GameInfo->TeamInfo[0].Name;
    PCVar1[1] = GameInfo->TeamInfo[1].Name;
    Var1[0] = HomeScore;
    Var1[1] = AwayScore;

    if (HomeAgg != -1) {
        sprintf(String1, "%s (%d)", GameInfo->TeamInfo[0].Name, HomeAgg);
        sprintf(String2, "(%d) %s", AwayAgg, GameInfo->TeamInfo[1].Name);
        PCVar1[0] = String1;
        PCVar1[1] = String2;
    }

    Var2[0] = 0;
    Var2[1] = -1;
    Var2[2] = -1;
    Var2[3] = 1;

    PM_MenuInit(MenuP_Pause);

    for (i = 0; i < 200; i++) {
        short Team;
        short Player;

        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_NULL) {
            break;
        }

        if (ExitInfo->GameEvents[i].Team == 0) {
            Team = 0;
        } else {
            Team = 1;
        }

        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_GOAL) {
            Player = ExitInfo->GameEvents[i].Player;

            for (j = 0; j < 10; j++) {
                if (GoalList[Team][Player][j] == -1) {
                    GoalList[Team][Player][j] = ExitInfo->GameEvents[i].Time;
                    break;
                }
            }
        }

        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_RED_CARD) {
            Player = ExitInfo->GameEvents[i].Player - Team * 16;
            RedCardList[Team][Player] = ExitInfo->GameEvents[i].Time;
        }

        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_YELLOW_CARD) {
            Player = ExitInfo->GameEvents[i].Player - Team * 16;
            if (RedCardList[Team][Player] == -2) {
                RedCardList[Team][Player] = ExitInfo->GameEvents[i].Time;
            } else {
                RedCardList[Team][Player] = -2;
            }
        }

        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_SUB) {
            Player = ExitInfo->GameEvents[i].Player - Team * 16;
            SubList[Team][Player][0] = ExitInfo->GameEvents[i].Data - Team * 16;
            SubList[Team][Player][1] = ExitInfo->GameEvents[i].Time;
        }

        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_MISSED_PEN) {
            Player = ExitInfo->GameEvents[i].Player - Team * 16;
            MissedPenList[Team][Player] = ExitInfo->GameEvents[i].Time;
        }
    }

    for (i = 0, Team1Count = 0, Team2Count = 0; i < 30; i++) {
        if (GoalList[0][i][0] != -1) {
            if (i >= 16) {
                sprintf(String3[Team1Count], "%s %s %d", GetTextAddr(698),
                        Football_PlayerSurname(1, Football_GetPlayerInPosition(1, i - 16)), GoalList[0][i][0]);
            } else {
                sprintf(String3[Team1Count], "%s %d",
                        Football_PlayerSurname(0, Football_GetPlayerInPosition(0, i)), GoalList[0][i][0]);
            }

            for (j = 1; j < 10; j++) {
                if (GoalList[0][i][j] == -1) {
                    break;
                }
                sprintf(String3[Team1Count], "%s,%d", String3[Team1Count], GoalList[0][i][j]);
            }

            PCVar2[Team1Count] = String3[Team1Count];
            Team1Count++;
        }

        if (GoalList[1][i][0] != -1) {
            if (i < 16) {
                sprintf(String4[Team2Count], "%s %s %d", GetTextAddr(698),
                        Football_PlayerSurname(0, Football_GetPlayerInPosition(0, i)), GoalList[1][i][0]);
            } else {
                sprintf(String4[Team2Count], "%s %d",
                        Football_PlayerSurname(1, Football_GetPlayerInPosition(1, i - 16)), GoalList[1][i][0]);
            }

            for (j = 1; j < 10; j++) {
                if (GoalList[1][i][j] == -1) {
                    break;
                }
                sprintf(String4[Team2Count], "%s,%d", String4[Team2Count], GoalList[1][i][j]);
            }

            PCVar3[Team2Count] = String4[Team2Count];
            Team2Count++;
        }
    }

    for (i = 0; i < 15; i++) {
        if (MissedPenList[0][i] != -1) {
            sprintf(String3[Team1Count], "%s %s %d", GetTextAddr(631),
                    Football_PlayerSurname(0, Football_GetPlayerInPosition(0, i)), MissedPenList[0][i]);
            // BUG: a character of String2 instead of String3[Team1Count], so the text of a penalty that the home team missed points nowhere
            PCVar2[Team1Count] = String2[Team1Count];
            Team1Count++;
        }

        if (MissedPenList[1][i] != -1) {
            // BUG: the minute comes from the home team's list
            sprintf(String4[Team2Count], "%s %s %d", GetTextAddr(631),
                    Football_PlayerSurname(1, Football_GetPlayerInPosition(1, i)),
                    MissedPenList[0][i]);
            PCVar3[Team2Count] = String4[Team2Count];
            Team2Count++;
        }
    }

    for (i = 0; i < 15; i++) {
        if (RedCardList[0][i] >= 0) {
            sprintf(String3[Team1Count], "%s %s %d", GetTextAddr(632),
                    Football_PlayerSurname(0, Football_GetPlayerInPosition(0, i)), RedCardList[0][i]);
            PCVar2[Team1Count] = String3[Team1Count];
            Team1Count++;
        }

        if (RedCardList[1][i] >= 0) {
            sprintf(String4[Team2Count], "%s %s %d", GetTextAddr(632),
                    Football_PlayerSurname(1, Football_GetPlayerInPosition(1, i)), RedCardList[1][i]);
            PCVar3[Team2Count] = String4[Team2Count];
            Team2Count++;
        }
    }

    for (i = 0; i < 15; i++) {
        if (SubList[0][i][1] != -1) {
            sprintf(String3[Team1Count], "%s %s %s %d",
                    Football_PlayerSurname(0, Football_GetPlayerInPosition(0, i)),
                    GetTextAddr(2508),
                    Football_PlayerSurname(0, Football_GetPlayerInPosition(0, SubList[0][i][0])),
                    SubList[0][i][1]);
            PCVar2[Team1Count] = String3[Team1Count];
            Team1Count++;
        }

        if (SubList[1][i][1] != -1) {
            sprintf(String4[Team2Count], "%s %s %s %d",
                    Football_PlayerSurname(1, Football_GetPlayerInPosition(1, i)),
                    GetTextAddr(2508),
                    Football_PlayerSurname(1, Football_GetPlayerInPosition(1, SubList[1][i][0])),
                    SubList[1][i][1]);
            PCVar3[Team2Count] = String4[Team2Count];
            Team2Count++;
        }
    }

    do {
        PM_MenuDraw();
    } while (PM_MenuLoop() != 1);

    PM_MenuUninit();
}
