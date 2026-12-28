// m_mn19.c -- the menu for arranging friendly matches

#include "common.h"

static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_FScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_FScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_ArrangeFriendly(HOTSPOT_ITEM *HS_Ptr);
static short Func_PickForFriendly(HOTSPOT_ITEM *HS_Ptr);
static short Func_Prem(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div5(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour5(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour6(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour7(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour8(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour9(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour10(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour11(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour12(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour13(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour14(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour15(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tour16(HOTSPOT_ITEM *HS_Ptr);
static void ShadedSidePanel1(short x, short y, short w, short h, short tabrow);

static DROP_MENU_ITEM LeagueList6[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var8, Func_Prem, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[1], Func_Div1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[2], Func_Div2, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[3], Func_Div3, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[4], Func_Div4, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[5], Func_Div5, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM LeagueList6Ptr[] = {
    { EXMTP_BUTTON_LPTR, { { 65, 457, 507, 20 } }, &Var1[1], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, LeagueList6, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static DROP_MENU_ITEM LeagueList5[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var8, Func_Prem, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[1], Func_Div1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[2], Func_Div2, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[3], Func_Div3, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[4], Func_Div4, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM LeagueList5Ptr[] = {
    { EXMTP_BUTTON_LPTR, { { 65, 457, 507, 20 } }, &Var1[1], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, LeagueList5, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static DROP_MENU_ITEM LeagueList4[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var8, Func_Prem, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[1], Func_Div1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[2], Func_Div2, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[3], Func_Div3, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM LeagueList4Ptr[] = {
    { EXMTP_BUTTON_LPTR, { { 65, 457, 507, 20 } }, &Var1[1], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, LeagueList4, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static DROP_MENU_ITEM LeagueList3[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var8, Func_Prem, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[1], Func_Div1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[2], Func_Div2, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM LeagueList3Ptr[] = {
    { EXMTP_BUTTON_LPTR, { { 65, 457, 507, 20 } }, &Var1[1], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, LeagueList3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static DROP_MENU_ITEM LeagueList2[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var8, Func_Prem, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var8[1], Func_Div1, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM LeagueList2Ptr[] = {
    { EXMTP_BUTTON_LPTR, { { 65, 457, 507, 20 } }, &Var1[1], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, LeagueList2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static short DayNo;
static short BeginDayNo;
static short TheTeamsDisplayed[18][3];
static short FriendlyTeams[250];
static short TeamList[250];
static short TeamListHomeAway[250];
static short DayForFriendly;
static short TeamsInFriendly;
static short FScroll;
static short ArrangeTourFlag;
static short TheDivision;
static short FinalScrollDay;
static short HomeAway;
static short Flag;
static short TeamsDisplayed;
static short CurrentRow;

static DROP_MENU_ITEM TourListBar[];
static MENU_ITEM Menu_Tab2[];
static MENU_ITEM Menu_Tab1[];

/*
================
Init_M_MN19

The menu for arranging friendly matches: eighteen days of the calendar on the left, the teams that are free on the chosen day on the right, and a
list of the nation's divisions at the bottom. In this game PMW_CheckForFixture() is empty and PMW_CheckForFriendlyFixture() is always 0, so what the
calendar shows for a day is left to chance.
================
*/
void Init_M_MN19(void)
{
    short i;
    short j;
    short Slot;
    short num_divs;

    if (IsItNewMenu()) {
        FScroll = 0;
        CurrentRow = -1;
        FinalScrollDay = 0;

        for (i = 0; i < MAX_FIXTURES; i++) {
            if (PMW_GetHomeTeam(i) == ViewSquad || PMW_GetAwayTeam(i) == ViewSquad) {
                if (PMW_GetFixtureDate(i) > FinalScrollDay) {
                    FinalScrollDay = PMW_GetFixtureDate(i);
                }
            }
        }

        Auto_SetUp_Menus(3);
        BeginDayNo = PMW_GetDayNo();
        DayForFriendly = -1;
        FScroll = 0;
        Flag = 0;
        TeamsInFriendly = 0;
        TeamsDisplayed = 0;
        ArrangeTourFlag = 0;
        Var1[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));
        Var1[1] = ShortendLeagueNameText[PMW_GetNationBase()];
        TheDivision = 0;

        HomeAway = 0;
        Var12[0] = 879;
        Var13[0] = 150;
        Var14[0] = 889;

        for (i = 0; i < 250; i++) {
            TeamListHomeAway[i] = rand() % 2;
        }

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown);
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    Var10[0] = 0;

    num_divs = GetNumberOfDivs();
    for (i = 0; i < num_divs; i++) {
        Var8[i] = PMW_GetLeagueName(i);
    }

    Var1[1] = PMW_GetLeagueName(TheDivision);

    DayNo = BeginDayNo + 1;

    for (i = 0; i < 18; i++) {
        PMW_GetFixtureRealDate2(DayNo, &Var2[i], &Var3[i], NULL, PMW_GetSeasonNo() + 2000);
        Var4[i] = (PMW_GetDay() + DayNo) % 7 + 127;
        Var7[i] = 101;
        Slot = PMW_CheckForFixture(ViewSquad, DayNo);
        if (Slot == -1) {
            Slot = PMW_CheckForFriendlyFixture(ViewSquad, DayNo);
        }

        if (DayForFriendly == DayNo) {
            Var11[i] = FCOL_Highlight;
        } else {
            Var11[i] = FCOL_White;
        }

        if (Slot == -1) {
            Var9[i] = 168;
            Var5[i] = -1;
            TheTeamsDisplayed[i][0] = -1;
            TheTeamsDisplayed[i][1] = DayNo;
            TheTeamsDisplayed[i][2] = -1;
        } else {
            if (PMW_GetHomeTeam(Slot) == ViewSquad) {
                Var9[i] = -1;
                Var5[i] = PMW_GetTeamNo(PMW_GetAwayTeam(Slot));
            } else {
                Var9[i] = -1;
                Var5[i] = PMW_GetTeamNo(PMW_GetHomeTeam(Slot));
            }

            TheTeamsDisplayed[i][0] = 1;
            TheTeamsDisplayed[i][1] = DayNo;
            TheTeamsDisplayed[i][2] = PMW_GetCompetition(Slot);
        }

        DayNo++;
    }

    for (i = 0; i < 250; i++) {
        TeamList[i] = -1;
    }

    j = 0;
    TeamsInFriendly = 0;
    for (i = 0; i < 250; i++) {
        if (FriendlyTeams[i] != -1) {
            if (PMW_GetDivision(FriendlyTeams[i]) == TheDivision && PMW_GetNation(FriendlyTeams[i]) == PMW_GetNationBase() &&
                    FriendlyTeams[i] != ViewSquad) {
                TeamList[j] = FriendlyTeams[i];
                j++;
                TeamsInFriendly++;
            }
        }
    }

    for (i = j; i < 250; i++) {
        TeamList[i] = -1;
    }

    if (DayForFriendly != -1) {
        TeamsDisplayed = 0;
        j = 0;
        for (i = 0; i < 18; i++) {
            if (TeamList[i + FScroll] != -1) {
                Var6[j] = PMW_GetTeamNo(TeamList[i + FScroll]);

                if (TeamListHomeAway[i + FScroll] == 1) {
                    Var15[j] = 102;
                } else {
                    Var15[j] = 103;
                }

                j++;
            } else {
                Var6[j] = -1;
            }
        }

        TeamsDisplayed = j;

        if (TeamsDisplayed == 0) {
            Var14[0] = 889;
        } else {
            Var14[0] = -1;
        }
    } else {
        for (i = 0; i < 18; i++) {
            Var6[i] = -1;
            Var14[0] = 889;
        }
    }

    switch (num_divs) {
    case 2:
        TablePtr1 = LeagueList2Ptr;
        break;
    case 3:
        TablePtr1 = LeagueList3Ptr;
        break;
    case 4:
        TablePtr1 = LeagueList4Ptr;
        break;
    case 5:
        TablePtr1 = LeagueList5Ptr;
        break;
    case 6:
        TablePtr1 = LeagueList6Ptr;
        break;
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
Func_FScrollUp

One team further up in the list of available opponents
================
*/
static short Func_FScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    FScroll--;
    if (FScroll < 0) {
        FScroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_FScrollDown

One team further down in the list of available opponents
================
*/
static short Func_FScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    FScroll++;
    if (TeamsInFriendly < FScroll + 14) {
        FScroll = TeamsInFriendly - 14;
    }
    if (FScroll < 0) {
        FScroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollUp

Eighteen days earlier in the calendar, stopping at today
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    short TempDay;

    TempDay = BeginDayNo;
    TempDay -= 18;

    if (TempDay < PMW_GetDayNo()) {
        TempDay = PMW_GetDayNo();
    }

    BeginDayNo = TempDay;
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

Eighteen days later in the calendar, if that doesn't pass the team's last fixture
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    short TempDay;

    TempDay = BeginDayNo;
    TempDay += 18;

    if (TempDay > FinalScrollDay) {
        TempDay = BeginDayNo;
    }

    BeginDayNo = TempDay;
    return MENU_REDRAW;
}

/*
================
Func_ArrangeFriendly

Chooses a day from the calendar and collects the teams of the player's nation that have no match within two days of it. Choosing a day that already
has a match clears the list.
================
*/
static short Func_ArrangeFriendly(HOTSPOT_ITEM *HS_Ptr)
{
    short i;
    short k;
    static int8 team[250];

    k = 0;
    if (HS_Ptr->HS_TabRowNum == CurrentRow) {
        return MENU_NOEXIT;
    }

    CurrentRow = HS_Ptr->HS_TabRowNum;
    FScroll = 0;

    if (TheTeamsDisplayed[HS_Ptr->HS_TabRowNum][0] != -1) {
        DayForFriendly = -1;
        for (i = 0; i < 250; i++) {
            FriendlyTeams[i] = -1;
        }
        TeamsDisplayed = 0;
    } else {
        for (i = 0; i < 250; i++) {
            team[i] = FALSE;
        }
        DayForFriendly = TheTeamsDisplayed[HS_Ptr->HS_TabRowNum][1];

        for (i = 0; i < MAX_FIXTURES; i++) {
            if (abs(PMW_GetFixtureDate(i) - DayForFriendly) < 3) {
                team[PMW_GetHomeTeam(i)] = TRUE;
                team[PMW_GetAwayTeam(i)] = TRUE;
            }
        }

        for (i = 0; i < 250; i++) {
            if (!team[i]) {
                if (PMW_GetNation(i) == PMW_GetNationBase() && i != ViewSquad) {
                    FriendlyTeams[k] = i;
                    k++;
                }
            }
        }

        for (i = k; i < 250; i++) {
            FriendlyTeams[i] = -1;
        }
    }

    return MENU_REDRAW;
}

/*
================
Func_PickForFriendly

Meant to book a friendly match against the selected team on the chosen day. In this game it always ends at the first test, because
PMW_CheckForFriendlyFixture() is always 0, and PMW_StoreFixture() is empty as well.
================
*/
static short Func_PickForFriendly(HOTSPOT_ITEM *HS_Ptr)
{
    short Date;
    short HomeTeam;
    short AwayTeam;

    if (PMW_CheckForFixture(ViewSquad, DayForFriendly) != -1 || PMW_CheckForFriendlyFixture(ViewSquad, DayForFriendly) != -1) {
        return MENU_NOEXIT;
    }

    Date = DayForFriendly;
    if (TeamListHomeAway[HS_Ptr->HS_TabRowNum + FScroll] == 0) {
        HomeTeam = ViewSquad;
        AwayTeam = PMW_FindTeamNo(Var6[HS_Ptr->HS_TabRowNum]);
    } else {
        AwayTeam = ViewSquad;
        HomeTeam = PMW_FindTeamNo(Var6[HS_Ptr->HS_TabRowNum]);
    }

    PMW_StoreFixture(Date, 117, HomeTeam, AwayTeam, 0);
    return MENU_REDRAW;
}

/*
================
Func_Prem

Shows the available opponents from the top division, starting at the top of the list
================
*/
static short Func_Prem(HOTSPOT_ITEM *HS_Ptr)
{
    TheDivision = 0;
    FScroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div1

Shows the available opponents from the second division, starting at the top of the list
================
*/
static short Func_Div1(HOTSPOT_ITEM *HS_Ptr)
{
    TheDivision = 1;
    FScroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div2

Shows the available opponents from the third division, starting at the top of the list
================
*/
static short Func_Div2(HOTSPOT_ITEM *HS_Ptr)
{
    TheDivision = 2;
    FScroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div3

Shows the available opponents from the fourth division, starting at the top of the list
================
*/
static short Func_Div3(HOTSPOT_ITEM *HS_Ptr)
{
    TheDivision = 3;
    FScroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div4

Shows the available opponents from the fifth division, starting at the top of the list
================
*/
static short Func_Div4(HOTSPOT_ITEM *HS_Ptr)
{
    TheDivision = 4;
    FScroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div5

Shows the available opponents from the sixth division, starting at the top of the list
================
*/
static short Func_Div5(HOTSPOT_ITEM *HS_Ptr)
{
    TheDivision = 5;
    FScroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Tour1

Sets up a tour in England if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour1(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, NATION_ENGLAND);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour2

Sets up a tour in France if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour2(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, NATION_FRANCE);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour3

Sets up a tour in Germany if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour3(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, NATION_GERMANY);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour4

Sets up a tour in Spain if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour4(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, NATION_SPAIN);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour5

Sets up a tour in Italy if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour5(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, NATION_ITALY);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour6

Sets up a tour in the Netherlands if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour6(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, NATION_NETHERLANDS);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour7

Sets up a tour in Portugal if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour7(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, NATION_PORTUGAL);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour8

Sets up a tour in Scotland if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour8(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, NATION_SCOTLAND);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour9

Sets up a tour in Sweden if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour9(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, 9);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour10

Sets up a tour in Turkey if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour10(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, 11);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour11

Sets up a tour in Russia if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour11(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, 18);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour12

Sets up a tour in Switzerland if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour12(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, 10);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour13

Sets up a tour in Denmark if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour13(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, 14);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour14

Sets up a tour in Belgium if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour14(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, NATION_BELGIUM);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour15

Sets up a tour in Norway if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour15(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, 15);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Tour16

Sets up a tour in Greece if PMW_CheckTour() allows it, and otherwise shows a message box. In this game PMW_CheckTour() is always 0 and
PMW_SetUpTour() does nothing.
================
*/
static short Func_Tour16(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_CheckTour(ViewSquad)) {
        PMW_SetUpTour(ViewSquad, 12);
    } else {
        DoMessageBox(GetTextAddr(1126), 0);
    }
    return MENU_REDRAW;
}

/*
================
ShadedSidePanel1

Draws the raised panel behind the list of available opponents on the right
================
*/
static void ShadedSidePanel1(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0x1C0730);
    DoColour(4, 0);
    DoButton(330, 70, 268, 360);
}

/*
================
Func_SetNewTabRowNum

Sets how many rows the list of available opponents has, using 14 whenever more than 12 teams are listed
================
*/
void Func_SetNewTabRowNum(short x, short y, short w, short h, short shading)
{
    if (TeamsDisplayed > 12) {
        MenuTableRows = 14;
    } else {
        MenuTableRows = TeamsDisplayed;
    }
}

static DROP_MENU_ITEM TourListBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 772, Func_Tour1, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 773, Func_Tour2, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 774, Func_Tour3, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 775, Func_Tour4, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 776, Func_Tour5, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 777, Func_Tour6, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 778, Func_Tour7, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 779, Func_Tour8, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 780, Func_Tour9, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 781, Func_Tour10, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 782, Func_Tour11, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 783, Func_Tour12, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 784, Func_Tour13, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 785, Func_Tour14, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 786, Func_Tour15, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 787, Func_Tour16, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM Menu_Tab2[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var6, NULL },
    { M_SPECIAL, { { 0, 0, 188, 20 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 188, 20 } }, (void *) -1, Func_PickForFriendly },
    { M_TEXT_SPTR, { { 202, 2, ALIGN_TOPRIGHT, 2 } }, Var15, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab1[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var11, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 100, 2 } }, Var5, NULL },
    { M_SPECIAL, { { 0, 0, 288, 20 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 288, 20 } }, (void *) -1, Func_ArrangeFriendly },
    { M_TEXT_SPTR, { { 6, 10, ALIGN_LEFT, 2 } }, Var4, NULL },
    { M_NUMBER_SPTR, { { 56, 10, ALIGN_RIGHT, 2 } }, Var2, NULL },
    { M_TEXT_SPTR, { { 64, 10, ALIGN_RIGHT, 2 } }, Var7, NULL },
    { M_NUMBER_SPTR, { { 68, 10, ALIGN_LEFT, 2 } }, Var3, NULL },
    { M_TEXT_SPTR, { { 181, 10, ALIGN_CENTRE, 2 } }, Var9, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN19[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN19, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 80, 21, ALIGN_LEFT, 0 } }, Var1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 701, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 0, 0, 640, 480 } }, ShadedSidePanel1, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 0, 0, 640, 480 } }, ShadedSidePanel1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 464, 75, ALIGN_TOP, 0 } }, (void *) 553, NULL },
    { M_TEXT_SPTR, { { 464, 190, ALIGN_TOP, 0 } }, Var14, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE, { { 32, 70, 18, 20 } }, Menu_Tab1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Func_SetNewTabRowNum, NULL },
    { M_TABLE, { { 370, 130, 0, 20 } }, Menu_Tab2, NULL },
    { M_ICON_IMM, { { 464, 110, ALIGN_TOP, 0 } }, (void *) I_Topa, NULL },
    { M_ICON_IMM, { { 464, 410, ALIGN_TOP, 0 } }, (void *) I_Bottoma, NULL },
    { M_HOTSPOT, { { 370, 110, 188, 20 } }, (void *) -1, Func_FScrollUp },
    { M_HOTSPOT, { { 370, 410, 188, 20 } }, (void *) -1, Func_FScrollDown },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
