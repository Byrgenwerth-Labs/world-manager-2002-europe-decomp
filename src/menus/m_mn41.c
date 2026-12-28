// m_mn41.c -- the winners of the leagues and cups

#include "common.h"

void SetMenuTableRows(short Number);

static short Func_Cups3(DROP_MENU_HEADER *DMHPtr);
static short Func_Cups6(DROP_MENU_HEADER *DMHPtr);
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_Cups1(DROP_MENU_HEADER *DMHPtr);
static short Func_Cups2(DROP_MENU_HEADER *DMHPtr);
static short Func_Cups4(DROP_MENU_HEADER *DMHPtr);
static short Func_Cups5(DROP_MENU_HEADER *DMHPtr);
static short Func_Cups7(DROP_MENU_HEADER *DMHPtr);
static short Func_League1(DROP_MENU_HEADER *DMHPtr);
static short Func_League2(DROP_MENU_HEADER *DMHPtr);
static short Func_League3(DROP_MENU_HEADER *DMHPtr);
static short Func_League4(DROP_MENU_HEADER *DMHPtr);
static short Func_League5(DROP_MENU_HEADER *DMHPtr);
static short Func_League6(DROP_MENU_HEADER *DMHPtr);
static void KristyWrightLovesMyCock(short Startx, short Starty, short Width, short Height, short Tabrow);

static short TheComp = 0;
static short ScrollBegin = 0;
static DROP_MENU_ITEM CupList4[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var7, Func_Cups1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[1], Func_Cups2, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[3], Func_Cups4, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[4], Func_Cups5, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[6], Func_Cups7, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM CupList4Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, CupList4, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static DROP_MENU_ITEM CupList3[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var7, Func_Cups1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[1], Func_Cups2, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[3], Func_Cups4, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[4], Func_Cups5, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[6], Func_Cups7, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM CupList3Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, CupList3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static DROP_MENU_ITEM CupList2[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var7, Func_Cups1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[1], Func_Cups2, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[4], Func_Cups5, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[6], Func_Cups7, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM CupList2Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, CupList2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static DROP_MENU_ITEM CupList1[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var7, Func_Cups1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[4], Func_Cups5, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var7[6], Func_Cups7, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM CupList1Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, CupList1, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static DROP_MENU_ITEM LeagueList6[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var8, Func_League1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[1], Func_League2, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[2], Func_League3, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[3], Func_League4, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[4], Func_League5, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[5], Func_League6, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM LeagueList6Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, LeagueList6, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static DROP_MENU_ITEM LeagueList5[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var8, Func_League1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[1], Func_League2, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[2], Func_League3, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[3], Func_League4, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[4], Func_League5, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM LeagueList5Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, LeagueList5, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static DROP_MENU_ITEM LeagueList4[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var8, Func_League1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[1], Func_League2, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[2], Func_League3, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[3], Func_League4, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM LeagueList4Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, LeagueList4, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static DROP_MENU_ITEM LeagueList3[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var8, Func_League1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[1], Func_League2, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[2], Func_League3, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM LeagueList3Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, LeagueList3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static DROP_MENU_ITEM LeagueList2[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var8, Func_League1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[1], Func_League2, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM LeagueList2Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, LeagueList2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };
static MENU_ITEM ScrollTable[] = {
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static short List;
static short LeagueFlag;
static short List1[40];
static short List2[40];
static short List3[40];
static short List4[40];

/*
================
GetCupIcon

The small picture of a cup, counted from I_TINYFAC
================
*/
short GetCupIcon(short Comp)
{
    switch (Comp) {
    case 0:
        return 0;    // I_TINYFAC

    case 1:
        return 2;    // I_TINYWOR

    case 2:
        return 1;    // I_TINYGEN

    case 3:
        return 10;    // I_TINYAUT

    case 4:
        return 4;    // I_TINYUEF

    case 5:
        return 6;    // I_TINYCHA

    case 6:
        return 5;    // I_TINYEUR
    }
}

/*
================
GetLeagueIcon

The small picture of a league, counted from I_TINYPRE. The competitions from 7 on are leagues.
================
*/
short GetLeagueIcon(short Comp)
{
    switch ((short) (Comp - 7)) {
    case 0:
        return 0;    // I_TINYPRE

    case 1:
        return 8;    // I_TINY2L

    case 2:
        return 9;    // I_TINY3L

    case 3:
        return 10;    // I_TINY4L

    case 4:
        return 4;    // I_TINYLOW
    }

    return 0;
}

/*
================
Init_M_MN41

Sets up the list of a competition's winners, the latest at the top: 13 lines with the season, the champions and the second. At first it is the first cup.
The menus over the two buttons get as many leagues and cups as the country has.
================
*/
void Init_M_MN41(void)
{
    short i;
    short num_divs;

    if (IsItNewMenu()) {
        Auto_SetUp_Menus(2);
        LeagueFlag = 0;
        TheComp = 0;

        for (i = 0; i < 7; i++) {
            Var7[i] = PMW_GetCompetitionName(i);
        }

        num_divs = GetNumberOfDivs();
        for (i = 0; i < num_divs; i++) {
            Var8[i] = PMW_GetLeagueName(i);
        }

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown);
        EmployButton(BUTTON_TRIANGLE, Func_Quit);

        List = 0;
    }

    List3[0] = PMW_GetSeasonNo() + 2000;
    List4[0] = (PMW_GetSeasonNo() + 2001) % 100;

    for (i = 0; i < 40; i++) {
        if (i + 1 < 40) {
            if (List3[i] - 1 < 0) {
                List3[i + 1] = 99;
            } else {
                List3[i + 1] = List3[i] - 1;
            }
            if (List4[i] - 1 < 0) {
                List4[i + 1] = 99;
            } else {
                List4[i + 1] = List4[i] - 1;
            }
        }
        List1[i] = PMW_GetCupHistory(i, TheComp, &List2[i]);
    }

    for (i = 0; i < 40; i++) {
        printf("List1[i]=%d\n", List1[i]);
        printf("List3[i]=%d\n", List2[i]);
    }

    Var1[0] = -1;
    Var2[0] = -1;
    Var3[0] = -32768;
    Var4[0] = -32768;
    Var5[0] = -1;

    if (LeagueFlag == 1) {
        Var6[0] = PMW_GetLeagueName(TheComp - 7);
        Var12[0] = 0;
        Var12[1] = 1;
        Var9[0] = GetLeagueIcon(TheComp) + I_TINYPRE;
    } else {
        Var6[0] = PMW_GetCompetitionName(TheComp);
        Var9[0] = GetCupIcon(TheComp) + I_TINYFAC;
        Var12[0] = 1;
        Var12[1] = 0;
    }

    List = 0;

    for (i = 1; i < 14; i++) {
        if (List1[i - 1 + ScrollBegin] != -1) {
            Var1[List] = PMW_GetTeamNameNo(PMW_GetTeamNo(List1[i - 1 + ScrollBegin]));
            Var2[List] = PMW_GetTeamNameNo(PMW_GetTeamNo(List2[i - 1 + ScrollBegin]));
            Var3[List] = List3[i - 1 + ScrollBegin];
            Var4[List] = List4[i - 1 + ScrollBegin];
            Var5[List] = 125;

            List++;
        } else {
            Var1[List] = -1;
            Var2[List] = -1;
            Var3[List] = -32768;
            Var4[List] = -32768;
            Var5[List] = -1;
        }
    }

    if (List >= 14) {
        SetMenuTableRows(13);

        TablePtr3 = ScrollTable;
    } else {
        SetMenuTableRows(List);
        TablePtr3 = BlankTable;
    }

    switch (GetNumberOfDivs()) {
    case 2:
        TablePtr2 = LeagueList2Ptr;
        break;

    case 3:
        TablePtr2 = LeagueList3Ptr;
        break;

    case 4:
        TablePtr2 = LeagueList4Ptr;
        break;

    case 5:
        TablePtr2 = LeagueList5Ptr;
        break;

    case 6:
        TablePtr2 = LeagueList6Ptr;
        break;

    default:
        TablePtr2 = LeagueList2Ptr;
    }

    switch (GetNumberOfCups()) {
    case 1:
        TablePtr1 = CupList1Ptr;
        break;

    case 2:
        TablePtr1 = CupList2Ptr;
        break;

    case 3:
        TablePtr1 = CupList3Ptr;
        break;

    case 4:
        TablePtr1 = CupList4Ptr;
        break;

    default:
        TablePtr1 = CupList1Ptr;
    }
}

/*
================
Func_Quit
================
*/
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_ScrollUp

One line further down the list, as long as something stands below
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (List1[ScrollBegin + 13] == -1 || ScrollBegin + 13 >= 40) {
        // the value stays as it is; not even the compiler drops this, the original stores it back
        ScrollBegin = ScrollBegin;
    } else {
        ScrollBegin++;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

One line back up the list
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    ScrollBegin--;
    if (ScrollBegin < 0) {
        ScrollBegin = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_Cups1

Shows the winners of the first cup
================
*/
static short Func_Cups1(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 0;
    LeagueFlag = 0;
    return MENU_REDRAW;
}

/*
================
Func_Cups2
================
*/
static short Func_Cups2(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 1;
    LeagueFlag = 0;
    return MENU_REDRAW;
}

/*
================
Func_Cups3
================
*/
static short Func_Cups3(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 2;
    LeagueFlag = 0;
    return MENU_REDRAW;
}

/*
================
Func_Cups4
================
*/
static short Func_Cups4(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 3;
    LeagueFlag = 0;
    return MENU_REDRAW;
}

/*
================
Func_Cups5
================
*/
static short Func_Cups5(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 4;
    LeagueFlag = 0;
    return MENU_REDRAW;
}

/*
================
Func_Cups6
================
*/
static short Func_Cups6(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 5;
    LeagueFlag = 0;
    return MENU_REDRAW;
}

/*
================
Func_Cups7
================
*/
static short Func_Cups7(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 6;
    LeagueFlag = 0;
    return MENU_REDRAW;
}

/*
================
Func_League1

Shows the champions of the first league
================
*/
static short Func_League1(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 7;
    LeagueFlag = 1;
    return MENU_REDRAW;
}

/*
================
Func_League2
================
*/
static short Func_League2(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 8;
    LeagueFlag = 1;
    return MENU_REDRAW;
}

/*
================
Func_League3
================
*/
static short Func_League3(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 9;
    LeagueFlag = 1;
    return MENU_REDRAW;
}

/*
================
Func_League4
================
*/
static short Func_League4(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 10;
    LeagueFlag = 1;
    return MENU_REDRAW;
}

/*
================
Func_League5
================
*/
static short Func_League5(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 11;
    LeagueFlag = 1;
    return MENU_REDRAW;
}

/*
================
Func_League6
================
*/
static short Func_League6(DROP_MENU_HEADER *DMHPtr)
{
    TheComp = 12;
    LeagueFlag = 1;
    return MENU_REDRAW;
}

/*
================
Func_Trophies
================
*/
short Func_Trophies(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN41;
    return MENU_EXIT;
}

/*
================
Func_LeagueRecords
================
*/
short Func_LeagueRecords(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN42;
    return MENU_EXIT;
}

/*
================
KristyWrightLovesMyCock

Watches the pointer over a part of the screen that shows nothing: who presses six buttons in the right order there gets into the debug menu. Outside of
it, or with a wrong button, the order begins anew.
================
*/
static void KristyWrightLovesMyCock(short Startx, short Starty, short Width, short Height, short Tabrow)
{
    static short ComboCounter = 0;
    static short Combo[6] = { BUTTON_SELECT, BUTTON_L2, BUTTON_R2, BUTTON_SELECT, BUTTON_R2, BUTTON_L2 };
    static short ComboDebounce = 0;
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouseCoords(&MouseX, &MouseY, &MouseButtons);

    if (MouseX < Startx || MouseX > Startx + Width || MouseY < Starty || MouseY > Starty + Height) {
        ComboCounter = 0;
        ComboDebounce = 0;
        return;
    }

    MouseButtons = DoAllMouseButtons();
    if (MouseButtons) {
        if (!ComboDebounce) {
            ComboDebounce = 1;
            if (MouseButtons == Combo[ComboCounter]) {
                ComboCounter++;
                if (ComboCounter == 6) {
                    DebugScreenAccessMode = 1;
                    MenuCameFrom = MenuOption;
                    MenuOption = MENU_DEBUGMENU5;
                    ForceReturnValue(MENU_EXIT);
                }
            } else if (MouseButtons == Combo[0]) {
                ComboCounter = 1;
            } else {
                ComboCounter = 0;
            }
        }
    } else {
        ComboDebounce = 0;
    }
}

static SPECIAL_ANIMATION MyGirlfriendIsKristyWrightFromHomeAndAway = { 4, 1, KristyWrightLovesMyCock };

static MENU_ITEM Menu_Tab1[] = {
    { M_SPECIAL, { { 40, 0, 497, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_NUMBER_SPTR, { { 80, 2, ALIGN_TOPRIGHT, 2 } }, Var3, NULL },
    { M_TEXT_SPTR, { { 85, 2, ALIGN_TOPLEFT, 2 } }, Var5, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 0x4, NULL },
    { M_NUMBER_SPTR, { { 95, 2, ALIGN_TOPLEFT, 2 } }, Var4, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 180, 0, 162, 20 } }, (void *) -1, NULL },
    { M_TEXT_SPTR, { { 184, 2, ALIGN_TOPLEFT, 2 } }, Var1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { EXMTP_BUTTON_IMM, { { 400, 0, 162, 20 } }, (void *) -1, NULL },
    { M_TEXT_SPTR, { { 404, 2, ALIGN_TOPLEFT, 2 } }, Var2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN41[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN41, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, Var6, NULL },
    { M_TEXT_IMM, { { 261, 128, ALIGN_TOP, 0 } }, (void *) 1466, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_IMM, { { 481, 128, ALIGN_TOP, 0 } }, (void *) 1467, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE, { { 0, 170, 0, 20 } }, Menu_Tab1, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 169, 20 } }, (void *) 1469, Func_LeagueRecords },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var12, NULL },
    { EXMTP_BUTTON_IMM, { { 234, 457, 169, 20 } }, (void *) 867, Func_NoExit },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_ANIMATION, { { 238, 440, 162, 30 } }, &MyGirlfriendIsKristyWrightFromHomeAndAway, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var12[1], NULL },
    { EXMTP_BUTTON_IMM, { { 403, 457, 169, 20 } }, (void *) 868, Func_NoExit },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr3, NULL },
    { M_ICON_SPTR, { { 90, 114, ALIGN_CENTRE, 2 } }, Var9, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
