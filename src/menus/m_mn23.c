// m_mn23.c -- the first screen: a new game or a saved one

#include "common.h"

static short Func_ViewReplay(HOTSPOT_ITEM *HS_Ptr);
static short Func_Continue_Game(HOTSPOT_ITEM *HS_Ptr);
static short Func_NewGame(HOTSPOT_ITEM *HS_Ptr);
static void Func_ReadPointer(short Startx, short Starty, short Width, short Height, short FrameNum);

static int SaidGoodbye;
static bool FirstDraw;
static byte Area[3];

static SPECIAL_ANIMATION ReadPointer;

/*
================
Init_M_MN23

The first screen: a new game or a saved one. Both are pictures in the language of the game.
================
*/
void Init_M_MN23(void)
{
    if (IsItNewMenu()) {
        SaidGoodbye = FALSE;
        Auto_SetUp_Menus(4);
        DefaultHotspot(40, 220);
        ReplaceCursorAt(40, 220);
    }

    if (Language == 0) {
        Var1[0] = I_ngblock;
        Var1[1] = I_cgblock;
        Var1[3] = B_FRONT;
    } else if (Language == 2) {
        Var1[0] = I_ngblockGer;
        Var1[1] = I_cgblockGer;
        Var1[3] = B_FRONTGer;
    } else if (Language == 1) {
        Var1[0] = I_ngblockFre;
        Var1[1] = I_cgblockFre;
        Var1[3] = B_FRONTFre;
    } else if (Language == 3) {
        Var1[0] = I_ngblockIta;
        Var1[1] = I_cgblockIta;
        Var1[3] = B_FRONTIta;
    } else if (Language == 5) {
        Var1[0] = I_ngblockPor;
        Var1[1] = I_cgblockPor;
        Var1[3] = B_FRONTPor;
    } else {
        Var1[0] = I_ngblock;
        Var1[1] = I_cgblock;
        Var1[3] = B_FRONT;
    }
}

/*
================
Func_Continue_Game

To the saved games
================
*/
static short Func_Continue_Game(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_S_MN13;
    return MENU_EXIT;
}

/*
================
Func_ViewReplay

To the saved replays. Nothing refers to this one.
================
*/
static short Func_ViewReplay(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_S_MN13_3;
    return MENU_EXIT;
}

/*
================
Func_NewGame

Starts a new game, in the country of the language
================
*/
static short Func_NewGame(HOTSPOT_ITEM *HS_Ptr)
{
    SetNation(Main_Lang);
    ViewSquad = PMW_FindHumanTeam();
    MenuOption = 0;    // DoMainMenu() starts the game and goes on to MENU_M_MN16
    Display_PointlessButtonHelp();
    return MENU_EXIT;
}

/*
================
Func_ReadPointer

Shows the picture that the pointer is on and takes away the other one. Nothing uses the animation that calls it.
================
*/
static void Func_ReadPointer(short Startx, short Starty, short Width, short Height, short FrameNum)
{
    static short OldMouseX;
    static short OldMouseY;
    short MouseX;
    short MouseY;
    long MouseButtons;
    short xs;
    short ys;

    DoMouseCoords(&MouseX, &MouseY, &MouseButtons);

    if (OldMouseY != MouseY || FirstDraw == TRUE) {
        FirstDraw = FALSE;

        if (MouseY >= 94 && MouseY < 194 && Area[0] == FALSE) {
            RetGraphicSize(Var1[1], &xs, &ys);
            DoBGRestore(57, 192, xs, ys, ALIGN_TOPLEFT);
            DoGraphic(57, 64, Var1[0], ALIGN_TOPLEFT);
            Area[0] = TRUE;
            Area[1] = FALSE;
        } else if (MouseY >= 220 && MouseY < 320 && Area[1] == FALSE) {
            RetGraphicSize(Var1[0], &xs, &ys);
            DoBGRestore(57, 64, xs, ys, ALIGN_TOPLEFT);
            DoGraphic(57, 192, Var1[1], ALIGN_TOPLEFT);
            Area[0] = FALSE;
            Area[1] = TRUE;
            Area[2] = FALSE;
        }
    }

    OldMouseX = MouseX;
    OldMouseY = MouseY;
}

static SPECIAL_ANIMATION ReadPointer = { 0, 1, Func_ReadPointer };

MENU_ITEM Menu_M_MN23[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN23, NULL },
    { M_BACKGROUND_SPTR, { { 0, 0, 0, 0 } }, &Var1[3], NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_HOTSPOT, { { 40, 94, 560, 99 } }, (void *) -1, Func_NewGame },
    { M_HOTSPOT, { { 40, 220, 560, 99 } }, (void *) -1, Func_Continue_Game },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
