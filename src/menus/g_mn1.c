// g_mn1.c -- the accounts of the year

#include "common.h"

static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_WeeklyBal(HOTSPOT_ITEM *HS_Ptr);
static short Func_Loan_Cash(HOTSPOT_ITEM *HS_Ptr);

/*
================
FakeEmBaby

Makes the accounts of the year agree with the balance: what the balance has more or less than they say is booked as another income or expense
================
*/
void FakeEmBaby(void)
{
    long FakeIncome;
    long FakeExpend;
    long FakePF;
    long RealPF;
    long WhatIGottaFake;
    long Temp[9];

    FakeIncome = PMW_GetCum_Income(&Temp[0], &Temp[1], &Temp[2], &Temp[3], &Temp[4], &Temp[5], &Temp[6], &Temp[7], &Temp[8],
            &Temp[9]);    // BUG: Temp[] has 9 entries
    FakeExpend = PMW_GetCum_Expend(&Temp[0], &Temp[1], &Temp[2], &Temp[3], &Temp[4], &Temp[5], &Temp[6], &Temp[7], &Temp[8],
            &Temp[9]);

    RealPF = PMW_GetBalance(ViewSquad);
    FakePF = FakeIncome - FakeExpend;
    RealPF = RealPF - Finance.StartBalance;

    if (RealPF < FakePF) {
        WhatIGottaFake = FakePF - RealPF;
        Finance.Cum_MiscOut += WhatIGottaFake;
        Finance.MiscOut += WhatIGottaFake;
        printf("\n WhatIGottaFake Minus %d", WhatIGottaFake);
    } else if (RealPF > FakePF) {
        WhatIGottaFake = RealPF - FakePF;
        Finance.Cum_MiscIn += WhatIGottaFake;
        Finance.MiscIn += WhatIGottaFake;
        printf("\n WhatIGottaFake Added %d", WhatIGottaFake);
    }
}

/*
================
Init_G_MN1

The accounts of the year: income and expenses by their kinds with the sums, the balance, and the loan with its rates or how much the club could
borrow. An amount of 0 is shown by text 125.
================
*/
void Init_G_MN1(void)
{
    static char String[28][12];
    long Temp[27];
    long TotalIncome;
    long TotalExpend;
    short i;
    long LoanAmount;
    long Value;    // our name

    if (IsItNewMenu()) {
        ViewSquad = PMW_FindHumanTeam();
        PMW_GetSquad(ViewSquad);
        Auto_SetUp_Menus(3);
        EmployButton(BUTTON_TRIANGLE, Func_Done);
        Var2[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));
        FakeEmBaby();
    }

    DoColour(3, 2);

    TotalIncome = PMW_GetCum_Income(&Temp[0], &Temp[1], &Temp[2], &Temp[3], &Temp[4], &Temp[5], &Temp[6], &Temp[7], &Temp[8],
            &Temp[9]);
    if (Temp[0] == 0) {
        sprintf(String[0], "%s", GetTextAddr(125));
    } else {
        sprintf(String[0], "%s", Number2Str(Temp[0]));
    }
    if (Temp[5] == 0) {
        sprintf(String[5], "%s", GetTextAddr(125));
    } else {
        sprintf(String[5], "%s", Number2Str(Temp[5]));
    }
    if (Temp[1] == 0) {
        sprintf(String[1], "%s", GetTextAddr(125));
    } else {
        sprintf(String[1], "%s", Number2Str(Temp[1]));
    }
    if (Temp[2] == 0) {
        sprintf(String[2], "%s", GetTextAddr(125));
    } else {
        sprintf(String[2], "%s", Number2Str(Temp[2]));
    }
    if (Temp[3] == 0) {
        sprintf(String[3], "%s", GetTextAddr(125));
    } else {
        sprintf(String[3], "%s", Number2Str(Temp[3]));
    }
    if (Temp[6] == 0) {
        sprintf(String[6], "%s", GetTextAddr(125));
    } else {
        sprintf(String[6], "%s", Number2Str(Temp[6]));
    }
    if (Temp[7] == 0) {
        sprintf(String[7], "%s", GetTextAddr(125));
    } else {
        sprintf(String[7], "%s", Number2Str(Temp[7]));
    }
    if (Temp[8] == 0) {
        sprintf(String[8], "%s", GetTextAddr(125));
    } else {
        sprintf(String[8], "%s", Number2Str(Temp[8]));
    }
    if (Temp[4] == 0) {
        sprintf(String[4], "%s", GetTextAddr(125));
    } else {
        sprintf(String[4], "%s", Number2Str(Temp[4]));
    }
    if (Temp[9] == 0) {
        sprintf(String[9], "%s", GetTextAddr(125));
    } else {
        sprintf(String[9], "%s", Number2Str(Temp[9]));
    }
    if (TotalIncome == 0) {
        sprintf(String[10], "%s", GetTextAddr(125));
    } else {
        sprintf(String[10], "%s", Number2Str(TotalIncome));
    }

    TotalExpend = PMW_GetCum_Expend(&Temp[0], &Temp[1], &Temp[2], &Temp[3], &Temp[4], &Temp[5], &Temp[6], &Temp[7], &Temp[8],
            &Temp[9]);
    if (Temp[0] == 0) {
        sprintf(String[11], "%s", GetTextAddr(125));
    } else {
        sprintf(String[11], "%s", Number2Str(Temp[0]));
    }
    if (Temp[1] == 0) {
        sprintf(String[12], "%s", GetTextAddr(125));
    } else {
        sprintf(String[12], "%s", Number2Str(Temp[1]));
    }
    if (Temp[4] == 0) {
        sprintf(String[28], "%s", GetTextAddr(125));
    } else {
        sprintf(String[28], "%s", Number2Str(Temp[4]));
    }
    if (Temp[2] == 0) {
        sprintf(String[13], "%s", GetTextAddr(125));
    } else {
        sprintf(String[13], "%s", Number2Str(Temp[2]));
    }
    if (Temp[8] == 0) {
        sprintf(String[14], "%s", GetTextAddr(125));
    } else {
        sprintf(String[14], "%s", Number2Str(Temp[8]));
    }
    if (Temp[5] == 0) {
        sprintf(String[15], "%s", GetTextAddr(125));
    } else {
        sprintf(String[15], "%s", Number2Str(Temp[5]));
    }
    if (Temp[6] == 0) {
        sprintf(String[16], "%s", GetTextAddr(125));
    } else {
        sprintf(String[16], "%s", Number2Str(Temp[6]));
    }
    if (Temp[7] == 0) {
        sprintf(String[17], "%s", GetTextAddr(125));
    } else {
        sprintf(String[17], "%s", Number2Str(Temp[7]));
    }
    if (Temp[9] == 0) {
        sprintf(String[18], "%s", GetTextAddr(125));
    } else {
        sprintf(String[18], "%s", Number2Str(Temp[9]));
    }
    if (Temp[3] == 0) {
        sprintf(String[19], "%s", GetTextAddr(125));
    } else {
        sprintf(String[19], "%s", Number2Str(Temp[3]));
    }
    if (TotalExpend == 0) {
        sprintf(String[20], "%s", GetTextAddr(125));
    } else {
        sprintf(String[20], "%s", Number2Str(TotalExpend));
    }

    Temp[4] = Finance.StartBalance;
    if (Temp[4] == 0) {
        sprintf(String[21], "%s", GetTextAddr(125));
    } else {
        sprintf(String[21], "%s", Number2Str(Temp[4]));
    }
    if (Temp[4] > 0) {
        Var1[0] = FCOL_Yellow;
    } else if (Temp[0] == 0) {    // BUG: Temp[0], which is what the players cost, not Temp[4]
        Var1[0] = FCOL_White;
    } else if (Temp[0] < 0) {
        Var1[0] = FCOL_Red;
    }

    Temp[5] = TotalIncome - TotalExpend;
    if (Temp[5] == 0) {
        sprintf(String[22], "%s", GetTextAddr(125));
    } else {
        sprintf(String[22], "%s", Number2Str(Temp[5]));
    }
    if (Temp[5] > 0) {
        Var1[1] = FCOL_Yellow;
    } else if (Temp[5] == 0) {
        Var1[1] = FCOL_White;
    } else if (Temp[5] < 0) {
        Var1[1] = FCOL_Red;
    }

    if (Finance.LoanOutstanding == 0) {
        sprintf(String[23], "%s", GetTextAddr(125));
    } else {
        sprintf(String[23], "%s", Number2Str(Finance.LoanOutstanding));
    }

    if (Finance.LoanOutstanding == 0) {
        if (PMW_GetSquadValue(PMW_FindHumanTeam()) != 0) {
            Value = PMW_GetSquadValue(PMW_FindHumanTeam()) / 100 * 30;
            if (Value > 99999999) {
                LoanAmount = 99999999;
            } else {
                LoanAmount = Value;
            }
            sprintf(String[25], "%s", Number2Str(LoanAmount));
        } else {
            sprintf(String[25], "%s", GetTextAddr(125));
        }
        Var7[0] = 974;
        Var7[1] = 1246;
    } else {
        LoanAmount = Finance.LoanTaken / Finance.LoanMonths;
        sprintf(String[25], "%s", Number2Str(LoanAmount));
        Var7[0] = 1257;
        Var7[1] = 1258;
    }

    if (PMW_GetBalance(ViewSquad) == 0) {
        sprintf(String[26], "%s", GetTextAddr(125));
    } else {
        sprintf(String[26], "%s", Number2Str(PMW_GetBalance(ViewSquad)));
    }
    if (PMW_GetBalance(ViewSquad) > 0) {
        Var1[2] = FCOL_Yellow;
    } else if (PMW_GetBalance(ViewSquad) == 0) {
        Var1[2] = FCOL_White;
    } else if (PMW_GetBalance(ViewSquad) < 0) {
        Var1[2] = FCOL_Red;
    }

    if (PMW_FindClubBudget(ViewSquad) == 0) {
        sprintf(String[27], "%s", GetTextAddr(125));
    } else {
        sprintf(String[27], "%s", Number2Str(PMW_FindClubBudget(ViewSquad)));
    }

    DoColour(3, 0);

    if (Finance.LoanOutstanding == 0) {
        sprintf(String[24], "%s", GetTextAddr(125));
    } else {
        sprintf(String[24], "%s", PMW_GetLastRepayment());
    }

    for (i = 0; i < 29; i++) {
        PCVar1[i] = String[i];    // BUG: String[] has 28 lines; String[28] lies in the text of Func_Loan_Cash()
    }
}

/*
================
Func_Done

Back to the main menu
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_WeeklyBal

Shows the accounts of the week instead
================
*/
static short Func_WeeklyBal(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_G_MN2;
    return MENU_EXIT;
}

/*
================
Func_Loan_Cash

Without a loan this opens the menu for taking one. Otherwise it pays the loan back at once, with 4 per cent on top, if the club has the money and
the player confirms it.
================
*/
static short Func_Loan_Cash(HOTSPOT_ITEM *HS_Ptr)
{
    static char str[200];
    static MachineHotspotT hotspotchecktext[3] = {
        { 392, 296, 140, 30, 248, ALIGN_CENTRE, 0, 0 },
        { 248, 296, 140, 30, 249, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };
    long repaynow;

    if (Finance.LoanOutstanding == 0) {
        MenuCameFrom = MenuOption;
        MenuOption = MENU_S_MN0;
        return MENU_EXIT;
    }

    repaynow = Finance.LoanTaken / Finance.LoanMonths * Finance.RepaymentMonthsLeft;
    repaynow = repaynow + repaynow / 100 * 4;
    if (PMW_GetBalance(ViewSquad) < repaynow) {
        DoMessageBox(GetTextAddr(1283), 0);
        return MENU_REDRAW;
    }

    DoColour(3, 1);
    sprintf(str, "%s %s", GetTextAddr(1259), Number2Str(repaynow));
    DoColour(3, 0);

    if (DoHotspotBox(str, 0, hotspotchecktext)) {
        Finance.LoanTaken = 0;
        Finance.LoanOutstanding = 0;
        Finance.RepaymentMonthsLeft = 0;

        Finance.LoanRepayment += repaynow;
        Finance.Cum_LoanRepayment += repaynow;
        Finance.LoanMonths = 0;

        PMW_ChangeBalance(ViewSquad, -repaynow);
    }

    return MENU_REDRAW;
}

MENU_ITEM Menu_G_MN1[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_G_MN1, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_SPECIAL, { { 34, 74, 278, 254 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_SPECIAL, { { 328, 74, 278, 254 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_SPECIAL, { { 32, 338, 576, 88 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1732, NULL },
    { M_TEXT_SPTR, { { 80, 21, ALIGN_LEFT, 0 } }, Var2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TEXT_IMM, { { 50, 80, ALIGN_TOPLEFT, 0 } }, (void *) 942, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 60, 104, ALIGN_TOPLEFT, 0 } }, (void *) 1375, NULL },
    { M_TEXT_PTR_CPTR, { { 295, 104, ALIGN_TOPRIGHT, 0 } }, PCVar1, NULL },
    { M_TEXT_IMM, { { 60, 124, ALIGN_TOPLEFT, 0 } }, (void *) 946, NULL },
    { M_TEXT_PTR_CPTR, { { 295, 124, ALIGN_TOPRIGHT, 0 } }, &PCVar1[5], NULL },
    { M_TEXT_IMM, { { 60, 144, ALIGN_TOPLEFT, 0 } }, (void *) 943, NULL },
    { M_TEXT_PTR_CPTR, { { 295, 144, ALIGN_TOPRIGHT, 0 } }, &PCVar1[1], NULL },
    { M_TEXT_IMM, { { 60, 164, ALIGN_TOPLEFT, 0 } }, (void *) 966, NULL },
    { M_TEXT_PTR_CPTR, { { 295, 164, ALIGN_TOPRIGHT, 0 } }, &PCVar1[9], NULL },
    { M_TEXT_IMM, { { 60, 184, ALIGN_TOPLEFT, 0 } }, (void *) 1376, NULL },
    { M_TEXT_PTR_CPTR, { { 295, 184, ALIGN_TOPRIGHT, 0 } }, &PCVar1[2], NULL },
    { M_TEXT_IMM, { { 60, 204, ALIGN_TOPLEFT, 0 } }, (void *) 1377, NULL },
    { M_TEXT_PTR_CPTR, { { 295, 204, ALIGN_TOPRIGHT, 0 } }, &PCVar1[3], NULL },
    { M_TEXT_IMM, { { 60, 224, ALIGN_TOPLEFT, 0 } }, (void *) 947, NULL },
    { M_TEXT_PTR_CPTR, { { 295, 224, ALIGN_TOPRIGHT, 0 } }, &PCVar1[6], NULL },
    { M_TEXT_IMM, { { 60, 244, ALIGN_TOPLEFT, 0 } }, (void *) 950, NULL },
    { M_TEXT_PTR_CPTR, { { 295, 244, ALIGN_TOPRIGHT, 0 } }, &PCVar1[7], NULL },
    { M_TEXT_IMM, { { 60, 264, ALIGN_TOPLEFT, 0 } }, (void *) 951, NULL },
    { M_TEXT_PTR_CPTR, { { 295, 264, ALIGN_TOPRIGHT, 0 } }, &PCVar1[8], NULL },
    { M_TEXT_IMM, { { 60, 284, ALIGN_TOPLEFT, 0 } }, (void *) 1379, NULL },
    { M_TEXT_PTR_CPTR, { { 295, 284, ALIGN_TOPRIGHT, 0 } }, &PCVar1[4], NULL },
    { M_TEXT_IMM, { { 60, 304, ALIGN_TOPLEFT, 0 } }, (void *) 1679, NULL },
    { M_TEXT_PTR_CPTR, { { 295, 304, ALIGN_TOPRIGHT, 0 } }, &PCVar1[10], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 340, 80, ALIGN_TOPLEFT, 0 } }, (void *) 1678, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 350, 104, ALIGN_TOPLEFT, 0 } }, (void *) 1382, NULL },
    { M_TEXT_PTR_CPTR, { { 580, 104, ALIGN_TOPRIGHT, 0 } }, &PCVar1[11], NULL },
    { M_TEXT_IMM, { { 350, 124, ALIGN_TOPLEFT, 0 } }, (void *) 952, NULL },
    { M_TEXT_PTR_CPTR, { { 580, 124, ALIGN_TOPRIGHT, 0 } }, &PCVar1[12], NULL },
    { M_TEXT_IMM, { { 350, 144, ALIGN_TOPLEFT, 0 } }, (void *) 570, NULL },
    { M_TEXT_PTR_CPTR, { { 580, 144, ALIGN_TOPRIGHT, 0 } }, &PCVar1[28], NULL },
    { M_TEXT_IMM, { { 350, 164, ALIGN_TOPLEFT, 0 } }, (void *) 1680, NULL },
    { M_TEXT_PTR_CPTR, { { 580, 164, ALIGN_TOPRIGHT, 0 } }, &PCVar1[13], NULL },
    { M_TEXT_IMM, { { 350, 184, ALIGN_TOPLEFT, 0 } }, (void *) 957, NULL },
    { M_TEXT_PTR_CPTR, { { 580, 184, ALIGN_TOPRIGHT, 0 } }, &PCVar1[14], NULL },
    { M_TEXT_IMM, { { 350, 204, ALIGN_TOPLEFT, 0 } }, (void *) 960, NULL },
    { M_TEXT_PTR_CPTR, { { 580, 204, ALIGN_TOPRIGHT, 0 } }, &PCVar1[15], NULL },
    { M_TEXT_IMM, { { 350, 224, ALIGN_TOPLEFT, 0 } }, (void *) 961, NULL },
    { M_TEXT_PTR_CPTR, { { 580, 224, ALIGN_TOPRIGHT, 0 } }, &PCVar1[16], NULL },
    { M_TEXT_IMM, { { 350, 244, ALIGN_TOPLEFT, 0 } }, (void *) 962, NULL },
    { M_TEXT_PTR_CPTR, { { 580, 244, ALIGN_TOPRIGHT, 0 } }, &PCVar1[17], NULL },
    { M_TEXT_IMM, { { 350, 264, ALIGN_TOPLEFT, 0 } }, (void *) 964, NULL },
    { M_TEXT_PTR_CPTR, { { 580, 264, ALIGN_TOPRIGHT, 0 } }, &PCVar1[18], NULL },
    { M_TEXT_IMM, { { 350, 284, ALIGN_TOPLEFT, 0 } }, (void *) 1379, NULL },
    { M_TEXT_PTR_CPTR, { { 580, 284, ALIGN_TOPRIGHT, 0 } }, &PCVar1[19], NULL },
    { M_TEXT_IMM, { { 350, 304, ALIGN_TOPLEFT, 0 } }, (void *) 1679, NULL },
    { M_TEXT_PTR_CPTR, { { 580, 304, ALIGN_TOPRIGHT, 0 } }, &PCVar1[20], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 50, 344, ALIGN_TOPLEFT, 0 } }, (void *) 939, NULL },
    { M_TEXT_PTR_CPTR, { { 300, 344, ALIGN_TOPRIGHT, 0 } }, &PCVar1[23], NULL },
    { M_TEXT_IMM, { { 50, 364, ALIGN_TOPLEFT, 0 } }, (void *) 2498, NULL },
    { M_TEXT_PTR_CPTR, { { 300, 364, ALIGN_TOPRIGHT, 0 } }, &PCVar1[24], NULL },
    { M_TEXT_SPTR, { { 50, 384, ALIGN_TOPLEFT, 0 } }, Var7, NULL },
    { M_TEXT_PTR_CPTR, { { 300, 384, ALIGN_TOPRIGHT, 0 } }, &PCVar1[25], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 340, 344, ALIGN_TOPLEFT, 0 } }, (void *) 2438, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var1, NULL },
    { M_TEXT_PTR_CPTR, { { 585, 344, ALIGN_TOPRIGHT, 0 } }, &PCVar1[21], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 340, 364, ALIGN_TOPLEFT, 0 } }, (void *) 2439, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[1], NULL },
    { M_TEXT_PTR_CPTR, { { 585, 364, ALIGN_TOPRIGHT, 0 } }, &PCVar1[22], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 340, 384, ALIGN_TOPLEFT, 0 } }, (void *) 259, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[2], NULL },
    { M_TEXT_PTR_CPTR, { { 585, 384, ALIGN_TOPRIGHT, 0 } }, &PCVar1[26], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 340, 404, ALIGN_TOPLEFT, 0 } }, (void *) 260, NULL },
    { M_TEXT_PTR_CPTR, { { 585, 404, ALIGN_TOPRIGHT, 0 } }, &PCVar1[27], NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) -1, Func_Loan_Cash },
    { M_TEXT_SPTR, { { 191, 467, ALIGN_CENTRE, 0 } }, &Var7[1], NULL },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) 1733, Func_WeeklyBal },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
