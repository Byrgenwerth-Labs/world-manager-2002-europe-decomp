// dbugfunc.c -- what the developers' debug screens ask, and their menu for a game that plays by itself ("soak")

#include "common.h"

extern short DayNo;

char Debug_MouseClickSeqIndex = 0;
unsigned long DebugSkintLevel = 0;
DebugSoakFlagT DebugSoakFlag = { 1, 0, 0, 0 };
int8 DebugSoak_GameMode = 1;
DROP_MENU_ITEM PopUp_SoakOptions[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitSoakOptionsPopUp },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 22040, Func_SetUnconditionalSoak, NULL },
    { DDMI_DIVIDER, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 22041, Func_CheckSquadDeficiencies, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 22042, Func_CheckClubBalances, NULL },
    { DDMI_DIVIDER, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 22043, Func_CheckOnlyLeagueTeams, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 22044, Func_CheckAllTeams, NULL },
    { DDMI_DIVIDER, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1704, Func_SetSoakGame_Watch, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1703, Func_SetSoakGame_Highlights, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
char DebugScreenAccessMode;
short DebugViewTeam;
short DebugMenuCameFrom;

/*
================
Debug_GetDayNoOfNextRound

The day of the next match in the cup that a competition belongs to. Below 0 without one: -3 no such competition, -2 no cup, -5 no match in this
round, -4 none in this cup or none that is still to come.
================
*/
short Debug_GetDayNoOfNextRound(short competition)
{
    short cup_no;
    short slot;
    short lowest_round_no;
    short any_fixtures_in_this_cup;
    short any_fixtures_in_this_round;
    short next_round_slot;

    any_fixtures_in_this_cup = FALSE;
    any_fixtures_in_this_round = FALSE;
    next_round_slot = -1;

    if (!Debug_IsValidCompetition(competition)) {
        return -3;
    }

    cup_no = GetCupNumberForRules(competition);
    if (cup_no == -2) {
        return -2;
    }

    lowest_round_no = 8;
    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (Debug_IsValidCompetition(FixtureInfo[slot].Competition)) {
            if (cup_no == GetCupNumberForRules(FixtureInfo[slot].Competition)) {
                any_fixtures_in_this_cup = TRUE;

                if (competition == FixtureInfo[slot].Competition) {
                    any_fixtures_in_this_round = TRUE;
                }
                if (FixtureInfo[slot].FixtureDate >= DayNo && GetCupRoundNumber(FixtureInfo[slot].Competition) < lowest_round_no) {
                    lowest_round_no = GetCupRoundNumber(FixtureInfo[slot].Competition);
                    next_round_slot = slot;
                }
            }
        }
    }

    if (!any_fixtures_in_this_cup) {
        return -4;
    }
    if (!any_fixtures_in_this_round) {
        return -5;
    }
    if (next_round_slot >= 0 && next_round_slot < MAX_FIXTURES) {
        return FixtureInfo[next_round_slot].FixtureDate;
    }
    return -4;
}

/*
================
Debug_GetCup1stRoundCompNo

The competition that is the first round of one of the seven cups of club football, or -1
================
*/
short Debug_GetCup1stRoundCompNo(short cup_no)
{
    short first_round[7] = { 5, 21, 37, 53, 70, 86, 101 };

    if (cup_no < 0 || cup_no > 6) {
        return -1;
    }
    return first_round[cup_no];
}

/*
================
Debug_IsValidCompetition

Whether there is a competition with this number: a division, the round of a cup that is played, or 117 or 118
================
*/
short Debug_IsValidCompetition(short competition)
{
    if (competition < 0 || competition > FIXTURE_FRIENDLY) {
        return FALSE;
    }
    if (competition >= 5 && competition <= 116) {
        if (GetRoundsInCup(GetCupNumberForRules(competition)) == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

/*
================
Debug_IsValidDivision
================
*/
short Debug_IsValidDivision(short div)
{
    return PMW_GetDivisionSize(div) > 0;
}

/*
================
Debug_IsBritishOrIrish
================
*/
short Debug_IsBritishOrIrish(short nationality)
{
    short is;

    switch (nationality) {
    case 0:
    case 1:
    case 13:
    case 21:
    case 31:
        is = TRUE;
        break;
    default:
        is = FALSE;
        break;
    }
    return is;
}

/*
================
Debug_GetMessageAddr

A text of the debug screens, or an empty one for a number below 0
================
*/
char *Debug_GetMessageAddr(short text_no)
{
    static char blank = '\0';

    if (text_no < 0) {
        return &blank;
    }
    return DebugMessageList[text_no];
}

/*
================
Debug_GetNumPlayersOfTypeInSquad

How many players of one position (PTYPE_KPR to PTYPE_FWD, or 99 for all) are in Squad[], and how many of them can't play. A player who is suspended
and injured counts as suspended only.
================
*/
short Debug_GetNumPlayersOfTypeInSquad(short plr_type, short *injured, short *suspended, short *int_duty)
{
    short i;
    short count;

    count = 0;
    *injured = 0;
    *suspended = 0;
    *int_duty = 0;

    for (i = 0; i < 32; i++) {
        if (Squad[i] >= 0) {
            if (PMW_GetPositionType(Squad[i]) == plr_type || plr_type == 99) {
                if (GetSuspended(Squad[i])) {
                    (*suspended)++;
                } else if (PMW_GetInjuryFlag(Squad[i])) {
                    (*injured)++;
                } else if (PMW_GetIntDuty(Squad[i])) {
                    (*int_duty)++;
                }
                count++;
            }
        }
    }
    return count;
}

/*
================
Debug_GetClubsPlayerAvailability

Counts a team's goalkeepers, defenders, midfielders and forwards into the four entries of players_in_club. The result is 1 when fewer than 16
players can play or when there is nobody for one of the positions.
================
*/
short Debug_GetClubsPlayerAvailability(short team, Debug_PlayerAvailabilityT *players_in_club)
{
    short i;
    short squad_size;
    short injured, suspended, int_duty;
    short unavailable;
    short problems;
    short player_types[4] = { PTYPE_KPR, PTYPE_DEF, PTYPE_MID, PTYPE_FWD };

    unavailable = 0;
    PMW_GetSquad(team);
    squad_size = 0;
    problems = 0;

    for (i = 0; i < 4; i++) {
        players_in_club[i].num_plrs = 0;
        players_in_club[i].suspended = 0;
        players_in_club[i].injured = 0;
        players_in_club[i].int_duty = 0;
    }

    for (i = 0; i < 4; i++) {
        squad_size += players_in_club[i].num_plrs = Debug_GetNumPlayersOfTypeInSquad(player_types[i], &injured, &suspended, &int_duty);
        unavailable += players_in_club[i].suspended = suspended;
        unavailable += players_in_club[i].injured = injured;
        unavailable += players_in_club[i].int_duty = int_duty;
    }

    if (squad_size - unavailable < 16) {
        problems = 1;
    } else {
        for (i = 0; i < 4; i++) {
            if (players_in_club[i].num_plrs < 1) {
                problems = 1;
                break;
            }
        }
    }
    return problems;
}

/*
================
Debug_GetWageBill

What a team pays its players, and the average for one of them
================
*/
unsigned long Debug_GetWageBill(short club, unsigned long *average)
{
    short i;
    unsigned long bill;
    short squad_size;

    bill = 0;
    squad_size = 0;
    *average = 0;

    if (GetClubReputation(club) != 0) {
        PMW_GetSquad(club);
        for (i = 0; i < 32; i++) {
            if (Squad[i] != -1) {
                bill += PMW_GetWage(Squad[i]);
                squad_size++;
            }
        }
    }

    if (squad_size > 0) {
        *average = bill / squad_size;
    }
    return bill;
}

/*
================
Debug_GetSeasonIncome

Always 0
================
*/
long Debug_GetSeasonIncome(short club)
{
    return 0;
}

/*
================
Debug_GetSeasonExpenditure

Always 0
================
*/
long Debug_GetSeasonExpenditure(short club)
{
    return 0;
}

/*
================
Debug_GetDayNoFromDate

The day of the season for a date, counted from 8 July, and its weekday. The month counts from 0. -1 if there is no such date, -2 if the calendar
doesn't agree.
================
*/
short Debug_GetDayNoFromDate(short day_of_month, short month, short year, short *weekday)
{
    short days_in_month[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    short day_no;
    short leap_year;
    short i;
    short j;
    short day_mth;
    short mth;

    leap_year = 0;
    if (month < 0 || month > 11 || day_of_month < 1 || day_of_month > days_in_month[month]) {
        return -1;
    }

    day_no = -1;
    if (month == 6) {
        day_no = day_of_month - 8;
    } else if (month < 6) {
        if (month > 0) {
            leap_year = DaysThisYear(year) == 366;
        }
    }

    if (day_no < 0) {
        day_no = days_in_month[6] - 8 + leap_year;
    }

    // BUG: for a day in July this adds the eleven other months as well, so that the result is always -2
    for (i = 1, j = 7; i < 12; i++, j++) {
        if (j > 11) {
            j = 0;
        }
        if (j == month) {
            day_no += day_of_month;
            break;
        }
        day_no += days_in_month[j];
    }

    PMW_GetFixtureRealDate2(day_no, &day_mth, &mth, weekday, year);
    mth--;
    if (day_of_month != day_mth || month != mth) {
        return -2;
    }
    return day_no;
}

/*
================
Debug_CheckSoakConditions

Always 0
================
*/
short Debug_CheckSoakConditions(void)
{
    Debug_PlayerAvailabilityT players_in_club[4];    // unused in the original as well

    return 0;
}

/*
================
Func_InitSoakOptionsPopUp

Sets which lines of the menu can be chosen (1 in Status) and which are ticked (2)
================
*/
short Func_InitSoakOptionsPopUp(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *menu_ptr;
    short i;    // our name

    menu_ptr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;

    i = 0;
    do {
        if (menu_ptr[i].Type == DDMI_ITEM_IMM) {
            menu_ptr[i].Status = DDMI_INACTIVE;
        }
        i++;
    } while (menu_ptr[i].Type != DDMI_END);

    menu_ptr[1].Status = DDMI_ACTIVE;

    if (DebugSoakFlag.UnconditionalSoak) {
        menu_ptr[1].Status |= DDMI_TICKED;
    } else {
        menu_ptr[3].Status = DDMI_ACTIVE;
        menu_ptr[4].Status = DDMI_ACTIVE;

        if (DebugSoakFlag.CheckSquadDeficiencies || DebugSoakFlag.CheckBalances) {
            menu_ptr[6].Status = DDMI_ACTIVE;
            menu_ptr[7].Status = DDMI_ACTIVE;

            if (DebugSoakFlag.CheckSquadDeficiencies) {
                menu_ptr[3].Status |= DDMI_TICKED;
            }
            if (DebugSoakFlag.CheckBalances) {
                menu_ptr[4].Status |= DDMI_TICKED;
            }
            if (DebugSoakFlag.CheckOnlyLeagueTeams) {
                menu_ptr[6].Status |= DDMI_TICKED;
            } else {
                menu_ptr[7].Status |= DDMI_TICKED;
            }
        }
    }

    menu_ptr[9].Status = DDMI_ACTIVE;
    menu_ptr[10].Status = DDMI_ACTIVE;
    menu_ptr[11].Status = DDMI_ACTIVE;    // the last entry, which only marks the end

    if (DebugSoak_GameMode == 2) {
        menu_ptr[9].Status |= DDMI_TICKED;
    } else if (DebugSoak_GameMode == 1) {
        menu_ptr[10].Status |= DDMI_TICKED;
    } else {
        menu_ptr[11].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

/*
================
Func_SetUnconditionalSoak
================
*/
short Func_SetUnconditionalSoak(DROP_MENU_HEADER *DMHPtr)
{
    DebugSoakFlag.UnconditionalSoak ^= 1;
    return MENU_DDM_REDRAW;
}

/*
================
Func_SetSoakGame_Watch
================
*/
short Func_SetSoakGame_Watch(DROP_MENU_HEADER *DMHPtr)
{
    DebugSoak_GameMode = 2;
    return MENU_DDM_REDRAW;
}

/*
================
Func_SetSoakGame_Highlights
================
*/
short Func_SetSoakGame_Highlights(DROP_MENU_HEADER *DMHPtr)
{
    DebugSoak_GameMode = 1;
    return MENU_DDM_REDRAW;
}

/*
================
Func_CheckSquadDeficiencies
================
*/
short Func_CheckSquadDeficiencies(DROP_MENU_HEADER *DMHPtr)
{
    DebugSoakFlag.CheckSquadDeficiencies ^= 1;
    return MENU_DDM_REDRAW;
}

/*
================
Func_CheckClubBalances
================
*/
short Func_CheckClubBalances(DROP_MENU_HEADER *DMHPtr)
{
    DebugSoakFlag.CheckBalances ^= 1;
    return MENU_DDM_REDRAW;
}

/*
================
Func_CheckOnlyLeagueTeams
================
*/
short Func_CheckOnlyLeagueTeams(DROP_MENU_HEADER *DMHPtr)
{
    DebugSoakFlag.CheckOnlyLeagueTeams = TRUE;
    return MENU_DDM_REDRAW;
}

/*
================
Func_CheckAllTeams
================
*/
short Func_CheckAllTeams(DROP_MENU_HEADER *DMHPtr)
{
    DebugSoakFlag.CheckOnlyLeagueTeams = FALSE;
    return MENU_DDM_REDRAW;
}
