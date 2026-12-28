// s_mn20.c -- the end of the game

#include "common.h"

static void Init_S_MN20(void);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);

bool IveAlreadyDoneFergiesShit = FALSE;

/*
================
Init_S_MN20

The end of the game: a picture in the language of the game, and SvenScore below it
================
*/
static void Init_S_MN20(void)
{
    if (IsItNewMenu()) {
        IveAlreadyDoneFergiesShit = TRUE;
        LVar1[0] = SvenScore;

        if (Language == 0) {
            Var2[0] = B_Fergie;
        } else if (Language == 1) {
            Var2[0] = B_FreEnd;
        } else if (Language == 5) {
            Var2[0] = B_PorEnd;
        } else {
            Var2[0] = B_Fergie;
        }
    }

    EmployButton(BUTTON_TRIANGLE, Func_Done);
    Auto_SetUp_Menus(4);
}

/*
================
Func_Done

Back to the first screen
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN23;
    return MENU_EXIT;
}

MENU_ITEM Menu_S_MN20[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_S_MN20, NULL },
    { M_BACKGROUND_SPTR, { { 0, 0, 0, 0 } }, Var2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 0, NULL },
    { M_TEXT_IMM, { { 320, 327, ALIGN_CENTRE, 0 } }, (void *) 1117, NULL },
    { M_TEXT_IMM, { { 320, 362, ALIGN_CENTRE, 0 } }, (void *) 2553, NULL },
    { M_NUMBER_LPTR, { { 320, 397, ALIGN_CENTRE, 0 } }, LVar1, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
