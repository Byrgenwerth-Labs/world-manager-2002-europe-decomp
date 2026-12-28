// m_mn12.c -- the qualification for the World Cup and its finals: the matches and the table of one group

#include "common.h"

static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_Group(DROP_MENU_HEADER *DMHPtr);
static void Draw_Background_Special(short x, short y, short w, short h, short TabRow);
static void SetTableRow_Special(short x, short y, short w, short h, short TabRow);

static short ScrollBase;
static short TheFixtureList[3450];
static short GroupViewing;
static short GroupSize;
static short FixturesDisplaying;
static short AmountOfFixtures;

static MENU_ITEM WCGroupButtons[];
static MENU_ITEM QualGroupButtons[];
static MENU_ITEM BlankTable[];
static MENU_ITEM FixTable[];
static MENU_ITEM FixTable2[];

/*
================
Init_M_MN12

Shows the part of the competition that the date asks for: a group of the qualification, the play-offs, a group of the finals, or a round behind the groups.
Lists the matches that belong to it, ten at a time, and works out the table of a group.
================
*/
void Init_M_MN12(void)
{
    static char String1[10][30];
    static char String2[500];
    static char String3[9][500];
    short CompViewing;
    short TodayYear;
    short TodayFixMonth;
    short TodayFixDay;
    short TodayWkDay;
    short FixWkDay;
    short FixDay;
    short FixMonth;
    short YearShit;
    short slot;
    short IsThisFixtureValid;
    short counter;
    short i;
    short index;
    short Temp5;
    short Temp6;
    short Temp7;
    short Temp8;
    short Temp9;

    EmployButton(BUTTON_TRIANGLE, Func_Done);
    if (IsItNewMenu()) {
        Auto_SetUp_Menus(2);
        GroupViewing = 0;
    }
    JustGetTheFuckingDate(PMW_GetSeasonNo(), PMW_GetDayNo(), &TodayWkDay, &TodayFixDay, &TodayFixMonth, &TodayYear);
    GroupSize = 0;
    TablePtr2 = BlankTable;
    TablePtr3 = FixTable2;

    if ((TodayFixDay > 1 && TodayFixMonth > 10 && TodayYear > 2000) || TodayYear > 2001) {
        if (TodayFixDay > 15 && TodayFixMonth > 4 && TodayYear > 2001) {
            sprintf(String2, "%s %s", GetTextAddr(812), GetTextAddr(763));
            CompViewing = FIXTURE_WORLDCUP_ROUND2;
            TablePtr1 = BlankTable;
        } else if (TodayFixDay > 21 && TodayFixMonth > 4 && TodayYear > 2001) {
            sprintf(String2, "%s %s", GetTextAddr(812), GetTextAddr(122));
            CompViewing = FIXTURE_WORLDCUP_QUARTER;
            TablePtr1 = BlankTable;
        } else if (TodayFixDay > 24 && TodayFixMonth > 4 && TodayYear > 2001) {
            sprintf(String2, "%s %s", GetTextAddr(812), GetTextAddr(123));
            CompViewing = FIXTURE_WORLDCUP_SEMI;
            TablePtr1 = BlankTable;
        } else if (TodayFixDay > 27 && TodayFixMonth > 4 && TodayYear > 2001) {
            CompViewing = FIXTURE_WORLDCUP_FINAL;
            sprintf(String2, "%s %s", GetTextAddr(812), GetTextAddr(124));
            TablePtr1 = BlankTable;
        } else {
            TablePtr2 = FixTable;
            TablePtr3 = BlankTable;
            if (GroupViewing < 4) {
                sprintf(String2, "%s %s", GetTextAddr(812), GetTextAddr(GroupViewing + 1550));
            } else {
                sprintf(String2, "%s %s", GetTextAddr(812), GetTextAddr(GroupViewing + 1687));
            }
            GroupSize = 4;
            CompViewing = FIXTURE_WORLDCUP_GROUP;
            TablePtr1 = WCGroupButtons;
        }
    } else if (TodayFixMonth > 9 && TodayYear > 2000) {
        sprintf(String2, "%s", GetTextAddr(764));
        CompViewing = FIXTURE_PLAYOFF_LEG1;
        GroupSize = 0;
        TablePtr1 = BlankTable;
    } else {
        TablePtr2 = FixTable;
        TablePtr3 = BlankTable;
        CompViewing = FIXTURE_QUALIFIER;
        sprintf(String2, "%s %s %d", GetTextAddr(811), GetTextAddr(813), GroupViewing + 1);
        if (GroupViewing < 5) {
            GroupSize = 6;
        } else {
            GroupSize = 5;
        }
        TablePtr1 = QualGroupButtons;
    }

    PCVar5[0] = String2;

    for (i = 0; i < MAX_FIXTURES; i++) {
        TheFixtureList[i] = -1;
    }
    counter = 0;
    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        IsThisFixtureValid = FALSE;
        if (CompViewing == FIXTURE_PLAYOFF_LEG1) {
            if (PMW_GetCompetition(slot) == CompViewing || PMW_GetCompetition(slot) == FIXTURE_PLAYOFF_LEG2) {
                IsThisFixtureValid = TRUE;
            }
        } else if (PMW_GetCompetition(slot) == CompViewing) {
            if (CompViewing == FIXTURE_WORLDCUP_GROUP) {
                if (PMW_GetWorldCupGroup(PMW_GetHomeTeam(slot)) == GroupViewing) {
                    IsThisFixtureValid = TRUE;
                }
            } else if (CompViewing == FIXTURE_QUALIFIER) {
                if (PMW_GetDivision(PMW_GetHomeTeam(slot)) == GroupViewing + 1) {
                    IsThisFixtureValid = TRUE;
                }
            } else {
                IsThisFixtureValid = TRUE;
            }
        }

        if (IsThisFixtureValid) {
            TheFixtureList[counter] = slot;
            counter++;
        }
    }
    AmountOfFixtures = counter;

    for (i = 0; i < 10; i++) {
        PCVar1[i] = GetTextAddr(-1);
        PCVar2[i] = GetTextAddr(-1);
        PCVar3[i] = GetTextAddr(-1);
        Var2[i] = -32768;
        Var4[i] = -1;
        Var3[i] = -32768;
    }

    for (i = 0; i < 10; i++) {
        index = i + ScrollBase;
        if (TheFixtureList[index] == -1) {
            break;
        }
        JustGetTheFuckingDate(PMW_GetSeasonNo(), PMW_GetFixtureDate(TheFixtureList[index]), &FixWkDay, &FixDay, &FixMonth, &YearShit);
        sprintf(String1[i], "%s %d %s", GetTextAddr(FixWkDay + 127), FixDay, GetTextAddr(FixMonth + 814));
        PCVar1[i] = String1[i];
        PCVar2[i] = PMW_GetInternationalTeamName(PMW_GetHomeTeam(TheFixtureList[index]));
        PCVar3[i] = PMW_GetInternationalTeamName(PMW_GetAwayTeam(TheFixtureList[index]));
        if (PMW_GetFixtureDate(TheFixtureList[index]) < PMW_GetDayNo()) {
            Var2[i] = PMW_GetHomeScore(TheFixtureList[index]);
            Var4[i] = 125;
            Var3[i] = PMW_GetAwayScore(TheFixtureList[index]);
        } else {
            Var2[i] = -32768;
            Var4[i] = 152;
            Var3[i] = -32768;
        }
    }
    FixturesDisplaying = i;

    if (GroupSize > 0) {
        Var13[0] = 137;
        Var13[1] = 138;
        Var13[2] = 139;
        Var13[3] = 140;
        Var13[4] = 141;
        Var13[5] = 142;
        Var13[6] = 143;
    } else {
        Var13[0] = -1;
        Var13[1] = -1;
        Var13[2] = -1;
        Var13[3] = -1;
        Var13[4] = -1;
        Var13[5] = -1;
        Var13[6] = -1;
    }

    for (i = 0; i < GroupSize; i++) {
        index = PMW_GetTeamFromLeaguePos(GroupViewing, i);
        PCVar4[i] = PMW_GetInternationalTeamName(index);
        PMW_GetHomeLeagueInfo(i, &Var5[i], &Var6[i], &Var7[i], &Var8[i], &Var9[i], GroupViewing);
        PMW_GetAwayLeagueInfo(i, &Temp5, &Temp6, &Temp7, &Temp8, &Temp9);
        Var5[i] += Temp5;
        Var6[i] += Temp6;
        Var7[i] += Temp7;
        Var8[i] += Temp8;
        Var9[i] += Temp9;
        PMW_GetLeaguePointsPlayedPlaceInfo(i, &Var10[i], &Var11[i], &Var12[i], GroupViewing);
        Var12[i]++;
    }
    for (; i < 6; i++) {
        PCVar4[i] = GetTextAddr(-1);
        Var5[i] = -32768;
        Var6[i] = -32768;
        Var7[i] = -32768;
        Var8[i] = -32768;
        Var9[i] = -32768;
        Var10[i] = -32768;
        Var11[i] = -32768;
        Var12[i] = -32768;
    }

    for (i = 0; i < 9; i++) {
        sprintf(String3[i], "%s %d", GetTextAddr(813), i + 1);
        PCVar6[i] = String3[i];
    }
    SetMenuTableRows(GroupSize);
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
Func_ScrollUp

One match up the list
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    ScrollBase--;

    if (ScrollBase < 0) {
        ScrollBase = 0;
    }

    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

One match down the list
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    ScrollBase++;
    if (AmountOfFixtures < ScrollBase + 10) {
        ScrollBase = AmountOfFixtures - 10;
    }
    if (ScrollBase < 0) {
        ScrollBase = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_Group

Shows the group that was chosen
================
*/
static short Func_Group(DROP_MENU_HEADER *DMHPtr)
{
    ScrollBase = 0;
    GroupViewing = DMHPtr->ItemID;
    return MENU_DDM_REDRAW;
}

/*
================
Draw_Background_Special

The bars behind the matches, below the table of the group if there is one, and those behind that table and its heading
================
*/
static void Draw_Background_Special(short x, short y, short w, short h, short TabRow)
{
    short i;

    for (i = 0; i < FixturesDisplaying; i++) {
        if (GroupSize > 0) {
            y = i * 20 + 220;
        } else {
            y = i * 20 + 60;
        }
        DoColour(2, 0x7F3333);
        DoButton(66, y, 80, 20);
        DoButton(150, y, 300, 20);
    }

    DoColour(2, 0x7F3333);
    if (GroupSize > 0) {
        DoButton(275, 60, 235, 20);
    }
    for (i = 0; i < GroupSize; i++) {
        y = i * 20 + 80;
        DoColour(2, 0x7F3333);
        DoButton(150, y, 125, 20);
        DoButton(275, y, 235, 20);
    }
}

/*
================
SetTableRow_Special

Gives the table of the matches as many lines as there are matches
================
*/
static void SetTableRow_Special(short x, short y, short w, short h, short TabRow)
{
    SetMenuTableRows(FixturesDisplaying);
}

static DROP_MENU_ITEM WorldCupPopUp[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1550, Func_Group, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1551, Func_Group, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1552, Func_Group, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1553, Func_Group, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1691, Func_Group, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1692, Func_Group, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1693, Func_Group, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1694, Func_Group, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM QualifPopUp[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) PCVar6, Func_Group, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar6[1], Func_Group, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar6[2], Func_Group, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar6[3], Func_Group, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar6[4], Func_Group, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar6[5], Func_Group, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar6[6], Func_Group, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar6[7], Func_Group, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar6[8], Func_Group, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM WCGroupButtons[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 813, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, WorldCupPopUp, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM QualGroupButtons[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 813, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, QualifPopUp, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

static MENU_ITEM GroupTable[] = {
    { M_SPECIAL, { { 150, 0, 360, 20 } }, TableShadedBarSpecial, NULL },
    { M_NUMBER_SPTR, { { 152, 10, ALIGN_LEFT, 2 } }, Var12, NULL },
    { M_TEXT_PTR_CPTR, { { 270, 10, ALIGN_RIGHT, 4 } }, PCVar4, NULL },
    { M_NUMBER_SPTR, { { 300, 10, ALIGN_CENTRE, 2 } }, Var10, NULL },
    { M_NUMBER_SPTR, { { 330, 10, ALIGN_CENTRE, 2 } }, Var5, NULL },
    { M_NUMBER_SPTR, { { 360, 10, ALIGN_CENTRE, 2 } }, Var6, NULL },
    { M_NUMBER_SPTR, { { 390, 10, ALIGN_CENTRE, 2 } }, Var7, NULL },
    { M_NUMBER_SPTR, { { 420, 10, ALIGN_CENTRE, 2 } }, Var8, NULL },
    { M_NUMBER_SPTR, { { 450, 10, ALIGN_CENTRE, 2 } }, Var9, NULL },
    { M_NUMBER_SPTR, { { 480, 10, ALIGN_CENTRE, 2 } }, Var11, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM FixTable[] = {
    { M_SPECIAL, { { 66, 0, 80, 20 } }, TableShadedBarSpecial, NULL },
    { M_SPECIAL, { { 150, 0, 300, 20 } }, TableShadedBarSpecial, NULL },
    { M_TEXT_PTR_CPTR, { { 106, 10, ALIGN_CENTRE, 4 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 270, 10, ALIGN_RIGHT, 4 } }, PCVar2, NULL },
    { M_NUMBER_SPTR, { { 290, 10, ALIGN_RIGHT, 2 } }, Var2, NULL },
    { M_TEXT_SPTR, { { 300, 10, ALIGN_CENTRE, 2 } }, Var4, NULL },
    { M_NUMBER_SPTR, { { 310, 10, ALIGN_LEFT, 2 } }, Var3, NULL },
    { M_TEXT_PTR_CPTR, { { 330, 10, ALIGN_LEFT, 4 } }, PCVar3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM FixTable2[] = {
    { M_SPECIAL, { { 66, 0, 80, 20 } }, TableShadedBarSpecial, NULL },
    { M_SPECIAL, { { 150, 0, 300, 20 } }, TableShadedBarSpecial, NULL },
    { M_TEXT_PTR_CPTR, { { 106, 10, ALIGN_CENTRE, 4 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 270, 10, ALIGN_RIGHT, 4 } }, PCVar2, NULL },
    { M_NUMBER_SPTR, { { 290, 10, ALIGN_RIGHT, 2 } }, Var2, NULL },
    { M_TEXT_SPTR, { { 300, 10, ALIGN_CENTRE, 2 } }, Var4, NULL },
    { M_NUMBER_SPTR, { { 310, 10, ALIGN_LEFT, 2 } }, Var3, NULL },
    { M_TEXT_PTR_CPTR, { { 330, 10, ALIGN_LEFT, 4 } }, PCVar3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN12[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN12, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, PCVar5, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_Background_Special, NULL },
    { M_TEXT_SPTR, { { 300, 70, ALIGN_CENTRE, 0 } }, Var13, NULL },
    { M_TEXT_SPTR, { { 330, 70, ALIGN_CENTRE, 0 } }, &Var13[1], NULL },
    { M_TEXT_SPTR, { { 360, 70, ALIGN_CENTRE, 0 } }, &Var13[2], NULL },
    { M_TEXT_SPTR, { { 390, 70, ALIGN_CENTRE, 0 } }, &Var13[3], NULL },
    { M_TEXT_SPTR, { { 420, 70, ALIGN_CENTRE, 0 } }, &Var13[4], NULL },
    { M_TEXT_SPTR, { { 450, 70, ALIGN_CENTRE, 0 } }, &Var13[5], NULL },
    { M_TEXT_SPTR, { { 480, 70, ALIGN_CENTRE, 0 } }, &Var13[6], NULL },
    { M_TABLE, { { 0, 80, 0, 20 } }, GroupTable, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRow_Special, NULL },
    { M_TABLE_PTR, { { 0, 220, 0, 20 } }, &TablePtr2, NULL },
    { M_TABLE_PTR, { { 0, 60, 0, 20 } }, &TablePtr3, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
