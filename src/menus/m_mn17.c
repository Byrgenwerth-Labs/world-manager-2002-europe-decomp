// m_mn17.c -- the screen with two bar diagrams of each player's stats from the last match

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

static short ViewingFlag;
static short Team;

static DROP_MENU_ITEM DisplayListBar[];
static DROP_MENU_ITEM ViewListBar[];

/*
================
Init_M_MN17

Fills the two bar diagrams with each player's stats from the last match. The view switches between goalkeeping, defending, passing and shooting.
================
*/
void Init_M_MN17(void)
{
    short i;
    short Counter;

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Done);

        ViewingFlag = 1;
        if (PMW_GetHomeTeam(PMW_FindSlotForLastGame(ViewSquad)) == ViewSquad) {
            Team = 0;
        } else {
            Team = 1;
        }
    }

    MaxValueForBar1 = 0;
    MaxValueForBar2 = 0;

    for (i = 0, AmountInMN8Graph = 0; i < 14; i++) {
        TempData1[i] = 0;
        TempData2[i] = 0;
        PerfData1[i] = 0;
        PerfData2[i] = 0;
    }

    for (i = 0, Counter = 0, AmountInMN8Graph = 0; Counter < 14 && i < 16; i++) {
        if (LastHumanGamePlayerStats[i].Number != -1) {
            AmountInMN8Graph++;
            Var3[Counter] = i + 1;
            Var2[Counter] = LastHumanGamePlayerStats[i].Number;
            PerfData1[Counter] = LastHumanGamePlayerStats[i].Stats.Performance;

            if (ViewingFlag == 0) {
                Var1[5] = 41;
                Var1[0] = 922;
                Var1[1] = 711;
                Var1[2] = 1446;
                Var1[3] = 41;
                TempData1[Counter] = LastHumanGamePlayerStats[i].Stats.ShotsOnTarget_Gk;
                TempData2[Counter] = LastHumanGamePlayerStats[i].Stats.Shots_Saved;
                if (Counter == 0) {
                    PerfData2[0] = PerfData1[0];
                } else {
                    PerfData2[Counter] = 0;
                }
            } else if (ViewingFlag == 1) {
                Var1[5] = 1625;
                Var1[0] = 1415;
                Var1[1] = 941;
                Var1[2] = 1446;
                Var1[3] = 1625;
                TempData1[Counter] = LastHumanGamePlayerStats[i].Stats.ChallengesMade;
                TempData2[Counter] = LastHumanGamePlayerStats[i].Stats.TacklesWon;
                // BUG: GetDiscPerfColour() counts the players from 0, so this and the two below give the next player's value
                PerfData2[Counter] = GetDiscPerfColour(i + 1, Team, 0) * 10;
            } else if (ViewingFlag == 2) {
                Var1[5] = 1628;
                Var1[0] = 1592;
                Var1[1] = 1421;
                Var1[2] = 1446;
                Var1[3] = 1628;
                TempData1[Counter] = LastHumanGamePlayerStats[i].Stats.PassesMade;
                TempData2[Counter] = LastHumanGamePlayerStats[i].Stats.PassesComp;
                PerfData2[Counter] = GetDiscPerfColour(i + 1, Team, 2) * 10;
            } else if (ViewingFlag == 3) {
                Var1[5] = 1629;
                Var1[0] = 1432;
                Var1[1] = 1433;
                Var1[2] = 1446;
                Var1[3] = 1629;
                TempData1[Counter] = LastHumanGamePlayerStats[i].Stats.ShotsAtGoal;
                TempData2[Counter] = LastHumanGamePlayerStats[i].Stats.ShotsOnTarget;
                PerfData2[Counter] = GetDiscPerfColour(i + 1, Team, 4) * 10;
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

    MaxValueForBar1 /= 10;
    MaxValueForBar1 = MaxValueForBar1 * 10 + 10;

    MaxValueForBar2 /= 10;
    MaxValueForBar2 = MaxValueForBar2 * 10 + 10;

    SetMenuTableRows(AmountInMN8Graph);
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
Func_TimeLine

On to Menu_M_MN2, which PlayDay() shows for the 2 in ShowGraphs. This menu has no button for it.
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

On to Menu_M_MN31, which PlayDay() shows for the 0 in ShowGraphs. This menu has no button for it.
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

On to Menu_M_MN8, which PlayDay() shows for the 1 in ShowGraphs. This menu has no button for it.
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

On to the summary of the match, Menu_M_MN18, which PlayDay() shows for the 3 in ShowGraphs. This menu has no button for it.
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

Shows the goalkeeping stats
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

Shows the defending stats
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

Shows the passing stats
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

Shows the shooting stats
================
*/
static short Func_Att(HOTSPOT_ITEM *HS_Ptr)
{
    ViewingFlag = 3;
    return MENU_REDRAW;
}

static DROP_MENU_ITEM DisplayListBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1835, Func_TimeLine, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1683, Func_Distb, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1836, Func_PitchAct, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM ViewListBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 41, Func_Kep, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1625, Func_Def, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1628, Func_Mid, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1629, Func_Att, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

MENU_ITEM Menu_M_MN17[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN17, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 80, 21, ALIGN_LEFT, 0 } }, (void *) 243, NULL },
    { M_TEXT_SPTR, { { 320, 21, ALIGN_RIGHT, 0 } }, &Var1[5], NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Menu_PERF_DRAW, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 898, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, ViewListBar, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 462, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
