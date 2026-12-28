// s_mn3.c -- the statistics of the match, a page of the menu during a match

#include "common.h"

extern short Func_Perf(PM_HotspotInfoT *HSInfo);
extern short Func_PlayerStats(PM_HotspotInfoT *HSInfo);
extern short Func_Done(PM_HotspotInfoT *HSInfo);

static EnterGameInfoT *GameInfo;
static ExitGameInfoT *ExitInfo;    // nothing reads it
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
static char String2[6][6];

/*
================
DrawSegPossesionGraphs

Draws the bars of the page in the shirt colours of the two teams: three for who has the ball in which third of the pitch, then the ball altogether,
shots, shots on target, fouls and offsides
================
*/
void DrawSegPossesionGraphs(void)
{
    short x;
    short w;
    short TotalHomePos;
    short TotalAwayPos;

    if (defence_possession_team[0] + attack_possession_team[1] > 0) {
        w = defence_possession_team[0] * 124 / (defence_possession_team[0] + attack_possession_team[1]);
    } else {
        w = 62;
    }
    PM_DoShadedFill(128, 178, w, 10, HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB,
            HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 128 + w;
    if (defence_possession_team[0] + attack_possession_team[1] > 0) {
        w = attack_possession_team[1] * 124 / (defence_possession_team[0] + attack_possession_team[1]);
    }
    PM_DoShadedFill(x, 178, w, 10, AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2,
            AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    PM_DoBox(128, 178, 124, 10, 2);

    if (midfield_possession_team[0] + midfield_possession_team[1] > 0) {
        w = midfield_possession_team[0] * 124 / (midfield_possession_team[0] + midfield_possession_team[1]);
    } else {
        w = 62;
    }
    PM_DoShadedFill(258, 178, w, 10, HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB,
            HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 258 + w;
    if (midfield_possession_team[0] + midfield_possession_team[1] > 0) {
        w = midfield_possession_team[1] * 124 / (midfield_possession_team[0] + midfield_possession_team[1]);
    }
    PM_DoShadedFill(x, 178, w, 10, AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2,
            AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    PM_DoBox(258, 178, 124, 10, 2);

    if (defence_possession_team[1] + attack_possession_team[0] > 0) {
        w = attack_possession_team[0] * 124 / (defence_possession_team[1] + attack_possession_team[0]);
    } else {
        w = 62;
    }
    PM_DoShadedFill(389, 178, w, 10, HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB,
            HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 389 + w;
    if (defence_possession_team[1] + attack_possession_team[0] > 0) {
        w = defence_possession_team[1] * 124 / (defence_possession_team[1] + attack_possession_team[0]);
    }
    PM_DoShadedFill(x, 178, w, 10, AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2,
            AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    PM_DoBox(389, 178, 124, 10, 2);

    TotalHomePos = defence_possession_team[0] + midfield_possession_team[0] + attack_possession_team[0];
    TotalAwayPos = defence_possession_team[1] + midfield_possession_team[1] + attack_possession_team[1];

    if (TotalHomePos + TotalAwayPos > 0) {
        w = TotalHomePos * 385 / (TotalHomePos + TotalAwayPos);
    } else {
        w = 192;
    }
    PM_DoShadedFill(128, 228, w, 16, HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB,
            HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 128 + w;
    if (TotalHomePos + TotalAwayPos > 0) {
        w = TotalAwayPos * 385 / (TotalHomePos + TotalAwayPos);
    }
    PM_DoShadedFill(x, 228, w, 16, AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2,
            AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    PM_DoBox(128, 228, 385, 16, 2);

    if (shots_team[0] + shots_team[1] > 0) {
        w = shots_team[0] * 385 / (shots_team[0] + shots_team[1]);
    } else {
        w = 192;
    }
    PM_DoShadedFill(128, 268, w, 16, HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB,
            HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 128 + w;
    if (shots_team[0] + shots_team[1] > 0) {
        w = shots_team[1] * 385 / (shots_team[0] + shots_team[1]);
    }
    PM_DoShadedFill(x, 268, w, 16, AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2,
            AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    PM_DoBox(128, 268, 385, 16, 2);

    if (GoodShots[0] + GoodShots[1] > 0) {
        w = GoodShots[0] * 385 / (GoodShots[0] + GoodShots[1]);
    } else {
        w = 192;
    }
    PM_DoShadedFill(128, 308, w, 16, HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB,
            HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 128 + w;
    if (GoodShots[0] + GoodShots[1] > 0) {
        w = GoodShots[1] * 385 / (GoodShots[0] + GoodShots[1]);
    }
    PM_DoShadedFill(x, 308, w, 16, AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2,
            AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    PM_DoBox(128, 308, 385, 16, 2);

    if (fouls_team[0] + fouls_team[1] > 0) {
        w = fouls_team[0] * 385 / (fouls_team[0] + fouls_team[1]);
    } else {
        w = 192;
    }
    PM_DoShadedFill(128, 348, w, 16, HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB,
            HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 128 + w;
    if (fouls_team[0] + fouls_team[1] > 0) {
        w = fouls_team[1] * 385 / (fouls_team[0] + fouls_team[1]);
    }
    PM_DoShadedFill(x, 348, w, 16, AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2,
            AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    PM_DoBox(128, 348, 385, 16, 2);

    if (offsides_team[0] + offsides_team[1] > 0) {
        w = offsides_team[0] * 385 / (offsides_team[0] + offsides_team[1]);
    } else {
        w = 192;
    }
    PM_DoShadedFill(128, 388, w, 16, HomeR2, HomeG2, HomeB2, HomeR, HomeG, HomeB,
            HomeR, HomeG, HomeB, HomeR, HomeG, HomeB);

    x = 128 + w;
    if (offsides_team[0] + offsides_team[1] > 0) {
        w = offsides_team[1] * 385 / (offsides_team[0] + offsides_team[1]);
    }
    PM_DoShadedFill(x, 388, w, 16, AwayR, AwayG, AwayB, AwayR2, AwayG2, AwayB2,
            AwayR, AwayG, AwayB, AwayR, AwayG, AwayB);

    PM_DoBox(128, 388, 385, 16, 2);
}

PM_MenuItemT MenuS_MN3[] = {
    { PMI_BACKGROUND, PMD_IMM, PMA_STATIC, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOT, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 320, 18, 1, 1, &PCVar1[3], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 40, 178, 560, 242, (void *) -1, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 192, 120, 30, 30, PCVar1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 305, 120, 30, 30, &PCVar1[1], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 418, 120, 30, 30, &PCVar1[2], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_SPECIAL, PMD_FUNCTION, PMA_DRAW, 0, 0, 0, 0, DrawSegPossesionGraphs, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 128, 190, 1, 1, PCVar3, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 258, 190, 1, 1, &PCVar3[2], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 389, 190, 1, 1, &PCVar3[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 252, 190, 1, 1, &PCVar3[1], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 382, 190, 1, 1, &PCVar3[3], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 513, 190, 1, 1, &PCVar3[5], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 124, 236, 1, 1, &PCVar1[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 124, 276, 1, 1, Var2, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 124, 316, 1, 1, &Var2[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 124, 356, 1, 1, &Var2[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 124, 396, 1, 1, &Var2[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 320, 204, 1, 1, (void *) 970, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 320, 244, 1, 1, (void *) 1838, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 320, 284, 1, 1, (void *) 922, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 320, 324, 1, 1, (void *) 1437, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 320, 364, 1, 1, (void *) 1642, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 517, 236, 1, 1, &PCVar1[12], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 517, 276, 1, 1, Var3, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 517, 316, 1, 1, &Var3[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 517, 356, 1, 1, &Var3[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 517, 396, 1, 1, &Var3[4], NULL },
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
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_END, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL }
};

/*
================
IGGameActionMenu

Runs the page: who had the ball in which third of the pitch and how much of the match was played there, in percent, and the numbers of the match for
both teams. Nobody having had the ball counts as 50 %.
================
*/
void IGGameActionMenu(void)
{
    short HomeScore;
    short AwayScore;
    short HomeAgg;
    short AwayAgg;
    static char String1[200];
    static char DefString[10];
    static char MidString[10];
    static char AttString[10];
    static char string[2][6];
    short HomeDef;
    short AwayDef;
    short HomeMid;
    short AwayMid;
    short HomeAtt;
    short AwayAtt;
    short HomeOverall;
    short AwayOverall;
    short PitchSegment1;
    short PitchSegment2;
    short PitchSegment3;
    short TotalPos;
    short HomeTotal;    // our name
    short AwayTotal;    // our name

    Var1[18] = 0;
    Var1[19] = 0;
    Var1[20] = 0;
    Var1[21] = 0;
    Var1[22] = 0;
    Var1[23] = 0;

    GameInfo = GetEnterInfo();
    ExitInfo = GetExitInfo();

    if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged == OFF) {
        Var1[49] = 1557;
        Var1[48] = 261;
    } else if (GameInfo->TeamInfo[1].HumanManaged != OFF && GameInfo->TeamInfo[0].HumanManaged == OFF) {
        Var1[49] = 261;
        Var1[48] = 1557;
    } else if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged != OFF) {
        Var1[49] = 261;
        Var1[48] = 261;
    }

    HomeR = GameInfo->TeamInfo[0].PrimaryShirtCols[0].r;
    HomeG = GameInfo->TeamInfo[0].PrimaryShirtCols[0].g;
    HomeB = GameInfo->TeamInfo[0].PrimaryShirtCols[0].b;
    HomeR2 = GameInfo->TeamInfo[0].PrimaryShirtCols[1].r;
    HomeG2 = GameInfo->TeamInfo[0].PrimaryShirtCols[1].g;
    HomeB2 = GameInfo->TeamInfo[0].PrimaryShirtCols[1].b;

    AwayR = GameInfo->TeamInfo[1].PrimaryShirtCols[0].r;
    AwayG = GameInfo->TeamInfo[1].PrimaryShirtCols[0].g;
    AwayB = GameInfo->TeamInfo[1].PrimaryShirtCols[0].b;
    AwayR2 = GameInfo->TeamInfo[1].PrimaryShirtCols[1].r;
    AwayG2 = GameInfo->TeamInfo[1].PrimaryShirtCols[1].g;
    AwayB2 = GameInfo->TeamInfo[1].PrimaryShirtCols[1].b;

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
    PCVar1[3] = String1;

    Var26[0] = GameInfo->LookOptions.StadiumInfo.TimeOfDay + 1;

    PM_MenuInit(MenuS_MN3);

    PCVar2[1] = GameInfo->TeamInfo[0].Name;
    PCVar2[2] = GameInfo->TeamInfo[1].Name;

    if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged == OFF) {
        Var1[15] = 1557;
        Var1[16] = 261;
    } else if (GameInfo->TeamInfo[1].HumanManaged != OFF && GameInfo->TeamInfo[0].HumanManaged == OFF) {
        Var1[15] = 261;
        Var1[16] = 1557;
    } else if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged != OFF) {
        Var1[15] = 261;
        Var1[16] = 261;
    }

    if (defence_possession_team[0] + attack_possession_team[1] != 0) {
        HomeDef = defence_possession_team[0] * 100 / (defence_possession_team[0] + attack_possession_team[1]);
    } else {
        HomeDef = 50;
    }
    if (midfield_possession_team[0] + midfield_possession_team[1] != 0) {
        HomeMid = midfield_possession_team[0] * 100 / (midfield_possession_team[0] + midfield_possession_team[1]);
    } else {
        HomeMid = 50;
    }
    if (defence_possession_team[1] + attack_possession_team[0] != 0) {
        HomeAtt = attack_possession_team[0] * 100 / (defence_possession_team[1] + attack_possession_team[0]);
    } else {
        HomeAtt = 50;
    }

    AwayDef = 100 - HomeAtt;
    AwayMid = 100 - HomeMid;
    AwayAtt = 100 - HomeDef;

    HomeTotal = HomeDef + HomeMid + HomeAtt;
    AwayTotal = AwayDef + AwayMid + AwayAtt;

    HomeOverall = HomeTotal * 100 / (HomeTotal + AwayTotal);
    AwayOverall = 100 - HomeOverall;

    TotalPos = defence_possession_team[0] + defence_possession_team[1] + midfield_possession_team[1] +
            midfield_possession_team[0] + attack_possession_team[0] + attack_possession_team[1];

    if (TotalPos == 0) {
        PitchSegment1 = 0;
        PitchSegment2 = 0;
        PitchSegment3 = 0;
    } else {
        PitchSegment1 = (defence_possession_team[0] + attack_possession_team[1]) * 100 / TotalPos;
        PitchSegment2 = (midfield_possession_team[1] + midfield_possession_team[0]) * 100 / TotalPos;
        PitchSegment3 = 100 - PitchSegment2 - PitchSegment1;
    }

    sprintf(String2[0], "%d%%", HomeDef);
    sprintf(String2[1], "%d%%", AwayAtt);
    sprintf(String2[2], "%d%%", HomeMid);
    sprintf(String2[3], "%d%%", AwayMid);
    sprintf(String2[4], "%d%%", HomeAtt);
    sprintf(String2[5], "%d%%", AwayDef);
    PCVar3[0] = String2[0];
    PCVar3[1] = String2[1];
    PCVar3[2] = String2[2];
    PCVar3[3] = String2[3];
    PCVar3[4] = String2[4];
    PCVar3[5] = String2[5];

    do {
        sprintf(DefString, "%d%%", PitchSegment1);
        PCVar1[0] = DefString;
        sprintf(MidString, "%d%%", PitchSegment2);
        PCVar1[1] = MidString;
        sprintf(AttString, "%d%%", PitchSegment3);
        PCVar1[2] = AttString;

        Var2[0] = shots_team[0];
        Var2[1] = GoodShots[0];
        Var2[2] = corners_team[0];
        Var2[3] = fouls_team[0];
        Var2[4] = offsides_team[0];
        sprintf(string[0], "%d%%", HomeOverall);
        PCVar1[8] = string[0];

        Var3[0] = shots_team[1];
        Var3[1] = GoodShots[1];
        Var3[2] = corners_team[1];
        Var3[3] = fouls_team[1];
        Var3[4] = offsides_team[1];
        sprintf(string[1], "%d%%", AwayOverall);
        PCVar1[12] = string[1];

        PM_MenuDraw();
    } while (PM_MenuLoop() != 1);

    PM_MenuUninit();
}
