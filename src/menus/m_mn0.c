// m_mn0.c -- the menu in which the player picks the country that he manages

#include "common.h"

static MENU_ITEM NewTable[];
static MENU_ITEM EngItaScoTable[];
static MENU_ITEM DutchTable[];
static MENU_ITEM FrenchTable[];
static MENU_ITEM GermanTable[];

/*
================
Func_NATION_1

England
================
*/
short Func_NATION_1(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_NATION(HS_Ptr, NATION_ENGLAND);
}

/*
================
Func_NATION_2

Scotland
================
*/
short Func_NATION_2(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_NATION(HS_Ptr, NATION_SCOTLAND);
}

/*
================
Func_NATION_3

Italy
================
*/
short Func_NATION_3(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_NATION(HS_Ptr, NATION_ITALY);
}

/*
================
Func_NATION_4

Germany
================
*/
short Func_NATION_4(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_NATION(HS_Ptr, NATION_GERMANY);
}

/*
================
Func_NATION_5

Spain
================
*/
short Func_NATION_5(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_NATION(HS_Ptr, NATION_SPAIN);
}

/*
================
Func_NATION_6

The Netherlands
================
*/
short Func_NATION_6(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_NATION(HS_Ptr, NATION_NETHERLANDS);
}

/*
================
Func_NATION_7

France
================
*/
short Func_NATION_7(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_NATION(HS_Ptr, NATION_FRANCE);
}

/*
================
Func_NATION_8

Portugal
================
*/
short Func_NATION_8(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_NATION(HS_Ptr, NATION_PORTUGAL);
}

/*
================
Func_NATION_9

Belgium
================
*/
short Func_NATION_9(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_NATION(HS_Ptr, NATION_BELGIUM);
}

/*
================
Func_NATION

The player manages this country from now on
================
*/
short Func_NATION(HOTSPOT_ITEM *HS_Ptr, short Nation)
{
    SetNation(Nation);
    MenuOption = 0;
    Display_PointlessButtonHelp();
    return MENU_EXIT;
}

static MENU_ITEM NewTable[] = {
    { M_TEXT_IMM, { { 168, 194, ALIGN_CENTRE, 0 } }, (void *) 2310, Func_NATION_1 },
    { M_TEXT_IMM, { { 472, 194, ALIGN_CENTRE, 0 } }, (void *) 2313, Func_NATION_4 },
    { M_TEXT_IMM, { { 168, 374, ALIGN_CENTRE, 0 } }, (void *) 2312, Func_NATION_3 },
    { M_TEXT_IMM, { { 472, 374, ALIGN_CENTRE, 0 } }, (void *) 2316, Func_NATION_7 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM EngItaScoTable[] = {
    { M_TEXT_IMM, { { 187, 340, ALIGN_CENTRE, 0 } }, (void *) 304, Func_NATION_1 },
    { M_TEXT_IMM, { { 465, 340, ALIGN_CENTRE, 0 } }, (void *) 2311, Func_NATION_2 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM DutchTable[] = {
    { M_TEXT_IMM, { { 126, 340, ALIGN_CENTRE, 0 } }, (void *) 309, Func_NATION_6 },
    { M_TEXT_IMM, { { 318, 340, ALIGN_CENTRE, 0 } }, (void *) 319, Func_NATION_9 },
    { M_TEXT_IMM, { { 510, 340, ALIGN_CENTRE, 0 } }, (void *) 304, Func_NATION_1 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM FrenchTable[] = {
    { M_TEXT_IMM, { { 126, 340, ALIGN_CENTRE, 0 } }, (void *) 310, Func_NATION_7 },
    { M_TEXT_IMM, { { 318, 340, ALIGN_CENTRE, 0 } }, (void *) 304, Func_NATION_1 },
    { M_TEXT_IMM, { { 510, 340, ALIGN_CENTRE, 0 } }, (void *) 319, Func_NATION_9 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM GermanTable[] = {
    { M_TEXT_IMM, { { 126, 340, ALIGN_CENTRE, 0 } }, (void *) 307, Func_NATION_4 },
    { M_TEXT_IMM, { { 318, 340, ALIGN_CENTRE, 0 } }, (void *) 304, Func_NATION_1 },
    { M_TEXT_IMM, { { 510, 340, ALIGN_CENTRE, 0 } }, (void *) 310, Func_NATION_7 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
Init_M_MN0

Sets up the menu with the four countries that this version has: England, Italy, Germany and France. The tables for other versions aren't used.
================
*/
void Init_M_MN0(void)
{
    if (IsItNewMenu()) {
        DisableEscapeButton();

        if (Main_Lang == NATION_GERMANY) {
            DefaultHotspot(126, 340);
        } else if (Main_Lang == NATION_FRANCE) {
            DefaultHotspot(126, 340);
        } else if (Main_Lang == NATION_NETHERLANDS) {
            DefaultHotspot(126, 340);
        }

        Var1[0] = B_LANG;
        TablePtr1 = NewTable;
    }

    Auto_SetUp_Menus(0);
    CurrentDivision = 0;
}

MENU_ITEM Menu_M_MN0[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN0, NULL },
    { M_BACKGROUND_SPTR, { { 0, 0, 0, 0 } }, Var1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 459, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};

/*
================
Display_PointlessButtonHelp

Puts a line of text, 749, at the top of the screen
================
*/
void Display_PointlessButtonHelp(void)
{
    DoFont(1);
    DoColour(1, FCOL_White);
    DoText(320, 21, 749, ALIGN_CENTRE);
    FinishedDrawing();
}
