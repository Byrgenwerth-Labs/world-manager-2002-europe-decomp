// m_mn14.c -- the lists of managers and clubs sorted by their reputation

#include "common.h"

static short Func_ScrollUp1(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_View_Division(HOTSPOT_ITEM *HS_Ptr);
static short Func_ManagerHistory(HOTSPOT_ITEM *HS_Ptr);

static short AmountInList;
static short Scroll;
static short TheList[250];

static MENU_ITEM Manager_Rep[];
static MENU_ITEM Club_Rep[];

/*
================
Init_M_MN14

The managers (MENU_M_MN14_2) or the clubs (MENU_M_MN14) of the player's nation, sorted by reputation, 18 on a page. GetClubReputation() is always 0 in
this game, so the list of clubs stays empty and that of managers has at most the player himself.
================
*/
void Init_M_MN14(void)
{
    short i;
    short j;
    short Temp;
    short human_team;
    short num_divs;
    short temp1;
    short temp2;
    static char String1[18][30];
    static char String2[18][30];

    human_team = PMW_FindHumanTeam();
    PMW_GetNation(human_team);    // nothing uses the result
    num_divs = PMW_GetNumberOfDivisions();

    if (IsItNewMenu()) {
        Auto_SetUp_Menus(2);
        AmountInList = 0;
        Scroll = 0;

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp1);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown1);
        EmployButton(BUTTON_TRIANGLE, Func_Done);

        if (MenuOption == MENU_M_MN14_2) {
            Var1[0] = 1834;
            AmountInList = 0;

            for (i = 0; i < 250; i++) {
                TheList[i] = -1;
            }

            if (PMW_FindManager(PMW_FindHumanTeam()) != 1) {
                TheList[AmountInList] = PMW_FindManager(PMW_FindHumanTeam());
                AmountInList++;
            }

            for (i = 2; i < ACTIVE_PLAYERS; i++) {
                if (GetClubReputation(PMW_GetClub(i)) == 0) {
                    continue;
                }
                if (PMW_GetManager(i) || PMW_GetPManager(i)) {
                    if (GetRealLeagueDiv(PMW_GetClub(i)) < PMW_GetNumberOfDivisions()) {
                        if (PMW_GetClub(i) < 250) {
                            if (PMW_GetNation(PMW_GetClub(i)) == PMW_GetNationBase()) {
                                if (PMW_FindManager(PMW_GetClub(i)) == i) {
                                    TheList[AmountInList] = i;
                                    AmountInList++;
                                }
                            }
                        }
                    }
                }
            }

            for (i = 0; i < AmountInList; i++) {
                for (j = 0; j < AmountInList - 1; j++) {
                    if (PMW_GetPManager(TheList[i])) {
                        if (PMW_GetClub(TheList[i]) != human_team) {
                            temp1 = PMW_GetReputation(TheList[i]) / 4;
                        }
                    } else {
                        temp1 = PMW_GetReputation(TheList[i]);
                    }

                    if (PMW_GetPManager(TheList[j])) {
                        if (PMW_GetClub(TheList[j]) != human_team) {
                            temp2 = PMW_GetReputation(TheList[j]) / 4;
                        }
                    } else {
                        temp2 = PMW_GetReputation(TheList[j]);
                    }

                    if (temp2 < temp1) {
                        Temp = TheList[i];
                        TheList[i] = TheList[j];
                        TheList[j] = Temp;
                    }
                }
            }
        } else if (MenuOption == MENU_M_MN14) {
            AmountInList = 0;

            for (i = 0; i < 250; i++) {
                TheList[i] = -1;
            }

            Var1[0] = 1833;

            for (i = 0; i < 250; i++) {
                if (GetClubReputation(i) == 0) {
                    continue;
                }
                if (PMW_GetTeamNo(i) != TEAM_NONE) {
                    if (PMW_GetNation(i) == PMW_GetNation(PMW_FindHumanTeam())) {
                        if (GetRealLeagueDiv(i) < num_divs && GetRealLeagueDiv(i) < 4) {
                            TheList[AmountInList] = i;
                            AmountInList++;
                        }
                    }
                }
            }

            if (AmountInList > 1) {
                for (i = 0; i < AmountInList; i++) {
                    for (j = 0; j < AmountInList - 1; j++) {
                        if (PMW_GetClubReputation(TheList[j]) < PMW_GetClubReputation(TheList[i])) {
                            Temp = TheList[i];
                            TheList[i] = TheList[j];
                            TheList[j] = Temp;
                        }
                    }
                }
            }
        }
    }

    if (MenuOption == MENU_M_MN14_2) {
        TablePtr1 = Manager_Rep;

        for (i = 0; i < 18; i++) {
            Var3[i] = -1;
            Var6[i] = -1;
            PCVar2[i] = GetTextAddr(-1);
            PCVar1[i] = GetTextAddr(-1);
        }

        for (i = 0; i < 18; i++) {
            if (TheList[i] != -1) {
                if (PMW_GetClubControl(PMW_GetClub(TheList[i + Scroll])) != 0) {
                    Var2[i] = FCOL_Highlight;
                } else {
                    Var2[i] = FCOL_White;
                }
                sprintf(String1[i], "%d.", i + 1 + Scroll);
                PCVar1[i] = String1[i];
                Var3[i] = PMW_GetPlayerNameNo(TheList[i + Scroll]);
                Var14[i] = PMW_GetReputation(TheList[i + Scroll]);

                if (PMW_GetClub(TheList[i + Scroll]) != TEAM_NONE) {
                    Temp = PMW_GetLeagueName(GetRealLeagueDiv(PMW_GetClub(TheList[i + Scroll])));
                    sprintf(String2[i], "(%s)", GetTextAddr(Temp));
                    PCVar2[i] = String2[i];
                    Var6[i] = PMW_GetTeamNo(PMW_GetClub(TheList[i + Scroll]));
                } else {
                    Var3[i] = -1;
                    Var6[i] = 2625;
                    PCVar2[i] = GetTextAddr(-1);
                    PCVar1[i] = GetTextAddr(-1);
                }
            }
        }
    } else if (MenuOption == MENU_M_MN14) {
        TablePtr1 = Club_Rep;

        for (i = 0; i < 18; i++) {
            Var3[i] = -1;
            Var6[i] = -1;
            PCVar2[i] = GetTextAddr(-1);
            PCVar1[i] = GetTextAddr(-1);
        }

        for (i = 0; i < 18; i++) {
            if (TheList[i] != -1) {
                if (PMW_GetClubControl(TheList[i + Scroll]) != 0) {
                    Var2[i] = FCOL_Highlight;
                } else {
                    Var2[i] = FCOL_White;
                }
                sprintf(String1[i], "%d.", i + 1 + Scroll);
                PCVar1[i] = String1[i];
                Var6[i] = PMW_GetTeamNo(TheList[i + Scroll]);
                Temp = PMW_GetLeagueName(PMW_GetDivision(TheList[i + Scroll]));
                if (Temp != -1) {
                    sprintf(String2[i], "%s", GetTextAddr(Temp));
                    PCVar2[i] = String2[i];
                } else {
                    Var3[i] = -1;
                    Var6[i] = -1;
                    PCVar2[i] = GetTextAddr(-1);
                    PCVar1[i] = GetTextAddr(-1);
                }
                Var5[i] = PMW_GetClubReputation(TheList[i + Scroll]);
            }
        }
    }
}

/*
================
Func_ScrollUp1

Back by 17 lines
================
*/
static short Func_ScrollUp1(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll -= 17;
    if (Scroll < 0) {
        Scroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown1

On by 17 lines
================
*/
static short Func_ScrollDown1(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll += 17;
    if (AmountInList < Scroll + 18) {
        Scroll = AmountInList - 18;    // BUG: less than 0 when the list has fewer than 18 lines
    }
    return MENU_REDRAW;
}

/*
================
Func_Done

Back to the main menu
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MN11Division = -1;
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_View_Division

The table of the league in which the chosen club, or that of the chosen manager, plays
================
*/
static short Func_View_Division(HOTSPOT_ITEM *HS_Ptr)
{
    if (MenuOption == MENU_M_MN14) {
        if (TheList[Scroll + HS_Ptr->HS_TabRowNum] != TEAM_NONE) {
            ViewSquadforMN11 = TheList[Scroll + HS_Ptr->HS_TabRowNum];
            ViewSquad = TheList[Scroll + HS_Ptr->HS_TabRowNum];
            MN11Division = GetRealLeagueDiv(TheList[Scroll + HS_Ptr->HS_TabRowNum]);
            MenuCameFrom = MENU_M_MN14;
            MenuOption = MENU_M_MN11;
            return MENU_EXIT;
        } else {
            return MENU_NOEXIT;
        }
    } else if (MenuOption == MENU_M_MN14_2) {
        if (PMW_GetClub(TheList[Scroll + HS_Ptr->HS_TabRowNum]) >= 0 &&
                PMW_GetClub(TheList[Scroll + HS_Ptr->HS_TabRowNum]) != TEAM_NONE) {
            ViewSquadforMN11 = PMW_GetClub(TheList[Scroll + HS_Ptr->HS_TabRowNum]);
            ViewSquad = PMW_GetClub(TheList[Scroll + HS_Ptr->HS_TabRowNum]);
            MN11Division = GetRealLeagueDiv(PMW_GetClub(TheList[Scroll + HS_Ptr->HS_TabRowNum]));
            MenuCameFrom = MENU_M_MN14_2;
            MenuOption = MENU_M_MN11;
            return MENU_EXIT;
        } else {
            return MENU_NOEXIT;
        }
    }
}

/*
================
Func_ManagerHistory

The squad of the chosen club or of the chosen manager's club. Nothing here shows a manager's history.
================
*/
static short Func_ManagerHistory(HOTSPOT_ITEM *HS_Ptr)
{
    switch (MenuOption) {
    case MENU_M_MN14_2:
        if (PMW_GetClub(TheList[Scroll + HS_Ptr->HS_TabRowNum]) != TEAM_NONE) {
            ViewSquad = PMW_GetClub(TheList[Scroll + HS_Ptr->HS_TabRowNum]);
            MenuCameFrom = MENU_M_MN14_2;
            MenuOption = MENU_M_MN7;
            return MENU_EXIT;
        }
        break;

    case MENU_M_MN14:
        if (TheList[Scroll + HS_Ptr->HS_TabRowNum] != -1) {
            ViewSquad = TheList[Scroll + HS_Ptr->HS_TabRowNum];
            MenuCameFrom = MENU_M_MN14;
            MenuOption = MENU_M_MN7;
            return MENU_EXIT;
        }
        break;
    }
    return MENU_NOEXIT;
}

static MENU_ITEM Manager_Rep[] = {
    { M_SPECIAL, { { 0, 0, 576, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { EXMTP_BUTTON_IMM, { { 25, 0, 183, 20 } }, (void *) -1, Func_ManagerHistory },
    { M_TEXT_PTR_CPTR, { { 12, 2, ALIGN_TOP, 4 } }, PCVar1, NULL },
    { M_TEXT_SPTR, { { 80, 2, ALIGN_TOPLEFT, 2 } }, Var3, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var6, NULL },
    { M_SPECIAL, { { 210, 0, 183, 20 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 210, 0, 183, 20 } }, (void *) -1, Func_ManagerHistory },
    { EXMTP_BUTTON_IMM, { { 395, 0, 183, 20 } }, (void *) -1, Func_View_Division },
    { M_TEXT_PTR_CPTR, { { 486, 2, ALIGN_TOP, 4 } }, PCVar2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Club_Rep[] = {
    { M_SPECIAL, { { 0, 0, 576, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var6, NULL },
    { M_SPECIAL, { { 25, 0, 275, 20 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 25, 0, 275, 20 } }, (void *) -1, Func_ManagerHistory },
    { M_TEXT_PTR_CPTR, { { 12, 2, ALIGN_TOP, 4 } }, PCVar1, NULL },
    { EXMTP_BUTTON_IMM, { { 302, 0, 275, 20 } }, (void *) -1, Func_View_Division },
    { M_TEXT_PTR_CPTR, { { 439, 2, ALIGN_TOP, 4 } }, PCVar2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN14[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN14, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, Var1, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE_PTR, { { 32, 70, 18, 20 } }, &TablePtr1, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp1 },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown1 },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
