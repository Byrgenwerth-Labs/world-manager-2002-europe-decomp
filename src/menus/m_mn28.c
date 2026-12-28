// m_mn28.c -- the list of the teams that can be looked at, sorted by country or by name

#include "common.h"

void SetMenuTableRows(short Number);

static short Func_ViewSquad(short Index);
static short Func_ScrollLeft(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollRight(HOTSPOT_ITEM *HS_Ptr);
static short Func_Alpha(HOTSPOT_ITEM *HS_Ptr);
static short Func_Country(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_TeamCol1(HOTSPOT_ITEM *HS_Ptr);
static short Func_TeamCol2(HOTSPOT_ITEM *HS_Ptr);
static void SetTableRowsForCol1(short x, short y, short w, short h, short tabrow);
static void SetTableRowsForCol2(short x, short y, short w, short h, short tabrow);

static short Page = 0;
static short RowCol1 = 0;
static short RowCol2 = 0;
static short AmountInList;
static short TheList[250];
static short AmountOfPages;
static char String1[13][200];
static char String2[13][200];
static short Temp;
static short SortFlag;
static short Resort;
static short count;

static MENU_ITEM Menu_Tab1[];
static MENU_ITEM Menu_Tab2[];

/*
================
Init_M_MN28

Collects the teams with a full squad of the countries that the player doesn't manage, sorts them and shows two columns of 13 on a page
================
*/
void Init_M_MN28(void)
{
    short i;
    short j;

    ViewSquad = PMW_FindHumanTeam();

    if (IsItNewMenu()) {
        PMW_GetSquad(ViewSquad);
        Auto_SetUp_Menus(3);

        if (SortFlag < 0 || SortFlag > 1) {
            SortFlag = 1;
        }

        Temp = 0;
        AmountInList = 0;
        AmountOfPages = 0;
        Resort = 1;

        Var9[1] = FCOL_White;
        Var9[0] = FCOL_Yellow;

        for (i = 0; i < 250; i++) {
            TheList[i] = -1;
        }

        count = 0;
        for (i = 0; i < 250; i++) {
            if (PMW_GetNation(i) != PMW_GetNationBase()) {
                if (TempSquadSize[i] > 16 && PMW_GetNation(i) < 32 && PMW_GetActualSquadSize(i) > 11) {
                    TheList[AmountInList] = i;
                    AmountInList++;
                }
            }
        }

        for (i = AmountInList; i < 1200; i++) {
            TheList[i] = -1;    // BUG: TheList has 250 entries
        }

        AmountOfPages = (AmountInList - 1) / 13;
        EmployButton(BUTTON_R2 | BUTTON_LEFT, Func_ScrollLeft);
        EmployButton(BUTTON_R2 | BUTTON_RIGHT, Func_ScrollRight);
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    if (Resort) {
        Resort = 0;

        if (SortFlag == 1) {
            char name[2][50];

            for (i = 0; i < AmountInList - 1; i++) {
                for (j = i + 1; j < AmountInList; j++) {
                    sprintf(name[0], "%s", GetTextAddr(PMW_GetNationalityNo(PMW_GetNation(TheList[i]))));
                    sprintf(name[1], "%s", GetTextAddr(PMW_GetNationalityNo(PMW_GetNation(TheList[j]))));
                    if (strcmp(name[0], name[1]) > 0) {
                        Temp = TheList[i];
                        TheList[i] = TheList[j];
                        TheList[j] = Temp;
                    }
                }
            }

            Var9[1] = FCOL_Yellow;
            Var9[0] = FCOL_White;
        } else if (SortFlag == 0) {
            Var9[1] = FCOL_White;
            Var9[0] = FCOL_Yellow;
            AlphaSortTeams(TheList, AmountInList, 0);
        }
    }

    Var8[0] = Page + 1;
    Var8[1] = Page + 2;
    RowCol1 = 0;
    RowCol2 = 0;

    for (i = 0; i < 13; i++) {
        if (TheList[i + Page * 13] != -1) {
            Var2[i] = PMW_GetTeamNo(TheList[i + Page * 13]);
            sprintf(String1[i], "(%s)", GetTextAddr(PMW_GetNation(TheList[i + Page * 13]) + 500));
            PCVar1[i] = String1[i];
            RowCol1++;
        } else {
            Var2[i] = -1;
            PCVar1[i] = GetTextAddr(-1);
        }

        if (TheList[i + Page * 13 + 13] != -1) {
            Var4[i] = PMW_GetTeamNo(TheList[i + Page * 13 + 13]);
            sprintf(String2[i], "(%s)", GetTextAddr(PMW_GetNation(TheList[i + Page * 13 + 13]) + 500));
            PCVar2[i] = String2[i];
            RowCol2++;
        } else {
            Var4[i] = -1;
            PCVar3[i] = GetTextAddr(-1);
        }
    }
}

/*
================
Func_ScrollLeft

Back by a page
================
*/
static short Func_ScrollLeft(HOTSPOT_ITEM *HS_Ptr)
{
    Page--;
    if (Page < 0) {
        Page = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollRight

On by a page
================
*/
static short Func_ScrollRight(HOTSPOT_ITEM *HS_Ptr)
{
    Page++;
    if (AmountOfPages - 1 < Page) {
        Page = AmountOfPages - 1;
    }
    return MENU_REDRAW;
}

/*
================
Func_Alpha

Sorts the teams by their names
================
*/
static short Func_Alpha(HOTSPOT_ITEM *HS_Ptr)
{
    SortFlag = 0;
    Resort = 1;
    return MENU_REDRAW;
}

/*
================
Func_Country

Sorts the teams by their countries
================
*/
static short Func_Country(HOTSPOT_ITEM *HS_Ptr)
{
    SortFlag = 1;
    Resort = 1;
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
Func_ViewSquad

The squad of the team at place Index of the list
================
*/
static short Func_ViewSquad(short Index)
{
    if (TheList[Index] != -1) {
        ViewSquad = TheList[Index];
        MenuOption = 2;    // DoMainMenu() makes MENU_M_MN7 of it
        SquadMenu_CameFrom = MENU_M_MN28;
        return MENU_EXIT;
    }
    return MENU_NOEXIT;
}

/*
================
Func_TeamCol1

The squad of a team in the left column
================
*/
static short Func_TeamCol1(HOTSPOT_ITEM *HS_Ptr)
{
    short Index;    // our name

    Index = HS_Ptr->HS_TabRowNum + Page * 13;
    return Func_ViewSquad(Index);
}

/*
================
Func_TeamCol2

The squad of a team in the right column
================
*/
static short Func_TeamCol2(HOTSPOT_ITEM *HS_Ptr)
{
    short Index;    // our name

    Index = HS_Ptr->HS_TabRowNum + Page * 13 + 13;
    return Func_ViewSquad(Index);
}

/*
================
SetTableRowsForCol1

The number of lines in the left column
================
*/
static void SetTableRowsForCol1(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(RowCol1);
}

/*
================
SetTableRowsForCol2

The number of lines in the right column
================
*/
static void SetTableRowsForCol2(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(RowCol2);
}

static MENU_ITEM Menu_Tab1[] = {
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_SPECIAL, { { 0, 0, 270, 26 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 270, 26 } }, (void *) -1, Func_TeamCol1 },
    { M_TEXT_PTR_CPTR, { { 262, 14, ALIGN_RIGHT, 4 } }, PCVar1, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab2[] = {
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var4, NULL },
    { M_SPECIAL, { { 0, 0, 270, 26 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 270, 26 } }, (void *) -1, Func_TeamCol2 },
    { M_TEXT_PTR_CPTR, { { 262, 14, ALIGN_RIGHT, 4 } }, PCVar2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN28[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN28, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 80, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_HOTSPOT, { { 41, 451, 8, 20 } }, (void *) -1, Func_ScrollLeft },
    { M_HOTSPOT, { { 50, 451, 8, 20 } }, (void *) -1, Func_ScrollRight },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLLLR, NULL },
    { M_TEXT_IMM, { { 42, 76, ALIGN_TOPLEFT, 0 } }, (void *) 430, NULL },
    { M_NUMBER_SPTR, { { 92, 76, ALIGN_TOPLEFT, 2 } }, Var8, NULL },
    { M_TEXT_IMM, { { 338, 76, ALIGN_TOPLEFT, 0 } }, (void *) 430, NULL },
    { M_NUMBER_SPTR, { { 388, 76, ALIGN_TOPLEFT, 2 } }, &Var8[1], NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowsForCol1, NULL },
    { M_TABLE, { { 40, 92, 0, 26 } }, Menu_Tab1, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowsForCol2, NULL },
    { M_TABLE, { { 336, 92, 0, 26 } }, Menu_Tab2, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var9, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) 890, Func_Alpha },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var9[1], NULL },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) 891, Func_Country },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
