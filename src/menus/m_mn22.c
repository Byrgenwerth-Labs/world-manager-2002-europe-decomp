// m_mn22.c -- whether a player is to go to the club that offers for him

#include "common.h"

static void PlayerName(short x, short y, short w, short h, short tabrow);

static char StringA[100];
static char StringB[100];

/*
================
Init_M_MN22

Asks whether a player is to go to the club that offers for him
================
*/
void Init_M_MN22(void)
{
    if (IsItNewMenu()) {
        Auto_SetUp_Menus(3);
    }

    Var1[0] = PMW_GetPlayerNameNo(ViewPlayer);
    Var1[2] = PMW_GetTeamNameNo(BuyingTeam);
    Var2[0] = PMW_GetTeamNameNo(ViewSquad);

    sprintf(StringA, "%s, %s, %s ", GetTextAddr(PMW_GetPlayerNameNo(ViewPlayer)), GetTextAddr(PMW_GetNationalityNo(PMW_GetNationality(ViewPlayer))),
            GetTextAddr(PMW_GetPositionType(ViewPlayer) + 564));
    sprintf(StringB, ", %d %s", PMW_GetAge(ViewPlayer), GetTextAddr(185));
}

/*
================
PlayerName

The line with the player's name, country and position, his feet and his age, centred at x
================
*/
static void PlayerName(short x, short y, short w, short h, short tabrow)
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

/*
================
Func_YES

Back to the player. Both answers do the same, for ClearSales() is empty.
================
*/
short Func_YES(HOTSPOT_ITEM *HS_Ptr)
{
    ClearSales(ViewPlayer);
    MenuOption = MENU_M_MN4;
    PlayerMenu_CameFrom = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_NO

Back to the player
================
*/
short Func_NO(HOTSPOT_ITEM *HS_Ptr)
{
    ClearSales(ViewPlayer);
    MenuOption = MENU_M_MN4;
    PlayerMenu_CameFrom = MENU_A_MN1;
    return MENU_EXIT;
}

MENU_ITEM Menu_M_MN22[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN22, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_SPECIAL, { { 80, 78, 480, 352 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1796, NULL },
    { M_TEXT_SPTR, { { 80, 21, ALIGN_LEFT, 2 } }, Var2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_SPECIAL, { { 320, 120, 0, 0 } }, PlayerName, NULL },
    { M_TEXT_IMM, { { 320, 220, ALIGN_TOP, 0 } }, (void *) 798, NULL },
    { M_TEXT_SPTR, { { 320, 290, ALIGN_TOP, 0 } }, &Var1[2], NULL },
    { EXMTP_BUTTON_IMM, { { 108, 350, 200, 30 } }, (void *) 249, Func_YES },
    { EXMTP_BUTTON_IMM, { { 312, 350, 200, 30 } }, (void *) 248, Func_NO },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
