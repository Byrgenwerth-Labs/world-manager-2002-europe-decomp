// s_mn0.c -- a loan for the club

#include "common.h"

static short LoanUpDown(HOTSPOT_ITEM *HS_Ptr, long Number);
static short Func_10_Mill(HOTSPOT_ITEM *HS_Ptr);
static short Func_1_Mill(HOTSPOT_ITEM *HS_Ptr);
static short Func_100_Thou(HOTSPOT_ITEM *HS_Ptr);
static short Func_10_Thou(HOTSPOT_ITEM *HS_Ptr);
static short Func_1_Thou(HOTSPOT_ITEM *HS_Ptr);
static short Func_Month12(HOTSPOT_ITEM *HS_Ptr);
static short Func_Month24(HOTSPOT_ITEM *HS_Ptr);
static short Func_Month36(HOTSPOT_ITEM *HS_Ptr);
static short Func_Month48(HOTSPOT_ITEM *HS_Ptr);
static short Func_Month60(HOTSPOT_ITEM *HS_Ptr);
static short Func_AcceptLoan(HOTSPOT_ITEM *HS_Ptr);
static short Func_RejectLoan(HOTSPOT_ITEM *HS_Ptr);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);

static long SetLoan;
static short Howlong;

/*
================
CalLoanInfo

The monthly rate and the sum of all rates as texts. There is no interest, and nothing goes into loanrate[].
================
*/
void CalLoanInfo(char *loanrate, char *loanmonthly, char *totalrepayment)
{
    long monthly;

    monthly = SetLoan;
    if (Howlong) {
        // nothing under this test in the release
    }

    DoColour(3, 1);
    sprintf(totalrepayment, "%s", Number2Str(monthly));
    monthly = monthly / Howlong;
    sprintf(loanmonthly, "%s", Number2Str(monthly));
    DoColour(3, 0);
}

/*
================
Init_S_MN0

A loan for the club: its amount, of which Var2[] has the digits, and for how many months. The club can borrow 30 percent of what its players are
worth, but less than 100 million.
================
*/
void Init_S_MN0(void)
{
    static char loanrate[10];
    static char loanmonthly[20];
    static char totalrepayment[100];
    static char loanlimit[100];
    short i;

    if (IsItNewMenu()) {
        PMW_GetSquad(ViewSquad);
        Auto_SetUp_Menus(3);

        if (PMW_GetNationBase() == 0 || PMW_GetNationBase() == 1) {
            Var1[0] = 53;
        } else {
            Var1[0] = 2780;
        }

        SetLoan = PMW_GetSquadValue(PMW_FindHumanTeam()) / 100 * 30;
        if (SetLoan > 99999999) {
            SetLoan = 99999999;
        }

        DoColour(3, 1);
        sprintf(loanlimit, "%s", Number2Str(SetLoan));
        PCVar1[3] = loanlimit;
        Var7[0] = 836;
        DoColour(3, 0);

        EmployButton(BUTTON_TRIANGLE, Func_Back);
        Howlong = 12;
        Var4[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));
    }

    Var2[7] = SetLoan % 10;
    Var2[6] = SetLoan % 100 / 10;
    Var2[5] = SetLoan % 1000 / 100;
    Var2[4] = SetLoan % 10000 / 1000;
    Var2[3] = SetLoan % 100000 / 10000;
    Var2[2] = SetLoan % 1000000 / 100000;
    Var2[1] = SetLoan % 10000000 / 1000000;
    Var2[0] = SetLoan % 100000000 / 10000000;

    CalLoanInfo(loanrate, loanmonthly, totalrepayment);
    PCVar1[0] = loanrate;
    PCVar1[1] = loanmonthly;
    PCVar1[2] = totalrepayment;
    Var3[0] = 1242;
    Var3[1] = 1243;
    Var3[2] = 1244;

    Var5[0] = 1248;
    Var5[1] = 1249;
    Var5[2] = 1250;
    Var5[3] = 1251;
    Var5[4] = 1252;

    for (i = 0; i < 5; i++) {
        Var6[i] = FCOL_White;
    }
    if (Howlong == 12) {
        Var6[0] = FCOL_Highlight;
    } else if (Howlong == 24) {
        Var6[1] = FCOL_Highlight;
    } else if (Howlong == 36) {
        Var6[2] = FCOL_Highlight;
    } else if (Howlong == 48) {
        Var6[3] = FCOL_Highlight;
    } else {
        Var6[4] = FCOL_Highlight;
    }
}

/*
================
LoanUpDown

The circle or a click adds Number to the loan. The square takes it away, and when nothing is left to take the digit becomes 9.
================
*/
static short LoanUpDown(HOTSPOT_ITEM *HS_Ptr, long Number)
{
    long Btns;
    long val;
    long max;

    Btns = GetHotspotButtons();
    val = SetLoan;
    max = PMW_GetSquadValue(PMW_FindHumanTeam()) / 100 * 30;

    if ((DoAllMouseButtons() & BUTTON_CIRCLE) || (Btns & 1)) {
        val += Number;
        if (val > max) {
            val = max;
        }
    } else if (DoAllMouseButtons() & BUTTON_SQUARE) {
        if (val - Number < 0) {
            val += Number * 9;
        } else {
            val -= Number;
        }
    }

    if (val > max) {
        static char str[200];

        sprintf(str, "%s", GetTextAddr(1253));
        printf("%s\n", str);
        DoColour(3, 1);
        strcat(str, Number2Str(max));
        printf("%s\n", str);
        DoColour(3, 0);
        DoMessageBox(str, 0);
        return MENU_REDRAW;
    }

    SetLoan = val;
    return MENU_REDRAW;
}

/*
================
Func_10_Mill

Changes the loan by 10,000,000
================
*/
static short Func_10_Mill(HOTSPOT_ITEM *HS_Ptr)
{
    return LoanUpDown(HS_Ptr, 10000000);
}

/*
================
Func_1_Mill

Changes the loan by 1,000,000
================
*/
static short Func_1_Mill(HOTSPOT_ITEM *HS_Ptr)
{
    return LoanUpDown(HS_Ptr, 1000000);
}

/*
================
Func_100_Thou

Changes the loan by 100,000
================
*/
static short Func_100_Thou(HOTSPOT_ITEM *HS_Ptr)
{
    return LoanUpDown(HS_Ptr, 100000);
}

/*
================
Func_10_Thou

Changes the loan by 10,000
================
*/
static short Func_10_Thou(HOTSPOT_ITEM *HS_Ptr)
{
    return LoanUpDown(HS_Ptr, 10000);
}

/*
================
Func_1_Thou

Changes the loan by 1,000
================
*/
static short Func_1_Thou(HOTSPOT_ITEM *HS_Ptr)
{
    return LoanUpDown(HS_Ptr, 1000);
}

/*
================
Func_Month12

To be paid back in one year
================
*/
static short Func_Month12(HOTSPOT_ITEM *HS_Ptr)
{
    Howlong = 12;
    return MENU_REDRAW;
}

/*
================
Func_Month24

To be paid back in two years
================
*/
static short Func_Month24(HOTSPOT_ITEM *HS_Ptr)
{
    Howlong = 24;
    return MENU_REDRAW;
}

/*
================
Func_Month36

To be paid back in three years
================
*/
static short Func_Month36(HOTSPOT_ITEM *HS_Ptr)
{
    Howlong = 36;
    return MENU_REDRAW;
}

/*
================
Func_Month48

To be paid back in four years
================
*/
static short Func_Month48(HOTSPOT_ITEM *HS_Ptr)
{
    Howlong = 48;
    return MENU_REDRAW;
}

/*
================
Func_Month60

To be paid back in five years
================
*/
static short Func_Month60(HOTSPOT_ITEM *HS_Ptr)
{
    Howlong = 60;
    return MENU_REDRAW;
}

/*
================
Func_AcceptLoan

Takes the loan when the question is answered with yes
================
*/
static short Func_AcceptLoan(HOTSPOT_ITEM *HS_Ptr)
{
    static MachineHotspotT hotspotchecktext[3] = {
        { 392, 296, 140, 30, 248, ALIGN_CENTRE, 0, 0 },
        { 248, 296, 140, 30, 249, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };

    if (!DoHotspotBox(GetTextAddr(1256), 0, hotspotchecktext)) {
        return MENU_REDRAW;
    }

    Finance.LoanTaken = SetLoan;
    Finance.Cum_LoanTaken += SetLoan;
    Finance.WeeklyLoanTaken = SetLoan;
    Finance.LoanOutstanding = SetLoan;
    Finance.RepaymentMonthsLeft = Howlong;
    Finance.LoanRepayment = 0;
    Finance.Cum_LoanRepayment = 0;
    Finance.LoanMonths = Howlong;
    PMW_ChangeBalance(ViewSquad, SetLoan);

    MenuCameFrom = MenuOption;
    MenuOption = MENU_G_MN1;
    return MENU_EXIT;
}

/*
================
Func_RejectLoan

Back to the accounts without a loan
================
*/
static short Func_RejectLoan(HOTSPOT_ITEM *HS_Ptr)
{
    MenuCameFrom = MenuOption;
    MenuOption = MENU_G_MN1;
    return MENU_EXIT;
}

/*
================
Func_Back

Back to the accounts of the year
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_G_MN1;
    return MENU_EXIT;
}

MENU_ITEM Menu_S_MN0[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_S_MN0, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1246, NULL },
    { M_TEXT_SPTR, { { 80, 21, ALIGN_LEFT, 2 } }, Var4, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 110, ALIGN_CENTRE, 0 } }, (void *) 1245, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_ICON_SPTR, { { 320, 150, ALIGN_CENTRE, 0 } }, Var1, NULL },
    { M_NUMBER_SPTR, { { 232, 148, ALIGN_CENTRE, 0 } }, Var2, NULL },
    { M_NUMBER_SPTR, { { 261, 148, ALIGN_CENTRE, 0 } }, &Var2[1], NULL },
    { M_NUMBER_SPTR, { { 290, 148, ALIGN_CENTRE, 0 } }, &Var2[2], NULL },
    { M_NUMBER_SPTR, { { 319, 148, ALIGN_CENTRE, 0 } }, &Var2[3], NULL },
    { M_NUMBER_SPTR, { { 348, 148, ALIGN_CENTRE, 0 } }, &Var2[4], NULL },
    { M_NUMBER_SPTR, { { 377, 148, ALIGN_CENTRE, 0 } }, &Var2[5], NULL },
    { M_NUMBER_SPTR, { { 406, 148, ALIGN_CENTRE, 0 } }, &Var2[6], NULL },
    { M_NUMBER_SPTR, { { 435, 148, ALIGN_CENTRE, 0 } }, &Var2[7], NULL },
    { M_HOTSPOT, { { 222, 138, 20, 20 } }, (void *) -1, Func_10_Mill },
    { M_HOTSPOT, { { 251, 138, 20, 20 } }, (void *) -1, Func_1_Mill },
    { M_HOTSPOT, { { 280, 138, 20, 20 } }, (void *) -1, Func_100_Thou },
    { M_HOTSPOT, { { 309, 138, 20, 20 } }, (void *) -1, Func_10_Thou },
    { M_HOTSPOT, { { 338, 138, 20, 20 } }, (void *) -1, Func_1_Thou },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 200, ALIGN_CENTRE, 0 } }, (void *) 1247, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var6, NULL },
    { EXMTP_BUTTON_LPTR, { { 182, 230, 40, 20 } }, Var5, Func_Month12 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var6[1], NULL },
    { EXMTP_BUTTON_LPTR, { { 240, 230, 40, 20 } }, &Var5[1], Func_Month24 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var6[2], NULL },
    { EXMTP_BUTTON_LPTR, { { 298, 230, 40, 20 } }, &Var5[2], Func_Month36 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var6[3], NULL },
    { EXMTP_BUTTON_LPTR, { { 356, 230, 40, 20 } }, &Var5[3], Func_Month48 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var6[4], NULL },
    { EXMTP_BUTTON_LPTR, { { 414, 230, 40, 20 } }, &Var5[4], Func_Month60 },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 98, 294, 444, 92 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_SPTR, { { 110, 302, ALIGN_TOPLEFT, 0 } }, Var7, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 110, 322, ALIGN_TOPLEFT, 0 } }, Var3, NULL },
    { M_TEXT_SPTR, { { 110, 342, ALIGN_TOPLEFT, 0 } }, &Var3[1], NULL },
    { M_TEXT_SPTR, { { 110, 362, ALIGN_TOPLEFT, 0 } }, &Var3[2], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_PTR_CPTR, { { 530, 302, ALIGN_TOPRIGHT, 0 } }, &PCVar1[3], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 530, 322, ALIGN_TOPRIGHT, 0 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 530, 342, ALIGN_TOPRIGHT, 0 } }, &PCVar1[1], NULL },
    { M_TEXT_PTR_CPTR, { { 530, 362, ALIGN_TOPRIGHT, 0 } }, &PCVar1[2], NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) -1, Func_AcceptLoan },
    { M_TEXT_IMM, { { 191, 462, ALIGN_TOP, 0 } }, (void *) 1254, NULL },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) -1, Func_RejectLoan },
    { M_TEXT_IMM, { { 444, 467, ALIGN_CENTRE, 0 } }, (void *) 1255, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
