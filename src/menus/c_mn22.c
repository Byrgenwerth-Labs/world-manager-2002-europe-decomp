// c_mn22.c -- the squad and its abilities

#include "common.h"

static short Func_Duties(HOTSPOT_ITEM *HS_Ptr);
static short Func_Performance(HOTSPOT_ITEM *HS_Ptr);
static short Func_Squad(HOTSPOT_ITEM *HS_Ptr);
static short Func_TypeOn(HOTSPOT_ITEM *HS_Ptr);
static short Func_Opposition(HOTSPOT_ITEM *HS_Ptr);
static short Func_ShortList(HOTSPOT_ITEM *HS_Ptr);
static short Func_PopUpInit(DROP_MENU_HEADER *DMHPtr);
static short Func_InitStatPopUp(DROP_MENU_HEADER *DMHPtr);
static short Func_StatPopUp(DROP_MENU_HEADER *DMHPtr);
static short Func_InitOptionPop(DROP_MENU_HEADER *DMHPtr);
static short Func_OptionPop(DROP_MENU_HEADER *DMHPtr);
static short Func_InitDataPopUp(DROP_MENU_HEADER *DMHPtr);
static short Func_DataPopUp(DROP_MENU_HEADER *DMHPtr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static void DoStatColour(short x, short y, short w, short h, short tabrow);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_PlayerOption(HOTSPOT_ITEM *HS_Ptr);

static short NewOrder[] = { 44, 45, 43, 42, 46, 41, 47, 58, 833, 48, 49, 52, 50, 51, 54, 55, 56, 57, -1 };
static short SortOrder[] = { 9, 10, 8, 7, 11, 6, 12, 23, 24, 13, 14, 17, 15, 16, 19, 20, 21, 22, 42 };
static short ShortNewOrder[] =
        { 478, 479, 477, 476, 480, 475, 481, 492, 1510, 482, 483, 486, 484, 485, 488, 489, 490, 491, -1 };
short DataOrder[] = { 62, 64, 255, 61, 537, 1057, 245, 246, 1092 };
short ShortDataOrder[] = { 1876, 683, 1331, 61, 97, 1797, 1582, 691, 1509 };
static short NeverBeenHereBefore = 1;
static short offset = 0;
static short ColumnPicked = -1;
static short Displayed = 0;
static short Option = -1;
static short OptionT = -1;
static short OptionO = -1;
static short OptionS = -1;
static short SelectedPlayer = -1;
bool OppositionTeam;
bool ShowShortList;
bool TypeOn;
static short Stats[8];
static short SortedSquad2[104];
static short squadsize;
static short sort;
static short SButtonCol[8];
static bool OwnTeam;
static bool Captain;
static bool FreeKick;
static bool Corner;
static bool Penalty;

static DROP_MENU_ITEM Func_Option[];
static DROP_MENU_ITEM PopUp_Data[];

/*
================
GiveMeDataValue

What the first column shows of a player, by the text over it: 62 matches, 64 goals, 255 form, 61 age, 537 performance and so on
================
*/
short GiveMeDataValue(short player)
{
    switch (DataOrder[Displayed]) {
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

    case 537:
        return PMW_GetPerformance(player);

    case 1057:
        if (PMW_GetPositionType(player) != PTYPE_KPR) {
            return PlayerInfo[player].FakeGoals;
        } else {
            return -32768;
        }

    case 245:
        return PMW_GetFitness(player);

    case 246:
        return PlayerInfo[player].FakeApps;

    case 247:
        return PMW_GetDisPoints(player);

    case 1092:
        return PMW_GetExperience(player);

    default:
        ExitPrintf("DisplaySort() SortByType Invaild Value");
        return -1;
    }
}

/*
================
GiveMeStat

What one of the other eight columns shows: an ability of the player, by its place in NewOrder[]
================
*/
short GiveMeStat(short stat, short player)
{
    switch (NewOrder[stat]) {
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

    default:
        return -32768;
    }
}

/*
================
Init_C_MN22

Sets up the squad with its abilities, 17 lines at a time: shirt, name, one column of data and eight of abilities, which can be chosen and sorted by. The
next opponents and the short list can be listed with it.
================
*/
void Init_C_MN22(void)
{
    short i;
    short injurytype;

    ViewSquad = PMW_FindHumanTeam();

    if (IsItNewMenu()) {
        Auto_SetUp_Menus(3);
        SelectedPlayer = -1;
        PMW_PickSpareShirts(ViewSquad, 5, 0);

        if (NeverBeenHereBefore == 1) {
            for (i = 0; i < 8; i++) {
                Stats[i] = i;
            }
            Stats[5] = 9;
            Stats[7] = 10;
            // BUG: there are only eight columns; this goes to SortedSquad2[0], which is filled anew below
            Stats[8] = 12;
            NeverBeenHereBefore = 0;

            OptionT = 0;
            OptionS = 0;
            OptionO = 0;

            OwnTeam = TRUE;
            OppositionTeam = FALSE;
            ShowShortList = FALSE;
            TypeOn = FALSE;
            Captain = FALSE;
            FreeKick = FALSE;
            Corner = FALSE;
            Penalty = FALSE;
            sort = SORT_NONE;
            // BUG: ColumnPicked is still -1
            SButtonCol[ColumnPicked] = 0;

            for (i = 0; i < 8; i++) {
                Var27[i] = 0;
            }
            NeverBeenHereBefore = 0;
        }

        OwnTeam = TRUE;

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown);
        EmployButton(BUTTON_TRIANGLE, Func_Back);
    }

    squadsize = 0;

    if (OwnTeam) {
        PMW_GetSquad(ViewSquad);
        i = 0;
        while (i < 33 && Squad[i] != -1) {
            SortedSquad2[squadsize] = Squad[i];

            squadsize++;
            i++;
        }
    }

    if (OptionO == 1) {
        short opposition = PMW_GetNextFixtureOppents(ViewSquad);

        if (opposition == -1) {
            OppositionTeam = FALSE;
        } else {
            PMW_GetSquad(opposition);
            i = 0;
            while (i < 33 && Squad[i] != -1) {
                SortedSquad2[squadsize] = Squad[i];

                squadsize++;
                i++;
            }
        }
    }

    if (OptionS == 1) {
        i = 0;
        while (i <= ACTIVE_PLAYERS) {
            if (ShortList_Verify(i) == TRUE) {
                SortedSquad2[squadsize] = i;
                squadsize++;
            }

            i++;
        }
    }

    if (OptionT == 1) {
        if (sort == SORT_NONE) {
            SetAllSortListPSX(SORT_POSITION, SORT_SHIRT, SORT_NUMBER, SORT_NONE);
        } else {
            SetAllSortListPSX(SORT_POSITION, sort, SORT_NUMBER, SORT_NONE);
        }
    } else {
        if (sort == SORT_NONE) {
            SetAllSortListPSX(SORT_SHIRT, SORT_NUMBER, SORT_NONE, SORT_NONE);
        } else {
            SetAllSortListPSX(sort, SORT_POSITION, SORT_SHIRT, SORT_NUMBER);
        }
    }
    qsort(SortedSquad2, squadsize, sizeof(short), SortProcedure);

    MenuTableRows = squadsize - offset;
    if (MenuTableRows > 17) {
        MenuTableRows = 17;
    }

    for (i = 0; i < MenuTableRows; i++) {
        Var20[i] = 0;
        if (Captain_PlayerNo == SortedSquad2[i + offset]) {
            Var20[i] = I_Captain;
        } else {
            Var20[i] = 0;
        }

        Var1[i] = SortedSquad2[i + offset];

        if (PMW_GetOnLoan(SortedSquad2[i + offset]) && PMW_GetClub(SortedSquad2[i + offset]) != ViewSquad) {
            Var5[i] = -32768;
        } else {
            Var5[i] = GetTacticPosText(PMW_GetShirtNo(SortedSquad2[i + offset]) - 1, ViewSquad);
        }

        Var4[i] = PMW_GetMenuPlayerTextColour(SortedSquad2[i + offset]);

        if (PMW_GetInjuryFlag(SortedSquad2[i + offset])) {
            injurytype = PMW_InjuryType(SortedSquad2[i + offset]);

            if (injurytype <= 0) {
                Var4[i] = FCOL_Green;
            } else if (injurytype < 8) {
                Var4[i] = FCOL_Green;
            } else {
                Var4[i] = FCOL_Green;
            }
        } else if (PMW_IsHeSuspended(SortedSquad2[i + offset])) {
            Var4[i] = FCOL_Red;
        } else if (PMW_GetIntDuty(SortedSquad2[i + offset])) {
            Var4[i] = FCOL_Green;
        }

        if (PMW_GetNationality(SortedSquad2[i + offset]) != PMW_GetNationBase()) {
            Var4[i] = FCOL_Cyan;
        }

        if (PMW_GetOnLoan(SortedSquad2[i + offset]) || PMW_GetShirtNo(SortedSquad2[i + offset]) == 0) {
            Var6[i] = -32768;
        } else {
            Var6[i] = PMW_GetShirtNo(SortedSquad2[i + offset]);
        }

        Var8[i] = GiveMeStat(Stats[0], SortedSquad2[i + offset]);
        Var9[i] = GiveMeStat(Stats[1], SortedSquad2[i + offset]);
        Var10[i] = GiveMeStat(Stats[2], SortedSquad2[i + offset]);
        Var11[i] = GiveMeStat(Stats[3], SortedSquad2[i + offset]);
        Var12[i] = GiveMeStat(Stats[4], SortedSquad2[i + offset]);
        Var13[i] = GiveMeStat(Stats[5], SortedSquad2[i + offset]);
        Var14[i] = GiveMeStat(Stats[6], SortedSquad2[i + offset]);
        Var15[i] = GiveMeStat(Stats[7], SortedSquad2[i + offset]);

        Var17[i] = GiveMeDataValue(SortedSquad2[i + offset]);
    }

    if (MenuTableRows < 17) {
        for (i = MenuTableRows; i < 17; i++) {
            Var1[i] = -1;
            Var2[i] = Var3[i] = Var18[i] = Var19[i] = 0;
            Var6[i] = Var8[i] = Var9[i] = Var10[i] = Var11[i] = Var12[i] = Var13[i] = Var14[i] = Var15[i] = Var17[i] = -32768;
        }
    }

    for (i = 0; i < 8; i++) {
        Var7[i] = ShortNewOrder[Stats[i]];
        Var21[i] = NewOrder[Stats[i]];
        Var27[i] = SButtonCol[i];
    }

    Var7[31] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));
    Var3[1] = ShortDataOrder[Displayed];
    Var3[2] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));

    if (SelectedPlayer != -1) {
        Var3[0] = FCOL_Yellow;
    } else {
        Var3[0] = FCOL_spare1;
    }
}

/*
================
Func_InitStatPopUp

Marks in the menu over a column what it shows, and whether the list is sorted by it
================
*/
static short Func_InitStatPopUp(DROP_MENU_HEADER *DMHPtr)
{
    short j;
    DROP_MENU_ITEM *menu_ptr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;

    ColumnPicked = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->HS_TabRowNum;

    j = 0;
    do {
        if (menu_ptr[j].Type == DDMI_ITEM_IMM || menu_ptr[j].Type == DDMI_ITEM_LPTR) {
            menu_ptr[j].Status = DDMI_ACTIVE;
        }
        j++;
    } while (menu_ptr[j].Type != DDMI_END);

    for (j = 0; j < 8; j++) {
        SButtonCol[j] = FCOL_White;
    }
    SButtonCol[ColumnPicked] = FCOL_Yellow;

    if (SortOrder[Stats[ColumnPicked]] == sort) {
        menu_ptr[1].Status |= DDMI_TICKED;
    }
    if (NewOrder[Stats[ColumnPicked]] != -1) {
        menu_ptr[Stats[ColumnPicked] + 2].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

/*
================
Func_StatPopUp

The first line of the menu over a column sorts the list by it or no longer, the others choose what it shows
================
*/
static short Func_StatPopUp(DROP_MENU_HEADER *DMHPtr)
{
    if (DMHPtr->ItemID == 0) {
        if (sort == SORT_NONE || sort != SortOrder[Stats[ColumnPicked]]) {
            SButtonCol[ColumnPicked] = FCOL_Yellow;
            sort = SortOrder[Stats[ColumnPicked]];
        } else {
            sort = SORT_NONE;
            SButtonCol[ColumnPicked] = FCOL_White;
        }
    } else {
        Stats[ColumnPicked] = DMHPtr->ItemID - 1;
        sort = SORT_NONE;
        SButtonCol[ColumnPicked] = FCOL_White;
    }
    return MENU_DDM_REDRAW;
}

/*
================
Func_InitOptionPop

Marks what holds in Func_Option[]: sorted by position, with the next opponents, with the short list
================
*/
static short Func_InitOptionPop(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *menu_ptr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    short i = 0;    // our name

    do {
        if (menu_ptr[i].Type == DDMI_ITEM_IMM || menu_ptr[i].Type == DDMI_ITEM_LPTR) {
            menu_ptr[i].Status = DDMI_ACTIVE;
        }
        i++;
    } while (menu_ptr[i].Type != DDMI_END);

    if (OptionT != 1) {
        menu_ptr[1].Status = DDMI_ACTIVE;
    } else {
        menu_ptr[1].Status |= DDMI_TICKED;
    }
    if (OptionO != 1) {
        menu_ptr[2].Status = DDMI_ACTIVE;
    } else {
        menu_ptr[2].Status |= DDMI_TICKED;
    }
    if (OptionS != 1) {
        menu_ptr[3].Status = DDMI_ACTIVE;
    } else {
        menu_ptr[3].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

/*
================
Func_OptionPop

Switches one of the three on or off
================
*/
static short Func_OptionPop(DROP_MENU_HEADER *DMHPtr)
{
    Option = DMHPtr->ItemID;

    switch (DMHPtr->ItemID) {
    case 0:
        if (OptionT != 1) {
            OptionT = 1;
        } else {
            OptionT = 0;
        }
        break;

    case 1:
        if (OptionO != 1) {
            OptionO = 1;
            offset = 0;
        } else {
            OptionO = 0;
            offset = 0;
        }
        break;

    case 2:
        if (OptionS != 1) {
            OptionS = 1;
            offset = 0;
        } else {
            OptionS = 0;
            offset = 0;
        }
        break;
    }
    return MENU_DDM_REDRAW;
}

/*
================
Func_InitDataPopUp

Marks what the first column shows in PopUp_Data[]
================
*/
static short Func_InitDataPopUp(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *menu_ptr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    short i = 0;    // our name

    do {
        if (menu_ptr[i].Type == DDMI_ITEM_IMM || menu_ptr[i].Type == DDMI_ITEM_LPTR) {
            menu_ptr[i].Status = DDMI_ACTIVE;
        }
        i++;
    } while (menu_ptr[i].Type != DDMI_END);

    menu_ptr[Displayed + 1].Status |= DDMI_TICKED;
    return MENU_DDM_STAY;
}

/*
================
Func_DataPopUp

Chooses what the first column shows
================
*/
static short Func_DataPopUp(DROP_MENU_HEADER *DMHPtr)
{
    Displayed = DMHPtr->ItemID;
    return MENU_DDM_REDRAW;
}

/*
================
Func_ScrollUp
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (offset == 0) {
        return MENU_NOEXIT;
    }

    offset--;
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (offset + 17 >= squadsize) {
        return MENU_NOEXIT;
    }

    offset++;
    return MENU_REDRAW;
}

/*
================
DoStatColour

Sets the colour of the number that is drawn next, in column h and line tabrow: green over 90, light green over 75, white over 30, pink over 15, else red
================
*/
static void DoStatColour(short x, short y, short w, short h, short tabrow)
{
    static short *stat_var_ptr[8];

    stat_var_ptr[0] = Var8;
    stat_var_ptr[1] = Var9;
    stat_var_ptr[2] = Var10;
    stat_var_ptr[3] = Var11;
    stat_var_ptr[4] = Var12;
    stat_var_ptr[5] = Var13;
    stat_var_ptr[6] = Var14;
    stat_var_ptr[7] = Var15;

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
Func_Duties
================
*/
static short Func_Duties(HOTSPOT_ITEM *HS_Ptr)
{
    MenuCameFrom = MenuOption;
    MenuOption = MENU_G_MN0;
    return MENU_EXIT;
}

/*
================
Func_Performance

Shows how the picked player has played
================
*/
static short Func_Performance(HOTSPOT_ITEM *HS_Ptr)
{
    if (SelectedPlayer != -1) {
        ViewPlayer = SelectedPlayer;

        PlayerMenu_CameFrom = MenuOption;
        MenuCameFrom = MenuOption;
        MenuOption = MENU_S_MN18;
        return MENU_EXIT;
    }

    return MENU_NOEXIT;
}

/*
================
Func_Squad
================
*/
static short Func_Squad(HOTSPOT_ITEM *HS_Ptr)
{
    MenuCameFrom = MenuOption;
    MenuOption = 2;
    return MENU_EXIT;
}

/*
================
Func_Back

Back to the squad for who came from there, otherwise to the main menu
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    if (MenuCameFrom == 2) {
        MenuOption = 2;
    } else {
        MenuOption = MENU_A_MN1;
    }

    MenuCameFrom = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_TypeOn
================
*/
static short Func_TypeOn(HOTSPOT_ITEM *HS_Ptr)
{
    TypeOn ^= TRUE;
    offset = 0;
    return MENU_REDRAW;
}

/*
================
Func_Opposition
================
*/
static short Func_Opposition(HOTSPOT_ITEM *HS_Ptr)
{
    OppositionTeam ^= TRUE;
    offset = 0;
    ShowShortList = FALSE;
    return MENU_REDRAW;
}

/*
================
Func_ShortList
================
*/
static short Func_ShortList(HOTSPOT_ITEM *HS_Ptr)
{
    ShowShortList ^= TRUE;
    offset = 0;
    OppositionTeam = FALSE;
    return MENU_REDRAW;
}

/*
================
Func_PopUpInit

Switches TypeOn and OppositionTeam and marks them. No menu of the screen calls it any more.
================
*/
static short Func_PopUpInit(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    short i = 0;    // our name

    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM) {
            MenuPtr[i].Status &= ~DDMI_TICKED;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    TypeOn ^= TRUE;
    if (TypeOn) {
        MenuPtr[1].Status |= DDMI_TICKED;
    }
    OppositionTeam ^= TRUE;
    if (OppositionTeam) {
        MenuPtr[2].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

/*
================
Func_PlayerOption

A line was pressed. The cross picks a player of the own team, or lets him change shirts with the one that was picked before. The circle makes him captain
or taker of set pieces when that was asked for, and otherwise shows him.
================
*/
static short Func_PlayerOption(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & BUTTON_CROSS) {
        if (SortedSquad2[HS_Ptr->HS_TabRowNum + offset] != -1 && PMW_GetClub(SortedSquad2[HS_Ptr->HS_TabRowNum + offset]) == ViewSquad) {
            if (SelectedPlayer == -1) {
                SelectedPlayer = SortedSquad2[HS_Ptr->HS_TabRowNum + offset];
                return MENU_REDRAW;
            } else {
                short shirt1;    // our name
                short shirt2;    // our name

                shirt1 = PMW_GetShirtNo(SelectedPlayer);
                shirt2 = PMW_GetShirtNo(SortedSquad2[HS_Ptr->HS_TabRowNum + offset]);
                PMW_SetShirtNo(SelectedPlayer, shirt2);
                PMW_SetShirtNo(SortedSquad2[HS_Ptr->HS_TabRowNum + offset], shirt1);

                SelectedPlayer = -1;
            }
        } else {
            return MENU_NOEXIT;
        }
    } else if (MouseButtons & BUTTON_CIRCLE) {
        short ret = 0;

        if (SortedSquad2[HS_Ptr->HS_TabRowNum + offset] != -1) {
            if (PMW_GetClub(SortedSquad2[HS_Ptr->HS_TabRowNum + offset]) == ViewSquad) {
                if (FreeKick) {
                    FreeKick_PlayerNo = SortedSquad2[HS_Ptr->HS_TabRowNum + offset];
                    FreeKick = FALSE;
                    ret++;
                }
                if (Corner) {
                    Corner_PlayerNo = SortedSquad2[HS_Ptr->HS_TabRowNum + offset];
                    Corner = FALSE;
                    ret++;
                }
                if (Penalty) {
                    Penalty_PlayerNo = SortedSquad2[HS_Ptr->HS_TabRowNum + offset];
                    Penalty = FALSE;
                    ret++;
                }
                if (Captain) {
                    Captain_PlayerNo = SortedSquad2[HS_Ptr->HS_TabRowNum + offset];
                    PMW_ClearCaptains(ViewSquad);
                    PMW_SetCaptain(Captain_PlayerNo, 1);
                    Captain = FALSE;
                    ret++;
                }
                if (ret != 0) {
                    return MENU_REDRAW;
                }
            }

            ViewPlayer = SortedSquad2[HS_Ptr->HS_TabRowNum + offset];
            PlayerMenu_CameFrom = MenuOption;
            MenuOption = MENU_M_MN4;
            return MENU_EXIT;
        }
    }

    return MENU_REDRAW;
}

static DROP_MENU_ITEM Func_Option[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitOptionPop },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 439, Func_OptionPop, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1069, Func_OptionPop, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PopUp_ColumnStat[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStatPopUp },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 535, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) NewOrder, Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[1], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[2], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[3], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[4], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[5], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[6], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[7], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[8], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[9], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[10], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[11], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[12], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[13], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[14], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[15], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[16], Func_StatPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &NewOrder[17], Func_StatPopUp, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PopUp_Data[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitDataPopUp },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) DataOrder, Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrder[1], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrder[2], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrder[3], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrder[4], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrder[5], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrder[6], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrder[7], Func_DataPopUp, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &DataOrder[8], Func_DataPopUp, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM StatButtons[] = {
    { M_HOTSPOT_NUMBER_SPTR, { { 0, 0, 38, 20 } }, Var21, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_ColumnStat, NULL },
    { EXMTP_BUTTON_IMM, { { 0, 0, 38, 20 } }, (void *) -1, Func_NoExit },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var27, NULL },
    { M_TEXT_SPTR, { { 19, 10, ALIGN_CENTRE, 2 } }, Var7, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Table1[] = {
    { M_SPECIAL, { { 36, 0, 192, 20 } }, TableShadedBarSpecial, NULL },
    { M_SPECIAL, { { 234, 0, 342, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var4, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_BUTTON_IMM, { { -2, 0, 36, 20 } }, (void *) -1, Func_PlayerOption },
    { M_NUMBER_SPTR, { { 16, 10, ALIGN_CENTRE, 2 } }, Var6, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var1, NULL },
    { M_SPECIAL, { { 36, 1, 162, 20 } }, DrawPlayerPanel_Special, NULL },
    { M_HOTSPOT, { { 36, 1, 162, 20 } }, (void *) -1, Func_PlayerOption },
    { M_ICON_SPTR, { { 196, 3, ALIGN_TOPRIGHT, 2 } }, Var20, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 198, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_SPECIAL, { { 0, 0, 1, 0 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 291, 10, ALIGN_CENTRE, 2 } }, Var8, NULL },
    { M_SPECIAL, { { 0, 0, 1, 1 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 329, 10, ALIGN_CENTRE, 2 } }, Var9, NULL },
    { M_SPECIAL, { { 0, 0, 1, 2 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 367, 10, ALIGN_CENTRE, 2 } }, Var10, NULL },
    { M_SPECIAL, { { 0, 0, 1, 3 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 405, 10, ALIGN_CENTRE, 2 } }, Var11, NULL },
    { M_SPECIAL, { { 0, 0, 1, 4 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 443, 10, ALIGN_CENTRE, 2 } }, Var12, NULL },
    { M_SPECIAL, { { 0, 0, 1, 5 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 481, 10, ALIGN_CENTRE, 2 } }, Var13, NULL },
    { M_SPECIAL, { { 0, 0, 1, 6 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 519, 10, ALIGN_CENTRE, 2 } }, Var14, NULL },
    { M_SPECIAL, { { 0, 0, 1, 7 } }, DoStatColour, NULL },
    { M_NUMBER_SPTR, { { 557, 10, ALIGN_CENTRE, 2 } }, Var15, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 253, 10, ALIGN_CENTRE, 2 } }, Var17, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_C_MN22[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_C_MN22, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 167, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { EXMTP_BUTTON_LPTR, { { 266, 68, 38, 20 } }, &Var3[1], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_Data, NULL },
    { M_TABLE, { { 34, 90, 0, 20 } }, Table1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_HTABLE, { { 304, 68, 8, 38 } }, StatButtons, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 447, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, Func_Option, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 70, 90, 192, 340 } }, Draw_OutlineSpecial, NULL },
    { M_SPECIAL, { { 266, 90, 342, 340 } }, Draw_OutlineSpecial, NULL },
    { M_SPECIAL, { { 266, 90, 38, 340 } }, Draw_OutlineSpecial, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
