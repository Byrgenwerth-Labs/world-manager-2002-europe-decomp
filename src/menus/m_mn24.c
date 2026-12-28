// m_mn24.c -- the list of past transfers

#include "common.h"

static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_Scroll_Up(HOTSPOT_ITEM *HS_Ptr);
static short Func_Scroll_Down(HOTSPOT_ITEM *HS_Ptr);

static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };
static MENU_ITEM ScrollTable[] = {
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_Scroll_Up },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_Scroll_Down },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static short ScrollBase;
static char DateString[17][20];
static short Rows;
static short Counter;
static short numbercount;
static long OrderList[50];
static short TempCount;

/*
================
Init_M_MN24

Sets up the list of past transfers, the latest at the top: 17 lines with the player, the two clubs, the price and the day. Without any the table is
left out, and a text says so.
================
*/
void Init_M_MN24(void)
{
    PastTransfersT *Past;
    short i;
    short HaveIReachedTheEnd;

    if (IsItNewMenu()) {
        ScrollBase = 0;
        Auto_SetUp_Menus(2);
        for (i = 0, Counter = 0; i < 50; i++) {
            Past = PMW_GetPastTransferInfo(i);

            if (Past->ClubFrom != Past->ClubTo || Past->ClubFrom != -1) {
                Counter++;
            } else {
                break;
            }
        }

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_Scroll_Up);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_Scroll_Down);
        EmployButton(BUTTON_TRIANGLE, Func_Back);
    }

    for (i = Counter - 1, TempCount = 0; i >= 0; i--) {
        OrderList[TempCount] = i;
        TempCount++;
    }

    for (i = TempCount; i < 50; i++) {
        OrderList[i] = -1;
    }
    Rows = 0;

    HaveIReachedTheEnd = 0;
    if (PastTransfers[49].Player != -1) {
        HaveIReachedTheEnd = NoOfPastTransfers;
    }
    for (i = 0; i < 17; i++) {
        LVar1[i] = 0x80000000;
        Var1[i] = -32768;
        Var2[i] = -32768;
        Var3[i] = -32768;
        Var4[i] = -32768;
        Var5[i] = -32768;
        Var6[i] = -32768;
        PCVar1[i] = GetTextAddr(-1);
    }

    for (i = 0; i < 17; i++) {
        if (PMW_GetPastTransferInfo((OrderList[i + ScrollBase] + HaveIReachedTheEnd) % 50)->ClubTo != -1 &&
                (OrderList[i + ScrollBase] + HaveIReachedTheEnd) % 50 != -1) {
            Past = PMW_GetPastTransferInfo((OrderList[i + ScrollBase] + HaveIReachedTheEnd) % 50);

            Var1[Rows] = Past->Player;

            if (Past->ClubTo == -1) {
                Var2[Rows] = -1;
            } else if (GetClubReputation(Past->ClubTo) != 0) {
                Var2[Rows] = PMW_GetTeamNameNo(PMW_GetTeamNo(Past->ClubTo));
            } else {
                Var2[Rows] = 789;
            }
            if (Past->ClubFrom == -1) {
                Var3[Rows] = -1;
            } else if (GetClubReputation(Past->ClubFrom) != 0) {
                Var3[Rows] = PMW_GetTeamNameNo(PMW_GetTeamNo(Past->ClubFrom));
            } else {
                Var3[Rows] = 789;
            }

            if (Past->ClubFrom != -1) {
                LVar1[Rows] = Past->Price;
                Var4[Rows] = Past->Day;

                Var5[Rows] = Past->Month + 1;
                Var6[Rows] = Past->Year;

                sprintf(DateString[Rows], "%02d/%02d/%04d", Var4[Rows], Var5[Rows], Var6[Rows]);

                PCVar1[Rows] = DateString[Rows];
            } else {
                LVar1[Rows] = 0x80000000;
                Var1[Rows] = -32768;
                Var2[Rows] = -32768;
                Var3[Rows] = -32768;
                Var4[Rows] = -32768;
                Var5[Rows] = -32768;
                Var6[Rows] = -32768;
                PCVar1[Rows] = GetTextAddr(-1);
            }

            Rows++;
        } else {
            printf("\ndodgenumber==%d\n", (OrderList[i + ScrollBase] + HaveIReachedTheEnd) % 50);
        }

        if (Rows >= 17) {
            break;
        }
    }
    for (i = Rows; i < 17; i++) {
        // BUG: empties the same line each time, not line i
        LVar1[Rows] = 0x80000000;
        Var1[Rows] = -32768;
        Var2[Rows] = -32768;
        Var3[Rows] = -32768;
        Var4[Rows] = -32768;
        Var5[Rows] = -32768;
        Var6[Rows] = -32768;
    }

    if (Rows == 0) {
        TablePtr1 = BlankTable;
        Var7[0] = -1;
        Var7[1] = -1;
        Var7[2] = -1;
        Var7[3] = -1;
        Var7[4] = 2626;
    } else {
        TablePtr1 = ScrollTable;
        Var7[0] = 793;
        Var7[1] = 794;
        Var7[2] = 241;
        Var7[3] = 792;
        Var7[4] = -1;
    }

    SetMenuTableRows(Rows);
}

/*
================
Func_Back
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_Scroll_Up

17 lines up the list
================
*/
static short Func_Scroll_Up(HOTSPOT_ITEM *HS_Ptr)
{
    ScrollBase -= 17;
    if (ScrollBase < 0) {
        ScrollBase = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_Scroll_Down

17 lines down the list, as long as it goes on
================
*/
static short Func_Scroll_Down(HOTSPOT_ITEM *HS_Ptr)
{
    ScrollBase += 17;
    if (Counter < ScrollBase + 17) {
        ScrollBase = Counter - 17;
    }
    if (ScrollBase <= 0) {
        ScrollBase = 0;
    }

    return MENU_REDRAW;
}

/*
================
GoodbyeFromM_MN24

Does nothing
================
*/
void GoodbyeFromM_MN24(void)
{
}

static MENU_ITEM Menu_Tab1[] = {
    { M_SPECIAL, { { 0, 0, 588, 20 } }, TableShadedBarSpecial, NULL },
    { M_PANELTYPE8_SPTR, { { 0, 0, 0, 2 } }, Var1, NULL },
    { M_SPECIAL, { { 0, 0, 152, 20 } }, DrawPlayerNonPanel_Special, NULL },
    { EXMTP_BUTTON_IMM, { { 154, 0, 152, 20 } }, (void *) -1, NULL },
    { M_TEXT_SPTR, { { 158, 2, ALIGN_TOPLEFT, 2 } }, Var2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { EXMTP_BUTTON_IMM, { { 308, 0, 152, 20 } }, (void *) -1, NULL },
    { M_TEXT_SPTR, { { 312, 2, ALIGN_TOPLEFT, 2 } }, Var3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 0x2, NULL },
    { M_NUMBER_LPTR, { { 506, 2, ALIGN_TOPRIGHT, 8 } }, LVar1, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_PTR_CPTR, { { 586, 2, ALIGN_TOPRIGHT, 4 } }, PCVar1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN24[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN24, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 795, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 25, 62, 590, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TEXT_SPTR, { { 184, 72, ALIGN_TOPLEFT, 2 } }, Var7, NULL },
    { M_TEXT_SPTR, { { 338, 72, ALIGN_TOPLEFT, 2 } }, &Var7[1], NULL },
    { M_TEXT_SPTR, { { 532, 72, ALIGN_TOPRIGHT, 2 } }, &Var7[2], NULL },
    { M_TEXT_SPTR, { { 612, 72, ALIGN_TOPRIGHT, 2 } }, &Var7[3], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 320, 220, ALIGN_CENTRE, 2 } }, &Var7[4], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_TABLE, { { 26, 88, 0, 20 } }, Menu_Tab1, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
