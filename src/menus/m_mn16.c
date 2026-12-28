// m_mn16.c -- the player types the name of his manager

#include "common.h"

static short Func_Letter(short Let);
static short Func_Letter_1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_5(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_6(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_7(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_8(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_9(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_10(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_11(HOTSPOT_ITEM *HS_Ptr);
static short Func_Delete(HOTSPOT_ITEM *HS_Ptr);
static short Func_Return(HOTSPOT_ITEM *HS_Ptr);
static void DrawChars(short x0, short y0, short w, short h, short tabrow);
static void Func_Flash(short x, short y, short w, short h, short f);
static void MMN16Special(short x, short y, short w, short h, short tabrow);

static short Letter;
static char alphabet[56];

/*
================
Init_M_MN16

Fills the table of the letters, empties the name and takes the picture with the keyboard of the version's language.
================
*/
void Init_M_MN16(void)
{
    if (IsItNewMenu()) {
        DisableEscapeButton();
        sprintf(alphabet, "ABCDEFGHIJKLMNOPQRSTUVWXYZ ._-!()");
        strcpy(PlayerManagerName, "");
        Letter = strlen(PlayerManagerName);
        Var1[5] = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_FindHumanTeam()));
        if (Main_Lang == NATION_ENGLAND) {
            Var2[0] = B_FrontKeyboard;
        } else if (Main_Lang == NATION_PORTUGAL) {
            Var2[0] = B_FrontKeyboardP;
        } else if (Main_Lang == NATION_FRANCE) {
            Var2[0] = B_KeyBoardF;
        } else {
            Var2[0] = B_FrontKeyboard;
        }
    }
}

/*
================
Func_Letter

Adds a letter of the alphabet to the name, if there is room for it
================
*/
static short Func_Letter(short Let)
{
    short x;
    short y;

    if (Letter > 11) {
        return MENU_NOEXIT;
    }
    RetTextAddrSize(PlayerManagerName, &x, &y);
    if (x > 130) {
        return MENU_NOEXIT;
    }

    PlayerManagerName[Letter] = alphabet[Let];
    Letter++;
    PlayerManagerName[Letter] = '\0';
    return MENU_REDRAW;
}

/*
================
Func_Letter_1

The first letter of a row of the keyboard; the next ten functions have the others
================
*/
static short Func_Letter_1(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Letter(HS_Ptr->HS_TabRowNum * 11);
}

/*
================
Func_Letter_2
================
*/
static short Func_Letter_2(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Letter(HS_Ptr->HS_TabRowNum * 11 + 1);
}

/*
================
Func_Letter_3
================
*/
static short Func_Letter_3(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Letter(HS_Ptr->HS_TabRowNum * 11 + 2);
}

/*
================
Func_Letter_4
================
*/
static short Func_Letter_4(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Letter(HS_Ptr->HS_TabRowNum * 11 + 3);
}

/*
================
Func_Letter_5
================
*/
static short Func_Letter_5(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Letter(HS_Ptr->HS_TabRowNum * 11 + 4);
}

/*
================
Func_Letter_6
================
*/
static short Func_Letter_6(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Letter(HS_Ptr->HS_TabRowNum * 11 + 5);
}

/*
================
Func_Letter_7
================
*/
static short Func_Letter_7(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Letter(HS_Ptr->HS_TabRowNum * 11 + 6);
}

/*
================
Func_Letter_8
================
*/
static short Func_Letter_8(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Letter(HS_Ptr->HS_TabRowNum * 11 + 7);
}

/*
================
Func_Letter_9
================
*/
static short Func_Letter_9(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Letter(HS_Ptr->HS_TabRowNum * 11 + 8);
}

/*
================
Func_Letter_10
================
*/
static short Func_Letter_10(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Letter(HS_Ptr->HS_TabRowNum * 11 + 9);
}

/*
================
Func_Letter_11
================
*/
static short Func_Letter_11(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Letter(HS_Ptr->HS_TabRowNum * 11 + 10);
}

/*
================
Func_Delete

Takes the last letter of the name away
================
*/
static short Func_Delete(HOTSPOT_ITEM *HS_Ptr)
{
    if (Letter <= 0) {
        return MENU_NOEXIT;
    }
    PlayerManagerName[Letter] = ' ';
    Letter--;
    PlayerManagerName[Letter] = '\0';
    return MENU_REDRAW;
}

/*
================
Func_Return

Goes on to the next menu; an empty name becomes a standard one. Shows a message that stays while the game gets ready.
================
*/
static short Func_Return(HOTSPOT_ITEM *HS_Ptr)
{
    if (strcmp("", PlayerManagerName) == 0) {
        strcpy(PlayerManagerName, GetTextAddr(861));
    }
    MenuOption = MENU_A_MN1;
    DoBackground(0);
    FinishedDrawing();
    DoGraphic(320, 240, I_MessageBlock, ALIGN_CENTRE);
    DoFont(1);
    DoColour(1, FCOL_White);
    DoFont(2);
    DoBGRestore(640, 0, 175, 42, ALIGN_TOPRIGHT);
    DoTextAddr(570, 20, Datestring1, ALIGN_BOTTOMRIGHT);
    DoTextAddr(570, 18, Datestring2, ALIGN_TOPRIGHT);
    DoFont(1);
    DoText(320, 216, 1728, ALIGN_CENTRE);
    return MENU_EXIT;
}

/*
================
DrawChars

The keyboard: three rows of eleven letters
================
*/
static void DrawChars(short x0, short y0, short w, short h, short tabrow)
{
    short i;
    short j;

    for (j = 0; j < 3; j++) {
        for (i = 0; i < 11; i++) {
            DoChar(x0 + i * 48 + 18, y0 + j * 34 + 9, alphabet[j * 11 + i], ALIGN_CENTRE);
        }
    }
}

static MENU_ITEM Menu_Alphabet[] = {
    { M_HOTSPOT, { { 7, 7, 37, 24 } }, (void *) -1, Func_Letter_1 },
    { M_HOTSPOT, { { 55, 7, 37, 24 } }, (void *) -1, Func_Letter_2 },
    { M_HOTSPOT, { { 103, 7, 37, 24 } }, (void *) -1, Func_Letter_3 },
    { M_HOTSPOT, { { 151, 7, 37, 24 } }, (void *) -1, Func_Letter_4 },
    { M_HOTSPOT, { { 199, 7, 37, 24 } }, (void *) -1, Func_Letter_5 },
    { M_HOTSPOT, { { 247, 7, 37, 24 } }, (void *) -1, Func_Letter_6 },
    { M_HOTSPOT, { { 295, 7, 37, 24 } }, (void *) -1, Func_Letter_7 },
    { M_HOTSPOT, { { 343, 7, 37, 24 } }, (void *) -1, Func_Letter_8 },
    { M_HOTSPOT, { { 391, 7, 37, 24 } }, (void *) -1, Func_Letter_9 },
    { M_HOTSPOT, { { 439, 7, 37, 24 } }, (void *) -1, Func_Letter_10 },
    { M_HOTSPOT, { { 487, 7, 37, 24 } }, (void *) -1, Func_Letter_11 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
Func_Flash

The cursor behind the name, which is there and gone by turns
================
*/
static void Func_Flash(short x, short y, short w, short h, short f)
{
    DoFont(1);
    x += RetTextAddrSize(PlayerManagerName, NULL, NULL) / 2;
    DoBGRestore(x, y, RetTextAddrSize("_", NULL, NULL), 40, ALIGN_LEFT);
    if (f) {
        DoTextAddr(x, y, "_", ALIGN_LEFT);
    }
}

/*
================
MMN16Special

The name as far as it is typed
================
*/
static void MMN16Special(short x, short y, short w, short h, short tabrow)
{
    DoFont(1);
    DoTextAddr(x, y, PlayerManagerName, ALIGN_CENTRE);
}

static SPECIAL_ANIMATION Flash = { 10, 2, Func_Flash };

MENU_ITEM Menu_M_MN16[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN16, NULL },
    { M_BACKGROUND_SPTR, { { 0, 0, 0, 0 } }, Var2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 61, 182, -1, -1 } }, DrawChars, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 871, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 55, 170, 3, 34 } }, Menu_Alphabet, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 320, 100, ALIGN_CENTRE, 10 } }, MMN16Special, NULL },
    { M_ANIMATION, { { 320, 100, 10, 10 } }, &Flash, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 237, 359, ALIGN_CENTRE, 0 } }, (void *) 870, NULL },
    { M_TEXT_IMM, { { 402, 359, ALIGN_CENTRE, 0 } }, (void *) 75, NULL },
    { M_HOTSPOT, { { 161, 342, 153, 34 } }, (void *) -1, Func_Delete },
    { M_HOTSPOT, { { 326, 342, 153, 34 } }, (void *) -1, Func_Return },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
