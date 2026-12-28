// m_mn25.c -- the appointments: the teams without a manager, and the managers who may lose their jobs

#include "common.h"

static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_View_Div1(HOTSPOT_ITEM *HS_Ptr);
static short Func_View_Div2(HOTSPOT_ITEM *HS_Ptr);
static short Func_ViewSquad(HOTSPOT_ITEM *HS_Ptr);
static short Func_ViewSquad2(HOTSPOT_ITEM *HS_Ptr);
static short Func_ClubRecs(HOTSPOT_ITEM *HS_Ptr);
static short Func_Apply(HOTSPOT_ITEM *HS_Ptr);
static short Func_GetTeamRow(DROP_MENU_HEADER *DMHPtr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static void Draw_DisTing(short Startx, short Starty, short Width, short Height, short Tabrow);
static void SpecialGameOver(short xpos, short ypos, short width, short height, short frame);
static void SetTableRowsForInShit(short x, short y, short w, short h, short tabrow);
static void SetTableRowsForAv(short x, short y, short w, short h, short tabrow);

static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };
static MENU_ITEM ScrollTable[] = {
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static short ManagerLessTeams[250];
static short ManagersInShit[4];
static short NoOfManagerLessTeams;
static short NoOfManagersInShit;
static char String1[6][250];
static char String2[4][250];
static char String3[4][250];
static char String4[4][250];
static short TeamLookingAt;
static short Scroll;
static short GameOverFlag;
static short RowInShit;
static short RowAv;

static DROP_MENU_ITEM Options[];
static MENU_ITEM Menu_Tab1[];
static MENU_ITEM Menu_Tab1ForText[];
static MENU_ITEM Menu_Tab2[];

/*
================
SackBestTeam

Sacks the manager of this team, if there is one
================
*/
void SackBestTeam(short bestteam)
{
    if (bestteam >= 0) {
        PMW_SackComputerTeam(bestteam);
    }
}

/*
================
SackManagerForHuman

Looks for a team of the country that would take the player of the game, and sacks the manager of the one with the best reputation. When there is none
the game is over.
================
*/
void SackManagerForHuman(void)
{
    short teamsfound[250];
    short divsize;
    short howmany;
    short bestval;
    short bestindex;
    short i;
    short answer;    // our name: Func_Apply() has it

    PMW_FindTeamsWithNoManager(teamsfound);

    howmany = 0;
    divsize = GetNumberOfDivs();
    for (i = 0; i < 250; i++) {
        if (PMW_GetNation(i) == PMW_GetBase() && PMW_GetDivision(i) < divsize) {
            answer = PMW_ApplyForJob(i, 0);
            if (answer) {
                teamsfound[howmany] = i;
                howmany++;
            }
        }
    }

    if (howmany == 0) {
        GameOverFlag = TRUE;
        DoMessageBox(GetTextAddr(1116), 0);
        DoMessageBox(GetTextAddr(1117), 0);
    }

    bestval = -1;
    bestindex = -1;
    for (i = 0; i < howmany; i++) {
        if (PMW_GetClubReputation(teamsfound[i]) > bestval) {
            bestval = PMW_GetClubReputation(teamsfound[i]);
            bestindex = i;
        }
    }
    SackBestTeam(teamsfound[bestindex]);    // BUG: teamsfound[-1] when none was found
}

/*
================
CheckHeCanSignAtAClub

Makes sure that a team without a manager would take the player of the game
================
*/
void CheckHeCanSignAtAClub(void)
{
    short howmany;
    short i;
    short canhegetjob;
    short answer;    // our name: Func_Apply() has it

    howmany = PMW_FindTeamsWithNoManager(ManagerLessTeams);
    canhegetjob = 0;
    if (howmany == 0) {
        SackManagerForHuman();
    } else {
        for (i = 0; i < howmany; i++) {
            answer = PMW_ApplyForJob(ManagerLessTeams[i], 0);
            if (answer == 1) {
                canhegetjob++;
            }
        }
    }

    if (canhegetjob == 0) {
        SackManagerForHuman();
    }
}

/*
================
Init_M_MN25

The appointments: above the managers who may lose their jobs, below the teams that have no manager, each with its place in the league and its form
================
*/
void Init_M_MN25(void)
{
    short i;

    if (IsItNewMenu()) {
        GameOverFlag = FALSE;
        Scroll = 0;
        if (PMW_GetHumanSackedValue()) {
            Auto_SetUp_Menus(6);
            CheckHeCanSignAtAClub();
        } else {
            Auto_SetUp_Menus(2);
        }

        NoOfManagerLessTeams = PMW_FindTeamsWithNoManager(ManagerLessTeams);
        if (NoOfManagerLessTeams < 6) {
            TablePtr1 = BlankTable;
            SetMenuTableRows(NoOfManagerLessTeams);
        } else {
            TablePtr1 = ScrollTable;
            SetMenuTableRows(6);
        }

        NoOfManagersInShit = PMW_GetManagersInShit(ManagersInShit, 4);

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown);
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    RowAv = 0;
    for (i = 0; i < 6; i++) {
        if (i < NoOfManagerLessTeams) {
            Var3[i] = PMW_GetTeamNo(ManagerLessTeams[i + Scroll]);

            DoColour(3, 3);
            sprintf(String1[i], "%s                      %s",
                    GetTextAddr(PMW_GetLeagueName(GetRealLeagueDiv(ManagerLessTeams[i]))),    // BUG: without Scroll
                    Number2Str(GetRealLeaguePos(ManagerLessTeams[i + Scroll]) + 1));
            sprintf(String3[i], "%s", PMW_GetFormTextForTeam(ManagerLessTeams[i + Scroll]));    // BUG: String3[] has four lines
            RowAv++;
            DoColour(3, 0);
            PCVar1[i] = String1[i];
            PCVar3[i] = String3[i];
            printf("PCVar3 %d\n", String3[i]);
        } else {
            Var2[i] = 0;
            Var3[i] = -1;
            PCVar1[i] = GetTextAddr(-1);
            PCVar3[i] = GetTextAddr(-1);
        }
    }

    RowInShit = 0;
    for (i = 0; i < 4; i++) {
        if (i < NoOfManagersInShit) {
            Var5[i] = PMW_GetTeamNo(ManagersInShit[i]);
            Var6[i] = PMW_GetPlayerNameNo(PMW_FindManager(ManagersInShit[i]));

            DoColour(3, 3);
            sprintf(String2[i], "%s  %s", GetTextAddr(PMW_GetLeagueName(GetRealLeagueDiv(ManagersInShit[i]))),
                    Number2Str(GetRealLeaguePos(ManagersInShit[i]) + 1));
            sprintf(String4[i], "%s", PMW_GetFormTextForTeam(ManagersInShit[i]));
            RowInShit++;
            DoColour(3, 0);
            PCVar2[i] = String2[i];
            PCVar4[i] = String4[i];
            printf("PCVar4 %d\n", String4[i]);
        } else {
            Var4[i] = 0;
            Var5[i] = -1;
            Var6[i] = -1;
            PCVar2[i] = GetTextAddr(-1);
            PCVar4[i] = GetTextAddr(-1);
        }
    }
}

/*
================
Func_Done

Back to the main menu, unless the player of the game was sacked and has no team
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_GetHumanSackedValue()) {
        DoMessageBox(GetTextAddr(1165), 0);
        return MENU_NOEXIT;
    }
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_View_Div1

Shows the table of the team without a manager on this line
================
*/
static short Func_View_Div1(HOTSPOT_ITEM *HS_Ptr)
{
    if (ManagerLessTeams[Scroll + HS_Ptr->HS_TabRowNum] != 255) {
        GoneFromAppointments = TRUE;
        ViewSquadforMN11 = ManagerLessTeams[Scroll + HS_Ptr->HS_TabRowNum];
        MN11Division = PMW_GetDivision(ManagerLessTeams[Scroll + HS_Ptr->HS_TabRowNum]);
        ViewSquad = ManagerLessTeams[Scroll + HS_Ptr->HS_TabRowNum];
        MenuCameFrom = MenuOption;
        MenuOption = MENU_M_MN11;
        return MENU_EXIT;
    }
    return MENU_NOEXIT;
}

/*
================
Func_View_Div2

Shows the table of the team in trouble on this line
================
*/
static short Func_View_Div2(HOTSPOT_ITEM *HS_Ptr)
{
    if (ManagersInShit[HS_Ptr->HS_TabRowNum] != 255) {
        GoneFromAppointments = TRUE;
        ViewSquadforMN11 = ManagersInShit[HS_Ptr->HS_TabRowNum];
        MN11Division = PMW_GetDivision(ManagersInShit[HS_Ptr->HS_TabRowNum]);
        ViewSquad = ManagersInShit[HS_Ptr->HS_TabRowNum];
        MenuCameFrom = MenuOption;
        MenuOption = MENU_M_MN11;
        return MENU_EXIT;
    }
    return MENU_NOEXIT;
}

/*
================
Func_ViewSquad

Shows the squad of the team that the menu was opened for
================
*/
static short Func_ViewSquad(HOTSPOT_ITEM *HS_Ptr)
{
    if (ManagerLessTeams[Scroll + HS_Ptr->HS_TabRowNum] != 255) {
        GoneFromAppointments = TRUE;
        ViewSquad = TeamLookingAt;
        MenuOption = MENU_M_MN7;
        SquadMenu_CameFrom = MENU_M_MN25;
        return MENU_EXIT;
    }
    return MENU_NOEXIT;
}

/*
================
Func_ViewSquad2

Shows the squad of the team in trouble on this line
================
*/
static short Func_ViewSquad2(HOTSPOT_ITEM *HS_Ptr)
{
    if (ManagersInShit[HS_Ptr->HS_TabRowNum] != -1) {
        GoneFromAppointments = TRUE;
        ViewSquad = ManagersInShit[HS_Ptr->HS_TabRowNum];
        MenuOption = MENU_M_MN7;
        SquadMenu_CameFrom = MENU_M_MN25;
        return MENU_EXIT;
    }
    return MENU_NOEXIT;
}

/*
================
Func_ClubRecs

Shows the records of the team that the menu was opened for
================
*/
static short Func_ClubRecs(HOTSPOT_ITEM *HS_Ptr)
{
    GoneFromAppointments = TRUE;
    ViewSquad = TeamLookingAt;
    MenuOption = MENU_M_MN36;
    return MENU_EXIT;
}

/*
================
Func_Apply

Applies for the team that the menu was opened for. When the game is over it starts again.
================
*/
static short Func_Apply(HOTSPOT_ITEM *HS_Ptr)
{
    short answer;

    if (GameOverFlag == TRUE) {
        MenuOption = MENU_M_MN23;
        return MENU_EXIT;
    }
    if (TeamLookingAt == -1) {
        return MENU_REDRAW;
    }
    if (PMW_GetHumanSackedValue() == 0) {
        answer = PMW_ApplyForJob(TeamLookingAt, 20);
    } else {
        answer = PMW_ApplyForJob(TeamLookingAt, 0);
    }
    if (answer == 0) {
        DoMessageBox(GetTextAddr(1118), 0);
    } else {
        if (answer == 1) {
            DoMessageBox(GetTextAddr(1119), 0);
            GoneFromAppointments = TRUE;
            MenuOption = MENU_W_MN1;
            ViewSquad = TeamLookingAt;
            return MENU_EXIT;
        }
        DoMessageBox(GetTextAddr(1120), 0);
    }
    TeamLookingAt = -1;
    return MENU_EXIT;
}

/*
================
Func_GetTeamRow

Notes the team on whose line the menu was opened. A line without a team has no menu.
================
*/
static short Func_GetTeamRow(DROP_MENU_HEADER *DMHPtr)
{
    if (ManagerLessTeams[((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->HS_TabRowNum + Scroll] != -1) {
        TeamLookingAt = ManagerLessTeams[((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->HS_TabRowNum + Scroll];
        return MENU_DDM_STAY;
    }
    return MENU_DDM_REDRAW;
}

/*
================
Func_ScrollUp

Scrolls up by a line
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll--;
    if (Scroll < 0) {
        Scroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

Scrolls down by a line, but not past the last team
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll++;
    if (NoOfManagerLessTeams < Scroll + 6) {
        Scroll--;
    }
    return MENU_REDRAW;
}

/*
================
Draw_DisTing

The dark box behind the two titles
================
*/
static void Draw_DisTing(short Startx, short Starty, short Width, short Height, short Tabrow)
{
    DoColour(2, 0);
    DoTransFill(Startx, Starty, Width, Height, 50);
}

/*
================
SpecialGameOver

An animation that ends the menu when the game is over
================
*/
static void SpecialGameOver(short xpos, short ypos, short width, short height, short frame)
{
    if (GameOverFlag == TRUE) {
        MenuOption = MENU_M_MN23;
        ForceReturnValue(MENU_EXIT);
    }
}

/*
================
SetTableRowsForInShit

The number of lines of the upper list
================
*/
static void SetTableRowsForInShit(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(RowInShit);
}

/*
================
SetTableRowsForAv

The number of lines of the lower list
================
*/
static void SetTableRowsForAv(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(RowAv);
}

SPECIAL_ANIMATION GameOverSpecialAnim = { 2, 1, SpecialGameOver };

static DROP_MENU_ITEM Options[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_GetTeamRow },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 29, Func_ViewSquad, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1213, Func_ClubRecs, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 790, Func_Apply, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM Menu_Tab1[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

static MENU_ITEM Menu_Tab1ForText[] = {
    { M_SPECIAL, { { 0, 0, 576, 26 } }, TableShadedBarSpecial, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var3, NULL },
    { M_SPECIAL, { { 0, 0, 186, 26 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 186, 26 } }, (void *) -1, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, Options, NULL },
    { EXMTP_BUTTON_IMM, { { 188, 0, 186, 26 } }, (void *) -1, Func_View_Div1 },
    { M_TEXT_PTR_CPTR, { { 281, 5, ALIGN_TOP, 4 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 510, 5, ALIGN_TOPRIGHT, 4 } }, PCVar3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab2[] = {
    { M_SPECIAL, { { 0, 0, 576, 26 } }, TableShadedBarSpecial, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var5, NULL },
    { M_SPECIAL, { { 0, 0, 186, 26 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 186, 26 } }, (void *) -1, Func_ViewSquad2 },
    { EXMTP_BUTTON_IMM, { { 188, 0, 186, 26 } }, (void *) -1, Func_View_Div2 },
    { M_TEXT_SPTR, { { 281, 5, ALIGN_TOP, 2 } }, Var6, NULL },
    { M_TEXT_PTR_CPTR, { { 380, 5, ALIGN_TOPLEFT, 4 } }, PCVar2, NULL },
    { M_TEXT_PTR_CPTR, { { 565, 5, ALIGN_TOPRIGHT, 4 } }, PCVar4, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN25[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN25, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1690, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_SPECIAL, { { 195, 87, 250, 30 } }, Draw_DisTing, NULL },
    { M_TEXT_IMM, { { 320, 102, ALIGN_CENTRE, 0 } }, (void *) 1689, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowsForAv, NULL },
    { M_TABLE, { { 32, 263, 0, 26 } }, Menu_Tab1, NULL },
    { M_TABLE, { { 32, 263, 0, 26 } }, Menu_Tab1ForText, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_SPECIAL, { { 195, 230, 250, 30 } }, Draw_DisTing, NULL },
    { M_TEXT_IMM, { { 320, 245, ALIGN_CENTRE, 0 } }, (void *) 791, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowsForInShit, NULL },
    { M_TABLE, { { 32, 118, 0, 26 } }, Menu_Tab2, NULL },
    { M_ANIMATION, { { 0, 0, 0, 0 } }, &GameOverSpecialAnim, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
