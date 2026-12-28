// m_mn15.c -- the price that the manager asks for a player

#include "common.h"

static short PriceUpDown(HOTSPOT_ITEM *HS_Ptr, ulong Number);
static short Func_10_Mill(HOTSPOT_ITEM *HS_Ptr);
static short Func_1_Mill(HOTSPOT_ITEM *HS_Ptr);
static short Func_100_Thou(HOTSPOT_ITEM *HS_Ptr);
static short Func_10_Thou(HOTSPOT_ITEM *HS_Ptr);
static short Func_1_Thou(HOTSPOT_ITEM *HS_Ptr);
static short Func_Reset(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void ShadedBox(short Startx, short Starty, short Width, short Height, short Tabrow);
static void PlayerShit(short x, short y, short w, short h, short tabrow);

static char String1[50];
static char String2[50];
static char String3[3][70];
static long PreviousMouseButton;
static short DeBounceBuffer;
static short DeBounceCounter;
ulong SetPrice;
static char StringA[40];
static char StringB[40];

static MENU_ITEM ShadedBar[];

/*
================
Init_M_MN15

The price that the manager asks for one of his players, below what he is worth, and what the player did in this season. Var2[] has the digits of the
price.
================
*/
void Init_M_MN15(void)
{
    ulong BoardPrice;
    short TeamName;
    short PlayerPosition;
    short Age;

    if (IsItNewMenu()) {
        Auto_SetUp_Menus(3);
        DeBounceBuffer = 0;
        DeBounceCounter = 0;
        PreviousMouseButton = -1;

        if (PMW_GetNationBase() == 0 || PMW_GetNationBase() == 1) {
            Var1[0] = 53;
        } else {
            Var1[0] = 54;
        }
        Var1[1] = PMW_GetPlayerNameNo(ViewPlayer);
        if (PMW_GetOnLoan(ViewPlayer)) {
            Var1[2] = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetLoanFromTeam(ViewPlayer)));
        } else {
            Var1[2] = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetClub(ViewPlayer)));
        }

        if (PMW_GetManagersPrice(ViewPlayer) == -1) {
            SetPrice = PMW_FindRealValuationByCalculation(ViewPlayer);
        } else {
            SetPrice = PMW_GetManagersPrice(ViewPlayer);
        }
        BoardPrice = PMW_FindRealValuationByCalculation(ViewPlayer);
        PMW_RoundUpMoney(&SetPrice);
        PMW_RoundUpMoney(&BoardPrice);

        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    TeamName = PMW_GetNationalityNo(PMW_GetNationality(ViewPlayer));
    PlayerPosition = PMW_GetPositionType(ViewPlayer) + 564;
    Age = PMW_GetAge(ViewPlayer);
    if (PMW_GetShirtNo(ViewPlayer) > 0) {
        sprintf(StringA, "%s  %s %s %d ", GetTextAddr(TeamName), GetTextAddr(PlayerPosition), GetTextAddr(1811), PMW_GetShirtNo(ViewPlayer));
        sprintf(StringB, "  %d %s", Age, GetTextAddr(185));
    } else {
        sprintf(StringA, "%s  %s ", GetTextAddr(TeamName), GetTextAddr(PlayerPosition));
        sprintf(StringB, "  %d %s", Age, GetTextAddr(185));
    }

    Var2[7] = SetPrice % 10;
    Var2[6] = SetPrice % 100 / 10;
    Var2[5] = SetPrice % 1000 / 100;

    Var2[4] = SetPrice % 10000 / 1000;
    Var2[3] = SetPrice % 100000 / 10000;
    Var2[2] = SetPrice % 1000000 / 100000;
    Var2[1] = SetPrice % 10000000 / 1000000;
    Var2[0] = SetPrice % 100000000 / 10000000;

    PMW_SetManagersPrice(ViewPlayer, -1);
    BoardPrice = PMW_FindRealValuationByCalculation(ViewPlayer);
    PMW_SetManagersPrice(ViewPlayer, SetPrice);

    Price2LongStr(BoardPrice);
    sprintf(String1, "%s", NumberBuff);
    PCVar1[0] = String1;

    Price2LongStr(SetPrice);
    sprintf(String2, "%s", NumberBuff);
    PCVar1[1] = String2;

    Var4[0] = 62;
    Var4[1] = 64;
    Var4[2] = 243;
    Var4[3] = 956;
    Var4[4] = 198;

    sprintf(String3[0], "%d", PMW_GetApps(ViewPlayer));
    PCVar2[0] = String3[0];
    PCVar2[1] = GetTextAddr(-1);
    if (PMW_GetPositionType(ViewPlayer) == 0) {
        Var8[0] = 9;
        Var4[1] = 199;
        Var3[3] = PMW_GetGoals(ViewPlayer);
    } else {
        Var8[0] = 0;
        Var3[3] = PMW_GetGoals(ViewPlayer);
    }
    Var3[4] = -32768;
    Var3[6] = PMW_GetPerformance(ViewPlayer);
    Var3[7] = -32768;
    Var3[9] = -32768;
    Var3[10] = -32768;
    sprintf(String3[3], "%d", PMW_GetDisPoints(ViewPlayer));    // BUG: String3[] has three lines, so this one lies behind it
    PCVar2[3] = String3[3];
    Var3[12] = 125;
}

/*
================
PriceUpDown

The circle or a click adds Number to the price, the square takes it away. Only its own digit changes: 9 is followed by 0, and 0 by 9.
================
*/
static short PriceUpDown(HOTSPOT_ITEM *HS_Ptr, ulong Number)
{
    long Btns;

    Btns = GetHotspotButtons();

    if ((DoAllMouseButtons() & BUTTON_CIRCLE) || (Btns & 1)) {
        if (SetPrice % (Number * 10) / Number == 9) {
            SetPrice -= Number * 9;
        } else {
            SetPrice += Number;
        }
        return MENU_REDRAW;
    } else if (DoAllMouseButtons() & BUTTON_SQUARE) {
        if (SetPrice % (Number * 10) / Number == 0) {
            SetPrice += Number * 9;
        } else {
            SetPrice -= Number;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_10_Mill

Changes the price by 10,000,000
================
*/
static short Func_10_Mill(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 10000000);
}

/*
================
Func_1_Mill

Changes the price by 1,000,000
================
*/
static short Func_1_Mill(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 1000000);
}

/*
================
Func_100_Thou

Changes the price by 100,000
================
*/
static short Func_100_Thou(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 100000);
}

/*
================
Func_10_Thou

Changes the price by 10,000
================
*/
static short Func_10_Thou(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 10000);
}

/*
================
Func_1_Thou

Changes the price by 1,000
================
*/
static short Func_1_Thou(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 1000);
}

/*
================
Func_Reset

Takes what the player is worth as the price
================
*/
static short Func_Reset(HOTSPOT_ITEM *HS_Ptr)
{
    PMW_SetManagersPrice(ViewPlayer, -1);
    SetPrice = PMW_FindRealValuationByCalculation(ViewPlayer);
    return MENU_REDRAW;
}

/*
================
Func_Done

Back to the player
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN4;
    return MENU_EXIT;
}

/*
================
Func_SetPlayersPriceOnExit

Called when the menu ends: the price is the manager's from now on
================
*/
void Func_SetPlayersPriceOnExit(void)
{
    PMW_SetManagersPrice(ViewPlayer, SetPrice);
}

/*
================
ShadedBox

The dark box behind the two prices
================
*/
static void ShadedBox(short Startx, short Starty, short Width, short Height, short Tabrow)
{
    DoColour(2, 0);
    DoTransFill(80, 104, 480, 206, 50);
}

/*
================
PlayerShitBox

The dark box behind the line with the player
================
*/
void PlayerShitBox(short x, short y, short w, short h, short Fill)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
}

/*
================
PlayerShit

The line with the player's country and position, his shirt, his feet and his age, centred at x
================
*/
static void PlayerShit(short x, short y, short w, short h, short tabrow)
{
    short text_widths[5];
    short width;    // our name

    text_widths[0] = RetTextAddrSize(StringA, NULL, NULL);
    text_widths[1] = RetTextSize(36, NULL, NULL);
    text_widths[2] = RetTextSize(37, NULL, NULL);
    text_widths[3] = RetTextSize(38, NULL, NULL);
    text_widths[4] = RetTextAddrSize(StringB, NULL, NULL);
    width = text_widths[0] + text_widths[1] + text_widths[2] + text_widths[3] + text_widths[4];
    x -= width / 2;

    DoColour(6, ViewPlayer);
    DoTextAddr(x, y, StringA, ALIGN_TOPLEFT);
    x += text_widths[0];
    DrawLCR_Special(x, y, 0, 0, 0);
    x += text_widths[1] + text_widths[2] + text_widths[3];
    DoTextAddr(x, y, StringB, ALIGN_TOPLEFT);
}

static MENU_ITEM ShadedBar[] = {
    { M_SPECIAL, { { 32, 0, 576, 20 } }, TableShadedBarSpecial, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN15[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN15, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 80, 21, ALIGN_LEFT, 0 } }, &Var1[2], NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1499, NULL },
    { M_SPECIAL, { { 34, 68, 572, 30 } }, PlayerShitBox, NULL },
    { M_SPECIAL, { { 34, 68, 572, 30 } }, Draw_OutlineSpecial, NULL },
    { M_SPECIAL, { { 320, 70, 0, 0 } }, PlayerShit, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_SPECIAL, { { 80, 104, 480, 206 } }, Draw_OutlineSpecial, NULL },
    { M_SPECIAL, { { 0, 0, 640, 480 } }, ShadedBox, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 320, 125, ALIGN_CENTRE, 0 } }, &Var1[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_IMM, { { 320, 160, ALIGN_CENTRE, 0 } }, (void *) 457, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 195, ALIGN_CENTRE, 0 } }, PCVar1, NULL },
    { M_ICON_SPTR, { { 320, 290, ALIGN_CENTRE, 0 } }, Var1, NULL },
    { M_NUMBER_SPTR, { { 232, 288, ALIGN_CENTRE, 0 } }, Var2, NULL },
    { M_NUMBER_SPTR, { { 261, 288, ALIGN_CENTRE, 0 } }, &Var2[1], NULL },
    { M_NUMBER_SPTR, { { 290, 288, ALIGN_CENTRE, 0 } }, &Var2[2], NULL },
    { M_NUMBER_SPTR, { { 319, 288, ALIGN_CENTRE, 0 } }, &Var2[3], NULL },
    { M_NUMBER_SPTR, { { 348, 288, ALIGN_CENTRE, 0 } }, &Var2[4], NULL },
    { M_NUMBER_SPTR, { { 377, 288, ALIGN_CENTRE, 0 } }, &Var2[5], NULL },
    { M_NUMBER_SPTR, { { 406, 288, ALIGN_CENTRE, 0 } }, &Var2[6], NULL },
    { M_NUMBER_SPTR, { { 435, 288, ALIGN_CENTRE, 0 } }, &Var2[7], NULL },
    { M_HOTSPOT, { { 222, 278, 20, 20 } }, (void *) -1, Func_10_Mill },
    { M_HOTSPOT, { { 251, 278, 20, 20 } }, (void *) -1, Func_1_Mill },
    { M_HOTSPOT, { { 280, 278, 20, 20 } }, (void *) -1, Func_100_Thou },
    { M_HOTSPOT, { { 309, 278, 20, 20 } }, (void *) -1, Func_10_Thou },
    { M_HOTSPOT, { { 338, 278, 20, 20 } }, (void *) -1, Func_1_Thou },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_IMM, { { 320, 250, ALIGN_CENTRE, 0 } }, (void *) 458, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 401, Func_Reset },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE, { { 0, 334, 6, 20 } }, ShadedBar, NULL },
    { M_SPECIAL, { { 32, 334, 576, 120 } }, Draw_OutlineSpecial, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_IMM, { { 470, 336, ALIGN_TOP, 0 } }, (void *) 554, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 42, 356, ALIGN_TOPLEFT, 0 } }, Var4, NULL },
    { M_TEXT_SPTR, { { 42, 376, ALIGN_TOPLEFT, 0 } }, &Var4[1], NULL },
    { M_TEXT_SPTR, { { 42, 396, ALIGN_TOPLEFT, 0 } }, &Var4[2], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var8, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 42, 416, ALIGN_TOPLEFT, 0 } }, &Var4[4], NULL },
    { M_TEXT_PTR_CPTR, { { 470, 356, ALIGN_TOP, 4 } }, PCVar2, NULL },
    { M_NUMBER_SPTR, { { 470, 376, ALIGN_TOP, 0 } }, &Var3[3], NULL },
    { M_NUMBER_SPTR, { { 470, 396, ALIGN_TOP, 0 } }, &Var3[6], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 470, 416, ALIGN_TOP, 4 } }, &PCVar2[3], NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, Func_SetPlayersPriceOnExit, Func_NoExit }
};
