// s_mn23.c -- the screen that shows who has won the World Cup

#include "common.h"

/*
================
DrawMenu_S_MN23

Shows the team that has won the World Cup and waits until the triangle button is pressed and let go
================
*/
void DrawMenu_S_MN23(void)
{
    short mouse_x;
    short mouse_y;
    long mouse_buttons;
    bool Flag = FALSE;
    short debounce = FALSE;
    short Winner;    // our name

    if (Language == 0) {
        DoBackground(B_WCWin);
    } else if (Language == 5) {
        DoBackground(B_WCWINPor);
    } else if (Language == 1) {
        DoBackground(B_WCWINPor);
    } else {
        DoBackground(B_WCWin);
    }

    BGComplete();

    DoFont(1);
    DoText(320, 21, 661, ALIGN_CENTRE);

    DoFont(0);

    Winner = PMW_GetWorldCupVictor();
    DoTextAddr(60, 130, GetTextAddr(661), ALIGN_LEFT);
    DoTextAddr(60, 180, PMW_GetInternationalTeamName(Winner), ALIGN_LEFT);

    DoGraphic(572, 446, I_DTICK, ALIGN_TOPLEFT);

    FinishedDrawing();
    RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);

    do {
        DoMouse(&mouse_x, &mouse_y, &mouse_buttons);
        mouse_buttons = DoAllMouseButtons();

        if (mouse_buttons & BUTTON_TRIANGLE) {
            if (debounce) {
                Flag = TRUE;
            }
        } else {
            debounce = TRUE;
        }
    } while (!Flag);

    do {
        DoMouse(&mouse_x, &mouse_y, &mouse_buttons);
        mouse_buttons = DoAllMouseButtons();
    } while (mouse_buttons);
}
