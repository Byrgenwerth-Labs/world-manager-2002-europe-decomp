// s_mn18.c -- an empty menu

#include "common.h"

static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };
static char StringA[40];
static char StringB[40];
static char StringC[40];
static short TeamName;
static short PlayerPosition;
static short Age;

/*
================
Init_S_MN18

Does nothing
================
*/
void Init_S_MN18(void)
{
}

MENU_ITEM Menu_S_MN18[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_S_MN18, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
