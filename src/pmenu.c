// pmenu.c -- what the menus in the pause of a match are drawn with, on top of the drawing functions of the other menus

#include "common.h"

#define ENVIRON_GAME 0           // PM_Info.Environ: the only one that there is
#define PM_STATUS_NONE 0         // PM_Info.Status: how far the calls have come
#define PM_STATUS_READY 1        // PM_Init
#define PM_STATUS_SET 2          // PM_StartSetOfMenus
#define PM_STATUS_MENU 3         // PM_StartMenu
#define PM_STATUS_STATIC 4       // PM_StartStaticItems
#define PM_STATUS_DRAWING 5      // PM_StartDrawing

static short ConvertPMAlign2MenuAlign(PMAlignT PMAlign);

short PM_PlayerShirtColours[4][3] = {
    { 56, 146, 56 },
    { 42, 140, 162 },
    { 184, 156, 50 },
    { 188, 67, 54 }
};
static short HighlightX;
static short HighlightY;
static short HighlightW;
static short HighlightH;

/*
================
ReturnPlayerType

The kind of player for a position: goalkeeper, defence, midfield or forward; -1 above 13
================
*/
long ReturnPlayerType(long type)
{
    if (type == 0) {
        return PTYPE_KPR;
    }
    if (type < 5) {
        return PTYPE_DEF;
    }
    if (type < 10) {
        return PTYPE_MID;
    }
    if (type < 13) {
        return PTYPE_FWD;
    }
    if (type == 13) {
        return PTYPE_MID;
    }
    return -1;
}

static PM_InfoT PM_Info = { 0 };

static short PM_Icon2MenuIcon[28] = {
    I_BlankIcon,
    I_InflatableSphereOftenUsedInPopularSaturdayAfternoonPasstime,
    I_RedCard,
    I_YellowCard,
    I_Injury,
    I_Sick,
    I_IG_TacticCross,
    I_IG_TacticShootOnSight,
    I_IG_TacticLongBall,
    I_IG_TacticPlayerToAreaFeed,
    I_IG_TacticCaptain,
    I_IG_TacticCornerTaker,
    I_IG_TacticByLineCross,
    I_IG_TacticTakeThemOn,
    I_IG_TacticPlayerToPlayerFeed,
    I_IG_TacticFreeKickTaker,
    I_IG_TacticPenaltyTaker,
    I_InflatableSphereOftenUsedInPopularSaturdayAfternoonPasstime,
    I_IG_DISC_1,
    I_IG_DISC_2,
    I_IG_DISC_3,
    I_IG_DISC_4,
    I_IG_DISC_5,
    I_Playara_Roja,
    I_Playara_Azul,
    I_Playara_Verde,
    I_Playara_Amarilla,
    I_Playara_Amarilla
};

static short PM_Background2MenuBackground[11] = {
    B_BACKGP2, B_DAYTIME, B_NIGHTTIME, B_TACTICS_DAYTIME1, B_TACTICS_NIGHTTIME1, B_TACTICS_DAYTIME2, B_TACTICS_NIGHTTIME2, B_NEW3_DAY,
    B_PEN_DAYTIME, B_PEN_NIGHTTIME
};

static uint32 PM_DrawCol2MenuCol[11] = {
    0xFFFFFF, 0x7FFFFF, 0x000000, 0xFF0000, 0x0000FF, 0xFF00FF, 0x00FF00, 0xFFFF00, 0x00FFFF, 0x6666FF, 0x99CC99
};

static short PM_DrawCol2FontCol[11] = {
    FCOL_White, FCOL_Highlight, FCOL_Black, FCOL_Blue, FCOL_Red, FCOL_Magenta, FCOL_Green, FCOL_Cyan, FCOL_Yellow, FCOL_Light_Pink,
    FCOL_Light_Green
};

static short PM_Font2Font[] = { 2, 1 };

/*
================
PM_Init

Is called once, with the kind of program that the menus run in; there is only one here
================
*/
void PM_Init(int Environ)
{
    if (PM_Info.Status != PM_STATUS_NONE) {
        ExitPrintf("PM_Init(): already initialised");
    }

    PM_Info.Status = PM_STATUS_READY;
    PM_Info.Environ = Environ;

    if (PM_Info.Environ != ENVIRON_GAME) {
        ExitPrintf("PM_Init(): unknown environment");
    }
}

/*
================
PM_Uninit
================
*/
void PM_Uninit(void)
{
    if (PM_Info.Status != PM_STATUS_READY) {
        printf("PM_Uninit(): not initialised, or other error");
        return;
    }

    PM_Info.Status = PM_STATUS_NONE;

    if (PM_Info.Environ != ENVIRON_GAME) {
        ExitPrintf("PM_Uninit(): unknown environment");
    }
}

/*
================
PM_StartSetOfMenus

The game stops for the menus, and its sounds with it
================
*/
void PM_StartSetOfMenus(void)
{
    if (PM_Info.Status != PM_STATUS_READY) {
        ExitPrintf("PM_StartSetOfMenus(): not initialised, or other error");
    }

    PM_Info.Status = PM_STATUS_SET;

    if (PM_Info.Environ == ENVIRON_GAME) {
        SoundsOkay = 0;
        ProcessIngameSFX();
    } else {
        ExitPrintf("PM_StartSetOfMenus(): unknown environment");
    }
}

/*
================
PM_EndSetOfMenus
================
*/
void PM_EndSetOfMenus(void)
{
    if (PM_Info.Status != PM_STATUS_SET) {
        ExitPrintf("PM_EndSetOfMenus(): not started, or other error");
    }

    PM_Info.Status = PM_STATUS_READY;

    if (PM_Info.Environ == ENVIRON_GAME) {
        ResetScreenSection(0);
    } else {
        ExitPrintf("PM_EndSetOfMenus(): unknown environment");
    }
}

/*
================
PM_StartMenu
================
*/
void PM_StartMenu(void)
{
    if (PM_Info.Status != PM_STATUS_SET) {
        ExitPrintf("PM_StartMenu(): not starting set of menus, or other error");
    }

    PM_Info.Status = PM_STATUS_MENU;

    if (PM_Info.Environ == ENVIRON_GAME) {
        InitOneMenu();
    } else {
        ExitPrintf("PM_StartMenu(): unknown environment");
    }
}

/*
================
PM_EndMenu
================
*/
void PM_EndMenu(void)
{
    if (PM_Info.Status != PM_STATUS_MENU) {
        ExitPrintf("PM_EndMenu(): menu not started, or other error");
    }

    PM_Info.Status = PM_STATUS_SET;

    if (PM_Info.Environ != ENVIRON_GAME) {
        ExitPrintf("PM_EndMenu(): unknown environment");
    }
}

/*
================
PM_StartStaticItems

What is drawn from here to PM_EndStaticItems() stays behind the menu
================
*/
void PM_StartStaticItems(void)
{
    if (PM_Info.Status != PM_STATUS_MENU) {
        ExitPrintf("PM_StartStaticItems(): menu not started, or other error");
    }

    PM_Info.Status = PM_STATUS_STATIC;

    if (PM_Info.Environ == ENVIRON_GAME) {
        PM_Info.Title = NULL;
        PM_Info.BGNum = 1;
    } else {
        ExitPrintf("PM_StartStaticItems(): unknown environment");
    }
}

/*
================
PM_EndStaticItems

Draws the background and the title, and keeps the picture
================
*/
void PM_EndStaticItems(void)
{
    if (PM_Info.Status != PM_STATUS_STATIC) {
        ExitPrintf("PM_EndStaticItems(): static items not started, or other error");
    }

    PM_Info.Status = PM_STATUS_MENU;

    if (PM_Info.Environ == ENVIRON_GAME) {
        DoBackground(PM_Background2MenuBackground[PM_Info.BGNum]);
        if (PM_Info.Title) {
            DoFont(1);
            DoColour(1, FCOL_White);
            DoTextAddr(320, 37, PM_Info.Title, ALIGN_CENTRE);
        }
        BGComplete();
    } else {
        ExitPrintf("PM_EndStaticItems(): unknown environment");
    }
}

/*
================
PM_SetStaticTitle
================
*/
void PM_SetStaticTitle(char *Title)
{
    if (PM_Info.Status != PM_STATUS_STATIC) {
        ExitPrintf("PM_SetStaticTitle(): not in static items");
    }

    if (PM_Info.Environ == ENVIRON_GAME) {
        PM_Info.Title = Title;
    } else {
        ExitPrintf("PM_SetStaticTitle(): unknown environment");
    }
}

/*
================
PM_SetStaticBackground

The background as an index into PM_Background2MenuBackground[]
================
*/
void PM_SetStaticBackground(short BGNum)
{
    if (PM_Info.Status != PM_STATUS_STATIC) {
        ExitPrintf("PM_SetStaticBackground(): not in static items");
    }

    if (PM_Info.Environ == ENVIRON_GAME) {
        PM_Info.BGNum = BGNum;
    } else {
        ExitPrintf("PM_SetStaticBackground(): unknown environment");
    }
}

/*
================
PM_StartDrawing

Puts back the picture that was kept, so that the changing part of the menu can be drawn on it
================
*/
void PM_StartDrawing(void)
{
    if (PM_Info.Status != PM_STATUS_MENU) {
        ExitPrintf("PM_StartDrawing(): menu not started, or other error");
    }

    PM_Info.Status = PM_STATUS_DRAWING;

    if (PM_Info.Environ == ENVIRON_GAME) {
        DoBGRestore(0, 0, 640, 480, 5);
        DoFont(2);
        DoColour(1, FCOL_White);
    } else {
        ExitPrintf("PM_StartDrawing(): unknown environment");
    }
}

/*
================
PM_EndDrawing
================
*/
void PM_EndDrawing(void)
{
    if (PM_Info.Status != PM_STATUS_DRAWING) {
        ExitPrintf("PM_EndDrawing(): menu not drawing");
    }

    PM_Info.Status = PM_STATUS_MENU;

    if (PM_Info.Environ == ENVIRON_GAME) {
        FinishedDrawing();
    } else {
        ExitPrintf("PM_EndDrawing(): unknown environment");
    }
}

/*
================
PM_DrawTextNo

Draws the text with this number
================
*/
void PM_DrawTextNo(int XPos, int YPos, PMAlignT Align, short TextNo)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        DoText(XPos, YPos, TextNo, ConvertPMAlign2MenuAlign(Align));
    } else {
        ExitPrintf("PM_(): unknown environment");
    }
}

/*
================
PM_DrawTextAddr
================
*/
void PM_DrawTextAddr(int XPos, int YPos, PMAlignT Align, char *TextAddr)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        DoTextAddr(XPos, YPos, TextAddr, ConvertPMAlign2MenuAlign(Align));
    } else {
        ExitPrintf("PM_DrawTextAddr(): unknown environment");
    }
}

/*
================
PM_DrawNumber
================
*/
void PM_DrawNumber(int XPos, int YPos, PMAlignT Align, long Number)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        DoNumber(XPos, YPos, Number, ConvertPMAlign2MenuAlign(Align));
    } else {
        ExitPrintf("PM_(): unknown environment");
    }
}

/*
================
PM_DrawGraphic

Draws a picture, an index into PM_Icon2MenuIcon[]
================
*/
void PM_DrawGraphic(int XPos, int YPos, PMAlignT Align, int IconNo)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        DoGraphic(XPos, YPos, PM_Icon2MenuIcon[IconNo], ConvertPMAlign2MenuAlign(Align));
    } else {
        ExitPrintf("PM_DrawGraphic(): unknown environment");
    }
}

/*
================
PM_DrawSemiTransGraphic

As PM_DrawGraphic(), but what is behind the picture shows through
================
*/
void PM_DrawSemiTransGraphic(int XPos, int YPos, PMAlignT Align, int IconNo)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        DoSemiTransGraphic(XPos, YPos, PM_Icon2MenuIcon[IconNo], ConvertPMAlign2MenuAlign(Align));
    } else {
        ExitPrintf("PM_DrawGraphic(): unknown environment");
    }
}

/*
================
PM_DrawGraphicDarkness

As PM_DrawGraphic(), darker
================
*/
void PM_DrawGraphicDarkness(int XPos, int YPos, PMAlignT Align, int IconNo, short darkness)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        DoDarknessGraphic(XPos, YPos, PM_Icon2MenuIcon[IconNo], ConvertPMAlign2MenuAlign(Align), darkness);
    } else {
        ExitPrintf("PM_DrawGraphic(): unknown environment");
    }
}

/*
================
PM_DrawLine

A line in one of the colours of PM_DrawCol2MenuCol[]
================
*/
void PM_DrawLine(int X1, int Y1, int X2, int Y2, byte Colour)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        DoColour(2, PM_DrawCol2MenuCol[Colour]);
        DoLine(X1, Y1, X2 - X1, Y2 - Y1);
    } else {
        ExitPrintf("PM_DrawGraphic(): unknown environment");
    }
}

/*
================
PM_DrawButton

Draws a button in one of the styles PM_BTN_..., which has no text yet
================
*/
void PM_DrawButton(int XPos, int YPos, int XSize, int YSize, int Style)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        switch (Style) {
        case PM_BTN_TRANSPARENT:
        default:
            DoColour(4, 1);
            DoColour(2, 0x070707);
            DoButton(XPos, YPos, XSize, YSize);
            break;
        case PM_BTN_SOLID:
            DoColour(4, 0);
            DoColour(2, 0x1C0730);
            DoButton(XPos, YPos, XSize, YSize);
            break;
        case PM_BTN_BLACK50PANEL:
        case PM_BTN_GREYPANEL:
            DoColour(2, 0);
            DoTransFill(XPos, YPos, XSize, YSize, 50);
            break;
        }
    } else {
        ExitPrintf("PM_DrawButton(): unknown environment");
    }
}

/*
================
PM_SetFontColour

The colour of the next texts, an index into PM_DrawCol2FontCol[], plus 256 for the other font
================
*/
void PM_SetFontColour(int Style)
{
    int Colour;
    int Size;

    if (PM_Info.Environ == ENVIRON_GAME) {
        Colour = Style & 0xFF;
        Size = (Style >> 8) & 0xFF;
        DoColour(1, PM_DrawCol2FontCol[Colour]);
        DoFont(PM_Font2Font[Size]);
    } else {
        ExitPrintf("PM_SetFontColour(): unknown environment");
    }
}

/*
================
PM_TestEsc

Whether the player wants to leave the menu
================
*/
short PM_TestEsc(void)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        return TestEsc();
    }

    ExitPrintf("PM_TestEsc(): unknown environment");
    return 0;
}

/*
================
PM_DrawHighlight

Draws the light around an item and notes its place for the functions below
================
*/
void PM_DrawHighlight(short x, short y, short w, short h)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        HighlightX = x;
        HighlightY = y;
        HighlightW = w;
        HighlightH = h;
        ReplaceHighlight(x, y, w, h);
    }
}

/*
================
PM_RemoveHighlight
================
*/
void PM_RemoveHighlight(void)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        RemoveHighlight();
    }
}

/*
================
PM_RedrawHighlight
================
*/
void PM_RedrawHighlight(void)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        ReplaceHighlight(HighlightX, HighlightY, HighlightW, HighlightH);
    }
}

/*
================
PM_AnimateHighlight
================
*/
void PM_AnimateHighlight(void)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        AnimateHighlight(HighlightX, HighlightY, HighlightW, HighlightH);
    }
}

/*
================
PM_ControllerWent

Whether the controller was pulled out
================
*/
short PM_ControllerWent(void)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        return MenusControllerConnectedCheck();
    }

    ExitPrintf("PM_ControllerWent(): unknown environment");
    return 0;
}

/*
================
PM_Sync

Reads the controller, shows the picture and waits for the next one. PM_GetPointerPosition() and PM_GetButtons() then have the new state.
================
*/
void PM_Sync(void)
{
    if (PM_Info.Status != PM_STATUS_MENU) {
        ExitPrintf("PM_Sync(): not in a menu, or other error");
    }

    if (PM_Info.Environ == ENVIRON_GAME) {
        DoMouse(&PM_Info.MouseX, &PM_Info.MouseY, &PM_Info.Buttons);

        if (!UseJumpAroundInMenus) {
            ReplaceCursor(0, 0);
        } else {
            FinishedDrawing();
        }
        M_VSync();
        if (!UseJumpAroundInMenus) {
            RemoveCursor(0);
        }
    } else {
        ExitPrintf("PM_Sync(): unknown environment");
    }
}

/*
================
PM_GetPointerPosition
================
*/
void PM_GetPointerPosition(int16 *pXPos, int16 *pYPos)
{
    *pXPos = PM_Info.MouseX;
    *pYPos = PM_Info.MouseY;
}

/*
================
PM_SetPointerPosition
================
*/
void PM_SetPointerPosition(int16 XPos, int16 YPos)
{
    PM_Info.MouseX = XPos;
    PM_Info.MouseY = YPos;
    if (PM_Info.Environ == ENVIRON_GAME) {
        ReplaceCursorAt(XPos, YPos);
    } else {
        ExitPrintf("PM_SetPointerPosition(): unknown environment");
    }
}

/*
================
PM_GetDirection

Always 0: nothing sets it
================
*/
int PM_GetDirection(void)
{
    return PM_Info.MoveDir;
}

/*
================
PM_GetButtons

The buttons that are held, a bit for each
================
*/
uint32 PM_GetButtons(void)
{
    return PM_Info.Buttons;
}

/*
================
PM_XDrawTextAddr

As PM_DrawTextAddr(), with a size of the letters
================
*/
void PM_XDrawTextAddr(int XPos, int YPos, char *TxtAddr, PMAlignT Align, int XSize, int YSize)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        XDoTextAddr(XPos, YPos, TxtAddr, ConvertPMAlign2MenuAlign(Align), XSize, YSize);
    } else {
        ExitPrintf("PM_XDrawTextAddr(): unknown environment");
    }
}

/*
================
PM_BGRestore
================
*/
void PM_BGRestore(int XPos, int YPos, int Width, int Height)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        DoBGRestore(XPos, YPos, Width, Height, 5);
    } else {
        ExitPrintf("PM_BGRestore(): unknown environment");
    }
}

/*
================
ConvertPMAlign2MenuAlign

The alignment as the drawing functions of the other menus want it: PM_LEFT | PM_TOP is ALIGN_TOPLEFT, and so on
================
*/
static short ConvertPMAlign2MenuAlign(PMAlignT PMAlign)
{
    short MenuAlign;

    MenuAlign = 0;
    switch (PMAlign & 0xF) {
    case PM_LEFT:
        MenuAlign = 1;
        break;
    case PM_CENTRE:
        MenuAlign = 2;
        break;
    case PM_RIGHT:
        MenuAlign = 3;
        break;
    }

    switch (PMAlign & 0xF0) {
    case PM_TOP:
        MenuAlign |= 4;
        break;
    case PM_MIDDLE:
        MenuAlign |= 8;
        break;
    case PM_BOTTOM:
        MenuAlign |= 12;
        break;
    }
    return MenuAlign;
}

/*
================
PM_DoShadedFill

Fills a rectangle whose four corners have colours of their own: TL is the top left one, BR the bottom right one
================
*/
void PM_DoShadedFill(short XPos, short YPos, short XSize, short YSize, short TL_Red0, short TL_Green0, short TL_Blue0, short TR_Red1,
        short TR_Green1, short TR_Blue1, short BL_Red2, short BL_Green2, short BL_Blue2, short BR_Red3, short BR_Green3, short BR_Blue3)
{
    if (PM_Info.Environ == ENVIRON_GAME) {
        DoShadedFill(XPos, YPos, XSize, YSize, TL_Red0, TL_Green0, TL_Blue0, TR_Red1, TR_Green1, TR_Blue1, BL_Red2, BL_Green2, BL_Blue2,
                BR_Red3, BR_Green3, BR_Blue3);
    } else {
        ExitPrintf("PM_DoShadedFill(): unknown environment");
    }
}

/*
================
PM_DrawPlayerPanel_Special

A button that has the colour of a player's position on its left half. PlayerType is the position, 0 to 13; nothing is drawn for -1.
================
*/
void PM_DrawPlayerPanel_Special(short x, short y, short w, short h, short PlayerType)
{
    short ShadeWidth;           // our name
    short ShadePercent;         // our name: the functions below have it
    short Red, Green, Blue;     // our names

    if (PlayerType != -1) {
        ShadePercent = 50;
        ShadeWidth = w * ShadePercent / 100;

        Red = PM_PlayerShirtColours[ReturnPlayerType(PlayerType)][0];
        Green = PM_PlayerShirtColours[ReturnPlayerType(PlayerType)][1];
        Blue = PM_PlayerShirtColours[ReturnPlayerType(PlayerType)][2];

        PM_DrawButton(x, y, w, h, PM_BTN_SOLID);
        PM_DoShadedFill(x + 2, y + 2, ShadeWidth, h - 4, Red, Green, Blue, 50, 10, 30, 50, 10, 30, 50, 10, 30);
    }
}

/*
================
PM_DrawPlayerNonPanel_Special_LtoR

The colour of a player's position without a button, fading to the right. Nothing is drawn for -1.
================
*/
void PM_DrawPlayerNonPanel_Special_LtoR(short x, short y, short w, short h, short PlayerType)
{
    short ShadeWidth;           // our name
    short ShadePercent;
    short Red, Green, Blue;     // our names

    if (PlayerType != -1) {
        ShadePercent = 50;
        ShadeWidth = w * ShadePercent / 100;

        Red = PM_PlayerShirtColours[ReturnPlayerType(PlayerType)][0];
        Green = PM_PlayerShirtColours[ReturnPlayerType(PlayerType)][1];
        Blue = PM_PlayerShirtColours[ReturnPlayerType(PlayerType)][2];

        PM_DoShadedFill(x + 2, y + 2, ShadeWidth, h - 4, Red, Green, Blue, 50, 10, 30, 50, 10, 30, 50, 10, 30);
    }
}

/*
================
PM_DrawPlayerNonPanel_Special_RtoL

The same, fading to the left. x is the right end.
================
*/
void PM_DrawPlayerNonPanel_Special_RtoL(short x, short y, short w, short h, short PlayerType)
{
    short ShadeWidth;           // our name
    short ShadePercent;
    short Red, Green, Blue;     // our names

    if (PlayerType != -1) {
        ShadePercent = 50;
        ShadeWidth = w * ShadePercent / 100;

        Red = PM_PlayerShirtColours[ReturnPlayerType(PlayerType)][0];
        Green = PM_PlayerShirtColours[ReturnPlayerType(PlayerType)][1];
        Blue = PM_PlayerShirtColours[ReturnPlayerType(PlayerType)][2];

        PM_DoShadedFill(x + 2 - ShadeWidth, y + 2, ShadeWidth, h - 4, 50, 10, 30, Red, Green, Blue, 50, 10, 30, 50, 10, 30);
    }
}

/*
================
PM_DrawLCR_Special

Three letters that say how well a player plays on the left, in the centre and on the right. Each has the colour of its value; there is
no letter for 0. Players from 16 on are those of the away team.
================
*/
void PM_DrawLCR_Special(short x, short y, short w, short h, short PlayerNo)
{
    short LCR[3];
    short i;
    short Team;
    static short FontCols[] = { -1, 11, 11, 1 };
    EnterGameInfoT *Info;    // our name
    short n;                 // our name: how many letters stand there already

    if (PlayerNo >= 0) {
        Team = 0;
        if (PlayerNo > 15) {
            Team = 1;
            PlayerNo -= 16;
        }

        Info = GetEnterInfo();
        LCR[0] = Info->TeamInfo[Team].PlayerInfo[PlayerNo].Stats.Left;
        LCR[1] = Info->TeamInfo[Team].PlayerInfo[PlayerNo].Stats.Centre;
        LCR[2] = Info->TeamInfo[Team].PlayerInfo[PlayerNo].Stats.Right;

        n = 0;
        for (i = 0; i < 3; i++) {
            if (FontCols[LCR[i]] != -1) {
                PM_SetFontColour(FontCols[LCR[i]]);
                PM_DrawTextNo(x + n * 10, y, ALIGN_LEFT, 36 + i);
                n++;
            }
        }
        PM_SetFontColour(0);
    }
}

/*
================
PM_DoBox

The outline of a rectangle
================
*/
void PM_DoBox(short x, short y, short w, short h, byte Col)
{
    PM_DrawLine(x, y, x + w, y, Col);
    PM_DrawLine(x, y, x, y + h, Col);
    PM_DrawLine(x + w, y, x + w, y + h, Col);
    PM_DrawLine(x, y + h, x + w, y + h, Col);
}
