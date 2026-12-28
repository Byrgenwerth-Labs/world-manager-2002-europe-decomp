// m_mn50.c -- the menu of the day's matches when it comes up by itself, and the tables that it shares with j_mn13.c

#include "common.h"

MENU_ITEM ChampTable2[] = {
    { M_SPECIAL, { { 0, 0, 436, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var3, NULL },
    { M_SPECIAL, { { 0, 0, 162, 20 } }, DrawTeamPanel_Special, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var6, NULL },
    { M_SPECIAL, { { 214, 0, 162, 20 } }, DrawTeamPanel_Special, NULL },
    { M_TEXT_SPTR, { { 188, 2, ALIGN_TOP, 2 } }, Var15, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_SPTR, { { 434, 2, ALIGN_TOPRIGHT, 2 } }, Var16, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
MENU_ITEM AggTable2[] = {
    { M_SPECIAL, { { 0, 0, 436, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var3, NULL },
    { M_SPECIAL, { { 0, 0, 162, 20 } }, DrawTeamPanel_Special, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var6, NULL },
    { M_SPECIAL, { { 274, 0, 162, 20 } }, DrawTeamPanel_Special, NULL },
    { M_TEXT_SPTR, { { 194, 2, ALIGN_TOP, 2 } }, Var15, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Cyan, NULL },
    { M_NUMBER_SPTR, { { 232, 2, ALIGN_TOPRIGHT, 2 } }, Var11, NULL },
    { M_TEXT_SPTR, { { 242, 2, ALIGN_TOP, 2 } }, Var13, NULL },
    { M_NUMBER_SPTR, { { 252, 2, ALIGN_TOPLEFT, 2 } }, Var12, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
MENU_ITEM FixtureTable2[] = {
    { M_SPECIAL, { { 0, 0, 436, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var3, NULL },
    { M_SPECIAL, { { 0, 0, 162, 20 } }, DrawTeamPanel_Special, NULL },
    { M_TEXT_SPTR, { { 218, 2, ALIGN_TOP, 2 } }, Var15, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var6, NULL },
    { M_SPECIAL, { { 274, 0, 162, 20 } }, DrawTeamPanel_Special, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
MENU_ITEM Menu_M_MN50[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_J_MN13_AND_M_MN50, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 887, NULL },
    { M_TEXT_PTR_CPTR, { { 250, 90, ALIGN_CENTRE, 4 } }, PCVar1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_TABLE_PTR, { { 32, 110, 0, 20 } }, &TablePtr3, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr2, NULL },
    { M_TEXT_IMM, { { 320, 467, ALIGN_CENTRE, 0 } }, (void *) 69, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 320, 456, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
