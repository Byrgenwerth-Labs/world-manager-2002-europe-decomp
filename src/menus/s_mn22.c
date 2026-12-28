// s_mn22.c -- the screen that lists the teams that have qualified for the World Cup

#include "common.h"

/*
================
DrawMenu_S_MN22

Shows the 14 teams that have qualified for the World Cup and waits until the triangle button is pressed
================
*/
void DrawMenu_S_MN22(void)
{
    short mouse_x;
    short mouse_y;
    long mouse_buttons;
    bool Flag = FALSE;
    int i;
    short debounce = FALSE;

    DoBackground(B_WCWin);
    BGComplete();

    DoFont(1);
    DoText(320, 21, 660, ALIGN_CENTRE);

    DoFont(1);
    for (i = 0; i < 14; i++) {
        short team = Qualifiers[i];    // our name

        DoTextAddr(180, 110 + i * 20, PMW_GetInternationalTeamName(team), ALIGN_CENTRE);
    }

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
}
