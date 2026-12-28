// s_mn2.c -- the pause-menu page that compares a team's players by match performance

#include "common.h"

extern short Func_Perf(PM_HotspotInfoT *HSInfo);
extern short Func_PlayerStats(PM_HotspotInfoT *HSInfo);
extern short Func_Done(PM_HotspotInfoT *HSInfo);
static short GetPerfForPlayer(short Player, short StatViewing);
static short Func_ChangeTeamViewing(PM_HotspotInfoT *HSInfo);
static short Func_ChangeStatViewingLeft(PM_HotspotInfoT *HSInfo);
static short Func_ChangeStatViewingRight(PM_HotspotInfoT *HSInfo);
static void DrawStatGraphs(void);
static void DrawOvlGraphs(void);
static void DrawShadedLines(void);

GetColourT S_MN2GetColour[3] = {
    { 97, 32, 32, 191, 64, 64 },
    { 130, 81, 0, 190, 147, 64 },
    { 130, 130, 0, 191, 191, 64 }
};
static EnterGameInfoT *GameInfo;
static ExitGameInfoT *ExitInfo;    // nothing reads it
static Football_PlayerMatchRecordT Record;    // unused in the original as well
static char String1[200];
static char String2[50];
static char String3[50];
static char String4[50];
static short TeamViewing;
static short StatViewing;

/*
================
GetStatHeading

The text number of the heading for a performance column, 0 to 3
================
*/
short GetStatHeading(short Stat)
{
    switch (Stat) {
    case 0:
        return 1625;
    case 1:
        return 1628;
    case 2:
        return 1629;
    case 3:
        return 590;
    }
    return 1625;
}

/*
================
Func_ChangeTeamViewing

Switches the page between the two teams
================
*/
static short Func_ChangeTeamViewing(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    TeamViewing ^= 1;
    return PMR_REDRAW;
}

/*
================
Func_ChangeStatViewingLeft

Scrolls the two performance columns one step to the left
================
*/
static short Func_ChangeStatViewingLeft(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    StatViewing--;
    if (StatViewing < 0) {
        StatViewing = 0;
    }
    return PMR_REDRAW;
}

/*
================
Func_ChangeStatViewingRight

Scrolls the two performance columns one step to the right
================
*/
static short Func_ChangeStatViewingRight(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    StatViewing++;
    if (StatViewing > 2) {
        StatViewing = 2;
    }
    return PMR_REDRAW;
}

/*
================
GetPerfForPlayer

A player's match rating from 0 to 99 for column StatViewing of the team being viewed. Column 0 rates defending, columns 1 and 2 rate attacking
by the same formula, and column 3 is the player's overall match performance.
================
*/
static short GetPerfForPlayer(short Player, short StatViewing)
{
    Football_PlayerMatchRecordT Record;
    short points;
    short PercentTime;

    GetExitInfo();
    Football_GetPlayerMatchRecord(&Record, TeamViewing, Player);

    switch (StatViewing) {
    case 0:
        points = 0;
        points += Record.ChallengesMade + Record.TacklesWon + Record.DefensiveHeadersWon + Record.Clearances + Record.Interceptions;
        points -= (Record.ChallengesMade - Record.TacklesWon) * 4;
        points += Record.TacklesWon * 15;
        points += Record.DefensiveHeadersWon * 8;
        points += Record.Clearances * 6;
        points += Record.Interceptions * 8;
        points -= (Record.GeneralFouls + Record.MinorFouls + Record.DirtyFouls + Record.CynicalFouls) * 4;
        break;
    case 1:
        points = 0;
        points += Record.ShotsOnTarget + Record.AttackingHeadersWon + Record.RunsMade + Record.Goals;
        points -= Record.ShotsOffTarget * 5;
        points -= Record.Offsides * 5;
        points += Record.Goals * 20;
        points += Record.ShotsOnTarget * 10;
        points += Record.AttackingHeadersWon * 10;
        points -= (Record.ShotsOffTarget + Record.Offsides) * 4;
        break;
    case 2:
        points = 0;
        points += Record.ShotsOnTarget + Record.AttackingHeadersWon + Record.RunsMade + Record.Goals;
        points -= Record.ShotsOffTarget * 5;
        points -= Record.Offsides * 5;
        points += Record.Goals * 20;
        points += Record.ShotsOnTarget * 10;
        points += Record.AttackingHeadersWon * 10;
        points -= (Record.ShotsOffTarget + Record.Offsides) * 4;
        break;
    case 3:
        return Record.Performance;
    }

    if (points > 99) {
        points = 99;
    }
    if (points < 0) {
        points = 0;
    }

    PercentTime = (Record.TimeOff - Record.TimeOn) * 100 / 90;
    if (points > 0) {
        points = points * 100 / PercentTime;
    } else {
        points = 0;
    }

    if (points > 99) {
        points = 99;
    }
    if (points < 0) {
        points = 0;
    }
    return points;
}

/*
================
DrawStatGraphs

Draws the left column of performance bars for the team being viewed, coloured from red to yellow by rating
================
*/
static void DrawStatGraphs(void)
{
    short i;
    short Rating;
    short Temp;
    short Width;    // our name

    for (i = 0; i < GameInfo->PlayOptions.NumAvailableSubs + 11; i++) {
        PM_DoShadedFill(230, 103 + i * 18, 156, 16, 73, 73, 73, 128, 128, 128, 73, 73, 73, 73, 73, 73);

        Rating = Football_GetPlayerInPosition(TeamViewing, i);
        Rating = GetPerfForPlayer(Rating, StatViewing);

        if (Rating < 45) {
            Temp = 0;
        } else if (Rating <= 79) {
            Temp = 1;
        } else {
            Temp = 2;
        }

        Width = Rating * 152 / 100;
        PM_DoShadedFill(232, 105 + i * 18, Width, 12,
                S_MN2GetColour[Temp].R, S_MN2GetColour[Temp].G, S_MN2GetColour[Temp].B,
                S_MN2GetColour[Temp].R2, S_MN2GetColour[Temp].G2, S_MN2GetColour[Temp].B2,
                S_MN2GetColour[Temp].R, S_MN2GetColour[Temp].G, S_MN2GetColour[Temp].B,
                S_MN2GetColour[Temp].R2, S_MN2GetColour[Temp].G2, S_MN2GetColour[Temp].B2);
        PM_DoBox(232, 105 + i * 18, Width, 12, 2);
    }
}

/*
================
DrawOvlGraphs

Draws the right column of performance bars for the team being viewed, for the next category after the left column
================
*/
static void DrawOvlGraphs(void)
{
    short i;
    short Rating;
    short Temp;
    short Width;    // our name

    for (i = 0; i < GameInfo->PlayOptions.NumAvailableSubs + 11; i++) {
        PM_DoShadedFill(424, 103 + i * 18, 156, 16, 73, 73, 73, 128, 128, 128, 73, 73, 73, 73, 73, 73);

        Rating = Football_GetPlayerInPosition(TeamViewing, i);
        Rating = GetPerfForPlayer(Rating, StatViewing + 1);

        if (Rating < 45) {
            Temp = 0;
        } else if (Rating <= 79) {
            Temp = 1;
        } else {
            Temp = 2;
        }

        Width = Rating * 152 / 100;
        PM_DoShadedFill(426, 105 + i * 18, Width, 12,
                S_MN2GetColour[Temp].R, S_MN2GetColour[Temp].G, S_MN2GetColour[Temp].B,
                S_MN2GetColour[Temp].R2, S_MN2GetColour[Temp].G2, S_MN2GetColour[Temp].B2,
                S_MN2GetColour[Temp].R, S_MN2GetColour[Temp].G, S_MN2GetColour[Temp].B,
                S_MN2GetColour[Temp].R2, S_MN2GetColour[Temp].G2, S_MN2GetColour[Temp].B2);
        PM_DoBox(426, 105 + i * 18, Width, 12, 2);
    }
}

/*
================
DrawShadedLines

Draws the alternating dark and light panels behind the players' left/centre/right column
================
*/
static void DrawShadedLines(void)
{
    short i;
    short style;

    style = PM_BTN_BLACK50PANEL;
    GameInfo = GetEnterInfo();

    for (i = 0; i < GameInfo->PlayOptions.NumAvailableSubs + 11; i++) {
        PM_DrawButton(174, 102 + i * 18, 50, 18, style);
        if (style == PM_BTN_BLACK50PANEL) {
            style = PM_BTN_TRANSPARENT;
        } else {
            style = PM_BTN_BLACK50PANEL;
        }
    }
}

PM_MenuItemT MenuS_MN2[] = {
    { PMI_BACKGROUND, PMD_IMM, PMA_STATIC, 0, 0, 0, 0, (void *) 8, NULL },
    { PMI_HOTSPOT, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 320, 18, 1, 1, PCVar1, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 22, 70, 200, 30, &PCVar1[1], NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_SPECIAL, PMD_FUNCTION, PMA_DRAW, 0, 0, 0, 0, DrawShadedLines, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 0, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, Var7, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 102, 150, 18, Var2, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 111, 1, 1, Var6, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 111, 1, 1, PCVar2, NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 107, 1, 1, Var8, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[1], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 120, 150, 18, &Var2[1], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 129, 1, 1, &Var6[1], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 129, 1, 1, &PCVar2[1], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 125, 1, 1, &Var8[1], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 2, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[2], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 138, 150, 18, &Var2[2], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 147, 1, 1, &Var6[2], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 147, 1, 1, &PCVar2[2], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 143, 1, 1, &Var8[2], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 3, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[3], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 156, 150, 18, &Var2[3], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 165, 1, 1, &Var6[3], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 165, 1, 1, &PCVar2[3], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 161, 1, 1, &Var8[3], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 4, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[4], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 174, 150, 18, &Var2[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 183, 1, 1, &Var6[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 183, 1, 1, &PCVar2[4], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 179, 1, 1, &Var8[4], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 5, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[5], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 192, 150, 18, &Var2[5], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 201, 1, 1, &Var6[5], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 201, 1, 1, &PCVar2[5], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 197, 1, 1, &Var8[5], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 6, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[6], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 210, 150, 18, &Var2[6], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 219, 1, 1, &Var6[6], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 219, 1, 1, &PCVar2[6], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 215, 1, 1, &Var8[6], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 7, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[7], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 228, 150, 18, &Var2[7], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 237, 1, 1, &Var6[7], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 237, 1, 1, &PCVar2[7], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 233, 1, 1, &Var8[7], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 8, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[8], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 246, 150, 18, &Var2[8], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 255, 1, 1, &Var6[8], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 255, 1, 1, &PCVar2[8], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 251, 1, 1, &Var8[8], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 9, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[9], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 264, 150, 18, &Var2[9], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 273, 1, 1, &Var6[9], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 273, 1, 1, &PCVar2[9], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 269, 1, 1, &Var8[9], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 10, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[10], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 282, 150, 18, &Var2[10], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 291, 1, 1, &Var6[10], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 291, 1, 1, &PCVar2[10], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 287, 1, 1, &Var8[10], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 11, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[11], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 300, 150, 18, &Var2[11], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 309, 1, 1, &Var6[11], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 309, 1, 1, &PCVar2[11], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 305, 1, 1, &Var8[11], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 12, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[12], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 318, 150, 18, &Var2[12], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 327, 1, 1, &Var6[12], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 327, 1, 1, &PCVar2[12], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 323, 1, 1, &Var8[12], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 13, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[13], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 336, 150, 18, &Var2[13], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 345, 1, 1, &Var6[13], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 345, 1, 1, &PCVar2[13], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 341, 1, 1, &Var8[13], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 14, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[14], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 354, 150, 18, &Var2[14], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 363, 1, 1, &Var6[14], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 363, 1, 1, &PCVar2[14], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 359, 1, 1, &Var8[14], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 15, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[15], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 372, 150, 18, &Var2[15], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 381, 1, 1, &Var6[15], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 381, 1, 1, &PCVar2[15], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 377, 1, 1, &Var8[15], NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 226, 102, 192, 288, (void *) -1, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 226, 70, 192, 30, Var1, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_SPECIAL, PMD_FUNCTION, PMA_DRAW, 0, 0, 0, 0, DrawStatGraphs, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 420, 102, 192, 288, (void *) -1, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 420, 70, 192, 30, &Var1[1], NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_SPECIAL, PMD_FUNCTION, PMA_DRAW, 0, 0, 0, 0, DrawOvlGraphs, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_SOLID, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 20, 399, 200, 20, &PCVar1[2], Func_ChangeTeamViewing },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 220, 399, 200, 20, &PCVar1[3], Func_ChangeStatViewingLeft },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 420, 399, 200, 20, &PCVar1[4], Func_ChangeStatViewingRight },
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
    { PMI_END, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL }
};

/*
================
IGPlayerStatsMenu

Runs the pause-menu page that compares a team's players across two columns of match-performance bars, starting on the home team when it is
human-managed and on the away team otherwise
================
*/
void IGPlayerStatsMenu(void)
{
    short HomeScore;
    short AwayScore;
    short HomeAgg;
    short AwayAgg;
    short i;
    short PlayerNumber;    // our name

    Var1[18] = 0;
    Var1[19] = 0;
    Var1[20] = 0;
    Var1[21] = 0;
    Var1[22] = 0;
    Var1[23] = 0;

    PM_MenuInit(MenuS_MN2);

    GameInfo = GetEnterInfo();
    ExitInfo = GetExitInfo();

    if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged == OFF) {
        Var1[49] = 1557;
        Var1[48] = 261;
    }
    if (GameInfo->TeamInfo[1].HumanManaged != OFF && GameInfo->TeamInfo[0].HumanManaged == OFF) {
        Var1[49] = 261;
        Var1[48] = 1557;
    } else if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged != OFF) {
        Var1[48] = 261;
        Var1[49] = 261;
    }

    Football_GetScore(&HomeScore, &AwayScore, &HomeAgg, &AwayAgg);
    if (HomeAgg != -1) {
        sprintf(String1, "%s %d (%d) - (%d) %d %s   %d %s",
                GameInfo->TeamInfo[0].Name, HomeScore, HomeAgg, AwayAgg, AwayScore, GameInfo->TeamInfo[1].Name,
                GetTimeSeconds() / 60, GetTextAddr(1448));
    } else {
        sprintf(String1, "%s %d - %d %s   %d %s",
                GameInfo->TeamInfo[0].Name, HomeScore, AwayScore, GameInfo->TeamInfo[1].Name,
                GetTimeSeconds() / 60, GetTextAddr(1448));
    }
    PCVar1[0] = String1;

    sprintf(String3, "<- %s", GetTextAddr(2540));
    PCVar1[3] = String3;

    sprintf(String4, "%s ->", GetTextAddr(2541));
    PCVar1[4] = String4;

    if (GameInfo->TeamInfo[0].HumanManaged != OFF) {
        TeamViewing = 0;
    } else {
        TeamViewing = 1;
    }

    StatViewing = 0;

    do {
        PCVar1[1] = GameInfo->TeamInfo[TeamViewing].Name;

        if (TeamViewing == 0) {
            sprintf(String2, "%s %s", GetTextAddr(1401), GameInfo->TeamInfo[1].Name);
        } else {
            sprintf(String2, "%s %s", GetTextAddr(1401), GameInfo->TeamInfo[0].Name);
        }
        PCVar1[2] = String2;

        Var1[0] = GetStatHeading(StatViewing);
        Var1[1] = GetStatHeading(StatViewing + 1);

        for (i = 0; i < GameInfo->PlayOptions.NumAvailableSubs + 11; i++) {
            PlayerNumber = Football_GetPlayerInPosition(TeamViewing, i);

            Var2[i] = GameInfo->TeamInfo[TeamViewing].PlayerInfo[PlayerNumber].PlayerType;
            Var8[i] = PlayerNumber + TeamViewing * 16;
            PCVar2[i] = Football_PlayerSurname(TeamViewing, PlayerNumber);
            Var6[i] = PlayerNumber + 1;
            Var7[i] = 0;
        }

        PM_MenuDraw();
    } while (PM_MenuLoop() != 1);

    PM_MenuUninit();
}
