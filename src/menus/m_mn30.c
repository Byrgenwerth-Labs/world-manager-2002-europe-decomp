// m_mn30.c -- the search for players and the analysis of the own squad: the criteria, the list of players who fit them, and their abilities

#include "common.h"

void SetMenuTableRows(short Number);

static long GiveMeValueForInternal(short player, short Skill);
static long GiveMeValueFor(short player, short Skill);
static short Func_GiveMeShortWord(short data);
static int SortFunction(void *d1, void *d2);
static short Func_ViewSquad(HOTSPOT_ITEM *HS_Ptr);
static short SortList1InitTicks(DROP_MENU_HEADER *DMHPtr, DROP_MENU_ITEM *MenuPtr);
static short WhatDivsInitTicks(DROP_MENU_HEADER *DMHPtr, DROP_MENU_ITEM *MenuPtr);
static short PriceUpDown(HOTSPOT_ITEM *HS_Ptr, long Number);
static short Func_10_MillP(HOTSPOT_ITEM *HS_Ptr);
static short Func_1_MillP(HOTSPOT_ITEM *HS_Ptr);
static short Func_100_ThouP(HOTSPOT_ITEM *HS_Ptr);
static short Func_10_ThouP(HOTSPOT_ITEM *HS_Ptr);
static short Func_1_ThouP(HOTSPOT_ITEM *HS_Ptr);
static short WageUpDown(HOTSPOT_ITEM *HS_Ptr, long Number);
static short Func_10_ThouW(HOTSPOT_ITEM *HS_Ptr);
static short Func_1_ThouW(HOTSPOT_ITEM *HS_Ptr);
static short Func_1_HundW(HOTSPOT_ITEM *HS_Ptr);
static short Func_MinimumOrPriority(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollLeft(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollRight(HOTSPOT_ITEM *HS_Ptr);
static short Func_Player_Stuff(HOTSPOT_ITEM *HS_Ptr);
static short Func_SortPopUpClick(DROP_MENU_HEADER *DMHPtr);
static short SortList1_Type_Init(DROP_MENU_HEADER *DMHPtr);
static short PopUp_WhatDivs_Init(DROP_MENU_HEADER *DMHPtr);
static short Func_WhatDivsPopUpClick(DROP_MENU_HEADER *DMHPtr);
static short PopUp_Type_Init(DROP_MENU_HEADER *DMHPtr);
static short TypeInitTicks(DROP_MENU_HEADER *DMHPtr, DROP_MENU_ITEM *MenuPtr);
static short Func_TypePopUpClick(DROP_MENU_HEADER *DMHPtr);
static short StatsAnPopUp_Type_Init(DROP_MENU_HEADER *DMHPtr);
static short Func_StatsAnTypePopUpClick(DROP_MENU_HEADER *DMHPtr);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short PopUp_Options_Init(DROP_MENU_HEADER *DMHPtr);
static short PopUp_Options_Init2(DROP_MENU_HEADER *DMHPtr);
static short Func_Reset(HOTSPOT_ITEM *HS_Ptr);
static short Func_OptionsPopUpClick(DROP_MENU_HEADER *DMHPtr);
static short Func_OptionsPopUpClick2(DROP_MENU_HEADER *DMHPtr);
static short PopUp_Options_InitStatsAnaly(DROP_MENU_HEADER *DMHPtr);
static short PopUp_Options_InitStatsAnaly2(DROP_MENU_HEADER *DMHPtr);
static short Func_OptionsPopUpClickStatsAnaly(DROP_MENU_HEADER *DMHPtr);
static short Func_OptionsPopUpClickStatsAnaly2(DROP_MENU_HEADER *DMHPtr);
static short PopUp_Data1Init(DROP_MENU_HEADER *DMHPtr);
static short Func_Data1PopUpClick(DROP_MENU_HEADER *DMHPtr);
static short PopUp_Data2Init(DROP_MENU_HEADER *DMHPtr);
static short Func_Data2PopUpClick(DROP_MENU_HEADER *DMHPtr);
static short Func_StatUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_StatDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_MoveBar(HOTSPOT_ITEM *HS_Ptr);
static short Func_MinAge10(HOTSPOT_ITEM *HS_Ptr);
static short Func_MinAge1(HOTSPOT_ITEM *HS_Ptr);
static short Func_MaxAge10(HOTSPOT_ITEM *HS_Ptr);
static short Func_MaxAge1(HOTSPOT_ITEM *HS_Ptr);
static void DisplayMinMaxAge(short x, short y, short w, short h, short tabrow);
static void SetMenuRows(short x, short y, short w, short h, short tabrow);
static void RedrawTheBars(short Startx, short Starty, short Width, short Height, short Tabrow);
static void DrawStatsBar(short x, short y, short w, short h, short tabrow);
static void DoStatColour(short x, short y, short w, short h, short tabrow);
static void DrawBackground_Special(short x, short y, short w, short h, short tabrow);

static bool ForceRedraw = 0;
bool DoIUsePriority = 0;
static bool NeverBeenHerePlayerStats = 1;
static bool NeverBeenHerePlayerSearch = 1;
bool INeedToReset = 0;
static short SortDisplayOrder[] = { SORT_AGE, SORT_LASTPER, SORT_CLUB, SORT_NONE };
static short NewOrder[] = { 44, 45, 43, 42, 46, 41, 47, 58, 833, 48, 49, 52, 50, 51, 54, 55, 56, 57 };
static short ShortNewOrder[] =
        { 478, 479, 477, 476, 480, 475, 481, 492, 1510, 482, 483, 486, 484, 485, 488, 489, 490, 491 };
bool ShowMinimumStats;
short StatDisplayed1;
short StatDisplayed2;
bool ShowStats;
bool Priority;
short SortM_MN30;
static short MaxNumberOfRows;
static short CurrentPlayer;
static short PageNo;
static short NumPages;
static short Scroll;
static short ScrollLeftRight;
static short *MMN30TheList;
static short AmountOfRows;
static short StatsDisplayed[18];
static short DisplayStatCount;
static short Count;
static char String1[14][60];
static char String2[14][60];
static char String3[16][60];

static MENU_ITEM BlankTable[];
static MENU_ITEM ScrollTable[];
static MENU_ITEM Div_Tab2[];
static DROP_MENU_ITEM WhatDivsToView2[];
static MENU_ITEM Div_Tab3[];
static DROP_MENU_ITEM WhatDivsToView3[];
static MENU_ITEM Div_Tab4[];
static DROP_MENU_ITEM WhatDivsToView4[];
static MENU_ITEM Div_Tab5[];
static MENU_ITEM Div_Tab6[];
static MENU_ITEM PlayerStatsBottomButtons[];
static MENU_ITEM PlayerSearchBottomButtons[];

/*
================
GiveMeValueForInternal

The value of a player's ability, which is named by the number of its text. Others give 0.
================
*/
static long GiveMeValueForInternal(short player, short Skill)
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
    case 54:
        return PMW_GetPhysicalStat(player, STAT_VISION);
    case 55:
        return PMW_GetPhysicalStat(player, STAT_COMPOSURE);
    case 56:
        return PMW_GetPersonalityStat(player, STAT_AGGRESSION);
    case 57:
        return PMW_GetPersonalityStat(player, STAT_INTELLIGENCE);
    case 58:
        return PMW_GetPersonalityStat(player, STAT_LEADERSHIP);
    case 833:
        return PMW_GetPersonalityStat(player, STAT_SPIRIT) / 2;
    case 1758:
        return PMW_GetStat(player, STAT_CONSISTENCY, 0);
    case 402:
        return 0;
    default:
        printf("GiveMeValuefor(): Passing an invalid skill\n");
        return 0;
    }
}

/*
================
GiveMeValueFor

The value of a player's ability
================
*/
static long GiveMeValueFor(short player, short Skill)
{
    long Value;    // our name

    Value = GiveMeValueForInternal(player, Skill);
    return Value;
}

/*
================
Func_GiveMeShortWord

The number of the short text that heads a column of facts
================
*/
static short Func_GiveMeShortWord(short data)
{
    switch (data) {
    case 61:
        return 61;
    case 60:
        return 60;
    case 240:
        return 240;
    case 1067:
        return 1876;
    case 67:
        return 94;
    case 64:
        return 683;
    case 239:
        return 718;
    case 1509:
        return 1509;
    case 1057:
        return 2457;
    case 246:
        return 691;
    }
    return data;
}

/*
================
SortFunction

For qsort(): the player who fits the priorities better comes first
================
*/
static int SortFunction(void *d1, void *d2)
{
    long Temp1;

    Temp1 = GetSortValue(*(short *) d1);
    return GetSortValue(*(short *) d2) - Temp1;
}

/*
================
GoodbyeFromM_MN30

Gives back the memory of the list
================
*/
void GoodbyeFromM_MN30(void)
{
    FreeMemory((void **) &MMN30TheList);
}

/*
================
Init_M_MN30

Fills the menu, which has two uses: the search among all players for those who fit the criteria, and as MENU_M_MN30_3 the analysis of the own squad.
Lists the players, sorts them, and fills the lines of one page with their facts, and with six of the abilities that the criteria name, or with their
clubs.
================
*/
void Init_M_MN30(void)
{
    static short humanteam;
    short i;
    short j;
    short injurytype;
    short position;

    ViewSquad = humanteam = PMW_FindHumanTeam();

    if (IsItNewMenu()) {
        printf("\n A special Printf for straws 1 \n");
        AllocateMemory((void **) &MMN30TheList, 7000 * sizeof(short), MEMORY_MANUAL_FREE);

        CurrentPlayer = -1;
        Auto_SetUp_Menus(3);
        PMW_GetSquad(ViewSquad);
        Var1[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(humanteam));

        for (i = 0; i < GetNumberOfDivs(); i++) {
            Var1[i + 4] = PMW_GetLeagueName(i);
        }

        switch (GetNumberOfDivs()) {
        case 2:
            TablePtr2 = Div_Tab2;
            break;
        case 3:
            TablePtr2 = Div_Tab3;
            break;
        case 4:
            TablePtr2 = Div_Tab4;
            break;
        case 5:
            TablePtr2 = Div_Tab5;
            break;
        case 6:
            TablePtr2 = Div_Tab6;
            break;
        }

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown);
        EmployButton(BUTTON_R2 | BUTTON_LEFT, Func_ScrollLeft);
        EmployButton(BUTTON_R2 | BUTTON_RIGHT, Func_ScrollRight);
        EmployButton(BUTTON_TRIANGLE, Func_Back);

        if (IveJustLoadedANewGame) {
            IveJustLoadedANewGame = FALSE;
            printf("Doing ClearSavedCriteria\n");
            ClearSavedCriteria();
            ClearCriteria(&QuickSearchCriteria[0]);
            ClearCriteria(&QuickSearchCriteria[1]);
        }

        if (MenuOption == MENU_M_MN30_3) {
            WhichCriteria = 0;
            CurrentPlayer = -1;
            Scroll = 0;
            ScrollLeftRight = 0;
            Var1[13] = 497;
            TablePtr3 = PlayerStatsBottomButtons;
            ShowStats = TRUE;
            ShowMinimumStats = FALSE;
            ClearMinimumBarsCriteria(&QuickSearchCriteria[0]);

            if (INeedToReset) {
                INeedToReset = FALSE;
                ClearCriteria(&QuickSearchCriteria[WhichCriteria]);
            }
        } else {
            CurrentPlayer = -1;
            WhichCriteria = 1;
            Var1[13] = 1287;
            TablePtr3 = PlayerSearchBottomButtons;
            ShowStats = TRUE;

            if (PMW_GetNationBase() == 0 || PMW_GetNationBase() == 1) {
                Var21[0] = 2776;
                Var21[1] = 2777;
            } else {
                Var21[0] = 2778;
                Var21[1] = 2779;
            }

            if (INeedToReset) {
                INeedToReset = FALSE;
                ClearCriteria(&QuickSearchCriteria[WhichCriteria]);
            }
        }

        if (NeverBeenHerePlayerStats == TRUE) {
            ClearCriteria(&QuickSearchCriteria[WhichCriteria]);
            Scroll = 0;
            ScrollLeftRight = 0;
            Priority = TRUE;
            SortM_MN30 = SORT_NONE;
            ShowMinimumStats = FALSE;
            StatDisplayed1 = 61;
            StatDisplayed2 = 1509;
            NeverBeenHerePlayerStats = FALSE;
        }

        if (NeverBeenHerePlayerSearch == TRUE) {
            ClearCriteria(&QuickSearchCriteria[WhichCriteria]);
            Scroll = 0;
            ScrollLeftRight = 0;
            Priority = TRUE;
            SortM_MN30 = SORT_NONE;
            ShowMinimumStats = FALSE;
            StatDisplayed1 = 61;
            StatDisplayed2 = 1509;
            NeverBeenHerePlayerSearch = FALSE;
        }
    }

    for (i = 0; i < 16; i++) {
        sprintf(String3[i], "%s %d", GetTextAddr(188), i + 1);
        PCVar3[i] = String3[i];
    }

    if (MenuOption == MENU_M_MN30_3) {
        MaxNumberOfRows = 16;
    } else {
        MaxNumberOfRows = 16;
    }

    Count = 0;
    for (i = 2; i < ACTIVE_PLAYERS - 50; i++) {
        if (Count >= 7000) {
            printf("\nCount is too big!!!!!!!!!!!!!\n");
            printf("\nCount = %d\n", Count);
            printf("\nACTIVE_PLAYERS = %d\n", ACTIVE_PLAYERS);
            break;
        }

        if (MenuOption != MENU_M_MN30_3) {
            if (GetIntSquad(i) != 1) {
                if (QuickSearchCriteria[WhichCriteria].IncludeShortList == TRUE) {
                    if (ShortList2_Verify(i) == TRUE) {
                        MMN30TheList[Count] = i;
                        Count++;
                    }
                }

                if (QuickSearchCriteria[WhichCriteria].IncludeYourSqaud == TRUE) {
                    if (PMW_GetClub(i) == humanteam) {
                        MMN30TheList[Count] = i;
                        Count++;
                    }

                    if (PMW_GetOnLoan(i)) {
                        if (PMW_GetLoanFromTeam(i) == humanteam) {
                            MMN30TheList[Count] = i;
                            Count++;
                        }
                    }
                }

                if (QuickSearchCriteria[WhichCriteria].IncludeSameType == TRUE) {
                    if (PMW_GetClub(i) == humanteam) {
                        if (AmITheSameType(i) == TRUE) {
                            MMN30TheList[Count] = i;
                            Count++;
                        }
                    }

                    if (PMW_GetOnLoan(i)) {
                        if (PMW_GetLoanFromTeam(i) == humanteam) {
                            if (AmITheSameType(i) == TRUE) {
                                MMN30TheList[Count] = i;
                                Count++;
                            }
                        }
                    }
                }

                if (AmIGoingInTheListDev(i) == TRUE) {
                    MMN30TheList[Count] = i;
                    Count++;
                }
            }
        } else {
            position = GetPosition(i);
            if (GetPManager(i)) {
                position = GetPosition(i);
            }

            if (GetNationality(i) == ViewSquad && position != POSITION_MANAGER && GetIntSquad(i)) {
                if (AmITheSameType(i) == TRUE) {
                    MMN30TheList[Count] = i;
                    Count++;
                }
            }
        }
    }

    for (i = Count; i < ACTIVE_PLAYERS - 50; i++) {
        MMN30TheList[i] = -1;
    }

    printf("qsort %d items\n", Count);

    if (Priority == TRUE) {
        DoIUsePriority = FALSE;
        for (i = 0; i < 18; i++) {
            if (GetPriStatValue(i, &QuickSearchCriteria[WhichCriteria]) > 0) {
                DoIUsePriority = TRUE;
            }
        }

        if (DoIUsePriority == TRUE) {
            qsort(MMN30TheList, Count, sizeof(short), SortFunction);
        } else {
            SetAllSortListPSX(SORT_POSITION, SortM_MN30, SORT_NONE, SORT_NONE);
            qsort(MMN30TheList, Count, sizeof(short), SortProcedure);
        }
    } else {
        SetAllSortListPSX(SortM_MN30, SORT_NONE, SORT_NONE, SORT_NONE);
        qsort(MMN30TheList, Count, sizeof(short), SortProcedure);
    }

    if (Count <= MaxNumberOfRows) {
        TablePtr1 = BlankTable;
        SetMenuTableRows(Count);
        AmountOfRows = Count;
    } else {
        TablePtr1 = ScrollTable;
        for (i = 0; i < Count; i++) {
            if (MMN30TheList[i + Scroll] == -1) {
                break;
            }
        }

        AmountOfRows = i;
        if (AmountOfRows > MaxNumberOfRows) {
            SetMenuTableRows(MaxNumberOfRows);
            AmountOfRows = MaxNumberOfRows;
        } else {
            SetMenuTableRows(AmountOfRows);
        }
    }

    NumPages = (Count + MaxNumberOfRows - 1) / MaxNumberOfRows;
    PageNo = Scroll / MaxNumberOfRows + 1;

    if (MenuOption != MENU_M_MN30_3) {
        Var1[2] = PageNo;
        Var1[3] = NumPages;
        Var1[14] = 101;

        Var12[7] = QuickSearchCriteria[WhichCriteria].MaxPrice % 10;
        Var12[6] = QuickSearchCriteria[WhichCriteria].MaxPrice % 100 / 10;
        Var12[5] = QuickSearchCriteria[WhichCriteria].MaxPrice % 1000 / 100;
        Var12[4] = QuickSearchCriteria[WhichCriteria].MaxPrice % 10000 / 1000;
        Var12[3] = QuickSearchCriteria[WhichCriteria].MaxPrice % 100000 / 10000;
        Var12[2] = QuickSearchCriteria[WhichCriteria].MaxPrice % 1000000 / 100000;
        Var12[1] = QuickSearchCriteria[WhichCriteria].MaxPrice % 10000000 / 1000000;
        Var12[0] = QuickSearchCriteria[WhichCriteria].MaxPrice % 100000000 / 10000000;

        Var22[4] = QuickSearchCriteria[WhichCriteria].MaxWage % 10;
        Var22[3] = QuickSearchCriteria[WhichCriteria].MaxWage % 100 / 10;
        Var22[2] = QuickSearchCriteria[WhichCriteria].MaxWage % 1000 / 100;
        Var22[1] = QuickSearchCriteria[WhichCriteria].MaxWage % 10000 / 1000;
        Var22[0] = QuickSearchCriteria[WhichCriteria].MaxWage % 100000 / 10000;

        Var23[0] = QuickSearchCriteria[WhichCriteria].MinAge % 100 / 10;
        Var23[1] = QuickSearchCriteria[WhichCriteria].MinAge % 10;
        Var23[2] = QuickSearchCriteria[WhichCriteria].MaxAge % 100 / 10;
        Var23[3] = QuickSearchCriteria[WhichCriteria].MaxAge % 10;
    } else {
        for (i = 0; i < 8; i++) {
            Var12[i] = -32768;
            Var22[i] = -32768;
        }

        Var1[2] = -32768;
        Var1[3] = -32768;
        Var1[14] = -32768;
    }

    for (i = 0; i < MaxNumberOfRows; i++) {
        PCVar1[i] = GetTextAddr(-1);
        PCVar2[i] = GetTextAddr(-1);
        LVar1[i] = 0x80000000;
        LVar2[i] = 0x80000000;
        Var2[i] = -32768;
        Var3[i] = 0;
        Var4[i] = 0;
        Var5[i] = -32768;
        Var6[i] = -32768;
        Var7[i] = -32768;
        Var8[i] = -32768;
        Var9[i] = 0;
        Var14[i] = -32768;
        Var15[i] = -32768;
        Var16[i] = -32768;
        Var17[i] = -32768;
        Var18[i] = -32768;
        Var19[i] = -32768;
        Var20[i] = -32768;

        if (MMN30TheList[i + Scroll] != -1) {
            Var2[i] = MMN30TheList[i + Scroll];
            if (MenuOption != MENU_M_MN30_3) {
                if (PMW_GetClub(MMN30TheList[i + Scroll]) == humanteam) {
                    Var4[i] = 94;
                } else if (PMW_GetOnLoan(MMN30TheList[i + Scroll])) {
                    if (PMW_GetLoanFromTeam(MMN30TheList[i + Scroll]) == humanteam) {
                        Var4[i] = 94;
                    }
                } else {
                    Var4[i] = 0;
                }
            } else {
                // BUG: his number should be yellow, but the lines below always set the colour again
                if (MMN30TheList[i + Scroll] == CurrentPlayer) {
                    Var9[i] = FCOL_Yellow;
                }
            }

            if (PMW_GetInjuryFlag(MMN30TheList[i + Scroll])) {
                injurytype = PMW_InjuryType(MMN30TheList[i + Scroll]);
            
                if (injurytype <= 0) {
                    Var9[i] = FCOL_Green;
                } else if (injurytype < 8) {
                    Var9[i] = FCOL_Green;
                } else {
                    Var9[i] = FCOL_Green;
                }
            } else if (!PMW_IsPlayerMatchFit(MMN30TheList[i + Scroll])) {
                Var9[i] = FCOL_Green;
            } else if (PMW_IsHeSuspended(MMN30TheList[i + Scroll])) {
                Var9[i] = FCOL_Red;
            } else {
                Var9[i] = FCOL_White;
            }

            if (GetIntSquad(MMN30TheList[i + Scroll]) == 1) {
                if (PMW_GetShirtNo(MMN30TheList[i + Scroll]) && GetIntSquad(MMN30TheList[i + Scroll]) == 1) {
                    Var5[i] = PMW_GetShirtNo(MMN30TheList[i + Scroll]);
                } else {
                    Var5[i] = -32768;
                }

                if (PMW_GetInjuryFlag(MMN30TheList[i + Scroll])) {
                    injurytype = PMW_InjuryType(MMN30TheList[i + Scroll]);
                
                    if (injurytype <= 0) {
                        Var9[i] = FCOL_Green;
                    } else if (injurytype < 8) {
                        Var9[i] = FCOL_Green;
                    } else {
                        Var9[i] = FCOL_Green;
                    }
                } else if (!PMW_IsPlayerMatchFit(MMN30TheList[i + Scroll])) {
                    Var9[i] = FCOL_Green;
                } else if (PMW_IsHeSuspended(MMN30TheList[i + Scroll])) {
                    Var9[i] = FCOL_Red;
                } else {
                    Var9[i] = FCOL_White;
                }
            }

            switch (StatDisplayed1) {
            case 61:
                Var7[i] = PMW_GetAge(MMN30TheList[i + Scroll]);
                break;
            case 60:
                LVar1[i] = PMW_FindRealValuationByCalculation(MMN30TheList[i + Scroll]) & 0x7FFFFFFF;
                break;
            case 240:
                LVar1[i] = PMW_GetWage(MMN30TheList[i + Scroll]);
                break;
            case 1067:
                Var7[i] = PMW_GetApps(MMN30TheList[i + Scroll]);
                break;
            case 67:
                Var7[i] = PlayerInfo[MMN30TheList[i + Scroll]].FakePerformance * 2;
                break;
            case 64:
                if (PMW_GetPositionType(MMN30TheList[i + Scroll])) {
                    Var7[i] = PMW_GetGoals(MMN30TheList[i + Scroll]);
                }
                break;
            case 239:
                Var7[i] = PMW_GetContract(MMN30TheList[i + Scroll]);
                break;
            case 1509:
                Var7[i] = PMW_GetExperience(MMN30TheList[i + Scroll]);
                break;
            case 1057:
                if (PMW_GetPositionType(MMN30TheList[i + Scroll])) {
                    Var7[i] = PlayerInfo[MMN30TheList[i + Scroll]].FakeGoals;
                }
                break;
            case 246:
                Var7[i] = PlayerInfo[MMN30TheList[i + Scroll]].FakeApps;
                break;
            default:
                Var7[i] = -32768;
                LVar1[i] = 0x80000000;
                break;
            }

            switch (StatDisplayed2) {
            case 61:
                Var8[i] = PMW_GetAge(MMN30TheList[i + Scroll]);
                break;
            case 60:
                LVar2[i] = PMW_FindRealValuationByCalculation(MMN30TheList[i + Scroll]) & 0x7FFFFFFF;
                break;
            case 240:
                LVar2[i] = PMW_GetWage(MMN30TheList[i + Scroll]);
                break;
            case 1067:
                Var8[i] = PMW_GetApps(MMN30TheList[i + Scroll]);
                break;
            case 67:
                Var8[i] = PlayerInfo[MMN30TheList[i + Scroll]].FakePerformance * 2;
                break;
            case 64:
                if (PMW_GetPositionType(MMN30TheList[i + Scroll])) {
                    Var8[i] = PMW_GetGoals(MMN30TheList[i + Scroll]);
                }
                break;
            case 239:
                Var8[i] = PMW_GetContract(MMN30TheList[i + Scroll]);
                break;
            case 1509:
                Var8[i] = PMW_GetExperience(MMN30TheList[i + Scroll]);
                break;
            case 1057:
                if (PMW_GetPositionType(MMN30TheList[i + Scroll])) {
                    Var8[i] = PlayerInfo[MMN30TheList[i + Scroll]].FakeGoals;
                }
                break;
            case 246:
                Var8[i] = PlayerInfo[MMN30TheList[i + Scroll]].FakeApps;
                break;
            default:
                Var8[i] = -32768;
                LVar2[i] = 0x80000000;
                break;
            }

            if (ShowStats == TRUE) {
                DisplayStatCount = 0;
                for (j = 0; j < 18; j++) {
                    if (GetMinStatValue(j, &QuickSearchCriteria[WhichCriteria]) > 0 || GetPriStatValue(j, &QuickSearchCriteria[WhichCriteria]) > 0) {
                        StatsDisplayed[DisplayStatCount] = j;
                        DisplayStatCount++;
                    }
                }

                for (j = DisplayStatCount; j < 18; j++) {
                    StatsDisplayed[j] = -1;
                }

                if (StatsDisplayed[ScrollLeftRight] != -1) {
                    Var14[i] = GiveMeValueFor(MMN30TheList[i + Scroll], NewOrder[StatsDisplayed[ScrollLeftRight]]);
                } else {
                    Var14[i] = -32768;
                }
                if (StatsDisplayed[ScrollLeftRight + 1] != -1) {
                    Var15[i] = GiveMeValueFor(MMN30TheList[i + Scroll], NewOrder[StatsDisplayed[ScrollLeftRight + 1]]);
                } else {
                    Var15[i] = -32768;
                }
                if (StatsDisplayed[ScrollLeftRight + 2] != -1) {
                    Var16[i] = GiveMeValueFor(MMN30TheList[i + Scroll], NewOrder[StatsDisplayed[ScrollLeftRight + 2]]);
                } else {
                    Var16[i] = -32768;
                }
                if (StatsDisplayed[ScrollLeftRight + 3] != -1) {
                    Var17[i] = GiveMeValueFor(MMN30TheList[i + Scroll], NewOrder[StatsDisplayed[ScrollLeftRight + 3]]);
                } else {
                    Var17[i] = -32768;
                }
                if (StatsDisplayed[ScrollLeftRight + 4] != -1) {
                    Var18[i] = GiveMeValueFor(MMN30TheList[i + Scroll], NewOrder[StatsDisplayed[ScrollLeftRight + 4]]);
                } else {
                    Var18[i] = -32768;
                }
                if (StatsDisplayed[ScrollLeftRight + 5] != -1) {
                    Var19[i] = GiveMeValueFor(MMN30TheList[i + Scroll], NewOrder[StatsDisplayed[ScrollLeftRight + 5]]);
                } else {
                    Var19[i] = -32768;
                }
            } else {
                if (ShortList_Verify(MMN30TheList[i + Scroll])) {
                    Var3[i] = 93;
                } else {
                    Var3[i] = 0;
                }

                if (PMW_GetClub(MMN30TheList[i + Scroll]) == 255) {
                    Var6[i] = 789;
                } else if (PMW_GetOnLoan(MMN30TheList[i + Scroll])) {
                    Var6[i] = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetLoanFromTeam(MMN30TheList[i + Scroll])));
                } else {
                    Var6[i] = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetClub(MMN30TheList[i + Scroll])));
                }
                if (Var6[i] == -32768) {
                    Var6[i] = 789;
                }

                Var14[i] = -32768;
                Var15[i] = -32768;
                Var16[i] = -32768;
                Var17[i] = -32768;
                Var18[i] = -32768;
            }
        }
    }

    if (ShowStats == TRUE) {
        if (StatsDisplayed[ScrollLeftRight] != -1) {
            Var20[0] = ShortNewOrder[StatsDisplayed[ScrollLeftRight]];
        } else {
            Var20[0] = -32768;
        }
        if (StatsDisplayed[ScrollLeftRight + 1] != -1) {
            Var20[1] = ShortNewOrder[StatsDisplayed[ScrollLeftRight + 1]];
        } else {
            Var20[1] = -32768;
        }
        if (StatsDisplayed[ScrollLeftRight + 2] != -1) {
            Var20[2] = ShortNewOrder[StatsDisplayed[ScrollLeftRight + 2]];
        } else {
            Var20[2] = -32768;
        }
        if (StatsDisplayed[ScrollLeftRight + 3] != -1) {
            Var20[3] = ShortNewOrder[StatsDisplayed[ScrollLeftRight + 3]];
        } else {
            Var20[3] = -32768;
        }
        if (StatsDisplayed[ScrollLeftRight + 4] != -1) {
            Var20[4] = ShortNewOrder[StatsDisplayed[ScrollLeftRight + 4]];
        } else {
            Var20[4] = -32768;
        }
        if (StatsDisplayed[ScrollLeftRight + 5] != -1) {
            Var20[5] = ShortNewOrder[StatsDisplayed[ScrollLeftRight + 5]];
        } else {
            Var20[5] = -32768;
        }

        Var1[1] = -32768;
        LVar3[0] = 0x80000000;
        Var6[i] = -32768;
    } else {
        Var1[1] = 259;
        LVar3[0] = PMW_FindClubBudget(humanteam);
    }

    Var1[10] = Func_GiveMeShortWord(StatDisplayed1);
    Var1[11] = Func_GiveMeShortWord(StatDisplayed2);

    for (i = 0; i < 18; i++) {
        if (ShowMinimumStats == TRUE) {
            Var13[i] = NewOrder[i];
            Var11[i] = ShortNewOrder[i];
            Var10[i] = GetMinStatValue(i, &QuickSearchCriteria[WhichCriteria]);
            Var1[12] = 1290;
        } else {
            Var13[i] = NewOrder[i];
            Var11[i] = ShortNewOrder[i];
            Var10[i] = GetPriStatValue(i, &QuickSearchCriteria[WhichCriteria]);
            Var1[12] = 859;
        }
    }
}

/*
================
Func_MinimumOrPriority

The bars show the lowest values that a player must have, or how much each ability counts. The analysis of the squad has only the second.
================
*/
static short Func_MinimumOrPriority(HOTSPOT_ITEM *HS_Ptr)
{
    if (MenuOption != MENU_M_MN30_3) {
        if (ShowMinimumStats == TRUE) {
            ShowMinimumStats = FALSE;
        } else {
            ShowMinimumStats = TRUE;
        }
        ForceRedraw = TRUE;
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
Func_ScrollUp

One page up
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (Scroll == 0) {
        return MENU_NOEXIT;
    }
    Scroll -= MaxNumberOfRows;
    if (Scroll < 0) {
        Scroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

One page down, as long as the list has a player there
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (Scroll + MaxNumberOfRows > ACTIVE_PLAYERS - 50) {
        Scroll = ACTIVE_PLAYERS - 51 - MaxNumberOfRows * 2;
    }
    if (MMN30TheList[Scroll + MaxNumberOfRows] < 0) {
        return MENU_NOEXIT;
    }
    Scroll += MaxNumberOfRows;
    return MENU_REDRAW;
}

/*
================
Func_ScrollLeft

One ability to the left
================
*/
static short Func_ScrollLeft(HOTSPOT_ITEM *HS_Ptr)
{
    if (ScrollLeftRight == 0) {
        return MENU_NOEXIT;
    }
    ScrollLeftRight--;
    if (ScrollLeftRight < 0) {
        ScrollLeftRight = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollRight

One ability to the right, as long as six are left
================
*/
static short Func_ScrollRight(HOTSPOT_ITEM *HS_Ptr)
{
    if (ScrollLeftRight + 6 >= DisplayStatCount) {
        return MENU_NOEXIT;
    }
    ScrollLeftRight++;
    return MENU_REDRAW;
}

/*
================
Func_ViewSquad

With the abilities on show, one of them to the right or to the left. With the clubs on show, on to the squad of the player's club.
================
*/
static short Func_ViewSquad(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (ShowStats == TRUE && MenuOption != MENU_M_MN30_3) {
        if (MouseButtons & BUTTON_CIRCLE) {
            if (ScrollLeftRight + 6 >= DisplayStatCount) {
                return MENU_NOEXIT;
            }
            ScrollLeftRight++;
            return MENU_REDRAW;
        } else if (MouseButtons & BUTTON_SQUARE) {
            if (ScrollLeftRight == 0) {
                return MENU_NOEXIT;
            }
            ScrollLeftRight--;
            if (ScrollLeftRight < 0) {
                ScrollLeftRight = 0;
            }
            return MENU_REDRAW;
        }
        // BUG: nothing is returned for the other buttons
    } else if (!ShowStats && MenuOption != MENU_M_MN30_3) {
        if (PMW_GetClub(MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll]) != 255 && PMW_GetClub(MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll]) != -1) {
            if (PMW_GetOnLoan(MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll])) {
                ViewSquad = PMW_GetLoanFromTeam(MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll]);
            } else {
                ViewSquad = PMW_GetClub(MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll]);
            }
            MenuOption = 2;
            MenuCameFrom = MENU_M_MN30_2;
            SquadMenu_CameFrom = MENU_M_MN30_2;
            return MENU_EXIT;
        }
        return MENU_NOEXIT;
    } else {
        return MENU_NOEXIT;
    }
}

/*
================
Func_Player_Stuff

With the cross, two players of the squad in turn exchange their shirts. With the circle, on to the menu of the player.
================
*/
static short Func_Player_Stuff(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & BUTTON_CROSS) {
        if (MenuOption != MENU_M_MN30_3) {
            return MENU_NOEXIT;
        }
        if (MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll] == -1) {
            return MENU_NOEXIT;
        }
        if (PMW_GetClubControl(PMW_GetClub(MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll])) <= 0) {
            return MENU_REDRAW;
        }
        if (PMW_GetOnLoan(MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll]) == 1
                && PMW_GetClub(MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll]) != ViewSquad) {
            DoMessageBox(GetTextAddr(1130), 0);
            return MENU_REDRAW;
        }
        if (CurrentPlayer == -1) {
            CurrentPlayer = MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll];
        } else {
            short Shirt1;    // our name
            short Shirt2;    // our name

            Shirt1 = PMW_GetShirtNo(CurrentPlayer);
            Shirt2 = PMW_GetShirtNo(MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll]);
            PMW_SetShirtNo(CurrentPlayer, Shirt2);
            PMW_SetShirtNo(MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll], Shirt1);
            CurrentPlayer = -1;
        }
        return MENU_REDRAW;
    } else if (MouseButtons & BUTTON_CIRCLE) {
        if (MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll] != -1) {
            ViewPlayer = MMN30TheList[HS_Ptr->HS_TabRowNum + Scroll];
            PlayerMenu_CameFrom = MenuOption;
            MenuOption = MENU_M_MN4;
            return MENU_EXIT;
        }
    }
    return MENU_NOEXIT;
}

/*
================
SortList1InitTicks

Marks what the list is sorted by: the priorities or one of the orders in SortDisplayOrder[]
================
*/
static short SortList1InitTicks(DROP_MENU_HEADER *DMHPtr, DROP_MENU_ITEM *MenuPtr)
{
    short i = 0;

    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM) {
            MenuPtr[i].Status &= ~DDMI_TICKED;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    i = -1;
    do {
        i++;
    } while (SortDisplayOrder[i] != SORT_NONE && SortDisplayOrder[i] != SortM_MN30);

    if (SortDisplayOrder[i] != SORT_NONE) {
        MenuPtr[i + 2].Status |= DDMI_TICKED;
    }

    if (Priority == TRUE) {
        MenuPtr[1].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

/*
================
Func_SortPopUpClick

Sorts by the priorities, or no longer by them, or by another order
================
*/
static short Func_SortPopUpClick(DROP_MENU_HEADER *DMHPtr)
{
    if (DMHPtr->ItemID == 0) {
        if (Priority == TRUE) {
            SortM_MN30 = SORT_PRICE;
            Priority = FALSE;
        } else {
            Priority = TRUE;
            SortM_MN30 = SORT_NONE;
        }
    } else {
        Priority = FALSE;
        SortM_MN30 = SortDisplayOrder[DMHPtr->ItemID - 1];
    }
    SortList1InitTicks(DMHPtr, DMHPtr->VoidPtr);
    ForceRedraw = TRUE;
    return MENU_EXIT;
}

/*
================
SortList1_Type_Init

Sets the marks when the list opens
================
*/
static short SortList1_Type_Init(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;    // our name

    return SortList1InitTicks(DMHPtr, MenuPtr);
}

/*
================
WhatDivsInitTicks

Marks which players the search takes in. The divisions can be chosen only while it takes in the players at home.
================
*/
static short WhatDivsInitTicks(DROP_MENU_HEADER *DMHPtr, DROP_MENU_ITEM *MenuPtr)
{
    short i = 0;

    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM || MenuPtr[i].Type == DDMI_ITEM_LPTR) {
            MenuPtr[i].Status = DDMI_ACTIVE;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    if (QuickSearchCriteria[WhichCriteria].IncludeYourSqaud == TRUE) {
        MenuPtr[1].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].IncludeSameType == TRUE) {
        MenuPtr[2].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].IncludeShortList == TRUE) {
        MenuPtr[3].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].Domestic == TRUE) {
        MenuPtr[4].Status |= DDMI_TICKED;
        if (GetNumberOfDivs() > 0 && QuickSearchCriteria[WhichCriteria].Division[0] == TRUE) {
            MenuPtr[6].Status |= DDMI_TICKED;
        }
        if (GetNumberOfDivs() > 1 && QuickSearchCriteria[WhichCriteria].Division[1] == TRUE) {
            MenuPtr[7].Status |= DDMI_TICKED;
        }
        if (GetNumberOfDivs() > 2 && QuickSearchCriteria[WhichCriteria].Division[2] == TRUE) {
            MenuPtr[8].Status |= DDMI_TICKED;
        }
        if (GetNumberOfDivs() > 3 && QuickSearchCriteria[WhichCriteria].Division[3] == TRUE) {
            MenuPtr[9].Status |= DDMI_TICKED;
        }
        if (GetNumberOfDivs() > 4 && QuickSearchCriteria[WhichCriteria].Division[4] == TRUE) {
            MenuPtr[10].Status |= DDMI_TICKED;
        }
        if (GetNumberOfDivs() > 5 && QuickSearchCriteria[WhichCriteria].Division[5] == TRUE) {
            MenuPtr[11].Status |= DDMI_TICKED;
        }
    } else {
        for (i = 0; i < GetNumberOfDivs(); i++) {
            MenuPtr[i + 6].Status = DDMI_INACTIVE;
        }
    }
    if (QuickSearchCriteria[WhichCriteria].Europe == TRUE) {
        MenuPtr[5].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

/*
================
PopUp_WhatDivs_Init

Sets the marks when the list opens
================
*/
static short PopUp_WhatDivs_Init(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;    // our name

    return WhatDivsInitTicks(DMHPtr, MenuPtr);
}

/*
================
Func_WhatDivsPopUpClick

Takes another group of players into the search, or out of it. The own squad and the players of the same kind exclude each other, and so do home and
abroad.
================
*/
static short Func_WhatDivsPopUpClick(DROP_MENU_HEADER *DMHPtr)
{
    short itemnumber;    // our name

    itemnumber = DMHPtr->ItemID;
    switch (itemnumber) {
    case 0:
        if (!QuickSearchCriteria[WhichCriteria].IncludeYourSqaud) {
            QuickSearchCriteria[WhichCriteria].IncludeSameType = FALSE;
            QuickSearchCriteria[WhichCriteria].IncludeYourSqaud = TRUE;
        } else {
            QuickSearchCriteria[WhichCriteria].IncludeYourSqaud = FALSE;
        }
        break;
    case 1:
        if (!QuickSearchCriteria[WhichCriteria].IncludeSameType) {
            QuickSearchCriteria[WhichCriteria].IncludeYourSqaud = FALSE;
            QuickSearchCriteria[WhichCriteria].IncludeSameType = TRUE;
        } else {
            QuickSearchCriteria[WhichCriteria].IncludeSameType = FALSE;
        }
        break;
    case 2:
        if (!QuickSearchCriteria[WhichCriteria].IncludeShortList) {
            QuickSearchCriteria[WhichCriteria].IncludeShortList = TRUE;
        } else {
            QuickSearchCriteria[WhichCriteria].IncludeShortList = FALSE;
        }
        break;
    case 3:
        if (QuickSearchCriteria[WhichCriteria].Domestic == TRUE) {
            QuickSearchCriteria[WhichCriteria].Domestic = FALSE;
        } else {
            QuickSearchCriteria[WhichCriteria].Domestic = TRUE;
            QuickSearchCriteria[WhichCriteria].Europe = FALSE;
        }
        break;
    case 4:
        if (QuickSearchCriteria[WhichCriteria].Europe == TRUE) {
            QuickSearchCriteria[WhichCriteria].Europe = FALSE;
        } else {
            QuickSearchCriteria[WhichCriteria].Europe = TRUE;
            QuickSearchCriteria[WhichCriteria].Domestic = FALSE;
        }
        break;
    case 5:
        QuickSearchCriteria[WhichCriteria].Division[0] ^= TRUE;
        break;
    case 6:
        QuickSearchCriteria[WhichCriteria].Division[1] ^= TRUE;
        QuickSearchCriteria[WhichCriteria].Division[0] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[2] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[3] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[4] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[5] = FALSE;
        break;
    case 7:
        QuickSearchCriteria[WhichCriteria].Division[2] ^= TRUE;
        QuickSearchCriteria[WhichCriteria].Division[0] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[1] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[3] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[4] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[5] = FALSE;
        break;
    case 8:
        QuickSearchCriteria[WhichCriteria].Division[3] ^= TRUE;
        QuickSearchCriteria[WhichCriteria].Division[0] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[1] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[2] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[4] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[5] = FALSE;
        break;
    case 9:
        QuickSearchCriteria[WhichCriteria].Division[4] ^= TRUE;
        QuickSearchCriteria[WhichCriteria].Division[0] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[1] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[2] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[3] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[5] = FALSE;
        break;
    case 10:
        QuickSearchCriteria[WhichCriteria].Division[5] ^= TRUE;
        QuickSearchCriteria[WhichCriteria].Division[0] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[1] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[2] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[3] = FALSE;
        QuickSearchCriteria[WhichCriteria].Division[4] = FALSE;
        break;
    default:
        ExitPrintf("You seem to have clicked on a nonexistent menu item - well done! You win ");
    }
    WhatDivsInitTicks(DMHPtr, DMHPtr->VoidPtr);
    ForceRedraw = TRUE;
    return MENU_DDM_STAY;
}

/*
================
PopUp_Type_Init

Sets the marks when the list opens
================
*/
static short PopUp_Type_Init(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;    // our name

    return TypeInitTicks(DMHPtr, MenuPtr);
}

/*
================
TypeInitTicks

Marks the positions, sides and terms that the search asks for
================
*/
static short TypeInitTicks(DROP_MENU_HEADER *DMHPtr, DROP_MENU_ITEM *MenuPtr)
{
    short i = 0;    // our name

    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM) {
            MenuPtr[i].Status = DDMI_ACTIVE;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    if (QuickSearchCriteria[WhichCriteria].GKeeper == TRUE) {
        MenuPtr[1].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].Defender == TRUE) {
        MenuPtr[2].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].Midfield == TRUE) {
        MenuPtr[3].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].Forward == TRUE) {
        MenuPtr[4].Status |= DDMI_TICKED;
    }

    if (QuickSearchCriteria[WhichCriteria].Left == TRUE) {
        MenuPtr[6].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].Centre == TRUE) {
        MenuPtr[7].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].Right == TRUE) {
        MenuPtr[8].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].BothSides == TRUE) {
        MenuPtr[9].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].AllSides == TRUE) {
        MenuPtr[10].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].AnySide == TRUE) {
        MenuPtr[11].Status |= DDMI_TICKED;
    }

    if (QuickSearchCriteria[WhichCriteria].TransListed == TRUE) {
        MenuPtr[13].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].LoanListed == TRUE) {
        MenuPtr[14].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].Unsettled == TRUE) {
        MenuPtr[15].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].ContExpiring == TRUE) {
        MenuPtr[16].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].FreeAgent) {
        MenuPtr[17].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].AnyAgent == TRUE) {
        MenuPtr[18].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

/*
================
Func_TypePopUpClick

Asks for another position, for other sides or for other terms. Of the positions only one can be chosen, and without a side or a term "any" is set.
================
*/
static short Func_TypePopUpClick(DROP_MENU_HEADER *DMHPtr)
{
    short itemnumber;
    short Fake_itemnumber;

    itemnumber = DMHPtr->ItemID;
    if (itemnumber >= 0 && itemnumber <= 3) {
        switch (itemnumber) {
        case 1:
            QuickSearchCriteria[WhichCriteria].GKeeper = FALSE;
            QuickSearchCriteria[WhichCriteria].Defender ^= TRUE;
            QuickSearchCriteria[WhichCriteria].Midfield = FALSE;
            QuickSearchCriteria[WhichCriteria].Forward = FALSE;
            break;
        case 2:
            QuickSearchCriteria[WhichCriteria].GKeeper = FALSE;
            QuickSearchCriteria[WhichCriteria].Defender = FALSE;
            QuickSearchCriteria[WhichCriteria].Midfield ^= TRUE;
            QuickSearchCriteria[WhichCriteria].Forward = FALSE;
            break;
        case 3:
            QuickSearchCriteria[WhichCriteria].GKeeper = FALSE;
            QuickSearchCriteria[WhichCriteria].Defender = FALSE;
            QuickSearchCriteria[WhichCriteria].Midfield = FALSE;
            QuickSearchCriteria[WhichCriteria].Forward ^= TRUE;
            break;
        case 0:
        default:
            QuickSearchCriteria[WhichCriteria].GKeeper ^= TRUE;
            QuickSearchCriteria[WhichCriteria].Defender = FALSE;
            QuickSearchCriteria[WhichCriteria].Midfield = FALSE;
            QuickSearchCriteria[WhichCriteria].Forward = FALSE;
            break;
        }
        TypeInitTicks(DMHPtr, DMHPtr->VoidPtr);
        ForceRedraw = TRUE;
        return MENU_DDM_STAY;
    } else if (itemnumber >= 5 && itemnumber <= 10) {
        Fake_itemnumber = itemnumber - 5;
        switch (Fake_itemnumber) {
        case 0:
            QuickSearchCriteria[WhichCriteria].Left ^= TRUE;
            QuickSearchCriteria[WhichCriteria].AnySide = FALSE;
            break;
        case 1:
            QuickSearchCriteria[WhichCriteria].Centre ^= TRUE;
            QuickSearchCriteria[WhichCriteria].AnySide = FALSE;
            break;
        case 2:
            QuickSearchCriteria[WhichCriteria].Right ^= TRUE;
            QuickSearchCriteria[WhichCriteria].AnySide = FALSE;
            break;
        case 3:
            QuickSearchCriteria[WhichCriteria].BothSides ^= TRUE;
            QuickSearchCriteria[WhichCriteria].Left = FALSE;
            QuickSearchCriteria[WhichCriteria].Centre = FALSE;
            QuickSearchCriteria[WhichCriteria].Right = FALSE;
            QuickSearchCriteria[WhichCriteria].AllSides = FALSE;
            QuickSearchCriteria[WhichCriteria].AnySide = FALSE;
            break;
        case 4:
            QuickSearchCriteria[WhichCriteria].AllSides ^= TRUE;
            QuickSearchCriteria[WhichCriteria].BothSides = FALSE;
            QuickSearchCriteria[WhichCriteria].Left = FALSE;
            QuickSearchCriteria[WhichCriteria].Centre = FALSE;
            QuickSearchCriteria[WhichCriteria].Right = FALSE;
            QuickSearchCriteria[WhichCriteria].AnySide = FALSE;
            break;
        case 5:
        default:
            QuickSearchCriteria[WhichCriteria].AnySide ^= TRUE;
            break;
        }

        if (!QuickSearchCriteria[WhichCriteria].Left && !QuickSearchCriteria[WhichCriteria].Right && !QuickSearchCriteria[WhichCriteria].Centre
                && !QuickSearchCriteria[WhichCriteria].BothSides && !QuickSearchCriteria[WhichCriteria].AllSides) {
            QuickSearchCriteria[WhichCriteria].AnySide = TRUE;
        }
        if (QuickSearchCriteria[WhichCriteria].AnySide == TRUE) {
            QuickSearchCriteria[WhichCriteria].Left = FALSE;
            QuickSearchCriteria[WhichCriteria].Centre = FALSE;
            QuickSearchCriteria[WhichCriteria].Right = FALSE;
            QuickSearchCriteria[WhichCriteria].BothSides = FALSE;
            QuickSearchCriteria[WhichCriteria].AllSides = FALSE;
        }
        TypeInitTicks(DMHPtr, DMHPtr->VoidPtr);
        ForceRedraw = TRUE;
        return MENU_DDM_STAY;
    } else if (itemnumber >= 12 && itemnumber <= 17) {
        Fake_itemnumber = itemnumber - 12;
        if (Fake_itemnumber == 0) {
            if (QuickSearchCriteria[WhichCriteria].TransListed == TRUE) {
                QuickSearchCriteria[WhichCriteria].TransListed = FALSE;
            } else {
                QuickSearchCriteria[WhichCriteria].TransListed = TRUE;
                QuickSearchCriteria[WhichCriteria].AnyAgent = FALSE;
            }
        } else if (Fake_itemnumber == 1) {
            if (QuickSearchCriteria[WhichCriteria].LoanListed == TRUE) {
                QuickSearchCriteria[WhichCriteria].LoanListed = FALSE;
            } else {
                QuickSearchCriteria[WhichCriteria].LoanListed = TRUE;
                QuickSearchCriteria[WhichCriteria].AnyAgent = FALSE;
            }
        } else if (Fake_itemnumber == 2) {
            if (QuickSearchCriteria[WhichCriteria].Unsettled == TRUE) {
                QuickSearchCriteria[WhichCriteria].Unsettled = FALSE;
            } else {
                QuickSearchCriteria[WhichCriteria].Unsettled = TRUE;
                QuickSearchCriteria[WhichCriteria].AnyAgent = FALSE;
            }
        } else if (Fake_itemnumber == 3) {
            if (QuickSearchCriteria[WhichCriteria].ContExpiring == TRUE) {
                QuickSearchCriteria[WhichCriteria].ContExpiring = FALSE;
            } else {
                QuickSearchCriteria[WhichCriteria].ContExpiring = TRUE;
                QuickSearchCriteria[WhichCriteria].AnyAgent = FALSE;
            }
        } else if (Fake_itemnumber == 4) {
            if (QuickSearchCriteria[WhichCriteria].FreeAgent == TRUE) {
                QuickSearchCriteria[WhichCriteria].FreeAgent = FALSE;
            } else {
                QuickSearchCriteria[WhichCriteria].FreeAgent = TRUE;
                QuickSearchCriteria[WhichCriteria].AnyAgent = FALSE;
            }
        } else if (Fake_itemnumber == 5) {
            if (QuickSearchCriteria[WhichCriteria].AnyAgent == TRUE) {
                QuickSearchCriteria[WhichCriteria].AnyAgent = FALSE;
            } else {
                QuickSearchCriteria[WhichCriteria].AnyAgent = TRUE;
                QuickSearchCriteria[WhichCriteria].TransListed = FALSE;
                QuickSearchCriteria[WhichCriteria].LoanListed = FALSE;
                QuickSearchCriteria[WhichCriteria].Unsettled = FALSE;
                QuickSearchCriteria[WhichCriteria].ContExpiring = FALSE;
                QuickSearchCriteria[WhichCriteria].FreeAgent = FALSE;
            }
        }

        if (!QuickSearchCriteria[WhichCriteria].TransListed && !QuickSearchCriteria[WhichCriteria].LoanListed
                && !QuickSearchCriteria[WhichCriteria].Unsettled
                && !QuickSearchCriteria[WhichCriteria].ContExpiring && !QuickSearchCriteria[WhichCriteria].FreeAgent) {
            QuickSearchCriteria[WhichCriteria].AnyAgent = TRUE;
        }
        if (QuickSearchCriteria[WhichCriteria].TransListed == TRUE || QuickSearchCriteria[WhichCriteria].LoanListed == TRUE
                || QuickSearchCriteria[WhichCriteria].Unsettled == TRUE || QuickSearchCriteria[WhichCriteria].ContExpiring == TRUE
                || QuickSearchCriteria[WhichCriteria].FreeAgent == TRUE) {
            QuickSearchCriteria[WhichCriteria].AnyAgent = FALSE;
        }
    } else {
        ExitPrintf("You seem to have clicked on a nonexistent menu item");
    }
    TypeInitTicks(DMHPtr, DMHPtr->VoidPtr);
    ForceRedraw = TRUE;
    return MENU_DDM_STAY;
}

/*
================
StatsAnPopUp_Type_Init

Sets the marks when the list opens
================
*/
static short StatsAnPopUp_Type_Init(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;    // our name

    return StatsAnTypeInitTicks(DMHPtr, MenuPtr);
}

/*
================
StatsAnTypeInitTicks

Marks the positions and sides that the analysis of the squad asks for
================
*/
static short StatsAnTypeInitTicks(DROP_MENU_HEADER *DMHPtr, DROP_MENU_ITEM *MenuPtr)
{
    short i = 0;    // our name

    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM) {
            MenuPtr[i].Status = DDMI_ACTIVE;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    if (QuickSearchCriteria[WhichCriteria].GKeeper == TRUE) {
        MenuPtr[1].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].Defender == TRUE) {
        MenuPtr[2].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].Midfield == TRUE) {
        MenuPtr[3].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].Forward == TRUE) {
        MenuPtr[4].Status |= DDMI_TICKED;
    }

    if (QuickSearchCriteria[WhichCriteria].Left == TRUE) {
        MenuPtr[6].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].Centre == TRUE) {
        MenuPtr[7].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].Right == TRUE) {
        MenuPtr[8].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].BothSides == TRUE) {
        MenuPtr[9].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].AllSides == TRUE) {
        MenuPtr[10].Status |= DDMI_TICKED;
    }
    if (QuickSearchCriteria[WhichCriteria].AnySide == TRUE) {
        MenuPtr[11].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

/*
================
Func_StatsAnTypePopUpClick

Asks for another position or for other sides. Here the positions don't exclude each other.
================
*/
static short Func_StatsAnTypePopUpClick(DROP_MENU_HEADER *DMHPtr)
{
    short itemnumber;
    short Fake_itemnumber;    // our name

    itemnumber = DMHPtr->ItemID;
    if (itemnumber >= 0 && itemnumber <= 3) {
        switch (itemnumber) {
        case 1:
            QuickSearchCriteria[WhichCriteria].Defender ^= TRUE;
            break;
        case 2:
            QuickSearchCriteria[WhichCriteria].Midfield ^= TRUE;
            break;
        case 3:
            QuickSearchCriteria[WhichCriteria].Forward ^= TRUE;
            break;
        case 0:
        default:
            QuickSearchCriteria[WhichCriteria].GKeeper ^= TRUE;
            break;
        }
    } else if (itemnumber >= 5 && itemnumber <= 11) {
        Fake_itemnumber = itemnumber - 5;
        switch (Fake_itemnumber) {
        case 0:
            QuickSearchCriteria[WhichCriteria].Left ^= TRUE;
            QuickSearchCriteria[WhichCriteria].AnySide = FALSE;
            break;
        case 1:
            QuickSearchCriteria[WhichCriteria].Centre ^= TRUE;
            QuickSearchCriteria[WhichCriteria].AnySide = FALSE;
            break;
        case 2:
            QuickSearchCriteria[WhichCriteria].Right ^= TRUE;
            QuickSearchCriteria[WhichCriteria].AnySide = FALSE;
            break;
        case 3:
            QuickSearchCriteria[WhichCriteria].BothSides ^= TRUE;
            QuickSearchCriteria[WhichCriteria].Left = FALSE;
            QuickSearchCriteria[WhichCriteria].Centre = FALSE;
            QuickSearchCriteria[WhichCriteria].Right = FALSE;
            QuickSearchCriteria[WhichCriteria].AllSides = FALSE;
            QuickSearchCriteria[WhichCriteria].AnySide = FALSE;
            break;
        case 4:
            QuickSearchCriteria[WhichCriteria].AllSides ^= TRUE;
            QuickSearchCriteria[WhichCriteria].BothSides = FALSE;
            QuickSearchCriteria[WhichCriteria].Left = FALSE;
            QuickSearchCriteria[WhichCriteria].Centre = FALSE;
            QuickSearchCriteria[WhichCriteria].Right = FALSE;
            QuickSearchCriteria[WhichCriteria].AnySide = FALSE;
            break;
        case 5:
        default:
            QuickSearchCriteria[WhichCriteria].AnySide ^= TRUE;
            break;
        }

        if (!QuickSearchCriteria[WhichCriteria].Left && !QuickSearchCriteria[WhichCriteria].Right && !QuickSearchCriteria[WhichCriteria].Centre
                && !QuickSearchCriteria[WhichCriteria].BothSides && !QuickSearchCriteria[WhichCriteria].AllSides) {
            QuickSearchCriteria[WhichCriteria].AnySide = TRUE;
        }
        if (QuickSearchCriteria[WhichCriteria].AnySide == TRUE) {
            QuickSearchCriteria[WhichCriteria].Left = FALSE;
            QuickSearchCriteria[WhichCriteria].Centre = FALSE;
            QuickSearchCriteria[WhichCriteria].Right = FALSE;
            QuickSearchCriteria[WhichCriteria].BothSides = FALSE;
            QuickSearchCriteria[WhichCriteria].AllSides = FALSE;
        }
        StatsAnTypeInitTicks(DMHPtr, DMHPtr->VoidPtr);
        ForceRedraw = TRUE;
        return MENU_DDM_STAY;
    }
    StatsAnTypeInitTicks(DMHPtr, DMHPtr->VoidPtr);
    ForceRedraw = TRUE;
    return MENU_DDM_STAY;
}

/*
================
Func_Back

Back to where the menu was called from
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    if (MenuOption == MENU_M_MN30_3) {
        if (MenuCameFrom == 2) {
            MenuOption = MenuCameFrom;
            MenuCameFrom = -1;
        } else {
            MenuCameFrom = MENU_M_MN30_3;
            MenuOption = MENU_A_MN1;
        }
        MenuOption = MENU_M_MN7;
    } else {
        MenuCameFrom = MENU_M_MN30_2;
        MenuOption = MENU_A_MN1;
    }
    return MENU_EXIT;
}

/*
================
PopUp_Options_Init

All 16 places can be chosen for saving
================
*/
static short PopUp_Options_Init(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;    // our name
    short i = 0;    // our name

    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM) {
            MenuPtr[i].Status = DDMI_ACTIVE;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);
    return MENU_DDM_STAY;
}

/*
================
PopUp_Options_Init2

Only the places that hold a saved search can be chosen for loading
================
*/
static short PopUp_Options_Init2(DROP_MENU_HEADER *DMHPtr)
{
    short i = 0;
    DROP_MENU_ITEM *MenuPtr;

    MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM || MenuPtr[i].Type == DDMI_ITEM_CPTR) {
            MenuPtr[i].Status = DDMI_ACTIVE;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    for (i = 0; i < 16; i++) {
        if (!SavedSearchCriteria.IfTheresASave[i]) {
            MenuPtr[i + 1].Status = DDMI_INACTIVE;
        } else {
            MenuPtr[i + 1].Status = DDMI_ACTIVE;
        }
    }
    return MENU_DDM_STAY;
}

/*
================
Func_Reset

Clears the criteria
================
*/
static short Func_Reset(HOTSPOT_ITEM *HS_Ptr)
{
    ClearBarsCriteria(&QuickSearchCriteria[WhichCriteria]);
    ClearCriteria(&QuickSearchCriteria[WhichCriteria]);
    return MENU_REDRAW;
}

/*
================
Func_OptionsPopUpClick

Saves the criteria in one of 16 places, after a question
================
*/
static short Func_OptionsPopUpClick(DROP_MENU_HEADER *DMHPtr)
{
    static MachineHotspotT hotspotchecktext[3] = {
        { 248, 296, 140, 30, 248, ALIGN_CENTRE, 0, 0 },
        { 392, 296, 140, 30, 249, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };
    char tempstring[60];

    if ((unsigned int) DMHPtr->ItemID < 16) {
        sprintf(tempstring, GetTextAddr(2617), SavedSearchCriteria.StoreName[DMHPtr->ItemID]);
        if (DoHotspotBox(tempstring, 0, hotspotchecktext) == 0) {
            return MENU_REDRAW;
        }
        Func_SaveCrit(DMHPtr->ItemID);
    }
    ForceRedraw = TRUE;
    return MENU_DDM_REDRAW;
}

/*
================
Func_OptionsPopUpClick2

Takes the criteria from one of the 16 places
================
*/
static short Func_OptionsPopUpClick2(DROP_MENU_HEADER *DMHPtr)
{
    static MachineHotspotT hotspotchecktext[3] = {
        { 248, 296, 140, 30, 248, ALIGN_CENTRE, 0, 0 },
        { 392, 296, 140, 30, 249, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };
    char tempstring[60];    // unused in the original as well

    Func_RestoreSave(DMHPtr->ItemID);
    ForceRedraw = TRUE;
    return MENU_DDM_REDRAW;
}

/*
================
PopUp_Options_InitStatsAnaly

All 16 places can be chosen for saving
================
*/
static short PopUp_Options_InitStatsAnaly(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;    // our name
    short i = 0;    // our name

    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM) {
            MenuPtr[i].Status = DDMI_ACTIVE;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);
    return MENU_DDM_STAY;
}

/*
================
PopUp_Options_InitStatsAnaly2

Only the places that hold a saved search can be chosen for loading
================
*/
static short PopUp_Options_InitStatsAnaly2(DROP_MENU_HEADER *DMHPtr)
{
    short i = 0;
    DROP_MENU_ITEM *MenuPtr;

    MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM || MenuPtr[i].Type == DDMI_ITEM_CPTR) {
            MenuPtr[i].Status = DDMI_ACTIVE;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    for (i = 0; i < 16; i++) {
        if (!SavedSearchCriteria.IfTheresASave[i]) {
            MenuPtr[i + 1].Status = DDMI_INACTIVE;
        } else {
            MenuPtr[i + 1].Status = DDMI_ACTIVE;
        }
    }
    return MENU_DDM_STAY;
}

/*
================
Func_OptionsPopUpClickStatsAnaly

The same for the analysis of the squad
================
*/
static short Func_OptionsPopUpClickStatsAnaly(DROP_MENU_HEADER *DMHPtr)
{
    static MachineHotspotT hotspotchecktext[3] = {
        { 248, 296, 140, 30, 248, ALIGN_CENTRE, 0, 0 },
        { 392, 296, 140, 30, 249, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };
    char tempstring[60];

    if ((unsigned int) DMHPtr->ItemID < 16) {
        sprintf(tempstring, GetTextAddr(2617), SavedSearchCriteria.StoreName[DMHPtr->ItemID]);
        if (DoHotspotBox(tempstring, 0, hotspotchecktext) == 0) {
            return MENU_REDRAW;
        }
        Func_SaveCrit(DMHPtr->ItemID);
    }
    ForceRedraw = TRUE;
    return MENU_DDM_REDRAW;
}

/*
================
Func_OptionsPopUpClickStatsAnaly2

The same for the analysis of the squad, which has no lowest values
================
*/
static short Func_OptionsPopUpClickStatsAnaly2(DROP_MENU_HEADER *DMHPtr)
{
    static MachineHotspotT hotspotchecktext[3] = {
        { 248, 296, 140, 30, 248, ALIGN_CENTRE, 0, 0 },
        { 392, 296, 140, 30, 249, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };
    char tempstring[60];    // unused in the original as well

    Func_RestoreSave(DMHPtr->ItemID);
    ClearMinimumBarsCriteria(&QuickSearchCriteria[WhichCriteria]);
    ForceRedraw = TRUE;
    return MENU_DDM_REDRAW;
}

/*
================
PopUp_Data1Init

Marks what the first column of facts shows
================
*/
static short PopUp_Data1Init(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr;
    short i = 0;    // our name

    MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM) {
            MenuPtr[i].Status &= ~DDMI_TICKED;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    switch (StatDisplayed1) {
    case 61:
        MenuPtr[1].Status |= DDMI_TICKED;
        break;
    case 1067:
        MenuPtr[2].Status |= DDMI_TICKED;
        break;
    case 67:
        MenuPtr[3].Status |= DDMI_TICKED;
        break;
    case 64:
        MenuPtr[4].Status |= DDMI_TICKED;
        break;
    case 1509:
        MenuPtr[5].Status |= DDMI_TICKED;
        break;
    case 1057:
        MenuPtr[6].Status |= DDMI_TICKED;
        break;
    case 246:
        MenuPtr[7].Status |= DDMI_TICKED;
        break;
    }
    return MENU_DDM_STAY;
}

/*
================
Func_Data1PopUpClick

Shows another fact in the first column
================
*/
static short Func_Data1PopUpClick(DROP_MENU_HEADER *DMHPtr)
{
    switch (DMHPtr->ItemID) {
    case 0:
        StatDisplayed1 = 61;
        break;
    case 1:
        StatDisplayed1 = 1067;
        break;
    case 2:
        StatDisplayed1 = 67;
        break;
    case 3:
        StatDisplayed1 = 64;
        break;
    case 4:
        StatDisplayed1 = 1509;
        break;
    case 5:
        StatDisplayed1 = 1057;
        break;
    case 6:
        StatDisplayed1 = 246;
        break;
    }
    return MENU_DDM_REDRAW;
}

/*
================
PopUp_Data2Init

Marks what the second column of facts shows
================
*/
static short PopUp_Data2Init(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr;
    short i = 0;    // our name

    MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM) {
            MenuPtr[i].Status &= ~DDMI_TICKED;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    switch (StatDisplayed2) {
    case 61:
        MenuPtr[1].Status |= DDMI_TICKED;
        break;
    case 1067:
        MenuPtr[2].Status |= DDMI_TICKED;
        break;
    case 67:
        MenuPtr[3].Status |= DDMI_TICKED;
        break;
    case 64:
        MenuPtr[4].Status |= DDMI_TICKED;
        break;
    case 1509:
        MenuPtr[5].Status |= DDMI_TICKED;
        break;
    case 1057:
        MenuPtr[6].Status |= DDMI_TICKED;
        break;
    case 246:
        MenuPtr[7].Status |= DDMI_TICKED;
        break;
    }
    return MENU_DDM_STAY;
}

/*
================
Func_Data2PopUpClick

Shows another fact in the second column
================
*/
static short Func_Data2PopUpClick(DROP_MENU_HEADER *DMHPtr)
{
    switch (DMHPtr->ItemID) {
    case 0:
        StatDisplayed2 = 61;
        break;
    case 1:
        StatDisplayed2 = 1067;
        break;
    case 2:
        StatDisplayed2 = 67;
        break;
    case 3:
        StatDisplayed2 = 64;
        break;
    case 4:
        StatDisplayed2 = 1509;
        break;
    case 5:
        StatDisplayed2 = 1057;
        break;
    case 6:
        StatDisplayed2 = 246;
        break;
    }
    return MENU_DDM_REDRAW;
}

/*
================
Func_MoveBar

Moves the bar of an ability by 10, or to the middle with the cross
================
*/
static short Func_MoveBar(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;
    short Rating;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (ShowMinimumStats == TRUE) {
        Rating = GetMinStatValue(HS_Ptr->HS_TabRowNum, &QuickSearchCriteria[WhichCriteria]);
    } else {
        Rating = GetPriStatValue(HS_Ptr->HS_TabRowNum, &QuickSearchCriteria[WhichCriteria]);
    }

    if (MouseButtons & BUTTON_CIRCLE) {
        if (Rating <= 90) {
            ForceRedraw = TRUE;
            SetStatValue(Rating + 10, HS_Ptr->HS_TabRowNum, &QuickSearchCriteria[WhichCriteria], ShowMinimumStats);
            return MENU_REDRAW;
        }
    } else if (MouseButtons & BUTTON_SQUARE) {
        if (Rating >= 10) {
            ForceRedraw = TRUE;
            SetStatValue(Rating - 10, HS_Ptr->HS_TabRowNum, &QuickSearchCriteria[WhichCriteria], ShowMinimumStats);
            return MENU_REDRAW;
        }
    } else if (MouseButtons & BUTTON_CROSS) {
        ForceRedraw = TRUE;
        SetStatValue(50, HS_Ptr->HS_TabRowNum, &QuickSearchCriteria[WhichCriteria], ShowMinimumStats);
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
PriceUpDown

Puts the highest price up or down by Number. Where that would be less than nothing, the digit goes from 0 to 9.
================
*/
static short PriceUpDown(HOTSPOT_ITEM *HS_Ptr, long Number)
{
    long val;

    GetHotspotButtons();
    val = QuickSearchCriteria[WhichCriteria].MaxPrice;
    if (DoAllMouseButtons() & BUTTON_CIRCLE) {
        val += Number;
        if (val > 99000000) {
            val = 99000000;
        }
    } else if (DoAllMouseButtons() & BUTTON_SQUARE) {
        if (val - Number < 0) {
            val += Number * 9;
        } else {
            val -= Number;
        }
    }
    ForceRedraw = TRUE;
    QuickSearchCriteria[WhichCriteria].MaxPrice = val;
    return MENU_REDRAW;
}

/*
================
Func_10_MillP

The digits of the price: ten millions
================
*/
static short Func_10_MillP(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 10000000);
}

/*
================
Func_1_MillP

Millions
================
*/
static short Func_1_MillP(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 1000000);
}

/*
================
Func_100_ThouP

Hundred thousands
================
*/
static short Func_100_ThouP(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 100000);
}

/*
================
Func_10_ThouP

Ten thousands
================
*/
static short Func_10_ThouP(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 10000);
}

/*
================
Func_1_ThouP

Thousands
================
*/
static short Func_1_ThouP(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 1000);
}

/*
================
WageUpDown

The same for the highest wage
================
*/
static short WageUpDown(HOTSPOT_ITEM *HS_Ptr, long Number)
{
    long Btns;
    long val;

    Btns = GetHotspotButtons();
    val = QuickSearchCriteria[WhichCriteria].MaxWage;
    if ((DoAllMouseButtons() & BUTTON_CIRCLE) || (Btns & BUTTON_TRIANGLE)) {
        val += Number;
        if (val > 99900) {
            val = 99900;
        }
    } else if (DoAllMouseButtons() & BUTTON_SQUARE) {
        if (val - Number < 0) {
            val += Number * 9;
        } else {
            val -= Number;
        }
    }
    ForceRedraw = TRUE;
    QuickSearchCriteria[WhichCriteria].MaxWage = val;
    return MENU_REDRAW;
}

/*
================
Func_10_ThouW

The digits of the wage: ten thousands
================
*/
static short Func_10_ThouW(HOTSPOT_ITEM *HS_Ptr)
{
    return WageUpDown(HS_Ptr, 10000);
}

/*
================
Func_1_ThouW

Thousands
================
*/
static short Func_1_ThouW(HOTSPOT_ITEM *HS_Ptr)
{
    return WageUpDown(HS_Ptr, 1000);
}

/*
================
Func_1_HundW

Hundreds
================
*/
static short Func_1_HundW(HOTSPOT_ITEM *HS_Ptr)
{
    return WageUpDown(HS_Ptr, 100);
}

/*
================
Func_MinAge10

Puts the lowest age up or down by ten years, between 16 and 40
================
*/
static short Func_MinAge10(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & BUTTON_CIRCLE) {
        QuickSearchCriteria[WhichCriteria].MinAge += 10;
        if (QuickSearchCriteria[WhichCriteria].MinAge >= 40) {
            QuickSearchCriteria[WhichCriteria].MinAge = 40;
        }
    } else if (MouseButtons & BUTTON_SQUARE) {
        QuickSearchCriteria[WhichCriteria].MinAge -= 10;
        if (QuickSearchCriteria[WhichCriteria].MinAge <= 16) {
            QuickSearchCriteria[WhichCriteria].MinAge = 16;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_MinAge1

Puts the lowest age up or down by a year, between 16 and 40
================
*/
static short Func_MinAge1(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & BUTTON_CIRCLE) {
        QuickSearchCriteria[WhichCriteria].MinAge += 1;
        if (QuickSearchCriteria[WhichCriteria].MinAge >= 40) {
            QuickSearchCriteria[WhichCriteria].MinAge = 40;
        }
    } else if (MouseButtons & BUTTON_SQUARE) {
        QuickSearchCriteria[WhichCriteria].MinAge -= 1;
        if (QuickSearchCriteria[WhichCriteria].MinAge <= 16) {
            QuickSearchCriteria[WhichCriteria].MinAge = 16;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_MaxAge10

Puts the highest age up or down by ten years, between 16 and 40
================
*/
static short Func_MaxAge10(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & BUTTON_CIRCLE) {
        QuickSearchCriteria[WhichCriteria].MaxAge += 10;
        if (QuickSearchCriteria[WhichCriteria].MaxAge >= 40) {
            QuickSearchCriteria[WhichCriteria].MaxAge = 40;
        }
    } else if (MouseButtons & BUTTON_SQUARE) {
        QuickSearchCriteria[WhichCriteria].MaxAge -= 10;
        if (QuickSearchCriteria[WhichCriteria].MaxAge <= 16) {
            QuickSearchCriteria[WhichCriteria].MaxAge = 16;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_MaxAge1

Puts the highest age up or down by a year, between 16 and 40
================
*/
static short Func_MaxAge1(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & BUTTON_CIRCLE) {
        QuickSearchCriteria[WhichCriteria].MaxAge += 1;
        if (QuickSearchCriteria[WhichCriteria].MaxAge >= 40) {
            QuickSearchCriteria[WhichCriteria].MaxAge = 40;
        }
    } else if (MouseButtons & BUTTON_SQUARE) {
        QuickSearchCriteria[WhichCriteria].MaxAge -= 1;
        if (QuickSearchCriteria[WhichCriteria].MaxAge <= 16) {
            QuickSearchCriteria[WhichCriteria].MaxAge = 16;
        }
    }
    return MENU_REDRAW;
}

/*
================
DisplayMinMaxAge

The digits of the lowest and the highest age
================
*/
static void DisplayMinMaxAge(short x, short y, short w, short h, short tabrow)
{
    DoNumber(129, 87, Var23[0], 6);
    DoNumber(151, 87, Var23[1], 6);
    DoNumber(187, 87, Var23[2], 6);
    DoNumber(209, 87, Var23[3], 6);
}

/*
================
SetMenuRows

As many lines as the list still has players, but no more than fit
================
*/
static void SetMenuRows(short x, short y, short w, short h, short tabrow)
{
    short i;

    for (i = 0; i < Count; i++) {
        if (MMN30TheList[i + Scroll] == -1) {
            break;
        }
    }

    if (i > MaxNumberOfRows) {
        SetMenuTableRows(MaxNumberOfRows);
    } else {
        SetMenuTableRows(i);
    }
}

/*
================
RedrawTheBars

After a change in a list that stays open: draws the menu anew, from its first page
================
*/
static void RedrawTheBars(short Startx, short Starty, short Width, short Height, short Tabrow)
{
    if (ForceRedraw == TRUE) {
        Scroll = 0;
        ForceReturnValue(MENU_REDRAW);
        ForceRedraw = FALSE;
    }
}

static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

static MENU_ITEM ScrollTable[] = {
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Div_Tab2[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, WhatDivsToView2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static DROP_MENU_ITEM WhatDivsToView2[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_WhatDivs_Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 896, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 98, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 423, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 540, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 541, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[4], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[5], Func_WhatDivsPopUpClick, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM Div_Tab3[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, WhatDivsToView3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static DROP_MENU_ITEM WhatDivsToView3[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_WhatDivs_Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 896, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 98, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 423, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 540, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 541, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[4], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[5], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[6], Func_WhatDivsPopUpClick, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM Div_Tab4[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, WhatDivsToView4, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static DROP_MENU_ITEM WhatDivsToView4[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_WhatDivs_Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 896, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 98, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 423, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 540, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 541, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[4], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[5], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[6], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[7], Func_WhatDivsPopUpClick, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM Div_Tab5[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, WhatDivsToView5, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

DROP_MENU_ITEM WhatDivsToView5[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_WhatDivs_Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 896, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 98, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 423, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 540, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 541, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[4], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[5], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[6], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[7], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[8], Func_WhatDivsPopUpClick, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM Div_Tab6[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, WhatDivsToView6, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

DROP_MENU_ITEM WhatDivsToView6[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_WhatDivs_Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 896, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 98, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 423, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 540, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 541, Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[4], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[5], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[6], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[7], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[8], Func_WhatDivsPopUpClick, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var1[9], Func_WhatDivsPopUpClick, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM SortList1[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, SortList1_Type_Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 859, Func_SortPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 61, Func_SortPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1868, Func_SortPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 2527, Func_SortPopUpClick, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PlTypeList[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_Type_Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 564, Func_TypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 565, Func_TypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 566, Func_TypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 567, Func_TypePopUpClick, NULL },
    { DDMI_DIVIDER, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 404, Func_TypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 406, Func_TypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 405, Func_TypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 407, Func_TypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 2623, Func_TypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 568, Func_TypePopUpClick, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM StatsAnPlTypeList[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, StatsAnPopUp_Type_Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 564, Func_StatsAnTypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 565, Func_StatsAnTypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 566, Func_StatsAnTypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 567, Func_StatsAnTypePopUpClick, NULL },
    { DDMI_DIVIDER, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 404, Func_StatsAnTypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 406, Func_StatsAnTypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 405, Func_StatsAnTypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 407, Func_StatsAnTypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 2623, Func_StatsAnTypePopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 568, Func_StatsAnTypePopUpClick, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM OptionsList[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_Options_Init },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[0], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[1], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[2], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[3], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[4], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[5], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[6], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[7], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[8], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[9], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[10], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[11], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[12], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[13], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[14], Func_OptionsPopUpClick, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[15], Func_OptionsPopUpClick, NULL },
    { DDMI_DIVIDER, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 401, Func_Reset, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM OptionsList2[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_Options_Init2 },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[0], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[1], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[2], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[3], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[4], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[5], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[6], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[7], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[8], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[9], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[10], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[11], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[12], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[13], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[14], Func_OptionsPopUpClick2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[15], Func_OptionsPopUpClick2, NULL },
    { DDMI_DIVIDER, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 401, Func_Reset, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM OptionsListStatsAnaly[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_Options_InitStatsAnaly },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[0], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[1], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[2], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[3], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[4], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[5], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[6], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[7], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[8], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[9], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[10], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[11], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[12], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[13], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[14], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[15], Func_OptionsPopUpClickStatsAnaly, NULL },
    { DDMI_DIVIDER, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 401, Func_Reset, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM OptionsListStatsAnaly2[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_Options_InitStatsAnaly2 },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[0], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[1], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[2], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[3], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[4], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[5], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[6], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[7], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[8], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[9], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[10], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[11], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[12], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[13], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[14], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_ITEM_CPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, SavedSearchCriteria.StoreName[15], Func_OptionsPopUpClickStatsAnaly2, NULL },
    { DDMI_DIVIDER, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 401, Func_Reset, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM Data1Pop[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_Data1Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 61, Func_Data1PopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 62, Func_Data1PopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 67, Func_Data1PopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 64, Func_Data1PopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1868, Func_Data1PopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1057, Func_Data1PopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 246, Func_Data1PopUpClick, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM Data2Pop[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_Data2Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 61, Func_Data2PopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 62, Func_Data2PopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 67, Func_Data2PopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 64, Func_Data2PopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1868, Func_Data2PopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1057, Func_Data2PopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 246, Func_Data2PopUpClick, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

/*
================
DrawStatsBar

The bar of an ability, as long as its lowest value or its priority in per cent
================
*/
static void DrawStatsBar(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0x1C0730);
    DoColour(4, 0);
    DoButton(x, y, w, h);

    x += 2;
    y += 2;
    if (ShowMinimumStats == TRUE) {
        w = (w - 4) * GetMinStatValue(tabrow, &QuickSearchCriteria[WhichCriteria]) / 100;
    } else {
        w = (w - 4) * GetPriStatValue(tabrow, &QuickSearchCriteria[WhichCriteria]) / 100;
    }
    h -= 4;

    if (ShowMinimumStats == FALSE) {
        DoShadedFill(x, y, w, h, 64, 64, 255, 128, 255, 128, 64, 64, 255, 128, 255, 128);
    } else {
        DoShadedFill(x, y, w, h, 64, 64, 255, 128, 255, 128, 64, 64, 255, 128, 255, 128);
    }
}

/*
================
DoStatColour

Sets the colour of the number that is drawn next, in column h and line tabrow: green over 90, light green over 75, white over 30, pink over 15, else
red
================
*/
static void DoStatColour(short x, short y, short w, short h, short tabrow)
{
    static short *stat_var_ptr[6];

    stat_var_ptr[0] = Var14;
    stat_var_ptr[1] = Var15;
    stat_var_ptr[2] = Var16;
    stat_var_ptr[3] = Var17;
    stat_var_ptr[4] = Var18;
    stat_var_ptr[5] = Var19;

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
DrawBackground_Special

The fields behind the lines of the list
================
*/
static void DrawBackground_Special(short x, short y, short w, short h, short tabrow)
{
    short i;

    DoColour(2, 0x7F3333);
    for (i = 0; i < AmountOfRows; i++) {
        y = i * 20 + 104;
        DoButton(188, y, 40, 20);
        DoButton(228, y, 162, 20);
        DoButton(392, y, 54, 20);
        DoButton(448, y, 54, 20);
    }

    for (i = 0; i < Count; i++) {
        if (MMN30TheList[i + Scroll] == -1) {
            break;
        }
    }
}

static MENU_ITEM PlayerStatsBottomButtons[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 126, 20 } }, (void *) 535, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, SortList1, NULL },
    { EXMTP_BUTTON_IMM, { { 191, 457, 126, 20 } }, (void *) 837, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, StatsAnPlTypeList, NULL },
    { EXMTP_BUTTON_IMM, { { 317, 457, 126, 20 } }, (void *) 1066, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, OptionsListStatsAnaly, NULL },
    { EXMTP_BUTTON_IMM, { { 443, 457, 126, 20 } }, (void *) 188, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, OptionsListStatsAnaly2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM PlayerSearchBottomButtons[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 126, 20 } }, (void *) 535, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, SortList1, NULL },
    { EXMTP_BUTTON_IMM, { { 191, 457, 126, 20 } }, (void *) 837, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PlTypeList, NULL },
    { EXMTP_BUTTON_IMM, { { 317, 457, 126, 20 } }, (void *) 1066, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, OptionsList, NULL },
    { EXMTP_BUTTON_IMM, { { 443, 457, 126, 20 } }, (void *) 188, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, OptionsList2, NULL },
    { M_TEXT_IMM, { { 140, 62, ALIGN_TOP, 0 } }, (void *) 494, NULL },
    { EXMTP_BUTTON_IMM, { { 119, 84, 20, 20 } }, (void *) -1, Func_MinAge10 },
    { EXMTP_BUTTON_IMM, { { 141, 84, 20, 20 } }, (void *) -1, Func_MinAge1 },
    { M_TEXT_IMM, { { 198, 62, ALIGN_TOP, 0 } }, (void *) 498, NULL },
    { EXMTP_BUTTON_IMM, { { 177, 84, 20, 20 } }, (void *) -1, Func_MaxAge10 },
    { EXMTP_BUTTON_IMM, { { 199, 84, 20, 20 } }, (void *) -1, Func_MaxAge1 },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DisplayMinMaxAge, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab2[] = {
    { M_SPECIAL, { { 516, 0, 102, 18 } }, DrawStatsBar, Func_MoveBar },
    { M_NUMBER_SPTR, { { 567, 0, ALIGN_TOP, 2 } }, Var10, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_SPTR, { { 518, 0, ALIGN_TOPLEFT, 2 } }, Var11, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 508, 7, ALIGN_LEFT, 0 } }, (void *) I_SearchArrowLeft, NULL },
    { M_ICON_IMM, { { 622, 7, ALIGN_LEFT, 0 } }, (void *) I_SearchArrowRight, NULL },
    { M_HOTSPOT, { { 508, 0, 7, 18 } }, (void *) -1, Func_StatDown },
    { M_HOTSPOT, { { 622, 0, 7, 18 } }, (void *) -1, Func_StatUp },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab1[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 476, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var9, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_SPECIAL, { { 0, 0, 162, 20 } }, DrawPlayerPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 162, 20 } }, (void *) -1, Func_Player_Stuff },
    { M_ICON_SPTR, { { 4, 2, ALIGN_CENTRE, 2 } }, Var3, NULL },
    { M_ICON_SPTR, { { 4, 2, ALIGN_CENTRE, 2 } }, Var4, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 172, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_TEXT_SPTR, { { 206, 2, ALIGN_TOPLEFT, 2 } }, Var6, NULL },
    { M_SPECIAL, { { 0, 0, 1, 0 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 206, 2, ALIGN_TOPLEFT, 2 } }, Var14, NULL },
    { M_SPECIAL, { { 0, 0, 1, 1 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 233, 2, ALIGN_TOPLEFT, 2 } }, Var15, NULL },
    { M_SPECIAL, { { 0, 0, 1, 2 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 260, 2, ALIGN_TOPLEFT, 2 } }, Var16, NULL },
    { M_SPECIAL, { { 0, 0, 1, 3 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 287, 2, ALIGN_TOPLEFT, 2 } }, Var17, NULL },
    { M_SPECIAL, { { 0, 0, 1, 4 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 314, 2, ALIGN_TOPLEFT, 2 } }, Var18, NULL },
    { M_SPECIAL, { { 0, 0, 1, 5 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 341, 2, ALIGN_TOPLEFT, 2 } }, Var19, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 0x2, NULL },
    { M_NUMBER_LPTR, { { 393, 2, ALIGN_TOP, 8 } }, LVar1, NULL },
    { M_NUMBER_LPTR, { { 449, 2, ALIGN_TOP, 8 } }, LVar2, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_NUMBER_SPTR, { { 393, 2, ALIGN_TOP, 2 } }, Var7, NULL },
    { M_NUMBER_SPTR, { { 449, 2, ALIGN_TOP, 2 } }, Var8, NULL },
    { M_TEXT_PTR_CPTR, { { 418, 2, ALIGN_TOPRIGHT, 4 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 474, 2, ALIGN_TOPRIGHT, 4 } }, PCVar2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static SPECIAL_ANIMATION AnimControl = { 1, 1, RedrawTheBars };

MENU_ITEM Menu_M_MN30[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN30, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 320, 21, ALIGN_CENTRE, 2 } }, &Var1[13], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_NUMBER_SPTR, { { 56, 84, ALIGN_TOPRIGHT, 0 } }, &Var1[2], NULL },
    { M_TEXT_SPTR, { { 60, 84, ALIGN_TOP, 0 } }, &Var1[14], NULL },
    { M_NUMBER_SPTR, { { 64, 84, ALIGN_TOPLEFT, 0 } }, &Var1[3], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { -1, -1, -1, -1 } }, DrawBackground_Special, NULL },
    { M_SPECIAL, { { -1, -1, -1, -1 } }, SetMenuRows, NULL },
    { M_TABLE, { { 26, 104, 0, 20 } }, Menu_Tab1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_SPTR, { { 232, 84, ALIGN_TOPLEFT, 0 } }, Var20, NULL },
    { M_TEXT_SPTR, { { 259, 84, ALIGN_TOPLEFT, 0 } }, &Var20[1], NULL },
    { M_TEXT_SPTR, { { 286, 84, ALIGN_TOPLEFT, 0 } }, &Var20[2], NULL },
    { M_TEXT_SPTR, { { 313, 84, ALIGN_TOPLEFT, 0 } }, &Var20[3], NULL },
    { M_TEXT_SPTR, { { 340, 84, ALIGN_TOPLEFT, 0 } }, &Var20[4], NULL },
    { M_TEXT_SPTR, { { 367, 84, ALIGN_TOPLEFT, 0 } }, &Var20[5], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_LPTR, { { 508, 84, 116, 20 } }, &Var1[12], Func_MinimumOrPriority },
    { M_TABLE, { { 0, 106, 18, 18 } }, Menu_Tab2, NULL },
    { M_ANIMATION, { { 0, 0, 0, 0 } }, &AnimControl, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { EXMTP_BUTTON_LPTR, { { 392, 84, 54, 20 } }, &Var1[10], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, Data1Pop, NULL },
    { EXMTP_BUTTON_LPTR, { { 448, 84, 54, 20 } }, &Var1[11], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, Data2Pop, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr3, NULL },
    { M_HOTSPOT_NUMBER_SPTR, { { 508, 106, 116, 18 } }, &Var1[12], Func_NoExit },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, GoodbyeFromM_MN30, Func_NoExit }
};
