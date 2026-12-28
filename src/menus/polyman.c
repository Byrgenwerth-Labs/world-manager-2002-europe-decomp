// polyman.c -- the players in 3D in the menus

#include "common.h"

extern sceGsDBuff db;
long MotionLength;
static sceGsDBuff pmdb;

/*
================
InitMenuPolygonPlayers1

Prepares the drawing of players in 3D in a part of a menu. With WhichKits 0 two players wear the first and the second shirt of Team, both with the first
skin and hair; with 1 they wear what is set in the match's data.
================
*/
void InitMenuPolygonPlayers1(short X, short Y, short W, short H, short WhichKits, short Team)
{
    EnterGameInfoT *Enter;
    int temp;

    Enter = GetEnterInfo();

    ReinitVRAMAllocation(1);
    InitChannels();

    for (temp = 0; temp < 16; temp++) {
        position_swap_table[0][temp] = temp;
        position_swap_table[1][temp] = temp + 16;
    }

    if (WhichKits == 0) {
        Enter->TeamInfo[0].KitInfoNumber = Team;
        Enter->TeamInfo[1].KitInfoNumber = Team + MAX_TEAMS;

        Enter->TeamInfo[0].PlayerInfo[1].PhysLook.SkinColour = 0;
        Enter->TeamInfo[0].PlayerInfo[1].PhysLook.HairColour = 0;
        Enter->TeamInfo[0].PlayerInfo[1].PhysLook.HairStyle = 0;

        // BUG: there are only 17 of them, the last is number 16
        Enter->TeamInfo[0].PlayerInfo[17].PhysLook.SkinColour = 0;
        Enter->TeamInfo[0].PlayerInfo[17].PhysLook.HairColour = 0;
        Enter->TeamInfo[0].PlayerInfo[17].PhysLook.HairStyle = 0;
    }

    if (WhichKits != 0) {
        PS22001ScannerQWatch = 4;
    } else {
        PS22001ScannerQWatch = 3;
    }

    TimeOfDay = 1;
    InitPolymanDrawing();
    ReinitPolymanDrawing(1);

    sceGsSetDefDBuff(&pmdb, SCE_GS_PSMCT32, 640, 256, 3, SCE_GS_PSMZ32, 0);
    sceGsSetHalfOffset(&pmdb.draw0, 2048, 2048, 0);
    sceGsSetHalfOffset(&pmdb.draw1, 2048, 2048, 0);
    pmdb.draw0.zbuf1.ZBP = pmdb.draw1.zbuf1.ZBP = 334;

    MotionLength = MotionLengths[7];
    DebugMemSummary();
}

/*
================
InitMenuPolygonPlayers2

Does nothing. A menu with players in 3D hands it over as the function that follows the drawing.
================
*/
void InitMenuPolygonPlayers2(void)
{
}

/*
================
UninitMenuPolygonPlayers

Gives back what drawing players in 3D in a menu needed
================
*/
void UninitMenuPolygonPlayers(void)
{
    UninitPolymanDrawing();
    ReinitVRAMAllocation(0);
}

/*
================
DisplayOSMInMenus

Draws one player in 3D in a part of a menu, on the background of the screen: in frame Frame of his motion, turned by PlayerFaceAngle
================
*/
void DisplayOSMInMenus(short X, short Y, short W, short H, short Frame, float PlayerFaceAngle, short player)
{
    sceGsSwapDBuff(&pmdb, 0);

    DoBGRestore(X, Y, W, H, 5);

    SetupStuffForJustOnePlayer(player, X + W / 2, Y / 2 + 8 + H / 2 * 7 / 8, Frame, 256.0f - PlayerFaceAngle / 6.2831855f * 255.0f);

    DisplayPlayersAndBall();
    sceGsSyncPath(0, 0);

    sceGsSwapDBuff(&db, 0);
}
