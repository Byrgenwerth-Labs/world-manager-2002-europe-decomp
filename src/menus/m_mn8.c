// m_mn8.c -- what the players of one team did in the last match, as bars

#include "common.h"

static short Func_Perf(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_TimeLine(HOTSPOT_ITEM *HS_Ptr);
static short Func_Distb(HOTSPOT_ITEM *HS_Ptr);
static short Func_PitchAct(HOTSPOT_ITEM *HS_Ptr);
static short Func_Kep(HOTSPOT_ITEM *HS_Ptr);
static short Func_Def(HOTSPOT_ITEM *HS_Ptr);
static short Func_Mid(HOTSPOT_ITEM *HS_Ptr);
static short Func_Att(HOTSPOT_ITEM *HS_Ptr);
static short Func_TeamChange(HOTSPOT_ITEM *HS_Ptr);
static void ShadeTitleName(short x, short y, short w, short h, short tabrow);

static short ViewingFlag;
static TeamReturnT *team_info;
static PlayerRetInfoT *plr_stats;
static ExitGameInfoT *ExitInfo;
static EnterGameInfoT *GameInfo;
static short Team;
static char String[200];
static char String2[2][200];

static DROP_MENU_ITEM DisplayListBar[];
static DROP_MENU_ITEM ViewListBar[];

/*
================
Init_M_MN8

What each player of a team did in the last match, as bars: saves, tackles, passes or shots, whichever part of the team is looked at. The second pair
of bars is his performance.
================
*/
void Init_M_MN8(void)
{
    short i;
    short j;
    short Counter;

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Done);

        GameInfo = GetEnterInfo();
        ExitInfo = GetExitInfo();

        ViewingFlag = 1;
        if (GameInfo->TeamInfo[0].HumanManaged != OFF) {
            Team = 0;
        } else {
            Team = 1;
        }
        ExitInfo = GetExitInfo();
        GameInfo = GetEnterInfo();
    }

    team_info = &ExitInfo->TeamReturn[Team];
    PCVar1[2] = GameInfo->TeamInfo[Team].Name;

    if (GameInfo->PlayOptions.AwayGoalsRule != OFF) {
        sprintf(String2[0], "%s (%d) %d - %d (%d) %s", GameInfo->TeamInfo[0].Name,
                GameInfo->TeamInfo[0].OldGoals + FixtureInfo[LastHumanMatchSlotNo].HomeScore, FixtureInfo[LastHumanMatchSlotNo].HomeScore,
                GameInfo->TeamInfo[1].OldGoals + FixtureInfo[LastHumanMatchSlotNo].AwayScore, FixtureInfo[LastHumanMatchSlotNo].AwayScore,
                GameInfo->TeamInfo[1].Name);
    } else {
        sprintf(String2[0], "%s %d - %d %s", GameInfo->TeamInfo[0].Name, FixtureInfo[LastHumanMatchSlotNo].HomeScore,
                FixtureInfo[LastHumanMatchSlotNo].AwayScore, GameInfo->TeamInfo[1].Name);
    }
    PCVar1[1] = String2[0];

    MaxValueForBar1 = 0;
    MaxValueForBar2 = 0;
    for (i = 0, AmountInMN8Graph = 0; i < 14; i++) {
        TempData1[i] = 0;
        TempData2[i] = 0;
        PerfData1[i] = 0;
        PerfData2[i] = 0;
    }

    for (i = 0, Counter = 0, AmountInMN8Graph = 0; Counter < 14 && i < 16; i++) {
        plr_stats = &team_info->PlayerRetInfo[i];
        if (i < 11 || plr_stats->MatchRecord.TimeOn > 0) {
            AmountInMN8Graph++;

            Var3[Counter] = PMW_GetShirtNo(GameInfo->TeamInfo[Team].PlayerInfo[i].Stats.RealNo);
            Var2[Counter] = GameInfo->TeamInfo[Team].PlayerInfo[i].Stats.RealNo;

            PerfData1[Counter] = plr_stats->MatchRecord.Performance;
            if (ViewingFlag == 0) {
                Var1[5] = 41;
                Var1[0] = 922;
                Var1[1] = 711;
                Var1[2] = 1446;
                Var1[3] = 41;
                TempData1[Counter] = plr_stats->MatchRecord.ShotsHeld + plr_stats->MatchRecord.ShotsParried + plr_stats->MatchRecord.ShotsTipped +
                        plr_stats->MatchRecord.ShotsFumbled + plr_stats->MatchRecord.GoalsConceded;
                TempData2[Counter] = plr_stats->MatchRecord.ShotsHeld + plr_stats->MatchRecord.ShotsParried + plr_stats->MatchRecord.ShotsTipped;
                if (Counter == 0) {
                    PerfData2[Counter] = PerfData1[Counter];
                } else {
                    PerfData2[Counter] = 0;
                }
            } else if (ViewingFlag == 1) {
                Var1[5] = 1625;
                Var1[0] = 1415;
                Var1[1] = 941;
                Var1[2] = 1446;
                Var1[3] = 1625;
                TempData1[Counter] = plr_stats->MatchRecord.ChallengesMade;
                TempData2[Counter] = plr_stats->MatchRecord.TacklesWon;
                PerfData2[Counter] = GetDiscPerfColour(i, Team, 0) * 10;
            } else if (ViewingFlag == 2) {
                Var1[5] = 1628;
                Var1[0] = 1592;
                Var1[1] = 1421;
                Var1[2] = 1446;
                Var1[3] = 1628;
                for (j = 0; j < 16; j++) {
                    TempData1[Counter] += plr_stats->MatchRecord.PassesTo[j];
                    TempData2[Counter] += plr_stats->MatchRecord.PassesToComplete[j];
                }
                PerfData2[Counter] = GetDiscPerfColour(i, Team, 2) * 10;
            } else if (ViewingFlag == 3) {
                Var1[5] = 1629;
                Var1[0] = 1432;
                Var1[1] = 1433;
                Var1[2] = 1446;
                Var1[3] = 1629;
                TempData1[Counter] = plr_stats->MatchRecord.ShotsOnTarget + plr_stats->MatchRecord.ShotsOffTarget;
                TempData2[Counter] = plr_stats->MatchRecord.ShotsOnTarget;
                PerfData2[Counter] = GetDiscPerfColour(i, Team, 4) * 10;
            }

            if (TempData1[Counter] >= MaxValueForBar1) {
                MaxValueForBar1 = TempData1[Counter];
            }
            if (PerfData1[Counter] >= MaxValueForBar2) {
                MaxValueForBar2 = PerfData1[Counter];
            }
            if (PerfData2[Counter] >= MaxValueForBar2) {
                MaxValueForBar2 = PerfData2[Counter];
            }
            Counter++;
        }
    }

    MaxValueForBar1 = MaxValueForBar1 / 10 * 10 + 10;
    MaxValueForBar2 = MaxValueForBar2 / 10 * 10 + 10;

    SetMenuTableRows(AmountInMN8Graph);
    if (Team == 0) {
        sprintf(String, "%s %s", GetTextAddr(1401), GameInfo->TeamInfo[1].Name);
    } else {
        sprintf(String, "%s %s", GetTextAddr(1401), GameInfo->TeamInfo[0].Name);
    }
    PCVar1[0] = String;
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

Nothing refers to this one: it stays on this screen, which PlayDay() shows for the 1 in ShowGraphs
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
Func_Kep

Shows the work of a goalkeeper: shots on his goal and how many he stopped
================
*/
static short Func_Kep(HOTSPOT_ITEM *HS_Ptr)
{
    ViewingFlag = 0;
    return MENU_REDRAW;
}

/*
================
Func_Def

Shows the challenges and the tackles won
================
*/
static short Func_Def(HOTSPOT_ITEM *HS_Ptr)
{
    ViewingFlag = 1;
    return MENU_REDRAW;
}

/*
================
Func_Mid

Shows the passes and how many arrived
================
*/
static short Func_Mid(HOTSPOT_ITEM *HS_Ptr)
{
    ViewingFlag = 2;
    return MENU_REDRAW;
}

/*
================
Func_Att

Shows the shots and how many were on target
================
*/
static short Func_Att(HOTSPOT_ITEM *HS_Ptr)
{
    ViewingFlag = 3;
    return MENU_REDRAW;
}

/*
================
Func_TeamChange

Shows the other team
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

static DROP_MENU_ITEM DisplayListBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1835, Func_TimeLine, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1683, Func_Distb, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 917, Func_PitchAct, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM ViewListBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) PCVar1, Func_TeamChange, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 41, Func_Kep, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1625, Func_Def, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1628, Func_Mid, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1629, Func_Att, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

MENU_ITEM Menu_M_MN8[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN8, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, &PCVar1[1], NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 34, 68, 572, 28 } }, ShadeTitleName, NULL },
    { M_TEXT_SPTR, { { 324, 68, ALIGN_TOPLEFT, 0 } }, &Var1[5], NULL },
    { M_TEXT_PTR_CPTR, { { 316, 68, ALIGN_TOPRIGHT, 0 } }, &PCVar1[2], NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Menu_PERF_DRAW, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) 898, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, ViewListBar, NULL },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) 623, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, DisplayListBar, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 462, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
