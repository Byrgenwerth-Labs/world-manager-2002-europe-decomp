// play.c -- the days with matches: the teams and players that go into a match, the match itself, and what comes of it

#include "common.h"

extern short Stats[6][6];
extern short DayNo;
short RainTable[9][12] = {
    { 4, 6, 9, 12, 20, 50, 100, 100, 50, 20, 8, 4 },
    { 3, 5, 8, 10, 10, 20, 60, 60, 30, 10, 5, 3 },
    { 10, 15, 20, 30, 50, 200, 300, 200, 100, 50, 20, 10 },
    { 4, 6, 9, 12, 20, 50, 100, 100, 50, 20, 8, 4 },
    { 10, 15, 20, 30, 50, 200, 300, 200, 100, 50, 20, 10 },
    { 4, 6, 9, 12, 20, 50, 100, 100, 50, 20, 8, 4 },
    { 10, 15, 20, 30, 50, 200, 300, 200, 100, 50, 20, 10 },
    { 10, 15, 20, 30, 50, 200, 300, 200, 100, 50, 20, 10 },
    { 4, 6, 9, 12, 20, 50, 100, 100, 50, 20, 8, 4 }
};
short WindTable[9][12] = {
    { 6, 9, 12, 20, 50, 100, 100, 50, 20, 8, 4, 4 },
    { 5, 8, 10, 10, 20, 60, 60, 30, 10, 5, 3, 3 },
    { 15, 20, 30, 50, 200, 300, 200, 100, 50, 20, 10, 10 },
    { 6, 9, 12, 20, 50, 100, 100, 50, 20, 8, 4, 4 },
    { 15, 20, 30, 50, 200, 300, 200, 100, 50, 20, 10, 10 },
    { 6, 9, 12, 20, 50, 100, 100, 50, 20, 8, 4, 4 },
    { 15, 20, 30, 50, 200, 300, 200, 100, 50, 20, 10, 10 },
    { 15, 20, 30, 50, 200, 300, 200, 100, 50, 20, 10, 10 },
    { 6, 9, 12, 20, 50, 100, 100, 50, 20, 8, 4, 4 }
};
short FatigueAdjuster[9] = { 90, 90, 75, 30, 60, 50, 75, 75, 75 };
EnterGameInfoT *Enter;

/*
================
SetupTrainingGame

Prepares a match of the squad against itself, TrainingTeamA[] against TrainingTeamB[], in the best weather and without a crowd, and starts it. It is
always shown.
================
*/
void SetupTrainingGame(void)
{
    short player;
    short loop;
    short DesignNum;
    TeamKitInfoT *the_kit[2];
    TeamInfoT *Teams;
    EnterGameInfoT *Info;

    Enter = CreateEnterInfo();
    Teams = Enter->TeamInfo;

    goals[0] = 0;
    goals[1] = 0;
    pengoals[0] = 0;
    pengoals[1] = 0;
    oldgoals[0] = 0;
    oldgoals[1] = 0;
    ExtraTime = 0;
    AwayGoals = 0;
    Penalties = 0;
    SuddenDeath = 0;

    Teams[0].OldGoals = oldgoals[0];
    Teams[1].OldGoals = oldgoals[1];
    Enter->PlayOptions.NumAvailableSubs = 5;
    Enter->PlayOptions.NumSubstitutionsAllowed = 5;
    Enter->PlayOptions.ExtraTime = OFF;
    Enter->PlayOptions.Penalties = OFF;
    Enter->PlayOptions.GoldenGoals = OFF;
    Enter->PlayOptions.AwayGoalsRule = OFF;
    Enter->PlayOptions.PitchCondition = PITCH_COND_PERFECT;
    Enter->PlayOptions.DurationMinutes = 5;
    Enter->PlayOptions.RefereeStats.Vision = RefereeStats[0].Vision;
    Enter->PlayOptions.RefereeStats.Aggression = RefereeStats[0].Aggression;
    Enter->PlayOptions.RefereeStats.Bias = RefereeStats[0].Bias;

    Enter->LookOptions.StadiumInfo.StadiumLevel[0] = 3;
    Enter->LookOptions.StadiumInfo.StadiumLevel[1] = 3;
    Enter->LookOptions.StadiumInfo.StadiumLevel[2] = 3;
    Enter->LookOptions.StadiumInfo.StadiumLevel[3] = 3;
    Enter->LookOptions.StadiumInfo.CrowdLevel = CROWD_LVL_NONE;
    Enter->LookOptions.PitchPattern = PITCH_PAT_CIRCULAR;
    Enter->PlayOptions.RainCondition = 0;
    Enter->PlayOptions.WindCondition = 1;
    Enter->PlayOptions.WindDirection = 0;
    Enter->LookOptions.StadiumInfo.TimeOfDay = 0;

    for (player = 0; player < 16; player++) {
        StatBuffer[0][player].PlayerNo = -1;
    }
    for (player = 0; player < 16; player++) {
        CreateBufferItem(TrainingTeamA[player], 0, player, -1, 0, 0, 0);
    }
    CreateTrainingTeamBuffer(0, 0, -1);
    for (player = 0; player < 16; player++) {
        StatBuffer[1][player].PlayerNo = -1;
    }
    for (player = 0; player < 16; player++) {
        CreateBufferItem(TrainingTeamB[player], 1, player, -1, 0, 0, 0);
    }
    CreateTrainingTeamBuffer(0, 1, -1);
    CopyTacticsToGameInfo(Enter, 0, 0);

    Info = GetEnterInfo();
    sprintf(Info->TeamInfo[0].Name, "%s %s", PMW_GetInternationalTeamName(Base), GetTextAddr(740));
    sprintf(Info->TeamInfo[1].Name, "%s %s", PMW_GetInternationalTeamName(Base), GetTextAddr(741));
    Enter->TeamInfo[0].TacticNumber = 40;
    Enter->TeamInfo[1].TacticNumber = 40;
    Teams = &Info->TeamInfo[0];
    for (loop = 0; loop < 16; loop++) {
        if (StatBuffer[0][loop].PlayerNo >= 0) {
            RemoveAccentsIfNecessary_strcpy(Teams->PlayerInfo[loop].Name, PMW_GetPlayerSurnameStr(StatBuffer[0][loop].PlayerNo));
            Teams->PlayerInfo[loop].PlayerType = GetRealPosition(StatBuffer[0][loop].PlayerNo);
        }
    }
    Teams = &Info->TeamInfo[1];
    for (loop = 0; loop < 16; loop++) {
        if (StatBuffer[1][loop].PlayerNo >= 0) {
            RemoveAccentsIfNecessary_strcpy(Teams->PlayerInfo[loop].Name, PMW_GetPlayerSurnameStr(StatBuffer[1][loop].PlayerNo));
            Teams->PlayerInfo[loop].PlayerType = GetRealPosition(StatBuffer[1][loop].PlayerNo);
        }
    }

    Info->TeamInfo[0].KitInfoNumber = GetTeamDesign(0, 0, 0, &DesignNum);
    the_kit[0] = ReturnKitInfo(Info->TeamInfo[0].KitInfoNumber, DesignNum);
    Info->TeamInfo[0].PrimaryShirtCols[0] = KitBallColours2001[the_kit[0]->ShirtCols[0]];
    Info->TeamInfo[0].PrimaryShirtCols[1] = KitBallColours2001[ReturnSecondShirtColourOrFirstShortColourDependingUponShirtDesign(the_kit[0])];
    Info->TeamInfo[0].DesignedKit = DesignedKits[DesignNum];
    Info->TeamInfo[1].KitInfoNumber = GetTeamDesign(0, 0, 1, &DesignNum);
    the_kit[1] = ReturnKitInfo(Info->TeamInfo[1].KitInfoNumber, DesignNum);
    Info->TeamInfo[1].PrimaryShirtCols[0] = KitBallColours2001[the_kit[1]->ShirtCols[0]];
    Info->TeamInfo[1].PrimaryShirtCols[1] = KitBallColours2001[ReturnSecondShirtColourOrFirstShortColourDependingUponShirtDesign(the_kit[1])];
    Info->TeamInfo[1].DesignedKit = DesignedKits[DesignNum];
    Info->TeamInfo[0].KeeperColourIfDifferent = GetKeeperColour(the_kit[0], the_kit[1], 0);
    Info->TeamInfo[1].KeeperColourIfDifferent = GetKeeperColour(the_kit[0], the_kit[1], 1);

    PredictType = 1;
    Football_SetupTacticData(0);
    Football_SetupTacticData(1);
    if (Predict_HourGlassOn) {
        HourGlass(0);
        Predict_HourGlassOn = 0;
    }
    GameMode = 0;
    GameOption = 2;
    Info->PlayOptions.GameOption = 2;
    WentToGame = 0;
    PS22001ScannerQWatch = 2;
    Info->PlayOptions.GameOption = 2;
    straws_temp_go_to_watch_game_function();
}

/*
================
SetupMatch

Prepares a match, MatchSlot in FixtureInfo[]: whether it can go into extra time and penalties, the goals of the first leg, the stadium, how full it
is, the weather, and the teams, with a side for everybody whom the player doesn't manage
================
*/
void SetupMatch(short MatchSlot, short TempHome, short TempAway)
{
    short subs = 5;
    short subs_allowed = 5;
    short venue;    // BUG: nothing sets it. CreateStatBuffer() and what it calls don't use it
    short referee = 0;
    long TotalCapacity;
    TeamInfoT *Teams;
    short competition;    // our name
    short first_leg;      // our name

    Enter = CreateEnterInfo();
    Teams = Enter->TeamInfo;

    goals[0] = 0;
    goals[1] = 0;
    pengoals[0] = 0;
    pengoals[1] = 0;
    oldgoals[0] = 0;
    oldgoals[1] = 0;
    ExtraTime = 0;
    AwayGoals = 0;
    Penalties = 0;
    SuddenDeath = 0;

    competition = FixtureInfo[MatchSlot].Competition;
    switch (competition) {
    case FIXTURE_FRIENDLY:
    case FIXTURE_QUALIFIER:
    case FIXTURE_WORLDCUP_GROUP:
    case FIXTURE_PLAYOFF_LEG1:
        SuddenDeath = 0;
        ExtraTime = 0;
        Penalties = 0;
        AwayGoals = 0;
        break;
    case FIXTURE_PLAYOFF_LEG2:
        SuddenDeath = 0;
        ExtraTime = 1;
        Penalties = 1;
        AwayGoals = 0;
        first_leg = FindFixture(TempAway, TempHome, FIXTURE_PLAYOFF_LEG1);
        oldgoals[0] = FixtureInfo[first_leg].AwayScore;
        oldgoals[1] = FixtureInfo[first_leg].HomeScore;
        break;
    case FIXTURE_WORLDCUP_ROUND2:
    case FIXTURE_WORLDCUP_QUARTER:
    case FIXTURE_WORLDCUP_SEMI:
    case FIXTURE_WORLDCUP_FINAL:
        SuddenDeath = 0;
        ExtraTime = 1;
        Penalties = 1;
        AwayGoals = 0;
        break;
    }

    Teams[0].OldGoals = oldgoals[0];
    Teams[1].OldGoals = oldgoals[1];
    Enter->PlayOptions.NumAvailableSubs = subs;
    Enter->PlayOptions.NumSubstitutionsAllowed = subs_allowed;
    Enter->PlayOptions.ExtraTime = ExtraTime;
    Enter->PlayOptions.Penalties = Penalties;
    if (ExtraTime == 4) {
        Enter->PlayOptions.GoldenGoals = ON;
        SuddenDeath = 1;
    } else {
        Enter->PlayOptions.GoldenGoals = OFF;
    }
    Enter->PlayOptions.AwayGoalsRule = AwayGoals;
    Enter->PlayOptions.PitchCondition = PITCH_COND_PERFECT;
    Enter->PlayOptions.DurationMinutes = 5;
    Enter->PlayOptions.RefereeStats.Vision = RefereeStats[referee].Vision;
    Enter->PlayOptions.RefereeStats.Aggression = RefereeStats[referee].Aggression;
    Enter->PlayOptions.RefereeStats.Bias = RefereeStats[referee].Bias;
    PM2000_CheckMultitaskPredictStatus();

    if (FixtureInfo[MatchSlot].Venue) {
        Enter->LookOptions.StadiumInfo.StadiumLevel[0] = 3;
        Enter->LookOptions.StadiumInfo.StadiumLevel[1] = 3;
        Enter->LookOptions.StadiumInfo.StadiumLevel[2] = 3;
        Enter->LookOptions.StadiumInfo.StadiumLevel[3] = 3;
        Enter->LookOptions.PitchPattern = PITCH_PAT_CIRCULAR;
    } else {
        Enter->LookOptions.StadiumInfo.StadiumLevel[0] = 3;
        Enter->LookOptions.StadiumInfo.StadiumLevel[1] = 3;
        Enter->LookOptions.StadiumInfo.StadiumLevel[2] = 3;
        Enter->LookOptions.StadiumInfo.StadiumLevel[3] = 3;
        Enter->LookOptions.PitchPattern = TempHome % 3;
    }

    if (FixtureInfo[MatchSlot].Venue) {
        Enter->LookOptions.StadiumInfo.CrowdLevel = CROWD_LVL_FULL;
    } else {
        TotalCapacity = GetNorthCapacity(TempHome) + GetEastCapacity(TempHome) + GetSouthCapacity(TempHome) + GetWestCapacity(TempHome);
        TotalCapacity *= 100000;
        if (TotalCapacity == 0) {
            TotalCapacity = 1000;
        }
        if (MatchAttendance * 100 / TotalCapacity > 87) {
            Enter->LookOptions.StadiumInfo.CrowdLevel = CROWD_LVL_FULL;
        } else if (MatchAttendance * 100 / TotalCapacity > 62) {
            Enter->LookOptions.StadiumInfo.CrowdLevel = CROWD_LVL_MED;
        } else if (MatchAttendance * 100 / TotalCapacity > 37) {
            Enter->LookOptions.StadiumInfo.CrowdLevel = CROWD_LVL_LOW;
        } else {
            Enter->LookOptions.StadiumInfo.CrowdLevel = CROWD_LVL_NONE;
        }
    }

    Enter->PlayOptions.RainCondition = 0;
    Enter->PlayOptions.WindCondition = 0;
    Enter->PlayOptions.WindDirection = rand() % 4096;
    if (Day == 0 || Day == 1) {
        Enter->LookOptions.StadiumInfo.TimeOfDay = 0;
    } else {
        Enter->LookOptions.StadiumInfo.TimeOfDay = 1;
    }

    GetSquad(TempHome);
    if (GetClubControl(TempHome) == 0) {
        if (FixtureInfo[MatchSlot].Competition == FIXTURE_TRAINING && DayNo >= FirstDay) {
            PickSide(TempHome, 5, 2, FixtureInfo[MatchSlot].Competition);
        } else {
            PickSide(TempHome, 5, 1, FixtureInfo[MatchSlot].Competition);
        }
    } else {
        PickSpareShirts(TempHome, 5, 1, FixtureInfo[MatchSlot].Competition);
    }
    CreateStatBuffer(TempHome, TempAway, 0, venue, 5, FixtureInfo[MatchSlot].Competition);
    AgeSuspensions(TempHome);

    GetSquad(TempAway);
    if (GetClubControl(TempAway) == 0) {
        if (FixtureInfo[MatchSlot].Competition == FIXTURE_TRAINING && DayNo >= FirstDay) {
            PickSide(TempAway, 5, 2, FixtureInfo[MatchSlot].Competition);
        } else {
            PickSide(TempAway, 5, 1, FixtureInfo[MatchSlot].Competition);
        }
    } else {
        PickSpareShirts(TempAway, 5, 1, FixtureInfo[MatchSlot].Competition);
    }
    CreateStatBuffer(TempAway, TempHome, 1, venue, 5, FixtureInfo[MatchSlot].Competition);
    AgeSuspensions(TempAway);
    CopyTacticsToGameInfo(Enter, TempHome, TempAway);
}

/*
================
PlayMatch

Plays a match that SetupMatch() has prepared: one with a team of the player is shown (WentToGame is 1 then), the others are worked out by
PredictMatchControl()
================
*/
void PlayMatch(short HomeTeam, short AwayTeam, short Competition, short Record)
{
    short gonegame;
    short loop;
    EnterGameInfoT *Info;
    short manager;
    short DesignNum;
    TeamKitInfoT *the_kit[2];
    TeamInfoT *Teams;    // our name

    Info = GetEnterInfo();
    PM2000_CheckMultitaskPredictStatus();
    strcpy(Info->TeamInfo[0].Name, PMW_GetInternationalTeamName(HomeTeam));
    strcpy(Info->TeamInfo[1].Name, PMW_GetInternationalTeamName(AwayTeam));
    Teams = &Info->TeamInfo[0];
    for (loop = 0; loop < 16; loop++) {
        if (StatBuffer[0][loop].PlayerNo >= 0) {
            RemoveAccentsIfNecessary_strcpy(Teams->PlayerInfo[loop].Name, PMW_GetPlayerSurnameStr(StatBuffer[0][loop].PlayerNo));
            Teams->PlayerInfo[loop].PlayerType = GetRealPosition(StatBuffer[0][loop].PlayerNo);
        }
    }
    Teams = &Info->TeamInfo[1];
    for (loop = 0; loop < 16; loop++) {
        if (StatBuffer[1][loop].PlayerNo >= 0) {
            RemoveAccentsIfNecessary_strcpy(Teams->PlayerInfo[loop].Name, PMW_GetPlayerSurnameStr(StatBuffer[1][loop].PlayerNo));
            Teams->PlayerInfo[loop].PlayerType = GetRealPosition(StatBuffer[1][loop].PlayerNo);
        }
    }

    Info->TeamInfo[0].KitInfoNumber = GetTeamDesign(HomeTeam, AwayTeam, 0, &DesignNum);
    the_kit[0] = ReturnKitInfo(Info->TeamInfo[0].KitInfoNumber, DesignNum);
    Info->TeamInfo[0].PrimaryShirtCols[0] = KitBallColours2001[the_kit[0]->ShirtCols[0]];
    Info->TeamInfo[0].PrimaryShirtCols[1] = KitBallColours2001[ReturnSecondShirtColourOrFirstShortColourDependingUponShirtDesign(the_kit[0])];
    Info->TeamInfo[0].DesignedKit = DesignedKits[DesignNum];
    Info->TeamInfo[1].KitInfoNumber = GetTeamDesign(HomeTeam, AwayTeam, 1, &DesignNum);
    the_kit[1] = ReturnKitInfo(Info->TeamInfo[1].KitInfoNumber, DesignNum);
    Info->TeamInfo[1].PrimaryShirtCols[0] = KitBallColours2001[the_kit[1]->ShirtCols[0]];
    Info->TeamInfo[1].PrimaryShirtCols[1] = KitBallColours2001[ReturnSecondShirtColourOrFirstShortColourDependingUponShirtDesign(the_kit[1])];
    Info->TeamInfo[1].DesignedKit = DesignedKits[DesignNum];
    Info->TeamInfo[0].KeeperColourIfDifferent = GetKeeperColour(the_kit[0], the_kit[1], 0);
    Info->TeamInfo[1].KeeperColourIfDifferent = GetKeeperColour(the_kit[0], the_kit[1], 1);
    PM2000_CheckMultitaskPredictStatus();

    gonegame = 0;
    PredictType = 1;
    if (GetClubControl(HomeTeam) + GetClubControl(AwayTeam) != 0) {
        if (Info->TeamInfo[0].HumanManaged == OFF) {
            manager = FindManager(HomeTeam);
            NewTacticCreation(0, GetTactic(manager), GetPersonalityStat(manager, STAT_AGGRESSION) / 2,
                    GetPersonalityStat(manager, STAT_INTELLIGENCE) / 2, GetPhysicalStat(manager, STAT_COMPOSURE) / 2, 1, -1);
        } else {
            Football_SetupTacticData(0);
        }
        if (Info->TeamInfo[1].HumanManaged == OFF) {
            manager = FindManager(AwayTeam);
            NewTacticCreation(1, GetTactic(manager), GetPersonalityStat(manager, STAT_AGGRESSION) / 2,
                    GetPersonalityStat(manager, STAT_INTELLIGENCE) / 2, GetPhysicalStat(manager, STAT_COMPOSURE) / 2, 0, -1);
        } else {
            Football_SetupTacticData(1);
        }
        if (Predict_HourGlassOn) {
            HourGlass(0);
            Predict_HourGlassOn = 0;
        }
        GameMode = 0;
        GameOption = 1;
        Info->PlayOptions.GameOption = 1;
        straws_temp_go_to_watch_game_function();
        gonegame = 1;
    }

    if (gonegame == 0) {
        if (Info->TeamInfo[0].HumanManaged == OFF) {
            manager = FindManager(HomeTeam);
            NewTacticCreation(0, GetTactic(manager), GetPersonalityStat(manager, STAT_AGGRESSION) / 2,
                    GetPersonalityStat(manager, STAT_INTELLIGENCE) / 2, GetPhysicalStat(manager, STAT_COMPOSURE) / 2, 1, 0);
        } else {
            Football_SetupTacticData(0);
        }
        if (Info->TeamInfo[1].HumanManaged == OFF) {
            manager = FindManager(AwayTeam);
            NewTacticCreation(1, GetTactic(manager), GetPersonalityStat(manager, STAT_AGGRESSION) / 2,
                    GetPersonalityStat(manager, STAT_INTELLIGENCE) / 2, GetPhysicalStat(manager, STAT_COMPOSURE) / 2, 0, 0);
        } else {
            Football_SetupTacticData(1);
        }
        GameMode = 1;
        PredictMatchControl(HomeTeam, AwayTeam, Competition, ExtraTime, SuddenDeath, Penalties, Record);
    }

    WentToGame = 0;
    if (PredictType == 0 || gonegame) {
        WentToGame = 1;
    }
}

/*
================
PlayDay

Plays the first match of today that hasn't been played, and enters what came of it: the score, the winner of a penalty shootout, and who goes on in
the World Cup or qualifies for it. The number of the match goes into TempSlot. Returns 1, or 0 when there is none left.
================
*/
short PlayDay(short *TempSlot)
{
    short slot;
    short i;
    short temphome;
    short tempaway;
    short played;
    ExitGameInfoT *Info;
    short stop;    // our name. It is never anything but 0

    played = 0;
    Info = GetExitInfo();
    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate == DayNo && FixtureInfo[slot].HomeScore == SCORE_NONE && FixtureInfo[slot].AwayScore == SCORE_NONE) {
            stop = 0;
            if (FixtureInfo[slot].Competition < FIXTURE_FRIENDLY) {
                continue;
            }
            if (FixtureInfo[slot].Venue == 255) {    // BUG: Venue has one bit, so this is never so
                continue;
            }
            temphome = FixtureInfo[slot].HomeTeam;
            tempaway = FixtureInfo[slot].AwayTeam;
            if (tempaway < 0) {
                printf("illegal team on DayNo: '%d'\n", FixtureInfo[slot].FixtureDate);
                DebugEscape();
            }

            SetupMatch(slot, temphome, tempaway);
            ScaleStats(STAT_KEEPING);
            ScaleStats(STAT_PASSING);
            ScaleStats(STAT_HEADING);
            ScaleStats(STAT_SHOOTING);
            ScaleStats(STAT_TACKLING);
            ScaleStats(STAT_CONTROL);
            PlayMatch(temphome, tempaway, FixtureInfo[slot].Competition, 0);

            goals[0] = Info->TeamReturn[0].Goals;
            pengoals[0] = Info->TeamReturn[0].PenGoals;
            goals[1] = Info->TeamReturn[1].Goals;
            pengoals[1] = Info->TeamReturn[1].PenGoals;
            if (pengoals[0] + pengoals[1] > 0) {
                PenaltyWinners[PenaltyGame].Slot = slot;
                if (pengoals[0] > pengoals[1]) {
                    PenaltyWinners[PenaltyGame].Team = 0;
                } else {
                    PenaltyWinners[PenaltyGame].Team = 1;
                }
                PenaltyGame++;
            }
            FixtureInfo[slot].HomeScore = goals[0];
            FixtureInfo[slot].AwayScore = goals[1];
            if (pengoals[1] != pengoals[0]) {
                FixtureInfo[slot].Penalties = 1;
            }

            if (WentToGame) {
                if (GetClubControl(temphome) || GetClubControl(tempaway)) {
                    statflag.CameStraightFromMatch = 1;
                    statflag.ShowGraphs = 4;
                    do {
                        if (statflag.ShowGraphs == 0) {
                            DoMenu(Menu_M_MN31);
                        } else if (statflag.ShowGraphs == 2) {
                            DoMenu(Menu_M_MN2);
                        } else if (statflag.ShowGraphs == 3) {
                            DoMenu(Menu_M_MN18);
                        } else if (statflag.ShowGraphs == 1) {
                            DoMenu(Menu_M_MN8);
                        } else {
                            DoMenu(Menu_M_MN18);
                        }
                    } while (statflag.Exit == 0);
                    statflag.DejaVu = 0;
                }
            }

            AssessPostMatch(temphome, 0, FixtureInfo[slot].Competition, slot);
            AssessPostMatch(tempaway, 1, FixtureInfo[slot].Competition, slot);
            *TempSlot = slot;
            played++;
            if (stop) {
                played = 1000;
            }
            if (FixtureInfo[slot].Competition == FIXTURE_WORLDCUP_ROUND2) {
                for (i = 0; i < 8; i++) {
                    if (QuarterFinalists[i] < 0) {
                        break;
                    }
                }
                if (goals[0] + pengoals[0] > goals[1] + pengoals[1]) {
                    QuarterFinalists[i] = temphome;
                } else {
                    QuarterFinalists[i] = tempaway;
                }
            }
            if (FixtureInfo[slot].Competition == FIXTURE_WORLDCUP_QUARTER) {
                for (i = 0; i < 4; i++) {
                    if (SemiFinalists[i] < 0) {
                        break;
                    }
                }
                if (goals[0] + pengoals[0] > goals[1] + pengoals[1]) {
                    SemiFinalists[i] = temphome;
                } else {
                    SemiFinalists[i] = tempaway;
                }
            }
            if (FixtureInfo[slot].Competition == FIXTURE_WORLDCUP_SEMI) {
                for (i = 0; i < 2; i++) {
                    if (Finalists[i] < 0) {
                        break;
                    }
                }
                if (goals[0] + pengoals[0] > goals[1] + pengoals[1]) {
                    Finalists[i] = temphome;
                } else {
                    Finalists[i] = tempaway;
                }
            }
            if (FixtureInfo[slot].Competition == FIXTURE_PLAYOFF_LEG2) {
                for (i = 0; i < 14; i++) {
                    if (Qualifiers[i] < 0) {
                        break;
                    }
                }
                if (goals[0] + oldgoals[0] + pengoals[0] > goals[1] + oldgoals[1] + pengoals[1]) {
                    Qualifiers[i] = temphome;
                } else {
                    Qualifiers[i] = tempaway;
                }
            }
        }
        if (played) {
            return played;
        }
    }
    return 0;
}

/*
================
CreateStatBuffer

Fills StatBuffer[] and the EnterGameInfoT for one side of a match (Index 0 or 1): the eleven and the substitutes by their shirts, and the data of the
team
================
*/
void CreateStatBuffer(short Team, short Opponents, short Index, short Venue, short Subs, short Competition)
{
    short player;
    short subject;

    for (player = 0; player < 16; player++) {
        StatBuffer[Index][player].PlayerNo = -1;
    }
    for (player = 0; player < Subs + 11; player++) {
        for (subject = 0; subject < SquadSize; subject++) {
            if (GetShirt(Squad[subject]) == player + 1 && GetNationality(Squad[subject]) == Team) {
                CreateBufferItem(Squad[subject], Index, player, Competition, Venue, Team, Opponents);
                subject = SquadSize;
            }
        }
    }
    CreateTeamBuffer(Team, Index, Competition);
    if (GetNation(Team) == Base) {
        ExperienceEffect(Index, Team);
    }
}

/*
================
CreateTrainingTeamBuffer

The data of a side in a match of the squad against itself. Club and Competition aren't used.
================
*/
void CreateTrainingTeamBuffer(short Club, short TeamIndex, short Competition)
{
    TeamInfoT *Teams;

    Teams = &Enter->TeamInfo[TeamIndex];
    Teams->PenaltySkills = 63;
    Teams->FreeKickSkills = 63;
    Teams->CornerSkills = 63;
    Teams->TeamWork = 63;
    Teams->Captain = 1;
    Teams->PenaltyTaker = 9;
    Teams->FreeKickTaker = 7;
    Teams->CornerTaker = 7;
    Teams->HumanManaged = ON;
    Teams->OldGoals = 0;
}

/*
================
CreateTeamBuffer

The data of a side in a match: what it can do together, and the shirts of its captain and of those who take penalties, free kicks and corners. These
are the ones whom the player has chosen, if they play, otherwise the best in the team, who are kept as his choice.
================
*/
void CreateTeamBuffer(short Club, short TeamIndex, short Competition)
{
    short player;
    short temp;
    short best;
    short found;
    TeamInfoT *Teams;

    Teams = &Enter->TeamInfo[TeamIndex];
    Teams->PenaltySkills = GetPenaltySkills(Club);
    Teams->FreeKickSkills = GetFreeKickSkills(Club);
    Teams->CornerSkills = GetCornerSkills(Club);
    Teams->TeamWork = GetTeamWork(Club);

    found = 0;
    if (GetClubControl(Club) && Captain_PlayerNo != -1) {
        for (player = 0; player < SquadSize; player++) {
            if (GetShirt(Squad[player]) > 0 && GetShirt(Squad[player]) < 12 && Squad[player] == Captain_PlayerNo) {
                Teams->Captain = GetShirt(Squad[player]);
                found++;
            }
        }
    }
    PM2000_CheckMultitaskPredictStatus();
    if (found == 0) {
        NewCaptain(Club);
        player = FindCaptain(Club);
        if (player != -1) {
            player = GetShirt(player);
        } else {
            player = 1;
        }
        Teams->Captain = player;
    }

    best = 0;
    found = 0;
    if (GetClubControl(Club) && Penalty_PlayerNo != -1) {
        for (player = 0; player < SquadSize; player++) {
            if (GetShirt(Squad[player]) > 1 && GetShirt(Squad[player]) < 12 && Squad[player] == Penalty_PlayerNo) {
                Teams->PenaltyTaker = GetShirt(Squad[player]);
                found++;
            }
        }
    }
    PM2000_CheckMultitaskPredictStatus();
    if (found == 0) {
        for (player = 0; player < SquadSize; player++) {
            if (GetShirt(Squad[player]) > 0 && GetShirt(Squad[player]) < 12) {
                temp = GetPhysicalStat(Squad[player], STAT_COMPOSURE) + GetAbilityStat(Squad[player], STAT_DEADBALL);
                if (temp > best) {
                    best = temp;
                    Teams->PenaltyTaker = GetShirt(Squad[player]);
                    if (GetClubControl(Club)) {
                        Penalty_PlayerNo = Squad[player];
                    }
                }
            }
        }
    }

    best = 0;
    found = 0;
    if (GetClubControl(Club) && FreeKick_PlayerNo != -1) {
        for (player = 0; player < SquadSize; player++) {
            if (GetShirt(Squad[player]) > 1 && GetShirt(Squad[player]) < 12 && Squad[player] == FreeKick_PlayerNo) {
                Teams->FreeKickTaker = GetShirt(Squad[player]);
                found++;
            }
        }
    }
    PM2000_CheckMultitaskPredictStatus();
    if (found == 0) {
        for (player = 0; player < SquadSize; player++) {
            if (GetShirt(Squad[player]) > 0 && GetShirt(Squad[player]) < 12) {
                temp = GetAbilityStat(Squad[player], STAT_PASSING) + GetAbilityStat(Squad[player], STAT_DEADBALL);
                if (temp > best) {
                    best = temp;
                    Teams->FreeKickTaker = GetShirt(Squad[player]);
                    if (GetClubControl(Club)) {
                        FreeKick_PlayerNo = Squad[player];
                    }
                }
            }
        }
    }

    best = 0;
    found = 0;
    if (GetClubControl(Club) && Corner_PlayerNo != -1) {
        for (player = 0; player < SquadSize; player++) {
            if (GetShirt(Squad[player]) > 1 && GetShirt(Squad[player]) < 12 && Squad[player] == Corner_PlayerNo) {
                Teams->CornerTaker = GetShirt(Squad[player]);
                found++;
            }
        }
    }
    PM2000_CheckMultitaskPredictStatus();
    if (found == 0) {
        for (player = 0; player < SquadSize; player++) {
            if (GetShirt(Squad[player]) > 0 && GetShirt(Squad[player]) < 12) {
                temp = GetAbilityStat(Squad[player], STAT_PASSING) + GetAbilityStat(Squad[player], STAT_DEADBALL);
                if (temp > best) {
                    best = temp;
                    Teams->CornerTaker = GetShirt(Squad[player]);
                    if (GetClubControl(Club)) {
                        Corner_PlayerNo = Squad[player];
                    }
                }
            }
        }
    }

    Teams->HumanManaged = GetClubControl(Club);
    Teams->OldGoals = oldgoals[TeamIndex];
}

/*
================
ExperienceEffect

The experience of the best player lifts his part of the team, defence, midfield or attack: with less than 50 the stats of the others there rise to
that number, with more than 50 they gain a fifth of it as long as they are below it
================
*/
void ExperienceEffect(short TeamIndex, short Club)
{
    short player;
    short DefExp;
    short MidExp;
    short AttExp;
    TeamInfoT *Teams;
    PlrStatsT *Plr;

    DefExp = 0;
    MidExp = 0;
    AttExp = 0;
    Teams = Enter->TeamInfo;

    for (player = 0; player < 11; player++) {
        Plr = &Teams[TeamIndex].PlayerInfo[player].Stats;
        if (Plr->Position > 0 && Plr->Position < 5 && Plr->Experience > DefExp) {
            DefExp = Plr->Experience;
        }
        if (Plr->Position > 4 && Plr->Position < 10 && Plr->Experience > MidExp) {
            MidExp = Plr->Experience;
        }
        if (Plr->Position > 9 && Plr->Position < 13 && Plr->Experience > AttExp) {
            AttExp = Plr->Experience;
        }
    }

    DefExp = DefExp * 100 / 60;
    MidExp = MidExp * 100 / 60;
    AttExp = AttExp * 100 / 60;
    DefExp = DefExp * GetTeamWork(Club) / 60;
    DefExp = StatCheck(DefExp);
    MidExp = MidExp * GetTeamWork(Club) / 60;
    MidExp = StatCheck(MidExp);
    AttExp = AttExp * GetTeamWork(Club) / 60;
    AttExp = StatCheck(AttExp);

    for (player = 0; player < 11; player++) {
        Plr = &Teams[TeamIndex].PlayerInfo[player].Stats;
        if (Plr->Position > 0 && Plr->Position < 5) {
            if (DefExp < 50) {
                if (Plr->Intelligence < DefExp) {
                    Plr->Intelligence = DefExp;
                }
                if (Plr->Composure < DefExp) {
                    Plr->Composure = DefExp;
                }
                if (Plr->Power < DefExp) {
                    Plr->Power = DefExp;
                }
                if (Plr->Agility < DefExp) {
                    Plr->Agility = DefExp;
                }
                if (Plr->Vision < DefExp) {
                    Plr->Vision = DefExp;
                }
                if (Plr->Tackling < DefExp) {
                    Plr->Tackling = DefExp;
                }
            } else if (DefExp > 50) {
                if (Plr->Intelligence < DefExp) {
                    Plr->Intelligence += DefExp / 5;
                }
                if (Plr->Composure < DefExp) {
                    Plr->Composure += DefExp / 5;
                }
                if (Plr->Power < DefExp) {
                    Plr->Power += DefExp / 5;
                }
                if (Plr->Agility < DefExp) {
                    Plr->Agility += DefExp / 5;
                }
                if (Plr->Vision < DefExp) {
                    Plr->Vision += DefExp / 5;
                }
                if (Plr->Tackling < DefExp) {
                    Plr->Tackling += DefExp / 5;
                }
            }
        }
        if (Plr->Position > 4 && Plr->Position < 10) {
            if (MidExp < 50) {
                if (Plr->Intelligence < MidExp) {
                    Plr->Intelligence = MidExp;
                }
                if (Plr->Composure < MidExp) {
                    Plr->Composure = MidExp;
                }
                if (Plr->Power < MidExp) {
                    Plr->Power = MidExp;
                }
                if (Plr->Agility < MidExp) {
                    Plr->Agility = MidExp;
                }
                if (Plr->Vision < MidExp) {
                    Plr->Vision = MidExp;
                }
                if (Plr->Passing < MidExp) {
                    Plr->Passing = MidExp;
                }
            } else if (MidExp > 50) {
                if (Plr->Intelligence < MidExp) {
                    Plr->Intelligence += MidExp / 5;
                }
                if (Plr->Composure < MidExp) {
                    Plr->Composure += MidExp / 5;
                }
                if (Plr->Power < MidExp) {
                    Plr->Power += MidExp / 5;
                }
                if (Plr->Agility < MidExp) {
                    Plr->Agility += MidExp / 5;
                }
                if (Plr->Vision < MidExp) {
                    Plr->Vision += MidExp / 5;
                }
                if (Plr->Passing < MidExp) {
                    Plr->Passing += MidExp / 5;
                }
            }
        }
        if (Plr->Position > 9 && Plr->Position < 13) {
            if (AttExp < 50) {
                if (Plr->Intelligence < AttExp) {
                    Plr->Intelligence = AttExp;
                }
                if (Plr->Composure < AttExp) {
                    Plr->Composure = AttExp;
                }
                if (Plr->Power < AttExp) {
                    Plr->Power = AttExp;
                }
                if (Plr->Agility < AttExp) {
                    Plr->Agility = AttExp;
                }
                if (Plr->Vision < AttExp) {
                    Plr->Vision = AttExp;
                }
                if (Plr->Shooting < AttExp) {
                    Plr->Shooting = AttExp;
                }
            } else if (AttExp > 50) {
                if (Plr->Intelligence < AttExp) {
                    Plr->Intelligence += AttExp / 5;
                }
                if (Plr->Composure < AttExp) {
                    Plr->Composure += AttExp / 5;
                }
                if (Plr->Power < AttExp) {
                    Plr->Power += AttExp / 5;
                }
                if (Plr->Agility < AttExp) {
                    Plr->Agility += AttExp / 5;
                }
                if (Plr->Vision < AttExp) {
                    Plr->Vision += AttExp / 5;
                }
                if (Plr->Shooting < AttExp) {
                    Plr->Shooting += AttExp / 5;
                }
            }
        }

        Plr->Intelligence = StatCheck(Plr->Intelligence);
        Plr->Agility = StatCheck(Plr->Agility);
        Plr->Power = StatCheck(Plr->Power);
        Plr->Vision = StatCheck(Plr->Vision);
        Plr->Composure = StatCheck(Plr->Composure);
        Plr->Tackling = StatCheck(Plr->Tackling);
        Plr->Passing = StatCheck(Plr->Passing);
        Plr->Shooting = StatCheck(Plr->Shooting);
    }
}

/*
================
StatCheck

Keeps a stat between 1 and 99
================
*/
short StatCheck(short value)
{
    if (value < 1) {
        value = 1;
    }
    if (value > 99) {
        value = 99;
    }
    return value;
}

/*
================
AssessPostMatch

What a match does to the players of a side (Index 0 or 1): appearances, goals, experience, tiredness, cards with their bans, injuries. Much of it is
left from a game with clubs, where confidence, morale, training and team work counted; here nothing keeps them.
================
*/
void AssessPostMatch(short Club, short Index, short Competition, short Slot)
{
    short buffplayer;
    short performance;
    short player;
    short old;
    short HomeTeam;
    short AwayTeam;
    short morale_effect;
    short fitness;
    short training;
    short temp;
    TeamReturnT *Teams;
    TeamInfoT *TeamsEnter;
    PlayerRetInfoT *Plr;
    PlrStatsT *PlrEnter;

    HomeTeam = FixtureInfo[Slot].HomeTeam;
    AwayTeam = FixtureInfo[Slot].AwayTeam;
    Teams = &GetExitInfo()->TeamReturn[Index];
    TeamsEnter = Enter->TeamInfo;

    SetTeamWork(Club, GetTeamWork(Club) * 100 / 80);
    if (Competition != FIXTURE_TRAINING && Competition != FIXTURE_FRIENDLY) {
        PMW_FindHumanTeam();
    }

    temp = 0;
    if (goals[Index ^ 1] > goals[Index]) {
        temp = goals[Index ^ 1] - goals[Index];
        if (Club == HomeTeam) {
            fitness = GetDivision(AwayTeam) - GetDivision(Club);
            if (fitness > 0) {
                temp = (temp + temp) * fitness;
            }
        }
        if (Club == AwayTeam) {
            fitness = GetDivision(HomeTeam) - GetDivision(Club);
            if (fitness > 0) {
                temp *= fitness;
            }
        }
    }

    for (buffplayer = 0; buffplayer < 17; buffplayer++) {
        PM2000_CheckMultitaskPredictStatus();
        Plr = &Teams->PlayerRetInfo[buffplayer];
        PlrEnter = &TeamsEnter->PlayerInfo[buffplayer].Stats;    // BUG: always a player of the home team
        player = StatBuffer[Index][buffplayer].PlayerNo;
        if (player >= 0 && Plr->Performance) {
            if (GameMode == 1) {
                Plr->Performance = Plr->Performance * 125 / 100;
                if (Plr->Performance > 100) {
                    Plr->Performance = 100;
                }
            }
            if (GetClubControl(Club)) {
                SetOptimaRatings(player, Plr);
            }

            if (temp) {
                if (rand() % 100 > GetPersonalityStat(player, STAT_SPIRIT)) {
                    SetConfidence(player, GetConfidence(player) - rand() % (temp + 1));
                } else {
                    SetConfidence(player, GetConfidence(player) - rand() % (temp / 2 + 1));
                }
            }
            if (goals[Index ^ 1] == 0 && GetPosition(player) == POSITION_KEEPER && GetShirt(player) < 12) {
                SetGoals(player, GetGoals(player) + 1);
                SetConfidence(player, GetConfidence(player) + 1);
                if (GetClause8(player)) {
                    ChangeBalance(Club, -GetWage(player) * 25);
                    if (GetClubControl(Club)) {
                        Finance.Bonuses += GetWage(player) * 25;
                        Finance.Cum_Bonuses += GetWage(player) * 25;
                    }
                }
            }
            if (goals[Index ^ 1] > 2) {
                SetConfidence(player, GetConfidence(player) - (goals[Index ^ 1] - 2));
            }

            if (Competition != FIXTURE_TRAINING) {
                PM2000_CheckMultitaskPredictStatus();
                PM2000_CheckMultitaskPredictStatus();
                performance = GetPerformance(player) * GetApps(player);
                SetApps(player, GetApps(player) + 1);
                if (rand() % 25 == 0) {
                    SetExperience(player, GetExperience(player) + 1);
                }
                if (Teams->ManOfMatch == player && GetExperience(player) < 15) {
                    SetConfidence(player, GetConfidence(player) + 5);
                    SetExperience(player, GetExperience(player) + 1);
                }
                if (Index == 0) {
                    training = 10 - GetDivision(AwayTeam);
                } else {
                    training = 10 - GetDivision(AwayTeam);    // BUG: this side's own division. The opponents are HomeTeam
                }
                training /= 2;
                training = rand() % (training + 1);
                SetTraining(player, GetTraining(player) + training);
                performance += Plr->Performance;
                if (GetApps(player)) {
                    SetPerformance(player, performance / GetApps(player));
                } else {
                    SetPerformance(player, performance);
                }
                PM2000_CheckMultitaskPredictStatus();
                if (Plr->MatchRecord.Assists) {
                    SetConfidence(player, GetConfidence(player) + 1);
                }
                if (Plr->Goals) {
                    SetGoals(player, GetGoals(player) + Plr->Goals);
                    if (Plr->Goals > 2) {
                        SetReputation(player, GetReputation(player) + 1);
                        if (GetExperience(player) < 15) {
                            SetExperience(player, GetExperience(player) + 1);
                        }
                    }
                }
                PM2000_CheckMultitaskPredictStatus();

                if (Plr->Cards) {
                    performance = Plr->Cards;
                    printf("Fuuuuuuuuuuuuuuuuuuuuuuuuuuuuuck i am carded at club %d\n", Club);
                    SetSeasonDispoints(Club, GetSeasonDispoints(Club) + Plr->Cards);
                    if (Competition < 69 || Competition > 116) {
                        old = GetDisPoints(player);
                        if (performance == 1) {
                            SetDisPoints(player, GetDisPoints(player) + 1);
                            CheckCumulativeCards(player, old);
                        } else if (performance == 2) {
                            SetDisPoints(player, GetDisPoints(player) + 2);
                            if (GetSuspended(player) == 0 && GetBanWait(player) == 0) {
                                SetBanWait(player, 1);
                            }
                            SetSuspended(player, GetSuspended(player) + 1);
                            SetMessage(Club, -1, player, -1, -1, -1, -1, -1, 1, -1);
                            DoWaynesMessageBox(Make_Msg(91), 0, 2, Club, -1);
                            CheckCumulativeCards(player, old);
                        } else if (performance == 3) {
                            SetDisPoints(player, GetDisPoints(player) + 2);
                            if (GetSuspended(player) == 0 && GetBanWait(player) == 0) {
                                SetBanWait(player, 1);
                            }
                            SetSuspended(player, GetSuspended(player) + 3);
                            SetMessage(Club, -1, player, -1, -1, -1, -1, -1, 3, -1);
                            DoWaynesMessageBox(Make_Msg(92), 0, 2, Club, -1);
                            CheckCumulativeCards(player, old);
                        }
                    }
                }
                PM2000_CheckMultitaskPredictStatus();

                morale_effect = 63 - GetExperience(player);
                morale_effect = morale_effect / 20 + 2;
                if (goals[Index] > goals[Index ^ 1]) {
                    if (Plr->Goals) {
                        ChangeMorale(player, morale_effect * Plr->Goals);
                    }
                    if (PlrEnter->Shirt == 1 && goals[Index ^ 1] == 0) {
                        ChangeMorale(player, morale_effect);
                    }
                    if (PlrEnter->Position < 5 && PlrEnter->Position && goals[Index ^ 1] == 0) {
                        ChangeMorale(player, morale_effect);
                        SetConfidence(player, GetConfidence(player) + 1);
                    }
                    if (Plr->Performance > 37 && PlrEnter->Shirt < 11) {
                        ChangeMorale(player, morale_effect);
                        SetConfidence(player, GetConfidence(player) + 1);
                    }
                } else if (goals[Index] < goals[Index ^ 1]) {
                    if (Plr->Goals) {
                        ChangeMorale(player, -Plr->Goals * morale_effect);
                    }
                    if (Plr->Performance > 37) {
                        ChangeMorale(player, -1);
                        SetConfidence(player, GetConfidence(player) + 1);
                    }
                    if (Plr->Performance < 27) {
                        ChangeMorale(player, 1);
                        SetConfidence(player, GetConfidence(player) - 1);
                    }
                    ChangeMorale(player, (goals[Index] - goals[Index ^ 1]) * morale_effect);
                } else {
                    if (PlrEnter->Shirt == 1 && goals[Index ^ 1] == 0) {
                        ChangeMorale(player, morale_effect);
                    }
                    if (PlrEnter->Position < 5 && PlrEnter->Position && goals[Index ^ 1] == 0) {
                        ChangeMorale(player, morale_effect);
                    }
                    if (Plr->Performance < 27) {
                        ChangeMorale(player, -morale_effect);
                        SetConfidence(player, GetConfidence(player) - 1);
                    }
                }
                PM2000_CheckMultitaskPredictStatus();
            }

            SetMatchFitness(player, GetMatchFitness(player) + 10 + Plr->Tiredness);
            SetFitness(player, GetFitness(player) + Plr->Tiredness / 2);
            if (Plr->Tiredness) {
                PM2000_CheckMultitaskPredictStatus();
                performance = Plr->Tiredness;
                if (performance) {
                    performance = performance * (GetAge(player) * GetAge(player));
                    performance /= 100;
                    if (performance > 25) {
                        performance = 25;
                    }
                    if (performance) {
                        performance += rand() % performance;
                    }
                    performance = performance * FatigueAdjuster[Base] / 100;
                    performance /= 3;
                }
                SetFatigue(player, GetFatigue(player) + performance / 2);
            }
            if (Plr->Injury > 0) {
                if (Plr->Injury > 1) {
                    PlayerInjuriesGAME(player, Plr->Injury, Club);
                    printf("Aaaaaaaaaaaaaaaaaaaaaaaaaaargh i am injured at club %d\n", Club);
                }
                PM2000_CheckMultitaskPredictStatus();
            }
        }
    }

    if (Competition < FIXTURE_TRAINING) {
        PM2000_CheckMultitaskPredictStatus();
        PM2000_CheckMultitaskPredictStatus();
    }
}

/*
================
CheckCumulativeCards

Bans a player whose cards have just added up to 7, 12, 17 or 22 points, for 1, 2, 3 or 4 matches, and shows a message about it. OldTotal are his
points before the match.
================
*/
void CheckCumulativeCards(short Player, short OldTotal)
{
    short NewTotal;

    NewTotal = GetDisPoints(Player);
    if (OldTotal < 7 && NewTotal > 6) {
        if (GetSuspended(Player) == 0 && GetBanWait(Player) == 0) {
            SetBanWait(Player, 1);
        }
        SetSuspended(Player, GetSuspended(Player) + 1);
        SetMessage(GetClub(Player), -1, Player, -1, -1, -1, -1, -1, 1, 21);
        DoWaynesMessageBox(Make_Msg(90), 0, 2, GetClub(Player), -1);
    } else if (OldTotal < 12 && NewTotal > 11) {
        if (GetSuspended(Player) == 0 && GetBanWait(Player) == 0) {
            SetBanWait(Player, 1);
        }
        SetSuspended(Player, GetSuspended(Player) + 2);
        SetMessage(GetClub(Player), -1, Player, -1, -1, -1, -1, -1, 2, 36);
        DoWaynesMessageBox(Make_Msg(90), 0, 2, GetClub(Player), -1);
    } else if (OldTotal < 17 && NewTotal > 16) {
        if (GetSuspended(Player) == 0 && GetBanWait(Player) == 0) {
            SetBanWait(Player, 1);
        }
        SetSuspended(Player, GetSuspended(Player) + 3);
        SetMessage(GetClub(Player), -1, Player, -1, -1, -1, -1, -1, 3, 51);
        DoWaynesMessageBox(Make_Msg(90), 0, 2, GetClub(Player), -1);
    } else if (OldTotal < 22 && NewTotal > 21) {
        if (GetSuspended(Player) == 0 && GetBanWait(Player) == 0) {
            SetBanWait(Player, 1);
        }
        SetSuspended(Player, GetSuspended(Player) + 4);
        SetMessage(GetClub(Player), -1, Player, -1, -1, -1, -1, -1, 4, 66);
        DoWaynesMessageBox(Make_Msg(90), 0, 2, GetClub(Player), -1);
    }
}

/*
================
GetBiorythm

A player's form in percent, which goes up and down over the days (BioTable[]), the more the more experience he has
================
*/
char GetBiorythm(short Player)
{
    short start;
    short width;
    short index;

    start = GetPersonalityStats(Player);
    width = GetMorale(Player);
    if (width == 0) {
        width = 1;
    }
    index = (DayNo * 60 + start * 60) / width;
    while (index > 200) {
        index -= 200;
    }
    start = GetExperience(Player);
    return 100 - BioTable[index] * start / 126;
}

/*
================
GetFakeCaptain

Makes a new captain for a club and returns him
================
*/
short GetFakeCaptain(short Club)
{
    NewCaptain(Club);
    return FindCaptain(Club);
}

/*
================
GetFakePenaltyTaker

The best of the players with the shirts 2 to 11 for a penalty, -1 for a club that the player manages
================
*/
short GetFakePenaltyTaker(short Club)
{
    short player;
    short best;
    short found;
    short temp;    // our name

    best = 0;
    found = -1;
    for (player = 0; player < SquadSize; player++) {
        if (GetShirt(Squad[player]) > 1 && GetShirt(Squad[player]) < 12) {
            temp = GetPhysicalStat(Squad[player], STAT_COMPOSURE) + GetAbilityStat(Squad[player], STAT_DEADBALL) +
                    GetAbilityStat(Squad[player], STAT_SHOOTING);
            if (temp > best) {
                best = temp;
                if (GetClubControl(Club) == 0) {
                    found = Squad[player];
                }
            }
        }
    }
    return found;
}

/*
================
GetFakeCornerTaker

The best of the players with the shirts 2 to 11 for a corner, -1 for a club that the player manages
================
*/
short GetFakeCornerTaker(short Club)
{
    short player;
    short best;
    short found;
    short temp;    // our name

    best = 0;
    found = -1;
    for (player = 0; player < SquadSize; player++) {
        if (GetShirt(Squad[player]) > 1 && GetShirt(Squad[player]) < 12) {
            temp = GetAbilityStat(Squad[player], STAT_PASSING) + GetAbilityStat(Squad[player], STAT_DEADBALL);
            if (temp > best) {
                best = temp;
                if (GetClubControl(Club) == 0) {
                    found = Squad[player];
                }
            }
        }
    }
    return found;
}

/*
================
GetFakeFreeKick

The best of the players with the shirts 2 to 11 for a free kick, -1 for a club that the player manages
================
*/
short GetFakeFreeKick(short Club)
{
    short player;
    short best;
    short found;
    short temp;    // our name

    best = 0;
    found = -1;
    for (player = 0; player < SquadSize; player++) {
        if (GetShirt(Squad[player]) > 1 && GetShirt(Squad[player]) < 12) {
            temp = GetPhysicalStat(Squad[player], STAT_VISION) + GetAbilityStat(Squad[player], STAT_DEADBALL);
            if (temp > best) {
                best = temp;
                if (GetClubControl(Club) == 0) {
                    found = Squad[player];
                }
            }
        }
    }
    return found;
}

/*
================
ScaleStats

Lifts one stat of everybody in a match by the same factor, so that the best player on the pitch has 95. Stat is one of STAT_KEEPING to STAT_CONTROL.
The keeping counts for goalkeepers only.
================
*/
void ScaleStats(short Stat)
{
    short loop;
    short best_stat;
    short scale;
    EnterGameInfoT *Info;
    TeamInfoT *Teams;

    best_stat = 0;
    Info = GetEnterInfo();
    Teams = &Info->TeamInfo[0];

    for (loop = 0; loop < 16; loop++) {
        if (StatBuffer[0][loop].PlayerNo >= 0) {
            switch (Stat) {
            case STAT_KEEPING:
                if (Teams->PlayerInfo[loop].Stats.Keeping > best_stat) {
                    best_stat = Teams->PlayerInfo[loop].Stats.Keeping;
                }
                break;
            case STAT_HEADING:
                if (Teams->PlayerInfo[loop].Stats.Heading > best_stat) {
                    best_stat = Teams->PlayerInfo[loop].Stats.Heading;
                }
                break;
            case STAT_PASSING:
                if (Teams->PlayerInfo[loop].Stats.Passing > best_stat) {
                    best_stat = Teams->PlayerInfo[loop].Stats.Passing;
                }
                break;
            case STAT_SHOOTING:
                if (Teams->PlayerInfo[loop].Stats.Shooting > best_stat) {
                    best_stat = Teams->PlayerInfo[loop].Stats.Shooting;
                }
                break;
            case STAT_TACKLING:
                if (Teams->PlayerInfo[loop].Stats.Tackling > best_stat) {
                    best_stat = Teams->PlayerInfo[loop].Stats.Tackling;
                }
                break;
            case STAT_CONTROL:
                if (Teams->PlayerInfo[loop].Stats.Control > best_stat) {
                    best_stat = Teams->PlayerInfo[loop].Stats.Control;
                }
                break;
            }
        }
    }

    Teams = &Info->TeamInfo[1];
    for (loop = 0; loop < 16; loop++) {
        if (StatBuffer[1][loop].PlayerNo >= 0) {
            switch (Stat) {
            case STAT_KEEPING:
                if (Teams->PlayerInfo[loop].Stats.Keeping > best_stat) {
                    best_stat = Teams->PlayerInfo[loop].Stats.Keeping;
                }
                break;
            case STAT_HEADING:
                if (Teams->PlayerInfo[loop].Stats.Heading > best_stat) {
                    best_stat = Teams->PlayerInfo[loop].Stats.Heading;
                }
                break;
            case STAT_PASSING:
                if (Teams->PlayerInfo[loop].Stats.Passing > best_stat) {
                    best_stat = Teams->PlayerInfo[loop].Stats.Passing;
                }
                break;
            case STAT_SHOOTING:
                if (Teams->PlayerInfo[loop].Stats.Shooting > best_stat) {
                    best_stat = Teams->PlayerInfo[loop].Stats.Shooting;
                }
                break;
            case STAT_TACKLING:
                if (Teams->PlayerInfo[loop].Stats.Tackling > best_stat) {
                    best_stat = Teams->PlayerInfo[loop].Stats.Tackling;
                }
                break;
            case STAT_CONTROL:
                if (Teams->PlayerInfo[loop].Stats.Control > best_stat) {
                    best_stat = Teams->PlayerInfo[loop].Stats.Control;
                }
                break;
            }
        }
    }

    if (best_stat < 95) {
        scale = 9500 / best_stat;

        Teams = &Info->TeamInfo[0];
        for (loop = 0; loop < 16; loop++) {
            if (StatBuffer[0][loop].PlayerNo >= 0) {
                switch (Stat) {
                case STAT_KEEPING:
                    if (Teams->PlayerInfo[loop].Stats.Position == POSITION_KEEPER) {
                        Teams->PlayerInfo[loop].Stats.Keeping = Teams->PlayerInfo[loop].Stats.Keeping * scale / 100;
                    }
                    break;
                case STAT_HEADING:
                    Teams->PlayerInfo[loop].Stats.Heading = Teams->PlayerInfo[loop].Stats.Heading * scale / 100;
                    break;
                case STAT_PASSING:
                    Teams->PlayerInfo[loop].Stats.Passing = Teams->PlayerInfo[loop].Stats.Passing * scale / 100;
                    break;
                case STAT_SHOOTING:
                    Teams->PlayerInfo[loop].Stats.Shooting = Teams->PlayerInfo[loop].Stats.Shooting * scale / 100;
                    break;
                case STAT_TACKLING:
                    Teams->PlayerInfo[loop].Stats.Tackling = Teams->PlayerInfo[loop].Stats.Tackling * scale / 100;
                    break;
                case STAT_CONTROL:
                    Teams->PlayerInfo[loop].Stats.Control = Teams->PlayerInfo[loop].Stats.Control * scale / 100;
                    break;
                }
            }
        }

        Teams = &Info->TeamInfo[1];
        for (loop = 0; loop < 16; loop++) {
            if (StatBuffer[1][loop].PlayerNo >= 0) {
                switch (Stat) {
                case STAT_KEEPING:
                    if (Teams->PlayerInfo[loop].Stats.Position == POSITION_KEEPER) {
                        Teams->PlayerInfo[loop].Stats.Keeping = Teams->PlayerInfo[loop].Stats.Keeping * scale / 100;
                    }
                    break;
                case STAT_HEADING:
                    Teams->PlayerInfo[loop].Stats.Heading = Teams->PlayerInfo[loop].Stats.Heading * scale / 100;
                    break;
                case STAT_PASSING:
                    Teams->PlayerInfo[loop].Stats.Passing = Teams->PlayerInfo[loop].Stats.Passing * scale / 100;
                    break;
                case STAT_SHOOTING:
                    Teams->PlayerInfo[loop].Stats.Shooting = Teams->PlayerInfo[loop].Stats.Shooting * scale / 100;
                    break;
                case STAT_TACKLING:
                    Teams->PlayerInfo[loop].Stats.Tackling = Teams->PlayerInfo[loop].Stats.Tackling * scale / 100;
                    break;
                case STAT_CONTROL:
                    Teams->PlayerInfo[loop].Stats.Control = Teams->PlayerInfo[loop].Stats.Control * scale / 100;
                    break;
                }
            }
        }
    }
}

/*
================
NewTacticCreation

Makes the tactic of a team for a match out of one of the formations (Style: 1 to 5, everything else is 4-4-2) and out of what its manager is like: who
shoots on sight, crosses and plays long balls, and where everybody runs, by his pace and his mind. Mode 0 is for a match that is worked out, where
nobody stands far up. Favourite isn't used.
================
*/
void NewTacticCreation(short Team, short Style, short Aggression, short Intelligence, short Composure, short Favourite, short Mode)
{
    short i;
    short i2;
    short temp;
    short temp2;
    short no;
    EnterGameInfoT *Info;
    TeamInfoT *Teams;
    PlrStatsT *Plr;

    Info = GetEnterInfo();
    Teams = Info->TeamInfo;

    for (i = 0; i < 11; i++) {
        InGameTactics[Team][i].PlayerToFeed = -1;
        InGameTactics[Team][i].RunToX = -1;
        InGameTactics[Team][i].RunToY = -1;
        InGameTactics[Team][i].DefRunToX = -1;
        InGameTactics[Team][i].DefRunToY = -1;
        InGameTactics[Team][i].FeedAreaX = -1;
        InGameTactics[Team][i].FeedAreaY = -1;
        InGameTactics[Team][i].ShootOnSight = 0;
        InGameTactics[Team][i].LongBall = 0;
        InGameTactics[Team][i].Cross = 0;
    }

    for (i = 0; i < 11; i++) {
        switch (Style) {
        case 4:
            InGameTactics[Team][i].HoldX = FiveTwoThree[i].x;
            InGameTactics[Team][i].HoldY = FiveTwoThree[i].y;
            break;
        case 2:
            InGameTactics[Team][i].HoldX = ThreeFiveTwo[i].x;
            InGameTactics[Team][i].HoldY = ThreeFiveTwo[i].y;
            break;
        case 3:
            InGameTactics[Team][i].HoldX = FourThreeThree[i].x;
            InGameTactics[Team][i].HoldY = FourThreeThree[i].y;
            break;
        case 5:
            InGameTactics[Team][i].HoldX = FourFiveOne[i].x;
            InGameTactics[Team][i].HoldY = FourFiveOne[i].y;
            break;
        case 1:
            InGameTactics[Team][i].HoldX = FiveThreeTwo[i].x;
            InGameTactics[Team][i].HoldY = FiveThreeTwo[i].y;
            break;
        default:
            InGameTactics[Team][i].HoldX = FourFourTwo[i].x;
            InGameTactics[Team][i].HoldY = FourFourTwo[i].y;
            break;
        }
    }

    if (Mode == 0) {
        for (i = 1; i < 11; i++) {
            if (InGameTactics[Team][i].HoldY < 8) {
                InGameTactics[Team][i].HoldY /= 2;
            }
        }
    }

    for (i = 1; i < 11; i++) {
        if (InGameTactics[Team][i].HoldY > 12) {
            InGameTactics[Team][i].ShootOnSight = 1;
            if (Aggression > 50) {
                for (i2 = 1; i2 < 11; i2++) {
                    if (i2 != i && InGameTactics[Team][i2].HoldY > InGameTactics[Team][i].HoldY) {
                        InGameTactics[Team][i].ShootOnSight = 2;
                    }
                }
            }
        }
        if (InGameTactics[Team][i].HoldX < 4) {
            for (i2 = 1; i2 < 11; i2++) {
                if (Intelligence > 50) {
                    InGameTactics[Team][i].Cross = 1;
                } else {
                    InGameTactics[Team][i].Cross = 2;
                }
                if (i2 != i && InGameTactics[Team][i2].HoldX < InGameTactics[Team][i].HoldX) {
                    InGameTactics[Team][i].Cross = 0;
                }
            }
        }
        if (InGameTactics[Team][i].HoldX > 10) {
            for (i2 = 1; i2 < 11; i2++) {
                if (Intelligence > 50) {
                    InGameTactics[Team][i].Cross = 1;
                } else {
                    InGameTactics[Team][i].Cross = 2;
                }
                if (i2 != i && InGameTactics[Team][i2].HoldX > InGameTactics[Team][i].HoldX) {
                    InGameTactics[Team][i].Cross = 0;
                }
            }
        }
        if (InGameTactics[Team][i].HoldY < 8 && Composure < 50) {
            InGameTactics[Team][i].LongBall = 1;
        }
    }

    for (i = 1; i < 11; i++) {
        InGameTactics[Team][i].RunToY = InGameTactics[Team][i].HoldY;
        InGameTactics[Team][i].RunToX = InGameTactics[Team][i].HoldX;
        Plr = &Teams[Team].PlayerInfo[i].Stats;
        if (InGameTactics[Team][i].HoldX < 4 || InGameTactics[Team][i].HoldX > 10) {
            if (Plr->Dribble > 50 && InGameTactics[Team][i].HoldX < 4) {
                InGameTactics[Team][i].HoldX--;
            }
            if (Plr->Dribble > 50 && InGameTactics[Team][i].HoldX > 10) {
                InGameTactics[Team][i].HoldX++;
            }
            if (Plr->Pace > 90) {
                temp = 4;
            } else if (Plr->Pace > 80) {
                temp = 3;
            } else if (Plr->Pace > 70) {
                temp = 2;
            } else {
                temp = 1;
            }
            InGameTactics[Team][i].RunToY = InGameTactics[Team][i].HoldY;
            InGameTactics[Team][i].RunToX = InGameTactics[Team][i].HoldX;
            if (temp) {
                for (i2 = 0; i2 < temp; i2++) {
                    no = 0;
                    for (temp2 = 1; temp2 < 11; temp2++) {
                        if (InGameTactics[Team][temp2].HoldY == InGameTactics[Team][i].RunToY + 1 &&
                                InGameTactics[Team][temp2].HoldX == InGameTactics[Team][i].RunToX) {
                            no++;
                        }
                    }
                    if (no == 0) {
                        InGameTactics[Team][i].RunToY++;
                    } else {
                        if (InGameTactics[Team][i].HoldX < 7) {
                            InGameTactics[Team][i].RunToX--;
                            InGameTactics[Team][i].RunToY++;
                        } else {
                            InGameTactics[Team][i].RunToX++;
                            InGameTactics[Team][i].RunToY++;
                        }
                    }
                }
            }
            if (Plr->Passing > 50 && Plr->Intelligence > 50 && InGameTactics[Team][i].HoldY > 7) {
                InGameTactics[Team][i].PlayerToFeed = 9;
            }
        }
    }

    // BUG: Plr isn't set here, so the passes of all depend on what the last player is like
    for (i = 1; i < 11; i++) {
        if (InGameTactics[Team][i].HoldY < 8 && InGameTactics[Team][i].HoldX < 11 && InGameTactics[Team][i].HoldX > 3) {
            if (InGameTactics[Team][i].LongBall) {
                if (Plr->Passing > 50) {
                    if (Plr->Intelligence > 50) {
                        InGameTactics[Team][i].FeedAreaX = InGameTactics[Team][10].HoldX;
                        InGameTactics[Team][i].FeedAreaY = InGameTactics[Team][10].HoldY + 2;
                    } else {
                        InGameTactics[Team][i].PlayerToFeed = 9;
                    }
                }
            } else if (Plr->Passing > 50) {
                temp = InGameTactics[Team][i].HoldX;
                temp2 = 0;
                for (i2 = 1; i2 < 11; i2++) {
                    if (i2 != i && InGameTactics[Team][i].HoldY < InGameTactics[Team][i2].HoldY) {
                        if (InGameTactics[Team][i].HoldX < 7) {
                            if (InGameTactics[Team][i2].HoldX < temp) {
                                temp = InGameTactics[Team][i2].HoldX;
                                temp2 = i2;
                            }
                        } else {
                            if (InGameTactics[Team][i2].HoldX > temp) {
                                temp = InGameTactics[Team][i2].HoldX;
                                temp2 = i2;
                            }
                        }
                    }
                }
                if (temp2) {
                    if (InGameTactics[Team][i2].RunToY > 9) {
                        InGameTactics[Team][i].FeedAreaX = InGameTactics[Team][i2].RunToX;
                        InGameTactics[Team][i].FeedAreaY = InGameTactics[Team][i2].RunToY;
                    } else {
                        InGameTactics[Team][i].PlayerToFeed = temp2;
                    }
                }
            }
        }
    }

    if (Teams[Team].PlayerInfo[9].Stats.Intelligence > 50) {
        InGameTactics[Team][9].RunToY = 17;
        InGameTactics[Team][9].RunToX = 7;
        for (i = 1; i < 11; i++) {
            if (InGameTactics[Team][i].Cross) {
                InGameTactics[Team][i].Cross = 1;
            }
        }
    }

    switch (Style) {
    case 2:
        if (Teams[Team].PlayerInfo[7].Stats.Pace > 80) {
            InGameTactics[Team][7].RunToY = 16;
            InGameTactics[Team][7].RunToX = 8;
        }
        break;
    case 3:
        if (Teams[Team].PlayerInfo[6].Stats.Pace > 80) {
            InGameTactics[Team][6].RunToY = 16;
            InGameTactics[Team][6].RunToX = 6;
        }
        if (Teams[Team].PlayerInfo[10].Stats.Pace > 80) {
            InGameTactics[Team][10].RunToY = 16;
            InGameTactics[Team][10].RunToX = 8;
        }
        break;
    case 5:
        if (Teams[Team].PlayerInfo[3].Stats.Pace > 80) {
            InGameTactics[Team][3].RunToY = 14;
            InGameTactics[Team][3].RunToX = 5;
        }
        if (Teams[Team].PlayerInfo[7].Stats.Pace > 80) {
            InGameTactics[Team][7].RunToY = 14;
            InGameTactics[Team][7].RunToX = 9;
        }
        break;
    case 1:
        if (Teams[Team].PlayerInfo[7].Stats.Pace > 80) {
            InGameTactics[Team][7].RunToY = 16;
            InGameTactics[Team][7].RunToX = 7;
        }
        break;
    }

    for (i = 1; i < 11; i++) {
        if (InGameTactics[Team][i].RunToY < 0) {
            InGameTactics[Team][i].RunToY = InGameTactics[Team][i].HoldY;
            InGameTactics[Team][i].RunToX = InGameTactics[Team][i].HoldX;
        }
        if (InGameTactics[Team][i].RunToX < 0) {
            InGameTactics[Team][i].RunToY = InGameTactics[Team][i].HoldY;
            InGameTactics[Team][i].RunToX = InGameTactics[Team][i].HoldX;
        }
    }

    memcpy(Info->TeamInfo[Team].TeamTactics[0], InGameTactics[Team], sizeof(InGameTactics[Team]));
}
