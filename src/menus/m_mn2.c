// m_mn2.c -- the time line of the last match, with the possession, the shots and the passes of one team

#include "common.h"

static void Draw3DBar_MN2(short x, short y, short w, short h, short r, short g, short b, short r2, short g2, short b2);
static void Draw_TheAxisBackDrop(short x, short y, short w, short h, short tabrows);
static void Draw_TheAxis(short x, short y, short w, short h, short tabrows);
static void Draw_Possesion(short x, short y, short w, short h, short tabrows);
static void Draw_Shots(short x, short y, short w, short h, short tabrows);
static void Draw_Pass(short x, short y, short w, short h, short tabrows);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_Distb(HOTSPOT_ITEM *HS_Ptr);
static short Func_Perf(HOTSPOT_ITEM *HS_Ptr);
static short Func_PitchAct(HOTSPOT_ITEM *HS_Ptr);
static short Func_TimeLine(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pass(HOTSPOT_ITEM *HS_Ptr);
static short Func_Shoot(HOTSPOT_ITEM *HS_Ptr);
static short Func_TeamChange(HOTSPOT_ITEM *HS_Ptr);
static void ShadeTitleName(short x, short y, short w, short h, short tabrow);
static short Func_TickPopup(DROP_MENU_HEADER *DMHPtr);

static short GRAPH_MIN_SPACING;
static char String[2][200];
static char String1[5][200];
static short PassingFlag;
static short TimeLineFlag;
static short ShootingFlag;
static short Team;
static EnterGameInfoT *GameInfo;
static ExitGameInfoT *ExitInfo;
static TeamReturnT *team_info;
static short Shots[12];
static short Pass[12];
static short Possesion[120];
static short MinutesPlayed;
static short MaxHeightOfBars;

static DROP_MENU_ITEM DisplayListBar[];
static DROP_MENU_ITEM ViewBar[];

/*
================
Init_M_MN2

The time line of the last match for one of the two teams: its possession in each minute as a line, and its shots and passes in each ten minutes as
bars. TimeLine[] has the home team's possession from 0 to 100, and -1 behind the last minute.
================
*/
void Init_M_MN2(void)
{
    short i;
    short diff;

    GameInfo = GetEnterInfo();
    ExitInfo = GetExitInfo();

    if (IsItNewMenu()) {
        if (GameInfo->TeamInfo[0].HumanManaged != OFF) {
            Team = 0;
        } else {
            Team = 1;
        }

        PassingFlag = 0;
        TimeLineFlag = 0;
        ShootingFlag = 0;
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    team_info = &ExitInfo->TeamReturn[Team];
    PCVar1[2] = GameInfo->TeamInfo[Team].Name;

    MaxHeightOfBars = 10;
    for (i = 0; i < 12; i++) {
        Pass[i] = team_info->PassMinutes[i];
        Shots[i] = team_info->ShotMinutes[i];
        if (Pass[i] > 10) {
            MaxHeightOfBars = 5;
        }
    }

    for (i = 0; i < 120; i++) {
        if (Team == 0) {
            if (ExitInfo->TimeLine[i] != -1 || i <= 84) {
                if (i != 0) {
                    diff = Possesion[i - 1] - ExitInfo->TimeLine[i];
                    if (diff < 0) {
                        Possesion[i] = Possesion[i - 1] + -diff / 5;
                    } else {
                        Possesion[i] = Possesion[i - 1] - diff / 5;
                    }
                } else {
                    Possesion[i] = ExitInfo->TimeLine[i];
                }
            } else {
                break;
            }
        } else {
            if (ExitInfo->TimeLine[i] != -1 || i <= 84) {
                if (i != 0) {
                    diff = Possesion[i - 1] - abs(ExitInfo->TimeLine[i] - 100);
                    if (diff < 0) {
                        Possesion[i] = Possesion[i - 1] + -diff / 5;
                    } else {
                        Possesion[i] = Possesion[i - 1] - diff / 5;
                    }
                } else {
                    Possesion[i] = abs(ExitInfo->TimeLine[i] - 100);
                }
            } else {
                break;
            }
        }
    }

    MinutesPlayed = i + 1;    // BUG: 121 after 120 minutes, and Draw_Possesion() then reads behind the end of Possesion[]

    if (MinutesPlayed > 90) {
        GRAPH_MIN_SPACING = 3;
    } else {
        GRAPH_MIN_SPACING = 5;
    }

    SetLastHumanMatchSlotNo();

    if (GameInfo->PlayOptions.AwayGoalsRule != OFF) {
        sprintf(String[0], "%s (%d) %d - %d (%d) %s", GameInfo->TeamInfo[0].Name,
                GameInfo->TeamInfo[0].OldGoals + FixtureInfo[LastHumanMatchSlotNo].HomeScore, FixtureInfo[LastHumanMatchSlotNo].HomeScore,
                GameInfo->TeamInfo[1].OldGoals + FixtureInfo[LastHumanMatchSlotNo].AwayScore, FixtureInfo[LastHumanMatchSlotNo].AwayScore,
                GameInfo->TeamInfo[1].Name);
    } else {
        sprintf(String[0], "%s %d - %d %s", GameInfo->TeamInfo[0].Name, FixtureInfo[LastHumanMatchSlotNo].HomeScore,
                FixtureInfo[LastHumanMatchSlotNo].AwayScore, GameInfo->TeamInfo[1].Name);
    }
    PCVar1[0] = String[0];

    if (Team == 0) {
        sprintf(String[1], "%s %s", GetTextAddr(1401), GameInfo->TeamInfo[1].Name);
    } else {
        sprintf(String[1], "%s %s", GetTextAddr(1401), GameInfo->TeamInfo[0].Name);
    }
    PCVar1[1] = String[1];
}

/*
================
Draw3DBar_MN2

A standing bar that looks solid, with the edge of its front and lid. The last bar of the time that was played gets no side, so that it doesn't reach
over the axis.
================
*/
static void Draw3DBar_MN2(short x, short y, short w, short h, short r, short g, short b, short r2, short g2, short b2)
{
    short LastBar;

    if (x + w < GRAPH_MIN_SPACING * MinutesPlayed + 100) {
        LastBar = FALSE;
    } else {
        LastBar = TRUE;
    }

    DoShadedPoly(x, y, x + w, y, x, y + h, x + w, y + h, r, g, b, r, g, b, r2, g2, b2, r2, g2, b2);

    if (!LastBar) {
        DoShadedPoly(x + 10, y - 10, x + w + 10, y - 10, x, y, x + w, y, r2, g2, b2, r2, g2, b2, r, g, b, r, g, b);
        DoShadedPoly(x + w, y, x + w + 10, y - 10, x + w, y + h, x + w + 10, y - 10 + h, r, g, b, r2, g2, b2, r2, g2, b2, r2, g2, b2);
    } else {
        DoShadedPoly(x + 10, y - 10, x + w, y - 10, x, y, x + w, y, r2, g2, b2, r2, g2, b2, r, g, b, r, g, b);
    }

    DoColour(2, 0);
    DoBox(x, y, w, h);

    if (!LastBar) {
        DoLine(x + 10, y - 10, -10, 10);
        DoLine(x + 10, y - 10, w, 0);
        DoLine(x + w + 10, y - 10, -10, 10);
        DoLine(x + w + 10, y - 10, 0, h);
    } else {
        DoLine(x + 10, y - 10, -10, 10);
        DoLine(x + 10, y - 10, w - 10, 0);
    }
}

/*
================
Draw_TheAxisBackDrop

The dark ground of the diagram, with a line for each of the ten steps
================
*/
static void Draw_TheAxisBackDrop(short x, short y, short w, short h, short tabrows)
{
    short i;

    DoColour(2, 0x4C4C4C);
    DoTransFill(102, 319, GRAPH_MIN_SPACING * MinutesPlayed, -200, 50);

    DoColour(2, 0x191919);
    for (i = 1; i < 11; i++) {
        DoLine(100, 320 - i * 20, GRAPH_MIN_SPACING * MinutesPlayed, 0);
    }
}

/*
================
Draw_TheAxis

The axes with their marks and numbers: the minutes below, the possession from 10 to 100 on the left, the shots and passes on the right
================
*/
static void Draw_TheAxis(short x, short y, short w, short h, short tabrows)
{
    short i;

    DoColour(2, 0xCCCCCC);
    DoLine(100, 320, GRAPH_MIN_SPACING * MinutesPlayed, 0);
    DoLine(100, 320, 0, -200);
    DoLine(GRAPH_MIN_SPACING * MinutesPlayed + 100, 320, 0, -200);
    for (i = 1; i < MinutesPlayed / 10 + 1; i++) {
        DoLine(i * (GRAPH_MIN_SPACING * 10) + 100, 320, 0, 4);
    }
    for (i = 1; i < 11; i++) {
        DoLine(100, 320 - i * 20, -4, 0);
    }
    for (i = 1; i < 11; i++) {
        DoLine(GRAPH_MIN_SPACING * MinutesPlayed + 100, 320 - i * 20, 4, 0);
    }
    for (i = 1; i < MinutesPlayed / 10 + 1; i++) {
        DoNumber(i * (GRAPH_MIN_SPACING * 10) + 100, 326, i * 10, ALIGN_TOP);
    }
    for (i = 1; i < 11; i++) {
        DoNumber(94, 320 - i * 20, i * 10, ALIGN_RIGHT);
    }
    for (i = 1; i < 11; i++) {
        if (MaxHeightOfBars == 10) {
            DoNumber(GRAPH_MIN_SPACING * MinutesPlayed + 106, 320 - i * 20, i, ALIGN_LEFT);
        } else {
            DoNumber(GRAPH_MIN_SPACING * MinutesPlayed + 106, 320 - i * 20, i * 2, ALIGN_LEFT);
        }
    }
}

/*
================
Draw_Possesion

The line of the possession, two pixels wide, and its explanation below the diagram
================
*/
static void Draw_Possesion(short x, short y, short w, short h, short tabrows)
{
    short i;
    short y2;    // our name

    if (TimeLineFlag == 0) {
        for (i = 1; i < MinutesPlayed; i++) {
            x = (i - 1) * GRAPH_MIN_SPACING + 100;
            y = 320 - Possesion[i - 1] * 2;
            w = GRAPH_MIN_SPACING;
            y2 = 320 - Possesion[i] * 2;
            h = y2 - y;
            DoColour(2, 0xCC0000);
            DoLine(x, y, w, h);
            DoColour(2, 0xCC6666);
            DoLine(x + 2, y, w, h);
        }

        DoLine(80, 366, 15, 0);
        DoText(100, 366, 970, ALIGN_LEFT);
    }
}

/*
================
Draw_Shots

The red bars of the shots, one for ten minutes, and their explanation below the diagram
================
*/
static void Draw_Shots(short x, short y, short w, short h, short tabrows)
{
    short i;

    if (ShootingFlag == 0) {
        for (i = 0; i < MinutesPlayed / 10; i++) {
            x = GRAPH_MIN_SPACING * 10 * i + 100;
            y = 320 - Shots[i] * (MaxHeightOfBars * 2);
            w = GRAPH_MIN_SPACING * 10;
            h = 320 - y;
            Draw3DBar_MN2(x, y, w, h, 204, 0, 0, 104, 0, 0);
        }

        DoColour(2, 0x0000CC);
        DoLine(80, 382, 15, 0);
        DoText(100, 382, 1432, ALIGN_LEFT);
    }
}

/*
================
Draw_Pass

The ochre bars of the passes, one for ten minutes, a little to the right of those of the shots, and their explanation below the diagram
================
*/
static void Draw_Pass(short x, short y, short w, short h, short tabrows)
{
    short i;
    short g2;
    short b2;

    if (PassingFlag == 0) {
        g2 = 55;
        b2 = 45;

        for (i = 0; i < 9; i++) {
            x = GRAPH_MIN_SPACING * 10 * i + 100;
            y = 320 - Pass[i] * (MaxHeightOfBars * 2);
            w = GRAPH_MIN_SPACING * 10;
            h = 320 - y;
            if (i < 8) {
                Draw3DBar_MN2(x + 10, y, w, h, 183, 155, 45, 83, g2, b2);
            } else {
                Draw3DBar_MN2(x + 10, y, w - 10, h, 183, 155, 45, 83, g2, b2);
            }
        }

        DoColour(2, 0x2D9BB7);
        DoLine(80, 398, 15, 0);
        DoText(100, 398, 1592, ALIGN_LEFT);
    }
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
    statflag.Exit = TRUE;
    if (!statflag.CameStraightFromMatch) {
        MenuOption = MENU_A_MN1;
        statflag.DejaVu = FALSE;
    }
    return MENU_EXIT;
}

/*
================
Func_Distb

On to Menu_M_MN31, which PlayDay() shows for the 0 in ShowGraphs
================
*/
static short Func_Distb(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 0;
    return MENU_EXIT;
}

/*
================
Func_Perf

On to Menu_M_MN8, which PlayDay() shows for the 1 in ShowGraphs
================
*/
static short Func_Perf(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 1;
    return MENU_EXIT;
}

/*
================
Func_PitchAct

On to Menu_M_MN18, which PlayDay() shows for the 3 in ShowGraphs
================
*/
static short Func_PitchAct(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 3;
    return MENU_EXIT;
}

/*
================
Func_TimeLine

Hides the line of the possession or shows it again. 1 stands for hidden, here and in the next two.
================
*/
static short Func_TimeLine(HOTSPOT_ITEM *HS_Ptr)
{
    if (TimeLineFlag == 0) {
        TimeLineFlag = 1;
    } else {
        TimeLineFlag = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_Pass

Hides the bars of the passes or shows them again
================
*/
static short Func_Pass(HOTSPOT_ITEM *HS_Ptr)
{
    if (PassingFlag == 0) {
        PassingFlag = 1;
    } else {
        PassingFlag = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_Shoot

Hides the bars of the shots or shows them again
================
*/
static short Func_Shoot(HOTSPOT_ITEM *HS_Ptr)
{
    if (ShootingFlag == 0) {
        ShootingFlag = 1;
    } else {
        ShootingFlag = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_TeamChange

Goes over to the other team
================
*/
static short Func_TeamChange(HOTSPOT_ITEM *HS_Ptr)
{
    if (Team == 0) {
        Team = 1;
    } else {
        Team = 0;
    }
    return MENU_REDRAW;
}

/*
================
ShadeTitleName

The dark box behind the team's name
================
*/
static void ShadeTitleName(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
    DoBox(x, y, w, h);
}

/*
================
Func_TickPopup

Marks in the menu below the diagram which of its three parts are shown
================
*/
static short Func_TickPopup(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *menu_ptr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    short i = 0;    // our name

    do {
        if (menu_ptr[i].Type == DDMI_ITEM_IMM || menu_ptr[i].Type == DDMI_ITEM_PTRCPTR) {
            menu_ptr[i].Status = DDMI_ACTIVE;
        }
        i++;
    } while (menu_ptr[i].Type != DDMI_END);

    if (TimeLineFlag == 0) {
        menu_ptr[2].Status |= DDMI_TICKED;
    }
    if (PassingFlag == 0) {
        menu_ptr[3].Status |= DDMI_TICKED;
    }
    if (ShootingFlag == 0) {
        menu_ptr[4].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

static DROP_MENU_ITEM DisplayListBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 917, Func_PitchAct, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1683, Func_Distb, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 243, Func_Perf, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM ViewBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_TickPopup },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar1[1], Func_TeamChange, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 970, Func_TimeLine, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 44, Func_Pass, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 45, Func_Shoot, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

MENU_ITEM Menu_M_MN2[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN2, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, PCVar1, NULL },
    { M_SPECIAL, { { 34, 68, 572, 28 } }, ShadeTitleName, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 68, ALIGN_TOP, 0 } }, &PCVar1[2], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_TheAxisBackDrop, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_Pass, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_Shots, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_Possesion, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_TheAxis, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) 898, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, ViewBar, NULL },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) 623, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, DisplayListBar, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 462, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
