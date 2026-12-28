// message.c -- match event messages in the bottom panel

#include "common.h"

/*
================
InfoBar

Shows a match event in the panel at the bottom of the screen.
Ignores new messages while the panel is active, unless Type is 16.
Type 16, or any unknown Type when the panel is free, brings back the previous text.
================
*/
void InfoBar(short Type, short Val1, short Val2)
{
    EnterGameInfoT *Enter = GetEnterInfo();

    if (Type != 16) {
        if (PM2001BottomPanelActive) {
            return;
        }
    }

    switch (Type) {
    case 0:    // corner
    case 1:    // throw-in
    case 2:    // offside
    case 3:
    case 4:
    case 5:    // kick-off
    case 10:    // goal kick
    case 13:
    case 14:
    case 15:
        sprintf(PM2001BottomPanelStr, "%s", GetTextAddr(1640 + Type));
        break;

    case 6:    // yellow card
    case 7:    // red card
    case 9:    // own goal
        sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(1640 + Type),
                Enter->TeamInfo[Val1 / 16].PlayerInfo[Val1 % 16].Name);
        break;

    case 8:    // goal
        if (strike_distance == -1 || strike_speed == -1) {
            sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(1640 + Type),
                    Enter->TeamInfo[Val1 / 16].PlayerInfo[Val1 % 16].Name);
        } else {
            sprintf(PM2001BottomPanelStr, "%s %s %d mph %d %s", GetTextAddr(1640 + Type),
                    Enter->TeamInfo[Val1 / 16].PlayerInfo[Val1 % 16].Name, strike_speed, strike_distance,
                    GetTextAddr(2456));
        }
        break;

    case 11:    // substitution
    case 12:
        sprintf(PM2001BottomPanelStr, "%s : %s %s : %s", GetTextAddr(1640 + Type),
                Enter->TeamInfo[Val2 / 16].PlayerInfo[Val2 % 16].Name, GetTextAddr(1641 + Type),
                Enter->TeamInfo[Val1 / 16].PlayerInfo[Val1 % 16].Name);
        break;
    }

    PM2001BottomPanelActive = 1;
    PM2001BottomPanelTimer = InterruptCounter;
}
