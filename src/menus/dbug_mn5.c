// dbug_mn5.c -- the debug menu for the soak test

#include "common.h"

static short Func_ToggleSoakMode(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeSoakDay(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeSoakMonth(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeSoakYear(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetSoakToMatchday(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetSoakToCupMatch(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetSoakWeeks(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetSoakMatches(HOTSPOT_ITEM *HS_Ptr);
static short DateHasPassed(short day_no, short year, short new_day_no, short new_year);
static short CalcWeeksInPeriod(short day1, short season1, short day2, short season2);
static short CountMatchesInPeriod(short day1, short season1, short day2, short season2);
static short Func_SetFixedHomeScore(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetFixedAwayScore(HOTSPOT_ITEM *HS_Ptr);
static short Func_ToggleScoreFixing(HOTSPOT_ITEM *HS_Ptr);
static void DrawShadedBackground(short Startx, short Starty, short Width, short Height, short Tabrow);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void Func_on_exit(void);

static struct {
    short day_no;                                   // 0x0
    short season;                                   // 0x2
    short day_of_month;                             // 0x4
    short month;                                    // 0x6
    short year;                                     // 0x8
    short weeks;                                    // 0xA
    short matches;                                  // 0xC
    short slot;                                     // 0xE
} SoakMenuSetting = { -1, -1, -1, -1, -1, -1, -1, -1 };
static int8 NextCupMatchCount = 0;
static int8 ScoresAreFixed = 0;
Debug_DateT SoakDate;
enum { DEBUG_SOAK_TO_DATE = 0, DEBUG_SOAK_TO_MATCHDAY = 1, DEBUG_SOAK_TO_CUP_MATCH = 2, DEBUG_SOAK_X_WEEKS = 3,
        DEBUG_SOAK_X_MATCHES = 4 } SoakOption;

/*
================
Init_DebugMenu5

Sets up the menu for the soak test, in which the game plays on by itself until a chosen day. At the top stand the seven cups of club football with their
next round, below them the day, by date, weeks, matches, the next match or the next cup match. In the middle is the next match of the own team.
At first the day is the day after tomorrow.
================
*/
void Init_DebugMenu5(void)
{
    short round_no;
    short replay;
    short month;
    short day_of_week;
    short day_of_month;
    short i;
    short day_no;
    short weekday;
    short human_team;
    short competition;    // our name
    short new_years_day_no;    // our name

    human_team = PMW_FindHumanTeam();

    if (IsItNewMenu()) {
        if (SoakMenuSetting.season == -1) {
            SoakMenuSetting.season = PMW_GetSeasonNo();
            SoakMenuSetting.year = PMW_GetYear();
            SoakMenuSetting.day_no = PMW_GetDayNo() + 2;
            new_years_day_no = Debug_GetDayNoFromDate(1, 0, 1999, &weekday);

            if (SoakMenuSetting.day_no > new_years_day_no && PMW_GetDay() < new_years_day_no) {
                SoakMenuSetting.year++;
            } else if (SoakMenuSetting.day_no > DaysThisYear(SoakMenuSetting.year)) {
                SoakMenuSetting.day_no -= DaysThisYear(SoakMenuSetting.year);
                SoakMenuSetting.season++;
            }

            PMW_GetFixtureRealDate2(SoakMenuSetting.day_no, &SoakMenuSetting.day_of_month, &SoakMenuSetting.month, &weekday, PMW_GetYear());
            SoakMenuSetting.month--;
            SoakMenuSetting.weeks = 0;
            SoakMenuSetting.matches = 0;
            SoakMenuSetting.slot = -1;
            SoakOption = DEBUG_SOAK_TO_DATE;
        }
    }

    for (i = 0; i < 10; i++) {
        Var3[i] = Var3[i + 20] = -1;
        Var3[i + 10] = -32768;
    }

    for (i = 0; i < 7; i++) {
        competition = Debug_GetCup1stRoundCompNo(i);
        Var1[i] = GetCompetitionNameRound(competition, &round_no, &replay);
        Var1[i + 10] = round_no;
        Var2[i] = Debug_GetDayNoOfNextRound(competition);
        Var2[i + 10] = -1;
        Var2[i + 20] = 626;

        switch (Var2[i]) {
        case -5:
            Var1[i + 10] = -1;
            Var2[i] = -32768;
            Var2[i + 10] = DEBUG_MSG_NO_FIXTURES_LEFT;
            Var2[i + 20] = -1;
            break;

        case -4:
            Var1[i + 10] = -1;
            Var2[i] = -32768;
            Var2[i + 10] = DEBUG_MSG_NO_FIXTURES_FOUND;
            Var2[i + 20] = -1;
            break;

        case -3:
            Var1[i] = -1;
            Var1[i + 10] = -1;
            Var2[i] = -32768;
            Var2[i + 10] = DEBUG_MSG_INVALID_COMPETITION;
            Var2[i + 20] = -1;
            break;

        case -2:
            Var1[i + 10] = -1;
            Var2[i] = -32768;
            Var2[i + 10] = DEBUG_MSG_NOT_A_CUP_COMP;
            Var2[i + 20] = -1;
            break;

        case -1:
            Var2[i] = -32768;
            Var2[i + 10] = -1;
            Var2[i + 20] = -1;
            break;

        default:
            PMW_GetFixtureRealDate2(Var2[i], &day_of_month, &month, &day_of_week, PMW_GetYear());
            Var3[i] = day_of_week + 2;
            Var3[i + 10] = day_of_month;
            Var3[i + 20] = month + 9;
            break;
        }
    }

    for (i = 0; i < 32; i++) {
        Var4[i] = -1;
    }
    Var4[20] = DEBUG_MSG_SOAK_OFF;

    Var4[0] = DEBUG_MSG_SOAK_TO_DATE;
    Var4[2] = DEBUG_MSG_SOAK_FOR;
    Var4[4] = DEBUG_MSG_SOAK_FOR;
    Var4[6] = DEBUG_MSG_SOAK_TO_MATCHDAY;
    Var4[8] = DEBUG_MSG_SOAK_TO_CUP_GAME;

    Var4[1] = Var4[3] = Var4[5] = Var4[7] = Var4[9] = FCOL_spare1;

    Debug_GetDayNoFromDate(SoakMenuSetting.day_of_month, SoakMenuSetting.month, SoakMenuSetting.year, &weekday);
    Var4[10] = weekday + 2;
    Var4[11] = SoakMenuSetting.day_of_month;
    Var4[12] = SoakMenuSetting.month + 9;
    Var4[13] = SoakMenuSetting.year;

    Var4[14] = SoakMenuSetting.weeks;
    if (SoakMenuSetting.weeks == 1) {
        Var4[15] = DEBUG_MSG_WEEK;
    } else {
        Var4[15] = DEBUG_MSG_WEEKS;
    }

    Var4[16] = SoakMenuSetting.matches;
    if (SoakMenuSetting.matches == 1) {
        Var4[17] = DEBUG_MSG_MATCH;
    } else {
        Var4[17] = DEBUG_MSG_MATCHES;
    }

    switch (SoakOption) {
    case DEBUG_SOAK_TO_DATE:
        break;

    case DEBUG_SOAK_TO_MATCHDAY:
        Var4[24] = PMW_GetTeamNameNo(FixtureInfo[SoakMenuSetting.slot].HomeTeam);
        Var4[25] = 152;
        Var4[26] = PMW_GetTeamNameNo(FixtureInfo[SoakMenuSetting.slot].AwayTeam);
        break;

    case DEBUG_SOAK_TO_CUP_MATCH:
        Var4[21] = GetCompetitionNameRound(FixtureInfo[SoakMenuSetting.slot].Competition, &Var4[22], &Var4[23]);
        break;

    case DEBUG_SOAK_X_WEEKS:
        break;

    case DEBUG_SOAK_X_MATCHES:
        break;
    }

    day_no = PMW_GetDayNo();

    for (i = 0; i < MAX_FIXTURES; i++) {
        if (FixtureInfo[i].FixtureDate >= day_no) {
            if (FixtureInfo[i].HomeTeam == human_team || FixtureInfo[i].AwayTeam == human_team) {
                if (FixtureInfo[i].HomeScore == SCORE_NONE && FixtureInfo[i].AwayScore == SCORE_NONE) {
                    break;
                }
            }
        }
    }

    if (i < MAX_FIXTURES) {
        Var5[0] = PMW_GetTeamNameNo(FixtureInfo[i].HomeTeam);
        Var5[2] = PMW_GetTeamNameNo(FixtureInfo[i].AwayTeam);

        if (ScoresAreFixed) {
            Var5[4] = FCOL_White;
            Var5[5] = DEBUG_MSG_FIXING_ON;
        } else {
            Var5[4] = FCOL_spare1;
            Var5[5] = DEBUG_MSG_FIXING_OFF;
        }
    }
}

/*
================
Func_ToggleSoakMode

Does nothing any more
================
*/
static short Func_ToggleSoakMode(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_REDRAW;
}

/*
================
Func_ChangeSoakDay

A day later or, with the other button, earlier, but not before the day after tomorrow
================
*/
static short Func_ChangeSoakDay(HOTSPOT_ITEM *HS_Ptr)
{
    long mouse_buttons;
    short weekday;
    short new_season;
    short day_no;
    short day_of_month;
    short year;
    short month;
    short new_day_no;
    short new_day_of_month;
    short new_month;
    short new_year;
    short old_month;    // our name

    mouse_buttons = GetHotspotButtons();
    NextCupMatchCount = 0;
    day_no = PMW_GetDayNo() + 2;
    year = PMW_GetYear();

    if (day_no > DaysThisYear(year)) {
        day_no -= DaysThisYear(year);
    }

    PMW_GetFixtureRealDate2(day_no, &day_of_month, &month, &weekday, year);
    month--;

    if (mouse_buttons == EXINP_CMD2) {
        new_day_no = SoakMenuSetting.day_no - 1;
        new_year = SoakMenuSetting.year;
        new_season = SoakMenuSetting.season;
        if (new_day_no < 0) {
            new_day_no = DaysThisYear(new_year);
            new_season--;
        }

        PMW_GetFixtureRealDate2(new_day_no, &new_day_of_month, &new_month, &weekday, new_year);
        new_month--;

        if (DateHasPassed(day_no, year, new_day_no, new_year)) {
            return MENU_NOEXIT;
        }

        SoakMenuSetting.season = new_season;
        SoakMenuSetting.day_no = new_day_no;
        SoakMenuSetting.month = new_month;
        SoakMenuSetting.year = new_year;
        SoakMenuSetting.day_of_month = new_day_of_month;
    } else if (mouse_buttons == EXINP_CMD1) {
        if (SoakMenuSetting.day_no == DaysThisYear(SoakMenuSetting.year)) {
            SoakMenuSetting.day_no = 0;
            SoakMenuSetting.season++;
        } else {
            SoakMenuSetting.day_no++;
        }

        old_month = SoakMenuSetting.month;
        PMW_GetFixtureRealDate2(SoakMenuSetting.day_no, &SoakMenuSetting.day_of_month, &SoakMenuSetting.month, &weekday, SoakMenuSetting.year);
        SoakMenuSetting.month--;
        if (SoakMenuSetting.month < old_month) {
            SoakMenuSetting.year++;
        }
    }

    SoakMenuSetting.weeks = CalcWeeksInPeriod(PMW_GetDayNo(), PMW_GetSeasonNo(), SoakMenuSetting.day_no, SoakMenuSetting.season);
    SoakMenuSetting.matches = CountMatchesInPeriod(PMW_GetDayNo(), PMW_GetSeasonNo(), SoakMenuSetting.day_no, SoakMenuSetting.season);
    return MENU_REDRAW;
}

/*
================
Func_ChangeSoakMonth

A month later or earlier
================
*/
static short Func_ChangeSoakMonth(HOTSPOT_ITEM *HS_Ptr)
{
    long mouse_buttons;
    short weekday;
    short day_no;
    short day_of_month;
    short month;
    short days_in_month[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    short year;
    short new_day_no;
    short new_day_of_month;
    short new_month;
    short new_year;

    mouse_buttons = GetHotspotButtons();
    NextCupMatchCount = 0;
    day_no = PMW_GetDayNo() + 2;
    year = PMW_GetYear();

    if (day_no > DaysThisYear(year)) {
        day_no -= DaysThisYear(year);
    }

    PMW_GetFixtureRealDate2(day_no, &day_of_month, &month, &weekday, year);
    month--;

    if (mouse_buttons == EXINP_CMD2) {
        new_year = SoakMenuSetting.year;
        new_month = SoakMenuSetting.month - 1;
        if (new_month < 0) {
            new_month = 11;
            new_year--;
        }

        if (new_month > 0 && DaysThisYear(new_year) == 366) {
            days_in_month[1] = 29;
        }
        new_day_no = SoakMenuSetting.day_no - days_in_month[month];

        if (DateHasPassed(day_no, year, new_day_no, new_year)) {
            return MENU_NOEXIT;
        }

        if (SoakMenuSetting.day_no < new_day_no) {
            SoakMenuSetting.season--;
        }
        SoakMenuSetting.day_no = new_day_no;
        SoakMenuSetting.year = new_year;
        SoakMenuSetting.month = new_month;
        PMW_GetFixtureRealDate2(new_day_no, &new_day_of_month, &new_month, &weekday, new_year);
        SoakMenuSetting.day_of_month = new_day_of_month;
    } else if (mouse_buttons == EXINP_CMD1) {
        SoakMenuSetting.month++;
        if (SoakMenuSetting.month >= 12) {
            SoakMenuSetting.month = 0;
            SoakMenuSetting.year++;
        }

        if (SoakMenuSetting.month > 0 && DaysThisYear(SoakMenuSetting.year) == 366) {
            days_in_month[1] = 29;
        }
        if (SoakMenuSetting.day_of_month > days_in_month[SoakMenuSetting.month]) {
            SoakMenuSetting.day_of_month = days_in_month[SoakMenuSetting.month];
        }

        day_no = SoakMenuSetting.day_no;
        SoakMenuSetting.day_no = Debug_GetDayNoFromDate(SoakMenuSetting.day_of_month, SoakMenuSetting.month, SoakMenuSetting.year, &weekday);
        if (SoakMenuSetting.day_no < day_no) {
            SoakMenuSetting.season++;
        }
    }

    SoakMenuSetting.weeks = CalcWeeksInPeriod(PMW_GetDayNo(), PMW_GetSeasonNo(), SoakMenuSetting.day_no, SoakMenuSetting.season);
    SoakMenuSetting.matches = CountMatchesInPeriod(PMW_GetDayNo(), PMW_GetSeasonNo(), SoakMenuSetting.day_no, SoakMenuSetting.season);
    return MENU_REDRAW;
}

/*
================
Func_ChangeSoakYear

A year later or earlier. A year earlier than the day after tomorrow gives that day.
================
*/
static short Func_ChangeSoakYear(HOTSPOT_ITEM *HS_Ptr)
{
    long mouse_buttons;
    short weekday;
    short day_of_month;
    short month;
    short year;
    short days_in_month[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    short day_no;
    short new_day_no;
    short new_day_of_month;
    short new_month;
    short new_year;

    mouse_buttons = GetHotspotButtons();
    NextCupMatchCount = 0;
    day_no = PMW_GetDayNo() + 2;
    year = PMW_GetYear();

    if (day_no > DaysThisYear(year)) {
        day_no -= DaysThisYear(year);
    }

    PMW_GetFixtureRealDate2(day_no, &day_of_month, &month, &weekday, year);
    month--;

    if (mouse_buttons == EXINP_CMD2) {
        new_month = SoakMenuSetting.month;
        new_year = SoakMenuSetting.year - 1;
        new_day_no = SoakMenuSetting.day_no;
        if (new_day_no == 366) {
            new_day_no = 365;
        }

        if (DateHasPassed(day_no, year, new_day_no, new_year)) {
            SoakMenuSetting.day_no = day_no;
            SoakMenuSetting.day_of_month = day_of_month;
            SoakMenuSetting.year = year;
            SoakMenuSetting.month = month;
            SoakMenuSetting.season = PMW_GetSeasonNo();
        } else {
            SoakMenuSetting.day_no = new_day_no;
            SoakMenuSetting.season--;
            SoakMenuSetting.year = new_year;
            SoakMenuSetting.month = new_month;
            PMW_GetFixtureRealDate2(new_day_no, &new_day_of_month, &new_month, &weekday, new_year);
            SoakMenuSetting.day_of_month = new_day_of_month;
        }
    } else if (mouse_buttons == EXINP_CMD1) {
        SoakMenuSetting.year++;
        SoakMenuSetting.season++;

        if (SoakMenuSetting.month > 0 && DaysThisYear(SoakMenuSetting.year) == 366) {
            days_in_month[1] = 29;
        }
        if (SoakMenuSetting.day_of_month > days_in_month[SoakMenuSetting.month]) {
            SoakMenuSetting.day_of_month = days_in_month[SoakMenuSetting.month];
        }
        SoakMenuSetting.day_no = Debug_GetDayNoFromDate(SoakMenuSetting.day_of_month, SoakMenuSetting.month, SoakMenuSetting.year, &weekday);
    }

    SoakMenuSetting.weeks = CalcWeeksInPeriod(PMW_GetDayNo(), PMW_GetSeasonNo(), SoakMenuSetting.day_no, SoakMenuSetting.season);
    SoakMenuSetting.matches = CountMatchesInPeriod(PMW_GetDayNo(), PMW_GetSeasonNo(), SoakMenuSetting.day_no, SoakMenuSetting.season);
    return MENU_REDRAW;
}

/*
================
Func_SetSoakToMatchday

Chooses the next match of the own team that is at least two days away. When the new year has begun it takes the year after the current one, which is right
only before it.
================
*/
static short Func_SetSoakToMatchday(HOTSPOT_ITEM *HS_Ptr)
{
    short i;
    short human_team;
    short day_no;
    short old_option;
    short weekday;
    short new_years_day_no;

    human_team = PMW_FindHumanTeam();
    day_no = PMW_GetDayNo();
    PMW_GetYear();
    SoakMenuSetting.matches = 0;
    SoakMenuSetting.weeks = 0;
    NextCupMatchCount = 0;
    old_option = SoakOption;
    new_years_day_no = Debug_GetDayNoFromDate(1, 0, 1999, &weekday);

    for (i = 0; i < MAX_FIXTURES; i++) {
        if (FixtureInfo[i].FixtureDate >= day_no + 2) {
            if (FixtureInfo[i].HomeTeam == human_team || FixtureInfo[i].AwayTeam == human_team) {
                SoakMenuSetting.day_no = FixtureInfo[i].FixtureDate;
                SoakMenuSetting.year = PMW_GetYear();
                if (day_no > new_years_day_no && SoakMenuSetting.day_no >= new_years_day_no) {
                    SoakMenuSetting.year++;
                }
                PMW_GetFixtureRealDate2(SoakMenuSetting.day_no, &SoakMenuSetting.day_of_month, &SoakMenuSetting.month, &weekday, SoakMenuSetting.year);
                SoakMenuSetting.month--;
                SoakMenuSetting.matches = 0;
                SoakMenuSetting.weeks = CalcWeeksInPeriod(PMW_GetDayNo(), PMW_GetSeasonNo(), SoakMenuSetting.day_no, SoakMenuSetting.season);
                SoakMenuSetting.slot = i;

                SoakOption = DEBUG_SOAK_TO_MATCHDAY;
                break;
            }
        }
    }

    if (i >= MAX_FIXTURES) {
        SoakOption = old_option;
    }
    return MENU_REDRAW;
}

/*
================
Func_SetSoakToCupMatch

Chooses the next cup match of the own team, the one after it, and so on. The other button goes back.
================
*/
static short Func_SetSoakToCupMatch(HOTSPOT_ITEM *HS_Ptr)
{
    short i;
    short human_team;
    short day_no;
    short cup_match_count = 0;
    short match_count = 0;
    short old_option;
    long mouse_buttons;
    short weekday;
    short new_years_day_no;

    human_team = PMW_FindHumanTeam();
    day_no = PMW_GetDayNo();
    PMW_GetYear();
    SoakMenuSetting.matches = 0;
    SoakMenuSetting.weeks = 0;
    mouse_buttons = GetHotspotButtons();
    old_option = SoakOption;
    new_years_day_no = Debug_GetDayNoFromDate(1, 0, 1999, &weekday);

    if (mouse_buttons == EXINP_CMD2) {
        if (NextCupMatchCount - 1 > 0) {
            NextCupMatchCount--;
        }
    } else if (mouse_buttons == EXINP_CMD1) {
        NextCupMatchCount++;
    } else {
        return MENU_NOEXIT;
    }

    for (i = 0; i < MAX_FIXTURES; i++) {
        if (FixtureInfo[i].FixtureDate >= day_no + 2) {
            if (FixtureInfo[i].HomeTeam == human_team || FixtureInfo[i].AwayTeam == human_team) {
                match_count++;

                if (FixtureInfo[i].Competition >= 4 && FixtureInfo[i].Competition <= 108) {
                    cup_match_count++;

                    if (cup_match_count >= NextCupMatchCount) {
                        SoakMenuSetting.day_no = FixtureInfo[i].FixtureDate;
                        SoakMenuSetting.year = PMW_GetYear();
                        if (day_no > new_years_day_no && SoakMenuSetting.day_no >= new_years_day_no) {
                            SoakMenuSetting.year++;
                        }
                        PMW_GetFixtureRealDate2(SoakMenuSetting.day_no, &SoakMenuSetting.day_of_month, &SoakMenuSetting.month, &weekday, SoakMenuSetting.year);
                        SoakMenuSetting.month--;
                        SoakMenuSetting.matches = match_count - 1;
                        SoakMenuSetting.weeks = CalcWeeksInPeriod(PMW_GetDayNo(), PMW_GetSeasonNo(), SoakMenuSetting.day_no, SoakMenuSetting.season);
                        SoakMenuSetting.slot = i;

                        SoakOption = DEBUG_SOAK_TO_CUP_MATCH;
                        break;
                    }
                }
            }
        }
    }

    if (mouse_buttons == EXINP_CMD1 && i >= MAX_FIXTURES) {
        NextCupMatchCount--;
        SoakOption = old_option;
    }
    return MENU_REDRAW;
}

/*
================
Func_SetSoakWeeks

A week more or less
================
*/
static short Func_SetSoakWeeks(HOTSPOT_ITEM *HS_Ptr)
{
    long mouse_buttons;
    short old_day_no;
    short weekday;
    short new_years_day_no;

    mouse_buttons = GetHotspotButtons();
    NextCupMatchCount = 0;
    new_years_day_no = Debug_GetDayNoFromDate(1, 0, 1999, &weekday);
    old_day_no = SoakMenuSetting.day_no;

    if (mouse_buttons == EXINP_CMD2) {
        if (SoakMenuSetting.weeks - 1 > 0) {
            SoakMenuSetting.weeks--;
            SoakMenuSetting.day_no -= 7;

            if (SoakMenuSetting.day_no < 0) {
                SoakMenuSetting.day_no = DaysThisYear(SoakMenuSetting.year) - 7 + old_day_no;
                SoakMenuSetting.season--;
            }

            if (old_day_no >= new_years_day_no && SoakMenuSetting.day_no < new_years_day_no) {
                SoakMenuSetting.year--;
            }
        }
    } else if (mouse_buttons == EXINP_CMD1) {
        SoakMenuSetting.day_no += 7;
        SoakMenuSetting.weeks++;

        if (SoakMenuSetting.day_no > DaysThisYear(SoakMenuSetting.year)) {
            SoakMenuSetting.day_no -= DaysThisYear(SoakMenuSetting.year);
            SoakMenuSetting.season++;
        }

        if (old_day_no < new_years_day_no && SoakMenuSetting.day_no >= new_years_day_no) {
            SoakMenuSetting.year++;
        }
    } else {
        return MENU_NOEXIT;
    }

    PMW_GetFixtureRealDate2(SoakMenuSetting.day_no, &SoakMenuSetting.day_of_month, &SoakMenuSetting.month, &weekday, SoakMenuSetting.year);
    SoakMenuSetting.month--;
    SoakMenuSetting.matches = CountMatchesInPeriod(PMW_GetDayNo(), PMW_GetSeasonNo(), SoakMenuSetting.day_no, SoakMenuSetting.season);
    SoakOption = DEBUG_SOAK_X_WEEKS;

    return MENU_REDRAW;
}

/*
================
Func_SetSoakMatches

A match of the own team more or less
================
*/
static short Func_SetSoakMatches(HOTSPOT_ITEM *HS_Ptr)
{
    long mouse_buttons;
    short i;
    short human_team;
    short weekday;
    short day_of_month;
    short month;
    short day_no;
    short year;
    short match_count = 0;
    short new_years_day_no;

    human_team = PMW_FindHumanTeam();
    mouse_buttons = GetHotspotButtons();

    NextCupMatchCount = 0;
    day_no = PMW_GetDayNo();
    year = PMW_GetYear();
    PMW_GetFixtureRealDate2(day_no, &day_of_month, &month, &weekday, year);
    month--;
    new_years_day_no = Debug_GetDayNoFromDate(1, 0, 1999, &weekday);

    if (mouse_buttons == EXINP_CMD2) {
        if (SoakMenuSetting.matches - 1 > 0) {
            SoakMenuSetting.matches--;
        }
    } else if (mouse_buttons == EXINP_CMD1) {
        SoakMenuSetting.matches++;
    } else {
        return MENU_NOEXIT;
    }

    for (i = 0; i < MAX_FIXTURES; i++) {
        if (FixtureInfo[i].FixtureDate >= day_no) {
            if (FixtureInfo[i].HomeTeam == human_team || FixtureInfo[i].AwayTeam == human_team) {
                match_count++;

                if (SoakMenuSetting.matches == match_count) {
                    SoakMenuSetting.day_no = FixtureInfo[i].FixtureDate;
                    PMW_GetFixtureRealDate2(SoakMenuSetting.day_no, &SoakMenuSetting.day_of_month, &SoakMenuSetting.month, &weekday, year);
                    SoakMenuSetting.month--;
                    if (day_no < new_years_day_no && SoakMenuSetting.day_no > new_years_day_no) {
                        SoakMenuSetting.year = PMW_GetYear() + 1;
                    }

                    SoakMenuSetting.matches = match_count;
                    SoakMenuSetting.weeks = CalcWeeksInPeriod(PMW_GetDayNo(), PMW_GetSeasonNo(), SoakMenuSetting.day_no, SoakMenuSetting.season);
                    SoakMenuSetting.slot = i;
                    SoakOption = DEBUG_SOAK_X_MATCHES;
                    break;
                }
            }
        }
    }

    return MENU_REDRAW;
}

/*
================
DateHasPassed

TRUE if the second date lies before the first one
================
*/
static short DateHasPassed(short day_no, short year, short new_day_no, short new_year)
{
    short new_day_of_month;
    short new_month;
    short day_of_month;
    short month;
    short weekday;
    short passed = FALSE;

    PMW_GetFixtureRealDate2(day_no, &day_of_month, &month, &weekday, year);
    month--;

    if (new_year < year) {
        passed = TRUE;
    } else {
        PMW_GetFixtureRealDate2(new_day_no, &new_day_of_month, &new_month, &weekday, new_year);
        new_month--;

        if (new_year == year) {
            if (new_month < month) {
                passed = TRUE;
            } else if (new_month == month) {
                if (new_day_of_month < day_of_month) {
                    passed = TRUE;
                }
            }
        }
    }

    return passed;
}

/*
================
CalcWeeksInPeriod

The full weeks between two days, 0 if the second one lies in an earlier season
================
*/
static short CalcWeeksInPeriod(short day1, short season1, short day2, short season2)
{
    short day;
    short season;
    short total_days;

    if (season2 < season1) {
        return 0;
    }

    total_days = 0;
    day = day1;
    season = season1;
    while (season < season2) {
        total_days += 365 - day;
        season++;
        day = 0;
    }
    total_days += day2 - day;

    return total_days / 7;
}

/*
================
CountMatchesInPeriod

The matches of the own team after the first and before the second day. The fixtures are those of this season, so what lies in later ones isn't counted.
================
*/
static short CountMatchesInPeriod(short day1, short season1, short day2, short season2)
{
    short i;
    short final_day;
    short human_team;
    short matches;

    human_team = PMW_FindHumanTeam();
    matches = 0;

    if (season2 < season1) {
        return 0;
    }

    if (season1 == season2) {
        final_day = day2;
    } else {
        final_day = 366;
    }

    for (i = 0; i < MAX_FIXTURES && FixtureInfo[i].FixtureDate <= day1; i++) {
    }

    for (; i < MAX_FIXTURES && FixtureInfo[i].FixtureDate < final_day; i++) {
        if (FixtureInfo[i].HomeTeam == human_team || FixtureInfo[i].AwayTeam == human_team) {
            matches++;
        }
    }

    return matches;
}

/*
================
Func_SetFixedHomeScore

Only switches the fixing of results on: the score itself is gone
================
*/
static short Func_SetFixedHomeScore(HOTSPOT_ITEM *HS_Ptr)
{
    GetHotspotButtons();
    ScoresAreFixed = TRUE;
    return MENU_REDRAW;
}

/*
================
Func_SetFixedAwayScore
================
*/
static short Func_SetFixedAwayScore(HOTSPOT_ITEM *HS_Ptr)
{
    GetHotspotButtons();
    ScoresAreFixed = TRUE;
    return MENU_REDRAW;
}

/*
================
Func_ToggleScoreFixing
================
*/
static short Func_ToggleScoreFixing(HOTSPOT_ITEM *HS_Ptr)
{
    ScoresAreFixed ^= TRUE;
    return MENU_REDRAW;
}

/*
================
DrawShadedBackground

Draws the two dark panels behind the texts
================
*/
static void DrawShadedBackground(short Startx, short Starty, short Width, short Height, short Tabrow)
{
    DoColour(2, 0x262626);
    DoTransFill(15, 60, 610, 120, 70);
    DoTransFill(15, 290, 610, 110, 70);

    DoColour(2, 0);
    DoBox(15, 60, 610, 120);
    DoBox(15, 290, 610, 110);
}

/*
================
Func_Done
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    if (MenuCameFrom == MENU_M_MN10) {
        MenuOption = MENU_M_MN10;
    } else {
        MenuOption = MENU_A_MN1;
    }
    return MENU_EXIT;
}

/*
================
Func_on_exit

Prints the chosen day when the menu is left. Nothing else hands it on to the soak test.
================
*/
static void Func_on_exit(void)
{
    printf("Today is %d - stopping on %d\n", PMW_GetDayNo(), SoakMenuSetting.day_no);
    printf("Year is %d - stopping on %d - season %d\n", PMW_GetYear(), SoakMenuSetting.year, SoakMenuSetting.season);
}

static MENU_ITEM CupInfoTable[] = {
    { M_TEXT_SPTR, { { 0, 0, ALIGN_TOPLEFT, 2 } }, Var1, NULL },
    { M_TEXT_SPTR, { { 150, 0, ALIGN_TOPLEFT, 2 } }, &Var1[10], NULL },
    { M_TEXT_SPTR, { { 270, 0, ALIGN_TOPLEFT, 2 } }, &Var2[10], NULL },
    { M_TEXT_SPTR, { { 270, 0, ALIGN_TOPLEFT, 2 } }, Var3, NULL },
    { M_NUMBER_SPTR, { { 366, 0, ALIGN_TOPRIGHT, 2 } }, &Var3[10], NULL },
    { M_TEXT_SPTR, { { 370, 0, ALIGN_TOPLEFT, 2 } }, &Var3[20], NULL },
    { M_TEXT_SPTR, { { 520, 0, ALIGN_TOPLEFT, 2 } }, &Var2[20], NULL },
    { M_NUMBER_SPTR, { { 570, 0, ALIGN_TOPRIGHT, 2 } }, Var2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_DebugMenu5[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_DebugMenu5, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DrawShadedBackground, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE, { { 30, 70, 7, 14 } }, CupInfoTable, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var4[1], NULL },
    { M_TEXT_SPTR, { { 100, 300, ALIGN_TOPLEFT, 2 } }, Var4, NULL },
    { M_TEXT_SPTR, { { 280, 300, ALIGN_TOPLEFT, 2 } }, &Var4[10], Func_ChangeSoakDay },
    { M_NUMBER_SPTR, { { 382, 300, ALIGN_TOP, 2 } }, &Var4[11], Func_ChangeSoakDay },
    { M_TEXT_SPTR, { { 398, 300, ALIGN_TOPLEFT, 2 } }, &Var4[12], Func_ChangeSoakMonth },
    { M_NUMBER_SPTR, { { 490, 300, ALIGN_TOP, 2 } }, &Var4[13], Func_ChangeSoakYear },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var4[3], NULL },
    { M_TEXT_SPTR, { { 100, 316, ALIGN_TOPLEFT, 2 } }, &Var4[2], NULL },
    { M_NUMBER_SPTR, { { 160, 316, ALIGN_TOPLEFT, 2 } }, &Var4[14], NULL },
    { M_TEXT_SPTR, { { 180, 316, ALIGN_TOPLEFT, 2 } }, &Var4[15], NULL },
    { M_HOTSPOT, { { 100, 318, 110, 14 } }, (void *) -1, Func_SetSoakWeeks },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var4[5], NULL },
    { M_TEXT_SPTR, { { 100, 332, ALIGN_TOPLEFT, 2 } }, &Var4[4], NULL },
    { M_NUMBER_SPTR, { { 160, 332, ALIGN_TOPLEFT, 2 } }, &Var4[16], NULL },
    { M_TEXT_SPTR, { { 180, 332, ALIGN_TOPLEFT, 2 } }, &Var4[17], NULL },
    { M_HOTSPOT, { { 100, 334, 110, 14 } }, (void *) -1, Func_SetSoakMatches },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var4[7], NULL },
    { M_TEXT_SPTR, { { 100, 348, ALIGN_TOPLEFT, 2 } }, &Var4[6], Func_SetSoakToMatchday },
    { M_TEXT_SPTR, { { 280, 348, ALIGN_TOPLEFT, 2 } }, &Var4[24], NULL },
    { M_TEXT_SPTR, { { 400, 348, ALIGN_TOPLEFT, 2 } }, &Var4[25], NULL },
    { M_TEXT_SPTR, { { 420, 348, ALIGN_TOPLEFT, 2 } }, &Var4[26], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var4[9], NULL },
    { M_TEXT_SPTR, { { 100, 364, ALIGN_TOPLEFT, 2 } }, &Var4[8], Func_SetSoakToCupMatch },
    { M_TEXT_SPTR, { { 280, 364, ALIGN_TOPLEFT, 2 } }, &Var4[21], NULL },
    { M_TEXT_SPTR, { { 400, 364, ALIGN_TOPLEFT, 2 } }, &Var4[22], NULL },
    { M_TEXT_SPTR, { { 480, 364, ALIGN_TOPLEFT, 2 } }, &Var4[23], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 200, 250, ALIGN_TOPRIGHT, 2 } }, Var5, NULL },
    { M_TEXT_SPTR, { { 280, 250, ALIGN_TOPLEFT, 2 } }, &Var5[2], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var5[4], NULL },
    { M_NUMBER_SPTR, { { 225, 250, ALIGN_TOP, 2 } }, &Var5[1], Func_SetFixedHomeScore },
    { M_NUMBER_SPTR, { { 255, 250, ALIGN_TOP, 2 } }, &Var5[3], Func_SetFixedAwayScore },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 500, 250, 90, 30 } }, (void *) -1, Func_ToggleScoreFixing },
    { M_TEXT_SPTR, { { 545, 265, ALIGN_CENTRE, 2 } }, &Var5[5], NULL },
    { EXMTP_BUTTON_IMM, { { 312, 440, 96, 30 } }, (void *) -1, Func_ToggleSoakMode },
    { M_TEXT_SPTR, { { 357, 455, ALIGN_CENTRE, 2 } }, &Var4[20], NULL },
    { EXMTP_BUTTON_IMM, { { 408, 440, 96, 30 } }, (void *) 447, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_SoakOptions, NULL },
    { M_ICON_IMM, { { 572, 438, ALIGN_TOPLEFT, 0 } }, (void *) I_Triangle, Func_Done },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, Func_on_exit, Func_NoExit }
};
