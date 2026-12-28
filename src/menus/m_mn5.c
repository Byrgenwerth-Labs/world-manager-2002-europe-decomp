// m_mn5.c -- the teams of the divisions, to look at one of them

#include "common.h"

void SetMenuTableRows(short Number);
void DisableEscapeButton(void);

static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static void TheOnlyReasonWhyTheyLost(short x, short y, short w, short h, short tabrow);
static short Func_View_1(HOTSPOT_ITEM *HS_Ptr);
static short Func_View_2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div5(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div6(HOTSPOT_ITEM *HS_Ptr);

short Manager = 1;
static short SquadHighlight = 0;
static short DonethisSquadStuff = 0;
static MENU_ITEM ButtonsFor6Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var14, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 169, 20 } }, Var5, Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 149, 457, 169, 20 } }, &Var5[1], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 233, 457, 169, 20 } }, &Var5[2], Func_Div3 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 317, 457, 169, 20 } }, &Var5[3], Func_Div4 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[4], NULL },
    { EXMTP_BUTTON_LPTR, { { 401, 457, 169, 20 } }, &Var5[4], Func_Div5 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[5], NULL },
    { EXMTP_BUTTON_LPTR, { { 485, 457, 169, 20 } }, &Var5[5], Func_Div6 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor5Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var14, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 101, 20 } }, Var5, Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 166, 457, 101, 20 } }, &Var5[1], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 267, 457, 101, 20 } }, &Var5[2], Func_Div3 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 368, 457, 101, 20 } }, &Var5[3], Func_Div4 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[4], NULL },
    { EXMTP_BUTTON_LPTR, { { 469, 457, 101, 20 } }, &Var5[4], Func_Div5 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor4Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var14, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 126, 20 } }, Var5, Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 191, 457, 126, 20 } }, &Var5[1], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 317, 457, 126, 20 } }, &Var5[2], Func_Div3 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 443, 457, 126, 20 } }, &Var5[3], Func_Div4 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor3Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var14, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 169, 20 } }, Var5, Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 234, 457, 169, 20 } }, &Var5[1], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 403, 457, 169, 20 } }, &Var5[2], Func_Div3 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor2Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var14, NULL },
    { EXMTP_BUTTON_LPTR, { { 45, 457, 262, 20 } }, Var5, Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var14[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 307, 457, 262, 20 } }, &Var5[1], Func_Div2 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static short DivSize;

static MENU_ITEM Menu_Tab1[];
static MENU_ITEM Menu_Tab2[];

/*
================
PickAllSides

Gives the players of every team of the country their shirts, once
================
*/
void PickAllSides(void)
{
    short i;

    DonethisSquadStuff = TRUE;
    HourGlass(TRUE);
    for (i = 0; i < 250; i++) {
        if (PMW_GetNation(i) == Base) {
            PMW_GetSquad(i);
            PMW_PickSpareShirts(i, 5, 0);
        }
    }
    HourGlass(FALSE);
}

/*
================
Init_M_MN5

Lists the teams of a division in two columns, with a button for each division of the country
================
*/
void Init_M_MN5(void)
{
    short i;
    short j;
    short num_divs;

    if (IsItNewMenu()) {
        CurrentDivision = 0;
        Manager = 1;
        DisableEscapeButton();

        num_divs = GetNumberOfDivs();
        for (i = 0; i < num_divs; i++) {
            Var5[i] = PMW_GetLeagueName(i);
        }

        if (!DonethisSquadStuff) {
            PickAllSides();
        }
    }

    Var26[0] = SquadHighlight;

    j = 0;
    DivSize = PMW_GetDivisionSize(CurrentDivision);
    SetMenuTableRows((DivSize + 1) / 2);

    for (i = 0; i < 250; i++) {
        if (PMW_GetDivision(i) == CurrentDivision && PMW_GetNation(i) == Base && j < (DivSize + 1) / 2) {
            Var1[j] = PMW_GetTeamNo(i);
            j++;
        } else if (PMW_GetDivision(i) == CurrentDivision && PMW_GetNation(i) == Base) {
            Var2[j - (DivSize + 1) / 2] = PMW_GetTeamNo(i);
            j++;
        }
    }

    for (i = 0; i < 32; i++) {
        Var14[i] = FCOL_White;
    }
    Var14[CurrentDivision] = FCOL_Highlight;

    if (Manager == 1) {
        Var15[0] = FCOL_Highlight;
        Var15[1] = FCOL_White;
    } else {
        Var15[0] = FCOL_White;
        Var15[1] = FCOL_Highlight;
    }

    if (PMW_FindHumanTeam() != -1) {
        Var10[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_FindHumanTeam()));
    } else {
        Var10[0] = -1;
    }
    if (PMW_FindHumanTeam() != -1) {
        Var10[1] = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_FindHumanTeam()));
    } else {
        Var10[1] = -1;
    }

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
    }
}

/*
================
Func_View_1

Shows the team on this line of the left column
================
*/
static short Func_View_1(HOTSPOT_ITEM *HS_Ptr)
{
    ViewSquad = PMW_FindTeamNo(PMW_GetTeamNameNo(Var1[HS_Ptr->HS_TabRowNum]) - 13000);
    MenuOption = MENU_W_MN1_2;
    SquadHighlight = 0;
    return MENU_EXIT;
}

/*
================
Func_View_2

Shows the team on this line of the right column
================
*/
static short Func_View_2(HOTSPOT_ITEM *HS_Ptr)
{
    ViewSquad = PMW_FindTeamNo(PMW_GetTeamNameNo(Var2[HS_Ptr->HS_TabRowNum]) - 13000);
    MenuOption = MENU_W_MN1_2;
    SquadHighlight = 0;
    return MENU_EXIT;
}

/*
================
Func_Back

Back to the title menu
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN0;
    return MENU_EXIT;
}

/*
================
Func_Div1

Shows the first division
================
*/
static short Func_Div1(HOTSPOT_ITEM *HS_Ptr)
{
    CurrentDivision = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div2

Shows the second division
================
*/
static short Func_Div2(HOTSPOT_ITEM *HS_Ptr)
{
    CurrentDivision = 1;
    return MENU_REDRAW;
}

/*
================
Func_Div3

Shows the third division
================
*/
static short Func_Div3(HOTSPOT_ITEM *HS_Ptr)
{
    CurrentDivision = 2;
    return MENU_REDRAW;
}

/*
================
Func_Div4

Shows the fourth division
================
*/
static short Func_Div4(HOTSPOT_ITEM *HS_Ptr)
{
    CurrentDivision = 3;
    return MENU_REDRAW;
}

/*
================
Func_Div5

Shows the fifth division
================
*/
static short Func_Div5(HOTSPOT_ITEM *HS_Ptr)
{
    CurrentDivision = 4;
    return MENU_REDRAW;
}

/*
================
Func_Div6

Shows the sixth division
================
*/
static short Func_Div6(HOTSPOT_ITEM *HS_Ptr)
{
    CurrentDivision = 5;
    return MENU_REDRAW;
}

static MENU_ITEM Menu_Tab1[] = {
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var1, NULL },
    { M_SPECIAL, { { 0, 0, 275, 26 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 275, 26 } }, (void *) -1, Func_View_1 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab2[] = {
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_SPECIAL, { { 0, 0, 275, 26 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 275, 26 } }, (void *) -1, Func_View_2 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
TheOnlyReasonWhyTheyLost

The number of lines of the right column, which is the shorter one when the number of teams is odd
================
*/
static void TheOnlyReasonWhyTheyLost(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(DivSize / 2);
}

MENU_ITEM Menu_M_MN5[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN5, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 728, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 40, 90, 0, 28 } }, Menu_Tab1, NULL },
    { M_TABLE, { { 325, 90, 0, 28 } }, Menu_Tab2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
