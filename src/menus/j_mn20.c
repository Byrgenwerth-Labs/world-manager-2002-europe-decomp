// j_mn20.c -- the day of a match: the player's own and all others, the screens in front of it, and the box with the news

#include "common.h"

extern void ClearHotspotList(NonMenuSysHotspotT *hotspot_list);
extern short DayNo;
static void DoDaftMenuInternal(short x0, short y0, short w, short h, short tabrow);
static void DoDaftMenu(void);
static short DivisionGettingFunction(short club);
static short NonFriendlyPlayedToday(void);
static void SetupPreMatchInfo(short slot);
static void DoMatchdayMenuOption(void);
static void AddEventToNewsList(char *message);
static void DoDailyNews(void);
static void DoPause(long pause_time);
static void InitNewsMessage(char *buffer, short message_no);
static void InsertTextInMessage(char *message, char *text, char *placeholder);

NonMenuSysHotspotT GameType_Hotspots[30] = { { 501, 65, 457, 507, 20, 10, (void *) 1704, 2, Var1, 5 } };
short MatchdayMenuOption;
MatchdayInfoT MatchdayInfo;
int8 NewsItemScroll;
static char NewsItems[4][150];
long NewsReportedTime[4];
int8 NextNewsItemIndex;
NewsFlagT NewsFlag;
static short TheEnd;
MatchdayFuncT MatchdayFunc;
static short GlobalHumanSlot;
NonMenuSysHotspotT MatchdayMenuHotspotList[30];

/*
================
DoDaftMenuInternal

The screen in front of the matches of a day: the competition, the round and the two teams, and the cup when it isn't a friendly
================
*/
static void DoDaftMenuInternal(short x0, short y0, short w, short h, short tabrow)
{
    DoFont(1);
    DoColour(1, FCOL_White);
    DoText(320, 21, 1705, ALIGN_CENTRE);
    DoFont(0);
    if (NonFriendlyPlayedToday() == TRUE) {
        DoTextAddr(180, 100, CompNameBuffer[0], ALIGN_CENTRE);
        DoTextAddr(180, 160, CompNameBuffer[1], ALIGN_CENTRE);
        DoTextAddr(180, 240, TeamNameBuffer[0], ALIGN_CENTRE);
        DoText(180, 300, 152, ALIGN_CENTRE);
        DoTextAddr(180, 360, TeamNameBuffer[1], ALIGN_CENTRE);
        DoGraphic(361, 54, GetCompCup(PM2000_GetMatchdaySlotForHuman(PMW_GetDayNo())) + 2745, ALIGN_TOPLEFT);
        return;
    }
    DoTextAddr(320, 100, CompNameBuffer[0], ALIGN_CENTRE);
    DoTextAddr(320, 160, CompNameBuffer[1], ALIGN_CENTRE);
    DoTextAddr(320, 240, TeamNameBuffer[0], ALIGN_CENTRE);
    DoText(320, 300, 152, ALIGN_CENTRE);
    DoTextAddr(320, 360, TeamNameBuffer[1], ALIGN_CENTRE);
}

/*
================
DoDaftMenu

That screen, for a while or until a button is pressed
================
*/
static void DoDaftMenu(void)
{
    DoBackground(MatchDayBackground);
    DoDaftMenuInternal(0, 0, 0, 0, 0);
    FinishedDrawing();
    DelayWithInput(100);
}

/*
================
GetTheOrdinarys

The text that makes an ordinal of Num: "st", "nd", "rd" or "th"
================
*/
short GetTheOrdinarys(short Num)
{
    if (Num >= 11 && Num <= 13) {
        return 266;
    }
    if (Num % 10 == 1) {
        return 263;
    }
    if (Num % 10 == 2) {
        return 264;
    }
    if (Num % 10 == 3) {
        return 265;
    }
    return 266;
}

/*
================
NonFriendlyPlayedToday

Is there a match today that isn't a training match?
================
*/
static short NonFriendlyPlayedToday(void)
{
    short today;
    short slot;

    today = PMW_GetDayNo();
    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (PMW_GetFixtureDate(slot) == today && PMW_GetCompetition(slot) != FIXTURE_TRAINING) {
            return TRUE;
        }
    }
    return FALSE;
}

/*
================
DoMatchdayControlMenu

Runs a day: with a match of the player's own first the screens in front of it, while the other matches are played one after the other, and then the match.
The matches of a day without him are played behind a box that says so. The results follow, and at last the date for the next day.
================
*/
short DoMatchdayControlMenu(short human_comp_fixtures, short other_fixtures)
{
    short mouse_x;
    short mouse_y;
    long mouse_buttons;
    short temp_slot;
    short match_no;
    short matches_left;
    short last_option;
    short GfxW;
    short GfxH;

    {
        short weekday;
        short day_of_mth;
        short month;
        short year;

        JustGetTheFuckingDate(PMW_GetSeasonNo(), PMW_GetDayNo(), &weekday, &day_of_mth, &month, &year);
        if (day_of_mth == 1 && month == 11 && year == 2001) {
            DrawMenu_S_MN22();
        }
    }

    for (PenaltyGame = 0; PenaltyGame < 32; PenaltyGame++) {
        PenaltyWinners[PenaltyGame].Slot = -1;
    }
    PenaltyGame = 0;
    MatchEventNo = 0;
    MonitoredMatches = 0;
    PMW_AnyMatchRecording();
    GlobalFlags2000.FinishedHumanCompFixtures = FALSE;
    GlobalFlags2000.DoMultitaskPredict = FALSE;
    GlobalFlags2000.Matchday_GoToGame = FALSE;
    match_no = 0;

    Auto_SetUp_Menus(2);

    if (human_comp_fixtures > 0) {
        if (human_comp_fixtures == 1) {
            GlobalFlags2000.FinishedHumanCompFixtures = TRUE;
        } else {
            GlobalFlags2000.DoMultitaskPredict = TRUE;
        }
        Init_MatchdayMenus();

        if (FixtureInfo[GlobalHumanSlot].Competition == FIXTURE_PICK_SQUAD) {
            DrawMenu_A_MN3(FIXTURE_PICK_SQUAD);
            PMW_PlayDay(&GlobalHumanSlot);
        } else if (FixtureInfo[GlobalHumanSlot].Competition == FIXTURE_PICK_FINALS_SQUAD) {
            DrawMenu_A_MN3(FIXTURE_PICK_FINALS_SQUAD);
            PMW_PlayDay(&GlobalHumanSlot);
        } else if (FixtureInfo[GlobalHumanSlot].Competition == FIXTURE_TRAINING) {
            DrawMenu_A_MN3(FIXTURE_TRAINING);
            PMW_PlayDay(&GlobalHumanSlot);
        } else {
            MatchdayMenuOption = MATCHDAY_MAIN_SCREEN;
            last_option = MATCHDAY_MAIN_SCREEN;
            GlobalFlags2000.Matchday_NewMenu = TRUE;
            MousePointerOnVSync();
            ReplaceCursorAt(133, 450);

            while (MatchdayMenuOption != MATCHDAY_GOTO_GAME) {
                DoMatchdayMenuOption();
                if (!GlobalFlags2000.FinishedHumanCompFixtures) {
                    PMW_PlayDay(&temp_slot);
                    match_no++;
                    if (match_no >= human_comp_fixtures - 1) {
                        GlobalFlags2000.FinishedHumanCompFixtures = TRUE;
                    }
                }
                if (MatchdayMenuOption < MATCHDAY_GOTO_GAME) {
                    last_option = MatchdayMenuOption;
                }
                CheckForMatchdayMenuMouseClick();
            }
            MousePointerNotOnVSync();
            GlobalFlags2000.DoMultitaskPredict = FALSE;

            while (!GlobalFlags2000.FinishedHumanCompFixtures) {
                PMW_PlayDay(&temp_slot);
                match_no++;
                if (match_no >= human_comp_fixtures - 1) {
                    GlobalFlags2000.FinishedHumanCompFixtures = TRUE;
                }
            }

            MatchdayMenuOption = last_option;
            GlobalFlags2000.Matchday_NewMenu = TRUE;
            DoMatchdayMenuOption();
            MatchdayMenuOption = MATCHDAY_GOTO_GAME;

            do {
                DoMatchdayMenuOption();
                CheckForMatchdayMenuMouseClick();
            } while (MatchdayMenuOption < MATCHDAY_HIGHLIGHTS);

            PMW_PlayDay(&temp_slot);
        }
    }

    if (other_fixtures > 0) {
        DoFont(1);
        DoBackground(B_New2);
        BGComplete();

        DoFont(2);
        DoBGRestore(640, 0, 175, 42, ALIGN_TOPRIGHT);
        DoTextAddr(570, 20, Datestring1, ALIGN_BOTTOMRIGHT);
        DoTextAddr(570, 18, Datestring2, ALIGN_TOPRIGHT);
        DoFont(1);
        RetGraphicSize(56, &GfxW, &GfxH);
        DoGraphic(320, 240, 56, ALIGN_CENTRE);
        XDoTextAddr(330 - GfxW / 2, 240 - GfxH / 2, GetTextAddr(1594), ALIGN_CENTRE, GfxW - 20, GfxH);
        FinishedDrawing();
        RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);

        TimerBarMax = other_fixtures;
        TimerBarValue = 0;
        DoFont(2);

        matches_left = other_fixtures;
        while (matches_left > 0) {
            TimerBarValue++;
            PMW_PlayDay(&temp_slot);
            DoGraphic(320, 240, 56, ALIGN_CENTRE);
            match_no++;
            matches_left--;
        }
    }

    if (match_no > 0) {
        Leg1 = 0;
        if (human_comp_fixtures != 0 || NonFriendlyPlayedToday()) {
            DoMenu(Menu_J_MN13);
        }
    }

    if (DecideWhatToPlay == 0 || DecideWhatToPlay == 1) {
        printf("%d %d - UMM YES\n", DayNo, 365);

        if (GlobalFlags2000.NewSpellOfBusiness) {
            DoBackground(B_New2);
            BGComplete();
            RetGraphicSize(56, &GfxW, &GfxH);
            DoGraphic(320, 240, 56, ALIGN_CENTRE);
            DoFont(1);
            XDoTextAddr(330 - GfxW / 2, 240 - GfxH / 2, GetTextAddr(1807), ALIGN_CENTRE, GfxW - 20, GfxH);
            FinishedDrawing();
            RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);
        }

        DoFont(1);
        DoFont(2);
        DoBGRestore(640, 0, 175, 42, ALIGN_TOPRIGHT);
        DoTextAddr(570, 20, Datestring1, ALIGN_BOTTOMRIGHT);
        DoTextAddr(570, 18, Datestring2, ALIGN_TOPRIGHT);
        DoGraphic(578, -16, Dateicon1, ALIGN_TOPLEFT);
        DoGraphic(587, -10, Dateicon2, ALIGN_TOPLEFT);
        RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);
        DoFont(2);
    }

    GlobalFlags2000.NewSpellOfBusiness = FALSE;
    return MENU_EXIT;
}

/*
================
Init_MatchdayMenus

What the screens in front of the player's own match show of it, with the names of the teams and of all players
================
*/
void Init_MatchdayMenus(void)
{
    short i;
    short slot;    // our name

    slot = PM2000_GetMatchdaySlotForHuman(PMW_GetDayNo());
    if (slot >= 0) {
        GlobalHumanSlot = slot;
        MatchDayBackground = B_New2;
        SetupPreMatchInfo(slot);
        PM2000_SetupCompNameBuffer(slot, 2);

        sprintf(TeamNameBuffer[0], "%s", PMW_GetInternationalTeamName(MatchdayInfo.team[0]));
        sprintf(TeamNameBuffer[1], "%s", PMW_GetInternationalTeamName(MatchdayInfo.team[1]));

        for (i = 0; i < MatchdayInfo.subs + 11; i++) {
            if (MatchdayInfo.squad[0][i].player_no == -1) {
                sprintf(PlayerNameBuffer[0][i], "(?UNKNOWN?)");
                MatchdayInfo.squad[0][i].player_no = 0;
                printf("Empty shirt number in home team\n");
            } else {
                sprintf(PlayerNameBuffer[0][i], "%s", PMW_GetPlayerNameStr(MatchdayInfo.squad[0][i].player_no));
            }

            if (MatchdayInfo.squad[1][i].player_no == -1) {
                sprintf(PlayerNameBuffer[1][i], "(?UNKNOWN?)");
                MatchdayInfo.squad[1][i].player_no = 0;
                printf("Empty shirt number in away team\n");
            } else {
                sprintf(PlayerNameBuffer[1][i], "%s", PMW_GetPlayerNameStr(MatchdayInfo.squad[1][i].player_no));
            }
        }
    }
}

/*
================
SetupPreMatchInfo

Collects in MatchdayInfo what the player should know about match number slot: both squads by shirt number, and of the opponent the record in the league, the
last five matches, the best and the most successful players, and both teams' tactics
================
*/
static void SetupPreMatchInfo(short slot)
{
    short i;
    short j;
    short team;
    short human_team;
    short shirt;
    short day_no;
    short oppo_team;
    short count;
    short count2;
    TopMenT oppo_stars[32];
    TopMenT oppo_hotshots[32];
    TopMenT temp;
    short squad_size;

    human_team = PMW_FindHumanTeam();
    MatchdayInfo.team[0] = PMW_GetHomeTeam(slot);
    MatchdayInfo.team[1] = PMW_GetAwayTeam(slot);
    MatchdayInfo.venue = FixtureInfo[slot].Venue;
    if (FixtureInfo[slot].Competition == FIXTURE_TRAINING) {
        MatchdayInfo.subs = 5;
    }

    for (team = 0; team < 2; team++) {
        for (shirt = 0; shirt < 16; shirt++) {
            MatchdayInfo.squad[team][shirt].player_no = -1;
        }
    }

    for (team = 0; team < 2; team++) {
        ManagerNo = FindManager(MatchdayInfo.team[team]);
        PMW_GetSquad(MatchdayInfo.team[team]);
        PMW_PickSpareShirts(PMW_GetNationBase(), 5, 0);
        if (human_team != MatchdayInfo.team[team]) {
            PickSide(MatchdayInfo.team[team], MatchdayInfo.subs, 0, FixtureInfo[slot].Competition);
        }

        for (shirt = 0; shirt < MatchdayInfo.subs + 11; shirt++) {
            for (i = 0; i < 32; i++) {
                if (Squad[i] >= 0 && PMW_GetShirtNo(Squad[i]) == shirt + 1) {
                    MatchdayInfo.squad[team][shirt].player_no = Squad[i];
                    break;
                }
            }
        }
    }

    oppo_team = human_team == MatchdayInfo.team[0];

    MatchdayInfo.DomesticOpposition = PMW_GetNation(MatchdayInfo.team[oppo_team]) == PMW_GetNationBase();

    PMW_GetHomeLeagueInfo(MatchdayInfo.team[oppo_team], &MatchdayInfo.oppo_record[0][0], &MatchdayInfo.oppo_record[0][1], &MatchdayInfo.oppo_record[0][2],
                          &MatchdayInfo.oppo_record[0][3], &MatchdayInfo.oppo_record[0][4], 0);
    PMW_GetAwayLeagueInfo(MatchdayInfo.team[oppo_team], &MatchdayInfo.oppo_record[1][0], &MatchdayInfo.oppo_record[1][1], &MatchdayInfo.oppo_record[1][2],
                          &MatchdayInfo.oppo_record[1][3], &MatchdayInfo.oppo_record[1][4]);

    for (i = 0; i < 5; i++) {
        MatchdayInfo.oppo_results[i] = -1;
    }

    day_no = PMW_GetDayNo();
    count = 0;
    for (i = MAX_FIXTURES - 1; i >= 0; i--) {
        if (FixtureInfo[i].FixtureDate < day_no) {
            if (FixtureInfo[i].HomeTeam == MatchdayInfo.team[oppo_team] || FixtureInfo[i].AwayTeam == MatchdayInfo.team[oppo_team]) {
                if (FixtureInfo[i].Competition >= 0 && FixtureInfo[i].Competition <= 3) {
                    MatchdayInfo.oppo_results[count] = i;
                    count++;
                    if (count >= 5) {
                        break;
                    }
                }
            }
        }
    }

    PMW_GetSquad(MatchdayInfo.team[oppo_team]);

    for (i = 0; i < 32; i++) {
        oppo_stars[i].player_no = -1;
        oppo_hotshots[i].player_no = -1;
    }

    for (i = 0, count2 = 0, count = 0, squad_size = 0; i < 32; i++) {
        if (Squad[i] >= 0) {
            squad_size++;
            oppo_stars[i].player_no = Squad[i];
            oppo_hotshots[i].player_no = Squad[i];
            shirt = PMW_GetShirtNo(Squad[i]);
            oppo_stars[i].data = PMW_GetPerformance(Squad[i]);
            if (oppo_stars[i].data > 0) {
                count++;
            }
            if (PMW_GetPositionType(oppo_hotshots[i].player_no) != 0) {
                oppo_hotshots[i].data = PMW_GetGoals(Squad[i]);
                if (oppo_hotshots[i].data > 0) {
                    count2++;
                }
            } else {
                oppo_hotshots[i].data = 0;
            }

            if (shirt > 0 && shirt <= MatchdayInfo.subs + 11) {
                if (shirt <= 11) {
                    oppo_stars[i].availability = 0;
                    oppo_hotshots[i].availability = 0;
                } else {
                    oppo_stars[i].availability = 1;
                    oppo_hotshots[i].availability = 1;
                }
            } else if (GetSuspended(Squad[i])) {
                oppo_stars[i].availability = 3;
                oppo_hotshots[i].availability = 3;
            } else if (PMW_GetInjuryFlag(Squad[i])) {
                oppo_stars[i].availability = 4;
                oppo_hotshots[i].availability = 4;
            } else if (PMW_GetIntDuty(Squad[i])) {
                oppo_stars[i].availability = 5;
                oppo_hotshots[i].availability = 5;
            } else {
                oppo_stars[i].availability = 2;
                oppo_hotshots[i].availability = 2;
            }
        }
    }

    for (i = 0; i < 8; i++) {
        MatchdayInfo.oppo_stars[i].player_no = -1;
    }
    for (i = 0; i < squad_size - 1; i++) {
        for (j = i + 1; j < squad_size; j++) {
            if (oppo_stars[i].data < oppo_stars[j].data) {
                temp = oppo_stars[i];
                oppo_stars[i] = oppo_stars[j];
                oppo_stars[j] = temp;
            }
        }
    }
    for (i = 0; i < count && i < 8; i++) {
        MatchdayInfo.oppo_stars[i] = oppo_stars[i];
    }

    for (i = 0; i < 8; i++) {
        MatchdayInfo.oppo_hotshots[i].player_no = -1;
    }
    for (i = 0; i < squad_size - 1; i++) {
        for (j = i + 1; j < squad_size; j++) {
            if (oppo_hotshots[i].data < oppo_hotshots[j].data) {
                temp = oppo_hotshots[i];
                oppo_hotshots[i] = oppo_hotshots[j];
                oppo_hotshots[j] = temp;
            }
        }
    }
    for (i = 0; i < count2 && i < 8; i++) {
        MatchdayInfo.oppo_hotshots[i] = oppo_hotshots[i];
    }

    for (team = 0; team < 2; team++) {
        if (PMW_FindHumanTeam() == MatchdayInfo.team[team]) {
            memcpy(MatchdayInfo.player_tactics[team], GetHumanTacticData(HumanTacticNumber), sizeof(MatchdayInfo.player_tactics[team]));
        } else {
            NewTacticCreation(team, GetTactic(FindManager(MatchdayInfo.team[team])),
                              GetPersonalityStat(FindManager(MatchdayInfo.team[team]), STAT_AGGRESSION) / 2,
                              GetPersonalityStat(FindManager(MatchdayInfo.team[team]), STAT_INTELLIGENCE) / 2,
                              GetPhysicalStat(FindManager(MatchdayInfo.team[team]), STAT_COMPOSURE) / 2, 1, -1);
            memcpy(MatchdayInfo.player_tactics[team], InGameTactics[team], sizeof(MatchdayInfo.player_tactics[team]));
        }
    }
}

/*
================
GiveOutMenuHSListAddr

The buttons of the screens in front of a match
================
*/
NonMenuSysHotspotT *GiveOutMenuHSListAddr(void)
{
    return MatchdayMenuHotspotList;
}

/*
================
CreateMatchdayMenuHotspotList

Fills that list anew from hotspot_list
================
*/
void CreateMatchdayMenuHotspotList(NonMenuSysHotspotT *hotspot_list)
{
    ClearHotspotList(MatchdayMenuHotspotList);
    AddSetOfHotspotsToList(MatchdayMenuHotspotList, hotspot_list, 0, 0);
}

/*
================
DoMatchdayMenuButtons

Draws the buttons of the list. Types below 500 have only a text.
================
*/
void DoMatchdayMenuButtons(NonMenuSysHotspotT *hotspot_list)
{
    short i = 0;    // our name

    DoFont(2);
    DoColour(4, 0);
    DoColour(2, 0x1C0730);

    while (hotspot_list[i].Type != 0) {
        if (hotspot_list[i].Type >= 500) {
            DoButton(hotspot_list[i].XPos, hotspot_list[i].YPos, hotspot_list[i].XSize, hotspot_list[i].YSize);
        }
        DoNonMenuSysButtonText(&hotspot_list[i]);
        i++;
    }
}

/*
================
DoMatchdayMenuOption

Does what MatchdayMenuOption asks for: draws a new screen, or sets up how the match goes on, with highlights, watched or in a quick form
================
*/
static void DoMatchdayMenuOption(void)
{
    short MousePointerWasOnVSync;

    if (GlobalFlags2000.Matchday_NewMenu) {
        MousePointerWasOnVSync = !IsMousePointerNotOnVSync;
        if (MousePointerWasOnVSync) {
            MousePointerNotOnVSync();
        }

        switch (MatchdayMenuOption) {
        case MATCHDAY_GOTO_GAME:
            GlobalFlags2000.DoMultitaskPredict = FALSE;
            GlobalFlags2000.Matchday_GoToGame = TRUE;
            break;
        case MATCHDAY_MAIN_SCREEN:
            DrawMenu_J_MN17();
            break;
        case MATCHDAY_OPPOSITION:
            DrawMenu_J_MN19();
            break;
        }

        if (MousePointerWasOnVSync) {
            MousePointerOnVSync();
        }
        GlobalFlags2000.Matchday_NewMenu = FALSE;
        GlobalFlags2000.WaitForMouseDepress = TRUE;
    } else {
        switch (MatchdayMenuOption) {
        case MATCHDAY_HIGHLIGHTS:
            flag.ShowMatch = FALSE;
            GameOption = 1;
            PS22001ScannerQWatch = 0;
            break;
        case MATCHDAY_WATCH:
            flag.ShowMatch = FALSE;
            GameOption = 2;
            QuickWatch = 0;
            PS22001ScannerQWatch = 2;
            break;
        case MATCHDAY_Q_WATCH:
            flag.ShowMatch = FALSE;
            GameOption = 2;
            QuickWatch = 2;
            PS22001ScannerQWatch = 1;
            break;
        }
    }
}

/*
================
CheckForMatchdayMenuMouseClick

Takes a press of a button on the screens in front of a match. After a new screen the button must be let go first.
================
*/
void CheckForMatchdayMenuMouseClick(void)
{
    short mouse_x;
    short mouse_y;
    long mouse_buttons;

    RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);

    if ((MatchdayFunc = CheckNonMenuSysHotspots(MatchdayMenuHotspotList, mouse_x, mouse_y, mouse_buttons)) != -1) {
        if (!GlobalFlags2000.WaitForMouseDepress) {
            MatchdayMenuOption = MatchdayFunc;
            if (MatchdayMenuOption < MATCHDAY_HIGHLIGHTS) {
                GlobalFlags2000.Matchday_NewMenu = TRUE;
            }
            DoMatchdayMenuOption();
            RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);
        }
    } else {
        GlobalFlags2000.WaitForMouseDepress = FALSE;
    }
}

/*
================
DivisionGettingFunction

The club's division, or 4 for one of another country and for none
================
*/
static short DivisionGettingFunction(short club)
{
    if (club == TEAM_NONE || PMW_GetNation(club) != PMW_GetNationBase()) {
        return 4;
    }
    return PMW_GetDivision(club);
}

/*
================
DoTransferNews2

The news of a transfer or a loan, when one of the clubs plays in the division of the player's own or he wants to hear of all
================
*/
void DoTransferNews2(short player, short club_from, short club_to, long fee, short loan)
{
    char message[300];
    char team1[30];
    char team2[30];
    short division;    // our name

    division = PMW_GetDivision(PMW_FindHumanTeam());
    if (DrLowruitsMessageLevelHouse != 0 || DivisionGettingFunction(club_from) == division || DivisionGettingFunction(club_to) == division) {
        sprintf(team1, "%s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(club_to))));
        sprintf(team2, "%s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(club_from))));
        if (loan) {
            InitNewsMessage(message, 1264);
            InsertTextInMessage(message, team2, "$1t");
        } else if (club_from == TEAM_NONE) {
            InitNewsMessage(message, 1267);
        } else if (fee > 0) {
            NumberType = 2;
            InitNewsMessage(message, 1262);
            InsertTextInMessage(message, team2, "$1t");
            InsertTextInMessage(message, Number2Str(fee), "$0m");
            NumberType = 0;
        } else {
            InitNewsMessage(message, 1263);
            InsertTextInMessage(message, team2, "$1t");
        }
        InsertTextInMessage(message, PMW_GetPlayerNameStr(player), "$0p");
        InsertTextInMessage(message, team1, "$0t");
        AddEventToNewsList(message);
        DoDailyNews();
    }
}

/*
================
DoSackingNews2

The news that a manager was sacked, or that he left by himself, when it is of the player's own division or he wants to hear of all
================
*/
void DoSackingNews2(short club, short manager, short sacked)
{
    char message[300];

    PMW_GetDivision(PMW_FindHumanTeam());
    if (DrLowruitsMessageLevelHouse != 0 || DivisionGettingFunction(club) == PMW_GetDivision(PMW_FindHumanTeam())) {
        if (sacked) {
            InitNewsMessage(message, 1260);
        } else {
            InitNewsMessage(message, 1261);
        }
        InsertTextInMessage(message, GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(club))), "$0t");
        InsertTextInMessage(message, PMW_GetPlayerNameStr(manager), "$0p");
        AddEventToNewsList(message);
        DoDailyNews();
    }
}

/*
================
DoAppointmentNews2

The news of a new manager, like DoSackingNews2()
================
*/
void DoAppointmentNews2(short club, short manager)
{
    char message[300];

    PMW_GetDivision(PMW_FindHumanTeam());
    if (DrLowruitsMessageLevelHouse != 0 || DivisionGettingFunction(club) == PMW_GetDivision(PMW_FindHumanTeam())) {
        InitNewsMessage(message, 1266);
        InsertTextInMessage(message, GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(club))), "$0t");
        InsertTextInMessage(message, PMW_GetPlayerNameStr(manager), "$0p");
        AddEventToNewsList(message);
        DoDailyNews();
    }
}

/*
================
DoAwolNews2

The news of a player who has disappeared, like DoSackingNews2()
================
*/
void DoAwolNews2(short club, short player)
{
    char message[300];

    PMW_GetDivision(PMW_FindHumanTeam());
    if (DrLowruitsMessageLevelHouse != 0 || DivisionGettingFunction(club) == PMW_GetDivision(PMW_FindHumanTeam())) {
        InitNewsMessage(message, 1265);
        InsertTextInMessage(message, GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(club))), "$0t");
        InsertTextInMessage(message, PMW_GetPlayerNameStr(player), "$0p");
        AddEventToNewsList(message);
        DoDailyNews();
    }
}

/*
================
AddEventToNewsList

Puts message into the list of the four last ones, over the oldest. When the one that will go next is less than a second old, DoDailyNews() waits.
================
*/
static void AddEventToNewsList(char *message)
{
    short i;
    short j;

    NewsReportedTime[NextNewsItemIndex] = InterruptCounter;

    j = NextNewsItemIndex;
    for (i = 0; i < 3; i++) {
        j--;
        if (j < 0) {
            j = 2;    // BUG: the last of the four messages is number 3
        }
    }

    if (NewsReportedTime[NextNewsItemIndex] - NewsReportedTime[j] < 50) {
        NewsFlag.PauseNews = TRUE;
    }

    strcpy(NewsItems[NextNewsItemIndex], message);

    NextNewsItemIndex++;
    if (NextNewsItemIndex >= 4) {
        NextNewsItemIndex = 0;
        NewsFlag.ListHasWrapped = TRUE;
    }

    if (NewsFlag.ListHasWrapped) {
        NewsItemScroll = NextNewsItemIndex;
    }
}

/*
================
DoDailyNews

The box with the last four messages, the oldest first
================
*/
static void DoDailyNews(void)
{
    short i;
    short j;
    short mouse_x;
    short mouse_y;
    long mouse_buttons;
    short box_w;
    short box_h;
    short max_w;
    short max_h;
    short dummy;
    short old_font;

    if (NewsFlag.PauseNews) {
        DoPause(50);
        NewsFlag.PauseNews = FALSE;
    }

    RetGraphicSize(56, &box_w, &box_h);
    DoGraphic(320, 240, 56, ALIGN_CENTRE);

    max_w = box_w - 120;
    RetCharSize('A', &dummy, &max_h);

    old_font = CurrentFont;
    DoFont(2);
    RetCharSize('A', &dummy, &max_h);

    j = NewsItemScroll;
    for (i = 0; i < 4; i++) {
        XDoTextAddr(380 - box_w / 2, 265 - box_h / 2 + (max_h * 2 + 5) * i, NewsItems[j], ALIGN_CENTRE, max_w, max_h);
        j++;
        if (j >= 4) {
            j = 0;
        }
    }

    RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);
    DoFont(old_font);
}

/*
================
ClearNewsItems

Empties the list of messages
================
*/
void ClearNewsItems(void)
{
    short i;

    for (i = 0; i < 4; i++) {
        NewsItems[i][0] = '\0';
        NewsReportedTime[i] = 0;
    }

    NextNewsItemIndex = 0;
    NewsItemScroll = 0;
    NewsFlag.ListHasWrapped = FALSE;
    NewsFlag.PauseNews = FALSE;
}

/*
================
DoPause

Waits pause_time ticks of the clock
================
*/
static void DoPause(long pause_time)
{
    long pause_start;

    pause_start = InterruptCounter;
    while (InterruptCounter - pause_start < pause_time) {
        VSync();
    }
}

/*
================
InitNewsMessage

Begins a message with a text of the game. One of 299 characters or more ends the program.
================
*/
static void InitNewsMessage(char *buffer, short message_no)
{
    if (strlen(GetTextAddr(message_no)) >= 299) {
        ExitPrintf("J_MN20.C: Text line %d is too long for message buffer", message_no);
    }
    strcpy(buffer, GetTextAddr(message_no));
}

/*
================
InsertTextInMessage

Puts text in the place of the first placeholder in message, and cuts the message off after 299 characters
================
*/
static void InsertTextInMessage(char *message, char *text, char *placeholder)
{
    char temp_buffer[600];
    char last_part[300];
    char *ptr1;

    strcpy(temp_buffer, message);

    ptr1 = strstr(temp_buffer, placeholder);
    if (ptr1) {
        int length = strlen(placeholder);    // our name

        strcpy(last_part, ptr1 + length);
        *ptr1 = '\0';
        strcat(temp_buffer, text);
        strcat(temp_buffer, last_part);
    }

    if (strlen(temp_buffer) >= 299) {
        temp_buffer[299] = '\0';
    }
    strcpy(message, temp_buffer);
}

/*
================
CheckForSquadSelectionMouseClick

Like CheckForMatchdayMenuMouseClick(), for the screen on which the squad is chosen
================
*/
void CheckForSquadSelectionMouseClick(void)
{
    short mouse_x;
    short mouse_y;
    long mouse_buttons;

    RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);

    if ((MatchdayFunc = CheckNonMenuSysHotspots(A_mn3_Hotspots, mouse_x, mouse_y, mouse_buttons)) != -1) {
        if (!GlobalFlags2000.WaitForMouseDepress) {
            MatchdayMenuOption = MatchdayFunc;
            if (MatchdayMenuOption < MATCHDAY_HIGHLIGHTS) {
                GlobalFlags2000.Matchday_NewMenu = TRUE;
            }
            DoMatchdayMenuOption();
            RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);
        }
    } else {
        GlobalFlags2000.WaitForMouseDepress = FALSE;
    }
}
