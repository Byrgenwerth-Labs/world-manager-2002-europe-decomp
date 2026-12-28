// g_mn0.c -- choosing the captain and the takers of free kicks, corners and penalties

#include "common.h"

void SetMenuTableRows(short Number);

static short GiveMeStatsInternal(short stat, short player);
static short GiveMeDataValue(short player, short stat);
static short GetValue(short player, short Skill);
static short Func_InitStatPopUp(DROP_MENU_HEADER *DMHPtr);
static short Func_InitDataPopUp(DROP_MENU_HEADER *DMHPtr);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_Captain(HOTSPOT_ITEM *HS_Ptr);
static short Func_Freekick(HOTSPOT_ITEM *HS_Ptr);
static short Func_Corner(HOTSPOT_ITEM *HS_Ptr);
static short Func_Penalty(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static void ShadeAssign(short x, short y, short w, short h, short tabrow);
static short Func_Player(HOTSPOT_ITEM *HS_Ptr);
static short Func_Player2(HOTSPOT_ITEM *HS_Ptr);
static void DoStatColour(short x, short y, short w, short h, short tabrow);
static short Func_InitStatPopUp1(DROP_MENU_HEADER *DMHPtr);
static short Func_InitStatPopUp2(DROP_MENU_HEADER *DMHPtr);
static short Func_InitStatPopUp3(DROP_MENU_HEADER *DMHPtr);
static short Func_InitStatPopUp4(DROP_MENU_HEADER *DMHPtr);
static short Func_InitStatPopUp5(DROP_MENU_HEADER *DMHPtr);
static short Func_InitStatPopUp6(DROP_MENU_HEADER *DMHPtr);
static short Func_StatPopUp(DROP_MENU_HEADER *DMHPtr);
static short Func_InitDataPopUp1(DROP_MENU_HEADER *DMHPtr);
static short Func_InitDataPopUp2(DROP_MENU_HEADER *DMHPtr);
static short Func_InitDataPopUp3(DROP_MENU_HEADER *DMHPtr);
static short Func_DataPopUp(DROP_MENU_HEADER *DMHPtr);

static short ShortNewOrder2[] =
        { 478, 479, 477, 476, 480, 475, 481, 492, 1510, 482, 483, 486, 484, 485, 488, 489, 490, 491, -1 };
static short ShortNewOrder[] =
        { 478, 479, 477, 476, 480, 475, 481, 492, 1510, 482, 483, 486, 484, 485, 488, 489, 490, 491, -1 };
static short SortOrder[] = {
    SORT_PASSING, SORT_SHOOTING, SORT_TACKLING, SORT_HEADING, SORT_DRIBBLING, SORT_KEEPING, SORT_CONTROL,
    SORT_LEADERSHIP, SORT_SPIRIT, SORT_DEADBALL, SORT_PACE, SORT_STAMINA, SORT_AGILITY, SORT_POWER,
    SORT_VISION, SORT_COMPOSURE, SORT_AGGRESSION, SORT_INTELLIGENCE, SORT_NONE
};
short DataOrd[] = { 62, 64, 255, 61 };
short ShortDataOrd[] = { 1876, 683, 1331, 61 };
static short NeverBeenHereBefore = 1;
short Stats[6][6];
short CurentDisplay[6];
static short Flag;
static short Sort;
static short Scroll;
static short DisplayOrder[32];
static short ColumnClickedOn;
static short FColour[6];
static short PlayerNum;
static short PlayerNum2;
static short PlayerRow2;
static short ColumnStat[3];
static short ColumnPicked;

static DROP_MENU_ITEM PopUp_ColumnStat1[];
static DROP_MENU_ITEM PopUp_ColumnStat2[];
static DROP_MENU_ITEM PopUp_ColumnStat3[];
static DROP_MENU_ITEM PopUp_ColumnStat4[];
static DROP_MENU_ITEM PopUp_ColumnStat5[];
static DROP_MENU_ITEM PopUp_ColumnStat6[];
static DROP_MENU_ITEM PopUp_Data1[];
static DROP_MENU_ITEM PopUp_Data2[];
static DROP_MENU_ITEM PopUp_Data3[];
static MENU_ITEM Menu_Tab1[];
static MENU_ITEM Menu_Tab2[];

/*
================
GiveMeStatsInternal

One ability of a player, by its place in ShortNewOrder[], or -32768 for an unknown entry
================
*/
static short GiveMeStatsInternal(short stat, short player)
{
    switch (ShortNewOrder[stat]) {
    case 475:
        return PMW_GetAbilityStat(player, STAT_KEEPING);

    case 476:
        return PMW_GetAbilityStat(player, STAT_HEADING);

    case 477:
        return PMW_GetAbilityStat(player, STAT_TACKLING);

    case 478:
        return PMW_GetAbilityStat(player, STAT_PASSING);

    case 479:
        return PMW_GetAbilityStat(player, STAT_SHOOTING);

    case 480:
        return PMW_GetAbilityStat(player, STAT_DRIBBLING);

    case 481:
        return PMW_GetAbilityStat(player, STAT_CONTROL);

    case 482:
        return PMW_GetAbilityStat(player, STAT_DEADBALL);

    case 483:
        return PMW_GetPhysicalStat(player, STAT_PACE);

    case 484:
        return PMW_GetPhysicalStat(player, STAT_AGILITY);

    case 485:
        return PMW_GetPhysicalStat(player, STAT_POWER);

    case 486:
        return PMW_GetPhysicalStat(player, STAT_STAMINA);

    case 488:
        return PMW_GetPhysicalStat(player, STAT_VISION);

    case 489:
        return PMW_GetPhysicalStat(player, STAT_COMPOSURE);

    case 490:
        return PMW_GetPersonalityStat(player, STAT_AGGRESSION);

    case 491:
        return PMW_GetPersonalityStat(player, STAT_INTELLIGENCE);

    case 492:
        return PMW_GetPersonalityStat(player, STAT_LEADERSHIP);

    case 1510:
        return PMW_GetPersonalityStat(player, STAT_SPIRIT) / 2;

    default:
        return -32768;
    }
}

/*
================
GiveMeStats

What one of the six ability columns shows of a player, capped at 100
================
*/
short GiveMeStats(short stat, short player)
{
    short val;    // our name

    val = GiveMeStatsInternal(stat, player);
    if (val > 100) {
        val = 100;
    }
    return val;
}

/*
================
GiveMeDataValue

What one of the three data columns shows of a player, by the text in DataOrd[ColumnStat[stat]]: matches, goals, form, age and so on.
Goalkeepers get -32768 for goals, and players without a last-match rating get -32768 for that.
================
*/
static short GiveMeDataValue(short player, short stat)
{
    switch (DataOrd[ColumnStat[stat]]) {
    case 62:
        return PMW_GetApps(player);

    case 64:
        if (PMW_GetPositionType(player) != PTYPE_KPR) {
            return PMW_GetGoals(player);
        } else {
            return -32768;
        }

    case 255:
        return PMW_GetPlayerForm(player);

    case 61:
        return PMW_GetAge(player);

    case 67:
        return PMW_GetPerformance(player);

    case 244:
        return PMW_GetMorale(player);

    case 1057:
        return PMW_GetMatchFitness(player);

    case 245:
        return PMW_GetFitness(player);

    case 246:
        return PMW_GetFatigue(player);

    case 247:
        return PMW_GetDisPoints(player);

    case 1092:
        return PMW_GetExperience(player);

    case 1870: {
        short tempplayer;
        short loop;
        short t;

        tempplayer = -1;
        for (loop = 0; loop < 16; loop++) {
            if (player == LastHumanGamePlayerStats[loop].Number) {
                tempplayer = loop;
            }
        }
        if (tempplayer >= 0) {
            t = LastHumanGamePlayerStats[tempplayer].Stats.Performance;
        } else {
            t = -32768;
        }
        if (t <= 0) {
            t = -32768;
        }
        return t;
    }

    case 1058:
        return PMW_GetPlayerConfidence(player);

    default:
        ExitPrintf("DisplaySort() SortByType Invaild Value");
        return -1;
    }
}

/*
================
GetValue

One ability of a player by its text number Skill, or 0 for 402 and unknown numbers
================
*/
static short GetValue(short player, short Skill)
{
    switch (Skill) {
    case 41:
        return PMW_GetAbilityStat(player, STAT_KEEPING);

    case 42:
        return PMW_GetAbilityStat(player, STAT_HEADING);

    case 43:
        return PMW_GetAbilityStat(player, STAT_TACKLING);

    case 44:
        return PMW_GetAbilityStat(player, STAT_PASSING);

    case 45:
        return PMW_GetAbilityStat(player, STAT_SHOOTING);

    case 46:
        return PMW_GetAbilityStat(player, STAT_DRIBBLING);

    case 47:
        return PMW_GetAbilityStat(player, STAT_CONTROL);

    case 48:
        return PMW_GetAbilityStat(player, STAT_DEADBALL);

    case 49:
        return PMW_GetPhysicalStat(player, STAT_PACE);

    case 50:
        return PMW_GetPhysicalStat(player, STAT_AGILITY);

    case 51:
        return PMW_GetPhysicalStat(player, STAT_POWER);

    case 52:
        return PMW_GetPhysicalStat(player, STAT_STAMINA);

    case 53:
        return PMW_GetPhysicalStat(player, STAT_RESILIENCE);

    case 54:
        return PMW_GetPhysicalStat(player, STAT_VISION);

    case 55:
        return PMW_GetPhysicalStat(player, STAT_COMPOSURE);

    case 56:
        return PMW_GetPersonalityStat(player, STAT_AGGRESSION);

    case 57:
        return PMW_GetPersonalityStat(player, STAT_INTELLIGENCE);

    case 833:
        return PMW_GetPersonalityStat(player, STAT_SPIRIT) / 2;

    case 402:
        return 0;

    default:
        printf("GiveMeValuefor(): Passing an invalid skill\n");
        return 0;
    }
}

/*
================
Init_G_MN0

Sets up the screen for choosing the captain and the takers of free kicks, corners and penalties. The top table lists the five chosen players for the
active duty and the bottom table the squad, with three data columns and six ability columns that can be changed or sorted by.
================
*/
void Init_G_MN0(void)
{
    short i;
    short j;
    short injurytype;

    ViewSquad = PMW_FindHumanTeam();

    if (IsItNewMenu()) {
        PMW_GetSquad(ViewSquad);
        PMW_PickSpareShirts(ViewSquad, 5, 0);
        ValidateTheDuties(ViewSquad);

        Auto_SetUp_Menus(3);

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown);
        EmployButton(BUTTON_TRIANGLE, Func_Back);

        Var10[0] = 2412;
        Var10[1] = I_TacticCaptain;

        for (i = 0; i < 6; i++) {
            FColour[i] = FCOL_White;
        }

        Var10[2] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));

        Scroll = 0;
        Sort = SORT_NONE;
        PlayerNum = -1;
        PlayerNum2 = -1;

        if (NeverBeenHereBefore == 1) {
            Flag = 0;
            ColumnPicked = 0;
            ColumnStat[0] = 0;
            ColumnStat[1] = 1;
            ColumnStat[2] = 2;

            CurentDisplay[0] = 17;
            CurentDisplay[1] = 16;
            CurentDisplay[2] = 14;
            CurentDisplay[3] = 15;
            CurentDisplay[4] = 8;
            CurentDisplay[5] = 7;

            Stats[0][0] = 17;
            Stats[0][1] = 16;
            Stats[0][2] = 14;
            Stats[0][3] = 15;
            Stats[0][4] = 8;
            Stats[0][5] = 7;

            Stats[1][0] = 16;
            Stats[1][1] = 13;
            Stats[1][2] = 15;
            Stats[1][3] = 1;
            Stats[1][4] = 0;
            Stats[1][5] = 9;

            Stats[2][0] = 8;
            Stats[2][1] = 16;
            Stats[2][2] = 13;
            Stats[2][3] = 15;
            Stats[2][4] = 0;
            Stats[2][5] = 9;

            Stats[3][0] = 6;
            Stats[3][1] = 7;
            Stats[3][2] = 13;
            Stats[3][3] = 16;
            Stats[3][4] = 9;
            Stats[3][5] = 1;

            NeverBeenHereBefore = 0;
        }
    }

    PMW_GetSquad(ViewSquad);
    i = 0;
    SquadCount = 0;
    while (i < 32 && Squad[i] != -1) {
        DisplayOrder[SquadCount] = Squad[i];
        SquadCount++;
        i++;
    }

    if (Sort == SORT_NONE) {
        SetAllSortListPSX(SORT_SHIRT, SORT_NUMBER, SORT_NONE, SORT_NONE);
    } else {
        SetAllSortListPSX(SortOrder[Sort], SORT_SHIRT, SORT_NUMBER, SORT_NONE);
    }
    qsort(DisplayOrder, SquadCount, sizeof(short), SortProcedure);

    for (i = 0; i < 11; i++) {
        if (DisplayOrder[i + Scroll] != -1) {
            Var1[i] = DisplayOrder[i + Scroll];

            if (PMW_GetOnLoan(DisplayOrder[i + Scroll]) && PMW_GetClub(DisplayOrder[i + Scroll]) != ViewSquad) {
                Var23[i] = -32768;
            } else {
                Var23[i] = GetTacticPosText(PMW_GetShirtNo(DisplayOrder[i + Scroll]) - 1, ViewSquad);
            }

            if (PMW_GetOnLoan(DisplayOrder[i + Scroll])) {
                Var14[i] = -32768;
            } else {
                if (PMW_GetShirtNo(DisplayOrder[i + Scroll]) && PMW_GetClub(DisplayOrder[i + Scroll]) == ViewSquad) {
                    Var14[i] = PMW_GetShirtNo(DisplayOrder[i + Scroll]);
                } else {
                    Var14[i] = -32768;
                }
            }

            Var20[i] = FCOL_White;
            if (PMW_GetInjuryFlag(DisplayOrder[i + Scroll])) {
                injurytype = PMW_InjuryType(DisplayOrder[i + Scroll]);

                if (injurytype <= 0) {
                    Var20[i] = FCOL_Green;
                } else if (injurytype < 8) {
                    Var20[i] = FCOL_Green;
                } else {
                    Var20[i] = FCOL_Green;
                }
            } else if (!PMW_IsPlayerMatchFit(DisplayOrder[i + Scroll])) {
                Var20[i] = FCOL_Green;
            } else if (CheckForNextComp(ViewSquad) < 4) {
                if (PMW_IsHeSuspended(DisplayOrder[i + Scroll])) {
                    Var20[i] = FCOL_Red;
                }
            } else if (PMW_GetIntDuty(DisplayOrder[i + Scroll])) {
                Var20[i] = FCOL_Green;
            } else if (PMW_GetOnLoan(DisplayOrder[i + Scroll]) == 1) {
                Var20[i] = FCOL_Cyan;
            }

            if (DisplayOrder[i + Scroll] >= ACTIVE_PLAYERS) {
                Var20[i] = FCOL_spare2;
            }

            for (j = 0; j < 5; j++) {
                switch (Flag) {
                case 0:
                default:
                    if (DisplayOrder[i + Scroll] == Cap[j]) {
                        Var20[i] = FCOL_Blue;
                    }
                    break;

                case 1:
                    if (DisplayOrder[i + Scroll] == Frk[j]) {
                        Var20[i] = FCOL_Blue;
                    }
                    break;

                case 2:
                    if (DisplayOrder[i + Scroll] == Cor[j]) {
                        Var20[i] = FCOL_Blue;
                    }
                    break;

                case 3:
                    if (DisplayOrder[i + Scroll] == Pen[j]) {
                        Var20[i] = FCOL_Blue;
                    }
                    break;
                }
            }

            if (PlayerNum == DisplayOrder[i + Scroll]) {
                Var20[i] = FCOL_Yellow;
            }

            Var6[i] = GiveMeStats(CurentDisplay[0], DisplayOrder[i + Scroll]);
            Var7[i] = GiveMeStats(CurentDisplay[1], DisplayOrder[i + Scroll]);
            Var8[i] = GiveMeStats(CurentDisplay[2], DisplayOrder[i + Scroll]);
            Var9[i] = GiveMeStats(CurentDisplay[3], DisplayOrder[i + Scroll]);
            Var3[i] = GiveMeStats(CurentDisplay[4], DisplayOrder[i + Scroll]);
            Var4[i] = GiveMeStats(CurentDisplay[5], DisplayOrder[i + Scroll]);

            Var16[i] = GiveMeDataValue(DisplayOrder[i + Scroll], 0);
            PCVar1[i] = GetTextAddr(-1);
            Var11[i] = GiveMeDataValue(DisplayOrder[i + Scroll], 1);
            PCVar2[i] = GetTextAddr(-1);
            Var12[i] = GiveMeDataValue(DisplayOrder[i + Scroll], 2);
            PCVar3[i] = GetTextAddr(-1);
        }
    }

    for (i = 0; i < 5; i++) {
        Var22[i] = FCOL_White;
    }

    for (i = 0; i < 6; i++) {
        Var17[i] = FColour[i];
        Var10[i + 3] = ShortNewOrder[CurentDisplay[i]];
    }

    Var13[7] = ShortDataOrd[ColumnStat[0]];
    Var13[8] = ShortDataOrd[ColumnStat[1]];
    Var13[9] = ShortDataOrd[ColumnStat[2]];

    Var13[1] = ShortNewOrder2[CurentDisplay[0]];
    Var13[2] = ShortNewOrder2[CurentDisplay[1]];
    Var13[3] = ShortNewOrder2[CurentDisplay[2]];
    Var13[4] = ShortNewOrder2[CurentDisplay[3]];
    Var13[5] = ShortNewOrder2[CurentDisplay[4]];
    Var13[6] = ShortNewOrder2[CurentDisplay[5]];

    if (SquadCount < 11) {
        SetMenuTableRows(SquadCount);
    } else {
        SetMenuTableRows(11);
    }

    for (i = 6; i < 10; i++) {
        Var17[i] = FCOL_White;
    }

    switch (Flag) {
    case 0:
    default:
        for (i = 0; i < 5; i++) {
            if (PMW_GetOnLoan(Cap[i]) && PMW_GetClub(Cap[i]) != ViewSquad) {
                Var23[i + 11] = -32768;
            } else {
                Var23[i + 11] = GetTacticPosText(PMW_GetShirtNo(Cap[i]) - 1, ViewSquad);
            }
            Var2[i] = Cap[i];
            Var17[6] = FCOL_Yellow;

            if (Cap[i] >= 0) {
                Var24[i] = GiveMeStats(CurentDisplay[0], Cap[i]);
                Var25[i] = GiveMeStats(CurentDisplay[1], Cap[i]);
                Var26[i] = GiveMeStats(CurentDisplay[2], Cap[i]);
                Var27[i] = GiveMeStats(CurentDisplay[3], Cap[i]);
                Var28[i] = GiveMeStats(CurentDisplay[4], Cap[i]);
                Var21[i] = GiveMeStats(CurentDisplay[5], Cap[i]);

                Var5[i] = GiveMeDataValue(Cap[i], 0);
                PCVar1[i + 11] = GetTextAddr(-1);
                Var18[i] = GiveMeDataValue(Cap[i], 1);
                PCVar2[i + 11] = GetTextAddr(-1);
                Var19[i] = GiveMeDataValue(Cap[i], 2);
                PCVar3[i + 11] = GetTextAddr(-1);

                if (PMW_GetOnLoan(Cap[i])) {
                    Var15[i] = -32768;
                } else {
                    if (PMW_GetShirtNo(Cap[i]) && PMW_GetClub(Cap[i]) == ViewSquad) {
                        Var15[i] = PMW_GetShirtNo(Cap[i]);
                    } else {
                        Var15[i] = -32768;
                    }
                }

                if (PMW_GetInjuryFlag(Cap[i])) {
                    injurytype = PMW_InjuryType(Cap[i]);

                    if (injurytype <= 0) {
                        Var22[i] = FCOL_Green;
                    } else if (injurytype < 8) {
                        Var22[i] = FCOL_Green;
                    } else {
                        Var22[i] = FCOL_Green;
                    }
                } else if (!PMW_IsPlayerMatchFit(Cap[i])) {
                    Var22[i] = FCOL_Green;
                } else if (CheckForNextComp(ViewSquad) < 4) {
                    if (PMW_IsHeSuspended(Cap[i])) {
                        Var22[i] = FCOL_Red;
                    }
                } else if (PMW_GetIntDuty(Cap[i])) {
                    Var22[i] = FCOL_Green;
                } else if (PMW_GetOnLoan(Cap[i]) == 1) {
                    Var22[i] = FCOL_Cyan;
                }

                if (Cap[i] >= ACTIVE_PLAYERS) {
                    Var22[i] = FCOL_spare2;
                }

                if (PlayerNum2 == Cap[i]) {
                    Var22[i] = FCOL_Yellow;
                }
            } else {
                Var15[i] = -32768;
                Var22[i] = FCOL_spare2;
            }
        }
        Var10[0] = 2412;
        break;

    case 1:
        for (i = 0; i < 5; i++) {
            if (PMW_GetOnLoan(Frk[i]) && PMW_GetClub(Frk[i]) != ViewSquad) {
                Var23[i + 11] = -32768;
            } else {
                Var23[i + 11] = GetTacticPosText(PMW_GetShirtNo(Frk[i]) - 1, ViewSquad);
            }
            Var2[i] = Frk[i];
            Var17[7] = FCOL_Yellow;

            if (Frk[i] >= 0) {
                Var24[i] = GiveMeStats(CurentDisplay[0], Frk[i]);
                Var25[i] = GiveMeStats(CurentDisplay[1], Frk[i]);
                Var26[i] = GiveMeStats(CurentDisplay[2], Frk[i]);
                Var27[i] = GiveMeStats(CurentDisplay[3], Frk[i]);
                Var28[i] = GiveMeStats(CurentDisplay[4], Frk[i]);
                Var21[i] = GiveMeStats(CurentDisplay[5], Frk[i]);

                Var5[i] = GiveMeDataValue(Frk[i], 0);
                PCVar1[i + 11] = GetTextAddr(-1);
                Var18[i] = GiveMeDataValue(Frk[i], 1);
                PCVar2[i + 11] = GetTextAddr(-1);
                Var19[i] = GiveMeDataValue(Frk[i], 2);
                PCVar3[i + 11] = GetTextAddr(-1);

                if (PMW_GetOnLoan(Frk[i])) {
                    Var15[i] = -32768;
                } else {
                    if (PMW_GetShirtNo(Frk[i]) && PMW_GetClub(Frk[i]) == ViewSquad) {
                        Var15[i] = PMW_GetShirtNo(Frk[i]);
                    } else {
                        Var15[i] = -32768;
                    }
                }

                if (PMW_GetInjuryFlag(Frk[i])) {
                    injurytype = PMW_InjuryType(Frk[i]);

                    if (injurytype <= 0) {
                        Var22[i] = FCOL_Green;
                    } else if (injurytype < 8) {
                        Var22[i] = FCOL_Green;
                    } else {
                        Var22[i] = FCOL_Green;
                    }
                } else if (!PMW_IsPlayerMatchFit(Frk[i])) {
                    Var22[i] = FCOL_Green;
                } else if (CheckForNextComp(ViewSquad) < 4) {
                    if (PMW_IsHeSuspended(Frk[i])) {
                        Var22[i] = FCOL_Red;
                    }
                } else if (PMW_GetIntDuty(Frk[i])) {
                    Var22[i] = FCOL_Green;
                } else if (PMW_GetOnLoan(Frk[i]) == 1) {
                    Var22[i] = FCOL_Cyan;
                }

                if (Frk[i] >= ACTIVE_PLAYERS) {
                    Var22[i] = FCOL_spare2;
                }

                if (PlayerNum2 == Frk[i]) {
                    Var22[i] = FCOL_Yellow;
                }
            } else {
                Var15[i] = -32768;
                Var22[i] = FCOL_spare2;
            }
        }
        Var10[0] = 612;
        break;

    case 2:
        for (i = 0; i < 5; i++) {
            if (PMW_GetOnLoan(Cor[i]) && PMW_GetClub(Cor[i]) != ViewSquad) {
                Var23[i + 11] = -32768;
            } else {
                Var23[i + 11] = GetTacticPosText(PMW_GetShirtNo(Cor[i]) - 1, ViewSquad);
            }
            Var2[i] = Cor[i];
            Var17[8] = FCOL_Yellow;

            if (Cor[i] >= 0) {
                Var24[i] = GiveMeStats(CurentDisplay[0], Cor[i]);
                Var25[i] = GiveMeStats(CurentDisplay[1], Cor[i]);
                Var26[i] = GiveMeStats(CurentDisplay[2], Cor[i]);
                Var27[i] = GiveMeStats(CurentDisplay[3], Cor[i]);
                Var28[i] = GiveMeStats(CurentDisplay[4], Cor[i]);
                Var21[i] = GiveMeStats(CurentDisplay[5], Cor[i]);

                Var5[i] = GiveMeDataValue(Cor[i], 0);
                PCVar1[i + 11] = GetTextAddr(-1);
                Var18[i] = GiveMeDataValue(Cor[i], 1);
                PCVar2[i + 11] = GetTextAddr(-1);
                Var19[i] = GiveMeDataValue(Cor[i], 2);
                PCVar3[i + 11] = GetTextAddr(-1);

                if (PMW_GetOnLoan(Cor[i])) {
                    Var15[i] = -32768;
                } else {
                    if (PMW_GetShirtNo(Cor[i]) && PMW_GetClub(Cor[i]) == ViewSquad) {
                        Var15[i] = PMW_GetShirtNo(Cor[i]);
                    } else {
                        Var15[i] = -32768;
                    }
                }

                if (PMW_GetInjuryFlag(Cor[i])) {
                    injurytype = PMW_InjuryType(Cor[i]);

                    if (injurytype <= 0) {
                        Var22[i] = FCOL_Green;
                    } else if (injurytype < 8) {
                        Var22[i] = FCOL_Green;
                    } else {
                        Var22[i] = FCOL_Green;
                    }
                } else if (!PMW_IsPlayerMatchFit(Cor[i])) {
                    Var22[i] = FCOL_Green;
                } else if (CheckForNextComp(ViewSquad) < 4) {
                    if (PMW_IsHeSuspended(Cor[i])) {
                        Var22[i] = FCOL_Red;
                    }
                } else if (PMW_GetIntDuty(Cor[i])) {
                    Var22[i] = FCOL_Green;
                } else if (PMW_GetOnLoan(Cor[i]) == 1) {
                    Var22[i] = FCOL_Cyan;
                }

                if (Cor[i] >= ACTIVE_PLAYERS) {
                    Var22[i] = FCOL_spare2;
                }

                if (PlayerNum2 == Cor[i]) {
                    Var22[i] = FCOL_Yellow;
                }
            } else {
                Var15[i] = -32768;
                Var22[i] = FCOL_spare2;
            }
        }
        Var10[0] = 611;
        break;

    case 3:
        for (i = 0; i < 5; i++) {
            if (PMW_GetOnLoan(Pen[i]) && PMW_GetClub(Pen[i]) != ViewSquad) {
                Var23[i + 11] = -32768;
            } else {
                Var23[i + 11] = GetTacticPosText(PMW_GetShirtNo(Pen[i]) - 1, ViewSquad);
            }
            Var2[i] = Pen[i];
            Var17[9] = FCOL_Yellow;

            if (Pen[i] >= 0) {
                Var24[i] = GiveMeStats(CurentDisplay[0], Pen[i]);
                Var25[i] = GiveMeStats(CurentDisplay[1], Pen[i]);
                Var26[i] = GiveMeStats(CurentDisplay[2], Pen[i]);
                Var27[i] = GiveMeStats(CurentDisplay[3], Pen[i]);
                Var28[i] = GiveMeStats(CurentDisplay[4], Pen[i]);
                Var21[i] = GiveMeStats(CurentDisplay[5], Pen[i]);

                Var5[i] = GiveMeDataValue(Pen[i], 0);
                PCVar1[i + 11] = GetTextAddr(-1);
                Var18[i] = GiveMeDataValue(Pen[i], 1);
                PCVar2[i + 11] = GetTextAddr(-1);
                Var19[i] = GiveMeDataValue(Pen[i], 2);
                PCVar3[i + 11] = GetTextAddr(-1);

                if (PMW_GetOnLoan(Cor[i])) {    // BUG: checks Cor[i] instead of Pen[i]
                    Var15[i] = -32768;
                } else {
                    if (PMW_GetShirtNo(Pen[i]) && PMW_GetClub(Pen[i]) == ViewSquad) {
                        Var15[i] = PMW_GetShirtNo(Pen[i]);
                    } else {
                        Var15[i] = -32768;
                    }
                }

                if (PMW_GetInjuryFlag(Pen[i])) {
                    injurytype = PMW_InjuryType(Pen[i]);

                    if (injurytype <= 0) {
                        Var22[i] = FCOL_Green;
                    } else if (injurytype < 8) {
                        Var22[i] = FCOL_Green;
                    } else {
                        Var22[i] = FCOL_Green;
                    }
                } else if (!PMW_IsPlayerMatchFit(Pen[i])) {
                    Var22[i] = FCOL_Green;
                } else if (CheckForNextComp(ViewSquad) < 4) {
                    if (PMW_IsHeSuspended(Pen[i])) {
                        Var22[i] = FCOL_Red;
                    }
                } else if (PMW_GetIntDuty(Pen[i])) {
                    Var22[i] = FCOL_Green;
                } else if (PMW_GetOnLoan(Pen[i]) == 1) {
                    Var22[i] = FCOL_Cyan;
                }

                if (Pen[i] >= ACTIVE_PLAYERS) {
                    Var22[i] = FCOL_spare2;
                }

                if (PlayerNum2 == Pen[i]) {
                    Var22[i] = FCOL_Yellow;
                }
            } else {
                Var15[i] = -32768;
                Var22[i] = FCOL_spare2;
            }
        }
        Var10[0] = 613;
        break;
    }
}

/*
================
Func_Back

Back to the main menu
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_Captain

Switches the screen to choosing the captains, keeping the current ability columns for the duty that was open
================
*/
static short Func_Captain(HOTSPOT_ITEM *HS_Ptr)
{
    short i;

    for (i = 0; i < 6; i++) {
        Stats[Flag][i] = CurentDisplay[i];
    }

    if (Flag != 0) {
        Sort = SORT_NONE;
        Scroll = 0;
        for (i = 0; i < 6; i++) {
            FColour[i] = FCOL_White;
        }
    }

    Flag = 0;
    Var19[0] = I_TacticCaptain;

    for (i = 0; i < 6; i++) {
        CurentDisplay[i] = Stats[0][i];
    }

    PlayerNum = -1;
    PlayerNum2 = -1;

    return MENU_REDRAW;
}

/*
================
Func_Freekick

Switches the screen to choosing the free-kick takers, keeping the current ability columns for the duty that was open
================
*/
static short Func_Freekick(HOTSPOT_ITEM *HS_Ptr)
{
    short i;

    for (i = 0; i < 6; i++) {
        Stats[Flag][i] = CurentDisplay[i];
    }

    if (Flag != 1) {
        Sort = SORT_NONE;
        Scroll = 0;
        for (i = 0; i < 6; i++) {
            FColour[i] = FCOL_White;
        }
    }

    Flag = 1;
    Var19[0] = I_TacticFreeKickTaker;

    for (i = 0; i < 6; i++) {
        CurentDisplay[i] = Stats[1][i];
    }

    PlayerNum = -1;
    PlayerNum2 = -1;

    return MENU_REDRAW;
}

/*
================
Func_Corner

Switches the screen to choosing the corner takers, keeping the current ability columns for the duty that was open
================
*/
static short Func_Corner(HOTSPOT_ITEM *HS_Ptr)
{
    short i;

    for (i = 0; i < 6; i++) {
        Stats[Flag][i] = CurentDisplay[i];
    }

    if (Flag != 2) {
        Sort = SORT_NONE;
        Scroll = 0;
        for (i = 0; i < 6; i++) {
            FColour[i] = FCOL_White;
        }
    }

    Flag = 2;
    Var19[0] = I_TacticCornerTaker;

    for (i = 0; i < 6; i++) {
        CurentDisplay[i] = Stats[2][i];
    }

    PlayerNum = -1;
    PlayerNum2 = -1;

    return MENU_REDRAW;
}

/*
================
Func_Penalty

Switches the screen to choosing the penalty takers, keeping the current ability columns for the duty that was open
================
*/
static short Func_Penalty(HOTSPOT_ITEM *HS_Ptr)
{
    short i;

    for (i = 0; i < 6; i++) {
        Stats[Flag][i] = CurentDisplay[i];
    }

    if (Flag != 3) {
        Sort = SORT_NONE;
        Scroll = 0;
        for (i = 0; i < 6; i++) {
            FColour[i] = FCOL_White;
        }
    }

    Flag = 3;
    Var19[0] = I_TacticPenaltyTaker;

    for (i = 0; i < 6; i++) {
        CurentDisplay[i] = Stats[3][i];
    }

    PlayerNum = -1;
    PlayerNum2 = -1;

    return MENU_REDRAW;
}

/*
================
Func_ScrollUp

11 lines back
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (Scroll == 0) {
        return MENU_NOEXIT;
    }

    Scroll -= 11;
    if (Scroll < 0) {
        Scroll = 0;
    }

    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

11 lines on, as far as the list goes
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll += 11;
    if (Scroll > SquadCount - 11) {
        Scroll = SquadCount - 11;
    }

    return MENU_REDRAW;
}

/*
================
ShadeAssign

Shades the box behind the heading of the active duty
================
*/
static void ShadeAssign(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
}

/*
================
Func_Player

A line of the squad table was pressed. Cross picks or unpicks the player, or puts him into a picked slot of the duty table when he is not already
there and is not a goalkeeper. Circle shows the player's screen.
================
*/
static short Func_Player(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;
    short i;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & BUTTON_CROSS) {
        if (PlayerNum != -1) {
            PlayerNum = -1;
            return MENU_REDRAW;
        }

        if (PlayerNum2 != -1) {
            switch (Flag) {
            case 0:
                for (i = 0; i < 5; i++) {
                    if (Cap[i] == DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll]) {
                        return MENU_NOEXIT;
                    }
                }
                if (PMW_GetPositionType(DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll]) == PTYPE_KPR) {
                    return MENU_NOEXIT;
                }
                Cap[PlayerRow2] = DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll];
                break;

            case 1:
                for (i = 0; i < 5; i++) {
                    if (Frk[i] == DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll]) {
                        return MENU_NOEXIT;
                    }
                }
                if (PMW_GetPositionType(DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll]) == PTYPE_KPR) {
                    return MENU_NOEXIT;
                }
                Frk[PlayerRow2] = DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll];
                break;

            case 2:
                for (i = 0; i < 5; i++) {
                    if (Cor[i] == DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll]) {
                        return MENU_NOEXIT;
                    }
                }
                if (PMW_GetPositionType(DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll]) == PTYPE_KPR) {
                    return MENU_NOEXIT;
                }
                Cor[PlayerRow2] = DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll];
                break;

            case 3:
                for (i = 0; i < 5; i++) {
                    if (Pen[i] == DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll]) {
                        return MENU_NOEXIT;
                    }
                }
                if (PMW_GetPositionType(DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll]) == PTYPE_KPR) {
                    return MENU_NOEXIT;
                }
                Pen[PlayerRow2] = DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll];
                break;
            }

            PMW_ClearCaptains(ViewSquad);
            PMW_SetCaptain(Cap[0], 1);

            PlayerNum = -1;
            PlayerNum2 = -1;
            PlayerRow2 = -1;

            return MENU_REDRAW;
        } else {
            PlayerNum = DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll];
            return MENU_REDRAW;
        }
    }

    if (MouseButtons & BUTTON_CIRCLE) {
        ViewPlayer = DisplayOrder[HS_Ptr->HS_TabRowNum + Scroll];
        MenuOption = MENU_M_MN4;
        PlayerMenu_CameFrom = MENU_G_MN0;
        return MENU_EXIT;
    }
}

/*
================
Func_Player2

A line of the duty table was pressed. Cross puts a picked squad player into this slot, swaps two picked slots of the duty table, or picks this slot.
Circle shows the player's screen.
================
*/
static short Func_Player2(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;
    short temp;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & BUTTON_CROSS) {
        short i;

        if (PlayerNum != -1 || PlayerNum2 != -1) {
            if (PlayerNum != -1) {
                switch (Flag) {
                case 0:
                    for (i = 0; i < 5; i++) {
                        if (Cap[i] == PlayerNum) {
                            return MENU_NOEXIT;
                        }
                    }
                    Cap[HS_Ptr->HS_TabRowNum] = PlayerNum;
                    break;

                case 1:
                    for (i = 0; i < 5; i++) {
                        if (Frk[i] == PlayerNum) {
                            return MENU_NOEXIT;
                        }
                    }
                    Frk[HS_Ptr->HS_TabRowNum] = PlayerNum;
                    break;

                case 2:
                    for (i = 0; i < 5; i++) {
                        if (Cor[i] == PlayerNum) {
                            return MENU_NOEXIT;
                        }
                    }
                    Cor[HS_Ptr->HS_TabRowNum] = PlayerNum;
                    break;

                case 3:
                    for (i = 0; i < 5; i++) {
                        if (Pen[i] == PlayerNum) {
                            return MENU_NOEXIT;
                        }
                    }
                    Pen[HS_Ptr->HS_TabRowNum] = PlayerNum;
                    break;
                }

                PMW_ClearCaptains(ViewSquad);
                PMW_SetCaptain(Cap[0], 1);
                PlayerNum = -1;
                return MENU_REDRAW;
            } else {
                switch (Flag) {
                case 0:
                    temp = Cap[HS_Ptr->HS_TabRowNum];
                    Cap[HS_Ptr->HS_TabRowNum] = PlayerNum2;
                    Cap[PlayerRow2] = temp;
                    break;

                case 1:
                    temp = Frk[HS_Ptr->HS_TabRowNum];
                    Frk[HS_Ptr->HS_TabRowNum] = PlayerNum2;
                    Frk[PlayerRow2] = temp;
                    break;

                case 2:
                    temp = Cor[HS_Ptr->HS_TabRowNum];
                    Cor[HS_Ptr->HS_TabRowNum] = PlayerNum2;
                    Cor[PlayerRow2] = temp;
                    break;

                case 3:
                    temp = Pen[HS_Ptr->HS_TabRowNum];
                    Pen[HS_Ptr->HS_TabRowNum] = PlayerNum2;
                    Pen[PlayerRow2] = temp;
                    break;

                default:
                    PlayerNum2 = -1;
                    break;
                }

                PMW_ClearCaptains(ViewSquad);
                PMW_SetCaptain(Cap[0], 1);
                PlayerNum2 = -1;
                PlayerRow2 = -1;
                return MENU_REDRAW;
            }
        } else {
            if (Var2[HS_Ptr->HS_TabRowNum] >= 0) {
                PlayerNum2 = Var2[HS_Ptr->HS_TabRowNum];
                PlayerRow2 = HS_Ptr->HS_TabRowNum;
                return MENU_REDRAW;
            } else {
                return MENU_NOEXIT;
            }
        }
    }

    if (MouseButtons & BUTTON_CIRCLE) {
        if (Var2[HS_Ptr->HS_TabRowNum] >= 0) {
            ViewPlayer = Var2[HS_Ptr->HS_TabRowNum];
            MenuOption = MENU_M_MN4;
            PlayerMenu_CameFrom = MENU_G_MN0;
            return MENU_EXIT;
        }
        return MENU_NOEXIT;
    }
}

/*
================
DoStatColour

Sets the colour of the ability number that is drawn next, in column h (0 to 5 for the squad table, 6 to 11 for the duty table) and line tabrow:
green over 90, light green over 75, white over 30, pink over 15, else red
================
*/
static void DoStatColour(short x, short y, short w, short h, short tabrow)
{
    static short *stat_var_ptr[12];

    stat_var_ptr[0] = Var6;
    stat_var_ptr[1] = Var7;
    stat_var_ptr[2] = Var8;
    stat_var_ptr[3] = Var9;
    stat_var_ptr[4] = Var3;
    stat_var_ptr[5] = Var4;

    stat_var_ptr[6] = Var24;
    stat_var_ptr[7] = Var25;
    stat_var_ptr[8] = Var26;
    stat_var_ptr[9] = Var27;
    stat_var_ptr[10] = Var28;
    stat_var_ptr[11] = Var21;

    if (stat_var_ptr[h][tabrow] > 90) {
        DoColour(1, FCOL_Green);
    } else if (stat_var_ptr[h][tabrow] > 75) {
        DoColour(1, FCOL_Light_Green);
    } else if (stat_var_ptr[h][tabrow] > 30) {
        DoColour(1, FCOL_White);
    } else if (stat_var_ptr[h][tabrow] > 15) {
        DoColour(1, FCOL_Light_Pink);
    } else {
        DoColour(1, FCOL_Red);
    }
}

/*
================
ShadedBox

Draws a half-transparent black box
================
*/
int ShadedBox(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
}

/*
================
Func_InitStatPopUp

Marks in the menu over an ability column which ability it shows and, if the list is sorted by it, ticks the sort line and highlights the heading in
yellow
================
*/
static short Func_InitStatPopUp(DROP_MENU_HEADER *DMHPtr)
{
    short i;
    DROP_MENU_ITEM *menu_ptr;

    menu_ptr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;

    i = 0;
    do {
        if (menu_ptr[i].Type == DDMI_ITEM_IMM || menu_ptr[i].Type == DDMI_ITEM_LPTR) {
            menu_ptr[i].Status = DDMI_ACTIVE;
        }
        if (i - 2 == CurentDisplay[ColumnClickedOn]) {
            menu_ptr[i].Status |= DDMI_TICKED;
        }
        i++;
    } while (menu_ptr[i].Type != DDMI_END);

    if (Sort == CurentDisplay[ColumnClickedOn]) {
        menu_ptr[1].Status |= DDMI_TICKED;
        FColour[ColumnClickedOn] = FCOL_Yellow;
    }

    return MENU_DDM_STAY;
}

/*
================
Func_InitStatPopUp1

Prepares the ability menu for the first ability column
================
*/
static short Func_InitStatPopUp1(DROP_MENU_HEADER *DMHPtr)
{
    ColumnClickedOn = 0;
    return Func_InitStatPopUp(DMHPtr);
}

/*
================
Func_InitStatPopUp2

Prepares the ability menu for the second ability column
================
*/
static short Func_InitStatPopUp2(DROP_MENU_HEADER *DMHPtr)
{
    ColumnClickedOn = 1;
    return Func_InitStatPopUp(DMHPtr);
}

/*
================
Func_InitStatPopUp3

Prepares the ability menu for the third ability column
================
*/
static short Func_InitStatPopUp3(DROP_MENU_HEADER *DMHPtr)
{
    ColumnClickedOn = 2;
    return Func_InitStatPopUp(DMHPtr);
}

/*
================
Func_InitStatPopUp4

Prepares the ability menu for the fourth ability column
================
*/
static short Func_InitStatPopUp4(DROP_MENU_HEADER *DMHPtr)
{
    ColumnClickedOn = 3;
    return Func_InitStatPopUp(DMHPtr);
}

/*
================
Func_InitStatPopUp5

Prepares the ability menu for the fifth ability column
================
*/
static short Func_InitStatPopUp5(DROP_MENU_HEADER *DMHPtr)
{
    ColumnClickedOn = 4;
    return Func_InitStatPopUp(DMHPtr);
}

/*
================
Func_InitStatPopUp6

Prepares the ability menu for the sixth ability column
================
*/
static short Func_InitStatPopUp6(DROP_MENU_HEADER *DMHPtr)
{
    ColumnClickedOn = 5;
    return Func_InitStatPopUp(DMHPtr);
}

/*
================
Func_StatPopUp

Acts on a choice in the menu over an ability column. The first line turns sorting on for this column or turns sorting off; any other line switches
the column to that ability, and sorts by it if sorting is on.
================
*/
static short Func_StatPopUp(DROP_MENU_HEADER *DMHPtr)
{
    short i;

    if (DMHPtr->ItemID == 0) {
        if (Sort == SORT_NONE) {
            Sort = CurentDisplay[ColumnClickedOn];
            FColour[ColumnClickedOn] = FCOL_Yellow;
            Scroll = 0;
        } else {
            Sort = SORT_NONE;
            for (i = 0; i < 6; i++) {
                FColour[i] = FCOL_White;
            }
        }
    } else {
        CurentDisplay[ColumnClickedOn] = DMHPtr->ItemID - 1;

        if (Sort != SORT_NONE) {
            Sort = CurentDisplay[ColumnClickedOn];
            Scroll = 0;

            for (i = 0; i < 6; i++) {
                FColour[i] = FCOL_White;
            }

            FColour[ColumnClickedOn] = FCOL_Yellow;
        }
    }

    return MENU_DDM_REDRAW;
}

/*
================
Func_InitDataPopUp

Marks in the menu over a data column which item it shows
================
*/
static short Func_InitDataPopUp(DROP_MENU_HEADER *DMHPtr)
{
    short i;
    DROP_MENU_ITEM *menu_ptr;    // our name

    menu_ptr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;

    i = 0;
    do {
        if (menu_ptr[i].Type == DDMI_ITEM_IMM || menu_ptr[i].Type == DDMI_ITEM_LPTR) {
            menu_ptr[i].Status = DDMI_ACTIVE;
        }
        if (i - 1 == ColumnStat[ColumnPicked]) {
            menu_ptr[i].Status |= DDMI_TICKED;
        }
        i++;
    } while (menu_ptr[i].Type != DDMI_END);

    return MENU_DDM_STAY;
}

/*
================
Func_InitDataPopUp1

Prepares the data menu for the first data column
================
*/
static short Func_InitDataPopUp1(DROP_MENU_HEADER *DMHPtr)
{
    ColumnPicked = 0;
    return Func_InitDataPopUp(DMHPtr);
}

/*
================
Func_InitDataPopUp2

Prepares the data menu for the second data column
================
*/
static short Func_InitDataPopUp2(DROP_MENU_HEADER *DMHPtr)
{
    ColumnPicked = 1;
    return Func_InitDataPopUp(DMHPtr);
}

/*
================
Func_InitDataPopUp3

Prepares the data menu for the third data column
================
*/
static short Func_InitDataPopUp3(DROP_MENU_HEADER *DMHPtr)
{
    ColumnPicked = 2;
    return Func_InitDataPopUp(DMHPtr);
}

/*
================
Func_DataPopUp

Switches the opened data column to the chosen item
================
*/
static short Func_DataPopUp(DROP_MENU_HEADER *DMHPtr)
{
    ColumnStat[ColumnPicked] = DMHPtr->ItemID;

    return MENU_DDM_REDRAW;
}

static DROP_MENU_ITEM PopUp_ColumnStat1[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStatPopUp1 },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 535, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) ShortNewOrder, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[1], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[2], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[3], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[4], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[5], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[6], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[7], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[8], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[9], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[10], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[11], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[12], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[13], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[14], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[15], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[16], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[17], Func_StatPopUp, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PopUp_ColumnStat2[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStatPopUp2 },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 535, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) ShortNewOrder, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[1], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[2], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[3], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[4], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[5], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[6], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[7], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[8], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[9], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[10], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[11], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[12], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[13], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[14], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[15], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[16], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[17], Func_StatPopUp, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PopUp_ColumnStat3[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStatPopUp3 },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 535, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) ShortNewOrder, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[1], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[2], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[3], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[4], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[5], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[6], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[7], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[8], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[9], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[10], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[11], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[12], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[13], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[14], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[15], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[16], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[17], Func_StatPopUp, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PopUp_ColumnStat4[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStatPopUp4 },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 535, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) ShortNewOrder, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[1], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[2], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[3], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[4], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[5], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[6], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[7], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[8], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[9], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[10], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[11], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[12], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[13], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[14], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[15], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[16], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[17], Func_StatPopUp, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PopUp_ColumnStat5[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStatPopUp5 },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 535, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) ShortNewOrder, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[1], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[2], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[3], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[4], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[5], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[6], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[7], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[8], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[9], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[10], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[11], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[12], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[13], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[14], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[15], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[16], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[17], Func_StatPopUp, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PopUp_ColumnStat6[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStatPopUp6 },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 535, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) ShortNewOrder, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[1], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[2], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[3], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[4], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[5], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[6], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[7], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[8], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[9], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[10], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[11], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[12], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[13], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[14], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[15], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[16], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &ShortNewOrder[17], Func_StatPopUp, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PopUp_Data1[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitDataPopUp1 },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) DataOrd, Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrd[1], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrd[2], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrd[3], Func_DataPopUp, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PopUp_Data2[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitDataPopUp2 },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) DataOrd, Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrd[1], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrd[2], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrd[3], Func_DataPopUp, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PopUp_Data3[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitDataPopUp3 },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) DataOrd, Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrd[1], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrd[2], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrd[3], Func_DataPopUp, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM Menu_Tab1[] = {
    { M_SPECIAL, { { 0, 0, 564, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var20, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_BUTTON_IMM, { { 2, 0, 36, 20 } }, (void *) -1, Func_Player },
    { M_TEXT_SPTR, { { 20, 10, ALIGN_CENTRE, 2 } }, Var23, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var1, NULL },
    { M_SPECIAL, { { 40, 0, 162, 20 } }, DrawPlayerPanel_Special, NULL },
    { M_HOTSPOT, { { 40, 0, 162, 20 } }, (void *) -1, Func_Player },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_NUMBER_SPTR, { { 59, 12, ALIGN_RIGHT, 2 } }, Var14, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 202, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 252, 2, ALIGN_TOPRIGHT, 2 } }, Var16, NULL },
    { M_NUMBER_SPTR, { { 290, 2, ALIGN_TOPRIGHT, 2 } }, Var11, NULL },
    { M_NUMBER_SPTR, { { 328, 2, ALIGN_TOPRIGHT, 2 } }, Var12, NULL },
    { M_TEXT_PTR_CPTR, { { 252, 2, ALIGN_TOPRIGHT, 4 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 290, 2, ALIGN_TOPRIGHT, 4 } }, PCVar2, NULL },
    { M_TEXT_PTR_CPTR, { { 328, 2, ALIGN_TOPRIGHT, 4 } }, PCVar3, NULL },
    { M_SPECIAL, { { 0, 0, 1, 0 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 366, 2, ALIGN_TOPRIGHT, 2 } }, Var6, NULL },
    { M_SPECIAL, { { 0, 0, 1, 1 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 404, 2, ALIGN_TOPRIGHT, 2 } }, Var7, NULL },
    { M_SPECIAL, { { 0, 0, 1, 2 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 442, 2, ALIGN_TOPRIGHT, 2 } }, Var8, NULL },
    { M_SPECIAL, { { 0, 0, 1, 3 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 480, 2, ALIGN_TOPRIGHT, 2 } }, Var9, NULL },
    { M_SPECIAL, { { 0, 0, 1, 4 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 518, 2, ALIGN_TOPRIGHT, 2 } }, Var3, NULL },
    { M_SPECIAL, { { 0, 0, 1, 5 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 556, 2, ALIGN_TOPRIGHT, 2 } }, Var4, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab2[] = {
    { M_SPECIAL, { { 0, 0, 564, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var22, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_BUTTON_IMM, { { 2, 0, 36, 20 } }, (void *) -1, Func_Player2 },
    { M_TEXT_SPTR, { { 20, 10, ALIGN_CENTRE, 2 } }, &Var23[11], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_SPECIAL, { { 40, 0, 162, 20 } }, DrawPlayerPanel_Special, NULL },
    { M_HOTSPOT, { { 40, 0, 162, 20 } }, (void *) -1, Func_Player2 },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_NUMBER_SPTR, { { 59, 12, ALIGN_RIGHT, 2 } }, Var15, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 202, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 252, 2, ALIGN_TOPRIGHT, 2 } }, Var5, NULL },
    { M_NUMBER_SPTR, { { 290, 2, ALIGN_TOPRIGHT, 2 } }, Var18, NULL },
    { M_NUMBER_SPTR, { { 328, 2, ALIGN_TOPRIGHT, 2 } }, Var19, NULL },
    { M_TEXT_PTR_CPTR, { { 252, 2, ALIGN_TOPRIGHT, 4 } }, &PCVar1[11], NULL },
    { M_TEXT_PTR_CPTR, { { 290, 2, ALIGN_TOPRIGHT, 4 } }, &PCVar2[11], NULL },
    { M_TEXT_PTR_CPTR, { { 328, 2, ALIGN_TOPRIGHT, 4 } }, &PCVar3[11], NULL },
    { M_SPECIAL, { { 0, 0, 1, 6 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 366, 2, ALIGN_TOPRIGHT, 2 } }, Var24, NULL },
    { M_SPECIAL, { { 0, 0, 1, 7 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 404, 2, ALIGN_TOPRIGHT, 2 } }, Var25, NULL },
    { M_SPECIAL, { { 0, 0, 1, 8 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 442, 2, ALIGN_TOPRIGHT, 2 } }, Var26, NULL },
    { M_SPECIAL, { { 0, 0, 1, 9 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 480, 2, ALIGN_TOPRIGHT, 2 } }, Var27, NULL },
    { M_SPECIAL, { { 0, 0, 1, 10 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 518, 2, ALIGN_TOPRIGHT, 2 } }, Var28, NULL },
    { M_SPECIAL, { { 0, 0, 1, 11 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 556, 2, ALIGN_TOPRIGHT, 2 } }, Var21, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_G_MN0[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_G_MN0, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 634, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 37, 91, 564, 100 } }, Draw_OutlineSpecial, NULL },
    { M_TABLE, { { 38, 92, 5, 20 } }, Menu_Tab2, NULL },
    { M_SPECIAL, { { 37, 213, 564, 222 } }, Draw_OutlineSpecial, NULL },
    { M_TABLE, { { 38, 214, 0, 20 } }, Menu_Tab1, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 126, 20 } }, (void *) 2412, Func_Captain },
    { EXMTP_BUTTON_IMM, { { 191, 457, 126, 20 } }, (void *) 612, Func_Freekick },
    { EXMTP_BUTTON_IMM, { { 317, 457, 126, 20 } }, (void *) 444, Func_Corner },
    { EXMTP_BUTTON_IMM, { { 443, 457, 126, 20 } }, (void *) 613, Func_Penalty },
    { M_SPECIAL, { { 38, 69, 198, 20 } }, ShadeAssign, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_SPTR, { { 137, 71, ALIGN_TOP, 4 } }, Var10, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_LPTR, { { 258, 69, 38, 20 } }, &Var13[7], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_Data1, NULL },
    { EXMTP_BUTTON_LPTR, { { 296, 69, 38, 20 } }, &Var13[8], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_Data2, NULL },
    { EXMTP_BUTTON_LPTR, { { 334, 69, 38, 20 } }, &Var13[9], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_Data3, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var17, NULL },
    { M_HOTSPOT_NUMBER_SPTR, { { 372, 69, 38, 20 } }, &Var10[3], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_ColumnStat1, NULL },
    { EXMTP_BUTTON_LPTR, { { 372, 69, 38, 20 } }, &Var13[1], Func_NoExit },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var17[1], NULL },
    { M_HOTSPOT_NUMBER_SPTR, { { 410, 69, 38, 20 } }, &Var10[4], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_ColumnStat2, NULL },
    { EXMTP_BUTTON_LPTR, { { 410, 69, 38, 20 } }, &Var13[2], Func_NoExit },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var17[2], NULL },
    { M_HOTSPOT_NUMBER_SPTR, { { 448, 69, 38, 20 } }, &Var10[5], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_ColumnStat3, NULL },
    { EXMTP_BUTTON_LPTR, { { 448, 69, 38, 20 } }, &Var13[3], Func_NoExit },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var17[3], NULL },
    { M_HOTSPOT_NUMBER_SPTR, { { 486, 69, 38, 20 } }, &Var10[6], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_ColumnStat4, NULL },
    { EXMTP_BUTTON_LPTR, { { 486, 69, 38, 20 } }, &Var13[4], Func_NoExit },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var17[4], NULL },
    { M_HOTSPOT_NUMBER_SPTR, { { 524, 69, 38, 20 } }, &Var10[7], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_ColumnStat5, NULL },
    { EXMTP_BUTTON_LPTR, { { 524, 69, 38, 20 } }, &Var13[5], Func_NoExit },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var17[5], NULL },
    { M_HOTSPOT_NUMBER_SPTR, { { 562, 69, 38, 20 } }, &Var10[8], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_ColumnStat6, NULL },
    { EXMTP_BUTTON_LPTR, { { 562, 69, 38, 20 } }, &Var13[6], Func_NoExit },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var17[6], NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 126, 20 } }, (void *) 2412, Func_Captain },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var17[7], NULL },
    { EXMTP_BUTTON_IMM, { { 191, 457, 126, 20 } }, (void *) 612, Func_Freekick },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var17[8], NULL },
    { EXMTP_BUTTON_IMM, { { 317, 457, 126, 20 } }, (void *) 611, Func_Corner },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var17[9], NULL },
    { EXMTP_BUTTON_IMM, { { 443, 457, 126, 20 } }, (void *) 613, Func_Penalty },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
