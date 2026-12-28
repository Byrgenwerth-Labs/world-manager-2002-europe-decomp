// g_mn3.c -- a player's contract, availability and season figures

#include "common.h"

static short Func_Contract(HOTSPOT_ITEM *HS_Ptr);
static void PlayerNameStuff(short x, short y, short w, short h, short tabrow);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);

static MENU_ITEM YourPlayer[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) 1829, Func_Contract },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) 1567, Func_Back },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM NotYourPlayer[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 1567, Func_Back },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static char StringA[40];
static char StringB[40];
static char String1[70];
static char String2[3][70];
static char String3[3][70];
static char String4[10][70];
static char String5[200];
static char String6[70];
static char String7[70];
static char String8[70];
static short TeamName;
static short PlayerPosition;
static short Age;
static short StatFake;

static MENU_ITEM ShadedBar[];
static MENU_ITEM ShadedBar2[];
static MENU_ITEM ShadedBar3[];
static MENU_ITEM ShadedBar4[];
static MENU_ITEM ShadedBar5[];

/*
================
Init_G_MN3

The screen with a player's contract, whether he can play, and his figures of the season. A player of the human team has a button for a new contract.
================
*/
void Init_G_MN3(void)
{
    short i;
    short YesNo;
    short injurytype;
    short injurytime;    // our name

    if (IsItNewMenu()) {
        if (PMW_GetWage(ViewPlayer)) {
            Auto_SetUp_Menus(3);
        } else {
            Auto_SetUp_Menus(2);
        }

        PMW_GetSquad(PMW_GetClub(ViewPlayer));

        EmployButton(BUTTON_TRIANGLE, Func_Back);

        TeamName = PMW_GetNationalityNo(PMW_GetNationality(ViewPlayer));
        PlayerPosition = PMW_GetPositionType(ViewPlayer) + 564;
        Age = PMW_GetAge(ViewPlayer);
        if (PMW_GetShirtNo(ViewPlayer) > 0) {
            sprintf(StringA, "%s  %s %s %d ", GetTextAddr(TeamName), GetTextAddr(PlayerPosition), GetTextAddr(1811), PMW_GetShirtNo(ViewPlayer));
            sprintf(StringB, "  %d %s", Age, GetTextAddr(185));
        } else {
            sprintf(StringA, "%s  %s ", GetTextAddr(TeamName), GetTextAddr(PlayerPosition));
            sprintf(StringB, "  %d %s", Age, GetTextAddr(185));
        }

        if (PMW_GetPManager(ViewPlayer) == 1 && PMW_GetClub(ViewPlayer) == PMW_FindHumanTeam()) {
            TablePtr1 = YourPlayer;
        } else if (PMW_GetPManager(ViewPlayer) == 1) {
            TablePtr1 = NotYourPlayer;
        } else if (PMW_GetOnLoan(ViewPlayer) == 1) {
            if (PMW_GetLoanFromTeam(ViewPlayer) == PMW_FindHumanTeam()) {
                TablePtr1 = YourPlayer;
            } else {
                TablePtr1 = NotYourPlayer;
            }
        } else if (PMW_GetClub(ViewPlayer) == PMW_FindHumanTeam()) {
            TablePtr1 = YourPlayer;
        } else {
            TablePtr1 = NotYourPlayer;
        }

        StatFake = 0;
        if (ViewPlayer >= ACTIVE_PLAYERS || PMW_GetClub(ViewPlayer) == 252 || Base != PMW_GetNation(PMW_GetClub(ViewPlayer))) {
            PMW_UpdateForeignStats(ViewPlayer);
            StatFake = 1;
        }
    }

    if (PMW_GetOnLoan(ViewPlayer)) {
        sprintf(String1, "%s %s", GetTextAddr(PMW_GetPlayerNameNo(ViewPlayer)),
                GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetLoanFromTeam(ViewPlayer)))));
    } else {
        sprintf(String1, "%s %s", GetTextAddr(PMW_GetPlayerNameNo(ViewPlayer)),
                GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetClub(ViewPlayer)))));
    }
    PCVar1[0] = String1;

    sprintf(String3[1], "%s: %s%s ", GetTextAddr(59), GetTextAddr(434), Number2Str(PMW_GetWage(ViewPlayer)));
    PCVar3[0] = String3[1];

    sprintf(String3[2], "%s: %d %s", GetTextAddr(275), PMW_GetContract(ViewPlayer), GetTextAddr(196));
    PCVar3[1] = String3[2];

    for (i = 0; i < 5; i++) {
        PCVar4[i] = GetTextAddr(-1);
        PCVar5[i] = GetTextAddr(-1);
    }

    DoColour(3, 2);

    YesNo = 249;
    if (PMW_GetInjuryFlag(ViewPlayer)) {
        YesNo = 248;
        injurytype = PMW_InjuryType(ViewPlayer);
        if (injurytype) {
            injurytime = PMW_GetInjuryTime(ViewPlayer);
            if (injurytime < 26) {
                sprintf(String5, "%s %d %s", GetTextAddr(injurytype + 200), injurytime, GetTextAddr(748));
            } else {
                sprintf(String5, "%s %s", GetTextAddr(injurytype + 200), GetTextAddr(1178));
            }
        } else {
            sprintf(String5, "%s", GetTextAddr(200));
        }
    } else if (!PMW_IsPlayerMatchFit(ViewPlayer)) {
        YesNo = 248;
        sprintf(String5, "%s", GetTextAddr(2458));
    } else {
        sprintf(String5, "%s", GetTextAddr(-1));
    }

    if (CheckForNextComp(ViewSquad) < 4) {
        if (PMW_IsHeSuspended(ViewPlayer)) {
            YesNo = 248;
            sprintf(String6, "%d %s", PMW_IsHeSuspended(ViewPlayer), GetTextAddr(171));
        }
    }
    sprintf(String6, "%s", GetTextAddr(-1));    // BUG: overwrites the suspension text above

    if (PMW_GetOnLoan(ViewPlayer) == 1 && PMW_GetClub(ViewPlayer) != ViewSquad) {
        YesNo = 248;
        sprintf(String5, "%s %s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetClub(ViewPlayer)))), GetTextAddr(1180));
    }

    if (PMW_GetOnLoan(ViewPlayer) && PMW_GetClub(ViewPlayer) != ViewSquad) {
        if (PMW_GetInjuryFlag(ViewPlayer) == 1) {
            if (PMW_IsHeSuspended(ViewPlayer) && CheckForNextComp(ViewSquad) < 4) {
                YesNo = 248;
            } else {
                YesNo = 249;
            }
        }
        sprintf(String5, "%s %s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetLoanFromTeam(ViewPlayer)))), GetTextAddr(1180));
    }

    sprintf(String7, "%s: %s", GetTextAddr(905), GetTextAddr(YesNo));
    PCVar6[0] = String7;
    PCVar6[1] = String5;
    PCVar6[2] = String6;

    Var2[0] = 62;
    Var2[1] = 64;
    Var2[2] = 243;
    Var2[3] = 956;
    Var2[4] = 198;

    sprintf(String2[0], "%d", PMW_GetApps(ViewPlayer));
    PCVar2[0] = String2[0];
    PCVar2[1] = GetTextAddr(-1);

    if (PMW_GetPositionType(ViewPlayer) == PTYPE_KPR) {
        Var8[0] = FCOL_spare1;
        Var2[1] = 199;
        Var3[3] = PMW_GetGoals(ViewPlayer);
    } else {
        Var8[0] = FCOL_White;
        Var3[3] = PMW_GetGoals(ViewPlayer);
    }

    Var3[4] = -32768;
    Var3[6] = PMW_GetPerformance(ViewPlayer);
    Var3[7] = -32768;
    Var3[9] = -32768;
    Var3[10] = -32768;

    sprintf(String2[3], "%d", PMW_GetDisPoints(ViewPlayer));    // BUG: String2 has only 3 rows
    PCVar2[3] = String2[3];

    Var3[12] = 125;
}

/*
================
Func_Contract

Meant to bring up the screen for a new contract, or a message that says why he can't have one. In this game it never gets past the second message,
because PMW_GetContractClause() is always 0.
================
*/
static short Func_Contract(HOTSPOT_ITEM *HS_Ptr)
{
    short team;

    printf("\n1 PlayerNo:%d\n", ViewPlayer);
    if (GoneToPlayerInfoFromSellingScreen == 1) {
        return MENU_EXIT;
    }

    if (PMW_GetOnLoan(ViewPlayer) == 0) {
        team = PMW_GetClub(ViewPlayer);
    } else {
        team = PMW_GetLoanFromTeam(ViewPlayer);
    }

    if (PMW_GetClubControl(team) <= 0) {
        DoMessageBox(GetTextAddr(1155), 0);
        return MENU_REDRAW;
    }

    if (PMW_GetClubControl(team) <= 0) {
        DoMessageBox(GetTextAddr(1155), 0);
        return MENU_REDRAW;
    }

    if (PMW_GetContractClause(team) == 0) {
        DoMessageBox(GetTextAddr(1156), 0);
        return MENU_REDRAW;
    }

    if (PMW_GetPManager(ViewPlayer) == 1) {
        DoMessageBox(GetTextAddr(1157), 0);
        return MENU_REDRAW;
    }

    if (PMW_FindClubWageBudget(ViewSquad) < PMW_GetWage(ViewPlayer) / 2) {
        DoMessageBox(GetTextAddr(1158), 0);
        return MENU_REDRAW;
    }

    if (PMW_GetContract(ViewPlayer) >= 24) {
        DoMessageBox(GetTextAddr(1158), 0);
        return MENU_REDRAW;
    }

    MenuOption = MENU_M_MN20;
    DecideMenuAfterPlayerContracts = 0;
    return MENU_EXIT;
}

/*
================
PNShadedBox

A dark box that lets half of the picture through. Fill isn't used.
================
*/
void PNShadedBox(short x, short y, short w, short h, short Fill)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
}

/*
================
PlayerNameStuff

The line with the player's nationality, position, number, sides and age, with its middle at x
================
*/
static void PlayerNameStuff(short x, short y, short w, short h, short tabrow)
{
    short text_widths[5];

    text_widths[0] = RetTextAddrSize(StringA, NULL, NULL);
    text_widths[1] = RetTextSize(36, NULL, NULL);
    text_widths[2] = RetTextSize(37, NULL, NULL);
    text_widths[3] = RetTextSize(38, NULL, NULL);
    text_widths[4] = RetTextAddrSize(StringB, NULL, NULL);
    w = text_widths[0] + text_widths[1] + text_widths[2] + text_widths[3] + text_widths[4];

    x -= w / 2;

    DoColour(6, ViewPlayer);
    DoTextAddr(x, y, StringA, ALIGN_TOPLEFT);
    x += text_widths[0];
    DrawLCR_Special(x, y, 0, 0, 0);
    x += text_widths[1] + text_widths[2] + text_widths[3];
    DoTextAddr(x, y, StringB, ALIGN_TOPLEFT);
}

/*
================
Func_Back

Back to the player's screen
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN4;
    return MENU_EXIT;
}

static MENU_ITEM ShadedBar[] = {
    { M_SPECIAL, { { 46, 0, 548, 20 } }, TableShadedBarSpecial, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM ShadedBar2[] = {
    { M_SPECIAL, { { 32, 0, 576, 20 } }, TableShadedBarSpecial, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM ShadedBar3[] = {
    { M_SPECIAL, { { 32, 0, 286, 20 } }, TableShadedBarSpecial, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM ShadedBar4[] = {
    { M_SPECIAL, { { 322, 0, 286, 20 } }, TableShadedBarSpecial, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM ShadedBar5[] = {
    { M_SPECIAL, { { 90, 0, 460, 20 } }, TableShadedBarSpecial, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_G_MN3[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_G_MN3, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, PCVar1, NULL },
    { M_SPECIAL, { { 32, 68, 576, 30 } }, PNShadedBox, NULL },
    { M_SPECIAL, { { 32, 68, 576, 30 } }, Draw_OutlineSpecial, NULL },
    { M_SPECIAL, { { 320, 70, 0, 0 } }, PlayerNameStuff, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE, { { 0, 102, 2, 20 } }, ShadedBar, NULL },
    { M_SPECIAL, { { 46, 102, 548, 40 } }, Draw_OutlineSpecial, NULL },
    { M_TEXT_IMM, { { 320, 104, ALIGN_TOP, 0 } }, (void *) 729, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_PTR_CPTR, { { 270, 124, ALIGN_TOPRIGHT, 4 } }, PCVar3, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TEXT_PTR_CPTR, { { 285, 124, ALIGN_TOPLEFT, 4 } }, &PCVar3[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 0, 146, 5, 20 } }, ShadedBar3, NULL },
    { M_SPECIAL, { { 32, 146, 286, 100 } }, Draw_OutlineSpecial, NULL },
    { M_TEXT_IMM, { { 175, 148, ALIGN_TOP, 0 } }, (void *) 281, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_PTR_CPTR, { { 42, 168, ALIGN_TOPLEFT, 4 } }, PCVar4, NULL },
    { M_TEXT_PTR_CPTR, { { 42, 188, ALIGN_TOPLEFT, 4 } }, &PCVar4[1], NULL },
    { M_TEXT_PTR_CPTR, { { 42, 208, ALIGN_TOPLEFT, 4 } }, &PCVar4[2], NULL },
    { M_TEXT_PTR_CPTR, { { 42, 228, ALIGN_TOPLEFT, 4 } }, &PCVar4[3], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 0, 146, 5, 20 } }, ShadedBar4, NULL },
    { M_SPECIAL, { { 322, 146, 286, 100 } }, Draw_OutlineSpecial, NULL },
    { M_TEXT_IMM, { { 465, 148, ALIGN_TOP, 0 } }, (void *) 2622, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_PTR_CPTR, { { 332, 168, ALIGN_TOPLEFT, 4 } }, PCVar5, NULL },
    { M_TEXT_PTR_CPTR, { { 332, 188, ALIGN_TOPLEFT, 4 } }, &PCVar5[1], NULL },
    { M_TEXT_PTR_CPTR, { { 332, 208, ALIGN_TOPLEFT, 4 } }, &PCVar5[2], NULL },
    { M_TEXT_PTR_CPTR, { { 332, 228, ALIGN_TOPLEFT, 4 } }, &PCVar5[3], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 0, 260, 1, 20 } }, ShadedBar2, NULL },
    { M_SPECIAL, { { 32, 260, 576, 20 } }, Draw_OutlineSpecial, NULL },
    { M_TEXT_PTR_CPTR, { { 42, 262, ALIGN_TOPLEFT, 4 } }, PCVar6, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Red, NULL },
    { M_TEXT_PTR_CPTR, { { 220, 262, ALIGN_TOPLEFT, 4 } }, &PCVar6[1], NULL },
    { M_TEXT_PTR_CPTR, { { 398, 262, ALIGN_TOPLEFT, 4 } }, &PCVar6[2], NULL },
    { M_TABLE, { { 0, 334, 6, 20 } }, ShadedBar2, NULL },
    { M_SPECIAL, { { 32, 334, 576, 120 } }, Draw_OutlineSpecial, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_IMM, { { 470, 336, ALIGN_TOP, 0 } }, (void *) 554, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 42, 356, ALIGN_TOPLEFT, 0 } }, Var2, NULL },
    { M_TEXT_SPTR, { { 42, 376, ALIGN_TOPLEFT, 0 } }, &Var2[1], NULL },
    { M_TEXT_SPTR, { { 42, 396, ALIGN_TOPLEFT, 0 } }, &Var2[2], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var8, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 42, 416, ALIGN_TOPLEFT, 0 } }, &Var2[4], NULL },
    { M_TEXT_PTR_CPTR, { { 470, 356, ALIGN_TOP, 4 } }, PCVar2, NULL },
    { M_NUMBER_SPTR, { { 470, 376, ALIGN_TOP, 0 } }, &Var3[3], NULL },
    { M_NUMBER_SPTR, { { 470, 396, ALIGN_TOP, 0 } }, &Var3[6], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var8, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 470, 416, ALIGN_TOP, 4 } }, &PCVar2[3], NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
