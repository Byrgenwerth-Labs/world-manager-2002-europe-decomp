// m_mn18.c -- the summary of the last match: score, scorers, red cards, comparison bars and man of the match

#include "common.h"

static short Func_PitchAct(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Draw_BackDrop(short x, short y, short w, short h, short tabrows);
static short Draw_Graphs(short x, short y, short w, short h, short tabrows);
static short Func_TimeLine(HOTSPOT_ITEM *HS_Ptr);
static short Func_Distb(HOTSPOT_ITEM *HS_Ptr);
static short Func_Perf(HOTSPOT_ITEM *HS_Ptr);

static char String1[10][200];
static char String2[10][200];
static char String3[2][200];
static char String4[2][10];
static TeamReturnT *team_info;
static TeamReturnT *team_info2;
static EnterGameInfoT *GameInfo;
static ExitGameInfoT *ExitInfo;
static short PossesionA;
static short PossesionB;
static short ShotsA;
static short ShotsB;
static short ShotsOnA;
static short ShotsOnB;
static short CornersA;
static short CornersB;
static short HomeR;
static short HomeG;
static short HomeB;
static short HomeR2;
static short HomeG2;
static short HomeB2;
static short AwayR;
static short AwayG;
static short AwayB;
static short AwayR2;
static short AwayG2;
static short AwayB2;
GoalDisplayT GoalDisplay[2][30];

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
Draw_BackDrop

Draws the two dark framed boxes behind the match summary and the man of the match
================
*/
static short Draw_BackDrop(short x, short y, short w, short h, short tabrows)
{
    DoColour(2, 0x191919);
    DoTransFill(36, 72, 568, 290, 50);
    DoTransFill(36, 372, 568, 60, 50);

    DoBox(36, 72, 568, 290);
    DoBox(36, 372, 568, 60);
}

/*
================
Draw_Graphs

Draws the four bars that compare possession, shots, shots on target and corners in the two teams' shirt colours
================
*/
static short Draw_Graphs(short x, short y, short w, short h, short tabrows)
{
    if (PossesionA + PossesionB > 0) {
        w = (PossesionA * 200) / (PossesionA + PossesionB);
    } else {
        w = 100;
    }

    DoShadedFill(220, 256, w, 14,
            HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB,
            HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 220 + w;
    if (PossesionA + PossesionB > 0) {
        w = (PossesionB * 200) / (PossesionA + PossesionB);
    } else {
        w = 100;
    }
    DoShadedFill(x, 256, w, 14,
            AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2,
            AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    if (ShotsA + ShotsB > 0) {
        w = (ShotsA * 200) / (ShotsA + ShotsB);
    } else {
        w = 100;
    }

    DoShadedFill(220, 286, w, 14,
            HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB,
            HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 220 + w;
    if (ShotsA + ShotsB > 0) {
        w = (ShotsB * 200) / (ShotsA + ShotsB);
    } else {
        w = 100;
    }
    DoShadedFill(x, 286, w, 14,
            AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2,
            AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    if (ShotsOnA + ShotsOnB > 0) {
        w = (ShotsOnA * 200) / (ShotsOnA + ShotsOnB);
    } else {
        w = 100;
    }

    DoShadedFill(220, 316, w, 14,
            HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB,
            HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 220 + w;
    if (ShotsOnA + ShotsOnB > 0) {
        w = (ShotsOnB * 200) / (ShotsOnA + ShotsOnB);
    } else {
        w = 100;
    }
    DoShadedFill(x, 316, w, 14,
            AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2,
            AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    if (CornersA + CornersB > 0) {
        w = (CornersA * 200) / (CornersA + CornersB);
    } else {
        w = 100;
    }

    DoShadedFill(220, 346, w, 14,
            HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB,
            HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 220 + w;
    if (CornersA + CornersB > 0) {
        w = (CornersB * 200) / (CornersA + CornersB);
    } else {
        w = 100;
    }
    DoShadedFill(x, 346, w, 14,
            AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2,
            AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);
}

/*
================
Func_TimeLine

On to Menu_M_MN2, which PlayDay() shows for the 2 in ShowGraphs
================
*/
static short Func_TimeLine(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 2;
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

Shows this screen again: PlayDay() takes it for the 3 in ShowGraphs. No button calls it.
================
*/
static short Func_PitchAct(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 3;
    return MENU_EXIT;
}

static DROP_MENU_ITEM DisplayListBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1835, Func_TimeLine, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1683, Func_Distb, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 243, Func_Perf, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM Menu_Tab1[] = {
    { M_TEXT_PTR_CPTR, { { 270, 0, ALIGN_TOPRIGHT, 4 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 370, 0, ALIGN_TOPLEFT, 4 } }, PCVar2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN18[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN18, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, Var1, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { EXMTP_BUTTON_IMM, { { 218, 254, 204, 18 } }, (void *) -1, NULL },
    { EXMTP_BUTTON_IMM, { { 218, 284, 204, 18 } }, (void *) -1, NULL },
    { EXMTP_BUTTON_IMM, { { 218, 314, 204, 18 } }, (void *) -1, NULL },
    { EXMTP_BUTTON_IMM, { { 218, 344, 204, 18 } }, (void *) -1, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_BackDrop, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_Graphs, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 270, 84, ALIGN_TOPRIGHT, 0 } }, PCVar4, NULL },
    { M_NUMBER_SPTR, { { 300, 84, ALIGN_TOPRIGHT, 0 } }, &Var1[3], NULL },
    { M_TEXT_IMM, { { 320, 84, ALIGN_TOP, 0 } }, (void *) 125, NULL },
    { M_NUMBER_SPTR, { { 340, 84, ALIGN_TOPLEFT, 0 } }, &Var1[4], NULL },
    { M_TEXT_PTR_CPTR, { { 370, 84, ALIGN_TOPLEFT, 0 } }, &PCVar4[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TABLE, { { 0, 120, 0, 20 } }, Menu_Tab1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TEXT_IMM, { { 320, 240, ALIGN_TOP, 0 } }, (void *) 970, NULL },
    { M_TEXT_IMM, { { 320, 270, ALIGN_TOP, 0 } }, (void *) 1432, NULL },
    { M_TEXT_IMM, { { 320, 300, ALIGN_TOP, 0 } }, (void *) 1433, NULL },
    { M_TEXT_IMM, { { 320, 330, ALIGN_TOP, 0 } }, (void *) 444, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_PTR_CPTR, { { 215, 263, ALIGN_RIGHT, 0 } }, &PCVar3[2], NULL },
    { M_TEXT_PTR_CPTR, { { 425, 263, ALIGN_LEFT, 0 } }, &PCVar3[3], NULL },
    { M_NUMBER_SPTR, { { 215, 293, ALIGN_RIGHT, 0 } }, Var2, NULL },
    { M_NUMBER_SPTR, { { 425, 293, ALIGN_LEFT, 0 } }, &Var2[1], NULL },
    { M_NUMBER_SPTR, { { 215, 323, ALIGN_RIGHT, 0 } }, &Var2[2], NULL },
    { M_NUMBER_SPTR, { { 425, 323, ALIGN_LEFT, 0 } }, &Var2[3], NULL },
    { M_NUMBER_SPTR, { { 215, 353, ALIGN_RIGHT, 0 } }, &Var2[4], NULL },
    { M_NUMBER_SPTR, { { 425, 353, ALIGN_LEFT, 0 } }, &Var2[5], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 54, 387, ALIGN_TOPLEFT, 0 } }, PCVar3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 623, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, DisplayListBar, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 462, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
