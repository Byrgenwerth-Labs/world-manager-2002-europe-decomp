// ps2ware.c -- match display loop, bottom info bar, palette layout, crowd animation and goal net wobble

#include "common.h"

short PM2001BottomPanelCameraView = -1;
short CrowdFrame = 0;
short PM2001BottomPanelActive;
char PM2001BottomPanelStr[256];
long PM2001BottomPanelTimer;
short AnimateCrowd;

/*
================
ProcessGameLogic

Shows what happens in the other matches, hides the bottom info bar when its time is up, and moves the crowd, the goal nets and the sound on
================
*/
void ProcessGameLogic(void)
{
    static short CrowdFrameTimer = 0;
    static short CrowdFrameAnim[4] = { 1, 2, 3, 2 };

    ProcessIgPredict();

    if (PM2001BottomPanelActive &&
            ((PS22001ScannerQWatch == 0 && PM2001BottomPanelTimer + 50 < InterruptCounter) ||
            (PS22001ScannerQWatch != 0 && PM2001BottomPanelTimer + 232 < InterruptCounter))) {
        PM2001BottomPanelActive = 0;
        PM2001BottomPanelCameraView = -1;
    }

    if (AnimateCrowd) {
        CrowdFrameTimer = (CrowdFrameTimer + 1) % 24;

        if (CrowdFrameTimer % 6 == 0) {
            CrowdFrame = CrowdFrameAnim[CrowdFrameTimer / 6];
        }
    } else {
        CrowdFrame = 0;
    }

    if (NetWobble.Damping < 0.01) {
        NetWobble.Damping = 0.0f;
        NetWobble.Angle = 0.0f;
    }

    NetWobble.Damping *= 0.99;
    NetWobble.Angle += 0.15707964f;
    if (NetWobble.Angle > 3.1415927f) {
        NetWobble.Angle -= 6.2831855f;
    }

    ProcessIngameSFX();
}

/*
================
FirstInitGameEnvironment

Sets up match events, menus, the scanner and 3D watch views, skid marks, highlights and in-game sound effects when a match starts
================
*/
void FirstInitGameEnvironment(void)
{
    InitEvents();
    PM_Init(0);
    InitScanner();
    InitWatch();
    ClearPollFunctions();

    if (PS22001ScannerQWatch == 1) {
        ReinitWatch(1);
    } else if (PS22001ScannerQWatch == 2) {
        ReinitWatch(1);
    } else {
        ReinitScanner();
    }

    StopStevesLogic = 0;
    InitSkidMarksList();
    AnimateCrowd = 0;
    CancelHighlights();
    InitIngameSFX();
}

/*
================
LastDestroyGameEnvironment

Tears down match sound, the 3D watch view and the replay buffer, then restores the menu system or shuts down the match menus
================
*/
void LastDestroyGameEnvironment(void)
{
    UninitIngameSFX();
    UninitWatch();
    DestroyReplay();

    if (MenuSystemOperational == 0) {
        InitSetOfMenus();
    } else {
        PM_Uninit();
    }
}

/*
================
PM2001BottomPanelPos

The vertical screen position of the bottom info bar as it slides up from 480 to 414, holds, and slides back off-screen
================
*/
short PM2001BottomPanelPos(void)
{
    long time;

    if (PM2001BottomPanelActive) {
        time = InterruptCounter - PM2001BottomPanelTimer;

        if (time < 66) {
            return 480 - time;
        }
        if (time < 166) {
            return 414;
        }
        return 414 + (time - 166);
    }

    return 480;
}

/*
================
UpdateMatchDisplay

Draws one frame of the match using the active watch or scanner view
================
*/
void UpdateMatchDisplay(void)
{
    if (PS22001ScannerQWatch == 2) {
        UpdateWatchDisplay();
    } else if (PS22001ScannerQWatch == 1) {
        UpdateWatchDisplay();
    } else {
        UpdateScannerDisplay();
    }
}

/*
================
PS2PaletteAdjustment16

Swaps entries 8 to 15 with 16 to 23 in each of n 32-colour blocks of a 16-bit palette for the PS2's CLUT layout
================
*/
void PS2PaletteAdjustment16(short *pal, int n)
{
    int j;
    short temp[8];

    for (j = 0; j < n; j++) {
        memcpy(temp, &pal[j * 32 + 8], sizeof(temp));
        memcpy(&pal[j * 32 + 8], &pal[j * 32 + 16], sizeof(temp));
        memcpy(&pal[j * 32 + 16], temp, sizeof(temp));
    }
}

/*
================
PS2PaletteAdjustment32

Swaps entries 8 to 15 with 16 to 23 in each 32-colour block of a 256-colour 32-bit palette for the PS2's CLUT layout
================
*/
void PS2PaletteAdjustment32(uint32 *tru_pal)
{
    int j;
    uint32 temp[8];

    for (j = 0; j < 8; j++) {
        memcpy(temp, &tru_pal[j * 32 + 8], sizeof(temp));
        memcpy(&tru_pal[j * 32 + 8], &tru_pal[j * 32 + 16], sizeof(temp));
        memcpy(&tru_pal[j * 32 + 16], temp, sizeof(temp));
    }
}

/*
================
TheDayTheEarthDidntStandStill

Turns the animated stadium crowd on or off
================
*/
void TheDayTheEarthDidntStandStill(short Flag)
{
    AnimateCrowd = Flag;
}

/*
================
MoroVeMoroHace

Changes how the match is shown: 0 is the scanner, 1 and 2 are the players on the pitch. The info bar with the camera view stays only for 2.
================
*/
void MoroVeMoroHace(short change_to)
{
    short change_from;

    change_from = PS22001ScannerQWatch;
    PS22001ScannerQWatch = change_to;
    if (change_to == change_from) {
        return;
    }

    if (change_to == 0) {
        ReinitScanner();
    } else if (change_from == 1 || change_from == 2) {
        ReinitWatch(0);
    } else {
        ReinitWatch(1);
    }

    StopStevesLogic = 0;
    if (change_to != 2 && PM2001BottomPanelCameraView != -1) {
        PM2001BottomPanelCameraView = -1;
        PM2001BottomPanelActive = 0;
    }
}

/*
================
InfoBarCameraView

Shows the bottom info bar for the chosen camera view and starts its timer
================
*/
void InfoBarCameraView(short CurrentView)
{
    PM2001BottomPanelCameraView = CurrentView;
    PM2001BottomPanelActive = 1;
    PM2001BottomPanelTimer = InterruptCounter;
}

/*
================
TriggerGoalNets

Starts a goal net wobble at full strength
================
*/
void TriggerGoalNets(void)
{
    WobbleNet(1.0f);
}

/*
================
WobbleNet

Computes the hit point and velocity of a goal net wobble from the ball's position and speed, scaled by HowMuch
================
*/
void WobbleNet(float HowMuch)
{
    float xb;
    float yb;
    float zb;
    float xvb;
    float yvb;
    float zvb;

    if (yball2 < CENTRELINE_Y) {
        xb = yball2 - GOALLINE_TOP;
        yb = zball;
        zb = CENTRELINE_X - xball2;
        xvb = (float) yvball / 700000.0;
        yvb = zvball * STEVE_Z_SCALE / 700000.0;
        zvb = (float) (-xvball) / 700000.0;
    } else {
        xb = GOALLINE_BOTTOM - yball2;
        yb = zball;
        zb = xball2 - CENTRELINE_X;
        xvb = (float) (-yvball) / 700000.0;
        yvb = zvball * STEVE_Z_SCALE / 700000.0;
        zvb = (float) xvball / 700000.0;
    }

    xb /= 0.0035f;
    yb /= 0.02f;
    zb /= ((GOALPOST_RIGHT - GOALPOST_LEFT) / 2) / 8000.0f;

    NetWobble.HitPoint[0] = xb;
    NetWobble.HitPoint[1] = yb;
    NetWobble.HitPoint[2] = zb;

    printf("NetWobble.HitPoint (%d,%d,%d)\n", (int) xb, (int) yb, (int) zb);
    printf("xvball = %d\n", xvball);
    printf("yvball = %d\n", yvball);

    printf("zvball*STEVE_Z_SCALE = %d\n", (int) (zvball * STEVE_Z_SCALE));

    NetWobble.Damping = 1.0f;
    NetWobble.Angle = 0.0f;

    NetWobble.Velocity[0] = -HowMuch * xvb;
    NetWobble.Velocity[1] = HowMuch * yvb;
    NetWobble.Velocity[2] = HowMuch * zvb;

    printf("NetWobble.Velocity*1000 (%d,%d,%d)\n", (int) (-xvb * 1000.0f), (int) (yvb * 1000.0f), (int) (zvb * 1000.0f));
}
