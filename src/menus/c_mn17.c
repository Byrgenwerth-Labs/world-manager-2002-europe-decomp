// c_mn17.c -- the players on the short list

#include "common.h"

void SetMenuTableRows(short Number);

static short Func_Quit(HOTSPOT_ITEM *HS_Ptr);
static short Func_Delete(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_Player(HOTSPOT_ITEM *HS_Ptr);
static short Func_ViewSquad(HOTSPOT_ITEM *HS_Ptr);
static short PopUp_PickInit(DROP_MENU_HEADER *DMHPtr);
static short Func_PickPopUpClick(DROP_MENU_HEADER *DMHPtr);
static short Func_Data(DROP_MENU_HEADER *DMHPtr);
static short Func_PopUpInit(DROP_MENU_HEADER *DMHPtr);

static short SortOrder[] = { 30, 31, 29, 34, 35, 36, 2, 37, 42 };
static short Offset = 0;
static bool delete = 0;
static bool Select = 0;
static short Whole = 0;
static short Data = 30;
static short SortedSquad2[72];
static short NumberToDisplay;
static char textstr[50];

static MENU_ITEM ArrowHS[];
static MENU_ITEM BlankTable[];

/*
================
Init_C_MN17

Sets up the screen of the players on the short list, 15 lines at a time and sorted by position, with team, division and one column that can be chosen:
age, matches, goals and so on, by the number in Data
================
*/
void Init_C_MN17(void)
{
    short i;
    short injurytype;

    PMW_FindHumanTeam();

    if (IsItNewMenu()) {
        Auto_SetUp_Menus(3);
        ClearShortList2();
        Var8[0] = 61;
        Data = SORT_AGE;
        Offset = 0;

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown);
        EmployButton(BUTTON_TRIANGLE, Func_Back);

        Var10[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));
    }

    NumberToDisplay = 0;
    for (i = 1; i < ACTIVE_PLAYERS - 50; i++) {
        if (ShortList_Verify(i) == TRUE) {
            SortedSquad2[NumberToDisplay] = i;
            NumberToDisplay++;

            if (NumberToDisplay >= 40) {
                break;
            }
        }
    }

    printf("\n Number To Display=%d", NumberToDisplay);

    for (i = NumberToDisplay; i < 72; i++) {
        SortedSquad2[i] = -1;
    }
    SetAllSortListPSX(SORT_POSITION, SORT_NONE, SORT_NONE, SORT_NONE);
    InitSortProcedure();
    qsort(SortedSquad2, NumberToDisplay, sizeof(short), SortProcedure);

    for (i = 0; i < 15; i++) {
        if (SortedSquad2[i + Offset] <= 0) {
            Var2[i] = -1;
            Var3[i] = FCOL_White;
            Var4[i] = -1;
            Var5[i] = -1;
            Var7[i] = -1;
            Var9[i] = -32768;
            LVar2[i] = 0x80000000;
        } else {
            if (Var2[i] != -32768) {
                Var2[i] = SortedSquad2[i + Offset];
            }

            if (PMW_GetClub(SortedSquad2[i + Offset]) == 255) {
                Var4[i] = 789;
            } else {
                Var4[i] = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetClub(SortedSquad2[i + Offset])));
            }
            if (Var4[i] == -1) {
                Var4[i] = 789;
            }
            if (PMW_GetClub(SortedSquad2[i + Offset]) < 250) {
                Var5[i] = PMW_GetShortestLeagueName(PMW_GetDivision(PMW_GetClub(SortedSquad2[i + Offset])));
            } else {
                Var5[i] = -1;
            }

            if (ShortList2_Verify(SortedSquad2[i + Offset])) {
                // BUG: every way through what follows sets the colour again, so nobody sees which players are picked
                Var3[i] = FCOL_Highlight;
            } else {
                Var3[i] = FCOL_White;
            }

            if (PMW_GetInjuryFlag(SortedSquad2[i + Offset])) {
                injurytype = PMW_InjuryType(SortedSquad2[i + Offset]);

                if (injurytype <= 0) {
                    Var3[i] = FCOL_Green;
                } else if (injurytype < 8) {
                    Var3[i] = FCOL_Green;
                } else {
                    Var3[i] = FCOL_Green;
                }
            } else if (!PMW_IsPlayerMatchFit(SortedSquad2[i + Offset])) {
                Var3[i] = FCOL_Green;
            } else if (PMW_IsHeSuspended(SortedSquad2[i + Offset])) {
                Var3[i] = FCOL_Red;
            } else {
                Var3[i] = FCOL_White;
            }

            switch (Data) {
            case SORT_APPERANCE:
                Var9[i] = PMW_GetApps(SortedSquad2[i + Offset]);
                Var8[0] = 62;
                LVar2[i] = 0x80000000;
                break;

            case SORT_GOALS:
                if (PMW_GetPositionType(SortedSquad2[i + Offset]) != PTYPE_KPR) {
                    Var9[i] = PMW_GetGoals(SortedSquad2[i + Offset]);
                    Var8[0] = 64;
                } else {
                    Var9[i] = -32768;
                    Var8[0] = 64;
                }
                LVar2[i] = 0x80000000;
                break;

            case SORT_AGE:
                Var8[0] = 61;
                Var9[i] = PMW_GetAge(SortedSquad2[i + Offset]);
                LVar2[i] = 0x80000000;
                break;

            case SORT_AVGPERFORM:
                Var9[i] = PMW_GetPerformance(SortedSquad2[i + Offset]);
                Var8[0] = 537;
                if (Var9[i] == 0) {
                    Var9[i] = -32768;
                }
                LVar2[i] = 0x80000000;
                break;

            // from here on the numbers are one higher than those of the sorting functions
            case 34:
                Var9[i] = PMW_GetFitness(SortedSquad2[i + Offset]);
                Var8[0] = 245;
                LVar2[i] = 0x80000000;
                break;

            case 35:
                Var9[i] = PMW_GetFatigue(SortedSquad2[i + Offset]);
                Var8[0] = 246;
                LVar2[i] = 0x80000000;
                break;

            case 36:
                Var9[i] = PMW_GetDisPoints(SortedSquad2[i + Offset]);
                Var8[0] = 247;
                LVar2[i] = 0x80000000;
                break;

            case 37:
                Var9[i] = PMW_GetExperience(SortedSquad2[i + Offset]);
                Var8[0] = 1092;
                LVar2[i] = 0x80000000;
                break;

            default:
                ExitPrintf("DisplaySort() SortByType Invaild Value");
            }
        }
    }

    sprintf(textstr, "%s %s", GetTextAddr(747), GetTextAddr(Var8[0]));
    PCVar1[0] = textstr;

    if (delete == TRUE) {
        Var1[1] = FCOL_Highlight;
    } else {
        Var1[1] = FCOL_White;
    }

    if (NumberToDisplay > 15) {
        MenuTableRows = 15;
        TablePtr4 = ArrowHS;
    } else {
        MenuTableRows = NumberToDisplay;
        TablePtr4 = BlankTable;
    }

    for (i = 0; i < 15; i++) {
        printf("\n Var2= %d", Var2[i]);
    }

    if (NumberToDisplay <= 0) {
        Var11[0] = 2603;
    } else {
        Var11[0] = -32768;
    }

    if (NumberToDisplay < 15) {
        SetMenuTableRows(NumberToDisplay);
    } else {
        SetMenuTableRows(15);
    }
}

/*
================
Func_Quit
================
*/
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = -1;
    return MENU_EXIT;
}

/*
================
Func_Delete

The next player that is pressed leaves the short list, or not after all
================
*/
static short Func_Delete(HOTSPOT_ITEM *HS_Ptr)
{
    delete ^= TRUE;
    return MENU_REDRAW;
}

/*
================
Func_ScrollUp

15 lines back
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (Offset == 0) {
        return MENU_NOEXIT;
    }

    Offset -= 15;
    if (Offset < 0) {
        Offset = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

15 lines on, as far as the list goes
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    Offset += 15;
    if (Offset > NumberToDisplay - 15) {
        Offset = NumberToDisplay - 15;
    }
    return MENU_REDRAW;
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
Func_Player

A player was pressed: takes him off the short list after Func_Delete(), picks him when several can be picked, and otherwise shows him
================
*/
static short Func_Player(HOTSPOT_ITEM *HS_Ptr)
{
    if (SortedSquad2[HS_Ptr->HS_TabRowNum + Offset] != -1) {
        if (delete == TRUE) {
            if (ShortList_Remove_Player(SortedSquad2[HS_Ptr->HS_TabRowNum + Offset]) == TRUE) {
                delete = FALSE;
            }
            return MENU_REDRAW;
        } else if (Select) {
            ShortList2_Add_Player(SortedSquad2[HS_Ptr->HS_TabRowNum + Offset]);
            return MENU_REDRAW;
        } else {
            ViewPlayer = SortedSquad2[HS_Ptr->HS_TabRowNum + Offset];
            MenuOption = MENU_M_MN4;
            PlayerMenu_CameFrom = MENU_C_MN17;
            return MENU_EXIT;
        }
    }

    return MENU_NOEXIT;
}

/*
================
Func_ViewSquad

Shows the squad of the player that was pressed
================
*/
static short Func_ViewSquad(HOTSPOT_ITEM *HS_Ptr)
{
    // BUG: Offset is missing, so after scrolling it is the team of another player
    if (PMW_GetClub(SortedSquad2[HS_Ptr->HS_TabRowNum]) != -1) {
        ViewSquad = PMW_GetClub(SortedSquad2[HS_Ptr->HS_TabRowNum]);
        MenuOption = MENU_M_MN7;
        MenuCameFrom = MENU_C_MN17;
        return MENU_EXIT;
    }

    return MENU_NOEXIT;
}

/*
================
PopUp_PickInit

Ticks what is chosen in PickPop[]: whether players can be picked, and which of the two other lines holds
================
*/
static short PopUp_PickInit(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    short i = 0;    // our name

    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM) {
            MenuPtr[i].Status &= ~DDMI_TICKED;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    if (Select) {
        MenuPtr[1].Status |= DDMI_TICKED;
    }
    if (Whole == 0) {
        MenuPtr[2].Status |= DDMI_TICKED;
    }
    if (Whole == 1) {
        MenuPtr[3].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

/*
================
Func_PickPopUpClick

A line of PickPop[] was pressed: the first switches the picking of players on and off, the others choose between two ways or, pressed again, neither
================
*/
static short Func_PickPopUpClick(DROP_MENU_HEADER *DMHPtr)
{
    switch (DMHPtr->ItemID) {
    case 0:
        Select ^= TRUE;
        break;

    case 1:
        if (Whole == 0) {
            Whole = 3;
        } else {
            Whole = 0;
        }
        break;

    case 2:
        if (Whole == 1) {
            Whole = 3;
        } else {
            Whole = 1;
        }
        break;
    }
    return MENU_DDM_REDRAW;
}

/*
================
Func_Data

Chooses what the last column shows
================
*/
static short Func_Data(DROP_MENU_HEADER *DMHPtr)
{
    Data = SortOrder[DMHPtr->ItemID];
    return MENU_DDM_REDRAW;
}

/*
================
Func_PopUpInit

Ticks what the last column shows in ViewData[]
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

    i = 0;
    while (SortOrder[i] != Data) {
        i++;
    }
    if (SortOrder[i] != SORT_NONE) {
        MenuPtr[i + 1].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

DROP_MENU_ITEM ViewData[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 14, NULL, Func_PopUpInit },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 62, Func_Data, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 64, Func_Data, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 67, Func_Data, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 245, Func_Data, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 246, Func_Data, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 198, Func_Data, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 61, Func_Data, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1092, Func_Data, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

DROP_MENU_ITEM PickPop[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_PickInit },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1087, Func_PickPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1088, Func_PickPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1089, Func_PickPopUpClick, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM ArrowHS[] = {
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

static MENU_ITEM Menu_Tab1[] = {
    { M_SPECIAL, { { 0, 0, 560, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var3, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_SPECIAL, { { 0, 0, 162, 20 } }, DrawPlayerPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 162, 20 } }, (void *) -1, Func_Player },
    { M_SPECIAL, { { 162, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 210, 0, 172, 20 } }, (void *) -1, Func_ViewSquad },
    { M_TEXT_SPTR, { { 214, 2, ALIGN_TOPLEFT, 2 } }, Var4, NULL },
    { M_TEXT_SPTR, { { 412, 2, ALIGN_TOP, 2 } }, Var5, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 0x2, NULL },
    { M_NUMBER_LPTR, { { 492, 2, ALIGN_TOP, 8 } }, LVar2, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_NUMBER_SPTR, { { 492, 2, ALIGN_TOP, 2 } }, Var9, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_C_MN17[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_C_MN17, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 423, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 40, 74, 560, 20 } }, TableShadedBarSpecial, NULL },
    { M_TEXT_IMM, { { 44, 78, ALIGN_TOPLEFT, 2 } }, (void *) 172, NULL },
    { M_TEXT_IMM, { { 202, 78, ALIGN_TOPLEFT, 2 } }, (void *) 586, NULL },
    { M_TEXT_IMM, { { 254, 78, ALIGN_TOPLEFT, 2 } }, (void *) 173, NULL },
    { M_TEXT_IMM, { { 452, 78, ALIGN_TOP, 2 } }, (void *) 174, NULL },
    { M_TEXT_SPTR, { { 532, 78, ALIGN_TOP, 2 } }, Var8, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[1], NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) 432, Func_Delete },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) -1, Func_NoExit },
    { M_TEXT_PTR_CPTR, { { 444, 467, ALIGN_CENTRE, 4 } }, PCVar1, NULL },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, ViewData, NULL },
    { M_TABLE, { { 40, 96, 0, 20 } }, Menu_Tab1, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr4, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 320, 240, ALIGN_CENTRE, 2 } }, Var11, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
