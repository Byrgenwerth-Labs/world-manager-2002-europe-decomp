// g_mn6.c -- help for the tactics

#include "common.h"

static void Init_G_MN6(void);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static void Func_ONExit(void);
static void Special(short x0, short y0, short w, short h, short tabrow);

static char TotalyPointless[6][30];
static char *TempStr;
static char *LinePtrs[101];
static int NumLines;
static short Offset;
static char DisplayingWhat;

static MENU_ITEM ArrowHS[];
static MENU_ITEM BlankHS[];

/*
================
Init_G_MN6

Sets up a screen of help for the tactics: 20 lines of a long text, arrows when it has more, and beside it the names of the parts of the screen that it
is about, with those lit up that belong to the text
================
*/
static void Init_G_MN6(void)
{
    static char OldDisplayingWhat;
    static short TextLookUp[5] = { 1339, 1342, 1341, 1340, 1585 };

    if (IsItNewMenu()) {
        Offset = 0;
        DisplayingWhat = 4;
        OldDisplayingWhat = 1;
        Auto_SetUp_Menus(2);

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown);
        EmployButton(BUTTON_TRIANGLE, Func_Back);
    }

    if (OldDisplayingWhat != DisplayingWhat) {
        DoFont(2);
        if (TempStr) {
            FreeMemory((void **) &TempStr);
        }
        AllocateMemory((void **) &TempStr, strlen(GetTextAddr(TextLookUp[DisplayingWhat])) + 2, MEMORY_MANUAL_NO_MOVE);
        strcpy(TempStr, GetTextAddr(TextLookUp[DisplayingWhat]));
        TempStr[strlen(TempStr) + 1] = '\0';
        NumLines = SplitTextForLayout(TempStr, LinePtrs, 330);
        if (NumLines > 20) {
            TablePtr4 = ArrowHS;
        } else {
            TablePtr4 = BlankHS;
        }
        OldDisplayingWhat = DisplayingWhat;
        Offset = 0;
    }

    sprintf(TotalyPointless[0], "%s 2", GetTextAddr(567));
    sprintf(TotalyPointless[1], "%s 1", GetTextAddr(567));
    sprintf(TotalyPointless[2], "%s 2", GetTextAddr(609));
    sprintf(TotalyPointless[3], "%s 1", GetTextAddr(609));
    sprintf(TotalyPointless[4], "%s 2", GetTextAddr(608));
    sprintf(TotalyPointless[5], "%s 1", GetTextAddr(608));

    PCVar1[0] = TotalyPointless[0];
    PCVar1[1] = TotalyPointless[1];
    PCVar1[2] = TotalyPointless[2];
    PCVar1[3] = TotalyPointless[3];
    PCVar1[4] = TotalyPointless[4];
    PCVar1[5] = TotalyPointless[5];

    Var1[0] = Var1[1] = Var1[2] = Var1[3] = Var1[4] = Var1[5] = FCOL_Cyan;
    Var1[10] = Var1[11] = Var1[12] = Var1[13] = Var1[14] = FCOL_White;

    switch (DisplayingWhat) {
    case 0:
        Var1[10] = FCOL_Highlight;
        Var1[6] = FCOL_Highlight;
        break;
    case 1:
        Var1[11] = FCOL_Highlight;
        Var1[0] = FCOL_Highlight;
        Var1[1] = FCOL_Highlight;
        break;
    case 2:
        Var1[12] = FCOL_Highlight;
        Var1[2] = FCOL_Highlight;
        Var1[3] = FCOL_Highlight;
        break;
    case 3:
        Var1[13] = FCOL_Highlight;
        Var1[4] = FCOL_Highlight;
        Var1[5] = FCOL_Highlight;
        break;
    case 4:
        Var1[14] = FCOL_Highlight;
        break;
    }
}

/*
================
Func_Back

Back to the tactics
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_J_MN2;
    return MENU_EXIT;
}

/*
================
Func_ScrollUp

20 lines back in the text
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (Offset == 0) {
        return MENU_NOEXIT;
    }

    if (Offset - 20 >= 0) {
        Offset -= 20;
    } else {
        Offset = 0;
    }

    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

To the last 20 lines of the text
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (Offset == NumLines - 20) {
        return MENU_NOEXIT;
    }

    // BUG: the comparison is the wrong way round, so one press goes to the last 20 lines
    if (Offset + 20 >= NumLines) {
        Offset += 20;
    } else {
        Offset = NumLines - 20;
    }

    return MENU_REDRAW;
}

/*
================
Func_ONExit

Gives the memory of the text back when the screen is left
================
*/
static void Func_ONExit(void)
{
    FreeMemory((void **) &TempStr);
}

/*
================
Special

Draws the 20 lines of the text
================
*/
static void Special(short x0, short y0, short w, short h, short tabrow)
{
    short i;
    short ysize;

    DoFont(2);
    RetCharSize(' ', NULL, &ysize);
    DoColour(1, FCOL_White);
    DoColour(2, 0);

    for (i = 0; i < 20; i++) {
        if (i + Offset <= NumLines) {
            DoTextAddr(x0, ysize * i + y0, LinePtrs[i + Offset], ALIGN_TOPLEFT);
        }
    }
}

static MENU_ITEM ArrowHS[] = {
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM BlankHS[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

MENU_ITEM Menu_G_MN6[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_G_MN6, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_ICON_IMM, { { 375, 100, ALIGN_TOPLEFT, 0 } }, (void *) I_IsoIcon, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1338, NULL },
    { M_DRAWCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) 0xCCCC00, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var1, NULL },
    { M_TEXT_PTR_CPTR, { { 484, 129, ALIGN_CENTRE, 0 } }, PCVar1, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[1], NULL },
    { M_TEXT_PTR_CPTR, { { 484, 178, ALIGN_CENTRE, 0 } }, &PCVar1[1], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[2], NULL },
    { M_TEXT_PTR_CPTR, { { 484, 227, ALIGN_CENTRE, 0 } }, &PCVar1[2], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[3], NULL },
    { M_TEXT_PTR_CPTR, { { 484, 276, ALIGN_CENTRE, 0 } }, &PCVar1[3], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[4], NULL },
    { M_TEXT_PTR_CPTR, { { 484, 325, ALIGN_CENTRE, 0 } }, &PCVar1[4], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[5], NULL },
    { M_TEXT_PTR_CPTR, { { 484, 374, ALIGN_CENTRE, 0 } }, &PCVar1[5], NULL },
    { M_LINE, { { 378, 154, 213, 0 } }, (void *) -1, NULL },
    { M_LINE, { { 378, 203, 213, 0 } }, (void *) -1, NULL },
    { M_LINE, { { 378, 252, 213, 0 } }, (void *) -1, NULL },
    { M_LINE, { { 378, 301, 213, 0 } }, (void *) -1, NULL },
    { M_LINE, { { 378, 350, 213, 0 } }, (void *) -1, NULL },
    { M_SPECIAL, { { 34, 90, 560, 400 } }, Special, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr4, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 462, ALIGN_CENTRE, 0 } }, Func_ONExit, NULL }
};
