// j_mn4.c -- the staff: hiring and sacking coaches and specialists, and new contracts for them

#include "common.h"

void SetMenuTableRows(short Number);

static void NothingGrowsInMyGardenExceptDespair(void);
static void DrawShadedBackgroundBars(short start_x, short start_y, short width, short height, short tabrow);
static short Func_SelectCurrentCoach(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectCurrentSpecialist(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectAvailableCoach(HOTSPOT_ITEM *HS_Ptr);
static short Func_GoToTeamTraining(HOTSPOT_ITEM *HS_Ptr);
static void Func_FuckOff(void);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void SetTableRowForCoachingStaff(short x, short y, short w, short h, short tabrow);
static void SetTableRowForSpecialistStaff(short x, short y, short w, short h, short tabrow);
static void SetTableRowForAvailiableStaff(short x, short y, short w, short h, short tabrow);
static short Func_HireCoach(HOTSPOT_ITEM *HS_Ptr);
static short Func_SackCoach(HOTSPOT_ITEM *HS_Ptr);
static short Func_NewContract(HOTSPOT_ITEM *HS_Ptr);

static struct {
    unsigned int ReturnToPreviousMenu : 1;
    unsigned int : 7;
} MenuFlag = { 0 };
static short CoachingStaff;
static short SpecialistStaff;
static short AvailiableStaff;
static PStringT *PString1;
static PStringT *PString2;

static MENU_ITEM CurrentCoachTable[];
static MENU_ITEM CurrentSpecialistTable[];
static MENU_ITEM AvailableCoachTable[];

/*
================
Init_J_MN4

Lists the staff: the coaches and the specialists of the club, and those who can be hired. Each line has the name, the age, the grade, the skills, the
contract and the wages; the chosen one is yellow. The buttons to hire and to sack have another colour when they don't apply to him.
================
*/
void Init_J_MN4(void)
{
    short i;
    short k;
    short coach_num;
    short num_staff;
    short skill_text[11] = { 1353, 48, 41, 42, 44, 45, 43, 994, 416, 418, 1051 };

    if (IsItNewMenu()) {
        MenuFlag.ReturnToPreviousMenu = FALSE;
        CurrentMenuOption = MenuOption;
        BecauseMenuNavigationIsPants(-1, 0, 3);
        BecauseMenuNavigationIsPants(MenuOption, 2, 3);
        ViewCoach = NULL;
        EmployButton(BUTTON_TRIANGLE, Func_Done);
        AllocateMemory((void **) &PString1, 16 * sizeof(PStringT), MEMORY_MANUAL_NO_MOVE);
        AllocateMemory((void **) &PString2, 16 * sizeof(PStringT), MEMORY_MANUAL_NO_MOVE);

        ViewSquad = PMW_FindHumanTeam();
        Var16[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));
    }

    for (i = 0; i < 32; i++) {
        Var17[i] = FCOL_White;
        Var18[i] = FCOL_White;
        PCVar1[i] = GetTextAddr(-1);
        PCVar2[i] = GetTextAddr(-1);
        PCVar3[i] = GetTextAddr(-1);
        PCVar4[i] = GetTextAddr(-1);
        Var1[i] = -32768;
        Var2[i] = -32768;
        Var3[i] = -32768;
        Var4[i] = -32768;
        Var5[i] = -32768;
        Var6[i] = -32768;
        Var7[i] = -32768;
        Var8[i] = -32768;
        Var9[i] = -1;
        Var10[i] = -32768;
        Var11[i] = -32768;
        Var12[i] = -1;
        Var13[i] = -1;
        Var14[i] = -1;
        Var15[i] = -1;
    }

    for (i = 0; i < 16; i++) {
        PString1[i][0] = '\0';
        PString2[i][0] = '\0';
    }

    for (i = 0; i < 7; i++) {
        CurrentCoach[i] = NULL;
        CoachNameBuffer1[i][0] = '\0';
    }

    for (coach_num = 0, num_staff = 0; coach_num < 5; coach_num++) {
        if (ClubCoach[coach_num].Status >= COACH_EMPLOYED) {
            CurrentCoach[num_staff] = &ClubCoach[coach_num];
            num_staff++;
        }
    }
    if (num_staff == 0) {
        Var9[0] = 424;
    }
    CoachingStaff = num_staff;

    for (coach_num = 5, num_staff = 0; coach_num < 7; coach_num++) {
        if (ClubCoach[coach_num].Status >= COACH_EMPLOYED) {
            CurrentCoach[num_staff + 5] = &ClubCoach[coach_num];
            num_staff++;
        }
    }
    SpecialistStaff = num_staff;
    if (num_staff == 0) {
        Var9[1] = 949;
    }

    for (i = 0; i < 7; i++) {
        if (CurrentCoach[i]) {
            if (ViewCoach == CurrentCoach[i]) {
                Var17[i] = FCOL_Yellow;
            }

            sprintf(CoachNameBuffer1[i], "%c.%s", GetCoachInitial(CurrentCoach[i]), GetCoachSurname(CurrentCoach[i]));
            PCVar1[i] = CoachNameBuffer1[i];
            Var1[i] = GetCoachAge(CurrentCoach[i]);
            Var2[i] = CurrentCoach[i]->Grade;

            sprintf(PString1[i], "%s", GetTextAddr(skill_text[CurrentCoach[i]->Skill[0]]));
            if (CurrentCoach[i]->Skill[1] != COACH_NO_SKILL) {
                sprintf(PString1[i], "%s, %s", PString1[i], GetTextAddr(skill_text[CurrentCoach[i]->Skill[1]]));
            }

            PCVar2[i] = PString1[i];
            Var4[i] = CurrentCoach[i]->Wages;
            Var3[i] = CurrentCoach[i]->Contract;
            if (Var3[i] == 1) {
                Var14[i] = 2478;
            } else {
                Var14[i] = 2479;
            }
        }
    }

    for (i = 0; i < 8; i++) {
        AvailableCoach[i] = NULL;
    }

    for (coach_num = 0, num_staff = 0; coach_num < 8; coach_num++) {
        if (UnemployedCoach[coach_num].Status == COACH_AVAILABLE) {
            AvailableCoach[num_staff] = &UnemployedCoach[coach_num];
            num_staff++;
        }
    }
    AvailiableStaff = num_staff;
    if (num_staff == 0) {
        Var9[2] = 78;
    }

    for (i = 0; i < 8; i++) {
        if (AvailableCoach[i]) {
            if (ViewCoach == AvailableCoach[i]) {
                Var18[i] = FCOL_Yellow;
            }

            sprintf(PString2[i], "%c.%s", GetCoachInitial(AvailableCoach[i]), GetCoachSurname(AvailableCoach[i]));
            PCVar3[i] = PString2[i];
            Var5[i] = GetCoachAge(AvailableCoach[i]);
            Var6[i] = AvailableCoach[i]->Grade;

            k = i + 7;
            sprintf(PString1[k], "%s", GetTextAddr(skill_text[AvailableCoach[i]->Skill[0]]));
            if (AvailableCoach[i]->Skill[1] != COACH_NO_SKILL) {
                sprintf(PString1[k], "%s, %s", PString1[k], GetTextAddr(skill_text[AvailableCoach[i]->Skill[1]]));
            }

            PCVar4[i] = PString1[k];
            Var8[i] = AvailableCoach[i]->WageDemands;
            Var7[i] = AvailableCoach[i]->ContractDemands;
            if (Var15[i] == 1) {    // BUG: always -1 here. The years that decide between the two texts are in Var7[]
                Var15[i] = 2497;
            } else {
                Var15[i] = 185;
            }
        } else {
            break;
        }
    }

    printf("ViewCoach=%d\n", ViewCoach);

    if (!ViewCoach) {
        Var19[0] = FCOL_spare1;
        Var19[1] = FCOL_spare1;
    } else {
        for (i = 0; i < 7; i++) {
            if (CurrentCoach[i]) {
                if (ViewCoach == CurrentCoach[i]) {
                    Var19[0] = FCOL_spare1;
                    Var19[1] = FCOL_White;
                }
            }
        }

        for (i = 0; i < 8; i++) {
            if (AvailableCoach[i]) {
                if (ViewCoach == AvailableCoach[i]) {
                    Var19[0] = FCOL_White;
                    Var19[1] = FCOL_spare1;
                }
            }
        }
    }
}

/*
================
DrawShadedBackgroundBars

The bars behind the lines of the three lists, and the dark ones behind their headings
================
*/
static void DrawShadedBackgroundBars(short start_x, short start_y, short width, short height, short tabrow)
{
    short bar_no;
    short num_bars;
    short i;

    for (bar_no = 0; bar_no < 5; bar_no++) {
        TableShadedBarSpecial(32, bar_no * 18 + 85, 576, 18, bar_no);
    }

    for (bar_no = 0; bar_no < 2; bar_no++) {
        TableShadedBarSpecial(32, bar_no * 18 + 199, 576, 18, bar_no);
    }

    for (i = 0, num_bars = 0; i < 8; i++) {
        if (AvailableCoach[i]) {
            num_bars++;
        }
    }

    for (bar_no = 0; bar_no < num_bars; bar_no++) {
        TableShadedBarSpecial(32, bar_no * 18 + 285, 576, 18, bar_no);
    }

    DoTransFill(32, 65, 576, 18, 75);
    DoTransFill(32, 179, 576, 18, 75);
    DoTransFill(32, 265, 576, 18, 75);
}

/*
================
Func_SelectCurrentCoach

Chooses the coach on this line of the club's list, or lets him go again when he is chosen already
================
*/
static short Func_SelectCurrentCoach(HOTSPOT_ITEM *HS_Ptr)
{
    if (!CurrentCoach[HS_Ptr->HS_TabRowNum]) {
        return MENU_NOEXIT;
    }

    if (ViewCoach == CurrentCoach[HS_Ptr->HS_TabRowNum]) {
        ViewCoach = NULL;
        return MENU_REDRAW;
    }

    ViewCoach = CurrentCoach[HS_Ptr->HS_TabRowNum];
    return MENU_REDRAW;
}

/*
================
Func_SelectCurrentSpecialist

Chooses the specialist on this line of the club's list, or lets him go again when he is chosen already
================
*/
static short Func_SelectCurrentSpecialist(HOTSPOT_ITEM *HS_Ptr)
{
    if (!CurrentCoach[HS_Ptr->HS_TabRowNum + 5]) {
        return MENU_NOEXIT;
    }

    if (ViewCoach == CurrentCoach[HS_Ptr->HS_TabRowNum + 5]) {
        ViewCoach = NULL;
        return MENU_REDRAW;
    }

    ViewCoach = CurrentCoach[HS_Ptr->HS_TabRowNum + 5];
    return MENU_REDRAW;
}

/*
================
Func_SelectAvailableCoach

Chooses the coach on this line of those who can be hired, or lets him go again when he is chosen already
================
*/
static short Func_SelectAvailableCoach(HOTSPOT_ITEM *HS_Ptr)
{
    if (!AvailableCoach[HS_Ptr->HS_TabRowNum]) {
        return MENU_NOEXIT;
    }

    if (ViewCoach == AvailableCoach[HS_Ptr->HS_TabRowNum]) {
        ViewCoach = NULL;
        return MENU_REDRAW;
    }

    ViewCoach = AvailableCoach[HS_Ptr->HS_TabRowNum];
    return MENU_REDRAW;
}

/*
================
Func_GoToTeamTraining

Opens the timetable of the team's training
================
*/
static short Func_GoToTeamTraining(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_J_MN6;
    return MENU_EXIT;
}

/*
================
Func_FuckOff

Called when the menu is left
================
*/
static void Func_FuckOff(void)
{
    if (MenuFlag.ReturnToPreviousMenu) {
        BecauseMenuNavigationIsPants(CurrentMenuOption, 1, 3);
    }

    FreeMemory((void **) &PString2);
    FreeMemory((void **) &PString1);
}

/*
================
Func_Done

Goes back to the menu that the player came from
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuFlag.ReturnToPreviousMenu = TRUE;
    return MENU_EXIT;
}

/*
================
SetTableRowForCoachingStaff

The number of lines for the club's coaches
================
*/
static void SetTableRowForCoachingStaff(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(CoachingStaff);
}

/*
================
SetTableRowForSpecialistStaff

The number of lines for the club's specialists
================
*/
static void SetTableRowForSpecialistStaff(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(SpecialistStaff);
}

/*
================
SetTableRowForAvailiableStaff

The number of lines for the coaches who can be hired
================
*/
static void SetTableRowForAvailiableStaff(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(AvailiableStaff);
}

/*
================
NothingGrowsInMyGardenExceptDespair

Gives back the memory for the texts of the screen. Nothing calls it: Func_FuckOff() does the same.
================
*/
static void NothingGrowsInMyGardenExceptDespair(void)
{
    FreeMemory((void **) &PString2);
    FreeMemory((void **) &PString1);
}

/*
================
Func_HireCoach

Hires the chosen coach, if he is one of those who can be hired
================
*/
static short Func_HireCoach(HOTSPOT_ITEM *HS_Ptr)
{
    short i;

    if (ViewCoach) {
        for (i = 0; i < 8; i++) {
            if (AvailableCoach[i]) {
                if (ViewCoach == AvailableCoach[i]) {
                    EmployCoach(ViewCoach);
                    ViewCoach = NULL;
                    return MENU_REDRAW;
                }
            }
        }
        return MENU_NOEXIT;
    }

    return MENU_NOEXIT;
}

/*
================
Func_SackCoach

Sacks the chosen coach of the club, if the budget covers the rest of his contract and the player confirms it
================
*/
static short Func_SackCoach(HOTSPOT_ITEM *HS_Ptr)
{
    short i;
    static MachineHotspotT hotspotchecktext[3] = {
        { 392, 296, 140, 30, 248, ALIGN_CENTRE, 0, 0 },
        { 248, 296, 140, 30, 249, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };

    if (ViewCoach) {
        for (i = 0; i < 7; i++) {
            if (CurrentCoach[i]) {
                if (ViewCoach == CurrentCoach[i]) {
                    if (CanPayUpCoachContract(ViewCoach)) {
                        if (DoHotspotBox(GetTextAddr(422), 0, hotspotchecktext) == 0) {
                            return MENU_REDRAW;
                        }
                        TerminateEmployment(ViewCoach);
                        ViewCoach = NULL;
                    } else {
                        DoMessageBox(GetTextAddr(2531), 0);
                        ViewCoach = NULL;
                    }
                    return MENU_REDRAW;
                }
            }
        }
    }

    return MENU_NOEXIT;
}

/*
================
Func_NewContract

Gives the chosen coach of the club the contract that he wants when the present one has less than twelve weeks left. One who wants to go gets a message
instead.
================
*/
static short Func_NewContract(HOTSPOT_ITEM *HS_Ptr)
{
    short i;
    short status;    // our name

    if (ViewCoach) {
        for (i = 0; i < 7; i++) {
            if (CurrentCoach[i]) {
                if (ViewCoach == CurrentCoach[i]) {
                    status = GetCoachStatus(ViewCoach);
                    if (status == COACH_DUE_TO_RETIRE || status == COACH_WANTS_BIGGER_CLUB || status == COACH_WANTS_OUT) {
                        DoMessageBox(GetTextAddr(1158), 0);
                        return MENU_REDRAW;
                    }

                    if (GetCoachContractWks(ViewCoach) >= 12) {
                        DoMessageBox(GetTextAddr(1158), 0);
                        return MENU_REDRAW;
                    }

                    SetCoachContractWks(ViewCoach, GetCoachContractDemands(ViewCoach) * 52);
                    SetCoachContractDemands(ViewCoach, 0);
                    ViewCoach = NULL;
                    return MENU_REDRAW;
                }
            }
        }
        return MENU_NOEXIT;
    }

    return MENU_NOEXIT;
}

static MENU_ITEM CurrentCoachTable[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var17, NULL },
    { EXMTP_BUTTON_IMM, { { 0, -10, 150, 18 } }, (void *) -1, NULL },
    { M_TEXT_PTR_CPTR, { { 10, 0, ALIGN_LEFT, 4 } }, PCVar1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 172, 0, ALIGN_CENTRE, 2 } }, Var1, NULL },
    { M_NUMBER_SPTR, { { 222, 0, ALIGN_CENTRE, 2 } }, Var2, NULL },
    { M_TEXT_PTR_CPTR, { { 264, 0, ALIGN_LEFT, 4 } }, PCVar2, NULL },
    { M_NUMBER_SPTR, { { 444, 0, ALIGN_RIGHT, 2 } }, Var3, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_NUMBER_SPTR, { { 554, 0, ALIGN_RIGHT, 2 } }, Var4, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_SPTR, { { 448, 0, ALIGN_LEFT, 2 } }, Var14, NULL },
    { M_HOTSPOT, { { 0, -9, 150, 18 } }, (void *) -1, Func_SelectCurrentCoach },
    { M_END, { { 0, 0, 0, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM CurrentSpecialistTable[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var17[5], NULL },
    { EXMTP_BUTTON_IMM, { { 0, -10, 150, 18 } }, (void *) -1, NULL },
    { M_TEXT_PTR_CPTR, { { 10, 0, ALIGN_LEFT, 4 } }, &PCVar1[5], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 172, 0, ALIGN_CENTRE, 2 } }, &Var1[5], NULL },
    { M_NUMBER_SPTR, { { 222, 0, ALIGN_CENTRE, 2 } }, &Var2[5], NULL },
    { M_TEXT_PTR_CPTR, { { 264, 0, ALIGN_LEFT, 4 } }, &PCVar2[5], NULL },
    { M_NUMBER_SPTR, { { 444, 0, ALIGN_RIGHT, 2 } }, &Var3[5], NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_NUMBER_SPTR, { { 554, 0, ALIGN_RIGHT, 2 } }, &Var4[5], NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_SPTR, { { 448, 0, ALIGN_LEFT, 2 } }, &Var14[5], NULL },
    { M_HOTSPOT, { { 0, -9, 150, 18 } }, (void *) -1, Func_SelectCurrentSpecialist },
    { M_END, { { 0, 0, 0, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM AvailableCoachTable[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var18, NULL },
    { EXMTP_BUTTON_IMM, { { 0, -10, 150, 18 } }, (void *) -1, NULL },
    { M_TEXT_PTR_CPTR, { { 10, 0, ALIGN_LEFT, 4 } }, PCVar3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 172, 0, ALIGN_CENTRE, 2 } }, Var5, NULL },
    { M_NUMBER_SPTR, { { 222, 0, ALIGN_CENTRE, 2 } }, Var6, NULL },
    { M_TEXT_PTR_CPTR, { { 264, 0, ALIGN_LEFT, 4 } }, PCVar4, NULL },
    { M_NUMBER_SPTR, { { 444, 0, ALIGN_RIGHT, 2 } }, Var7, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_NUMBER_SPTR, { { 554, 0, ALIGN_RIGHT, 2 } }, Var8, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_SPTR, { { 448, 0, ALIGN_LEFT, 2 } }, Var15, NULL },
    { M_HOTSPOT, { { 0, -9, 150, 18 } }, (void *) -1, Func_SelectAvailableCoach },
    { M_END, { { 0, 0, 0, 0 } }, NULL, Func_NoExit }
};

MENU_ITEM Menu_J_MN4[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_J_MN4, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 80, 21, ALIGN_LEFT, 2 } }, Var16, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DrawShadedBackgroundBars, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 79, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_SPTR, { { 320, 130, ALIGN_CENTRE, 2 } }, Var9, NULL },
    { M_TEXT_SPTR, { { 320, 226, ALIGN_CENTRE, 2 } }, &Var9[1], NULL },
    { M_TEXT_SPTR, { { 320, 348, ALIGN_CENTRE, 2 } }, &Var9[2], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 204, 76, ALIGN_CENTRE, 0 } }, (void *) 61, NULL },
    { M_TEXT_IMM, { { 254, 76, ALIGN_CENTRE, 0 } }, (void *) 757, NULL },
    { M_TEXT_IMM, { { 296, 76, ALIGN_LEFT, 0 } }, (void *) 1285, NULL },
    { M_TEXT_IMM, { { 476, 76, ALIGN_CENTRE, 0 } }, (void *) 63, NULL },
    { M_TEXT_IMM, { { 204, 190, ALIGN_CENTRE, 0 } }, (void *) 61, NULL },
    { M_TEXT_IMM, { { 254, 190, ALIGN_CENTRE, 0 } }, (void *) 757, NULL },
    { M_TEXT_IMM, { { 296, 190, ALIGN_LEFT, 0 } }, (void *) 1285, NULL },
    { M_TEXT_IMM, { { 476, 190, ALIGN_CENTRE, 0 } }, (void *) 63, NULL },
    { M_TEXT_IMM, { { 204, 276, ALIGN_CENTRE, 0 } }, (void *) 61, NULL },
    { M_TEXT_IMM, { { 254, 276, ALIGN_CENTRE, 0 } }, (void *) 757, NULL },
    { M_TEXT_IMM, { { 296, 276, ALIGN_LEFT, 0 } }, (void *) 1285, NULL },
    { M_TEXT_IMM, { { 476, 276, ALIGN_CENTRE, 0 } }, (void *) 63, NULL },
    { M_TEXT_IMM, { { 586, 76, ALIGN_RIGHT, 0 } }, (void *) 845, NULL },
    { M_TEXT_IMM, { { 586, 190, ALIGN_RIGHT, 0 } }, (void *) 845, NULL },
    { M_TEXT_IMM, { { 586, 276, ALIGN_RIGHT, 0 } }, (void *) 845, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_IMM, { { 42, 74, ALIGN_LEFT, 0 } }, (void *) 985, NULL },
    { M_TEXT_IMM, { { 42, 188, ALIGN_LEFT, 0 } }, (void *) 987, NULL },
    { M_TEXT_IMM, { { 42, 274, ALIGN_LEFT, 0 } }, (void *) 905, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowForCoachingStaff, NULL },
    { M_TABLE, { { 32, 94, 0, 18 } }, CurrentCoachTable, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowForSpecialistStaff, NULL },
    { M_TABLE, { { 32, 208, 0, 18 } }, CurrentSpecialistTable, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowForAvailiableStaff, NULL },
    { M_TABLE, { { 32, 294, 0, 18 } }, AvailableCoachTable, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 126, 20 } }, (void *) 461, Func_GoToTeamTraining },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var19, NULL },
    { EXMTP_BUTTON_IMM, { { 191, 457, 126, 20 } }, (void *) 1052, Func_HireCoach },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var19[1], NULL },
    { EXMTP_BUTTON_IMM, { { 317, 457, 126, 20 } }, (void *) 810, Func_SackCoach },
    { EXMTP_BUTTON_IMM, { { 443, 457, 126, 20 } }, (void *) 63, Func_NewContract },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, Func_FuckOff, Func_NoExit }
};
