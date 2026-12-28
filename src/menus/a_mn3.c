// a_mn3.c -- the message on a day that has no match but something else to do for the squad

#include "common.h"

NonMenuSysHotspotT A_mn3_Hotspots[] = {
    { 501, 65, 457, 507, 20, ALIGN_CENTRE, (void *) 75, 2, Var1, 5 },
    { 0, 0, 0, 0, 0, 0, NULL, 0, NULL, 0 }
};
short GoBackToMainMenu;
static char String1[200];    // unused in the original as well

/*
================
DrawMenu_A_MN3

Shows a message and waits until the player presses cross. WhatScreenViewing is the kind of day: training with a match against the squad itself, or a
day on which the squad has to be picked.
================
*/
void DrawMenu_A_MN3(short WhatScreenViewing)
{
    short GfxW;
    short GfxH;
    short mouse_x;
    short mouse_y;
    long mouse_buttons;
    bool Flag;
    int port1;
    int port2;

    Flag = FALSE;

    DoBackground(B_New2);
    BGComplete();

    RetGraphicSize(I_MessageBlock, &GfxW, &GfxH);
    DoGraphic(320, 240, I_MessageBlock, ALIGN_CENTRE);
    DoFont(1);
    if (WhatScreenViewing == FIXTURE_TRAINING) {
        XDoTextAddr(330 - GfxW / 2, 240 - GfxH / 2, GetTextAddr(710), ALIGN_CENTRE, GfxW - 20, GfxH);
    } else {
        XDoTextAddr(330 - GfxW / 2, 240 - GfxH / 2, GetTextAddr(712), ALIGN_CENTRE, GfxW - 20, GfxH);
    }
    DoTextAddr(320, 220 + GfxH / 2, GetTextAddr(76), ALIGN_CENTRE);

    Var1[0] = 0;
    FinishedDrawing();
    RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);

    do {
        DoMouse(&mouse_x, &mouse_y, &mouse_buttons);
        mouse_buttons = DoAllMouseButtons();
        ControllerConnectionCheck(&port1, &port2);
        if (mouse_buttons & BUTTON_CROSS) {
            Flag = TRUE;
        }
    } while (!Flag);

    GoBackToMainMenu = 1;
}
