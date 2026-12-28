// p_pause.c -- the in-game pause menu, showing the score, match events and buttons to the other match screens

#include "common.h"

short Func_Perf(PM_HotspotInfoT *HSInfo);
short Func_PlayerStats(PM_HotspotInfoT *HSInfo);
short Func_Done(PM_HotspotInfoT *HSInfo);

static char String1[50];
static char String2[50];
static char String3[10][200];
static char String4[10][200];
static char String5[2][10];    // unused in the original as well
static char LatestScoreString[10][200];    // unused in the original as well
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
static short Scroll;    // unused in the original as well

/*
================
DrawTheGraphs

Draws four shaded comparison bars for possession, shots, shots on target and corners, split between the home and away sides
================
*/
void DrawTheGraphs(void)
{
    short x;
    short w;

    if (PossesionA + PossesionB > 0) {
        w = PossesionA * 200 / (PossesionA + PossesionB);
    } else {
        w = 100;
    }
    PM_DoShadedFill(220, 308, w, 14, HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB, HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 220 + w;
    if (PossesionA + PossesionB > 0) {
        w = PossesionB * 200 / (PossesionA + PossesionB);
    } else {
        w = 100;
    }
    PM_DoShadedFill(x, 308, w, 14, AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2, AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    if (ShotsA + ShotsB > 0) {
        w = ShotsA * 200 / (ShotsA + ShotsB);
    } else {
        w = 100;
    }
    PM_DoShadedFill(220, 338, w, 14, HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB, HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 220 + w;
    if (ShotsA + ShotsB > 0) {
        w = ShotsB * 200 / (ShotsA + ShotsB);
    } else {
        w = 100;
    }
    PM_DoShadedFill(x, 338, w, 14, AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2, AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    if (ShotsOnA + ShotsOnB > 0) {
        w = ShotsOnA * 200 / (ShotsOnA + ShotsOnB);
    } else {
        w = 100;
    }
    PM_DoShadedFill(220, 368, w, 14, HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB, HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 220 + w;
    if (ShotsOnA + ShotsOnB > 0) {
        w = ShotsOnB * 200 / (ShotsOnA + ShotsOnB);
    } else {
        w = 100;
    }
    PM_DoShadedFill(x, 368, w, 14, AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2, AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    if (CornersA + CornersB > 0) {
        w = CornersA * 200 / (CornersA + CornersB);
    } else {
        w = 100;
    }
    PM_DoShadedFill(220, 398, w, 14, HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB, HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 220 + w;
    if (CornersA + CornersB > 0) {
        w = CornersB * 200 / (CornersA + CornersB);
    } else {
        w = 100;
    }
    PM_DoShadedFill(x, 398, w, 14, AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2, AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);
}

PM_MenuItemT MenuP_Pause[] = {
    { PMI_BACKGROUND, PMD_IMM, PMA_STATIC, 0, 0, 0, 0, (void *) 8, NULL },
    { PMI_HOTSPOT, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 20, 74, 600, 340, (void *) -1, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 320, 24, 1, 1, &PCVar1[2], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 270, 80, 1, 1, PCVar1, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 300, 80, 1, 1, Var1, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 320, 80, 1, 1, (void *) 125, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 340, 80, 1, 1, &Var1[1], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 370, 80, 1, 1, &PCVar1[1], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 270, 120, 1, 1, PCVar2, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 270, 140, 1, 1, &PCVar2[1], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 270, 160, 1, 1, &PCVar2[2], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 270, 180, 1, 1, &PCVar2[3], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 270, 200, 1, 1, &PCVar2[4], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 270, 220, 1, 1, &PCVar2[5], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 270, 240, 1, 1, &PCVar2[6], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 270, 260, 1, 1, &PCVar2[7], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 270, 280, 1, 1, &PCVar2[8], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 270, 300, 1, 1, &PCVar2[9], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 270, 320, 1, 1, &PCVar2[10], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 370, 120, 1, 1, PCVar3, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 370, 140, 1, 1, &PCVar3[1], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 370, 160, 1, 1, &PCVar3[2], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 370, 180, 1, 1, &PCVar3[3], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 370, 200, 1, 1, &PCVar3[4], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 370, 220, 1, 1, &PCVar3[5], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 370, 240, 1, 1, &PCVar3[6], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 370, 260, 1, 1, &PCVar3[7], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 370, 280, 1, 1, &PCVar3[8], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 370, 300, 1, 1, &PCVar3[9], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 370, 320, 1, 1, &PCVar3[10], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_SOLID, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[18], NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 20, 420, 200, 20, &Var1[49], Func_HomeTactics },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[19], NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 220, 420, 200, 20, (void *) 1836, Func_GameAction },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[20], NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 420, 420, 200, 20, &Var1[48], Func_AwayTactics },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 20, 440, 200, 20, (void *) 1205, Func_PlayerStats },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[21], NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 220, 440, 200, 20, (void *) 2509, Func_Overview },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[22], NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 420, 440, 200, 20, (void *) 1490, Func_Perf },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[23], NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 20, 460, 600, 20, (void *) 75, Func_Done },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, Var2, NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var2[3], NULL },
    { PMI_FLAGS, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_END, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL }
};

/*
================
Func_HomeTactics

Opens the tactics screen for the home side if the line-up is complete
================
*/
short Func_HomeTactics(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }
    if (!CheckForFullTeam()) {
        return PMR_REDRAW;
    }

    FootballTeam = 0;
    Football_MenuOption = 1;
    return PMR_EXIT;
}

/*
================
Func_AwayTactics

Opens the tactics screen for the away side if the line-up is complete
================
*/
short Func_AwayTactics(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }
    if (!CheckForFullTeam()) {
        return PMR_REDRAW;
    }

    FootballTeam = 1;
    Football_MenuOption = 1;
    return PMR_EXIT;
}

/*
================
Func_Perf

Opens the player performance screen if the line-up is complete
================
*/
short Func_Perf(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }
    if (!CheckForFullTeam()) {
        return PMR_REDRAW;
    }

    Football_MenuOption = 2;
    return PMR_EXIT;
}

/*
================
Func_PlayerStats

Opens the player ability statistics screen
================
*/
short Func_PlayerStats(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Football_MenuOption = 4;
    return PMR_EXIT;
}

/*
================
Func_Overview

Reopens the match overview screen if the line-up is complete
================
*/
short Func_Overview(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }
    if (!CheckForFullTeam()) {
        return PMR_REDRAW;
    }

    Football_MenuOption = 3;
    return PMR_EXIT;
}

/*
================
Func_GameAction

Opens the match action screen if the line-up is complete
================
*/
short Func_GameAction(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }
    if (!CheckForFullTeam()) {
        return PMR_REDRAW;
    }

    Football_MenuOption = 5;
    return PMR_EXIT;
}

/*
================
Func_Done

Leaves the pause menu and returns to the match if the line-up is complete
================
*/
short Func_Done(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }
    if (!CheckForFullTeam()) {
        return PMR_REDRAW;
    }

    Football_MenuOption = -1;
    return PMR_EXIT;
}
