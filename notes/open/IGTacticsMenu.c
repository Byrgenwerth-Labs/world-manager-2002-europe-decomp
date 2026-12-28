// IGTacticsMenu (martmenu/s_mn0.c, 5132 bytes): 0 of 1283 instructions differ, but the content of one statement can't be seen
//
// OPEN: what stood in the place of the statement "Var1[21] = Var1[21];". In a training match (WindCondition is 1) the original jumps over the line
// that sets Var1[21] to 0 with a jump of its own (1E6880, line 1971), and the compiler has put the ends of the loop below, two ways out of it, behind
// that jump (1E6888 to 1E68AC). It does so only when a statement stood in this branch that it could drop later. An empty branch, `;`, an empty test
// of Football_SubstitutionsAllowed, a switch and `if (WindCondition != 1)` give 31 differences. `Var1[21] = Var1[21];`, `row = 0;`, `i = 0;` and
// `PlayerNumber = Football_SubstitutionsAllowed;` all match, so what it was can't be seen. The lines have room for one short statement (1970 or
// 1971). In the other place that asks for a training match, line 1912, the branch sets Var1[21] to 2 or 0.
/*
================
IGTacticsMenu

The screen for the team's tactics, duties and substitutions while a match is stopped: the list of players on the left, the pitch with the formation on
the right. The other team's screen only shows how its players do. A training match has no substitutions.
================
*/
void IGTacticsMenu(void)
{
    short i;
    short j;
    short PlayerNumber;
    static char Goals[16][6];
    static char Message[200];
    static char format_str[200];
    short row;
    short col;
    short pos;
    short HomeScore;
    short AwayScore;
    short HomeAgg;
    short AwayAgg;
    Football_PlayerMatchRecordT Record;

    GameInfo = GetEnterInfo();
    ExitInfo = GetExitInfo();

    if (GameInfo->PlayOptions.WindCondition == 1) {
        Var1[49] = 261;
        Var1[48] = 261;
        Display = 2;
        Var26[2] = 1;
    } else if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged == OFF) {
        Display = 0;
        Var1[49] = 1557;
        Var1[48] = 261;
    } else if (GameInfo->TeamInfo[1].HumanManaged != OFF && GameInfo->TeamInfo[0].HumanManaged == OFF) {
        Display = 0;
        Var1[49] = 261;
        Var1[48] = 1557;
    } else if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged != OFF) {
        Display = 0;
        Var1[49] = 261;
        Var1[48] = 261;
    }

    Football_GetScore(&HomeScore, &AwayScore, &HomeAgg, &AwayAgg);
    if (HomeAgg != -1) {
        sprintf(TitleString, "%s %d (%d) - (%d) %d %s   %d %s", GameInfo->TeamInfo[0].Name, HomeScore, HomeAgg, AwayAgg, AwayScore,
                GameInfo->TeamInfo[1].Name, GetTimeSeconds() / 60, GetTextAddr(1448));
    } else {
        sprintf(TitleString, "%s %d - %d %s   %d %s", GameInfo->TeamInfo[0].Name, HomeScore, AwayScore, GameInfo->TeamInfo[1].Name,
                GetTimeSeconds() / 60, GetTextAddr(1448));
    }

    if (GameInfo->TeamInfo[FootballTeam].HumanManaged != OFF) {
        YourTeam = TRUE;
    } else {
        YourTeam = FALSE;
    }

    OverlayTactics = FALSE;
    if (FootballTeam == 1) {
        OverlayTeam = 0;
    } else {
        OverlayTeam = 1;
    }

    if (Football_SubstitutionsAllowed && !GameInfo->PlayOptions.WindCondition) {
        Var26[1] = 0;
        Var26[2] = 1;
    } else if (GameInfo->PlayOptions.WindCondition == 1) {
        Var26[1] = 1;
        Var26[2] = 1;
    } else {
        Var26[1] = 1;
        Var26[2] = 0;
    }

    if (!YourTeam) {
        Var26[1] = 1;
        Var26[2] = 1;
        Var26[3] = 1;
        Var26[0] = 3;
        Var1[24] = 0;
        Var1[25] = 1;
        Var1[26] = 2547;
    } else {
        Var1[24] = 1;
        Var1[25] = 0;
        Var1[26] = -1;
        Var26[3] = 0;
    }

    for (i = 0; i < 16; i++) {
        if (!YourTeam) {
            Var27[i] = 1;
            Var27[i + 16] = 1;
        } else if ((!Football_SubstitutionsAllowed || GameInfo->PlayOptions.WindCondition == 1) && i >= 11) {
            Var27[i] = 1;
            Var27[i + 16] = 0;
        } else {
            Var27[i] = 0;
            Var27[i + 16] = 1;
        }
    }

    PM_MenuInit(MenuS_MN0);

    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;
    PlayerOn = -1;
    PlayerOff = -1;
    MakeASub = FALSE;
    ChangeCap = FALSE;
    ChangeCnr = FALSE;
    ChangePen = FALSE;
    ChangeFrk = FALSE;
    PlayerClickedOnNumber = -1;
    JustChangedThePlayer = FALSE;
    CurrentStyle = 0;

    if (Football_SubstitutionsAllowed && !GameInfo->PlayOptions.WindCondition) {
        Var1[3] = -1;
    } else {
        Var1[3] = 1332;
    }

    if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged == OFF) {
        Var1[16] = 1557;
        Var1[17] = 261;
    } else if (GameInfo->TeamInfo[1].HumanManaged != OFF && GameInfo->TeamInfo[0].HumanManaged == OFF) {
        Var1[16] = 261;
        Var1[17] = 1557;
    } else if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged != OFF) {
        Var1[16] = 261;
        Var1[17] = 261;
    }

    do {
        for (i = 0; i < 16; i++) {
            PCVar1[i] = "";
            PCVar2[i] = "";
            PCVar3[i] = "";
            Var2[i] = -1;
            Var3[i] = -32768;
            Var4[i] = -1;
            Var5[i] = -32768;
            Var6[i] = 0;
            Var7[i] = 0;
            Var8[i] = 0;
            Var9[i] = -1;
            Var10[i] = -1;
            Var11[i] = -1;
            Var12[i] = -1;
            Var13[i] = 0;
            Var14[i] = 0;
            Var15[i] = 0;
            Var16[i] = 0;
            Var17[i] = 0;
            Var18[i] = 0;
            Var19[i] = 0;
            Var20[i] = 0;
            Var21[i] = 0;
            Var22[i] = -32768;
            Var23[i] = -32768;
            Var24[i] = -32768;
            Var25[i] = -32768;
        }

        PCVar3[1] = GameInfo->TeamInfo[0].Name;
        PCVar3[2] = GameInfo->TeamInfo[1].Name;
        PCVar3[3] = GameInfo->TeamInfo[FootballTeam].Name;
        PCVar3[4] = TitleString;

        TacticCreation = Football_GetTacticData(FootballTeam);

        if (!YourTeam) {
            Var1[4] = -1;
            Var1[5] = -1;
            Var1[6] = -32768;
            Var1[8] = 0;
            Var1[9] = 0;
            Var1[15] = 0;
            Display = 2;
        } else if (GameInfo->TeamInfo[FootballTeam].TacticNumber < 40) {
            Var1[4] = Tactic2FormationTextNo(GameInfo->TeamInfo[FootballTeam].TacticNumber);
            Var1[5] = Tactic2StyleTextNo(GameInfo->TeamInfo[FootballTeam].TacticNumber);
            Var1[6] = -32768;
            Var1[8] = 0;
            Var1[9] = 1;
            Var1[15] = 1;
        } else {
            Var1[4] = 1312;
            Var1[5] = -1;
            Var1[6] = GameInfo->TeamInfo[FootballTeam].TacticNumber - 39;
            Var1[8] = 1;
            Var1[9] = 0;
            Var1[15] = 1;
        }

        if (GameInfo->PlayOptions.WindCondition == 1) {
            Var1[18] = 0;
            Var1[19] = 0;
            Var1[20] = 0;
            if (!Football_SubstitutionsAllowed) {
                Var1[21] = 2;
            } else {
                Var1[21] = 0;
            }
            Var1[22] = 0;
            Var1[23] = 0;
        } else {
            Var1[18] = 2;
            Var1[19] = 2;
            Var1[20] = 2;
            Var1[21] = 2;
            Var1[22] = 2;
            Var1[23] = 2;
        }

        RightPanelViewing = 1;

        if (!Check.Captain) {
            Var1[10] = 979;
            Var1[11] = 1;
        } else if (!Check.PenTaker) {
            Var1[10] = 980;
            Var1[11] = 1;
        } else if (!Check.FrkTaker) {
            Var1[10] = 982;
            Var1[11] = 1;
        } else if (!Check.CornTaker) {
            Var1[10] = 983;
            Var1[11] = 1;
        } else if (!Check.FullTeam) {
            Var1[10] = 1816;
            Var1[11] = 1;
        } else if (!Check.Keeper) {
            Var1[10] = 908;
            Var1[11] = 1;
        } else {
            Var1[10] = -1;
            Var1[11] = 0;
            Var1[18] = 0;
            Var1[19] = 0;
            Var1[20] = 0;
            Var1[22] = 0;
            Var1[23] = 0;
            if (GameInfo->PlayOptions.WindCondition == 1) {
                Var1[21] = Var1[21];    // guess
            } else {
                Var1[21] = 0;
            }
            RightPanelViewing = 0;
        }

        for (i = 0; i < GameInfo->PlayOptions.NumAvailableSubs + 11; i++) {
            if (!YourTeam && i >= 11) {
                Var1[12] = 0;
                Var1[13] = -1;
                Var1[14] = 1;
            } else if (GameInfo->PlayOptions.WindCondition == 1 && i >= 11) {
                Var1[12] = 0;
                Var1[13] = -1;
                Var1[14] = 0;
                break;
            } else if ((!Football_SubstitutionsAllowed || GameInfo->PlayOptions.WindCondition == 1) && i >= 11) {
                Var1[12] = 1;
                Var1[13] = 1332;
                Var1[14] = 0;
                break;
            } else {
                Var1[12] = 0;
                Var1[13] = -1;
                Var1[14] = 1;
            }

            PlayerNumber = Football_GetPlayerInPosition(FootballTeam, i);
            Football_GetPlayerMatchRecord(&Record, FootballTeam, PlayerNumber);

            if (PlayerOn == PlayerNumber || PlayerOff == PlayerNumber) {
                Var13[i] = 8;
            } else {
                Var13[i] = 0;
            }

            Var2[i] = GameInfo->TeamInfo[FootballTeam].PlayerInfo[PlayerNumber].PlayerType;
            Var3[i] = GameInfo->TeamInfo[FootballTeam].PlayerInfo[PlayerNumber].Stats.Shirt;
            PCVar1[i] = Football_PlayerSurname(FootballTeam, PlayerNumber);
            Var4[i] = PlayerNumber + FootballTeam * 16;
            Var5[i] = Record.Performance;

            if (Record.Goals != 0) {
                sprintf(Goals[i], "(%d)", Record.Goals);
                PCVar2[i] = Goals[i];
            } else {
                PCVar2[i] = "";
            }

            if (Record.Cards == 1) {
                Var6[i] = 3;
            } else if (Record.Cards == 2) {
                Var6[i] = 3;
                Var7[i] = 2;
            } else if (Record.Cards == 3) {
                Var7[i] = 2;
            }

            if (Football_IsPlayerInjured(FootballTeam, PlayerNumber) == 1) {
                Var7[i] = 5;
            } else if (Football_IsPlayerInjured(FootballTeam, PlayerNumber) > 1) {
                Var7[i] = 4;
            }

            if (Display == 0) {
                Var1[7] = 1814;

                if (i < 11) {
                    if (TacticCreation[i].Cross == 1) {
                        Var18[i] = 6;
                    } else if (TacticCreation[i].Cross == 2) {
                        Var18[i] = 12;
                    } else {
                        Var18[i] = 0;
                    }

                    if (TacticCreation[i].ShootOnSight == 1) {
                        Var19[i] = 7;
                    } else if (TacticCreation[i].ShootOnSight == 2) {
                        Var19[i] = 13;
                    } else {
                        Var19[i] = 0;
                    }

                    if (TacticCreation[i].LongBall) {
                        Var20[i] = 8;
                    } else {
                        Var20[i] = 0;
                    }

                    if (TacticCreation[i].PlayerToFeed >= 0) {
                        Var21[i] = 14;
                    } else if (TacticCreation[i].FeedAreaX >= 0) {
                        Var21[i] = 9;
                    } else {
                        Var21[i] = 0;
                    }
                }
            } else if (Display == 1) {
                Var1[7] = 1815;

                if (Football_IsPlayerCaptain(FootballTeam, PlayerNumber)) {
                    Var18[i] = 10;
                    Var9[i] = -1;
                    if (ChangeCap == TRUE) {
                        Var14[i] = 8;
                    }
                }

                if (Football_IsPlayerCornerTaker(FootballTeam, PlayerNumber)) {
                    Var19[i] = 11;
                    Var10[i] = -1;
                    if (ChangeCnr == TRUE) {
                        Var15[i] = 8;
                    }
                }

                if (Football_IsPlayerPenaltyTaker(FootballTeam, PlayerNumber)) {
                    Var20[i] = 16;
                    Var11[i] = -1;
                    if (ChangePen == TRUE) {
                        Var16[i] = 8;
                    }
                }

                if (Football_IsPlayerDirectFreeKickTaker(FootballTeam, PlayerNumber)) {
                    Var21[i] = 15;
                    Var12[i] = -1;
                    if (ChangeFrk == TRUE) {
                        Var17[i] = 8;
                    }
                }

                Var8[i] = 0;
            } else {
                Var1[7] = 536;

                if (i == 0) {
                    Var22[0] = 1600;
                    Var23[0] = 689;
                    Var24[0] = 688;
                    Var25[0] = 684;
                } else if (Football_PlayerHasPlayed(FootballTeam, PlayerNumber)) {
                    Var22[i] = Record.Condition + 100;
                    Var23[i] = Record.Involvement;
                    Var24[i] = Record.WorkRate;
                    Var25[i] = Record.TimeOff - Record.TimeOn;
                } else {
                    Var22[i] = -32768;
                    Var23[i] = -32768;
                    Var24[i] = -32768;
                    Var25[i] = -32768;
                }
            }
        }

        if (MakeASub == TRUE) {
            sprintf(format_str, "%s", GetTextAddr(693));
            sprintf(Message, format_str, Football_PlayerSurname(FootballTeam, PlayerOn),
                    Football_PlayerSurname(FootballTeam, PlayerOff));
            PCVar3[0] = Message;
            Var1[0] = 1;
            Var1[1] = 1365;
            Var1[2] = 1366;
        } else {
            PCVar3[0] = "";
            Var1[0] = 0;
            Var1[1] = -1;
            Var1[2] = -1;
        }

        for (i = 0; i < 15; i++) {
            for (j = 0; j < 18; j++) {
                PlayerPositions[i][j] = -1;
                OverlayPositions[i][j] = -1;
            }
        }

        TacticCreation = Football_GetTacticData(FootballTeam);
        for (pos = 1; pos < 11; pos++) {
            col = TacticCreation[pos].HoldX;
            row = TacticCreation[pos].HoldY;

            PlayerNumber = Football_GetPlayerInPosition(FootballTeam, pos);
            if (Football_IsPlayerOnPitch(FootballTeam, PlayerNumber)) {
                PlayerPositions[col][row] = PlayerNumber;
            }
        }

        if (OverlayTactics == TRUE) {
            TacticCreation = Football_GetTacticData(OverlayTeam);
            for (pos = 1; pos < 11; pos++) {
                col = TacticCreation[pos].HoldX;
                row = TacticCreation[pos].HoldY;

                PlayerNumber = Football_GetPlayerInPosition(OverlayTeam, pos);
                if (Football_IsPlayerOnPitch(OverlayTeam, PlayerNumber)) {
                    OverlayPositions[col][row] = PlayerNumber;
                }
            }
        }

        PM_MenuDraw();
    } while (PM_MenuLoop() != 1);

    PM_MenuUninit();
}
