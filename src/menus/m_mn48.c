// m_mn48.c -- the groups of the Champions League: the table and the results of one group

#include "common.h"

static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_BackGroup(HOTSPOT_ITEM *HS_Ptr);
static short Func_NextGroup(HOTSPOT_ITEM *HS_Ptr);
static short Func_ViewSquad(HOTSPOT_ITEM *HS_Ptr);
static short Func_ViewSquadHome(HOTSPOT_ITEM *HS_Ptr);
static short Func_ViewSquadAway(HOTSPOT_ITEM *HS_Ptr);
static short Func_StageChange(HOTSPOT_ITEM *HS_Ptr);
static short Func_StageChange2(HOTSPOT_ITEM *HS_Ptr);

static MENU_ITEM Menu_Tab1[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var1, NULL },
    { M_SPECIAL, { { 0, 0, 162, 20 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 162, 20 } }, (void *) -1, Func_ViewSquad },
    { M_NUMBER_SPTR, { { 200, 2, ALIGN_TOP, 2 } }, &Var1[4], NULL },
    { M_NUMBER_SPTR, { { 235, 2, ALIGN_TOP, 2 } }, &Var1[8], NULL },
    { M_NUMBER_SPTR, { { 270, 2, ALIGN_TOP, 2 } }, &Var1[12], NULL },
    { M_NUMBER_SPTR, { { 305, 2, ALIGN_TOP, 2 } }, &Var1[16], NULL },
    { M_NUMBER_SPTR, { { 340, 2, ALIGN_TOP, 2 } }, &Var1[20], NULL },
    { M_NUMBER_SPTR, { { 375, 2, ALIGN_TOP, 2 } }, &Var1[24], NULL },
    { M_NUMBER_SPTR, { { 410, 2, ALIGN_TOP, 2 } }, &Var1[28], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM Menu_Tab3[] = {
    { M_SPECIAL, { { 0, 0, 440, 20 } }, TableShadedBarSpecial, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM Menu_Tab2[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_SPECIAL, { { 0, 0, 162, 20 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 162, 20 } }, (void *) -1, Func_ViewSquadHome },
    { M_TEXT_PTR_CPTR, { { 164, 2, ALIGN_TOPLEFT, 4 } }, PCVar1, NULL },
    { M_NUMBER_SPTR, { { 260, 2, ALIGN_TOPRIGHT, 2 } }, Var3, NULL },
    { M_TEXT_SPTR, { { 280, 2, ALIGN_TOP, 2 } }, Var6, NULL },
    { M_NUMBER_SPTR, { { 300, 2, ALIGN_TOPLEFT, 2 } }, Var4, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var5, NULL },
    { M_SPECIAL, { { 398, 0, 162, 20 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 398, 162, 20, -1 } }, Func_ViewSquadAway, NULL },    // BUG: the y is left out, and the rest has moved up
    { M_TEXT_PTR_CPTR, { { 396, 2, ALIGN_TOPRIGHT, 4 } }, PCVar2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM Menu_Tab4[] = {
    { M_SPECIAL, { { 0, 0, 560, 20 } }, TableShadedBarSpecial, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static short Group;
ChampFixturesT Fixtures[12];
static TeamsInfoShitT TeamInfoShit[4];
static short LeagueOrder[4];
static short GroupStage;

/*
================
Init_M_MN48

Works out the table of the chosen group from its matches so far, puts its four teams in order, and lists the group's twelve matches. The boxes stay empty until
the groups of the stage are drawn.
================
*/
void Init_M_MN48(void)
{
    static char PosDivInfo[12][15];
    static char PosDivInfo2[12][15];
    short Flag;
    short i;
    short j;
    short FixtureCounter;
    short Index;    // our name

    if (IsItNewMenu()) {
        Auto_SetUp_Menus(2);
        Group = 0;
        GroupStage = 0;
        EmployButton(BUTTON_R2 | BUTTON_LEFT, Func_BackGroup);
        EmployButton(BUTTON_R2 | BUTTON_RIGHT, Func_NextGroup);
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    if (GroupStage == 1) {
        Var8[0] = FCOL_White;
        Var8[1] = FCOL_Highlight;
    } else {
        Var8[0] = FCOL_Highlight;
        Var8[1] = FCOL_White;
    }

    if (PMW_GetChampionsLeagueTeam(0, 0, GroupStage) != -1) {
        for (i = 0; i < 4; i++) {
            TeamInfoShit[i].Team = PMW_GetChampionsLeagueTeam(i, Group, GroupStage);
            TeamInfoShit[i].Won = 0;
            TeamInfoShit[i].Draw = 0;
            TeamInfoShit[i].Lost = 0;
            TeamInfoShit[i].F = 0;
            TeamInfoShit[i].A = 0;
            TeamInfoShit[i].Pts = 0;
        }

        Flag = FALSE;
        FixtureCounter = 0;
        for (i = 0, Index = 0; i < MAX_FIXTURES; i++) {
            if (PMW_GetCompetition(i) == GroupStage + 101) {
                FixtureCounter++;
                for (j = 0; j < 4; j++) {
                    if (PMW_GetHomeTeam(i) == TeamInfoShit[j].Team) {
                        Fixtures[Index].HomeTeam = TeamInfoShit[j].Team;
                        Fixtures[Index].AwayTeam = PMW_GetAwayTeam(i);
                        Flag = TRUE;
                        if (PMW_GetDayNo() > PMW_GetFixtureDate(i)) {
                            Fixtures[Index].HomeScore = PMW_GetHomeScore(i);
                            Fixtures[Index].AwayScore = PMW_GetAwayScore(i);
                            if (Fixtures[Index].HomeScore > Fixtures[Index].AwayScore) {
                                TeamInfoShit[j].Won++;
                                TeamInfoShit[j].Pts += 3;
                            } else if (Fixtures[Index].HomeScore == Fixtures[Index].AwayScore) {
                                TeamInfoShit[j].Draw++;
                                TeamInfoShit[j].Pts++;
                            } else {
                                TeamInfoShit[j].Lost++;
                            }
                            TeamInfoShit[j].F += Fixtures[Index].HomeScore;
                            TeamInfoShit[j].A += Fixtures[Index].AwayScore;
                        } else {
                            Fixtures[Index].HomeScore = -32768;
                            Fixtures[Index].AwayScore = -32768;
                        }
                    } else if (PMW_GetAwayTeam(i) == TeamInfoShit[j].Team) {
                        Flag = TRUE;
                        Fixtures[Index].HomeTeam = PMW_GetHomeTeam(i);
                        Fixtures[Index].AwayTeam = TeamInfoShit[j].Team;
                        if (PMW_GetDayNo() > PMW_GetFixtureDate(i)) {
                            Fixtures[Index].HomeScore = PMW_GetHomeScore(i);
                            Fixtures[Index].AwayScore = PMW_GetAwayScore(i);
                            if (Fixtures[Index].HomeScore < Fixtures[Index].AwayScore) {
                                TeamInfoShit[j].Won++;
                                TeamInfoShit[j].Pts += 3;
                            } else if (Fixtures[Index].HomeScore == Fixtures[Index].AwayScore) {
                                TeamInfoShit[j].Draw++;
                                TeamInfoShit[j].Pts++;
                            } else {
                                TeamInfoShit[j].Lost++;
                            }
                            TeamInfoShit[j].F += Fixtures[Index].AwayScore;
                            TeamInfoShit[j].A += Fixtures[Index].HomeScore;
                        } else {
                            Fixtures[Index].HomeScore = -32768;
                            Fixtures[Index].AwayScore = -32768;
                        }
                    }
                }

                if (Flag == TRUE) {
                    Index++;
                    Flag = FALSE;
                }
            }
        }
    }

    Var7[0] = PMW_GetGroupTextNo(Group);
    if (PMW_GetChampionsLeagueTeam(0, 0, GroupStage) != -1) {
        Var7[1] = -1;

        for (i = 0; i < 4; i++) {
            LeagueOrder[i] = i;
        }

        for (j = 0; j < 3; j++) {
            for (i = 0; i < 3; i++) {
                if (TeamInfoShit[LeagueOrder[i]].Pts < TeamInfoShit[LeagueOrder[i + 1]].Pts) {
                    short Temp;    // our name

                    Temp = LeagueOrder[i];
                    LeagueOrder[i] = LeagueOrder[i + 1];
                    LeagueOrder[i + 1] = Temp;
                } else if (TeamInfoShit[LeagueOrder[i]].Pts == TeamInfoShit[LeagueOrder[i + 1]].Pts) {
                    short DiffA;
                    short DiffB;
                    short Temp;    // our name

                    DiffA = TeamInfoShit[LeagueOrder[i]].F - TeamInfoShit[LeagueOrder[i]].A;
                    DiffB = TeamInfoShit[LeagueOrder[i + 1]].F - TeamInfoShit[LeagueOrder[i + 1]].A;
                    if (DiffA < DiffB) {
                        Temp = LeagueOrder[i];
                        LeagueOrder[i] = LeagueOrder[i + 1];
                        LeagueOrder[i + 1] = Temp;
                    } else if (DiffA == DiffB) {
                        if (TeamInfoShit[LeagueOrder[i]].F < TeamInfoShit[LeagueOrder[i + 1]].F) {
                            Temp = LeagueOrder[i];
                            LeagueOrder[i] = LeagueOrder[i + 1];
                            LeagueOrder[i + 1] = Temp;
                        }
                    }
                }
            }
        }

        for (i = 0; i < 4; i++) {
            Var1[i] = PMW_GetTeamNo(TeamInfoShit[LeagueOrder[i]].Team);
            Var1[i + 4] = TeamInfoShit[LeagueOrder[i]].Won + TeamInfoShit[LeagueOrder[i]].Draw + TeamInfoShit[LeagueOrder[i]].Lost;
            Var1[i + 8] = TeamInfoShit[LeagueOrder[i]].Won;
            Var1[i + 12] = TeamInfoShit[LeagueOrder[i]].Draw;
            Var1[i + 16] = TeamInfoShit[LeagueOrder[i]].Lost;
            Var1[i + 20] = TeamInfoShit[LeagueOrder[i]].F;
            Var1[i + 24] = TeamInfoShit[LeagueOrder[i]].A;
            Var1[i + 28] = TeamInfoShit[LeagueOrder[i]].Pts;
        }
        TablePtr1 = Menu_Tab1;

        for (i = 0; i < 12; i++) {
            if (FixtureCounter > 0) {
                Var2[i] = PMW_GetTeamNo(Fixtures[i].HomeTeam);
                Var3[i] = Fixtures[i].HomeScore;
                Var4[i] = Fixtures[i].AwayScore;
                Var5[i] = PMW_GetTeamNo(Fixtures[i].AwayTeam);
                if (Fixtures[i].HomeScore == -32768) {
                    Var6[i] = 152;
                } else {
                    Var6[i] = 125;
                }
                sprintf(PosDivInfo[i], "(%s)", GetTextAddr(PMW_GetNation(Fixtures[i].HomeTeam) + 500));
                PCVar1[i] = PosDivInfo[i];
                sprintf(PosDivInfo2[i], "(%s)", GetTextAddr(PMW_GetNation(Fixtures[i].AwayTeam) + 500));
                PCVar2[i] = PosDivInfo2[i];
                TablePtr2 = Menu_Tab2;
            } else {
                Var2[i] = -1;
                Var3[i] = -32768;
                Var4[i] = -32768;
                Var5[i] = -1;
                Var6[i] = -1;
                PCVar1[i] = "";
                PCVar2[i] = "";
                TablePtr2 = EmptyTable;
            }
        }
    } else {
        Var7[1] = 159;
        for (i = 0; i < 4; i++) {
            Var1[i] = -1;
            Var1[i + 4] = -32768;
            Var1[i + 8] = -32768;
            Var1[i + 12] = -32768;
            Var1[i + 16] = -32768;
            Var1[i + 20] = -32768;
            Var1[i + 24] = -32768;
            Var1[i + 28] = -32768;
        }
        TablePtr1 = EmptyTable;

        for (i = 0; i < 12; i++) {
            Var2[i] = -1;
            Var3[i] = -32768;
            Var4[i] = -32768;
            Var5[i] = -1;
            Var6[i] = -1;
            PCVar1[i] = "";
            PCVar2[i] = "";
        }
        TablePtr2 = EmptyTable;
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
    return MENU_EXIT;
}

/*
================
Func_BackGroup

The group before this one
================
*/
static short Func_BackGroup(HOTSPOT_ITEM *HS_Ptr)
{
    Group--;
    if (Group < 0) {
        Group = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_NextGroup

The next group: there are eight in the first stage and four in the second
================
*/
static short Func_NextGroup(HOTSPOT_ITEM *HS_Ptr)
{
    Group++;
    if (GroupStage == 0) {
        if (Group > 7) {
            Group = 7;
        }
    } else if (Group > 3) {
        Group = 3;
    }
    return MENU_REDRAW;
}

/*
================
Func_ViewSquad

The squad of a team in the table
================
*/
static short Func_ViewSquad(HOTSPOT_ITEM *HS_Ptr)
{
    if (TeamInfoShit[LeagueOrder[HS_Ptr->HS_TabRowNum]].Team != -1) {
        ViewSquad = TeamInfoShit[LeagueOrder[HS_Ptr->HS_TabRowNum]].Team;
        MenuOption = 2;
        SquadMenu_CameFrom = MENU_M_MN48;
        return MENU_EXIT;
    }
    return MENU_NOEXIT;
}

/*
================
Func_ViewSquadHome

The squad of the home team of a match
================
*/
static short Func_ViewSquadHome(HOTSPOT_ITEM *HS_Ptr)
{
    if (Fixtures[HS_Ptr->HS_TabRowNum].HomeTeam != -1) {
        ViewSquad = Fixtures[HS_Ptr->HS_TabRowNum].HomeTeam;
        MenuOption = 2;
        SquadMenu_CameFrom = MENU_M_MN48;
        return MENU_EXIT;
    }
    return MENU_NOEXIT;
}

/*
================
Func_ViewSquadAway

The squad of the visitors of a match
================
*/
static short Func_ViewSquadAway(HOTSPOT_ITEM *HS_Ptr)
{
    if (Fixtures[HS_Ptr->HS_TabRowNum].AwayTeam != -1) {
        ViewSquad = Fixtures[HS_Ptr->HS_TabRowNum].AwayTeam;
        MenuOption = 2;
        SquadMenu_CameFrom = MENU_M_MN48;
        return MENU_EXIT;
    }
    return MENU_NOEXIT;
}

/*
================
Func_StageChange

Shows the groups of the first stage
================
*/
static short Func_StageChange(HOTSPOT_ITEM *HS_Ptr)
{
    Group = 0;
    GroupStage = 0;
    return MENU_REDRAW;
}

/*
================
Func_StageChange2

Shows the groups of the second stage
================
*/
static short Func_StageChange2(HOTSPOT_ITEM *HS_Ptr)
{
    Group = 0;
    GroupStage = 1;
    return MENU_REDRAW;
}

MENU_ITEM Menu_M_MN48[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN48, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 110, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_SPECIAL, { { 100, 95, 440, 80 } }, Draw_OutlineSpecial, NULL },
    { M_SPECIAL, { { 40, 191, 560, 240 } }, Draw_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 240, 65, ALIGN_TOPRIGHT, 0 } }, Var7, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 300, 74, ALIGN_TOP, 0 } }, (void *) 137, NULL },
    { M_TEXT_IMM, { { 335, 74, ALIGN_TOP, 0 } }, (void *) 138, NULL },
    { M_TEXT_IMM, { { 370, 74, ALIGN_TOP, 0 } }, (void *) 139, NULL },
    { M_TEXT_IMM, { { 405, 74, ALIGN_TOP, 0 } }, (void *) 140, NULL },
    { M_TEXT_IMM, { { 440, 74, ALIGN_TOP, 0 } }, (void *) 141, NULL },
    { M_TEXT_IMM, { { 475, 74, ALIGN_TOP, 0 } }, (void *) 142, NULL },
    { M_TEXT_IMM, { { 510, 74, ALIGN_TOP, 0 } }, (void *) 143, NULL },
    { M_TABLE, { { 100, 95, 4, 20 } }, Menu_Tab3, NULL },
    { M_TABLE_PTR, { { 100, 95, 4, 20 } }, &TablePtr1, NULL },
    { M_TABLE, { { 40, 191, 12, 20 } }, Menu_Tab4, NULL },
    { M_TABLE_PTR, { { 40, 191, 12, 20 } }, &TablePtr2, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var8, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 234, 20 } }, (void *) 1369, Func_StageChange },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var8[1], NULL },
    { EXMTP_BUTTON_IMM, { { 337, 457, 234, 20 } }, (void *) 1370, Func_StageChange2 },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 320, 311, ALIGN_CENTRE, 0 } }, &Var7[1], NULL },
    { M_HOTSPOT, { { 310, 450, 8, 20 } }, (void *) -1, Func_BackGroup },
    { M_HOTSPOT, { { 322, 450, 8, 20 } }, (void *) -1, Func_NextGroup },
    { M_ICON_IMM, { { 320, 446, ALIGN_TOP, 2 } }, (void *) I_SCROLLLR, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
