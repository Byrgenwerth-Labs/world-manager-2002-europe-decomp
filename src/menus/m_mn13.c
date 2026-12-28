// m_mn13.c -- the screen of a nation's divisions: champions, runners-up, cup winners, European qualifiers and play-offs

#include "common.h"

static short Func_Prem(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div5(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void ShadeDivName(short x, short y, short w, short h, short tabrow);

static MENU_ITEM ButtonsFor6Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var18, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 169, 20 } }, &Var3[1], Func_Prem },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 234, 457, 169, 20 } }, &Var3[2], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 403, 457, 169, 20 } }, &Var3[3], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 169, 20 } }, &Var3[4], Func_Div3 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[4], NULL },
    { EXMTP_BUTTON_LPTR, { { 234, 457, 169, 20 } }, &Var3[5], Func_Div4 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[5], NULL },
    { EXMTP_BUTTON_LPTR, { { 403, 457, 169, 20 } }, &Var3[6], Func_Div5 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor5Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var18, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 101, 20 } }, &Var3[1], Func_Prem },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 166, 457, 101, 20 } }, &Var3[2], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 267, 457, 101, 20 } }, &Var3[3], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 368, 457, 101, 20 } }, &Var3[4], Func_Div3 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[4], NULL },
    { EXMTP_BUTTON_LPTR, { { 469, 457, 101, 20 } }, &Var3[5], Func_Div4 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor4Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var18, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 126, 20 } }, &Var3[1], Func_Prem },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 191, 457, 126, 20 } }, &Var3[2], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 317, 457, 126, 20 } }, &Var3[3], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 443, 457, 126, 20 } }, &Var3[4], Func_Div3 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor3Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var18, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 169, 20 } }, &Var3[1], Func_Prem },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 234, 457, 169, 20 } }, &Var3[2], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 403, 457, 169, 20 } }, &Var3[3], Func_Div2 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor2Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var18, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 253, 20 } }, &Var3[1], Func_Prem },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 318, 457, 253, 20 } }, &Var3[2], Func_Div1 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static short Division;

static MENU_ITEM Menu_Tab1[];

/*
================
Init_M_MN13

The champions and runners-up of a division, below them the winners of the cup and the teams that qualified for Europe, or for a lower division the
teams of the play-offs. In this game the functions that look these up are empty or always 0.
================
*/
void Init_M_MN13(void)
{
    short num_divs;
    short i;
    short Index;
    short LeagueChampions;
    short LeagueRunnersUp;
    short CupWinner;
    short CupRunnersUp;
    short ChampQualifiers[10];
    short ChampWhy[10];
    short UEFAQualifiers[10];
    short UEFAWhy[10];
    short PlayOffQualifiers[10];
    short PlayOffWinner[10];
    short ChampTeams;
    short UEFATeams;
    static char String1[15][50];
    static char String2[15][50];

    if (IsItNewMenu()) {
        Auto_SetUp_Menus(2);
        Division = 0;

        num_divs = GetNumberOfDivs();
        switch (num_divs) {
        case 2:
            TablePtr1 = ButtonsFor2Divs;
            break;

        case 3:
            TablePtr1 = ButtonsFor3Divs;
            break;

        case 4:
            TablePtr1 = ButtonsFor4Divs;
            break;

        case 5:
            TablePtr1 = ButtonsFor5Divs;
            break;

        case 6:
            TablePtr1 = ButtonsFor6Divs;
            break;

        default:
            TablePtr1 = ButtonsFor2Divs;
            break;
        }

        for (i = 0; i < num_divs; i++) {
            Var3[i + 1] = PMW_GetShortLeagueName(i);
        }

        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    for (i = 0; i < 21; i++) {
        Var1[i] = -1;
        Var2[i] = -1;
        PCVar1[i] = "";
        PCVar2[i] = "";
    }

    for (i = 0; i < 10; i++) {
        UEFAQualifiers[i] = -1;
        ChampQualifiers[i] = -1;
        ChampWhy[i] = -1;
        UEFAWhy[i] = -1;
        PlayOffQualifiers[i] = -1;
        PlayOffWinner[i] = -1;
    }

    LeagueChampions = PMW_GetCupHistory(1, Division + 7, &LeagueRunnersUp);
    CupWinner = PMW_GetCupHistory(1, 0, &CupRunnersUp);

    if (Division == 0) {
        PMW_GetEuroQualifiers(&ChampTeams, &UEFATeams);

        for (i = 0; i < ChampTeams; i++) {
            ChampQualifiers[i] = QualifiedForEuros[i];
            ChampWhy[i] = PMW_GetReasonForEuroPlace(ChampQualifiers[i]);
        }

        for (i = 0; i < UEFATeams; i++) {
            UEFAQualifiers[i] = QualifiedForEuros[i + ChampTeams];
            UEFAWhy[i] = PMW_GetReasonForEuroPlace(UEFAQualifiers[i]);
        }
    } else {
        for (i = 0; i < PMW_NoOfPlayOffPlaces(Division); i++) {
            PlayOffQualifiers[i] = PMW_TeamsInPlayOff(Division, &PlayOffWinner[i], i);
        }
    }

    Var4[0] = PMW_GetLeagueName(Division);

    Var1[0] = 1470;
    Var1[1] = 1467;
    Var2[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(LeagueChampions));
    Var2[1] = PMW_GetTeamNameNo(PMW_GetTeamNo(LeagueRunnersUp));

    for (i = 0; i < 6; i++) {
        Var18[i] = FCOL_White;
    }

    Var18[Division] = FCOL_Highlight;

    if (Division == 0) {
        sprintf(String1[2], "%s %s", GetTextAddr(PMW_GetCompetitionName(0)), GetTextAddr(1466));
        PCVar1[2] = String1[2];
        Var2[2] = PMW_GetTeamNameNo(PMW_GetTeamNo(CupWinner));

        Var1[3] = 1821;
        Index = 4;

        for (i = 0; i < ChampTeams; i++) {
            if (ChampWhy[i] != -1) {
                if (ChampWhy[i] == 1470) {
                    sprintf(String2[Index + i], "%s (%s %s)",
                            GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(ChampQualifiers[i]))),
                            GetTextAddr(PMW_GetShortLeagueName(0)), GetTextAddr(ChampWhy[i]));
                } else if (ChampWhy[i] == 1467) {
                    sprintf(String2[Index + i], "%s (%s %s)",
                            GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(ChampQualifiers[i]))),
                            GetTextAddr(PMW_GetCompetitionName(0)), GetTextAddr(ChampWhy[i]));
                } else {
                    sprintf(String2[Index + i], "%s (%s %s)",
                            GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(ChampQualifiers[i]))),
                            GetTextAddr(PMW_GetCompetitionName(6)), GetTextAddr(ChampWhy[i]));
                }
                PCVar2[Index + i] = String2[Index + i];
            } else {
                Var2[Index + i] = PMW_GetTeamNameNo(PMW_GetTeamNo(ChampQualifiers[i]));
            }
        }

        Index += i;

        Var1[Index] = 1822;
        Index++;

        for (i = 0; i < UEFATeams; i++) {
            if (UEFAWhy[i] != -1) {
                if (UEFAWhy[i] == 1845) {
                    sprintf(String2[Index + i], "%s (%s %s)",
                            GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(UEFAQualifiers[i]))),
                            GetTextAddr(PMW_GetCompetitionName(4)), GetTextAddr(UEFAWhy[i]));
                    PCVar2[Index + i] = String2[Index + i];
                } else {
                    sprintf(String2[Index + i], "%s (%s %s)",
                            GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(UEFAQualifiers[i]))),
                            GetTextAddr(PMW_GetCompetitionName(0)), GetTextAddr(UEFAWhy[i]));
                    PCVar2[Index + i] = String2[Index + i];
                }
            } else {
                Var2[Index + i] = PMW_GetTeamNameNo(PMW_GetTeamNo(UEFAQualifiers[i]));
            }

        }
    } else {
        if (PMW_IsThereAPlayOff(Division) == 1) {
            Var1[2] = 1819;
            Index = 3;

            for (i = 0; i < PMW_NoOfPlayOffPlaces(Division); i++) {
                if (PlayOffWinner[i] != -1) {
                    sprintf(String2[Index + i], "%s (%s)",
                            GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(PlayOffQualifiers[i]))),
                            GetTextAddr(1818));
                    PCVar2[Index + i] = String2[Index + i];
                } else {
                    Var2[Index + i] = PMW_GetTeamNameNo(PMW_GetTeamNo(PlayOffQualifiers[i]));
                }
            }
        } else {
            Var1[2] = -1;

            for (i = 0; i < PMW_NoOfPlayOffPlaces(Division); i++) {
                PCVar2[i + 3] = "";
                Var2[i + 3] = -1;
            }
        }
    }
}

/*
================
Func_Prem

Shows the highest division
================
*/
static short Func_Prem(HOTSPOT_ITEM *HS_Ptr)
{
    Division = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div1

Shows division 1
================
*/
static short Func_Div1(HOTSPOT_ITEM *HS_Ptr)
{
    Division = 1;
    return MENU_REDRAW;
}

/*
================
Func_Div2

Shows division 2
================
*/
static short Func_Div2(HOTSPOT_ITEM *HS_Ptr)
{
    Division = 2;
    return MENU_REDRAW;
}

/*
================
Func_Div3

Shows division 3
================
*/
static short Func_Div3(HOTSPOT_ITEM *HS_Ptr)
{
    Division = 3;
    return MENU_REDRAW;
}

/*
================
Func_Div4

Shows division 4
================
*/
static short Func_Div4(HOTSPOT_ITEM *HS_Ptr)
{
    Division = 4;
    return MENU_REDRAW;
}

/*
================
Func_Div5

Shows division 5
================
*/
static short Func_Div5(HOTSPOT_ITEM *HS_Ptr)
{
    Division = 5;
    return MENU_REDRAW;
}

/*
================
Func_Done

Back to the main menu
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
ShadeDivName

The dark box behind the division's name
================
*/
static void ShadeDivName(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
}

static MENU_ITEM Menu_Tab1[] = {
    { M_SPECIAL, { { 0, 0, 560, 20 } }, TableShadedBarSpecial, NULL },
    { M_TEXT_SPTR, { { 8, 2, ALIGN_TOPLEFT, 2 } }, Var1, NULL },
    { M_TEXT_PTR_CPTR, { { 8, 2, ALIGN_TOPLEFT, 4 } }, PCVar1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_SPTR, { { 258, 2, ALIGN_TOPLEFT, 2 } }, Var2, NULL },
    { M_TEXT_PTR_CPTR, { { 258, 2, ALIGN_TOPLEFT, 4 } }, PCVar2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN13[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN13, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_SPECIAL, { { 40, 110, 560, 300 } }, Draw_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1817, NULL },
    { M_SPECIAL, { { 32, 68, 576, 30 } }, ShadeDivName, NULL },
    { M_SPECIAL, { { 32, 68, 576, 30 } }, Draw_OutlineSpecial, NULL },
    { M_TEXT_SPTR, { { 320, 70, ALIGN_TOP, 0 } }, Var4, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE, { { 40, 110, 15, 20 } }, Menu_Tab1, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
