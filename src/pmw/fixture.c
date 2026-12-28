// fixture.c -- the calendar and the list of matches: the days of a season, the default matches, the qualification for the World Cup and its rounds
// Days are counted from 8 July 2000, the day on which the game starts. FixtureInfo[] has the matches in the order of their days, free entries last.

#include "common.h"

extern short DayNo;
short GoalChance[] = { 0, 20, 20, 18, 20, 14, 20, 12, 8, 8, 8, 6, 4 };
short CreateChance[] = { 0, 20, 30, 15, 35, 14, 18, 8, 6, 10, 6, 10, 14 };

/*
================
StartFixtures

Starts a new career: the calendar, the players, the teams and the matches. The timer bar shows how far it is.
================
*/
void StartFixtures(void)
{
    ResetTimerBar();
    ExitManager = 0;
    SeasonNo = 0;
    StartingDates.Day = 8;
    StartingDates.Month = 6;
    StartingDates.Year = 2000;
    DisableClubStats = 0;
    NewJobFlag = 1;
    LoadCorrectStatsForNation();
    ConvertPSX2();

    Captain_PlayerNo = -1;
    FreeKick_PlayerNo = -1;
    Corner_PlayerNo = -1;
    Penalty_PlayerNo = -1;

    TimerBarMax = 19;
    TimerBarValue = 0;
    GameSetup();
    TimerBarValue = 11;
    BuildPlayerStructures();
    TimerBarValue = 12;
    SetupDefaultTeams();
    TimerBarValue = 14;
    ClearFixtures();
    TimerBarValue = 15;
    SetupDefaultFixtures();
    AdvanceToGo();
    TimerBarValue = 19;
    ResetTimerBar();

    PlayMonth = 0;
    UnLoadCorrectStatsForNation();
}

/*
================
AdvanceToGo

The first 20 days of a career pass before the player sees anything
================
*/
void AdvanceToGo(void)
{
    short go;

    for (go = 0; go < 20; go++) {
        NextDay(0);
        DayNo++;
    }
}

/*
================
MainManager

Goes back to the first day and takes the timer bar away
================
*/
void MainManager(void)
{
    TimerBarMax = 11;
    TimerBarValue = 11;
    DayNo = 0;
    ResetTimerBar();
}

/*
================
AdvanceDays

The next day. The players of the national team play for their clubs meanwhile, about once a week, and less often the better they are than their
club. Matches, goals, assists, disciplinary points and the mean of the marks are counted in the Fake... members, and now and then somebody is hurt.
================
*/
void AdvanceDays(void)
{
    short i;
    long temp;
    long temp2;

    NextDay(1);
    DayNo++;
    SpecialActivities();
    if (Year % 4 != 0 && DayNo == 365) {
        DayNo++;
    }
    if (DayNo == 366) {
        AgePlayers();
    }

    if (Month < 5 || Month > 6) {
        for (i = 0; i < ACTIVE_PLAYERS; i++) {
            if (GetNationality(i) == Base) {
                temp = GetReputation(i) * 100 / 63;
                temp2 = GetPlayerClubRep(i) * 100 / 31;
                if (temp < 1) {
                    temp = 1;
                }
                if (temp2 < 1) {
                    temp2 = 1;
                }
                temp *= 100;
                temp /= temp2;
                if (temp < 100) {
                    temp = 100;
                }
                temp *= 7;
                if (rand() % temp < 100) {
                    PlayerInfo[i].FakeApps++;
                    temp2 = GoalChance[GetPosition(i)];
                    if (temp2) {
                        if (rand() % temp2 == 0) {
                            PlayerInfo[i].FakeGoals++;
                        }
                    }
                    temp2 = CreateChance[GetPosition(i)];
                    if (temp2) {
                        if (rand() % temp2 == 0) {
                            PlayerInfo[i].FakeAssists++;
                        }
                    }

                    temp2 = 65;
                    if (temp > 700) {
                        temp2 -= rand() % 15;
                        temp2 += rand() % 10;
                        temp2 += rand() % 15;
                        temp2 -= rand() % 10;
                    }

                    if (rand() % 10 == 0) {
                        temp = GetPersonalityStat(i, STAT_AGGRESSION) + 1;
                        if (rand() % temp == 0) {
                            PlayerInfo[i].FakeDispoints++;
                        }
                    }

                    temp = (PlayerInfo[i].FakeApps - 1) * PlayerInfo[i].FakePerformance;
                    temp *= 100;
                    temp = temp / 50 + temp2;
                    if (PlayerInfo[i].FakeApps) {
                        temp /= PlayerInfo[i].FakeApps;
                    }
                    temp *= 50;
                    temp /= 100;
                    PlayerInfo[i].FakePerformance = temp;

                    if (Date < 16 || Year != 2002 || Month < 4) {
                        if (rand() % 30 == 0) {
                            temp = GetPhysicalStat(i, STAT_RESILIENCE) + 1;
                            if (rand() % temp == 0) {
                                PlayerInjuriesGAME(i, 0, GetClub(i));
                            }
                        }
                    }
                }
            }
        }
    }
}

/*
================
SpecialActivities

What happens on fixed days: the play-offs of the qualification, the draw and the rounds of the World Cup, and at its end the player's score
================
*/
void SpecialActivities(void)
{
    SvenScore = 0;
    if (DayNo > FirstDay) {
        SeasonDay++;
    }
    if (Date == 28 && Year == 2001 && Month == 9) {
        DecidePlayOffs();
    }
    if (Date == 1 && Year == 2001 && Month == 11) {
        DecideFinals();
        CreateFinalGames();
    }
    if (Date == 15 && Year == 2002 && Month == 5) {
        KnockoutProgress();
    }
    if (Date == 21 && Year == 2002 && Month == 5) {
        QuarterProgress();
    }
    if (Date == 24 && Year == 2002 && Month == 5) {
        SemiProgress();
    }
    if (Date == 27 && Year == 2002 && Month == 5) {
        FinalProgress();
    }
    if (Date == 30 && Year == 2002 && Month == 5) {
        SvenScore = OverToUlrikaKaKaKa();
    }
}

/*
================
DecidePlayOffs

When the groups of the qualification are over, their winners are through. The nine runners-up and a team from Asia are drawn into five pairs, which
play at home and away.
================
*/
void DecidePlayOffs(void)
{
    short i;
    short temp1;
    short temp2;
    short slot;
    short tempqualifiers[10];

    for (i = 0; i < 9; i++) {
        GetGroupTable(i, FIXTURE_QUALIFIER);
        Qualifiers[i] = GroupMembers[i][0];
        PlayOffQualifiers[i] = GroupMembers[i][1];
    }
    Qualifiers[9] = -1;
    Qualifiers[10] = -1;
    Qualifiers[11] = -1;
    Qualifiers[12] = -1;
    Qualifiers[13] = -1;
    PlayOffQualifiers[9] = 85;    // Iran, from Asia

    for (i = 0; i < 10; i++) {
        tempqualifiers[i] = PlayOffQualifiers[i];
    }

    for (i = 0; i < 10; i += 2) {
        slot = rand() % 10;
        while (tempqualifiers[slot] < 0) {
            slot = rand() % 10;
        }
        temp1 = tempqualifiers[slot];
        tempqualifiers[slot] = -1;

        do {
            slot = rand() % 10;
        } while (tempqualifiers[slot] < 0);
        temp2 = tempqualifiers[slot];
        tempqualifiers[slot] = -1;

        slot = FindDateSlot(10, 10, 2001);
        if (temp1 == Base || temp2 == Base) {
            StoreFixture(slot - 7, FIXTURE_PICK_SQUAD, temp1, temp2, 0);
        }
        if (temp1 == Base || temp2 == Base) {
            StoreFixture(slot - 2, FIXTURE_TRAINING, temp1, temp2, 0);
        }
        StoreFixture(slot, FIXTURE_PLAYOFF_LEG1, temp1, temp2, 0);

        slot = FindDateSlot(15, 10, 2001);
        if (temp1 == Base || temp2 == Base) {
            StoreFixture(slot - 2, FIXTURE_TRAINING, temp1, temp2, 0);
        }
        StoreFixture(slot, FIXTURE_PLAYOFF_LEG2, temp2, temp1, 0);
    }
}

/*
================
DecideFinals

Draws the eight groups of the World Cup. The heads of the groups are the three best of the qualified teams and the first five of Finals18[]; the first
of these is always in the first group.
================
*/
void DecideFinals(void)
{
    short i;
    short j;
    short k;
    short tempgroup[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
    short tempgroup2[24] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };

    for (j = 0; j < 14; j++) {
        for (k = 0; k < 13; k++) {
            if (Seeding[Qualifiers[k + 1]] < Seeding[Qualifiers[k]]) {
                i = Qualifiers[k];
                Qualifiers[k] = Qualifiers[k + 1];
                Qualifiers[k + 1] = i;
            }
        }
    }

    tempgroup[0] = Qualifiers[0];
    tempgroup[1] = Qualifiers[1];
    tempgroup[2] = Qualifiers[2];
    tempgroup[3] = Finals18[0];
    tempgroup[4] = Finals18[1];
    tempgroup[5] = Finals18[2];
    tempgroup[6] = Finals18[3];
    tempgroup[7] = Finals18[4];
    for (j = 0; j < 13; j++) {
        tempgroup2[j] = Finals18[j + 5];
    }
    for (j = 0; j < 11; j++) {
        tempgroup2[j + 13] = Qualifiers[j + 3];
    }

    WorldCupGroup[0][0] = tempgroup[3];
    WorldCupGroup[0][1] = -1;
    WorldCupGroup[0][2] = -1;
    WorldCupGroup[0][3] = -1;
    tempgroup[3] = -1;
    for (i = 1; i < 8; i++) {
        j = rand() % 8;
        while (tempgroup[j] < 0) {
            j = rand() % 8;
        }
        WorldCupGroup[i][0] = tempgroup[j];
        WorldCupGroup[i][1] = -1;
        WorldCupGroup[i][2] = -1;
        WorldCupGroup[i][3] = -1;
        tempgroup[j] = -1;
    }

    for (i = 0; i < 8; i++) {
        j = rand() % 24;
        while (tempgroup2[j] < 0) {
            j = rand() % 24;
        }
        WorldCupGroup[i][1] = tempgroup2[j];
        tempgroup2[j] = -1;
    }
    for (i = 0; i < 8; i++) {
        j = rand() % 24;
        while (tempgroup2[j] < 0) {
            j = rand() % 24;
        }
        WorldCupGroup[i][2] = tempgroup2[j];
        tempgroup2[j] = -1;
    }
    for (i = 0; i < 8; i++) {
        j = rand() % 24;
        while (tempgroup2[j] < 0) {
            j = rand() % 24;
        }
        WorldCupGroup[i][3] = tempgroup2[j];
        tempgroup2[j] = -1;
    }
}

/*
================
CreateFinalGames

Enters the 48 matches of the groups. The day to pick the squad for the World Cup is 16 days before the player's first one.
================
*/
void CreateFinalGames(void)
{
    short i;
    short temp1;
    short temp2;
    short group;
    short slot;
    short done;
    short date;    // our name
    short month;    // our name
    short year;    // our name
    short style;    // our name

    done = 0;
    for (i = 0; i < 48; i++) {
        group = WCFixture[i].Group;
        date = WCFixture[i].Date;
        month = WCFixture[i].Month;
        year = WCFixture[i].Year;
        style = WCFixture[i].Style;
        slot = FindDateSlot(date, month, year);

        switch (style) {
        case 0:
            temp1 = WorldCupGroup[group][0];
            temp2 = WorldCupGroup[group][3];
            break;
        case 1:
            temp1 = WorldCupGroup[group][1];
            temp2 = WorldCupGroup[group][2];
            break;
        case 2:
            temp1 = WorldCupGroup[group][1];
            temp2 = WorldCupGroup[group][0];
            break;
        case 3:
            temp1 = WorldCupGroup[group][2];
            temp2 = WorldCupGroup[group][3];
            break;
        case 4:
            temp1 = WorldCupGroup[group][0];
            temp2 = WorldCupGroup[group][2];
            break;
        case 5:
            temp1 = WorldCupGroup[group][3];
            temp2 = WorldCupGroup[group][1];
            break;
        }

        if (temp1 == Base || temp2 == Base) {
            if (done == 0) {
                StoreFixture(slot - 16, FIXTURE_PICK_FINALS_SQUAD, temp1, temp2, 0);
                done = 1;
            }
        }
        StoreFixture(slot, FIXTURE_WORLDCUP_GROUP, temp1, temp2, 1);
    }
}

/*
================
KnockoutProgress

Enters the matches of the second round of the World Cup
================
*/
void KnockoutProgress(void)
{
    short i;
    short home;    // our name
    short away;    // our name
    short slot;    // our name

    SetUpFinalists();
    for (i = 0; i < 8; i++) {
        home = FinalistsWinners[ProgressionTable1[i].Home];
        away = FinalistsRunners[ProgressionTable1[i].Away];
        slot = FindDateSlot(ProgressionTable1[i].Date, ProgressionTable1[i].Month, ProgressionTable1[i].Year);
        StoreFixture(slot, FIXTURE_WORLDCUP_ROUND2, home, away, 1);
    }
}

/*
================
QuarterProgress

Enters the quarter finals of the World Cup
================
*/
void QuarterProgress(void)
{
    short i;
    short home;    // our name
    short away;    // our name
    short slot;    // our name

    for (i = 0; i < 4; i++) {
        home = QuarterFinalists[ProgressionTable2[i].Home];
        away = QuarterFinalists[ProgressionTable2[i].Away];
        slot = FindDateSlot(ProgressionTable2[i].Date, ProgressionTable2[i].Month, ProgressionTable2[i].Year);
        StoreFixture(slot, FIXTURE_WORLDCUP_QUARTER, home, away, 1);
    }
}

/*
================
SemiProgress

Enters the semi finals of the World Cup
================
*/
void SemiProgress(void)
{
    short i;
    short home;    // our name
    short away;    // our name
    short slot;    // our name

    for (i = 0; i < 2; i++) {
        home = SemiFinalists[ProgressionTable3[i].Home];
        away = SemiFinalists[ProgressionTable3[i].Away];
        slot = FindDateSlot(ProgressionTable3[i].Date, ProgressionTable3[i].Month, ProgressionTable3[i].Year);
        StoreFixture(slot, FIXTURE_WORLDCUP_SEMI, home, away, 1);
    }
}

/*
================
FinalProgress

Enters the final of the World Cup
================
*/
void FinalProgress(void)
{
    short home;    // our name
    short away;    // our name
    short slot;    // our name

    home = Finalists[ProgressionTable4[0].Home];
    away = Finalists[ProgressionTable4[0].Away];
    slot = FindDateSlot(ProgressionTable4[0].Date, ProgressionTable4[0].Month, ProgressionTable4[0].Year);
    StoreFixture(slot, FIXTURE_WORLDCUP_FINAL, home, away, 1);
}

/*
================
GetGroupTable

Works out the table of a group from its matches so far and leaves it in GroupInfo[], the first team first. The group's own list of teams is put into
the same order. GameType says if it is a group of the qualification or of the World Cup.
================
*/
void GetGroupTable(short Group, short GameType)
{
    short j;
    short k;
    short size;
    short team;
    short swap;
    short diff1;
    short diff2;

    size = GroupTablesSize[Group];
    if (GameType == FIXTURE_WORLDCUP_GROUP) {
        size = 4;
    }
    for (j = 0; j < size; j++) {
        GroupInfo[j].Played = 0;
        GroupInfo[j].Points = 0;
        GroupInfo[j].For = 0;
        GroupInfo[j].Against = 0;
        GroupInfo[j].Won = 0;
        GroupInfo[j].Drawn = 0;
        GroupInfo[j].Lost = 0;
        if (GameType == FIXTURE_WORLDCUP_GROUP) {
            team = WorldCupGroup[Group][j];
        } else {
            team = GroupMembers[Group][j];
        }
        for (k = 0; k < 366; k++) {
            if (FixtureInfo[k].HomeScore != SCORE_NONE && FixtureInfo[k].AwayScore != SCORE_NONE) {
                if (FixtureInfo[k].Competition == GameType) {
                    if (FixtureInfo[k].HomeTeam == team) {
                        GroupInfo[j].Played++;
                        GroupInfo[j].For += FixtureInfo[k].HomeScore;
                        GroupInfo[j].Against += FixtureInfo[k].AwayScore;
                        if (FixtureInfo[k].HomeScore > FixtureInfo[k].AwayScore) {
                            GroupInfo[j].Points += 3;
                            GroupInfo[j].Won++;
                        } else if (FixtureInfo[k].HomeScore == FixtureInfo[k].AwayScore) {
                            GroupInfo[j].Points += 1;
                            GroupInfo[j].Drawn++;
                        } else {
                            GroupInfo[j].Lost++;
                        }
                    } else if (FixtureInfo[k].AwayTeam == team) {
                        GroupInfo[j].Played++;
                        GroupInfo[j].For += FixtureInfo[k].AwayScore;
                        GroupInfo[j].Against += FixtureInfo[k].HomeScore;
                        if (FixtureInfo[k].AwayScore > FixtureInfo[k].HomeScore) {
                            GroupInfo[j].Points += 3;
                            GroupInfo[j].Won++;
                        } else if (FixtureInfo[k].HomeScore == FixtureInfo[k].AwayScore) {
                            GroupInfo[j].Points += 1;
                            GroupInfo[j].Drawn++;
                        } else {
                            GroupInfo[j].Lost++;
                        }
                    }
                }
            }
        }
    }

    for (j = 0; j < size; j++) {
        for (k = 0; k < size - 1; k++) {
            swap = 0;
            if (GroupInfo[k].Points < GroupInfo[k + 1].Points) {
                swap = 1;
            } else if (GroupInfo[k].Points == GroupInfo[k + 1].Points) {
                diff1 = GroupInfo[k].For - GroupInfo[k].Against;
                diff2 = GroupInfo[k + 1].For - GroupInfo[k + 1].Against;
                if (diff1 < diff2) {
                    swap = 1;
                } else if (diff2 == diff1) {
                    if (GroupInfo[k].For < GroupInfo[k + 1].For) {
                        swap = 1;
                    }
                }
            }
            if (swap) {
                swap = GroupInfo[k].For;
                GroupInfo[k].For = GroupInfo[k + 1].For;
                GroupInfo[k + 1].For = swap;

                swap = GroupInfo[k].Against;
                GroupInfo[k].Against = GroupInfo[k + 1].Against;
                GroupInfo[k + 1].Against = swap;

                swap = GroupInfo[k].Played;
                GroupInfo[k].Played = GroupInfo[k + 1].Played;
                GroupInfo[k + 1].Played = swap;

                swap = GroupInfo[k].Points;
                GroupInfo[k].Points = GroupInfo[k + 1].Points;
                GroupInfo[k + 1].Points = swap;

                swap = GroupInfo[k].Won;
                GroupInfo[k].Won = GroupInfo[k + 1].Won;
                GroupInfo[k + 1].Won = swap;

                swap = GroupInfo[k].Drawn;
                GroupInfo[k].Drawn = GroupInfo[k + 1].Drawn;
                GroupInfo[k + 1].Drawn = swap;

                swap = GroupInfo[k].Lost;
                GroupInfo[k].Lost = GroupInfo[k + 1].Lost;
                GroupInfo[k + 1].Lost = swap;

                if (GameType == FIXTURE_WORLDCUP_GROUP) {
                    team = WorldCupGroup[Group][k];
                    WorldCupGroup[Group][k] = WorldCupGroup[Group][k + 1];
                    WorldCupGroup[Group][k + 1] = team;
                } else {
                    swap = GroupMembers[Group][k];
                    GroupMembers[Group][k] = GroupMembers[Group][k + 1];
                    GroupMembers[Group][k + 1] = swap;
                }
            }
        }
    }
}

/*
================
PostponeMatch

Puts nothing off: the loops look at the days before and behind PostDate, but what they did there is gone. It only reports that no day is left.
================
*/
void PostponeMatch(short PostDate, short Slot)
{
    short tempdate;
    short tempfinal;
    short pausedays;

    tempdate = FixtureInfo[Slot].Competition;
    pausedays = 7;
    if (tempdate) {
        pausedays = 3;
    }
    tempfinal = FinalDay;

    if (PostDate + pausedays < tempfinal) {
        if (tempdate == 0) {
            for (tempdate = PostDate + pausedays; tempdate < tempfinal; tempdate++) {
            }
        }
        for (tempdate = PostDate + pausedays; tempdate < tempfinal; tempdate++) {
        }
        for (tempdate = PostDate + pausedays; tempdate < tempfinal; tempdate++) {
        }
    }
    for (tempdate = tempfinal; tempdate > PostDate; tempdate--) {
    }
    for (tempdate = tempfinal; tempdate > PostDate; tempdate--) {
    }
    for (tempdate = tempfinal; tempdate > PostDate; tempdate--) {
    }
    printf("no more fixture Finalday Postdate: '%d,%d'\n", FinalDay, PostDate);
    DebugEscape();
}

/*
================
GameSetup

Finds the weekday of the day on which the game starts, counted from 8 July 2000, a Saturday (0), and makes that day the present one
================
*/
void GameSetup(void)
{
    short i;
    short tempday;
    short tempdate;
    short tempmonth;
    short tempyear;

    tempday = 0;
    tempdate = 8;
    tempmonth = 6;
    tempyear = 2000;
    while (StartingDates.Year != tempyear || StartingDates.Month != tempmonth || StartingDates.Day != tempdate) {
        if (StartingDates.Year < tempyear) {
            while (StartingDates.Year < tempyear) {
                if (tempdate > 1) {
                    tempdate--;
                    tempday--;
                    if (tempday < 0) {
                        tempday = 6;
                    }
                } else {
                    tempday--;
                    if (tempday < 0) {
                        tempday = 6;
                    }
                    tempmonth--;
                    if (tempmonth < 0) {
                        tempmonth = 11;
                        tempyear--;
                    }
                    tempdate = MonthTable[tempmonth];
                    if (tempmonth == 1 && (tempyear % 4 == 0 || tempyear == 2000)) {
                        tempdate++;
                    }
                }
            }
        } else if (StartingDates.Year > tempyear) {
            while (StartingDates.Day > tempyear) {    // BUG: the day instead of the year. The start is never later, so it does no harm
                i = MonthTable[tempmonth];
                if (tempmonth == 1 && (tempyear % 4 == 0 || tempyear == 2000)) {
                    i++;
                }
                if (tempdate < i) {
                    tempdate++;
                    tempday++;
                    if (tempday > 6) {
                        tempday = 0;
                    }
                } else {
                    tempday++;
                    if (tempday > 6) {
                        tempday = 0;
                    }
                    tempmonth++;
                    if (tempmonth > 11) {
                        tempmonth = 0;
                        tempyear++;
                    }
                    tempdate = 1;
                }
            }
        } else if (StartingDates.Month < tempmonth) {
            while (StartingDates.Month < tempmonth) {
                if (tempdate > 1) {
                    tempdate--;
                    tempday--;
                    if (tempday < 0) {
                        tempday = 6;
                    }
                } else {
                    tempday--;
                    if (tempday < 0) {
                        tempday = 6;
                    }
                    tempmonth--;
                    tempdate = MonthTable[tempmonth];
                    if (tempmonth == 1 && (tempyear % 4 == 0 || tempyear == 2000)) {
                        tempdate++;
                    }
                }
            }
        } else if (StartingDates.Month > tempmonth) {
            while (StartingDates.Month > tempmonth) {
                i = MonthTable[tempmonth];
                if (tempmonth == 1 && (tempyear % 4 == 0 || tempyear == 2000)) {
                    i++;
                }
                if (tempdate < i) {
                    tempdate++;
                    tempday++;
                    if (tempday > 6) {
                        tempday = 0;
                    }
                } else {
                    tempday++;
                    if (tempday > 6) {
                        tempday = 0;
                    }
                    tempmonth++;
                    tempdate = 1;
                }
            }
        } else if (StartingDates.Day < tempdate) {
            for (; tempdate > StartingDates.Day; tempdate--) {
                tempday--;
                if (tempday < 0) {
                    tempday = 6;
                }
            }
        } else if (StartingDates.Day > tempdate) {
            tempdate++;
            tempday++;
            if (tempday > 6) {
                tempday = 0;
            }
        }
    }
    Year = tempyear;
    Date = tempdate;
    Day = tempday;
    Month = tempmonth;
}

/*
================
NextDay

The next day of the calendar. Mode is 1 when the months of the season are counted as well. When July begins, what the players have done for their
clubs is set back to 0.
================
*/
void NextDay(short Mode)
{
    short i;

    if (Main_Lang == NATION_FRANCE) {
        for (i = 0; i < 5; i++) {
            if (GroupMembers[8][i] == NATION_ENGLAND) {
                GroupMembers[8][i] = NATION_FRANCE;
                Finals18[0] = NATION_ENGLAND;
                TeamInfo[NATION_FRANCE].Division = 9;
            }
        }
    }

    i = MonthTable[Month];
    if (Month == 1 && Year % 4 == 0) {
        i++;
    }
    if (Date < i) {
        Date++;
        Day++;
        if (Day > 6) {
            Day = 0;
        }
    } else {
        Day++;
        if (Day > 6) {
            Day = 0;
        }
        Month++;
        if (Mode == 1) {
            PlayMonth++;
            if (PlayMonth > 11) {
                PlayMonth = 0;
            }
        }
        if (Month == 6) {
            for (i = 0; i < ACTIVE_PLAYERS; i++) {
                PlayerInfo[i].FakeApps = 0;
                PlayerInfo[i].FakeGoals = 0;
                PlayerInfo[i].FakeAssists = 0;
                PlayerInfo[i].FakePerformance = 0;
                PlayerInfo[i].FakeDispoints = 0;
            }
        }
        if (Month > 11) {
            Month = 0;
            Year++;
        }
        Date = 1;
    }
    PlayerDecisions();
    AgeInjuries();
}

/*
================
ClearFixtures

Makes all entries of the list of matches free
================
*/
void ClearFixtures(void)
{
    short slot;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        FixtureInfo[slot].FixtureDate = DATE_NONE;
        FixtureInfo[slot].Competition = 0;
        FixtureInfo[slot].HomeTeam = 0;
        FixtureInfo[slot].AwayTeam = 0;
        FixtureInfo[slot].HomeScore = SCORE_NONE;
        FixtureInfo[slot].AwayScore = SCORE_NONE;
        FixtureInfo[slot].Venue = 0;
        FixtureInfo[slot].AET = 0;
        FixtureInfo[slot].Penalties = 0;
    }
}

/*
================
ShuffleFixtureSlot

Moves all matches from SlotStart on one place up, so that this one becomes free
================
*/
void ShuffleFixtureSlot(short SlotStart)
{
    short slot;

    for (slot = MAX_FIXTURES - 1; slot > SlotStart; slot--) {
        FixtureInfo[slot].FixtureDate = FixtureInfo[slot - 1].FixtureDate;
        FixtureInfo[slot].Competition = FixtureInfo[slot - 1].Competition;
        FixtureInfo[slot].HomeTeam = FixtureInfo[slot - 1].HomeTeam;
        FixtureInfo[slot].AwayTeam = FixtureInfo[slot - 1].AwayTeam;
        FixtureInfo[slot].HomeScore = FixtureInfo[slot - 1].HomeScore;
        FixtureInfo[slot].AwayScore = FixtureInfo[slot - 1].AwayScore;
        FixtureInfo[slot].Venue = FixtureInfo[slot - 1].Venue;
        FixtureInfo[slot].AET = FixtureInfo[slot - 1].AET;
        FixtureInfo[slot].Penalties = FixtureInfo[slot - 1].Penalties;
    }
}

/*
================
FindSpareFixtureSlot

The place where a match on this day belongs: in front of the first later one. -1 when the list is full.
================
*/
short FindSpareFixtureSlot(short Date)
{
    short slot;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate == DATE_NONE) {
            return slot;
        }
        if (Date < FixtureInfo[slot].FixtureDate) {
            return slot;
        }
    }
    return -1;
}

/*
================
CheckForFixture

The entry of a team for the day TempDate, -1 if there is none. Only the days to pick the squad count, not its matches.
================
*/
short CheckForFixture(short Team, short TempDate)
{
    short slot;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate == TempDate && FixtureInfo[slot].Competition < FIXTURE_TRAINING &&
                (FixtureInfo[slot].HomeTeam == Team || FixtureInfo[slot].AwayTeam == Team)) {
            return slot;
        }
    }
    return -1;
}

/*
================
FindFixture

The first match between these teams in a competition, -1 if there is none
================
*/
short FindFixture(short HomeTeam, short AwayTeam, short Competition)
{
    short slot;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].HomeTeam == HomeTeam && FixtureInfo[slot].AwayTeam == AwayTeam && FixtureInfo[slot].Competition == Competition) {
            return slot;
        }
    }
    printf("WARNING !! Cannot find this fixture matey Comp & DayNo: '%d,%d'\n", Competition, DayNo);

    printf("Home Away: '%d,%d'\n", HomeTeam, AwayTeam);
    PrintDebugFixtures();
    DebugEscape();
    return -1;
}

/*
================
FindLastFixture

The first match between these teams in a competition that has been played already, -1 if there is none
================
*/
short FindLastFixture(short HomeTeam, short AwayTeam, short Competition)
{
    short slot;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].HomeTeam == HomeTeam && FixtureInfo[slot].AwayTeam == AwayTeam && FixtureInfo[slot].Competition == Competition &&
                FixtureInfo[slot].FixtureDate < DayNo) {
            return slot;
        }
    }
    return -1;
}

/*
================
EraseFixture

Takes a match out of the list; the later ones move up
================
*/
void EraseFixture(short EraseSlot)
{
    short slot;

    for (slot = EraseSlot; slot < MAX_FIXTURES - 1; slot++) {
        FixtureInfo[slot].FixtureDate = FixtureInfo[slot + 1].FixtureDate;
        FixtureInfo[slot].Competition = FixtureInfo[slot + 1].Competition;
        FixtureInfo[slot].HomeTeam = FixtureInfo[slot + 1].HomeTeam;
        FixtureInfo[slot].AwayTeam = FixtureInfo[slot + 1].AwayTeam;
        FixtureInfo[slot].HomeScore = FixtureInfo[slot + 1].HomeScore;
        FixtureInfo[slot].AwayScore = FixtureInfo[slot + 1].AwayScore;
        FixtureInfo[slot].Venue = FixtureInfo[slot + 1].Venue;
        FixtureInfo[slot].AET = FixtureInfo[slot + 1].AET;
        FixtureInfo[slot].Penalties = FixtureInfo[slot + 1].Penalties;
    }
    FixtureInfo[MAX_FIXTURES - 1].FixtureDate = DATE_NONE;
}

/*
================
PrintDebugFixtures

Does nothing
================
*/
void PrintDebugFixtures(void)
{
}

/*
================
SwapHumanFixture

1 if the player's own team has a match today. Despite its name it swaps nothing.
================
*/
short SwapHumanFixture(void)
{
    short day_no;
    short human_team;
    short slot;
    short human_div;
    short other_fixtures;
    short human_1st_team_slot;
    short human_cup;
    short human_round;

    day_no = PMW_GetDayNo();
    human_team = PMW_FindHumanTeam();
    GetNumberOfFixturesToday(&human_1st_team_slot, &other_fixtures);
    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate == day_no) {
            break;
        }
    }

    if (human_1st_team_slot >= 0) {
        GetSomeUsefulCompetitionInfo(human_1st_team_slot, &human_div, &human_cup, &human_round);
    } else {
        human_div = GetDivision(human_team);
    }
    GetNumberOfFixturesToday(&human_1st_team_slot, &other_fixtures);
    return human_1st_team_slot > 0;
}

/*
================
ResetTimerBar
================
*/
void ResetTimerBar(void)
{
    TimerBarMax = -1;
    TimerBarValue = -1;
}

/*
================
CheckForNextComp

guess: the country (0 to 6) in whose club football a team plays next. The matches of national teams give -1, and club football, which has the numbers
below 115, isn't in this game any more; what is left are the days to pick the squad, which give 6.
================
*/
short CheckForNextComp(short Team)
{
    short slot;
    short comp;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        comp = FixtureInfo[slot].Competition;
        if (comp != FIXTURE_FRIENDLY && FixtureInfo[slot].FixtureDate >= DayNo &&
                (FixtureInfo[slot].HomeTeam == Team || FixtureInfo[slot].AwayTeam == Team)) {
            if (comp > 4 && comp < 21) {
                return 0;
            } else if (comp > 20 && comp < 37) {
                return 1;
            } else if (comp > 36 && comp < 53) {
                return 2;
            } else if (comp > 52 && comp < 69) {
                return 3;
            } else if (comp > 68 && comp < 85) {
                return 4;
            } else if (comp > 84 && comp < 101) {
                return 6;
            } else if (comp > 100 && comp < 117) {
                return 6;
            } else {
                return -1;
            }
        }
    }
    return -1;
}

/*
================
FindDayNo

The number of the next day with this date, counted as DayNo. Behind day 365 it begins again with 0.
================
*/
short FindDayNo(short WantDate, short WantMonth)
{
    short start;
    short tempdate;
    short tempmonth;
    short tempyear;
    short i;

    start = DayNo;
    tempdate = Date;
    tempmonth = Month;
    tempyear = Year;
    while (WantDate != tempdate || WantMonth != tempmonth) {
        i = MonthTable[tempmonth];
        if (tempmonth == 1 && tempyear % 4 == 0) {
            i++;
        }
        if (tempdate < i) {
            tempdate++;
        } else {
            tempmonth++;
            if (tempmonth > 11) {
                tempmonth = 0;
                tempyear++;
            }
            tempdate = 1;
        }
        start++;
        if (start > 365) {
            start = 0;
        }
    }
    return start;
}

/*
================
FindDateSlot

The number of a day, counted from 8 July 2000. The date must not be earlier.
================
*/
short FindDateSlot(short FindDate, short FindMonth, short FindYear)
{
    short i;
    short tempdate;
    short tempmonth;
    short tempyear;
    short slot;

    tempdate = 8;
    tempmonth = 6;
    tempyear = 2000;
    slot = 0;
    while (tempyear != FindYear || tempmonth != FindMonth || tempdate != FindDate) {
        if (tempyear < FindYear) {
            while (tempyear < FindYear) {
                i = MonthTable[tempmonth];
                if (tempmonth == 1 && (tempyear % 4 == 0 || tempyear == 2000)) {
                    i++;
                }
                if (tempdate < i) {
                    tempdate++;
                    slot++;
                } else {
                    tempmonth++;
                    if (tempmonth > 11) {
                        tempyear++;
                        tempmonth = 0;
                    }
                    tempdate = 1;
                    slot++;
                }
            }
        } else if (tempmonth < FindMonth) {
            while (tempmonth < FindMonth) {
                i = MonthTable[tempmonth];
                if (tempmonth == 1 && (tempyear % 4 == 0 || tempyear == 2000)) {
                    i++;
                }
                if (tempdate < i) {
                    tempdate++;
                    slot++;
                } else {
                    tempmonth++;
                    tempdate = 1;
                    slot++;
                }
            }
        } else if (tempdate < FindDate) {
            tempdate++;
            slot++;
        }
    }
    return slot;
}

/*
================
SetupDefaultFixtures

Enters the matches that stand fixed from the start: the qualification for the World Cup and England's friendly matches. The player's own team gets a
training match two days before each, and a week before a day to pick the squad, unless it has been together in that week. In the French version France
plays in the place of England.
================
*/
void SetupDefaultFixtures(void)
{
    short i;
    short Home;
    short Away;
    short Month;
    short Date;
    short Year;
    short Group;
    short slot;
    short safe;

    i = 0;
    while (DefaultFixtures[i].Group > 0) {
        Group = DefaultFixtures[i].Group;
        Home = DefaultFixtures[i].Home;
        Away = DefaultFixtures[i].Away;
        Month = DefaultFixtures[i].Month;
        Date = DefaultFixtures[i].Date;
        Year = DefaultFixtures[i].Year;
        SetDivision(Home, Group);
        SetDivision(Away, Group);
        if (Main_Lang == NATION_FRANCE) {
            if (Home == NATION_ENGLAND) {
                Home = Main_Lang;
            }
            if (Away == NATION_ENGLAND) {
                Away = Main_Lang;
            }
        }
        slot = FindDateSlot(Date, Month, Year);
        if (Home == Base || Away == Base) {
            safe = NewSquadPick(slot);
        } else {
            safe = 0;
        }
        if ((Home == Base || Away == Base) && safe == 0) {
            StoreFixture(slot - 7, FIXTURE_PICK_SQUAD, Home, Away, 0);
        }
        if (Home == Base || Away == Base) {
            StoreFixture(slot - 2, FIXTURE_TRAINING, Home, Away, 0);
        }
        StoreFixture(slot, FIXTURE_QUALIFIER, Home, Away, 0);
        i++;
    }

    i = 0;
    while (DefaultFriendlies[i].Group != -1) {
        Group = DefaultFriendlies[i].Group;
        Home = DefaultFriendlies[i].Home;
        Away = DefaultFriendlies[i].Away;
        Month = DefaultFriendlies[i].Month;
        Date = DefaultFriendlies[i].Date;
        Year = DefaultFriendlies[i].Year;
        if (Main_Lang == NATION_FRANCE) {
            if (Home == NATION_ENGLAND) {
                Home = Main_Lang;
            }
            if (Away == NATION_ENGLAND) {
                Away = Main_Lang;
            }
        }
        slot = FindDateSlot(Date, Month, Year);
        if (Home == Base || Away == Base) {
            safe = NewSquadPick(slot);
        } else {
            safe = 0;
        }
        if ((Home == Base || Away == Base) && safe == 0 && Group != 0) {
            StoreFixture(slot - 7, FIXTURE_PICK_SQUAD, Home, Away, 0);
        }
        if (Home == Base || Away == Base) {
            if (Home != 68 && Home != 64) {    // South Korea and Cameroon, the last two matches before the World Cup
                StoreFixture(slot - 2, FIXTURE_TRAINING, Home, Away, 0);
            }
        }
        StoreFixture(slot, FIXTURE_FRIENDLY, Home, Away, 0);
        i++;
    }
}

/*
================
OverToUlrikaKaKaKa

The player's score at the end of the World Cup, up to 100: for each match the opponent's place in the ranking and the own goals count, and a victory
counts more the later the round
================
*/
long OverToUlrikaKaKaKa(void)
{
    short i;
    long score;
    long temp;
    long opponent;

    score = 0;
    opponent = 0;
    for (i = 0; i < MAX_FIXTURES; i++) {
        if (FixtureInfo[i].FixtureDate < DayNo) {
            // BUG: matches away from home are left out, so the second half below is never reached
            if (FixtureInfo[i].HomeTeam == Base || FixtureInfo[i].AwayTeam != Base) {
                if (FixtureInfo[i].Competition >= FIXTURE_FRIENDLY) {
                    temp = FixtureInfo[i].Competition - FIXTURE_TRAINING;
                    if (FixtureInfo[i].HomeTeam == Base) {
                        opponent = 171 - Ranking[FixtureInfo[i].AwayTeam];
                        opponent *= FixtureInfo[i].HomeScore;
                        if (FixtureInfo[i].HomeScore > FixtureInfo[i].AwayScore) {
                            opponent *= temp;
                        }
                    } else if (FixtureInfo[i].AwayTeam == Base) {
                        if (FixtureInfo[i].Competition == FIXTURE_QUALIFIER) {
                            temp *= 2;
                        }
                        opponent = 171 - Ranking[FixtureInfo[i].HomeTeam];
                        opponent *= FixtureInfo[i].AwayScore;
                        if (FixtureInfo[i].AwayScore > FixtureInfo[i].HomeScore) {
                            opponent *= temp;
                        }
                    }
                }
            }
        }
        score += opponent;    // BUG: also for all entries that are no own match, and each adds the last own one once more
    }
    score /= 7500;
    if (score > 100) {
        score = 100;
    }
    return score;
}

/*
================
NewSquadPick

1 if the player's team has something to do in the seven days before a day, so that no new squad has to be picked for it
================
*/
short NewSquadPick(short TheDayNo)
{
    short i;

    for (i = 0; i < MAX_FIXTURES; i++) {
        if (FixtureInfo[i].FixtureDate < TheDayNo) {
            if (FixtureInfo[i].HomeTeam == Base || FixtureInfo[i].AwayTeam == Base) {
                if (FixtureInfo[i].FixtureDate >= TheDayNo - 7) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
