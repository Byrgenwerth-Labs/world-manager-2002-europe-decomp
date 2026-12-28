// m_mn11.c -- the table of a division

#include "common.h"

static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_ViewSquad(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void Func_ByeBye(void);
static short Func_Prem(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div5(HOTSPOT_ITEM *HS_Ptr);
static void DrawShadedBackgroundBars(short Startx, short Starty, short Width, short Height, short Tabrow);
static void LinesStuff(short x, short y, short w, short h, short tabrow);

static MENU_ITEM ButtonsFor6Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var18, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 169, 20 } }, &Var1[1], Func_Prem },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 234, 457, 169, 20 } }, &Var1[2], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 403, 457, 169, 20 } }, &Var1[3], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 169, 20 } }, &Var1[4], Func_Div3 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[4], NULL },
    { EXMTP_BUTTON_LPTR, { { 234, 457, 169, 20 } }, &Var1[5], Func_Div4 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[5], NULL },
    { EXMTP_BUTTON_LPTR, { { 403, 457, 169, 20 } }, &Var1[6], Func_Div5 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor5Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var18, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 101, 20 } }, &Var1[1], Func_Prem },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 166, 457, 101, 20 } }, &Var1[2], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 267, 457, 101, 20 } }, &Var1[3], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 368, 457, 101, 20 } }, &Var1[4], Func_Div3 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[4], NULL },
    { EXMTP_BUTTON_LPTR, { { 469, 457, 101, 20 } }, &Var1[5], Func_Div4 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor4Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var18, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 126, 20 } }, &Var1[1], Func_Prem },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 191, 457, 126, 20 } }, &Var1[2], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 317, 457, 126, 20 } }, &Var1[3], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 443, 457, 126, 20 } }, &Var1[4], Func_Div3 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor3Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var18, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 169, 20 } }, &Var1[1], Func_Prem },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 234, 457, 169, 20 } }, &Var1[2], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 403, 457, 169, 20 } }, &Var1[3], Func_Div2 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor2Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var18, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 253, 20 } }, &Var1[1], Func_Prem },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var18[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 318, 457, 253, 20 } }, &Var1[2], Func_Div1 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
short MN11Division;
short ViewSquadforMN11;
static short Scroll;
static short TheTeamsDisplayed[17];
static short NumTeamsDisplayed;

static MENU_ITEM Menu_Tab1[];

/*
================
Init_M_MN11

The table of a division, 17 teams at a time. Only the teams, the arrows and the sums of goals at home and away are filled in: nothing sets the other
columns any more.
================
*/
void Init_M_MN11(void)
{
    short i;
    short num_divs;
    short team;    // our name

    if (IsItNewMenu()) {
        Auto_SetUp_Menus(2);

        if (MenuCameFrom == MENU_M_MN14 || MenuCameFrom == MENU_M_MN14_2 || MenuCameFrom == MENU_M_MN25 || MenuCameFrom == 2 ||
                MenuCameFrom == MENU_M_MN7) {
            if (MN11Division != -1) {
                DivisionViewing = MN11Division;
            } else {
                DivisionViewing = GetRealLeagueDiv(PMW_FindHumanTeam());
            }
        } else {
            DivisionViewing = GetRealLeagueDiv(PMW_FindHumanTeam());
        }

        Scroll = 0;
        for (i = 0; i < 17; i++) {
            TheTeamsDisplayed[i] = -1;
        }

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown);
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    for (i = 0; i < 17; i++) {
        Var2[i] = -1;
        Var3[i] = -32768;
        Var4[i] = -32768;
        Var5[i] = -32768;
        Var6[i] = -32768;
        Var7[i] = -32768;
        Var8[i] = -32768;
        Var9[i] = -32768;
        Var10[i] = -32768;
        Var11[i] = -32768;
        Var12[i] = -32768;
        Var13[i] = -32768;
        Var14[i] = -32768;
        Var15[i] = -32768;
        Var16[i] = -32768;
        Var19[i] = 0;
    }

    num_divs = GetNumberOfDivs();
    for (i = 0; i < num_divs; i++) {
        if (Language == 2) {
            Var1[i + 1] = PMW_GetLeagueName(i);
        } else {
            Var1[i + 1] = PMW_GetShortLeagueName(i);
        }
    }
    Var1[0] = PMW_GetLeagueName(DivisionViewing);

    NumTeamsDisplayed = PMW_GetDivisionSize(DivisionViewing);
    if (NumTeamsDisplayed > 17) {
        NumTeamsDisplayed = 17;
    }
    MenuTableRows = NumTeamsDisplayed;

    for (i = 0; i < NumTeamsDisplayed && i < PMW_GetDivisionSize(DivisionViewing); i++) {
        team = PMW_GetTeamFromLeaguePos(DivisionViewing, i + Scroll);
        Var2[i] = PMW_GetTeamNo(PMW_GetTeamFromLeaguePos(DivisionViewing, i + Scroll));
        TheTeamsDisplayed[i] = PMW_GetTeamFromLeaguePos(DivisionViewing, i + Scroll);

        Var16[i] = (Var7[i] + Var12[i]) - (Var8[i] + Var13[i]);
        Var12[i] += Var7[i];
        Var13[i] += Var8[i];
        Var19[i] = LeagueMovement[team] + 66;

        if (PMW_GetClubControl(PMW_GetTeamFromLeaguePos(DivisionViewing, i + Scroll)) > 0) {
            Var17[i] = FCOL_Highlight;
        } else if (ViewSquadforMN11 == PMW_GetTeamFromLeaguePos(DivisionViewing, i + Scroll)) {
            if (MenuCameFrom == MENU_M_MN14 || MenuCameFrom == MENU_M_MN14_2 || MenuCameFrom == MENU_M_MN25) {
                Var17[i] = FCOL_Cyan;
            } else {
                Var17[i] = FCOL_White;
            }
        } else {
            Var17[i] = FCOL_White;
        }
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

    default:
        TablePtr1 = ButtonsFor2Divs;
        break;
    }

    for (i = 0; i < 32; i++) {
        Var18[i] = FCOL_White;
    }
    Var18[DivisionViewing] = FCOL_Highlight;
}

/*
================
Func_ScrollUp

Goes back to the beginning of the table
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (Scroll - 17 > 0) {
        if (PMW_GetDivisionSize(DivisionViewing) < 17) {
            Scroll += 17;
        } else {
            Scroll = 0;
        }
    } else {
        Scroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

Scrolls down by 17 teams, but not past the last one
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (Scroll + 17 < PMW_GetDivisionSize(DivisionViewing) - 17) {
        Scroll += 17;
    } else {
        if (PMW_GetDivisionSize(DivisionViewing) < 17) {
            Scroll = 0;
        } else {
            Scroll = PMW_GetDivisionSize(DivisionViewing) - 17;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_ViewSquad

Shows the squad of the team on this line
================
*/
static short Func_ViewSquad(HOTSPOT_ITEM *HS_Ptr)
{
    if (TheTeamsDisplayed[HS_Ptr->HS_TabRowNum] != -1) {
        ViewSquad = PMW_GetTeamFromLeaguePos(DivisionViewing, HS_Ptr->HS_TabRowNum + Scroll);
        MenuOption = 2;    // DoMainMenu() makes MENU_M_MN7 of it
        SquadMenu_CameFrom = MENU_M_MN11;
        return MENU_EXIT;
    }
    return MENU_NOEXIT;
}

/*
================
Func_Done

Back to the menu that the table was opened from, or to the main menu
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    if (ComeFromJob == TRUE) {
        MenuOption = MENU_W_MN1;
    } else if (MenuCameFrom != -1) {
        if (MN11Division < 0 || ViewSquadforMN11 < 0) {
            MenuOption = MENU_A_MN1;
            MN11Division = -1;
            ViewSquadforMN11 = -1;
        } else if (MenuCameFrom == 2 || MenuCameFrom == MENU_M_MN7 || MenuCameFrom == MENU_M_MN4 || MenuCameFrom == MENU_M_MN11) {
            MenuOption = MENU_A_MN1;
        } else {
            MenuOption = MenuCameFrom;
        }
    } else {
        MenuOption = MENU_A_MN1;
    }
    return MENU_EXIT;
}

/*
================
Func_ByeBye

Called when the menu ends: the next one starts with the division of the player's own team
================
*/
static void Func_ByeBye(void)
{
    MN11Division = -1;
    ViewSquadforMN11 = -1;
}

/*
================
Func_Prem

Shows the first division
================
*/
static short Func_Prem(HOTSPOT_ITEM *HS_Ptr)
{
    DivisionViewing = 0;
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div1

Shows the second division
================
*/
static short Func_Div1(HOTSPOT_ITEM *HS_Ptr)
{
    DivisionViewing = 1;
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div2

Shows the third division
================
*/
static short Func_Div2(HOTSPOT_ITEM *HS_Ptr)
{
    DivisionViewing = 2;
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div3

Shows the fourth division
================
*/
static short Func_Div3(HOTSPOT_ITEM *HS_Ptr)
{
    DivisionViewing = 3;
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div4

Shows the fifth division
================
*/
static short Func_Div4(HOTSPOT_ITEM *HS_Ptr)
{
    DivisionViewing = 4;
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div5

Shows the sixth division
================
*/
static short Func_Div5(HOTSPOT_ITEM *HS_Ptr)
{
    DivisionViewing = 5;
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
DrawShadedBackgroundBars

The bars behind the lines of the table; every second one is lighter
================
*/
static void DrawShadedBackgroundBars(short Startx, short Starty, short Width, short Height, short Tabrow)
{
    short shade;
    short bar_no;

    DoColour(2, 0);
    for (bar_no = 0; bar_no < NumTeamsDisplayed; bar_no++) {
        if ((bar_no & 1) == 0) {
            shade = 50;
        } else {
            shade = 25;
        }
        DoTransFill(Startx, Starty + bar_no * 20, Width, 20, shade);
    }
    DoBox(Startx, Starty, Width, NumTeamsDisplayed * 20);
}

/*
================
LinesStuff

The lines for promotion, relegation and the play-offs, the last one dashed
================
*/
static void LinesStuff(short x, short y, short w, short h, short tabrow)
{
    short i;
    short releline;
    short promoline;
    short playoffline;

    // BUG: nothing sets the three places any more
    DoColour(2, 0x4CB2);
    if (promoline == tabrow + Scroll && promoline != 0) {
        DoLine(x, y - 4, w, 0);
    }
    if (PMW_GetDivisionSize(DivisionViewing) - releline == tabrow + Scroll && releline != 0) {
        DoLine(x, y - 4, w, 0);
    }
    if (playoffline == tabrow + Scroll && playoffline != 0) {
        for (i = 0; i < w; i += 16) {
            DoLine(x + i, y - 4, 8, 0);
        }
    }
    DoColour(2, 0);
}

static MENU_ITEM Menu_Tab1[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var17, NULL },
    { M_SPECIAL, { { 32, 0, 576, 0 } }, LinesStuff, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_SPECIAL, { { 54, 0, 172, 20 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 54, 0, 172, 20 } }, (void *) -1, Func_ViewSquad },
    { M_NUMBER_SPTR, { { 42, 2, ALIGN_TOP, 2 } }, Var15, NULL },
    { M_ICON_SPTR, { { 234, 10, ALIGN_LEFT, 2 } }, Var19, NULL },
    { M_NUMBER_SPTR, { { 261, 0, ALIGN_TOP, 2 } }, Var3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Light_Pink, NULL },
    { M_NUMBER_SPTR, { { 294, 0, ALIGN_TOP, 2 } }, Var4, NULL },
    { M_NUMBER_SPTR, { { 327, 0, ALIGN_TOP, 2 } }, Var5, NULL },
    { M_NUMBER_SPTR, { { 360, 0, ALIGN_TOP, 2 } }, Var6, NULL },
    { M_NUMBER_SPTR, { { 393, 0, ALIGN_TOP, 2 } }, Var9, NULL },
    { M_NUMBER_SPTR, { { 426, 0, ALIGN_TOP, 2 } }, Var10, NULL },
    { M_NUMBER_SPTR, { { 459, 0, ALIGN_TOP, 2 } }, Var11, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Light_Green, NULL },
    { M_NUMBER_SPTR, { { 492, 0, ALIGN_TOP, 2 } }, Var12, NULL },
    { M_NUMBER_SPTR, { { 525, 0, ALIGN_TOP, 2 } }, Var13, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var17, NULL },
    { M_NUMBER_SPTR, { { 558, 0, ALIGN_TOP, 2 } }, Var16, NULL },
    { M_NUMBER_SPTR, { { 591, 0, ALIGN_TOP, 2 } }, Var14, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN11[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN11, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_SPECIAL, { { 32, 97, 576, 0 } }, DrawShadedBackgroundBars, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 320, 21, ALIGN_CENTRE, 2 } }, Var1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_IMM, { { 327, 66, ALIGN_TOP, 0 } }, (void *) 150, NULL },
    { M_TEXT_IMM, { { 426, 66, ALIGN_TOP, 0 } }, (void *) 151, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_IMM, { { 261, 81, ALIGN_TOP, 0 } }, (void *) 137, NULL },
    { M_TEXT_IMM, { { 294, 81, ALIGN_TOP, 0 } }, (void *) 138, NULL },
    { M_TEXT_IMM, { { 327, 81, ALIGN_TOP, 0 } }, (void *) 139, NULL },
    { M_TEXT_IMM, { { 360, 81, ALIGN_TOP, 0 } }, (void *) 140, NULL },
    { M_TEXT_IMM, { { 393, 81, ALIGN_TOP, 0 } }, (void *) 138, NULL },
    { M_TEXT_IMM, { { 426, 81, ALIGN_TOP, 0 } }, (void *) 139, NULL },
    { M_TEXT_IMM, { { 459, 81, ALIGN_TOP, 0 } }, (void *) 140, NULL },
    { M_TEXT_IMM, { { 492, 81, ALIGN_TOP, 0 } }, (void *) 141, NULL },
    { M_TEXT_IMM, { { 525, 81, ALIGN_TOP, 0 } }, (void *) 142, NULL },
    { M_TEXT_IMM, { { 558, 81, ALIGN_TOP, 0 } }, (void *) 144, NULL },
    { M_TEXT_IMM, { { 591, 81, ALIGN_TOP, 0 } }, (void *) 143, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_TABLE, { { 0, 99, 0, 20 } }, Menu_Tab1, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, Func_ByeBye, Func_NoExit }
};
