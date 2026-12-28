// m_mn9.c -- the talks about the price of a player who changes the club

#include "common.h"

static short PriceUpDown(HOTSPOT_ITEM *HS_Ptr, ulong Number);
static short Func_ClauseYes(HOTSPOT_ITEM *HS_Ptr);
static short Func_ClauseNo(HOTSPOT_ITEM *HS_Ptr);
static short Func_AlterPrice(HOTSPOT_ITEM *HS_Ptr);
static void GetTheValues(void);
inline short Func_10_Mill(HOTSPOT_ITEM *HS_Ptr);
inline short Func_1_Mill(HOTSPOT_ITEM *HS_Ptr);
inline short Func_100_Thou(HOTSPOT_ITEM *HS_Ptr);
inline short Func_10_Thou(HOTSPOT_ITEM *HS_Ptr);
inline short Func_1_Thou(HOTSPOT_ITEM *HS_Ptr);
inline short Func_1_Hund(HOTSPOT_ITEM *HS_Ptr);
static short Func_OfferTerms(HOTSPOT_ITEM *HS_Ptr);
static short Func_Accept(HOTSPOT_ITEM *HS_Ptr);
static short Func_QuitBidding(HOTSPOT_ITEM *HS_Ptr);
static short Func_PlayerData(HOTSPOT_ITEM *HS_Ptr);
static void DrawRejectSpecial(short x, short y, short w, short h, short tabrows);
static void IllusionaryBistroExposure(short x, short y, short w, short h, short tabrow);

static long SellPrice;
static long BuyPrice;
short OldViewPlayer;
static char StringA[100];
static char StringB[100];
static char String1[200];
static char String2[400];
static char String3[400];
static char String4[400];
static char String5[16];
static char String7[2][100];
static short SellingTeam;
static short ImBuying;
static short TimesHaveNegotiated;
static ulong LastBidPrice;
static short HowHappyToStayInTalks;
static short NewOfferFlag;
static short Reject;
BidsT Bids[3];

/*
================
Init_M_MN9

The talks about the price of a player: what the buying club offers and what the selling club asks. Var2[] has the digits of the price that the player
of the game can change.
================
*/
void Init_M_MN9(void)
{
    short Count;
    short loop;
    short i;

    if (IsItNewMenu()) {
        Auto_SetUp_Menus(2);
        Reject = FALSE;

        if (PMW_GetClub(ViewPlayer) != PMW_FindHumanTeam()) {
            ImBuying = TRUE;
            TablePtr1 = BuyingScreen;
        } else {
            ImBuying = FALSE;
            TablePtr1 = SellingScreen;
        }

        if (!GoneToPlayerInfoFromSellingScreen) {
            SellingTeam = PMW_GetClub(ViewPlayer);
            TimesHaveNegotiated = 0;
            HowHappyToStayInTalks = 3000;
            NewOfferFlag = FALSE;
            GetTheValues();
        }
        GoneToPlayerInfoFromSellingScreen = FALSE;

        for (i = 0; i < 3; i++) {
            Bids[i].Team = -1;
            Bids[i].Price = -1;
            Bids[i].Clause = -1;
        }

        for (i = 0, Count = 0; i < 250 && Count < 4; i++) {
            for (loop = 0; loop < 4; loop++) {
                if (PMW_GetBidPlayer(i, loop) == ViewPlayer) {
                    Bids[Count].Team = i;
                    Bids[Count].Price = PMW_GetBidPrice(i, loop);
                    Bids[Count].Plus = -1;
                    Bids[Count].Clause = -1;
                    Count++;
                }
            }
        }
    }

    if (ImBuying) {
        Var2[7] = BuyPrice % 10;
        Var2[6] = BuyPrice % 100 / 10;
        Var2[5] = BuyPrice % 1000 / 100;

        Var2[4] = BuyPrice % 10000 / 1000;
        Var2[3] = BuyPrice % 100000 / 10000;
        Var2[2] = BuyPrice % 1000000 / 100000;
        Var2[1] = BuyPrice % 10000000 / 1000000;
        Var2[0] = BuyPrice % 100000000 / 10000000;
    } else {
        Var2[7] = SellPrice % 10;
        Var2[6] = SellPrice % 100 / 10;
        Var2[5] = SellPrice % 1000 / 100;

        Var2[4] = SellPrice % 10000 / 1000;
        Var2[3] = SellPrice % 100000 / 10000;
        Var2[2] = SellPrice % 1000000 / 100000;
        Var2[1] = SellPrice % 10000000 / 1000000;
        Var2[0] = SellPrice % 100000000 / 10000000;
    }

    sprintf(StringA, "%s, %s, %s ", GetTextAddr(PMW_GetPlayerNameNo(ViewPlayer)), GetTextAddr(PMW_GetNationalityNo(PMW_GetNationality(ViewPlayer))),
            GetTextAddr(PMW_GetPositionType(ViewPlayer) + 564));
    sprintf(StringB, ", %d %s", PMW_GetAge(ViewPlayer), GetTextAddr(185));

    sprintf(String7[0], "%s, %s", GetTextAddr(1194), GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(BuyingTeam))));
    PCVar3[0] = String7[0];
    if (!ImBuying) {
        Price2LongStr(BuyPrice);
        sprintf(String1, "%s", NumberBuff);
        PCVar1[1] = String1;

        Price2LongStr(SellPrice);
        sprintf(String5, "%s", NumberBuff);
        PCVar1[5] = String5;
    }

    sprintf(String7[1], "%s, %s", GetTextAddr(1195), GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(SellingTeam))));
    PCVar3[1] = String7[1];
    if (ImBuying) {
        Price2LongStr(SellPrice);
        sprintf(String1, "%s", NumberBuff);
        PCVar1[1] = String1;

        Price2LongStr(BuyPrice);
        sprintf(String5, "%s", NumberBuff);
        PCVar1[5] = String5;
    }

    if (PMW_GetNationBase() == 0 || PMW_GetNationBase() == 1) {
        Var1[4] = 53;
    } else {
        Var1[4] = 54;
    }
    Var1[5] = 0;
    Var1[6] = 0;
    Var1[7] = -1;
    Var1[8] = -1;

    if (Bids[0].Team != -1) {
        sprintf(String2, "%s %s %s%s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(Bids[0].Team))), Number2Str(Bids[0].Price * 100),
                GetTextAddr(Bids[0].Plus), GetTextAddr(Bids[0].Clause = -1));    // sets it, unlike the two below
    } else {
        sprintf(String2, "");
    }

    if (Bids[1].Team != -1) {
        sprintf(String3, "%s %s %s%s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(Bids[1].Team))), Number2Str(Bids[1].Price * 100),
                GetTextAddr(Bids[1].Plus), GetTextAddr(Bids[1].Clause));
    } else {
        sprintf(String3, "");
    }

    if (Bids[2].Team != -1) {
        sprintf(String4, "%s %s %s%s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(Bids[2].Team))), Number2Str(Bids[2].Price * 100),
                GetTextAddr(Bids[2].Plus), GetTextAddr(Bids[2].Clause));
    } else {
        sprintf(String4, "");
    }

    PCVar1[2] = String2;
    PCVar1[3] = String3;
    PCVar1[4] = String4;
}

/*
================
GetTheValues

The first offer and the price that the other side asks. A club never offers more than it is asked for.
================
*/
static void GetTheValues(void)
{
    if (ImBuying) {
        if (PMW_FindRealValuationByCalculation(ViewPlayer) > PMW_FindClubBudget(BuyingTeam)) {
            BuyPrice = PMW_FindClubBudget(BuyingTeam);
        } else {
            BuyPrice = PMW_FindRealValuationByCalculation(ViewPlayer);
        }

        SellPrice = PMW_FindBoardValuation(ViewPlayer);
        if (SellPrice < BuyPrice) {
            BuyPrice = SellPrice;
        }
    } else {
        if (PMW_GetManagersPrice(ViewPlayer) == -1) {
            SellPrice = PMW_FindRealValuationByCalculation(ViewPlayer);
        } else {
            SellPrice = PMW_GetManagersPrice(ViewPlayer);
        }

        BuyPrice = PMW_NegotiateHumanSalePrice(ViewPlayer, SellPrice, TimesHaveNegotiated, BuyingTeam, &HowHappyToStayInTalks, 0, 0);
        HowHappyToStayInTalks = 3000;
    }
}

/*
================
PriceUpDown

The circle adds Number to the player's price, the square takes it away. An offer stays within the club's budget.
================
*/
static short PriceUpDown(HOTSPOT_ITEM *HS_Ptr, ulong Number)
{
    long Btns;

    Btns = DoAllMouseButtons();

    if (Btns & BUTTON_CIRCLE) {
        if (ImBuying) {
            BuyPrice += Number;
            if (BuyPrice > PMW_FindClubBudget(BuyingTeam)) {
                BuyPrice = PMW_FindClubBudget(BuyingTeam);
                DoMessageBox(GetTextAddr(1115), 0);
            }
            return MENU_REDRAW;
        } else {
            SellPrice += Number;
        }
    } else if (Btns & BUTTON_SQUARE) {
        if (ImBuying) {
            BuyPrice -= Number;
            if (BuyPrice <= 0) {
                BuyPrice = 0;
            }
        } else {
            SellPrice -= Number;
            if (SellPrice <= 0) {
                SellPrice = 0;
            }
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
short Func_10_Mill(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 10000000);
}

/*
================
Func_1_Mill

Changes the price by 1,000,000
================
*/
short Func_1_Mill(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 1000000);
}

/*
================
Func_100_Thou

Changes the price by 100,000
================
*/
short Func_100_Thou(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 100000);
}

/*
================
Func_10_Thou

Changes the price by 10,000
================
*/
short Func_10_Thou(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 10000);
}

/*
================
Func_1_Thou

Changes the price by 1,000
================
*/
short Func_1_Thou(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 1000);
}

/*
================
Func_1_Hund

Changes the price by 100
================
*/
short Func_1_Hund(HOTSPOT_ITEM *HS_Ptr)
{
    return PriceUpDown(HS_Ptr, 100);
}

/*
================
Seal_Deal

Enters the bid that both sides agree on, for a player's place in the team that is free. Without one it leaves the menu open.
================
*/
short Seal_Deal(void)
{
    short slot;
    short bidposition;

    slot = PMW_FindBidInfoSlot();
    if (slot != -1) {
        if (PMW_GetBidPlayer(BuyingTeam, 0) == -1) {
            bidposition = 0;
        } else if (PMW_GetBidPlayer(BuyingTeam, 1) == -1) {
            bidposition = 1;
        } else if (PMW_GetBidPlayer(BuyingTeam, 2) == -1) {
            bidposition = 5;
        } else if (PMW_GetBidPlayer(BuyingTeam, 3) == -1) {
            bidposition = 11;
        }
    } else {
        switch (PMW_GetPositionType(ViewPlayer)) {
        case 0:
            bidposition = 0;
            break;

        case 1:
            bidposition = 1;
            break;

        case 2:
            bidposition = 5;
            break;

        case 3:
            bidposition = 11;
            break;
        }
    }

    if (PMW_SetBids(BuyingTeam, ViewPlayer, BuyPrice, bidposition, 0) != -1) {
        if (PMW_FindBidInfo(ViewPlayer) == -1) {
            PMW_SetBidInfo(ViewPlayer, slot);
        }
        ClearSales(ViewPlayer);
        decidewhere();
        return MENU_EXIT;
    }
    return MENU_REDRAW;
}

/*
================
Func_OfferTerms

Makes the offer: the other side answers with a new price, and has a little less patience. When the prices meet the deal is made; when the patience is
gone the talks end.
================
*/
static short Func_OfferTerms(HOTSPOT_ITEM *HS_Ptr)
{
    NewOfferFlag = FALSE;

    if (ImBuying) {
        SellPrice = PMW_NegotiateHumanBidPrice(ViewPlayer, BuyPrice, LastBidPrice, SellPrice, TimesHaveNegotiated, BuyingTeam,
                &HowHappyToStayInTalks, 0);
        TimesHaveNegotiated++;
        LastBidPrice = BuyPrice;
    } else {
        BuyPrice = PMW_NegotiateHumanSalePrice(ViewPlayer, SellPrice, TimesHaveNegotiated, BuyingTeam, &HowHappyToStayInTalks, 0, 0);
        TimesHaveNegotiated++;
    }

    if (HowHappyToStayInTalks > 100) {
        HowHappyToStayInTalks = 100;
    }

    if (ImBuying) {
        if (PMW_PriceRounding(SellPrice) <= PMW_PriceRounding(BuyPrice)) {
            return Seal_Deal();
        }
        if (HowHappyToStayInTalks < 0) {
            decidewhere();
            DoMessageBox(GetTextAddr(1108), 0);
            return MENU_EXIT;
        }
    } else {
        if (PMW_PriceRounding(SellPrice) == PMW_PriceRounding(BuyPrice)) {
            return Seal_Deal();
        }
        if (HowHappyToStayInTalks < 0) {
            decidewhere();
            DoMessageBox(GetTextAddr(1108), 0);
            return MENU_EXIT;
        }
    }

    Reject = TRUE;
    return MENU_REDRAW;
}

/*
================
Func_Accept

Takes the price of the other side
================
*/
static short Func_Accept(HOTSPOT_ITEM *HS_Ptr)
{
    if (ImBuying) {
        if (SellPrice > PMW_FindClubBudget(BuyingTeam)) {
            BuyPrice = PMW_FindClubBudget(BuyingTeam);
            DoMessageBox(GetTextAddr(1115), 0);
            return MENU_REDRAW;
        }
        BuyPrice = SellPrice;
    }
    return Seal_Deal();
}

/*
================
Func_QuitBidding

Ends the talks without a deal
================
*/
static short Func_QuitBidding(HOTSPOT_ITEM *HS_Ptr)
{
    ClearSales(ViewPlayer);
    decidewhere();
    return MENU_EXIT;
}

/*
================
Func_ClauseYes

Does nothing
================
*/
static short Func_ClauseYes(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_REDRAW;
}

/*
================
Func_ClauseNo

Does nothing
================
*/
static short Func_ClauseNo(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_REDRAW;
}

/*
================
Func_PlayerData

Shows the player. The talks go on when the player of the game comes back.
================
*/
static short Func_PlayerData(HOTSPOT_ITEM *HS_Ptr)
{
    MenuCameFrom = MENU_M_MN9;
    MenuOption = MENU_M_MN4;
    OldViewPlayer = ViewPlayer;
    GoneToPlayerInfoFromSellingScreen = TRUE;
    return MENU_EXIT;
}

/*
================
decidewhere

Where the menu goes after the talks: to the list of the bids when it came from there, to the player when he was to be bought, or to the main menu
================
*/
void decidewhere(void)
{
    if (IWentToTheBuySellScreenFromDecideMenu == TRUE) {
        PlayerMenu_CameFrom = MENU_M_MN9;
        MenuOption = 44;    // DoMainMenu() calls DecideMenu()
        IWentToTheBuySellScreenFromDecideMenu = FALSE;
        return;
    }
    if (ImBuying) {
        MenuOption = MENU_M_MN4;
        return;
    }
    PlayerMenu_CameFrom = MENU_M_MN9;
    MenuOption = MENU_A_MN1;
}

/*
================
DrawShades_Specials2

A dark box. Nothing calls it.
================
*/
void DrawShades_Specials2(short x, short y, short w, short h, short tabrows)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
}

/*
================
DrawShades_Specials

The two halves of the screen, each with a bar in the colours of its club: the buying one on the left, the selling one on the right
================
*/
void DrawShades_Specials(short x, short y, short w, short h, short tabrows)
{
    KitBallColoursT item;
    short Col1;    // our name
    short Col2;    // our name
    short R;    // our name
    short G;    // our name
    short B;    // our name
    short R2;    // our name
    short G2;    // our name
    short B2;    // our name

    DoColour(2, 0);

    Col1 = GetKit1ColForTeam(BuyingTeam);
    Col2 = GetKit2ColForTeam(BuyingTeam);
    item = KitBallColours2001[Col1];
    R = item.r;
    G = item.g;
    B = item.b;
    item = KitBallColours2001[Col2];
    R2 = item.r;
    G2 = item.g;
    B2 = item.b;

    DoTransFill(34, 110, 278, 324, 50);
    DoShadedTransFill(34, 110, 278, 30, R, G, B, R, G, B, R2, G2, B2, R2, G2, B2);

    Col1 = GetKit1ColForTeam(SellingTeam);
    Col2 = GetKit2ColForTeam(SellingTeam);
    item = KitBallColours2001[Col1];
    R = item.r;
    G = item.g;
    B = item.b;
    item = KitBallColours2001[Col2];
    R2 = item.r;
    G2 = item.g;
    B2 = item.b;

    DoTransFill(328, 110, 278, 324, 50);
    DoShadedTransFill(328, 110, 278, 30, R, G, B, R, G, B, R2, G2, B2, R2, G2, B2);
}

/*
================
DrawRejectSpecial

Says once that the offer was turned down
================
*/
static void DrawRejectSpecial(short x, short y, short w, short h, short tabrows)
{
    if (Reject) {
        Reject = FALSE;
        DoTransFill(x, y, w, h, 50);
        DoText(x + w / 2, y + h / 2, 873, ALIGN_CENTRE);
    }
}

/*
================
IllusionaryBistroExposure

The line with the player's name, country and position, his feet and his age, centred at x
================
*/
static void IllusionaryBistroExposure(short x, short y, short w, short h, short tabrow)
{
    short text_widths[5];
    short text_height;
    short width;    // our name

    text_widths[0] = RetTextAddrSize(StringA, NULL, &text_height);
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

/*
================
Func_AlterPrice

Raises the player's price with the circle or lowers it with the square, by a step that grows with the price. It stays between 0 and 99 million.
================
*/
static short Func_AlterPrice(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;
    long Money;

    Btns = DoAllMouseButtons();

    if (ImBuying) {
        Money = BuyPrice;
    } else {
        Money = SellPrice;
    }

    if (Btns & BUTTON_CIRCLE) {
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
    } else if (Btns & BUTTON_SQUARE) {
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
    }

    if (Money < 0) {
        Money = 0;
    }
    if (Money > 99000000) {
        Money = 99000000;
    }

    if (ImBuying) {
        BuyPrice = Money;
    } else {
        SellPrice = Money;
    }
    return MENU_REDRAW;
}

/*
================
MN9ShadedBox

The dark box behind the player's name
================
*/
void MN9ShadedBox(short x, short y, short w, short h, short Fill)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
}

MENU_ITEM BuyingScreen[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_ICON_SPTR, { { 173, 186, ALIGN_CENTRE, 0 } }, &Var1[4], NULL },
    { M_NUMBER_SPTR, { { 85, 184, ALIGN_CENTRE, 0 } }, Var2, NULL },
    { M_NUMBER_SPTR, { { 114, 184, ALIGN_CENTRE, 0 } }, &Var2[1], NULL },
    { M_NUMBER_SPTR, { { 143, 184, ALIGN_CENTRE, 0 } }, &Var2[2], NULL },
    { M_NUMBER_SPTR, { { 172, 184, ALIGN_CENTRE, 0 } }, &Var2[3], NULL },
    { M_NUMBER_SPTR, { { 201, 184, ALIGN_CENTRE, 0 } }, &Var2[4], NULL },
    { M_NUMBER_SPTR, { { 230, 184, ALIGN_CENTRE, 0 } }, &Var2[5], NULL },
    { M_NUMBER_SPTR, { { 259, 184, ALIGN_CENTRE, 0 } }, &Var2[6], NULL },
    { M_NUMBER_SPTR, { { 288, 184, ALIGN_CENTRE, 0 } }, &Var2[7], NULL },
    { M_HOTSPOT, { { 75, 174, 20, 20 } }, (void *) -1, Func_10_Mill },
    { M_HOTSPOT, { { 104, 174, 20, 20 } }, (void *) -1, Func_1_Mill },
    { M_HOTSPOT, { { 133, 174, 20, 20 } }, (void *) -1, Func_100_Thou },
    { M_HOTSPOT, { { 162, 174, 20, 20 } }, (void *) -1, Func_10_Thou },
    { M_HOTSPOT, { { 191, 174, 20, 20 } }, (void *) -1, Func_1_Thou },
    { M_HOTSPOT, { { 220, 174, 20, 20 } }, (void *) -1, Func_1_Hund },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 50, 320, 242, 30 } }, (void *) 96, Func_OfferTerms },
    { EXMTP_BUTTON_IMM, { { 50, 355, 242, 30 } }, (void *) 82, Func_Accept },
    { EXMTP_BUTTON_IMM, { { 50, 390, 242, 30 } }, (void *) 1214, Func_QuitBidding },
    { M_TEXT_PTR_CPTR, { { 467, 184, ALIGN_CENTRE, 0 } }, &PCVar1[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 340, 380, 260, 40 } }, DrawRejectSpecial, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM SellingScreen[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_ICON_SPTR, { { 473, 186, ALIGN_CENTRE, 0 } }, &Var1[4], NULL },
    { M_NUMBER_SPTR, { { 385, 184, ALIGN_CENTRE, 0 } }, Var2, NULL },
    { M_NUMBER_SPTR, { { 414, 184, ALIGN_CENTRE, 0 } }, &Var2[1], NULL },
    { M_NUMBER_SPTR, { { 443, 184, ALIGN_CENTRE, 0 } }, &Var2[2], NULL },
    { M_NUMBER_SPTR, { { 472, 184, ALIGN_CENTRE, 0 } }, &Var2[3], NULL },
    { M_NUMBER_SPTR, { { 501, 184, ALIGN_CENTRE, 0 } }, &Var2[4], NULL },
    { M_NUMBER_SPTR, { { 530, 184, ALIGN_CENTRE, 0 } }, &Var2[5], NULL },
    { M_NUMBER_SPTR, { { 559, 184, ALIGN_CENTRE, 0 } }, &Var2[6], NULL },
    { M_NUMBER_SPTR, { { 588, 184, ALIGN_CENTRE, 0 } }, &Var2[7], NULL },
    { M_HOTSPOT, { { 375, 174, 20, 20 } }, (void *) -1, Func_10_Mill },
    { M_HOTSPOT, { { 404, 174, 20, 20 } }, (void *) -1, Func_1_Mill },
    { M_HOTSPOT, { { 433, 174, 20, 20 } }, (void *) -1, Func_100_Thou },
    { M_HOTSPOT, { { 462, 174, 20, 20 } }, (void *) -1, Func_10_Thou },
    { M_HOTSPOT, { { 491, 174, 20, 20 } }, (void *) -1, Func_1_Thou },
    { M_HOTSPOT, { { 520, 174, 20, 20 } }, (void *) -1, Func_1_Hund },
    { M_TEXT_PTR_CPTR, { { 173, 184, ALIGN_CENTRE, 0 } }, &PCVar1[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 42, 380, 260, 40 } }, DrawRejectSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 348, 320, 242, 30 } }, (void *) 1215, Func_OfferTerms },
    { EXMTP_BUTTON_IMM, { { 348, 355, 242, 30 } }, (void *) 82, Func_Accept },
    { EXMTP_BUTTON_IMM, { { 348, 390, 242, 30 } }, (void *) 1214, Func_QuitBidding },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN9[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN9, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu2, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1659, NULL },
    { M_SPECIAL, { { 32, 68, 576, 30 } }, MN9ShadedBox, NULL },
    { M_SPECIAL, { { 32, 68, 576, 30 } }, Draw_OutlineSpecial, NULL },
    { M_SPECIAL, { { 320, 70, 0, 0 } }, IllusionaryBistroExposure, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DrawShades_Specials, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_PTR_CPTR, { { 173, 112, ALIGN_TOP, 0 } }, PCVar3, NULL },
    { M_TEXT_IMM, { { 173, 146, ALIGN_TOP, 0 } }, (void *) 96, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_PTR_CPTR, { { 467, 112, ALIGN_TOP, 0 } }, &PCVar3[1], NULL },
    { M_TEXT_IMM, { { 467, 146, ALIGN_TOP, 0 } }, (void *) 1196, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 574, Func_PlayerData },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
