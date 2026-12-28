// m_mn7.c -- the squad: the list of the players with a last column that can be chosen and sorted by

#include "common.h"

static short Func_Captain(HOTSPOT_ITEM *HS_Ptr);
static short Func_Player_Shirt(HOTSPOT_ITEM *HS_Ptr, short Offset);
static short Func_Player_Shirt2(HOTSPOT_ITEM *HS_Ptr, short Offset);
static short Func_Assign(HOTSPOT_ITEM *HS_Ptr);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_SORT_TYPE_ON_OFF(HOTSPOT_ITEM *HS_Ptr);
static short Func_SORT_SORT(HOTSPOT_ITEM *HS_Ptr);
static short Func_SORT(DROP_MENU_HEADER *DMHPtr);
static short Func_Player_Stuff(HOTSPOT_ITEM *HS_Ptr, short Offset);
static short Func_Player_Stuff2(HOTSPOT_ITEM *HS_Ptr, short Offset);
static short Func_PlayerSearch(HOTSPOT_ITEM *HS_Ptr);
static short Func_StatsAnalysis(HOTSPOT_ITEM *HS_Ptr);
static short Func_Stats(HOTSPOT_ITEM *HS_Ptr);
static void DrawBackground_Special(short x, short y, short w, short h, short tabrow);
static short Func_PopUpInit(DROP_MENU_HEADER *DMHPtr);
static void SausageSquadUpTheBlueEnd1(short x, short y, short w, short h, short tabrow);
static void SausageSquadUpTheBlueEnd2(short x, short y, short w, short h, short tabrow);

static DROP_MENU_ITEM SortListBar[];
static DROP_MENU_ITEM SortListBar2[];
static DROP_MENU_ITEM StatsOption[];

static short SortOrder[] = { 30, 31, 29, 39, 34, 40, 36, 2, 41, 42 };
static short SortOrder2[] = { 30, 31, 29, 39, 34, 40, 36, 2, 41, 42 };
static short SortBy = 2;

static MENU_ITEM Shit[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) 720, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, StatsOption, NULL },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) -1, Func_NoExit },
    { M_TEXT_PTR_CPTR, { { 444, 467, ALIGN_CENTRE, 4 } }, PCVar1, NULL },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, SortListBar, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM Shit2[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 169, 20 } }, (void *) 252, Func_PlayerSearch },
    { EXMTP_BUTTON_IMM, { { 234, 457, 169, 20 } }, (void *) 720, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, StatsOption, NULL },
    { EXMTP_BUTTON_IMM, { { 403, 457, 169, 20 } }, (void *) -1, Func_NoExit },
    { M_TEXT_PTR_CPTR, { { 487, 467, ALIGN_CENTRE, 4 } }, PCVar1, NULL },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, SortListBar, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };
bool typeflag;
static short DisplayOrder[32];
static short CurrentPlayer;
static bool sorton;
static short BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety;

static MENU_ITEM Menu_MMN7Tab1[];
static MENU_ITEM Menu_MMN7Tab2[];
static MENU_ITEM DoctorOrangutangAndHisFlashingHat[];
static MENU_ITEM DoctorHatAndHisFlashingOrangutang[];

/*
================
SortPlayers

Sorts the squad by SortBy, or by the shirts when sorton is off, and with typeflag by the position first
================
*/
void SortPlayers(void)
{
    if (sorton) {
        if (typeflag) {
            SetAllSortListPSX(SORT_POSITION, SortBy, SORT_NUMBER, SORT_NONE);
        } else {
            SetAllSortListPSX(SortBy, SORT_NUMBER, SORT_NONE, SORT_NONE);
        }
    } else {
        if (typeflag) {
            SetAllSortListPSX(SORT_POSITION, SORT_SHIRT, SORT_NUMBER, SORT_NONE);
        } else {
            SetAllSortListPSX(SORT_SHIRT, SORT_NUMBER, SORT_NONE, SORT_NONE);
        }
    }
    InitSortProcedure();
    qsort(DisplayOrder, SquadCount, sizeof(short), SortProcedure);
}

/*
================
DisplaySort

What the last column shows of each player: the thing that the squad is sorted by, as a number or as a text. Var10[0] is its name.
================
*/
void DisplaySort(void)
{
    short i;

    for (i = 0; i < 32; i++) {
        Var21[i] = -1;
        Var20[i] = -32768;
        Var22[i] = 0;
    }

    switch (SortBy) {
    case SORT_APPERANCE:
        Var10[0] = 62;
        break;

    case SORT_GOALS:
        Var10[0] = 64;
        break;

    case 39:
        Var10[0] = 1057;
        break;

    case SORT_AGE:
        Var10[0] = 61;
        break;

    case SORT_SHIRT:
        Var10[0] = 242;
        break;

    case SORT_AVGPERFORM:
        Var10[0] = 537;
        break;

    case SORT_FAT:
        Var10[0] = 245;
        break;

    case 40:
        Var10[0] = 246;
        break;

    case SORT_EXPERIENCE:
        Var10[0] = 198;
        break;

    case 41:
        Var10[0] = 255;
        break;

    default:
        printf("M_MN7 - what am I sorting by - Cos I dont know\n");
        break;
    }

    for (i = 0; i < SquadCount; i++) {
        switch (SortBy) {
        case SORT_APPERANCE:
            Var20[i] = PMW_GetApps(DisplayOrder[i]);
            break;

        case SORT_GOALS:
            if (PMW_GetPositionType(DisplayOrder[i]) != 0) {
                Var20[i] = PMW_GetGoals(DisplayOrder[i]);
            }
            break;

        case 39:
            if (PMW_GetPositionType(DisplayOrder[i]) != 0) {
                Var20[i] = PlayerInfo[DisplayOrder[i]].FakeGoals;
            }
            break;

        case SORT_CONTRACT:
            if (PMW_GetPManager(DisplayOrder[i])) {
                Var21[i] = 1998;
            } else {
                Var20[i] = PMW_GetContract(DisplayOrder[i]);
            }
            break;

        case SORT_AGE:
            Var20[i] = PMW_GetAge(DisplayOrder[i]);
            break;

        case SORT_SHIRT:
            if (PMW_GetTxList(DisplayOrder[i]) == 1) {
                Var21[i] = 40;
            } else if (PMW_GetTxReq(DisplayOrder[i]) == 1) {
                Var21[i] = 1171;
            } else if (PMW_GetLoanList(DisplayOrder[i]) == 1) {
                Var21[i] = 39;
            } else if (PMW_GetContract(DisplayOrder[i]) < 12) {
                Var21[i] = 718;
            } else {
                Var21[i] = -1;
            }
            break;

        case SORT_AVGPERFORM:
            Var20[i] = PMW_GetPerformance(DisplayOrder[i]);
            if (Var20[i] == 0) {
                Var20[i] = -32768;
                Var21[i] = 125;
            }
            break;

        case SORT_FAT:
            Var20[i] = PMW_GetFitness(DisplayOrder[i]);
            break;

        case 40:
            Var20[i] = PlayerInfo[DisplayOrder[i]].FakeApps;
            break;

        case SORT_EXPERIENCE:
            Var20[i] = PMW_GetDisPoints(DisplayOrder[i]);
            break;

        case 41:
            Var20[i] = PMW_GetPlayerForm(DisplayOrder[i]);
            break;

        default:
            ExitPrintf("DisplaySort() SortByType Invaild Value");
            break;
        }
    }
}

/*
================
Init_M_MN7

The squad, in two columns of 16. The last number of each player is what the list is sorted by.
================
*/
void Init_M_MN7(void)
{
    static char textstr[50];
    short i;
    short injurytype;
    short comp;    // our name

    if (IsItNewMenu()) {
        Auto_SetUp_Menus(3);
        CurrentPlayer = -1;
        PMW_GetSquad(ViewSquad);
        PMW_PickSpareShirts(ViewSquad, 5, 0);
        sorton = FALSE;

        if (ViewSquad != PMW_FindHumanTeam() || !PlayedAnyGames) {
            Var15[0] = FCOL_Black;
        } else {
            Var15[0] = FCOL_White;
        }
        for (i = 0; i < 32; i++) {
            DisplayOrder[i] = Squad[i];
        }
        BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety = FALSE;

        EmployButton(BUTTON_TRIANGLE, Func_Back);
    }

    if (SquadCount < 32) {
        comp = PMW_GetNextFixtureComp(PMW_GetNationBase());
        if (comp >= FIXTURE_TRAINING && comp <= FIXTURE_WORLDCUP_FINAL) {
            if (PMW_GetLastFixtureComp(PMW_GetNationBase()) == FIXTURE_PICK_SQUAD ||
                    PMW_GetLastFixtureComp(PMW_GetNationBase()) == FIXTURE_PICK_FINALS_SQUAD) {
                TablePtr2 = Shit2;
            } else {
                TablePtr2 = Shit;
            }
        } else {
            TablePtr2 = Shit2;
        }
    } else {
        TablePtr2 = Shit;
    }

    PMW_FindManager(ViewSquad);
    Var2[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));
    PCVar1[1] = PMW_GetManagerName();
    SortPlayers();
    DisplaySort();

    printf("\n-----------\n");
    for (i = 0; i < 32; i++) {
        if (DisplayOrder[i] < 0) {
            Var1[i] = -1;
            Var3[i] = -32768;
            Var5[i] = -1;
            Var6[i] = FCOL_White;
            Var12[i] = 0;
            Var4[i] = -1;
            Var13[i] = 0;
            Var22[i] = 0;
        } else {
            Var1[i] = DisplayOrder[i];
            printf("%d. %d %d \n", i, DisplayOrder[i], DisplayOrder[i]);

            Var4[i] = -32768;
            if (PMW_GetShirtNo(DisplayOrder[i])) {
                Var3[i] = PMW_GetShirtNo(DisplayOrder[i]);
            } else {
                Var3[i] = -32768;
            }
            Var12[i] = GetShirtIcon(DisplayOrder[i]);
            Var16[i] = -1;
            Var13[i] = GetIconForPlayer(DisplayOrder[i]);

            if (Captain_PlayerNo == DisplayOrder[i]) {
                Var22[i] = I_Captain;
            } else {
                Var22[i] = 0;
            }

            Var6[i] = FCOL_White;
            if (PMW_GetInjuryFlag(DisplayOrder[i])) {
                injurytype = PMW_InjuryType(DisplayOrder[i]);
                if (injurytype <= 0) {
                    Var6[i] = FCOL_Green;
                } else if (injurytype < 8) {
                    Var6[i] = FCOL_Green;
                } else {
                    Var6[i] = FCOL_Green;
                }
            } else if (PMW_IsHeSuspended(DisplayOrder[i])) {
                Var6[i] = FCOL_Red;
            } else if (PMW_GetIntDuty(DisplayOrder[i])) {
                Var6[i] = FCOL_Magenta;
            } else if (PMW_GetOnLoan(DisplayOrder[i]) == 1) {
                Var6[i] = FCOL_Cyan;
            } else if (!PMW_IsPlayerMatchFit(DisplayOrder[i])) {
                Var6[i] = FCOL_Green;
            }

            if (DisplayOrder[i] >= ACTIVE_PLAYERS) {
                Var6[i] = FCOL_spare2;
            }
            if (CurrentPlayer == DisplayOrder[i]) {
                Var6[i] = FCOL_Yellow;
            }
        }
    }

    sprintf(textstr, "%s %s", GetTextAddr(747), GetTextAddr(Var10[0]));
    PCVar1[0] = textstr;

    for (i = 0; i < 16 && DisplayOrder[i] >= 0; i++) {
    }

    if (BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety) {
        Var2[2] = FCOL_Highlight;
    } else {
        Var2[2] = FCOL_White;
    }

    printf("---------------------------\n");
    printf("ViewSquad=%d\n", ViewSquad);
    printf("GetRealLeagueDiv=%d\n", GetRealLeagueDiv(ViewSquad));
    printf("PMW_GetNation=%d\n", PMW_GetNation(ViewSquad));
    printf("---------------------------\n");
}

/*
================
Func_Back

Back to the appointments when the squad was looked at from there, otherwise to the menu of the club
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    if (GoneFromAppointments == 1) {
        MenuOption = MENU_M_MN25;
        GoneFromAppointments = 0;
        return MENU_EXIT;
    }
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_Captain

Starts or ends the choice of a captain
================
*/
static short Func_Captain(HOTSPOT_ITEM *HS_Ptr)
{
    BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety = !BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety;
    return MENU_REDRAW;
}

/*
================
Func_SORT_TYPE_ON_OFF

Sorts by the position first, or no longer
================
*/
static short Func_SORT_TYPE_ON_OFF(HOTSPOT_ITEM *HS_Ptr)
{
    typeflag ^= 1;
    return MENU_REDRAW;
}

/*
================
Func_SORT_SORT

Sorts by the last column, or by the shirts again
================
*/
static short Func_SORT_SORT(HOTSPOT_ITEM *HS_Ptr)
{
    sorton ^= 1;
    return MENU_REDRAW;
}

/*
================
Func_SORT

Sorts by the line that was picked
================
*/
static short Func_SORT(DROP_MENU_HEADER *DMHPtr)
{
    if (PMW_GetClubControl(ViewSquad) <= 0) {
        SortBy = SortOrder2[DMHPtr->ItemID - 2];
    } else {
        SortBy = SortOrder[DMHPtr->ItemID - 2];
    }
    return MENU_DDM_REDRAW;
}

/*
================
Func_Player_Shirt

Makes the player on this line the captain when one is being chosen, if he is in the team. Otherwise the first player picked and the second one
exchange their shirts.
================
*/
static short Func_Player_Shirt(HOTSPOT_ITEM *HS_Ptr, short Offset)
{
    short shirt1;
    short shirt2;    // our name

    if (PMW_GetClubControl(ViewSquad) <= 0) {
        return MENU_REDRAW;
    }
    if (PMW_GetOnLoan(DisplayOrder[HS_Ptr->HS_TabRowNum]) == 1 && PMW_GetClub(DisplayOrder[HS_Ptr->HS_TabRowNum]) != ViewSquad) {
        DoMessageBox(GetTextAddr(1130), 0);
        return MENU_REDRAW;
    }

    if (BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety) {
        if ((shirt1 = PMW_GetShirtNo(DisplayOrder[HS_Ptr->HS_TabRowNum])) > 0 && shirt1 < 12) {
            Captain_PlayerNo = DisplayOrder[HS_Ptr->HS_TabRowNum];
            PMW_ClearCaptains(ViewSquad);
            PMW_SetCaptain(Captain_PlayerNo, 1);
            BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety = FALSE;
        } else {
            return MENU_NOEXIT;
        }
    } else {
        if (CurrentPlayer == -1) {
            CurrentPlayer = DisplayOrder[HS_Ptr->HS_TabRowNum];
        } else {
            shirt1 = PMW_GetShirtNo(CurrentPlayer);
            shirt2 = PMW_GetShirtNo(DisplayOrder[HS_Ptr->HS_TabRowNum]);
            PMW_SetShirtNo(CurrentPlayer, shirt2);
            PMW_SetShirtNo(DisplayOrder[HS_Ptr->HS_TabRowNum], shirt1);
            CurrentPlayer = -1;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_Player_Shirt2

The same as Func_Player_Shirt() for the right column
================
*/
static short Func_Player_Shirt2(HOTSPOT_ITEM *HS_Ptr, short Offset)
{
    short shirt1;
    short shirt2;    // our name

    if (PMW_GetClubControl(ViewSquad) <= 0) {
        return MENU_REDRAW;
    }
    if (PMW_GetOnLoan(DisplayOrder[HS_Ptr->HS_TabRowNum + 16]) == 1 && PMW_GetClub(DisplayOrder[HS_Ptr->HS_TabRowNum + 16]) != ViewSquad) {
        DoMessageBox(GetTextAddr(1130), 0);
        return MENU_REDRAW;
    }

    if (BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety) {
        if ((shirt1 = PMW_GetShirtNo(DisplayOrder[HS_Ptr->HS_TabRowNum + 16])) > 0 && shirt1 < 12) {
            Captain_PlayerNo = DisplayOrder[HS_Ptr->HS_TabRowNum + 16];
            PMW_ClearCaptains(ViewSquad);
            PMW_SetCaptain(Captain_PlayerNo, 1);
            BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety = FALSE;
        } else {
            return MENU_NOEXIT;
        }
    } else {
        if (CurrentPlayer == -1) {
            CurrentPlayer = DisplayOrder[HS_Ptr->HS_TabRowNum + 16];
        } else {
            shirt1 = PMW_GetShirtNo(CurrentPlayer);
            shirt2 = PMW_GetShirtNo(DisplayOrder[HS_Ptr->HS_TabRowNum + 16]);
            PMW_SetShirtNo(CurrentPlayer, shirt2);
            PMW_SetShirtNo(DisplayOrder[HS_Ptr->HS_TabRowNum + 16], shirt1);
            CurrentPlayer = -1;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_Player_Stuff

The cross does what Func_Player_Shirt() does, the circle shows the player
================
*/
static short Func_Player_Stuff(HOTSPOT_ITEM *HS_Ptr, short Offset)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (DisplayOrder[HS_Ptr->HS_TabRowNum] < 0) {
        return MENU_NOEXIT;
    }

    if (MouseButtons & BUTTON_CROSS) {
        short shirt1;
        short shirt2;    // our name

        if (PMW_GetClubControl(ViewSquad) <= 0) {
            return MENU_REDRAW;
        }
        if (PMW_GetOnLoan(DisplayOrder[HS_Ptr->HS_TabRowNum]) == 1 && PMW_GetClub(DisplayOrder[HS_Ptr->HS_TabRowNum]) != ViewSquad) {
            DoMessageBox(GetTextAddr(1130), 0);
            return MENU_REDRAW;
        }

        if (BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety) {
            if ((shirt1 = PMW_GetShirtNo(DisplayOrder[HS_Ptr->HS_TabRowNum])) > 0 && shirt1 < 12) {
                Captain_PlayerNo = DisplayOrder[HS_Ptr->HS_TabRowNum];
                PMW_ClearCaptains(ViewSquad);
                PMW_SetCaptain(Captain_PlayerNo, 1);
                BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety = FALSE;
            } else {
                return MENU_NOEXIT;
            }
        } else {
            if (CurrentPlayer == -1) {
                CurrentPlayer = DisplayOrder[HS_Ptr->HS_TabRowNum];
            } else {
                shirt1 = PMW_GetShirtNo(CurrentPlayer);
                shirt2 = PMW_GetShirtNo(DisplayOrder[HS_Ptr->HS_TabRowNum]);
                PMW_SetShirtNo(CurrentPlayer, shirt2);
                PMW_SetShirtNo(DisplayOrder[HS_Ptr->HS_TabRowNum], shirt1);
                CurrentPlayer = -1;
            }
        }
    } else if (MouseButtons & BUTTON_CIRCLE) {
        ViewPlayer = DisplayOrder[HS_Ptr->HS_TabRowNum];
        MenuOption = MENU_M_MN4;
        PlayerMenu_CameFrom = 2;
        return MENU_EXIT;
    }
    return MENU_REDRAW;
}

/*
================
Func_Player_Stuff2

The same as Func_Player_Stuff() for the right column
================
*/
static short Func_Player_Stuff2(HOTSPOT_ITEM *HS_Ptr, short Offset)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (DisplayOrder[HS_Ptr->HS_TabRowNum + 16] < 0) {
        return MENU_NOEXIT;
    }

    if (MouseButtons & BUTTON_CROSS) {
        short shirt1;
        short shirt2;    // our name

        if (PMW_GetClubControl(ViewSquad) <= 0) {
            return MENU_REDRAW;
        }
        if (PMW_GetOnLoan(DisplayOrder[HS_Ptr->HS_TabRowNum + 16]) == 1 && PMW_GetClub(DisplayOrder[HS_Ptr->HS_TabRowNum + 16]) != ViewSquad) {
            DoMessageBox(GetTextAddr(1130), 0);
            return MENU_REDRAW;
        }

        if (BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety) {
            if ((shirt1 = PMW_GetShirtNo(DisplayOrder[HS_Ptr->HS_TabRowNum + 16])) > 0 && shirt1 < 12) {
                Captain_PlayerNo = DisplayOrder[HS_Ptr->HS_TabRowNum + 16];
                PMW_ClearCaptains(ViewSquad);
                PMW_SetCaptain(Captain_PlayerNo, 1);
                BloodbathAtTheAGMOfTheIpswichSideboardEnthusiastsSociety = FALSE;
            } else {
                return MENU_NOEXIT;
            }
        } else {
            if (CurrentPlayer == -1) {
                CurrentPlayer = DisplayOrder[HS_Ptr->HS_TabRowNum + 16];
            } else {
                shirt1 = PMW_GetShirtNo(CurrentPlayer);
                shirt2 = PMW_GetShirtNo(DisplayOrder[HS_Ptr->HS_TabRowNum + 16]);
                PMW_SetShirtNo(CurrentPlayer, shirt2);
                PMW_SetShirtNo(DisplayOrder[HS_Ptr->HS_TabRowNum + 16], shirt1);
                CurrentPlayer = -1;
            }
        }
    } else if (MouseButtons & BUTTON_CIRCLE) {
        ViewPlayer = DisplayOrder[HS_Ptr->HS_TabRowNum + 16];
        MenuOption = MENU_M_MN4;
        PlayerMenu_CameFrom = 2;
        return MENU_EXIT;
    }
    return MENU_REDRAW;
}

/*
================
Func_PlayerSearch

To the search for players
================
*/
static short Func_PlayerSearch(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN30;
    return MENU_EXIT;
}

/*
================
Func_Assign

To the choice of the captain and the takers
================
*/
static short Func_Assign(HOTSPOT_ITEM *HS_Ptr)
{
    MenuCameFrom = MenuOption;
    MenuOption = MENU_G_MN0;
    return MENU_EXIT;
}

/*
================
Func_StatsAnalysis

To the analysis of the statistics
================
*/
static short Func_StatsAnalysis(HOTSPOT_ITEM *HS_Ptr)
{
    MenuCameFrom = 2;
    MenuOption = MENU_M_MN30_3;
    return MENU_EXIT;
}

/*
================
Func_Stats

To the abilities of the squad
================
*/
static short Func_Stats(HOTSPOT_ITEM *HS_Ptr)
{
    MenuCameFrom = 2;
    MenuOption = MENU_C_MN22;
    return MENU_EXIT;
}

/*
================
DrawBackground_Special

The two dark red buttons of a line, behind the shirt's number and behind the last column
================
*/
static void DrawBackground_Special(short x, short y, short w, short h, short tabrow)
{
    short xpos;    // our name

    DoColour(2, 0x7F3333);
    DoButton(x - 4, y, 36, 20);
    xpos = x + 196;
    DoButton(xpos, y, 88, 20);
}

/*
================
ShadeManagerName

Shades the line with the name of the manager
================
*/
int ShadeManagerName(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
}

/*
================
Func_PopUpInit

Ticks what is switched on, and what the squad is sorted by
================
*/
static short Func_PopUpInit(DROP_MENU_HEADER *DMHPtr)
{
    short i;
    DROP_MENU_ITEM *MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;

    i = 0;
    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM) {
            MenuPtr[i].Status &= ~DDMI_TICKED;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    if (typeflag) {
        MenuPtr[1].Status |= DDMI_TICKED;
    }
    if (sorton) {
        MenuPtr[2].Status |= DDMI_TICKED;
    }

    i = 0;
    while (SortOrder[i] != SortBy && SortOrder[i] != SORT_NONE) {
        i++;
    }
    if (SortOrder[i] != SORT_NONE) {
        MenuPtr[i + 3].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

/*
================
SausageSquadUpTheBlueEnd1

The number of lines of the left column
================
*/
static void SausageSquadUpTheBlueEnd1(short x, short y, short w, short h, short tabrow)
{
    short i;

    for (i = 0; i < 16 && DisplayOrder[i] >= 0; i++) {
    }
    SetMenuTableRows(i);
}

/*
================
SausageSquadUpTheBlueEnd2

The number of lines of the right column
================
*/
static void SausageSquadUpTheBlueEnd2(short x, short y, short w, short h, short tabrow)
{
    short i;

    for (i = 0; i < 16 && DisplayOrder[i + 16] >= 0; i++) {
    }
    SetMenuTableRows(i);
}

static DROP_MENU_ITEM SortListBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_PopUpInit },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 439, Func_SORT_TYPE_ON_OFF, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 293, Func_SORT_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 62, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 64, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 537, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1057, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 245, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 246, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 198, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 61, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 255, Func_SORT, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM SortListBar2[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_PopUpInit },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 439, Func_SORT_TYPE_ON_OFF, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 293, Func_SORT_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 62, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 64, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 537, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1057, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 245, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 246, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 198, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 61, Func_SORT, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 255, Func_SORT, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM StatsOption[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 720, Func_Stats, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 497, Func_StatsAnalysis, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM Menu_MMN7Tab1[] = {
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DrawBackground_Special, NULL },
    { M_SPECIAL, { { -4, 0, 288, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var6, NULL },
    { M_TEXT_SPTR, { { 14, 10, ALIGN_CENTRE, 2 } }, Var4, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var1, NULL },
    { M_SPECIAL, { { 34, 0, 162, 20 } }, DrawPlayerPanel_Special, Func_Player_Stuff },
    { M_ICON_SPTR, { { 194, 2, ALIGN_TOPRIGHT, 2 } }, Var22, NULL },
    { M_NUMBER_SPTR, { { 14, 12, ALIGN_CENTRE, 2 } }, Var3, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 200, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_NUMBER_SPTR, { { 230, 2, ALIGN_TOPLEFT, 2 } }, Var20, NULL },
    { M_TEXT_SPTR, { { 230, 2, ALIGN_TOPLEFT, 2 } }, Var21, NULL },
    { M_ICON_SPTR, { { 271, 2, ALIGN_TOPLEFT, 2 } }, Var13, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_MMN7Tab2[] = {
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DrawBackground_Special, NULL },
    { M_SPECIAL, { { -4, 0, 288, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var6[16], NULL },
    { M_TEXT_SPTR, { { 14, 10, ALIGN_CENTRE, 2 } }, &Var4[16], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, &Var1[16], NULL },
    { M_SPECIAL, { { 34, 0, 162, 20 } }, DrawPlayerPanel_Special, Func_Player_Stuff2 },
    { M_ICON_SPTR, { { 194, 3, ALIGN_TOPRIGHT, 2 } }, &Var22[16], NULL },
    { M_NUMBER_SPTR, { { 14, 12, ALIGN_CENTRE, 2 } }, &Var3[16], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 200, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_NUMBER_SPTR, { { 230, 2, ALIGN_TOPLEFT, 2 } }, &Var20[16], NULL },
    { M_TEXT_SPTR, { { 230, 2, ALIGN_TOPLEFT, 2 } }, &Var21[16], NULL },
    { M_ICON_SPTR, { { 271, 2, ALIGN_TOPLEFT, 2 } }, &Var13[16], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM DoctorOrangutangAndHisFlashingHat[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) 720, Func_Stats },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) -1, Func_NoExit },
    { M_TEXT_PTR_CPTR, { { 444, 467, ALIGN_CENTRE, 4 } }, PCVar1, NULL },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, SortListBar, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM DoctorHatAndHisFlashingOrangutang[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) -1, Func_NoExit },
    { M_TEXT_PTR_CPTR, { { 318, 467, ALIGN_CENTRE, 4 } }, PCVar1, NULL },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, SortListBar2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN7[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN7, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_RIGHT, 0 } }, (void *) 453, NULL },
    { M_SPECIAL, { { 32, 68, 576, 30 } }, Draw_OutlineSpecial, NULL },
    { M_SPECIAL, { { 32, 68, 576, 30 } }, ShadeManagerName, NULL },
    { M_TEXT_IMM, { { 300, 70, ALIGN_TOPRIGHT, 0 } }, (void *) 30, NULL },
    { M_TEXT_PTR_CPTR, { { 340, 70, ALIGN_TOPLEFT, 2 } }, &PCVar1[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { -1, -1, -1, -1 } }, SausageSquadUpTheBlueEnd1, NULL },
    { M_TABLE, { { 32, 110, 0, 20 } }, Menu_MMN7Tab1, NULL },
    { M_SPECIAL, { { -1, -1, -1, -1 } }, SausageSquadUpTheBlueEnd2, NULL },
    { M_TABLE, { { 323, 110, 0, 20 } }, Menu_MMN7Tab2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr2, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
