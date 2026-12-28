// m_mn36.c -- the honours of the manager's team: its records and the cups that it has won

#include "common.h"

void SetMenuTableRows(short Number);
extern char String[10][200];
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void SetTableRowsForRec(short x, short y, short w, short h, short tabrow);
static void SetTableRowsForCup(short x, short y, short w, short h, short tabrow);

static short NumOfCups;

/*
================
Init_M_MN36

Fills the lines of the team's records, each with its text or an empty one if there is none yet, and the list of the competitions with the seasons in which the
team won them. In this game that list stays without seasons, for PMW_DidIWinThisComp() is always 0.
================
*/
void Init_M_MN36(void)
{
    static char TempString[10];
    static char String2[7][300];
    short CupNums[7];
    long Price;
    short Temp1;
    short Temp2;
    short Temp3;
    short Temp4;
    short Temp5;
    short Temp6;
    TeamsT *TeamsHistory;
    short i;
    short TempYear;
    short flag;
    short Counter;

    ViewSquad = PMW_FindHumanTeam();
    if (IsItNewMenu()) {
        Auto_SetUp_Menus(3);
        for (i = 0; i < 7; i++) {
            sprintf(String2[i], "");
        }
        sprintf(TempString, "");
        Var1[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    for (i = 0; i < 7; i++) {
        String2[i][0] = '\0';
    }
    TempString[0] = '\0';

    Var1[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));
    TeamsHistory = GetTheTeamsHistory(ViewSquad);

    Var2[0] = 556;
    if (TeamsHistory->RecordBuyPlayer != -1 && TeamsHistory->RecordBuyPrice > 0) {
        Temp1 = TeamsHistory->RecordBuyPlayer;
        Price = TeamsHistory->RecordBuyPrice;
        Temp3 = TeamsHistory->RecordBuyClub;
        Temp4 = TeamsHistory->RecordBuyDay;
        Temp5 = TeamsHistory->RecordBuyMonth + 1;
        Temp6 = TeamsHistory->RecordBuyYear;
        sprintf(String[0], "%s %s %s %s %d/%02d", PMW_GetSurnameStr(Temp1), Number2Str(Price * 100), GetTextAddr(595),
                GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(Temp3))), Temp5, PMW_GetYearFromThis(Temp6) % 100);
        PCVar1[0] = String[0];
    } else {
        PCVar1[0] = "";
    }

    Var2[1] = 557;
    if (TeamsHistory->RecordSalePlayer != -1 && TeamsHistory->RecordSalePrice > 0) {
        Temp1 = TeamsHistory->RecordSalePlayer;
        Price = TeamsHistory->RecordSalePrice;
        Temp2 = PMW_GetTeamNameNo(PMW_GetTeamNo(TeamsHistory->RecordSaleClub));
        Temp3 = TeamsHistory->RecordSaleDay;
        Temp4 = TeamsHistory->RecordSaleMonth + 1;
        Temp5 = TeamsHistory->RecordSaleYear;
        sprintf(String[1], "%s %s %s %s %d/%02d", PMW_GetSurnameStr(Temp1), Number2Str(Price * 100), GetTextAddr(596), GetTextAddr(Temp2),
                Temp4, PMW_GetYearFromThis(Temp5) % 100);
        PCVar1[1] = String[1];
    } else {
        PCVar1[1] = "";
    }

    Var2[2] = 560;
    if (TeamsHistory->RecordGoalsPlayer != -1 && TeamsHistory->RecordGoalsGoals > 0) {
        Temp1 = TeamsHistory->RecordGoalsPlayer;
        Temp2 = TeamsHistory->RecordGoalsGoals;
        Temp3 = PMW_GetSeasonsFromThis(TeamsHistory->RecordGoalsSeason, &Temp4);
        sprintf(String[2], "%s %d %s %02d-%02d", PMW_GetSurnameStr(Temp1), Temp2, GetTextAddr(64), Temp3, Temp4);
        PCVar1[2] = String[2];
    } else {
        PCVar1[2] = "";
    }

    Var2[3] = 1846;
    if (TeamsHistory->RecordGoalsInGameTotal > 0) {
        Temp1 = TeamsHistory->RecordGoalsInGamePlayer;
        Temp2 = TeamsHistory->RecordGoalsInGameTotal;
        Temp3 = PMW_GetTeamNameNo(PMW_GetTeamNo(TeamsHistory->RecordGoalsInGameOpp));
        Temp4 = PMW_GetSeasonsFromThis(TeamsHistory->RecordGoalsInGameYear, &Temp5);
        sprintf(String[3], "%s %d %s %s %s %02d-%02d", PMW_GetSurnameStr(Temp1), Temp2, GetTextAddr(64), GetTextAddr(152), GetTextAddr(Temp3),
                Temp4, Temp5);
        PCVar1[3] = String[3];
    } else {
        PCVar1[3] = "";
    }

    Var2[4] = 555;
    if (TeamsHistory->RecordCrowdAttendance > 0) {
        Price = TeamsHistory->RecordCrowdAttendance;
        Temp1 = PMW_GetTeamNameNo(PMW_GetTeamNo(TeamsHistory->RecordCrowdClub));
        Temp2 = TeamsHistory->RecordCrowdDay;
        Temp3 = TeamsHistory->RecordCrowdMonth + 1;
        Temp4 = TeamsHistory->RecordCrowdYear;
        sprintf(String[4], "%d %s %s %d/%d/%d", Price, GetTextAddr(152), GetTextAddr(Temp1), Temp2, Temp3, PMW_GetYearFromThis(Temp4));
        PCVar1[4] = String[4];
    } else {
        PCVar1[4] = "";
    }

    Var2[5] = 1847;
    if (TeamsHistory->RecordLowCrowdAttendance > 0) {
        Price = TeamsHistory->RecordLowCrowdAttendance;
        Temp1 = PMW_GetTeamNameNo(PMW_GetTeamNo(TeamsHistory->RecordLowCrowdClub));
        Temp2 = TeamsHistory->RecordLowCrowdDay;
        Temp3 = TeamsHistory->RecordLowCrowdMonth + 1;
        Temp4 = TeamsHistory->RecordLowCrowdYear;
        sprintf(String[5], "%d %s %s %d/%d/%d", Price, GetTextAddr(152), GetTextAddr(Temp1), Temp2, Temp3, PMW_GetYearFromThis(Temp4));
        PCVar1[5] = String[5];
    } else {
        PCVar1[5] = "";
    }

    Var2[6] = 558;
    if (TeamsHistory->RecordWinFor > TeamsHistory->RecordWinAgainst) {
        Temp1 = TeamsHistory->RecordWinFor;
        Temp2 = TeamsHistory->RecordWinAgainst;
        Temp3 = PMW_GetTeamNameNo(PMW_GetTeamNo(TeamsHistory->RecordWinClub));
        Temp4 = TeamsHistory->RecordWinDay;
        Temp5 = TeamsHistory->RecordWinMonth + 1;
        Temp6 = TeamsHistory->RecordWinYear;
        sprintf(String[6], "%d-%d %s %s %d/%d/%d", Temp1, Temp2, GetTextAddr(152), GetTextAddr(Temp3), Temp4, Temp5, PMW_GetYearFromThis(Temp6));
        PCVar1[6] = String[6];
    } else {
        PCVar1[6] = "";
    }

    Var2[7] = 559;
    if (TeamsHistory->RecordDefeatFor < TeamsHistory->RecordDefeatAgainst) {
        Temp1 = TeamsHistory->RecordDefeatFor;
        Temp2 = TeamsHistory->RecordDefeatAgainst;
        Temp3 = PMW_GetTeamNameNo(PMW_GetTeamNo(TeamsHistory->RecordDefeatClub));
        Temp4 = TeamsHistory->RecordDefeatDay;
        Temp5 = TeamsHistory->RecordDefeatMonth + 1;
        Temp6 = TeamsHistory->RecordDefeatYear;
        sprintf(String[7], "%d-%d %s %s %d/%d/%d", Temp1, Temp2, GetTextAddr(152), GetTextAddr(Temp3), Temp4, Temp5, PMW_GetYearFromThis(Temp6));
        PCVar1[7] = String[7];
    } else {
        PCVar1[7] = "";
    }

    Var2[8] = 1848;
    if (TeamsHistory->RecordPointsTotal > 0) {
        Temp1 = TeamsHistory->RecordPointsTotal;
        Temp2 = PMW_GetSeasonsFromThis(TeamsHistory->RecordPointsYear, &Temp3);
        sprintf(String[8], "%d %02d-%02d", Temp1, Temp2, Temp3);
        PCVar1[8] = String[8];
    } else {
        PCVar1[8] = "";
    }

    Var2[9] = 1849;
    if (TeamsHistory->RecordGoalsTotal > 0) {
        Temp1 = TeamsHistory->RecordGoalsTotal;
        Temp2 = PMW_GetSeasonsFromThis(TeamsHistory->RecordGoalsYear, &Temp3);
        sprintf(String[9], "%d %02d-%02d", Temp1, Temp2, Temp3);
        PCVar1[9] = String[9];
    } else {
        PCVar1[9] = "";
    }

    NumOfCups = GetNumberOfCups() + 2;
    for (i = 0; i < NumOfCups; i++) {
        if (i >= GetNumberOfCups()) {
            if (i < NumOfCups - 1) {
                CupNums[i] = 4;
            } else {
                CupNums[i] = 6;
            }
        } else if (PMW_GetNationBase() == NATION_ENGLAND && i == 2) {
            CupNums[i] = 3;
        } else {
            CupNums[i] = i;
        }
    }

    for (i = 0; i < NumOfCups; i++) {
        flag = FALSE;
        Counter = 0;
        Var3[i] = PMW_GetCompetitionName(CupNums[i]);
        for (TempYear = 0; TempYear < 40; TempYear++) {
            if (PMW_DidIWinThisComp(ViewSquad, CupNums[i], TempYear) == 1) {
                Counter++;
                if (Counter < 12) {
                    if (!flag) {
                        sprintf(TempString, "%02d-%02d", PMW_GetSeasonsFromThis((PMW_GetYear() - TempYear + 1) % 100, &Temp1), Temp1);
                        flag = TRUE;
                    } else {
                        sprintf(TempString, ",%02d-%02d", PMW_GetSeasonsFromThis((PMW_GetYear() - TempYear + 1) % 100, &Temp1), Temp1);
                    }
                    strcat(String2[i], TempString);
                }
            }
        }
        PCVar2[i] = String2[i];
    }
    for (; i < 7; i++) {
        Var3[i] = -1;
        PCVar2[i] = "";
    }
}

/*
================
Func_Done

Back to the vacant jobs if the screen was opened from there, otherwise to the main menu
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    if (GoneFromAppointments == 1) {
        MenuOption = MENU_M_MN25;
    } else {
        MenuOption = MENU_A_MN1;
    }
    return MENU_EXIT;
}

/*
================
TableShadedBarsOnHonours

The bars behind the list of the cups, every second one darker, with a line around all of them
================
*/
void TableShadedBarsOnHonours(short x, short y, short w, short h, short tabrow)
{
    short percent;
    short i;

    DoColour(2, 0);
    for (i = 0; i < NumOfCups; i++) {
        if ((i & 1) == 0) {
            percent = 25;
        } else {
            percent = 50;
        }
        DoTransFill(x, y + i * h, w, h, percent);
    }
    Draw_OutlineSpecial(x, y, w, h * NumOfCups, tabrow);
}

/*
================
SetTableRowsForRec

Ten lines for the records
================
*/
static void SetTableRowsForRec(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(10);
}

/*
================
SetTableRowsForCup

One line for each cup
================
*/
static void SetTableRowsForCup(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(NumOfCups);
}

static MENU_ITEM Menu_Tab2[] = {
    { M_TEXT_SPTR, { { 10, 2, ALIGN_TOPLEFT, 2 } }, Var3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_PTR_CPTR, { { 156, 2, ALIGN_TOPLEFT, 4 } }, PCVar2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab1[] = {
    { M_SPECIAL, { { 1, 0, 571, 20 } }, TableShadedBarSpecial, NULL },
    { M_TEXT_SPTR, { { 10, 2, ALIGN_TOPLEFT, 2 } }, Var2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_PTR_CPTR, { { 236, 2, ALIGN_TOPLEFT, 4 } }, PCVar1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN36[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN36, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1216, NULL },
    { M_TEXT_SPTR, { { 80, 21, ALIGN_LEFT, 0 } }, Var1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 34, 71, 572, 201 } }, Draw_OutlineSpecial, NULL },
    { M_SPECIAL, { { 34, 313, 572, 20 } }, TableShadedBarsOnHonours, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowsForRec, NULL },
    { M_TABLE, { { 34, 72, 0, 20 } }, Menu_Tab1, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowsForCup, NULL },
    { M_TABLE, { { 34, 314, 0, 20 } }, Menu_Tab2, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
