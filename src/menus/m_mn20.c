// m_mn20.c -- the screen on which a player's new contract is negotiated

#include "common.h"

static short AlterPrice2(HOTSPOT_ITEM *HS_Ptr, ulong Number);
static short Func_Clause4UpDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_AlterYear(HOTSPOT_ITEM *HS_Ptr);
static short Func_AddClause1(HOTSPOT_ITEM *HS_Ptr);
static short Func_AddClause2(HOTSPOT_ITEM *HS_Ptr);
static short Func_AddClause3(HOTSPOT_ITEM *HS_Ptr);
static short Func_AddClause4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Offer(HOTSPOT_ITEM *HS_Ptr);
static short Func_10_Thou(HOTSPOT_ITEM *HS_Ptr);
static short Func_1_Thou(HOTSPOT_ITEM *HS_Ptr);
static short Func_1_Hund(HOTSPOT_ITEM *HS_Ptr);
static short Func_1_Ten(HOTSPOT_ITEM *HS_Ptr);
static short Func_Reject(HOTSPOT_ITEM *HS_Ptr);
static short Func_PlayerData(HOTSPOT_ITEM *HS_Ptr);
inline void DrawRejectSpecial(short x, short y, short w, short h, short tabrows);

static char PString[6][300];
static char String1[2][50];
static char String2[8][50];
static char String3[50];
static short JustNippedToThePlayerDataScreen;
short ToClub;
long CurrentDeal;
static short Reject;
static long OfferWage;
static short OfferYear;
static long OfferClause1;
static short OfferClause2;
static short OfferClause3;
static short OfferClause4;
static long WantsWage;
static short WantsYear;
static long WantsClause0;
static short WantsClause1;
static short WantsClause2;
static short WantsClause3;
short DestroyContract;
short DestroyOff;
short DestroyInjury;

/*
================
Init_M_MN20

The negotiation about a player's contract: on the left what the player of the game offers, on the right what the footballer wants, each with the wage,
the years and four clauses
================
*/
void Init_M_MN20(void)
{
    short i;
    short Count;
    long tempbonus;    // our name: the printf() below calls it so
    long tempbonus2;
    long tempdifference;

    if (IsItNewMenu()) {
        Reject = FALSE;

        printf("\n2 PlayerNo:%d\n", ViewPlayer);
        Auto_SetUp_Menus(3);
        Var1[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));
        Var1[5] = PMW_GetPlayerNameNo(ViewPlayer);

        if (JustNippedToThePlayerDataScreen == 0) {
            OfferWage = WantsWage;
            OfferYear = WantsYear;
            OfferClause1 = WantsClause0;
            OfferClause2 = WantsClause1;
            OfferClause3 = WantsClause2;
            OfferClause4 = WantsClause3;
        } else if (JustNippedToThePlayerDataScreen == 1) {
            JustNippedToThePlayerDataScreen = 0;
        }

        if (PMW_GetNationBase() == NATION_ENGLAND || PMW_GetNationBase() == NATION_SCOTLAND) {
            Var5[0] = I_Squaresw;
        } else {
            Var5[0] = I_ESQUAREW;
        }

        sprintf(String1[0], "%s %s", GetTextAddr(PMW_GetPlayerNameNo(ViewPlayer)), GetTextAddr(1200));
        sprintf(String1[1], "%s %s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_FindHumanTeam()))), GetTextAddr(96));
        PCVar2[0] = String1[0];
        PCVar2[1] = String1[1];
    }

    Var6[4] = OfferWage % 10;
    Var6[3] = OfferWage % 100 / 10;
    Var6[2] = OfferWage % 1000 / 100;
    Var6[1] = OfferWage % 10000 / 1000;
    Var6[0] = OfferWage % 100000 / 10000;

    for (i = 0; i < 20; i++) {
        Var2[i] = -1;
        Var3[i] = -1;
        PCVar3[i] = GetTextAddr(-1);
    }

    sprintf(PString[2], "%d", OfferYear);
    PCVar1[2] = PString[2];

    if (OfferClause1 > 0) {
        Var2[0] = 125;
        Var1[1] = FCOL_White;
        LVar1[4] = OfferClause1;
    } else {
        Var2[0] = 1198;
        Var1[1] = FCOL_spare2;
        LVar1[4] = 0x80000000;
    }

    if (OfferClause2 > 0) {
        Var2[1] = 125;
        Var1[2] = FCOL_White;
    } else {
        Var2[1] = 1198;
        Var1[2] = FCOL_spare2;
    }

    if (OfferClause3 > 0) {
        Var2[2] = 125;
        Var1[3] = FCOL_White;
    } else {
        Var2[2] = 1198;
        Var1[3] = FCOL_spare2;
    }

    if (OfferClause4 > 0) {
        if (WantsWage / 100 * 25 > 0) {
            Var2[3] = 125;
            LVar1[0] = WantsWage / 100 * 25;
            Var1[4] = FCOL_White;
        }
    } else {
        Var2[3] = 1198;
        Var1[4] = FCOL_spare2;
        LVar1[0] = 0x80000000;
    }

    Price2LongStr(WantsWage);
    sprintf(PString[3], "%s %s", NumberBuff, GetTextAddr(59));
    PCVar1[3] = PString[3];

    sprintf(PString[4], "%s %d %s", GetTextAddr(275), WantsYear, GetTextAddr(1905));
    PCVar1[4] = PString[4];

    Count = 0;

    if (WantsClause0 > 0) {
        Var3[Count] = 283;
        Count++;
    } else {
        PCVar4[0] = "";
    }

    if (WantsClause1 > 0) {
        Var3[Count] = 282;
        Count++;
    }

    if (WantsClause2 > 0) {
        Var3[Count] = 948;
        Count++;
    }

    if (WantsClause3 > 0) {
        tempbonus = OfferWage / 100;
        tempbonus *= 25;

        tempbonus2 = WantsWage / 100;
        tempbonus2 *= 25;

        if (tempbonus2 < tempbonus) {
            tempdifference = tempbonus - tempbonus2;
        } else {
            tempdifference = tempbonus2 - tempbonus;
        }

        if (tempdifference > 0) {
            tempbonus2 -= tempdifference;
        }

        printf("tempbonus=%d\n", tempbonus);
        printf("tempbonus2=%d\n", tempbonus2);
        printf("tempdifference=%d\n", tempdifference);

        if (tempbonus2 > 0) {
            Price2LongStr(tempbonus2);
            sprintf(String2[0], "%s %s", GetTextAddr(70), NumberBuff);
            PCVar3[0] = String2[0];
        }
    }
}

/*
================
AlterPrice2

One digit of the wage on offer, the one of Number (1, 10, 100 and so on), up or down. Behind 9 comes 0 and behind 0 comes 9, and the others stay. The
wage goes up to 50,000.
================
*/
static short AlterPrice2(HOTSPOT_ITEM *HS_Ptr, ulong Number)
{
    long Btns;
    long Money;

    Btns = DoAllMouseButtons();
    Money = OfferWage;

    if ((DoAllMouseButtons() & BUTTON_CIRCLE) || (Btns & BUTTON_TRIANGLE)) {
        if (Money % (Number * 10) / Number == 9) {
            Money -= Number * 9;
        } else {
            Money += Number;
        }
    } else if (DoAllMouseButtons() & BUTTON_SQUARE) {
        if (Money % (Number * 10) / Number == 0) {
            Money += Number * 9;
        } else {
            Money -= Number;
        }
    }

    if (Money < 0) {
        Money = 0;
    }

    if (Money > 50000) {
        Money = 50000;
    }

    OfferWage = Money;
    return MENU_REDRAW;
}

/*
================
Func_AlterYear

One year more or less for the contract on offer, from 1 to 5
================
*/
static short Func_AlterYear(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;

    Btns = DoAllMouseButtons();

    if (Btns & BUTTON_CIRCLE) {
        OfferYear++;
        if (OfferYear > 5) {
            OfferYear = 5;
        }
    } else if (Btns & BUTTON_SQUARE) {
        OfferYear--;
        if (OfferYear < 1) {
            OfferYear = 1;
        }
    }

    return MENU_REDRAW;
}

/*
================
Func_AddClause1

Offers the first clause or takes it back
================
*/
static short Func_AddClause1(HOTSPOT_ITEM *HS_Ptr)
{
    if (OfferClause1 > 0) {
        OfferClause1 = 0;
    } else {
        OfferClause1 = 1;
    }
    return MENU_REDRAW;
}

/*
================
Func_AddClause2

Offers the second clause or takes it back
================
*/
static short Func_AddClause2(HOTSPOT_ITEM *HS_Ptr)
{
    if (OfferClause2 > 0) {
        OfferClause2 = 0;
    } else {
        OfferClause2 = 1;
    }
    return MENU_REDRAW;
}

/*
================
Func_AddClause3

Offers the third clause or takes it back
================
*/
static short Func_AddClause3(HOTSPOT_ITEM *HS_Ptr)
{
    if (OfferClause3 > 0) {
        OfferClause3 = 0;
    } else {
        OfferClause3 = 1;
    }
    return MENU_REDRAW;
}

/*
================
Func_AddClause4

Offers the fourth clause or takes it back
================
*/
static short Func_AddClause4(HOTSPOT_ITEM *HS_Ptr)
{
    if (OfferClause4 > 0) {
        OfferClause4 = 0;
    } else {
        OfferClause4 = 25;
    }
    return MENU_REDRAW;
}

/*
================
UpMoney

The next higher sum; the steps grow with it
================
*/
long UpMoney(long Money)
{
    if (Money < 1000) {
        Money += 25;
    } else if (Money < 5000) {
        Money += 100;
    } else if (Money < 10000) {
        Money += 250;
    } else if (Money < 20000) {
        Money += 500;
    } else if (Money < 50000) {
        Money += 1000;
    } else if (Money < 100000) {
        Money += 5000;
    } else if (Money < 250000) {
        Money += 10000;
    } else if (Money < 1000000) {
        Money += 50000;
    } else if (Money < 2500000) {
        Money += 100000;
    } else {
        Money += 250000;
    }

    return Money;
}

/*
================
DownMoney

The next lower sum, by the steps of UpMoney()
================
*/
long DownMoney(long Money)
{
    if (Money <= 1000) {
        Money -= 25;
    } else if (Money <= 5000) {
        Money -= 100;
    } else if (Money <= 10000) {
        Money -= 250;
    } else if (Money <= 20000) {
        Money -= 500;
    } else if (Money <= 50000) {
        Money -= 1000;
    } else if (Money <= 100000) {
        Money -= 5000;
    } else if (Money <= 250000) {
        Money -= 10000;
    } else if (Money <= 1000000) {
        Money -= 50000;
    } else if (Money <= 2500000) {
        Money -= 100000;
    } else {
        Money -= 250000;
    }

    return Money;
}

/*
================
Func_Clause4UpDown

A higher or lower sum for the fourth clause. No button calls it.
================
*/
static short Func_Clause4UpDown(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;

    Btns = DoAllMouseButtons();

    if (Btns & BUTTON_CIRCLE) {
        if (OfferClause4 > 0) {
            OfferClause4 = UpMoney(OfferClause4);
        } else {
            OfferClause4 = 0;
        }
    } else if (Btns & BUTTON_SQUARE) {
        if (OfferClause4 > 0) {
            OfferClause4 = DownMoney(OfferClause4);
        } else {
            OfferClause4 = 0;
        }

        if (OfferClause4 < 0) {
            OfferClause4 = 0;
        }
    }

    return MENU_REDRAW;
}

/*
================
Func_Offer

Makes the offer. It is turned down when the wage or a clause is less than what the player wants; for the fourth clause a tenth less will do.
Otherwise a player of another club changes to this one, and one of the own team gets the new contract.
================
*/
static short Func_Offer(HOTSPOT_ITEM *HS_Ptr)
{
    short Accept;
    short team;
    short loop;
    long temp;

    Accept = TRUE;

    if (PMW_GetOnLoan(ViewPlayer)) {
        team = PMW_GetLoanFromTeam(ViewPlayer);
    } else {
        team = PMW_GetClub(ViewPlayer);
    }

    if (OfferClause1 < WantsClause0) {
        Accept = FALSE;
    }
    if (OfferClause2 < WantsClause1) {
        Accept = FALSE;
    }
    if (OfferClause3 < WantsClause2) {
        Accept = FALSE;
    }
    if (WantsClause3 > 0) {
        temp = WantsClause3 / 100 * 10;
        if (OfferClause4 < WantsClause3 - temp) {
            Accept = FALSE;
        }
    }
    if (OfferWage < WantsWage) {
        Accept = FALSE;
    }

    if (!Accept) {
        Reject = TRUE;
        return MENU_REDRAW;
    }

    GoneToPlayerInfoFromSellingScreen = 0;

    if (PMW_GetClubControl(team) <= 0) {
        if (GetOnLoan(ViewPlayer)) {
            ToClub = PMW_GetLoanFromTeam(ViewPlayer);
        } else {
            ToClub = PMW_GetClub(ViewPlayer);
        }

        for (loop = 0; loop < 4; loop++) {
            if (PMW_GetBidPlayer(PMW_FindHumanTeam(), loop) == ViewPlayer) {
                CurrentDeal = PMW_GetBidPrice(PMW_FindHumanTeam(), loop);
                CurrentDeal *= 100;
            }
        }

        PMW_Effect_Transfer(ViewPlayer);
        MenuOption = MENU_A_MN1;
        ClearContract(ViewPlayer);
        ShortList_Remove_Player(ViewPlayer);
        PMW_PickSpareShirts(PMW_FindHumanTeam(), 5, 0);
        return MENU_EXIT;
    }

    ClearContract(ViewPlayer);

    if (PMW_GetWage(ViewPlayer) == 0) {
        DoMessageBox(GetTextAddr(1182), 0);
    } else {
        DoMessageBox(GetTextAddr(286), 0);
    }

    MenuOption = MENU_M_MN4;
    return MENU_EXIT;
}

/*
================
Func_10_Thou

The ten thousands of the wage on offer
================
*/
static short Func_10_Thou(HOTSPOT_ITEM *HS_Ptr)
{
    return AlterPrice2(HS_Ptr, 10000);
}

/*
================
Func_1_Thou

The thousands of the wage on offer
================
*/
static short Func_1_Thou(HOTSPOT_ITEM *HS_Ptr)
{
    return AlterPrice2(HS_Ptr, 1000);
}

/*
================
Func_1_Hund

The hundreds of the wage on offer
================
*/
static short Func_1_Hund(HOTSPOT_ITEM *HS_Ptr)
{
    return AlterPrice2(HS_Ptr, 100);
}

/*
================
Func_1_Ten

The tens of the wage on offer
================
*/
static short Func_1_Ten(HOTSPOT_ITEM *HS_Ptr)
{
    return AlterPrice2(HS_Ptr, 10);
}

/*
================
Func_Reject

Ends the negotiation without a contract and forgets the bid for the player
================
*/
static short Func_Reject(HOTSPOT_ITEM *HS_Ptr)
{
    short team;

    GoneToPlayerInfoFromSellingScreen = 0;
    ClearContract(ViewPlayer);
    PMW_ClearPlayerBid(PMW_FindHumanTeam(), ViewPlayer);

    if (PMW_GetOnLoan(ViewPlayer)) {
        team = PMW_GetLoanFromTeam(ViewPlayer);
    } else {
        team = PMW_GetClub(ViewPlayer);
    }

    if (PMW_GetClubControl(team) <= 0) {
        MenuOption = MENU_A_MN1;
    } else {
        MenuOption = MENU_M_MN4;
        PlayerMenu_CameFrom = 2;
    }

    if (PMW_GetClubControl(PMW_GetClub(ViewPlayer)) <= 0) {
        PMW_ClearBidInfo(PMW_FindBidSlot(ViewPlayer));
    } else if (PMW_GetOnLoan(ViewPlayer)) {
        if (PMW_GetClubControl(PMW_GetLoanFromTeam(ViewPlayer)) <= 0) {
            PMW_ClearBidInfo(PMW_FindBidSlot(ViewPlayer));
        }
    }

    return MENU_EXIT;
}

/*
================
Func_PlayerData

On to the player's own screen. The offer stays as it is until the player of the game comes back.
================
*/
static short Func_PlayerData(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN4;
    JustNippedToThePlayerDataScreen = 1;
    GoneToPlayerInfoFromSellingScreen = 2;
    return MENU_EXIT;
}

/*
================
DrawRejectSpecial

The line that says that the offer was turned down, when it was
================
*/
void DrawRejectSpecial(short x, short y, short w, short h, short tabrows)
{
    if (Reject) {
        Reject = FALSE;
        DoText(464, 410, 873, ALIGN_CENTRE);
    }
}

/*
================
DrawShadeBoxes_Specials

A dark box with a frame
================
*/
void DrawShadeBoxes_Specials(short x, short y, short w, short h, short tabrows)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
    DoBox(x, y, w, h);
}

MENU_ITEM Menu_M_MN20[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN20, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu2, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 80, 21, ALIGN_LEFT, 0 } }, Var1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1829, NULL },
    { M_SPECIAL, { { 36, 70, 279, 364 } }, DrawShadeBoxes_Specials, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_PTR_CPTR, { { 175, 72, ALIGN_TOP, 4 } }, &PCVar2[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_SPTR, { { 46, 98, ALIGN_TOPLEFT, 0 } }, Var5, NULL },
    { M_NUMBER_SPTR, { { 88, 98, ALIGN_TOP, 0 } }, Var6, NULL },
    { M_NUMBER_SPTR, { { 117, 98, ALIGN_TOP, 0 } }, &Var6[1], NULL },
    { M_NUMBER_SPTR, { { 146, 98, ALIGN_TOP, 0 } }, &Var6[2], NULL },
    { M_NUMBER_SPTR, { { 175, 98, ALIGN_TOP, 0 } }, &Var6[3], NULL },
    { M_NUMBER_SPTR, { { 204, 98, ALIGN_TOP, 0 } }, &Var6[4], NULL },
    { M_HOTSPOT, { { 78, 103, 20, 20 } }, (void *) -1, Func_10_Thou },
    { M_HOTSPOT, { { 107, 103, 20, 20 } }, (void *) -1, Func_1_Thou },
    { M_HOTSPOT, { { 136, 103, 20, 20 } }, (void *) -1, Func_1_Hund },
    { M_HOTSPOT, { { 165, 103, 20, 20 } }, (void *) -1, Func_1_Ten },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 305, 104, ALIGN_TOPRIGHT, 0 } }, (void *) 59, NULL },
    { M_TEXT_IMM, { { 106, 130, ALIGN_TOPLEFT, 0 } }, (void *) 1905, NULL },
    { EXMTP_BUTTON_PTR_CPTR, { { 46, 128, 50, 20 } }, &PCVar1[2], Func_AlterYear },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_IMM, { { 46, 150, ALIGN_TOPLEFT, 0 } }, (void *) 281, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_BUTTON_LPTR, { { 46, 170, 20, 20 } }, Var2, Func_AddClause1 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[1], NULL },
    { M_TEXT_IMM, { { 76, 172, ALIGN_TOPLEFT, 0 } }, (void *) 283, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_LPTR, { { 46, 192, 20, 20 } }, &Var2[1], Func_AddClause2 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[2], NULL },
    { M_TEXT_IMM, { { 76, 194, ALIGN_TOPLEFT, 0 } }, (void *) 282, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_LPTR, { { 46, 214, 20, 20 } }, &Var2[2], Func_AddClause3 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[3], NULL },
    { M_TEXT_IMM, { { 76, 216, ALIGN_TOPLEFT, 0 } }, (void *) 948, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_IMM, { { 46, 258, ALIGN_TOPLEFT, 0 } }, (void *) 2622, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_LPTR, { { 46, 278, 20, 20 } }, &Var2[3], Func_AddClause4 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[4], NULL },
    { M_TEXT_IMM, { { 76, 280, ALIGN_TOPLEFT, 0 } }, (void *) 70, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_BUTTON_IMM, { { 255, 278, 50, 20 } }, (void *) -1, NULL },
    { M_NUMBER_LPTR, { { 280, 280, ALIGN_TOP, 8 } }, LVar1, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { EXMTP_BUTTON_IMM, { { 46, 388, 259, 20 } }, (void *) 96, Func_Offer },
    { EXMTP_BUTTON_IMM, { { 46, 410, 259, 20 } }, (void *) 1214, Func_Reject },
    { M_SPECIAL, { { 325, 70, 279, 364 } }, DrawShadeBoxes_Specials, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_PTR_CPTR, { { 464, 72, ALIGN_TOP, 4 } }, PCVar2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_PTR_CPTR, { { 464, 104, ALIGN_TOP, 0 } }, &PCVar1[3], NULL },
    { M_TEXT_PTR_CPTR, { { 464, 124, ALIGN_TOP, 0 } }, &PCVar1[4], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_IMM, { { 335, 150, ALIGN_TOPLEFT, 0 } }, (void *) 281, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 375, 172, ALIGN_TOPLEFT, 0 } }, Var3, NULL },
    { M_TEXT_SPTR, { { 375, 194, ALIGN_TOPLEFT, 0 } }, &Var3[1], NULL },
    { M_TEXT_SPTR, { { 375, 216, ALIGN_TOPLEFT, 0 } }, &Var3[2], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_IMM, { { 335, 258, ALIGN_TOPLEFT, 0 } }, (void *) 2622, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 375, 280, ALIGN_TOPLEFT, 4 } }, PCVar3, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Red, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DrawRejectSpecial, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 574, Func_PlayerData },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
