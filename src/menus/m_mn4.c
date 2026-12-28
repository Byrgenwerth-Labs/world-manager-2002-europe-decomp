// m_mn4.c -- the player's own screen: abilities, contract, price and season, and the menus with what can be done with him

#include "common.h"

static short GetValue(short Skill, short *Text, long *Price);
static short Func_ContractTerms(HOTSPOT_ITEM *HS_Ptr);
static short Func_PerformanceBreakdown(HOTSPOT_ITEM *HS_Ptr);
static short Func_ViewAvailableOrContract(HOTSPOT_ITEM *HS_Ptr);
static short WhatInitTicks(DROP_MENU_HEADER *DMHPtr, DROP_MENU_ITEM *MenuPtr);
static short Func_Recall(HOTSPOT_ITEM *HS_Ptr);
static short Func_HangUpBoots(HOTSPOT_ITEM *HS_Ptr);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_ShortList(HOTSPOT_ITEM *HS_Ptr);
static short Func_Buy(HOTSPOT_ITEM *HS_Ptr);
static short Func_Loan(HOTSPOT_ITEM *HS_Ptr);
static short Func_Contract(HOTSPOT_ITEM *HS_Ptr);
static short Func_LoanList(HOTSPOT_ITEM *HS_Ptr);
static short Func_TransferList(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetSalePrice(HOTSPOT_ITEM *HS_Ptr);
static short Func_Release(HOTSPOT_ITEM *HS_Ptr);
static short Func_ExitSquad(HOTSPOT_ITEM *HS_Ptr);
static short Func_EnterSquad(HOTSPOT_ITEM *HS_Ptr);
static short PopUp_What_Init(DROP_MENU_HEADER *DMHPtr);
static void SubliminalDundeeCakeParalysis(short x, short y, short w, short h, short tabrow);

static short SkillOrder[] = { 44, 45, 43, 42, 46, 41, 47, 48, 58, 49, 52, 50, 51, 54, 55, 56, 57, 833, 1092, 245 };
static short ContractHappy;
static short ViewingAvailable;
static short StatFake;
static char StringA[40];
static char StringB[40];

static DROP_MENU_ITEM MyPlayerOnLoanList[];
static DROP_MENU_ITEM NotMyPlayerList[];
static DROP_MENU_ITEM MyPlayerList[];
static DROP_MENU_ITEM PlayerManagerList[];
static DROP_MENU_ITEM YourPlayerManagerList[];
static MENU_ITEM NotMyPlayerListPtr[];
static MENU_ITEM MyPlayerOnLoanListPtr[];
static MENU_ITEM MyPlayerListPtr[];
static MENU_ITEM PlayerManagerListPtr[];
static MENU_ITEM YourPlayerManagerListPtr[];
static MENU_ITEM Menu_Tab2[];
static MENU_ITEM BlankTable[];
static MENU_ITEM YourPlayer[];
static MENU_ITEM NotYourPlayer[];
static MENU_ITEM Menu_Tab1[];

/*
================
GetValue

The number, the text and the price that the table shows for text Skill, which names an ability or another fact about the player. What doesn't fit is -32768 as
the result, -1 in Text and 0x80000000 in Price, and the table leaves it empty.
================
*/
static short GetValue(short Skill, short *Text, long *Price)
{
    short Rating;

    switch (Skill) {
    case 41:
        Rating = PMW_GetAbilityStat(ViewPlayer, STAT_KEEPING);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 42:
        Rating = PMW_GetAbilityStat(ViewPlayer, STAT_HEADING);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 43:
        Rating = PMW_GetAbilityStat(ViewPlayer, STAT_TACKLING);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 44:
        Rating = PMW_GetAbilityStat(ViewPlayer, STAT_PASSING);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 45:
        Rating = PMW_GetAbilityStat(ViewPlayer, STAT_SHOOTING);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 46:
        Rating = PMW_GetAbilityStat(ViewPlayer, STAT_DRIBBLING);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 47:
        Rating = PMW_GetAbilityStat(ViewPlayer, STAT_CONTROL);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 48:
        Rating = PMW_GetAbilityStat(ViewPlayer, STAT_DEADBALL);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 49:
        Rating = PMW_GetPhysicalStat(ViewPlayer, STAT_PACE);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 50:
        Rating = PMW_GetPhysicalStat(ViewPlayer, STAT_AGILITY);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 51:
        Rating = PMW_GetPhysicalStat(ViewPlayer, STAT_POWER);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 52:
        Rating = PMW_GetPhysicalStat(ViewPlayer, STAT_STAMINA);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 54:
        Rating = PMW_GetPhysicalStat(ViewPlayer, STAT_VISION);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 55:
        Rating = PMW_GetPhysicalStat(ViewPlayer, STAT_COMPOSURE);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 56:
        Rating = PMW_GetPersonalityStat(ViewPlayer, STAT_AGGRESSION);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 57:
        Rating = PMW_GetPersonalityStat(ViewPlayer, STAT_INTELLIGENCE);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 58:
        Rating = PMW_GetPersonalityStat(ViewPlayer, STAT_LEADERSHIP);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 245:
        Rating = PMW_GetFitness(ViewPlayer);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 246:
        Rating = PMW_GetFatigue(ViewPlayer);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 244:
        Rating = PMW_GetMorale(ViewPlayer);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 59:
        if (PMW_GetPManager(ViewPlayer)) {
            *Price = 0x80000000;
            *Text = 1998;
        } else {
            *Price = PMW_GetWage(ViewPlayer);
            *Text = -1;
        }
        Rating = -32768;
        break;
    case 241:
        if (PMW_GetWage(ViewPlayer) == 0) {
            *Price = 0x80000000;
            Rating = -32768;
            *Text = 68;
        } else {
            if (PMW_GetPManager(ViewPlayer)) {
                *Price = 0x80000000;
                *Text = 1998;
            } else {
                if (PMW_GetManagersPrice(ViewPlayer) == -1) {
                    *Price = PMW_FindRealValuationByCalculation(ViewPlayer);
                } else {
                    *Price = PMW_GetManagersPrice(ViewPlayer);
                }
                *Text = -1;
            }
            Rating = -32768;
        }
        break;
    case 239:
        if (PMW_GetPManager(ViewPlayer)) {
            Rating = -32768;
            *Text = 1998;
        } else {
            Rating = PMW_GetContract(ViewPlayer);
            *Text = -1;
        }
        *Price = 0x80000000;
        break;
    case 71:
        if (PMW_GetPManager(ViewPlayer)) {
            *Text = 1998;
        } else if (PMW_GetTxList(ViewPlayer) == 1) {
            *Text = 1809;
        } else if (PMW_GetLoanList(ViewPlayer) == 1) {
            *Text = 875;
        } else if (PMW_GetSaleStatus(ViewPlayer) == 1) {
            *Text = 754;
        } else {
            *Text = 74;
        }
        Rating = -32768;
        *Price = 0x80000000;
        break;
    case 247:
        Rating = PMW_GetDisPoints(ViewPlayer);
        *Text = -1;
        *Price = 0x80000000;
        break;
    case 70:
        *Text = PMW_GetNationalityNo(PMW_GetNationality(ViewPlayer));
        Rating = -32768;
        *Price = 0x80000000;
        break;
    case 1092:
        *Text = -1;
        Rating = PMW_GetExperience(ViewPlayer);
        *Price = 0x80000000;
        break;
    case 833:
        *Text = -1;
        Rating = PMW_GetPersonalityStat(ViewPlayer, STAT_SPIRIT) / 2;
        *Price = 0x80000000;
        break;
    case 1057:
        *Text = -1;
        Rating = PMW_GetMatchFitness(ViewPlayer);
        *Price = 0x80000000;
        break;
    case 243:
        *Text = -1;
        Rating = PMW_GetPerformance(ViewPlayer);
        *Price = 0x80000000;
        break;
    }

    return Rating;
}

/*
================
Func_Recall

Calls a player back who is on loan
================
*/
static short Func_Recall(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_GetOnLoan(ViewPlayer) != 0) {
        PMW_ClearOnLoan(ViewPlayer);
        DoMessageBox(GetTextAddr(1169), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_HangUpBoots

Ends the career of the player manager, if there is one and the player of the game says yes
================
*/
static short Func_HangUpBoots(HOTSPOT_ITEM *HS_Ptr)
{
    static MachineHotspotT hotspotchecktext[3] = {
        { 248, 296, 140, 30, 248, 10, 0, 0 },
        { 392, 296, 140, 30, 249, 10, 0, 0 },
        { 0, 0, 0, 0, -1, 10, 0, 0 }
    };

    if (PMW_GetPManager(ViewManager - 1) == 0) {
        DoMessageBox(GetTextAddr(1121), 0);
        return MENU_REDRAW;
    }

    if (DoHotspotBox(GetTextAddr(770), 0, hotspotchecktext) == 0) {
        return MENU_REDRAW;
    }

    PMW_SetPManager(ViewManager - 1, FALSE);
    DoMessageBox(GetTextAddr(1122), 0);
    return MENU_REDRAW;
}

static DROP_MENU_ITEM MyPlayerOnLoanList[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 797, Func_Recall, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM NotMyPlayerList[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 759, Func_Buy, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1828, Func_Loan, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[1], Func_ShortList, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM MyPlayerList[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_What_Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 738, Func_LoanList, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 755, Func_TransferList, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1499, Func_SetSalePrice, NULL },
    { DDMI_DIVIDER, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1829, Func_Contract, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 251, Func_Release, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PlayerManagerList[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_What_Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1808, Func_NoExit, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM YourPlayerManagerList[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_What_Init },
    { DDMI_DIVIDER, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 744, Func_HangUpBoots, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM NotMyPlayerListPtr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, NotMyPlayerList, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM MyPlayerOnLoanListPtr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, MyPlayerOnLoanList, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM MyPlayerListPtr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, MyPlayerList, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM PlayerManagerListPtr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PlayerManagerList, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM YourPlayerManagerListPtr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, YourPlayerManagerList, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
Init_M_MN4

The player's own screen: his abilities, contract and price, whether he can play in the next match, and what he has done this season
================
*/
void Init_M_MN4(void)
{
    short TeamName;
    short PlayerPosition;
    short Age;
    short YesNo;
    short injurytype;
    static char String2[2][70];
    static char String3[70];
    static char String4[100];
    static char String5[70];
    static char String6[70];
    static char String7[3][20];
    short i;
    short temp1;
    short temp2;

    if (IsItNewMenu()) {
        short comp;    // our name

        printf("\n PlayerNo:%d\n", ViewPlayer);

        if (PMW_GetWage(ViewPlayer) != 0) {
            Auto_SetUp_Menus(3);
        } else {
            Auto_SetUp_Menus(2);
        }
        PMW_GetSquad(PMW_GetNationality(ViewPlayer));
        PMW_PickSpareShirts(PMW_GetNationality(ViewPlayer), 5, 0);

        comp = PMW_GetNextFixtureComp(PMW_GetNationBase());
        if (comp >= FIXTURE_TRAINING && comp <= FIXTURE_WORLDCUP_FINAL) {
            if (PMW_GetLastFixtureComp(PMW_GetNationBase()) == FIXTURE_PICK_SQUAD ||
                PMW_GetLastFixtureComp(PMW_GetNationBase()) == FIXTURE_PICK_FINALS_SQUAD) {
                if (GetIntSquad(ViewPlayer) == 1) {
                    TablePtr2 = YourPlayer;
                } else {
                    TablePtr2 = NotYourPlayer;
                }
            } else {
                TablePtr2 = BlankTable;
            }
        } else if (GetIntSquad(ViewPlayer) == 1) {
            TablePtr2 = YourPlayer;
        } else {
            TablePtr2 = NotYourPlayer;
        }

        ViewingAvailable = TRUE;

        StatFake = FALSE;
        if (ViewPlayer >= ACTIVE_PLAYERS || PMW_GetClub(ViewPlayer) == 252 ||
            (PMW_GetClub(ViewPlayer) < 250 && Base != PMW_GetNation(PMW_GetClub(ViewPlayer)))) {
            PMW_UpdateForeignStats(ViewPlayer);
            StatFake = TRUE;
        }

        EmployButton(BUTTON_TRIANGLE, Func_Back);
    }

    if (ShortList_Verify(ViewPlayer)) {
        Var7[0] = 1832;
    } else {
        Var7[0] = 708;
    }

    if (PMW_GetOnLoan(ViewPlayer)) {
        sprintf(String6, "%s %s", GetTextAddr(PMW_GetPlayerNameNo(ViewPlayer)),
                GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetLoanFromTeam(ViewPlayer)))));
    } else {
        sprintf(String6, "%s %s", GetTextAddr(PMW_GetPlayerNameNo(ViewPlayer)),
                GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetClub(ViewPlayer)))));
    }
    TeamName = PMW_GetNationalityNo(PMW_GetNationality(ViewPlayer));
    PlayerPosition = PMW_GetPositionType(ViewPlayer) + 564;
    Age = PMW_GetAge(ViewPlayer);

    if (PMW_GetShirtNo(ViewPlayer) > 0) {
        sprintf(StringA, "%s  %s %d ", GetTextAddr(TeamName), GetTextAddr(PlayerPosition), PMW_GetShirtNo(ViewPlayer));
        sprintf(StringB, "  %d %s", Age, GetTextAddr(185));
    } else {
        sprintf(StringA, "%s  %s ", GetTextAddr(TeamName), GetTextAddr(PlayerPosition));
        sprintf(StringB, "  %d %s", Age, GetTextAddr(185));
    }

    for (i = 0; i < 27; i++) {
        if (i < 20) {
            Var2[i] = SkillOrder[i];
            Var3[i] = GetValue(SkillOrder[i], &Var6[i], &LVar1[i]);
            if (SkillOrder[i] == 239 && !PMW_GetPManager(ViewPlayer)) {
                sprintf(String2[0], "%d %s", Var3[i], GetTextAddr(196));
                Var3[i] = -32768;
                PCVar2[i] = String2[0];
            } else {
                PCVar2[i] = "";
            }

            temp1 = -1;
            temp2 = -1;
            if (SkillOrder[i] == 71 && !PMW_GetPManager(ViewPlayer)) {
                if (PMW_GetTxList(ViewPlayer) == 1) {
                    temp1 = 40;
                }
                if (PMW_GetLoanList(ViewPlayer) == 1) {
                    temp2 = 39;
                }

                if (PMW_GetSaleStatus(ViewPlayer) == 1) {
                    sprintf(String2[1], "%s", GetTextAddr(1753));
                } else if (temp2 != -1 && temp1 != -1) {
                    sprintf(String2[1], "%s / %s", GetTextAddr(temp1), GetTextAddr(temp2));
                } else if (temp1 != -1) {
                    sprintf(String2[1], "%s", GetTextAddr(temp1));
                } else if (temp2 != -1) {
                    sprintf(String2[1], "%s", GetTextAddr(temp2));
                } else {
                    sprintf(String2[1], "%s", GetTextAddr(74));
                }
                PCVar4[i] = String2[1];
                Var3[i] = -32768;
            } else if (PMW_GetPManager(ViewPlayer) && SkillOrder[i] == 71) {
                PCVar4[i] = GetTextAddr(1998);
            } else {
                PCVar4[i] = "";
            }
        } else {
            Var2[i] = -1;
            Var6[i] = -1;
            LVar1[i] = 0x80000000;
            Var3[i] = -32768;
            PCVar2[i] = GetTextAddr(-1);
            PCVar4[i] = GetTextAddr(-1);
        }
    }

    Var4[0] = 412;
    Var4[1] = 413;
    Var4[2] = 243;
    Var4[3] = 956;
    Var4[4] = 198;

    sprintf(String7[0], "%d", PMW_GetApps(ViewPlayer));
    PCVar3[0] = String7[0];

    sprintf(String7[1], "%d", PlayerInfo[ViewPlayer].FakeApps);
    PCVar3[1] = String7[1];

    if (PMW_GetPositionType(ViewPlayer) == PTYPE_KPR) {
        Var8[0] = FCOL_spare1;
        Var4[1] = 413;
        Var5[3] = PMW_GetGoals(ViewPlayer);
    } else {
        Var8[0] = FCOL_White;
        Var5[3] = PMW_GetGoals(ViewPlayer);
    }

    Var5[5] = -32768;
    Var5[4] = PlayerInfo[ViewPlayer].FakeGoals;
    Var5[6] = PMW_GetPerformance(ViewPlayer);
    Var5[8] = -32768;
    Var5[9] = -32768;
    Var5[10] = -32768;
    Var5[11] = -32768;
    Var5[7] = PlayerInfo[ViewPlayer].FakePerformance * 2;

    sprintf(String7[3], "%d", PMW_GetDisPoints(ViewPlayer));    // BUG: String7 has three lines
    PCVar3[3] = String7[3];

    Var5[12] = PlayerInfo[ViewPlayer].FakeDispoints;
    Var1[2] = 729;

    YesNo = 249;

    if (PMW_GetInjuryFlag(ViewPlayer)) {
        YesNo = 248;
        injurytype = PMW_InjuryType(ViewPlayer);
        if (injurytype) {
            short injurytime;    // our name

            injurytime = PMW_GetInjuryTime(ViewPlayer);
            if (injurytime < 26) {
                sprintf(String4, "%s %d %s", GetTextAddr(injurytype + 200), injurytime, GetTextAddr(748));
            } else {
                sprintf(String4, "%s %s", GetTextAddr(injurytype + 200), GetTextAddr(1178));
            }
        } else {
            sprintf(String4, "%s", GetTextAddr(200));
        }
    } else if (!PMW_IsPlayerMatchFit(ViewPlayer)) {
        YesNo = 248;
        sprintf(String4, "%s", GetTextAddr(2458));
    } else {
        sprintf(String4, "%s", GetTextAddr(-1));
    }

    if (PMW_IsHeSuspended(ViewPlayer)) {
        YesNo = 248;
        sprintf(String5, "%s", GetTextAddr(171));
    } else {
        sprintf(String5, "%s", GetTextAddr(-1));
    }

    if (PMW_GetOnLoan(ViewPlayer) == 1) {
        if (PMW_GetInjuryFlag(ViewPlayer) == 1 && PMW_IsHeSuspended(ViewPlayer) && CheckForNextComp(ViewSquad) < 4) {
            YesNo = 248;
        } else {
            YesNo = 249;
        }
        sprintf(String4, "%s %s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetClub(ViewPlayer)))), GetTextAddr(1180));
    }

    sprintf(String3, "%s: %s", GetTextAddr(905), GetTextAddr(YesNo));
    PCVar1[1] = String3;
    PCVar1[2] = String4;
    PCVar1[3] = String5;
    PCVar1[4] = String6;
}

/*
================
Func_Back

Back to the screen from which the player of the game came here
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    if (GoneToPlayerInfoFromSellingScreen == 1) {
        MenuOption = MenuCameFrom;
        ViewPlayer = OldViewPlayer;
        return MENU_EXIT;
    }

    if (PlayerMenu_CameFrom != -1) {
        if (PlayerMenu_CameFrom == MENU_M_MN30_2 || PlayerMenu_CameFrom == MENU_M_MN30_3) {
            INeedToReset = FALSE;
        }
        MenuOption = PlayerMenu_CameFrom;
    } else if (MenuCameFrom != PlayerMenu_CameFrom) {
        if (PlayerMenu_CameFrom == MENU_M_MN30_2 || PlayerMenu_CameFrom == MENU_M_MN30_3) {
            INeedToReset = FALSE;
        }
        MenuOption = MenuCameFrom;
    } else {
        MenuOption = MENU_A_MN1;
    }
    SquadMenu_CameFrom = MENU_M_MN4;
    return MENU_EXIT;
}

/*
================
Func_ContractTerms

On to Menu_G_MN3 with the terms of the contract. No button calls it.
================
*/
static short Func_ContractTerms(HOTSPOT_ITEM *HS_Ptr)
{
    if (GoneToPlayerInfoFromSellingScreen == 1) {
        MenuOption = MenuCameFrom;
        ViewPlayer = OldViewPlayer;
        return MENU_EXIT;
    }
    MenuOption = MENU_G_MN3;
    return MENU_EXIT;
}

/*
================
Func_ShortList

Puts the player on the short list, or takes him off it after a question
================
*/
static short Func_ShortList(HOTSPOT_ITEM *HS_Ptr)
{
    static MachineHotspotT hotspotchecktext[3] = {
        { 248, 296, 140, 30, 249, 10, 0, 0 },
        { 392, 296, 140, 30, 248, 10, 0, 0 },
        { 0, 0, 0, 0, -1, 10, 0, 0 }
    };
    if (ShortList_Verify(ViewPlayer) != 0) {
        if (DoHotspotBox(GetTextAddr(425), 0, hotspotchecktext) == 1) {
            return MENU_REDRAW;
        }
        ShortList_Remove_Player(ViewPlayer);
        return MENU_REDRAW;
    }
    ShortList_Add_Player(ViewPlayer);
    return MENU_REDRAW;
}

/*
================
Func_Buy

Makes a first bid for the player, without a price, or goes on to the screen for the price. It says why when that can't be: the player isn't for sale, his
club would have fewer than 16 players, he doesn't want to come, there are four bids already, or the squad is full.
================
*/
static short Func_Buy(HOTSPOT_ITEM *HS_Ptr)
{
    short valid = 0;
    short slot;
    short bidposition;
    long wagelimit;
    short loop;

    if (GoneToPlayerInfoFromSellingScreen == 1) {
        MenuOption = MenuCameFrom;
        ViewPlayer = OldViewPlayer;
        return MENU_EXIT;
    }

    if (ViewPlayer >= ACTIVE_PLAYERS) {
        DoMessageBox(GetTextAddr(1143), 0);
        return MENU_REDRAW;
    }

    if (PMW_GetWage(ViewPlayer) == 0) {
        DoMessageBox(GetTextAddr(1143), 0);
        return MENU_REDRAW;
    }

    if (PMW_GetClub(ViewPlayer) < 250) {
        if (PMW_GetSquadSize(PMW_GetClub(ViewPlayer)) < 16) {
            DoMessageBox(GetTextAddr(1147), 0);
            return MENU_REDRAW;
        }
    }

    wagelimit = PMW_FindClubWageBudget(PMW_FindHumanTeam());
    wagelimit = PMW_PriceRounding25(wagelimit);

    if (PMW_DummyOfferContract(ViewPlayer, PMW_FindHumanTeam(), PMW_GetAge(ViewPlayer) / 16, 1, 1, wagelimit, &ContractHappy) == 0) {
        DoMessageBox(GetTextAddr(1149), 0);
        ClearSales(ViewPlayer);
        return MENU_REDRAW;
    }

    for (loop = 0; loop < 4; loop++) {
        if (PMW_GetBidPlayer(PMW_FindHumanTeam(), loop) == -1) {
            valid++;
        }
    }

    if (PMW_GetActualSquadSize(PMW_FindHumanTeam()) >= 32) {
        valid = -1;
    }

    if (PMW_CheckForMaxBids(PMW_FindHumanTeam(), ViewPlayer) < 5 && valid > 0) {
        if (PMW_FindBoardValuation(ViewPlayer) == 0) {
            if (PMW_GetBidPlayer(PMW_FindHumanTeam(), 0) == -1) {
                bidposition = 0;
            } else if (PMW_GetBidPlayer(PMW_FindHumanTeam(), 1) == -1) {
                bidposition = 1;
            } else if (PMW_GetBidPlayer(PMW_FindHumanTeam(), 2) == -1) {
                bidposition = 5;
            } else if (PMW_GetBidPlayer(PMW_FindHumanTeam(), 3) == -1) {
                bidposition = 11;
            }

            if (PMW_SetBids(PMW_FindHumanTeam(), ViewPlayer, 0, bidposition, 0) != -1 && PMW_FindBidInfo(ViewPlayer) == -1) {
                PMW_SetBidInfo(ViewPlayer, slot);    // BUG: slot was never set
            }
            return MENU_REDRAW;
        }

        BuyingTeam = PMW_FindHumanTeam();
        MenuOption = MENU_M_MN9;
        return MENU_EXIT;
    }

    if (valid == 0) {
        DoMessageBox(GetTextAddr(1150), 0);
    } else if (valid == -1) {
        DoMessageBox(GetTextAddr(1151), 0);
    } else {
        DoMessageBox(GetTextAddr(1152), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Loan

Asks the player's club for him on loan, or says why that can't be: he is a player manager or not on the loan list, his club plays in the same division or
would have fewer than 16 players, he costs too much, he is the club's own, he has been asked for already, or there is no room.
================
*/
static short Func_Loan(HOTSPOT_ITEM *HS_Ptr)
{
    short valid = 0;
    short slot;
    short bidposition;
    short loop;

    if (GoneToPlayerInfoFromSellingScreen == 1) {
        MenuOption = MenuCameFrom;
        ViewPlayer = OldViewPlayer;
        return MENU_EXIT;
    }

    if (PMW_GetPManager(ViewPlayer) == 1) {
        DoMessageBox(GetTextAddr(1133), 0);
        return MENU_REDRAW;
    }

    if (PMW_GetLoanList(ViewPlayer) == 0) {
        DoMessageBox(GetTextAddr(1134), 0);
        return MENU_REDRAW;
    }

    if (PMW_GetNation(PMW_GetClub(ViewPlayer)) == PMW_GetBase()) {
        if (GetRealLeagueDiv(PMW_GetClub(ViewPlayer)) == GetRealLeagueDiv(PMW_FindHumanTeam())) {
            DoMessageBox(GetTextAddr(1179), 0);
            return MENU_REDRAW;
        }
    }

    if (PMW_GetWage(ViewPlayer) > PMW_FindClubWageBudget(PMW_FindHumanTeam()) * 3) {
        DoMessageBox(GetTextAddr(1172), 0);
        return MENU_REDRAW;
    }

    if (PMW_GetWage(ViewPlayer) == 0) {
        DoMessageBox(GetTextAddr(1135), 0);
        return MENU_REDRAW;
    }

    if (ViewPlayer >= ACTIVE_PLAYERS) {
        DoMessageBox(GetTextAddr(1135), 0);
        return MENU_REDRAW;
    }

    if (PMW_GetClub(ViewPlayer) == PMW_FindHumanTeam() && PMW_GetOnLoan(ViewPlayer) == 0) {
        DoMessageBox(GetTextAddr(1135), 0);
        return MENU_REDRAW;
    }

    if (PMW_HaveIBidPlayer(1, ViewPlayer) == 0) {
        DoMessageBox(GetTextAddr(1136), 0);
        return MENU_REDRAW;
    }

    if (PMW_Roll_Bids(1, ViewPlayer) == 0) {
        DoMessageBox(GetTextAddr(1137), 0);
        return MENU_REDRAW;
    }

    if (PMW_GetClub(ViewPlayer) < 250) {
        if (PMW_GetSquadSize(PMW_GetClub(ViewPlayer)) < 16) {
            DoMessageBox(GetTextAddr(1138), 0);
            return MENU_REDRAW;
        }
    }

    for (loop = 0; loop < 4; loop++) {
        if (PMW_GetBidPlayer(PMW_FindHumanTeam(), loop) == -1) {
            valid++;
        }
    }

    if (PMW_GetActualSquadSize(PMW_FindHumanTeam()) >= 32) {
        valid = -1;
    }

    if (PMW_CheckForMaxBids(PMW_FindHumanTeam(), ViewPlayer) < 5 && valid > 0) {
        if (PMW_GetBidPlayer(PMW_FindHumanTeam(), 0) == -1) {
            bidposition = 0;
        } else if (PMW_GetBidPlayer(PMW_FindHumanTeam(), 1) == -1) {
            bidposition = 1;
        } else if (PMW_GetBidPlayer(PMW_FindHumanTeam(), 2) == -1) {
            bidposition = 5;
        } else if (PMW_GetBidPlayer(PMW_FindHumanTeam(), 3) == -1) {
            bidposition = 11;
        } else {
            bidposition = -1;
        }

        if (PMW_SetBids(PMW_FindHumanTeam(), ViewPlayer, 100, bidposition, 0) != -1 && PMW_FindBidInfo(ViewPlayer) == -1) {
            PMW_SetBidInfo(ViewPlayer, slot);    // BUG: slot was never set
            MenuOption = MENU_M_MN22;
            return MENU_EXIT;
        }
        return MENU_REDRAW;
    }

    if (valid == 0) {
        DoMessageBox(GetTextAddr(1139), 0);
    } else if (valid == -1) {
        DoMessageBox(GetTextAddr(1140), 0);
    } else {
        DoMessageBox(GetTextAddr(1141), 0);
    }
    return MENU_REDRAW;
}

/*
================
Func_Contract

On to the talks about a new contract, or says why there are none: the club isn't the player's own, the player is a player manager, his wage or the time that
his contract still runs
================
*/
static short Func_Contract(HOTSPOT_ITEM *HS_Ptr)
{
    short team;

    printf("\n1 PlayerNo:%d\n", ViewPlayer);
    if (GoneToPlayerInfoFromSellingScreen == 1) {
        MenuOption = MenuCameFrom;
        ViewPlayer = OldViewPlayer;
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
Func_LoanList

Puts the player on the loan list or takes him off it. He goes on it without a sale status.
================
*/
static short Func_LoanList(HOTSPOT_ITEM *HS_Ptr)
{
    if (GoneToPlayerInfoFromSellingScreen == 1) {
        MenuOption = MenuCameFrom;
        ViewPlayer = OldViewPlayer;
        return MENU_EXIT;
    }
    if (PMW_GetLoanList(ViewPlayer) == 1) {
        PMW_SetLoanList(ViewPlayer, FALSE);
        return MENU_REDRAW;
    }
    PMW_SetLoanList(ViewPlayer, TRUE);
    PMW_SetSaleStatus(ViewPlayer, 0);
    return MENU_REDRAW;
}

/*
================
Func_TransferList

Puts the player on the transfer list or takes him off it, like Func_LoanList()
================
*/
static short Func_TransferList(HOTSPOT_ITEM *HS_Ptr)
{
    if (GoneToPlayerInfoFromSellingScreen == 1) {
        MenuOption = MenuCameFrom;
        ViewPlayer = OldViewPlayer;
        return MENU_EXIT;
    }
    if (PMW_GetTxList(ViewPlayer) == 1) {
        PMW_SetTxList(ViewPlayer, FALSE);
        return MENU_REDRAW;
    }
    PMW_SetTxList(ViewPlayer, TRUE);
    PMW_SetSaleStatus(ViewPlayer, 0);
    return MENU_REDRAW;
}

/*
================
Func_SetSalePrice

On to Menu_M_MN15, where the player gets his price
================
*/
static short Func_SetSalePrice(HOTSPOT_ITEM *HS_Ptr)
{
    if (GoneToPlayerInfoFromSellingScreen == 1) {
        MenuOption = MenuCameFrom;
        ViewPlayer = OldViewPlayer;
        return MENU_EXIT;
    }
    MenuOption = MENU_M_MN15;
    return MENU_EXIT;
}

/*
================
Func_PerformanceBreakdown

On to Menu_S_MN18 with the player's performance in detail. No button calls it.
================
*/
static short Func_PerformanceBreakdown(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_S_MN18;
    return MENU_EXIT;
}

/*
================
Func_Release

Ends the player's contract, for the wage of the time that it still runs, when the club has the money and the player of the game says yes
================
*/
static short Func_Release(HOTSPOT_ITEM *HS_Ptr)
{
    static MachineHotspotT hotspotchecktext[3] = {
        { 248, 296, 140, 30, 248, 10, 0, 0 },
        { 392, 296, 140, 30, 249, 10, 0, 0 },
        { 0, 0, 0, 0, -1, 10, 0, 0 }
    };
    static char string[100];
    long pay;

    if (GoneToPlayerInfoFromSellingScreen == 1) {
        MenuOption = MenuCameFrom;
        ViewPlayer = OldViewPlayer;
        return MENU_EXIT;
    }

    pay = PMW_GetWage(ViewPlayer);
    pay *= PMW_GetContract(ViewPlayer) * 4;

    if (PMW_FindClubBudget(ViewSquad) < pay) {
        DoMessageBox(GetTextAddr(1168), 0);
        return MENU_REDRAW;
    }

    sprintf(string, GetTextAddr(768));
    strcat(string, " ");
    strcat(string, GetTextAddr(1033));
    strcat(string, Price2Str(pay));
    strcat(string, ".");

    if (DoHotspotBox(string, 0, hotspotchecktext) == 0) {
        return MENU_REDRAW;
    }

    Finance.ContractTerminations += pay;
    Finance.Cum_ContractTerminations += pay;
    PMW_ChangeBalance(ViewSquad, -pay);
    PMW_ChangeBalance(TEAM_NONE, pay);
    PMW_SetTxList(ViewPlayer, TRUE);
    PMW_SetClub(ViewPlayer, TEAM_NONE);
    PMW_SetLoanFromTeam(ViewPlayer, TEAM_NONE);
    PMW_SetWage(ViewPlayer, 1);
    PMW_StoreClubHistory(ViewPlayer, ViewSquad, 0, 0, 10);
    MenuOption = PlayerMenu_CameFrom;
    return MENU_EXIT;
}

/*
================
Func_ViewAvailableOrContract

Turns ViewingAvailable around. No button calls it, and nothing else reads it.
================
*/
static short Func_ViewAvailableOrContract(HOTSPOT_ITEM *HS_Ptr)
{
    if (ViewingAvailable) {
        ViewingAvailable = FALSE;
    } else {
        ViewingAvailable = TRUE;
    }
    return MENU_REDRAW;
}

/*
================
Func_ExitSquad

Takes the player out of the squad of the national team, when the button is pressed
================
*/
static short Func_ExitSquad(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();
    if (MouseButtons & BUTTON_CROSS) {
        SetIntSquad(ViewPlayer, FALSE);
        MenuOption = MENU_M_MN7;
        return MENU_EXIT;
    }
    return MENU_NOEXIT;
}

/*
================
Func_EnterSquad

Puts the player into the squad of the national team, when the button is pressed and there are fewer than 32
================
*/
static short Func_EnterSquad(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();
    if (MouseButtons & BUTTON_CROSS) {
        GetSquad(Base);
        if (SquadCount < 32) {
            SetIntSquad(ViewPlayer, TRUE);
            MenuOption = MENU_M_MN7;
            return MENU_EXIT;
        }
    }
    return MENU_NOEXIT;
}

/*
================
WhatInitTicks

Marks in the menu of an own player whether he is on the loan list and on the transfer list
================
*/
static short WhatInitTicks(DROP_MENU_HEADER *DMHPtr, DROP_MENU_ITEM *MenuPtr)
{
    short i = 0;    // our name

    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM || MenuPtr[i].Type == DDMI_ITEM_LPTR) {
            MenuPtr[i].Status = DDMI_ACTIVE;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    if (PMW_GetClub(ViewPlayer) == PMW_FindHumanTeam()) {
        if (PMW_GetLoanList(ViewPlayer) == 1) {
            MenuPtr[1].Status |= DDMI_TICKED;
        }
        if (PMW_GetTxList(ViewPlayer) == 1) {
            MenuPtr[2].Status |= DDMI_TICKED;
        }
    }
    return MENU_DDM_STAY;
}

/*
================
PopUp_What_Init

Marks the menu before it opens, by WhatInitTicks()
================
*/
static short PopUp_What_Init(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *menu_ptr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;    // our name

    return WhatInitTicks(DMHPtr, menu_ptr);
}

/*
================
DoOneShadedBox

A dark box without a frame
================
*/
void DoOneShadedBox(short x, short y, short w, short h, short Fill)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
}

static MENU_ITEM Menu_Tab2[] = {
    { M_SPECIAL, { { 32, 0, 576, 20 } }, TableShadedBarSpecial, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
SubliminalDundeeCakeParalysis

The line below the player's name: nationality, position and number, whether he plays left, right or centre, and his age
================
*/
static void SubliminalDundeeCakeParalysis(short x, short y, short w, short h, short tabrow)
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

static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

static MENU_ITEM YourPlayer[] = {
    { EXMTP_BUTTON_LPTR, { { 65, 457, 253, 20 } }, Var7, Func_ShortList },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) 788, Func_ExitSquad },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM NotYourPlayer[] = {
    { EXMTP_BUTTON_LPTR, { { 65, 457, 253, 20 } }, Var7, Func_ShortList },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) 766, Func_EnterSquad },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab1[] = {
    { M_SPECIAL, { { 32, 0, 576, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_SPTR, { { 42, 2, ALIGN_TOPLEFT, 2 } }, Var2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 176, 2, ALIGN_TOPLEFT, 2 } }, Var3, NULL },
    { M_TEXT_SPTR, { { 176, 2, ALIGN_TOPLEFT, 2 } }, Var6, NULL },
    { M_TEXT_PTR_CPTR, { { 176, 2, ALIGN_TOPLEFT, 4 } }, PCVar2, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_NUMBER_LPTR, { { 176, 2, ALIGN_TOPLEFT, 8 } }, LVar1, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_SPTR, { { 216, 2, ALIGN_TOPLEFT, 2 } }, &Var2[9], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 350, 2, ALIGN_TOPLEFT, 2 } }, &Var3[9], NULL },
    { M_TEXT_SPTR, { { 350, 2, ALIGN_TOPLEFT, 2 } }, &Var6[9], NULL },
    { M_TEXT_PTR_CPTR, { { 350, 2, ALIGN_TOPLEFT, 4 } }, &PCVar2[9], NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_NUMBER_LPTR, { { 350, 2, ALIGN_TOPLEFT, 8 } }, &LVar1[9], NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_SPTR, { { 390, 2, ALIGN_TOPLEFT, 2 } }, &Var2[18], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 524, 2, ALIGN_TOPLEFT, 2 } }, &Var3[18], NULL },
    { M_TEXT_SPTR, { { 524, 2, ALIGN_TOPLEFT, 2 } }, &Var6[18], NULL },
    { M_TEXT_PTR_CPTR, { { 524, 2, ALIGN_TOPLEFT, 4 } }, &PCVar2[18], NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_NUMBER_LPTR, { { 524, 2, ALIGN_TOPLEFT, 8 } }, &LVar1[18], NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN4[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN4, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, &PCVar1[4], NULL },
    { M_SPECIAL, { { 32, 68, 576, 30 } }, DoOneShadedBox, NULL },
    { M_SPECIAL, { { 32, 68, 576, 30 } }, Draw_OutlineSpecial, NULL },
    { M_SPECIAL, { { 320, 70, 0, 0 } }, SubliminalDundeeCakeParalysis, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 96, 9, 20 } }, Menu_Tab1, NULL },
    { M_SPECIAL, { { 32, 96, 576, 180 } }, Draw_OutlineSpecial, NULL },
    { M_TABLE, { { 0, 280, 1, 20 } }, Menu_Tab2, NULL },
    { M_SPECIAL, { { 32, 280, 576, 20 } }, Draw_OutlineSpecial, NULL },
    { M_TEXT_PTR_CPTR, { { 42, 282, ALIGN_TOPLEFT, 4 } }, &PCVar1[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Red, NULL },
    { M_TEXT_PTR_CPTR, { { 176, 282, ALIGN_TOPLEFT, 4 } }, &PCVar1[2], NULL },
    { M_TEXT_PTR_CPTR, { { 398, 282, ALIGN_TOPLEFT, 4 } }, &PCVar1[3], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 0, 304, 6, 20 } }, Menu_Tab2, NULL },
    { M_SPECIAL, { { 32, 304, 576, 120 } }, Draw_OutlineSpecial, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_IMM, { { 470, 306, ALIGN_TOP, 0 } }, (void *) 1468, NULL },
    { M_TEXT_IMM, { { 296, 306, ALIGN_TOP, 0 } }, (void *) 173, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 42, 326, ALIGN_TOPLEFT, 0 } }, Var4, NULL },
    { M_TEXT_SPTR, { { 42, 346, ALIGN_TOPLEFT, 0 } }, &Var4[1], NULL },
    { M_TEXT_SPTR, { { 42, 366, ALIGN_TOPLEFT, 0 } }, &Var4[2], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var8, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 42, 386, ALIGN_TOPLEFT, 0 } }, &Var4[4], NULL },
    { M_TEXT_PTR_CPTR, { { 296, 326, ALIGN_TOP, 4 } }, &PCVar3[1], NULL },
    { M_TEXT_PTR_CPTR, { { 470, 326, ALIGN_TOP, 4 } }, PCVar3, NULL },
    { M_NUMBER_SPTR, { { 296, 346, ALIGN_TOP, 0 } }, &Var5[4], NULL },
    { M_NUMBER_SPTR, { { 470, 346, ALIGN_TOP, 0 } }, &Var5[3], NULL },
    { M_NUMBER_SPTR, { { 296, 366, ALIGN_TOP, 0 } }, &Var5[7], NULL },
    { M_NUMBER_SPTR, { { 470, 366, ALIGN_TOP, 0 } }, &Var5[6], NULL },
    { M_TEXT_PTR_CPTR, { { 470, 386, ALIGN_TOP, 4 } }, &PCVar3[3], NULL },
    { M_NUMBER_SPTR, { { 296, 386, ALIGN_TOP, 0 } }, &Var5[12], NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr2, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
