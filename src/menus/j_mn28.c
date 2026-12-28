// j_mn28.c -- the medical centre: who is injured, who isn't fit, and what is done about it

#include "common.h"

static short Func_FatScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_FatScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_GoToTeamTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_GoToStaffAppointments(HOTSPOT_ITEM *HS_Ptr);
static short Func_InjScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_InjScrollDown(HOTSPOT_ITEM *HS_Ptr);
static void Func_FuckOff(void);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void DrawShadedBackground(short start_x, short start_y, short width, short height, short tabrow);

static short J28_MenuCameFrom = -1;
static short InjScroll = 0;
static short FatScroll = 0;
static char PString1[5][40];
static char PString2[5][40];
static short Crocks[32];
static short FatBastards[32];
static short NumCrocks;
static short NumFatBastards;
static CoachInfoT *Physio;
static CoachInfoT *Dietician;

static MENU_ITEM CrocksTable[];
static MENU_ITEM FatBastardsTable[];

/*
================
Init_J_MN28

The injured players with what they have, for how long and how the treatment goes, and below them the players who aren't fit, with their diets. Five of
each are in sight. The names of the physiotherapist and the dietician stand above the lists.
================
*/
void Init_J_MN28(void)
{
    short plr;
    short i;
    short injury;
    short weeks;    // our name
    short status;    // our name

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Done);

        if (J28_MenuCameFrom == -1) {
            switch (MenuCameFrom) {
            case MENU_J_MN6:
            case MENU_J_MN21:
                J28_MenuCameFrom = MenuCameFrom;
                break;

            default:
                J28_MenuCameFrom = MENU_A_MN1;
                break;
            }
        }

        PMW_GetSquad(ViewSquad);
        NumCrocks = 0;
        NumFatBastards = 0;
        InjScroll = 0;
        FatScroll = 0;

        for (plr = 0; plr < 32; plr++) {
            if (Squad[plr] >= 0) {
                if (PMW_GetInjuryFlag(Squad[plr]) == 1) {
                    injury = PMW_InjuryType(Squad[plr]);
                } else {
                    injury = 0;
                }

                PMW_GetFitness(Squad[plr]);    // nothing uses the result

                if (injury > 0 || GetPhysioReportFlag(Squad[plr]) > 0) {
                    Crocks[NumCrocks] = Squad[plr];
                    NumCrocks++;
                } else if (FitnessProblem(Squad[plr]) || PMW_GetFitness(Squad[plr]) <= 80) {
                    FatBastards[NumFatBastards] = Squad[plr];
                    NumFatBastards++;
                }
            }
        }
    }

    Physio = GetCoachFromStaffIndex(PHYSIOTHERAPIST);
    Dietician = GetCoachFromStaffIndex(DIETICIAN);

    for (i = 0; i < 32; i++) {
        PCVar1[i] = GetTextAddr(-1);
        PCVar2[i] = GetTextAddr(-1);
        PCVar3[i] = GetTextAddr(-1);
        Var1[i] = -1;
        Var2[i] = FCOL_White;
        Var3[i] = -32768;
        Var4[i] = -1;
        Var5[i] = -1;
        Var6[i] = -32768;
        Var7[i] = -1;
        Var8[i] = 0;
        Var9[i] = -32768;
        Var10[i] = -1;
    }

    for (i = 0; i < 5; i++) {
        PString1[i][0] = '\0';
    }

    for (i = 0; i < 5; i++) {
        PString2[i][0] = '\0';
    }

    for (plr = 0; plr < 32; plr++) {
        for (i = 0; i < 2; i++) {
            PlayerNameBuffer[i][plr][0] = '\0';    // BUG: there are 16 names for each of the two lists
        }
    }

    for (i = 0; i < 7; i++) {
        CoachNameBuffer1[i][0] = '\0';
    }

    for (plr = 0; plr < NumCrocks && plr < 5; plr++) {
        i = plr + InjScroll;
        sprintf(PlayerNameBuffer[0][plr], "%s", PMW_GetPlayerNameStr(Crocks[i]));
        PCVar1[plr] = PlayerNameBuffer[0][plr];

        weeks = PMW_GetInjuryTime(Crocks[i]);
        if (weeks < 26) {
            Var3[plr] = weeks;
            Var4[plr] = 2479;
        } else {
            Var5[plr] = 1178;
        }

        injury = PMW_InjuryType(Crocks[i]);
        if (injury > 0) {
            sprintf(PString1[plr], "%s", GetTextAddr(injury + 200));
        }
        PCVar1[plr + 5] = PString1[plr];

        status = GetInjuryStatus(Crocks[i]);
        i = plr + 5;

        // BUG: PString1 has five lines, so this text goes to the one of PString2 that gets the diet of a player below
        switch (status) {
        case 1:
            sprintf(PString1[i], "%s", GetTextAddr(2490));
            break;

        case 2:
            sprintf(PString1[i], "%s", GetTextAddr(2491));
            break;

        case 3:
            sprintf(PString1[i], "%s", GetTextAddr(2492));
            break;

        case 4:
            sprintf(PString1[i], "%s", GetTextAddr(2493));
            break;

        case 5:
            sprintf(PString1[i], "%s", GetTextAddr(2494));
            break;

        case 7:
            sprintf(PString1[i], "%s", GetTextAddr(2495));
            break;

        case 6:
            sprintf(PString1[i], "%s", GetTextAddr(2496));
            break;
        }
        PCVar1[plr + 10] = PString1[i];
    }

    for (plr = 0; plr < NumFatBastards && plr < 5; plr++) {
        i = plr + FatScroll;
        sprintf(PlayerNameBuffer[1][plr], "%s", PMW_GetPlayerNameStr(FatBastards[i]));
        PCVar2[plr] = PlayerNameBuffer[1][plr];
        sprintf(PString2[plr], "%s", GetTextAddr(GetDietReportText(FatBastards[i])));
        Var9[plr] = PMW_GetFitness(FatBastards[i]);
        Var10[plr] = 620;
        if (FitnessProblem(FatBastards[i])) {
            Var6[plr] = GetApproxDietWks(FatBastards[i]);
            Var7[plr] = 2479;
        }
        PCVar2[plr + 5] = PString2[plr];
    }

    if (!Physio) {
        PCVar3[0] = GetTextAddr(1451);
        Var2[0] = FCOL_Highlight;
    } else {
        sprintf(CoachNameBuffer1[0], "%c.%s", GetCoachInitial(Physio), GetCoachSurname(Physio));
        PCVar3[0] = CoachNameBuffer1[0];
    }

    if (!Dietician) {
        PCVar3[1] = GetTextAddr(1452);
        Var2[1] = FCOL_Highlight;
    } else {
        sprintf(CoachNameBuffer1[1], "%c.%s", GetCoachInitial(Dietician), GetCoachSurname(Dietician));
        PCVar3[1] = CoachNameBuffer1[1];
    }

    if (NumCrocks == 0) {
        Var1[0] = 1449;
    } else if (NumCrocks > 5) {
        Var8[0] = 32;
    }

    if (NumFatBastards == 0) {
        Var1[1] = 1450;
    } else if (NumFatBastards > 5) {
        Var8[1] = 32;
    }
}

/*
================
Func_GoToTeamTraining

On to the training of the team
================
*/
static short Func_GoToTeamTraining(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_J_MN6;
    MenuCameFrom = MENU_A_MN1;
    J28_MenuCameFrom = -1;
    return MENU_EXIT;
}

/*
================
Func_GoToStaffAppointments

On to the coaches and the medical staff
================
*/
static short Func_GoToStaffAppointments(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_J_MN4;
    MenuCameFrom = MENU_A_MN1;
    J28_MenuCameFrom = -1;
    return MENU_EXIT;
}

/*
================
Func_InjScrollUp

One line further down in the list of the injured
================
*/
static short Func_InjScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (InjScroll < NumCrocks - 5) {
        InjScroll++;
    }
    return MENU_REDRAW;
}

/*
================
Func_InjScrollDown

One line back up in the list of the injured
================
*/
static short Func_InjScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (InjScroll > 0) {
        InjScroll--;
    }
    return MENU_REDRAW;
}

/*
================
Func_FatScrollUp

One line further down in the list of those who aren't fit
================
*/
static short Func_FatScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (FatScroll < NumFatBastards - 5) {
        FatScroll++;
    }
    return MENU_REDRAW;
}

/*
================
Func_FatScrollDown

One line back up in the list of those who aren't fit
================
*/
static short Func_FatScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (FatScroll > 0) {
        FatScroll--;
    }
    return MENU_REDRAW;
}

/*
================
Func_FuckOff

Called when the menu is left. Only the screens of training, staff and coaches learn from MenuCameFrom which menu was there before.
================
*/
static void Func_FuckOff(void)
{
    switch (MenuOption) {
    case MENU_J_MN6:
    case MENU_J_MN4:
    case MENU_J_MN21:
        break;

    default:
        MenuCameFrom = MENU_A_MN1;
        break;
    }

    J28_MenuCameFrom = -1;
}

/*
================
Func_Done

Back to the menu that was there before
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    if (J28_MenuCameFrom != -1) {
        MenuOption = J28_MenuCameFrom;
    } else if (MenuCameFrom != J28_MenuCameFrom) {
        MenuOption = MenuCameFrom;
    } else {
        MenuOption = MENU_A_MN1;
    }
    J28_MenuCameFrom = -1;
    return MENU_EXIT;
}

/*
================
DrawShadedBackground

The bars behind the two lists and their dark headings. None of the parameters is used.
================
*/
static void DrawShadedBackground(short start_x, short start_y, short width, short height, short tabrow)
{
    short bar_no;

    for (bar_no = 0; bar_no < 5; bar_no++) {
        TableShadedBarSpecial(32, 94 + bar_no * 24, 576, 24, bar_no);
    }

    for (bar_no = 0; bar_no < 5; bar_no++) {
        TableShadedBarSpecial(32, 244 + bar_no * 24, 576, 24, bar_no);
    }

    DoTransFill(32, 68, 576, 24, 75);
    DoTransFill(32, 218, 576, 24, 75);
}

static MENU_ITEM CrocksTable[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 10, 0, ALIGN_LEFT, 4 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 170, 0, ALIGN_LEFT, 4 } }, &PCVar1[5], NULL },
    { M_NUMBER_SPTR, { { 300, 0, ALIGN_RIGHT, 2 } }, Var3, NULL },
    { M_TEXT_SPTR, { { 304, 0, ALIGN_LEFT, 2 } }, Var4, NULL },
    { M_TEXT_SPTR, { { 284, 0, ALIGN_LEFT, 2 } }, Var5, NULL },
    { M_TEXT_PTR_CPTR, { { 360, 0, ALIGN_LEFT, 4 } }, &PCVar1[10], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM FatBastardsTable[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 10, 0, ALIGN_LEFT, 4 } }, PCVar2, NULL },
    { M_NUMBER_SPTR, { { 194, 0, ALIGN_RIGHT, 2 } }, Var9, NULL },
    { M_TEXT_SPTR, { { 198, 0, ALIGN_LEFT, 2 } }, Var10, NULL },
    { M_NUMBER_SPTR, { { 300, 0, ALIGN_RIGHT, 2 } }, Var6, NULL },
    { M_TEXT_SPTR, { { 304, 0, ALIGN_LEFT, 2 } }, Var7, NULL },
    { M_TEXT_PTR_CPTR, { { 360, 0, ALIGN_LEFT, 4 } }, &PCVar2[5], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, Func_NoExit }
};

MENU_ITEM Menu_J_MN28[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_J_MN28, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DrawShadedBackground, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 36, ALIGN_CENTRE, 0 } }, (void *) 976, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 42, 80, ALIGN_LEFT, 0 } }, (void *) 416, NULL },
    { M_TEXT_IMM, { { 42, 230, ALIGN_LEFT, 0 } }, (void *) 418, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 80, ALIGN_CENTRE, 4 } }, PCVar3, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[1], NULL },
    { M_TEXT_PTR_CPTR, { { 320, 230, ALIGN_CENTRE, 4 } }, &PCVar3[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 320, 154, ALIGN_CENTRE, 2 } }, Var1, NULL },
    { M_TEXT_SPTR, { { 320, 304, ALIGN_CENTRE, 2 } }, &Var1[1], NULL },
    { M_TABLE, { { 32, 106, 5, 24 } }, CrocksTable, NULL },
    { M_TABLE, { { 32, 256, 5, 24 } }, FatBastardsTable, NULL },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_ScrollUpDown, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_InjScrollDown },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_InjScrollUp },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 169, 30 } }, (void *) 461, Func_GoToTeamTraining },
    { EXMTP_BUTTON_IMM, { { 407, 457, 169, 30 } }, (void *) 79, Func_GoToStaffAppointments },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_Triangle, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, Func_FuckOff, Func_NoExit }
};
