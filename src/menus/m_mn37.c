// m_mn37.c -- the best players of a division

#include "common.h"

extern short Division;
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div5(HOTSPOT_ITEM *HS_Ptr);
static short Func_Div6(HOTSPOT_ITEM *HS_Ptr);
static short Func_PlayerStats(HOTSPOT_ITEM *HS_Ptr);
static short Func_View_Squad(HOTSPOT_ITEM *HS_Ptr);
static void SetMenuRows(short x, short y, short w, short h, short tabrow);
static void ShadeDivName(short x, short y, short w, short h, short tabrow);

static short Position = 1;
static MENU_ITEM ButtonsFor6Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var16, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 174, 20 } }, &Var1[1], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 239, 457, 174, 20 } }, &Var1[2], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 413, 457, 174, 20 } }, &Var1[3], Func_Div3 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 174, 20 } }, &Var1[4], Func_Div4 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[4], NULL },
    { EXMTP_BUTTON_LPTR, { { 239, 457, 174, 20 } }, &Var1[5], Func_Div5 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[5], NULL },
    { EXMTP_BUTTON_LPTR, { { 413, 457, 174, 20 } }, &Var1[6], Func_Div6 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor5Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var16, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 101, 20 } }, &Var1[1], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 166, 457, 101, 20 } }, &Var1[2], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 267, 457, 101, 20 } }, &Var1[3], Func_Div3 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 368, 457, 101, 20 } }, &Var1[4], Func_Div4 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[4], NULL },
    { EXMTP_BUTTON_LPTR, { { 469, 457, 101, 20 } }, &Var1[5], Func_Div5 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor4Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var16, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 130, 20 } }, &Var1[1], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 195, 457, 130, 20 } }, &Var1[2], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 325, 457, 130, 20 } }, &Var1[3], Func_Div3 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 455, 457, 130, 20 } }, &Var1[4], Func_Div4 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[4], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor3Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var16, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 174, 20 } }, &Var1[1], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 239, 457, 174, 20 } }, &Var1[2], Func_Div2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 413, 457, 174, 20 } }, &Var1[3], Func_Div3 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM ButtonsFor2Divs[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var16, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 261, 20 } }, &Var1[1], Func_Div1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var16[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 326, 457, 261, 20 } }, &Var1[2], Func_Div2 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static short temp;
static short temp2;
static short WhatAmIViewing;
static short TheList[4][15];
static short NumInTheListSoFar[4];
static short Div;
static short NoOfRows;

/*
================
GetTheInfo

What the list is sorted by: the goals of a player or how well he played
================
*/
short GetTheInfo(short Player)
{
    switch (WhatAmIViewing) {
    case MENU_M_MN37:
        return PMW_GetGoals(Player);

    case MENU_M_MN37_3:
        return PMW_GetPerformance(Player);

    default:
        return 0;
    }
}

/*
================
Init_M_MN37

Sets up one of two lists of the 15 best players of a division: who scored most, with goals per match in percent, or who played best. When the menu is
new it goes through all players and puts each one into the list of his division.
GetClubReputation() gives 0 for every team, so no player gets into a list any more and all of them stay empty.
================
*/
void Init_M_MN37(void)
{
    static char String1[15][30];
    static char String2[15][30];
    static char String3[15][30];
    short i;
    short j;
    short flag;
    short num_divs;
    short TempDiv;
    short apps;
    short club_games[250];
    short played_enough;
    short NumInTheListSoFar[4];

    PMW_GetNation(PMW_FindHumanTeam());
    num_divs = PMW_GetNumberOfDivisions();

    if (IsItNewMenu()) {
        short base = PMW_GetNationBase();

        if (PlayerMenu_CameFrom != MENU_M_MN37) {
            Div = GetRealLeagueDiv(PMW_FindHumanTeam());
            WhatAmIViewing = MenuOption;
        }

        Auto_SetUp_Menus(2);
        EmployButton(BUTTON_TRIANGLE, Func_Quit);

        Div = GetRealLeagueDiv(PMW_FindHumanTeam());
        WhatAmIViewing = MenuOption;

        if (Div < 0 || Div > GetNumberOfDivs()) {
            Div = 0;
        }

        if (WhatAmIViewing == MENU_M_MN37) {
            Var5[0] = 1476;
            Var5[1] = 64;
            Var5[2] = 1397;
            Var5[3] = 1067;
        } else if (WhatAmIViewing == MENU_M_MN37_3) {
            Var5[0] = 1682;
            Var5[1] = 537;
            Var5[2] = 1067;
            Var5[3] = 64;

            for (j = 0; j < 250; j++) {
                if (GetClubReputation(j) != 0) {
                    if (PMW_GetNation(j) == base) {
                        club_games[j] = PMW_GetNumGamesPlayed(j);
                    } else {
                        club_games[j] = 0;
                    }
                }
            }
        } else {
            Var5[0] = 956;
            Var5[1] = 956;
            Var5[2] = 537;
            Var5[3] = 1067;
        }

        for (j = 0; j < 4; j++) {
            NumInTheListSoFar[j] = 0;

            for (i = 0; i < 15; i++) {
                TheList[j][i] = -1;
            }
        }

        temp = 0;

        for (i = 1; i < ACTIVE_PLAYERS - 50; i++) {
            if (PMW_GetRealPosition(i) != 0 || WhatAmIViewing != MENU_M_MN37) {
                short info = GetTheInfo(i);

                if (info > 0) {
                    short club = PMW_GetClub(i);    // our name

                    if (GetClubReputation(club) != 0 && club != 255 && PMW_GetNation(club) == base) {
                        TempDiv = GetRealLeagueDiv(club);

                        if (TempDiv >= 4) {
                            continue;
                        }

                        if (TempDiv >= 0 && TempDiv <= GetNumberOfDivs()) {
                            played_enough = TRUE;
                            if (WhatAmIViewing == MENU_M_MN37_3) {
                                apps = PMW_GetApps(i);

                                if (apps < club_games[club] * 60 / 100) {
                                    played_enough = FALSE;
                                }
                            }

                            if (played_enough) {
                                for (j = NumInTheListSoFar[TempDiv] - 1; j >= 0; j--) {
                                    if (GetTheInfo(TheList[TempDiv][j]) < info) {
                                        if (j < 14) {
                                            TheList[TempDiv][j + 1] = TheList[TempDiv][j];
                                        }
                                    } else {
                                        break;
                                    }
                                }

                                if (j < 14) {
                                    TheList[TempDiv][j + 1] = i;
                                    if (NumInTheListSoFar[TempDiv] < 15) {
                                        NumInTheListSoFar[TempDiv]++;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (Div < 0 || Div > GetNumberOfDivs()) {
        Div = 0;
    }

    Var1[0] = PMW_GetLeagueName(Div);
    NoOfRows = 0;
    Position = 1;

    for (i = 0; i < 15; i++) {
        flag = FALSE;
        if (TheList[Div][i] < 0) {
            flag = TRUE;
        } else if (GetTheInfo(TheList[Div][i]) <= 0) {
            flag = TRUE;
        }

        if (flag) {
            Var2[i] = -1;
            Var3[i] = -1;
            PCVar1[i] = GetTextAddr(-1);
            PCVar2[i] = GetTextAddr(-1);
            PCVar3[i] = GetTextAddr(-1);
        } else {
            NoOfRows++;
            if (PMW_GetClubControl(PMW_GetClub(TheList[Div][i]))) {
                Var6[i] = 1;
            } else {
                Var6[i] = 0;
            }
            Var2[i] = TheList[Div][i];
            if (PMW_GetOnLoan(Var2[i])) {
                Var3[i] = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetLoanFromTeam(TheList[Div][i])));
            } else {
                Var3[i] = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetClub(TheList[Div][i])));
            }
            sprintf(String1[i], "%d", GetTheInfo(TheList[Div][i]));
            PCVar1[i] = String1[i];

            if (WhatAmIViewing == MENU_M_MN37) {
                LVar1[i] = GetTheInfo(TheList[Div][i]) * 100;

                apps = PMW_GetApps(TheList[Div][i]);
                if (apps > 0) {
                    LVar1[i] = LVar1[i] / apps;
                } else {
                    LVar1[i] = 0;
                }
                if (LVar1[i] > 100) {
                    LVar1[i] = 100;
                }
                sprintf(String2[i], "(%d %%)", LVar1[i]);
                PCVar2[i] = String2[i];

                sprintf(String3[i], "%d", PMW_GetApps(TheList[Div][i]));
                PCVar3[i] = String3[i];
            } else if (WhatAmIViewing == MENU_M_MN37_3) {
                sprintf(String2[i], "%d", PMW_GetApps(TheList[Div][i]));
                PCVar2[i] = String2[i];

                sprintf(String3[i], "%d", PMW_GetGoals(TheList[Div][i]));
                PCVar3[i] = String3[i];
            } else {
                sprintf(String2[i], "%d", PMW_GetPerformance(TheList[Div][i]));
                PCVar2[i] = String2[i];

                sprintf(String3[i], "%d", PMW_GetApps(TheList[Div][i]));
                PCVar3[i] = String3[i];
            }

            Var7[i] = Position;
            Position++;
        }
    }

    for (i = 0; i < num_divs; i++) {
        if (Language == 2) {
            Var1[i + 1] = PMW_GetLeagueName(i);
        } else {
            Var1[i + 1] = PMW_GetShortLeagueName(i);
        }
    }

    switch (num_divs) {
    case 2:
        TablePtr1 = ButtonsFor2Divs;
        break;

    case 3:
        TablePtr1 = ButtonsFor3Divs;
        break;

    case 4:
        TablePtr1 = ButtonsFor4Divs;
        break;

    case 5:
        TablePtr1 = ButtonsFor5Divs;
        break;

    case 6:
        TablePtr1 = ButtonsFor6Divs;
        break;
    }

    for (i = 0; i < 32; i++) {
        Var16[i] = FCOL_White;
    }
    Var16[Div] = FCOL_Highlight;

    if (NoOfRows == 0) {
        if (WhatAmIViewing == MENU_M_MN37) {
            Var4[0] = 1489;
        } else if (WhatAmIViewing == MENU_M_MN37_3) {
            Var4[0] = 1489;
        } else {
            Var4[0] = 1489;
        }
    } else {
        Var4[0] = -1;
    }
}

/*
================
Func_Quit

Back to the main menu
================
*/
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr)
{
    PlayerMenu_CameFrom = MENU_A_MN1;
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_Div1

Shows the players of the first division
================
*/
static short Func_Div1(HOTSPOT_ITEM *HS_Ptr)
{
    Div = 0;
    return MENU_REDRAW;
}

/*
================
Func_Div2
================
*/
static short Func_Div2(HOTSPOT_ITEM *HS_Ptr)
{
    Div = 1;
    return MENU_REDRAW;
}

/*
================
Func_Div3
================
*/
static short Func_Div3(HOTSPOT_ITEM *HS_Ptr)
{
    Div = 2;
    return MENU_REDRAW;
}

/*
================
Func_Div4
================
*/
static short Func_Div4(HOTSPOT_ITEM *HS_Ptr)
{
    Div = 3;
    return MENU_REDRAW;
}

/*
================
Func_Div5
================
*/
static short Func_Div5(HOTSPOT_ITEM *HS_Ptr)
{
    Div = 4;
    return MENU_REDRAW;
}

/*
================
Func_Div6
================
*/
static short Func_Div6(HOTSPOT_ITEM *HS_Ptr)
{
    Div = 5;
    return MENU_REDRAW;
}

/*
================
Func_PlayerStats

Shows the player in the line that was chosen
================
*/
static short Func_PlayerStats(HOTSPOT_ITEM *HS_Ptr)
{
    if (TheList[Div][HS_Ptr->HS_TabRowNum] != -1) {
        PlayerMenu_CameFrom = MENU_M_MN37;
        ViewPlayer = TheList[Div][HS_Ptr->HS_TabRowNum];
        MenuOption = MENU_M_MN4;
        return MENU_EXIT;
    }

    return MENU_NOEXIT;
}

/*
================
Func_View_Squad

Shows the squad of the player in the line that was chosen
================
*/
static short Func_View_Squad(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_GetClub(TheList[Div][HS_Ptr->HS_TabRowNum]) != 255) {
        ViewSquad = PMW_GetClub(TheList[Div][HS_Ptr->HS_TabRowNum]);
        PlayerMenu_CameFrom = MenuOption;
        MenuOption = 2;
        return MENU_EXIT;
    }

    return MENU_NOEXIT;
}

/*
================
SetMenuRows

Gives the table as many lines as there are players in the list
================
*/
static void SetMenuRows(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(NoOfRows);
}

/*
================
ShadeDivName

Darkens the area behind the name of the division
================
*/
static void ShadeDivName(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
}

static MENU_ITEM Menu_Tab1[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 576, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var6, NULL },
    { M_NUMBER_SPTR, { { 10, 2, ALIGN_TOP, 2 } }, Var7, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_SPECIAL, { { 22, 1, 162, 20 } }, DrawPlayerPanel_Special, Func_PlayerStats },
    { EXMTP_BUTTON_IMM, { { 186, 0, 162, 20 } }, (void *) -1, Func_View_Squad },
    { M_TEXT_SPTR, { { 196, 2, ALIGN_TOPLEFT, 2 } }, Var3, NULL },
    { M_TEXT_PTR_CPTR, { { 368, 2, ALIGN_TOP, 4 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 448, 2, ALIGN_TOP, 4 } }, PCVar2, NULL },
    { M_TEXT_PTR_CPTR, { { 538, 2, ALIGN_TOP, 4 } }, PCVar3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN37[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN37, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_SPECIAL, { { 32, 68, 576, 30 } }, ShadeDivName, NULL },
    { M_SPECIAL, { { 32, 68, 576, 30 } }, Draw_OutlineSpecial, NULL },
    { M_TEXT_SPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, Var5, NULL },
    { M_TEXT_SPTR, { { 320, 70, ALIGN_TOP, 0 } }, Var1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 59, 118, ALIGN_LEFT, 0 } }, (void *) 977, NULL },
    { M_TEXT_IMM, { { 223, 118, ALIGN_LEFT, 0 } }, (void *) 173, NULL },
    { M_TEXT_SPTR, { { 400, 118, ALIGN_CENTRE, 0 } }, &Var5[1], NULL },
    { M_TEXT_SPTR, { { 480, 118, ALIGN_CENTRE, 0 } }, &Var5[2], NULL },
    { M_TEXT_SPTR, { { 570, 118, ALIGN_CENTRE, 0 } }, &Var5[3], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 32, 128, 576, 300 } }, Draw_OutlineSpecial, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { -1, -1, -1, -1 } }, SetMenuRows, NULL },
    { M_TABLE, { { 32, 128, 0, 20 } }, Menu_Tab1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 320, 240, ALIGN_CENTRE, 0 } }, Var4, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
