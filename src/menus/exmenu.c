// exmenu.c -- the menu system: drawing items, tables, drop-down and pop-up menus, highlights and message boxes

#include "common.h"

unsigned short AddHotspot(short XPos, short YPos, short XSize, short YSize, short AnimNum, short AlignType, short TabNum, short TabColNum,
        short TabRowNum, void *DataPtr, short (*FnPtr)(), short HelpFlag, short Type);
extern char String[10][200];
static void DoTeamPanel(short x, short y, short TeamNo);
static void CoordsCode(MENU_ITEM *lmip, short *csp, short *spp, short Data, short *XPos, short *YPos, short *XSize, short *YSize, short *AlignType);
static void DrawHT(short HSNum, char *TxtAddr);
static void ComemeHastaQueVenga(void);
static void CoordsCode(register MENU_ITEM *lmip, register short *csp, register short *spp, register short Data,
        register short *XPos, register short *YPos, register short *XSize, register short *YSize, short *AlignType);
static void ShowTab(register struct MI_TABDEF *tdp, MENU_ITEM *mip, register short *TabNumPtr, short UDType);
static void ShowHTab(register struct MI_TABDEF *tdp, MENU_ITEM *mip, register short *TabNumPtr, short UDType);
static void AnimateAllIcons(void);
static void InitialisePopupMenu(short HSNum);
static unsigned short DrawDDM(short MenuID);
static void EraseDDM(void);
static void EraseHT(void);
static unsigned short DrawCsDDM(tsMenuMetrics *CsDDMMetrics);
static void EraseCsDDM(void);
static unsigned short DrawDDMElement(DROP_MENU_ITEM *DDMItemPtr, short MenuID, tsMenuMetrics *CsDDMMet);
static void DoExInput(void);
static short ProcessExInput(void);
static void SetMCNewMenu(short Flag);
static void SetMCForwardNewMenu(short Flag);

short ExMenuSystemAvail = 0;
short NumHotspots = 0;
short NumAnimates = 0;
short NumMenus = -1;
static HOTSPOT_ITEM *HotspotList = NULL;
static ANIMATE_ITEM *AnimateList = NULL;
static long RealMouseButtons = 0;
static short Dragging = 0;
static short sTextRectAlign = 0;
static void (*AfterDrawingFn)() = NULL;
int LeapBetweenDDMenusFlag = 0;
bool UseJumpAroundInMenus = 1;
bool HighlightJumpAround = 1;
static bool JumpAroundJustRemovedDDM = 0;
short IRealyWantToGo = 0;
short MenuTableRows;
short OldBarYPos;
short OldBarSel;
short SelectedHotspotNumber;
MENU_CTRL_ITEM *CurrentMenu;
short NumSubMenus;
short HS_OldHSNum;
MENU_CTRL_ITEM MenuList[1];
static MENU_ITEM *SubListRetPtr;
static short NofMenus2Exit;
static short MouseX;
static short MouseY;
static short OldMouseX;
static short OldMouseY;
static short MouseIsHeld;
static short HeldTimer;
static long OldButtons;
static long INP_COMMAND;
static short TI_Flag;
static short InDipslayMenuFlag;
static MENU_ITEM *SetNewMenuDelayedPtr;
static short FHelpTextTimer;
static short RetValForced;
static short DragOffset;
static short DragValue;
static struct MI_SCROLLBAR *DragPtr;
static short RedHotSpot;
short RedHotSpot_DragX;
short RedHotSpot_DragY;
short RedHotSpot_OldMouseX;
short RedHotSpot_OldMouseY;
static long FrameTime;
static short MouseNeedsDeBounce;
static short MouseNeedsDeBounceAllButtons;
static short MouseNeedsDeBounceAllButtonsTimer;
static short CurrentMouseX;
static short CurrentMouseY;
static short MC_CompletedFlag;
static short MC_ForwardNewMenu;
static short MC_NewMenu;
short Inp_Dir;
short Inp_Cmd;
short EXINP_Mode;
short EXINP_SelMenu;
short EXINP_SelItem;
short DDM_TopOffset;
short DDMMenuBarisDone;
DROP_MENU_ITEM *DDMCurrentMenu;
DROP_MENU_ITEM *CsDDM_CurrentMenu;
tsMenuMetrics SubMenuMetrics[10];
short (*DMCurrentFunction)();
short NoOfMenus;
short CsDDM_X;
short CsDDM_Y;
short CsDDM_H;
short CsDDM_W;
tsMenuMetrics CsDDM_Metrics;
tsMenuMetrics MenuMetrics[20];
static short LastMenuJumpedTo;
static short DefaultHotspotY;
static short WonkyOctopus;
static short ASmileTwoBangsAndAReligion;
static short HighlightIsAnIcon;
static EmployedButtonT EmployedButtons[6];
static short tx;
static short ty;
static short tw;
static short th;
short Team_Panel_X_Offset;
short Team_Panel_Y_Offset;
static long OrigJumpAroundMouseX;
static long OrigJumpAroundMouseY;
static int UnaNarajaDelanteDeMiAno;

static short DefaultHotspotX;
static u_long HighlightShades[28];
static short HighlightPulsateCounter;
static bool SlightFudge;

/*
================
TellMeWhereIRealyWantToGo

Where the pad wants to move the pointer: 1 left, 2 right, 3 up, 4 down, 5 to the leftmost of the buttons at the bottom, -1 to whatever is nearest, 0
nowhere
================
*/
short TellMeWhereIRealyWantToGo(void)
{
    return IRealyWantToGo;
}

/*
================
ClearWhereIRealyWantToGo

Clears the direction that the pad asked to move the pointer in
================
*/
void ClearWhereIRealyWantToGo(void)
{
    IRealyWantToGo = 0;
}

/*
================
SetWhereIRealyWantToGo

Asks for a move of the pointer to another item that can be chosen; DoJumpAroundProcessing() carries it out. The directions stand at
TellMeWhereIRealyWantToGo().
================
*/
void SetWhereIRealyWantToGo(short where)
{
    IRealyWantToGo = where;
}

short EXINP_CurSel = 0;
short EXINP_OldSel = -1;
short EXINP_Valid = 0;
short DDM_MenuIsActive = 0;
short DDM_MenuNeedsErasing = 0;
short DMShortcutMenu = 0;
short DDMCursorX = 0;
short DDMCursorY = 0;
short DDMFontHeight = 0;
static short DefaultHotspotX = -1;

/*
================
DoTeamPanel

Remembers which team's panel is meant. It doesn't draw anything; x and y have no effect.
================
*/
static void DoTeamPanel(short x, short y, short TeamNo)
{
    PanelType = TeamNo;
}

static u_long HighlightShades[28] = {
    13553358, 12895428, 12237498, 11382189, 10724259, 10066329, 9342606, 8553090, 7829367, 7171437, 6316128,
    5658198, 5000268, 5658198, 6316128, 7171437, 7829367, 8553090, 9342606, 10066329, 10724259, 11382189, 12237498,
    12895428, 13553358, 14408667, 15066597, 14408667
};

static short HighlightPulsateCounter = 0;

/*
================
ReplaceHighlight

Lights up a rectangle, the item that the pointer is on, and keeps what was there for RemoveHighlight()
================
*/
void ReplaceHighlight(short x, short y, short w, short h)
{
    if (!UseJumpAroundInMenus) {
        HighlightPulsateCounter = 0;
    }
    if (h % 2 == 1) {
        h++;
    }
    PreserveScreenSection(0, x, y, w, h);
    DoColour(2, HighlightShades[HighlightPulsateCounter]);

    DoTransFill(x, y, w, h - 2, 25);

    tx = x;
    ty = y;
    tw = w;
    th = h;
}

/*
================
RemoveHighlight

Takes away the lit rectangle of ReplaceHighlight() and puts back what was under it
================
*/
void RemoveHighlight(void)
{
    if (IsSavedScreenSection(0)) {
        RestoreScreenSection(0);
    }
}

/*
================
AnimateHighlight

Lets the light of ReplaceHighlight() go one step on in its row of greys. x, y, w and h are the same as there.
================
*/
void AnimateHighlight(short x, short y, short w, short h)
{
    HighlightPulsateCounter = (HighlightPulsateCounter + 1) % 28;

    if (IsSavedScreenSection(0)) {
        RestoreScreenSection2(0);
        DoColour(2, HighlightShades[HighlightPulsateCounter]);
        DoTransFill(x, y, w, h - 2, 25);
    }
}

/*
================
DoJumpAroundProcessing

Moves the pointer from the item that it is on to the next one in the direction that was asked for. An item straight in that direction comes first,
then one that lies less than 45 degrees to the side, then any other on that side; of each kind the nearest. With no item under the pointer it goes to
the nearest without being asked.
================
*/
void DoJumpAroundProcessing(void)
{
    long bestfit;
    long bestfit2;
    long bestfit3;
    long bestfitdis;
    long bestfitdis2;
    long bestfitdis3;
    long dis;
    short xoff;
    short yoff;
    short i;
    short fromx;
    short fromy;
    short hit;
    short HotspotNumber;

    bestfitdis = 0xFFFFFFF;
    bestfitdis2 = 0xFFFFFFF;
    bestfitdis3 = 0xFFFFFFF;
    bestfit = -1;
    bestfit2 = -1;
    bestfit3 = -1;
    hit = 0;
    i = 0;

    fromx = MouseX;
    fromy = MouseY;

    if (!TellMeWhereIRealyWantToGo() && (SelectedHotspotNumber != 0 || !UseJumpAroundInMenus)) {
        return;
    }
    if (SelectedHotspotNumber < 0) {
        fromx = HotspotList[-SelectedHotspotNumber - 1].HS_OrigXPos;
        fromy = HotspotList[-SelectedHotspotNumber - 1].HS_OrigYPos;
        hit = 1;
    } else if (SelectedHotspotNumber == 0) {
        for (HotspotNumber = 0; HotspotNumber < NumHotspots; HotspotNumber++) {
            if (TestHotspot(HotspotNumber) == 1) {
                hit = 1;
                fromx = HotspotList[HotspotNumber].HS_OrigXPos;
                fromy = HotspotList[HotspotNumber].HS_OrigYPos;
                break;
            }
        }
    }
    if (!hit) {
        fromx = MouseX;
        fromy = MouseY;
    }

    while (i < NumHotspots) {
        if (HotspotList[i].HS_XSize && HotspotList[i].HS_YSize) {
            xoff = HotspotList[i].HS_OrigXPos - fromx;
            yoff = HotspotList[i].HS_OrigYPos - fromy;
            dis = xoff * xoff + yoff * yoff;

            if (TellMeWhereIRealyWantToGo() == 3 && yoff <= 0 && dis > 0) {
                if (xoff == 0 && dis < bestfitdis3) {
                    bestfitdis3 = dis;
                    bestfit3 = i;
                } else if (abs(xoff) < -yoff && dis < bestfitdis) {
                    bestfitdis = dis;
                    bestfit = i;
                } else if (dis < bestfitdis2 && yoff < 0) {
                    bestfitdis2 = dis;
                    bestfit2 = i;
                }
            } else if (TellMeWhereIRealyWantToGo() == 4 && yoff >= 0 && dis > 0) {
                if (xoff == 0 && dis < bestfitdis3) {
                    bestfitdis3 = dis;
                    bestfit3 = i;
                } else if (abs(xoff) < yoff && dis < bestfitdis) {
                    bestfitdis = dis;
                    bestfit = i;
                } else if (dis < bestfitdis2 && yoff > 0) {
                    bestfitdis2 = dis;
                    bestfit2 = i;
                }
            } else if (TellMeWhereIRealyWantToGo() == 2 && xoff >= 0 && dis > 0) {
                if (yoff == 0 && dis < bestfitdis3) {
                    bestfitdis3 = dis;
                    bestfit3 = i;
                } else if (abs(yoff) < xoff && dis < bestfitdis) {
                    bestfitdis = dis;
                    bestfit = i;
                } else if (dis < bestfitdis2 && xoff > 0) {
                    bestfitdis2 = dis;
                    bestfit2 = i;
                }
            } else if (TellMeWhereIRealyWantToGo() == 1 && xoff <= 0 && dis > 0) {
                if (yoff == 0 && dis < bestfitdis3) {
                    bestfitdis3 = dis;
                    bestfit3 = i;
                } else if (abs(yoff) < -xoff && dis < bestfitdis) {
                    bestfitdis = dis;
                    bestfit = i;
                } else if (dis < bestfitdis2 && xoff < 0) {
                    bestfitdis2 = dis;
                    bestfit2 = i;
                }
            } else if (TellMeWhereIRealyWantToGo() == 5) {
                if (HotspotList[i].HS_OrigYPos >= 440 && HotspotList[i].HS_OrigXPos < bestfitdis3) {
                    bestfitdis3 = HotspotList[i].HS_OrigXPos;
                    bestfit3 = i;
                }
            } else if (TellMeWhereIRealyWantToGo() == -1) {
                if (dis < bestfitdis3) {
                    bestfitdis3 = dis;
                    bestfit3 = i;
                }
            }
        }

        i++;
    }

    if (bestfit3 != -1) {
        ReplaceCursorAt(HotspotList[bestfit3].HS_XPos + HotspotList[bestfit3].HS_XSize / 2,
                HotspotList[bestfit3].HS_YPos + HotspotList[bestfit3].HS_YSize / 2);
    } else if (bestfit != -1) {
        ReplaceCursorAt(HotspotList[bestfit].HS_XPos + HotspotList[bestfit].HS_XSize / 2,
                HotspotList[bestfit].HS_YPos + HotspotList[bestfit].HS_YSize / 2);
    } else if (bestfit2 != -1) {
        ReplaceCursorAt(HotspotList[bestfit2].HS_XPos + HotspotList[bestfit2].HS_XSize / 2,
                HotspotList[bestfit2].HS_YPos + HotspotList[bestfit2].HS_YSize / 2);
    }

    ClearWhereIRealyWantToGo();
}

/*
================
EXMenuEntry

Runs the menus from the first to the last
================
*/
short EXMenuEntry(void)
{
    EXM_InitExMenuSystem();

    MenuSystem();

    EXM_CloseExMenuSystem();

    return 0;
}

/*
================
InitAllMenus

Sets the shared menu state back to its starting values
================
*/
void InitAllMenus(void)
{
    SubListRetPtr = NULL;
    TI_Flag = 0;
    NofMenus2Exit = 1;
}

/*
================
EXM_InitExMenuSystem

Makes room for the menus' lists, and puts the pointer into the middle of the screen
================
*/
unsigned short EXM_InitExMenuSystem(void)
{
    AllocateMemory((void **) &AnimateList, sizeof(ANIMATE_ITEM), MEMORY_MANUAL_NO_MOVE);
    memset(AnimateList, 0, sizeof(ANIMATE_ITEM));
    AllocateMemory((void **) &HotspotList, sizeof(HOTSPOT_ITEM), MEMORY_MANUAL_NO_MOVE);
    memset(HotspotList, 0, sizeof(HOTSPOT_ITEM));

    NumMenus = -1;
    MouseY = 32;

    InitExInput();

    InitSetOfMenus();
    InitAllMenus();

    CurrentMouseX = 320;
    CurrentMouseY = 240;

    EXINP_Mode = EXINP_HIGHLIGHT;
    EXINP_CurSel = 0;
    EXINP_Valid = 0;

    ExMenuSystemAvail = 1;
    return 0;
}

/*
================
EXM_DisplayError

Does nothing
================
*/
unsigned short EXM_DisplayError(short Error)
{
    return 0;
}

/*
================
EXM_CloseExMenuSystem

Frees the menus' lists and closes the menu system
================
*/
unsigned short EXM_CloseExMenuSystem(void)
{
    DestroySetOfMenus();
    CloseExInput();

    if (HotspotList) {
        FreeMemory((void **) &HotspotList);
    }

    if (AnimateList) {
        FreeMemory((void **) &AnimateList);
    }
    ExMenuSystemAvail = 0;
    return 0;
}

/*
================
EXM_IsExMenuSystemAvailable

Whether the menu system has been started and not yet closed
================
*/
unsigned short EXM_IsExMenuSystemAvailable(void)
{
    return ExMenuSystemAvail;
}

/*
================
SetNewMenu

Makes a table the menu that comes next. While another one is being drawn, it waits until that is done.
================
*/
short SetNewMenu(MENU_ITEM *lmip)
{
    MENU_CTRL_ITEM *lmcip;

    if (InDipslayMenuFlag == 1) {
        SetNewMenuDelayedPtr = lmip;
        return 1;
    }

    AddMenuListBlock();

    CurrentMenu = lmcip = &MenuList[NumMenus];
    lmcip->MCI_MI_Ptr = lmip;
    lmcip->MCI_HSCnt = 0;

    TI_Flag = 0;
    SetMCNewMenu(1);
    SetMCForwardNewMenu(1);

    FHelpTextTimer = 20;
    return 1;
}

/*
================
AddMenuListBlock

One more menu is open
================
*/
unsigned short AddMenuListBlock(void)
{
    NumMenus++;

    return 0;
}

/*
================
AddHotspotListBlock

Makes room for one more item that can be chosen, behind the one that has just been filled in
================
*/
unsigned short AddHotspotListBlock(void)
{
    NumHotspots++;
    ResizeMemory((void **) &HotspotList, (NumHotspots + 1) * sizeof(HOTSPOT_ITEM));

    memset(&HotspotList[NumHotspots], 0, sizeof(HOTSPOT_ITEM));
    return 0;
}

/*
================
AddAnimateListBlock

Makes room for one more moving item, behind the one that has just been filled in
================
*/
unsigned short AddAnimateListBlock(void)
{
    NumAnimates++;
    ResizeMemory((void **) &AnimateList, (NumAnimates + 1) * sizeof(ANIMATE_ITEM));
    memset(&AnimateList[NumAnimates], 0, sizeof(ANIMATE_ITEM));
    return 0;
}

/*
================
EXM_ExecuteMenu

Shows a menu and stays in it until the player leaves it
================
*/
unsigned short EXM_ExecuteMenu(MENU_CTRL_ITEM *mcip)
{
    if (!ExMenuSystemAvail) {
        return EXME_NOTAVAILABLE;
    }
    SetupMenuDataStructures(mcip);
    ProcessMenu(mcip);
    CloseMenuDataStructures(mcip);
    return 0;
}

/*
================
SetupMenuDataStructures

Forgets what belonged to the menu before
================
*/
unsigned short SetupMenuDataStructures(MENU_CTRL_ITEM *lmcip)
{
    if (!ExMenuSystemAvail) {
        return EXME_NOTAVAILABLE;
    }
    HS_OldHSNum = -1;
    ResetScreenSection(1);
    EXINP_OldSel = -1;
    NumAnimates = NumHotspots = 0;

    InitDropDownMenus();
    return 0;
}

/*
================
CloseMenuDataStructures

Forgets the lists of a menu that is left, and what was kept of the screen for it
================
*/
unsigned short CloseMenuDataStructures(MENU_CTRL_ITEM *lmcip)
{
    if (!ExMenuSystemAvail) {
        return EXME_NOTAVAILABLE;
    }
    CloseDropDownMenus();

    FreeMemory((void **) &HotspotList);
    AllocateMemory((void **) &HotspotList, sizeof(HOTSPOT_ITEM), MEMORY_MANUAL_NO_MOVE);

    FreeMemory((void **) &AnimateList);
    AllocateMemory((void **) &AnimateList, sizeof(ANIMATE_ITEM), MEMORY_MANUAL_NO_MOVE);

    memset(HotspotList, 0, sizeof(HOTSPOT_ITEM));
    memset(AnimateList, 0, sizeof(ANIMATE_ITEM));
    HS_OldHSNum = -1;
    ResetScreenSection(0);
    ResetScreenSection(1);
    ResetScreenSection(7);
    ResetScreenSection(2);
    ResetScreenSection(4);

    return 0;
}

/*
================
ProcessMenu

Draws a menu and then, picture by picture, moves its items, asks the pad and calls the functions of the items that are chosen, until one of them says
that the menu is to be left or drawn again. The result is that of the last function.
================
*/
short ProcessMenu(MENU_CTRL_ITEM *lmcip)
{
    HOTSPOT_ITEM *hp;
    short AnimateNumber = 0;
    short RetVal;
    MENU_ITEM *lmip;
    short Temp;
    long StartTime;
    long TempCounter;
    short count;
    short btns;
    long initial_btns;

    if (!ExMenuSystemAvail) {
        return EXME_NOTAVAILABLE;
    }
    LastMenuJumpedTo = -1;

    if (UseJumpAroundInMenus) {
        SetWhereIRealyWantToGo(-1);
    }
    if (WonkyOctopus) {
        WonkyOctopus = 0;
    }
    for (Temp = 0; Temp < 6; Temp++) {
        EmployedButtons[Temp].FnPtr = NULL;
    }
    RetVal = 0;
    RedHotSpot = 0;

    initial_btns = DoAllMouseButtons();
    do {
        HighlightIsAnIcon = 0;
        MouseNeedsDeBounce = 1;

        lmip = lmcip->MCI_MI_Ptr;

        if (RetVal == 5 && !IsItNewMenu()) {
            ExecuteMenuItems(lmcip, 1);
        } else if (RetVal == 3) {
            ExecuteMenuItems(lmcip, 2);
        } else {
            if (RetVal == 4) {
                SetMCNewMenu(1);
            }
            ExecuteMenuItems(lmcip, 0);
        }

        if (DefaultHotspotX >= 0) {
            ReplaceCursorAt(DefaultHotspotX, DefaultHotspotY);
            SetWhereIRealyWantToGo(0);
            DefaultHotspotX = -1;
        }

        SelectedHotspotNumber = 0;

        RetVal = 0;

        StartTime = InterruptCounter;

        while (IsItNewMenu() != 1 && RetVal != MENU_REDRAW && RetVal != 3 &&
                RetVal != 4 && RetVal != 5 && RetVal != MENU_EXIT) {
            TempCounter = InterruptCounter;
            FrameTime = TempCounter - StartTime;
            StartTime = TempCounter;

            if (SelectedHotspotNumber < 0 && HighlightJumpAround == 1 && !WonkyOctopus && !ASmileTwoBangsAndAReligion) {
                if (HighlightIsAnIcon) {
                    ReplaceIconHighlight(HotspotList[-SelectedHotspotNumber - 1].HS_XPos,
                            HotspotList[-SelectedHotspotNumber - 1].HS_YPos,
                            HotspotList[-SelectedHotspotNumber - 1].HS_XSize,
                            HotspotList[-SelectedHotspotNumber - 1].HS_YSize);
                } else {
                    ReplaceHighlight(HotspotList[-SelectedHotspotNumber - 1].HS_XPos,
                            HotspotList[-SelectedHotspotNumber - 1].HS_YPos,
                            HotspotList[-SelectedHotspotNumber - 1].HS_XSize,
                            HotspotList[-SelectedHotspotNumber - 1].HS_YSize);
                }
            }

            if (!UseJumpAroundInMenus || WonkyOctopus || ASmileTwoBangsAndAReligion) {
                ReplaceCursor(TI_Flag, SelectedHotspotNumber);
            } else {
                FinishedDrawing();
            }
            RetValForced = 0;

            if (UseJumpAroundInMenus && SelectedHotspotNumber < 0 && HighlightJumpAround && !WonkyOctopus && !ASmileTwoBangsAndAReligion) {
                if (HighlightIsAnIcon) {
                    AnimateIconHighlight(HotspotList[-SelectedHotspotNumber - 1].HS_XPos,
                            HotspotList[-SelectedHotspotNumber - 1].HS_YPos,
                            HotspotList[-SelectedHotspotNumber - 1].HS_XSize,
                            HotspotList[-SelectedHotspotNumber - 1].HS_YSize);
                } else {
                    AnimateHighlight(HotspotList[-SelectedHotspotNumber - 1].HS_XPos,
                            HotspotList[-SelectedHotspotNumber - 1].HS_YPos,
                            HotspotList[-SelectedHotspotNumber - 1].HS_XSize,
                            HotspotList[-SelectedHotspotNumber - 1].HS_YSize);
                }
            }

            AnimateAllIcons();
            M_VSync();

            if (!UseJumpAroundInMenus || WonkyOctopus || ASmileTwoBangsAndAReligion) {
                RemoveCursor(TI_Flag);
            }
            if (SelectedHotspotNumber < 0 && HighlightJumpAround == 1 && !WonkyOctopus && !ASmileTwoBangsAndAReligion) {
                if (HighlightIsAnIcon) {
                    RemoveIconHighlight();
                } else {
                    RemoveHighlight();
                }
            }

            if (EXM_ReturnMenuType() == 0 && !JumpAroundJustRemovedDDM) {
                DoJumpAroundProcessing();
            }
            JumpAroundJustRemovedDDM = 0;

            if (RetValForced) {
                RetVal = RetValForced;
            }
            if (SetNewMenuDelayedPtr) {
                SetNewMenu(SetNewMenuDelayedPtr);
            } else {
                btns = DoAllMouseButtons();

                if (btns == initial_btns) {
                    btns = 0;
                } else {
                    initial_btns = -1;
                }
                if (btns != MouseNeedsDeBounceAllButtons || (btns && --MouseNeedsDeBounceAllButtonsTimer == 0)) {
                    MouseNeedsDeBounceAllButtons = 0;
                    MouseNeedsDeBounceAllButtonsTimer = 8;
                }

                for (count = 0; count < 6 && EmployedButtons[count].FnPtr && EmployedButtons[count].Button != btns; count++) {
                }
                if (!DDM_MenuIsActive && !MouseNeedsDeBounceAllButtons && count < 6 && EmployedButtons[count].FnPtr &&
                        EmployedButtons[count].Button == btns) {
                    MouseNeedsDeBounceAllButtons = btns;
                    RetVal = EmployedButtons[count].FnPtr(NULL);
                } else if (SelectedHotspotNumber <= 0) {
                    SelectedHotspotNumber = TestAllHotspots(lmip, &AnimateNumber);
                } else if (AnimateAnIcon(AnimateNumber) == 0) {
                    if (!DDMMenuBarisDone && !CsDDM_CurrentMenu && !MouseIsHeld) {
                        MouseIsHeld = 1;
                        EraseHT();
                        hp = &HotspotList[SelectedHotspotNumber - 1];

                        if (hp->CsMPtr) {
                            InitialisePopupMenu(SelectedHotspotNumber - 1);
                        } else if (hp->HS_FnPtr) {
                            MenuBeep();
                            RetVal = hp->HS_FnPtr(hp);
                        }

                        SelectedHotspotNumber = 0;
                    }
                }
            }

            if (RetVal == 0 && (SelectedHotspotNumber <= 0 || HotspotList[SelectedHotspotNumber - 1].HS_Type != HS_FOLLOWS)) {
                RetVal = ActOnDropDownMenu();
            }
            DoExInput();

            if (RetVal == 0) {
                RetVal = ProcessExInput();
            }
            if (RetVal <= MENU_NOEXIT) {
                RetVal = 0;
            }
        }

        if (!IsItNewMenu()) {
            if (RetVal == MENU_EXIT) {
                NumMenus--;
                if (lmcip->MCI_DestroyFnPtr) {
                    lmcip->MCI_DestroyFnPtr();
                }

                SetMCNewMenu(1);
                SetMCForwardNewMenu(0);
            }
        }
    } while (NumMenus >= 0);

    return RetVal;
}

/*
================
ExecuteMenuItems

Draws the items of a menu one after the other and shows the picture. When the menu isn't new, only those behind M_COMPLETE are drawn: UpdateType 0
puts the background back first, 1 does so again in front of each item, 2 doesn't.
================
*/
short ExecuteMenuItems(MENU_CTRL_ITEM *lmcip, short UpdateType)
{
    MENU_ITEM *lmip;
    short NumTabs = 0;

    if (!ExMenuSystemAvail) {
        return EXME_NOTAVAILABLE;
    }
    MC_CompletedFlag = 0;
    InDipslayMenuFlag = 1;
    SetNewMenuDelayedPtr = NULL;

    lmip = lmcip->MCI_MI_Ptr;

    NumHotspots = 0;

    do {
        ActOnType(lmip++, &NumTabs, 0, 0, 0, -1, UpdateType);
    } while (lmip->MI_Type != M_END);

    lmcip->MCI_HSCnt = NumHotspots;
    lmcip->MCI_FlowFlag = 3;
    lmcip->MCI_DestroyFnPtr = lmip->MI_Data;
    lmcip->MCI_EscFnPtr = lmip->MI_FnPtr;

    if (!SetNewMenuDelayedPtr) {
        AnimateAllIcons();

        FinishedDrawing();

        if (AfterDrawingFn) {
            AfterDrawingFn();
            AfterDrawingFn = NULL;
        }
    }

    InDipslayMenuFlag = 0;
    SetMCNewMenu(0);

    lmcip = &MenuList[NumMenus];
    return lmcip->MCI_FlowFlag;
}

/*
================
DestroyTopMenu

One menu fewer is open
================
*/
unsigned short DestroyTopMenu(void)
{
    NumMenus--;
    return 0;
}

/*
================
MenuControlFn

Shows the menu that SetNewMenu() has set
================
*/
short MenuControlFn(void)
{
    short RetVal;    // our name

    RetVal = EXM_ExecuteMenu(CurrentMenu);
    return RetVal;
}

/*
================
InitDisplayAnim

Draws a moving item with the picture that it stands at. AnimNum is negative for one that doesn't move, which isn't drawn here.
================
*/
short InitDisplayAnim(short XPos, short YPos, short GFXNum, short AlignType, short AnimNum, ANIMATE_ITEM *Header)
{
    if (AnimNum >= 0) {
        GFXNum = Header->A_DataPtr[Header->A_FrameNum];
        DoGraphic(XPos, YPos, GFXNum, AlignType);
    }
    return 0;
}

/*
================
ActOnType

Everything that is done with one item of a menu: fetches its number or text, works out its place, draws it, and notes it if it moves or can be
chosen. ColNum and RowNum say where in a table it stands; RowNum is -1 for one that stands alone. An unknown kind of item ends the program.
================
*/
unsigned short ActOnType(MENU_ITEM *lmip, short *TabNumPtr, short XStart, short YStart, short ColNum, short RowNum, short UDType)
{
    struct MI_MAIN *mp;
    struct MI_TABITEM *tip;
    struct MI_SCROLLBAR *sbp;
    short XPos;
    short YPos;
    short XSize;
    short YSize;
    short *csp;
    short *spp;
    char *cpp;
    char *cp;
    short AlignType;
    short AnimNum;
    short Data;
    long NumData;
    short TabNum;
    short ObjectType;
    ANIMATE_ITEM *aip;

    if (!ExMenuSystemAvail) {
        return EXME_NOTAVAILABLE;
    }
    spp = NULL;
    cpp = NULL;
    csp = NULL;
    XSize = 0;
    YSize = 0;
    ObjectType = lmip->MI_Type;

    if (RowNum == -1) {
        mp = &lmip->MI_Attr.MI_Main;
        tip = NULL;
        AlignType = mp->MI_M_Align;
        TabNum = -1;
        XPos = mp->MI_M_XPos;
        YPos = mp->MI_M_YPos;
    } else {
        CheckForInvalidInTables(ObjectType);

        mp = NULL;
        tip = &lmip->MI_Attr.MI_TabItem;
        AlignType = tip->MI_TI_Align;
        TabNum = *TabNumPtr;
        XPos = tip->MI_TI_XOff;
        YPos = tip->MI_TI_YOff;
    }

    if (RowNum == -1) {
        cp = lmip->MI_Data;
    } else {
        cp = (char *) lmip->MI_Data + tip->MI_TI_ESize * RowNum;
    }

    NumData = GetVarsFromMI(lmip, cp, &cpp, &csp, &spp);
    Data = NumData;

    CoordsCode(lmip, csp, spp, Data, &XPos, &YPos, &XSize, &YSize, &AlignType);
    XPos += XStart;
    YPos += YStart;

    if (AlignmentValid(ObjectType) && AlignType == 0) {
        ExitPrintf("ActOnType(): invalid align type");
    }
    if (ObjectType == M_ANIMATION) {
        AnimNum = AddSpecialAnimation(XPos, YPos, XSize, YSize, csp);
    } else {
        AnimNum = TestInsertAnimation(ObjectType, XPos, YPos, AlignType, csp, spp);
    }

    if (ObjectType == M_COMPLETE) {
        if (IsItNewMenu()) {
            BGComplete();
        } else if (UDType == 0) {
            DoBGRestore(0, 0, 640, 480, ALIGN_TOPLEFT);
        }
        MC_CompletedFlag = 1;
    } else if (ObjectType == M_INIT) {
        if (lmip->MI_Data) {
            ((void (*)()) lmip->MI_Data)();
        }
    } else {
        switch (lmip->MI_Type) {
        case EXMTP_DROPMENU:
            SetNewDropDownMenu(lmip->MI_Data);
            break;
        case EXMTP_ADDCSMTOHOTSPOT:
            if (NumHotspots > 0) {
                HotspotList[NumHotspots - 1].CsMPtr = lmip->MI_Data;
            }
            break;
        case EXMTP_HOTSPOTGODIR:
            if (NumHotspots > 0) {
                HotspotList[NumHotspots - 1].HS_EXINP_DIR = lmip->MI_Attr.MI_EXINP_Dir;
            }
            break;
        case EXMTP_COLUMNTEXT:
            DoColumnTextBoxes(lmip->MI_Attr.MI_Main.MI_M_XPos, lmip->MI_Attr.MI_Main.MI_M_YPos, lmip, AlignType);
            break;
        case EXMTP_BUTTON_CPTR:
            DoColour(4, 0);
            DoColour(2, 0x1C0730);
            EXM_DoAButton(lmip->MI_Data, XPos, YPos, XSize, YSize);
            break;
        case EXMTP_BUTTON_PTR_CPTR:
            DoColour(4, 0);
            DoColour(2, 0x1C0730);
            EXM_DoAButton(*(char **) lmip->MI_Data, XPos, YPos, XSize, YSize);
            break;
        case EXMTP_BUTTON_IMM:
        case EXMTP_BUTTON_LPTR:
            DoColour(4, 0);
            DoColour(2, 0x1C0730);
            EXM_DoAButton(GetTextAddr(Data), XPos, YPos, XSize, YSize);
            break;
        case M_FONT_IMM:
        case M_FONT_SPTR:
            DoFont(Data);
            break;
        case 57:
        case 58:
            DoColour(0, Data);
            break;
        case M_FONTCOLOUR_IMM:
        case M_FONTCOLOUR_SPTR:
            DoColour(1, Data);
            break;
        case M_DRAWCOLOUR_IMM:
        case M_DRAWCOLOUR_SPTR:
            DoColour(2, Data);
            break;
        case M_NUMBERTYPE_IMM:
        case M_NUMBERTYPE_SPTR:
            DoColour(3, Data);
            break;
        case M_BUTTONTYPE_IMM:
        case M_BUTTONTYPE_SPTR:
            DoColour(4, Data);
            break;
        case M_TEAMPANEL_IMM:
        case M_TEAMPANEL_SPTR:
            DoTeamPanel(XPos, YPos, Data);
            break;
        case M_PANELTYPE_IMM:
        case M_PANELTYPE_SPTR:
            DoColour(6, Data);
            break;
        case M_PANELTYPE7_IMM:
        case M_PANELTYPE7_SPTR:
            DoColour(7, Data);
            break;
        case M_PANELTYPE8_IMM:
        case M_PANELTYPE8_SPTR:
            DoColour(8, Data);
            break;
        case M_NOPANELTYPE_IMM:
        case M_NOPANELTYPE_SPTR:
            DoColour(9, Data);
            break;
        case M_RECTALIGN_IMM:
            sTextRectAlign = Data;
            break;
        case M_TABNUM:
            *TabNumPtr = Data;
            break;
        case M_TABLE:
            ShowTab(&lmip->MI_Attr.MI_TabDef, lmip->MI_Data, TabNumPtr, UDType);
            (*TabNumPtr)++;
            break;
        case M_TABLE_PTR:
            ShowTab(&lmip->MI_Attr.MI_TabDef, *(MENU_ITEM **) lmip->MI_Data, TabNumPtr, UDType);
            (*TabNumPtr)++;
            break;
        case M_HTABLE:
            ShowHTab(&lmip->MI_Attr.MI_TabDef, lmip->MI_Data, TabNumPtr, UDType);
            (*TabNumPtr)++;
            break;
        case M_HTABLE_PTR:
            ShowHTab(&lmip->MI_Attr.MI_TabDef, *(MENU_ITEM **) lmip->MI_Data, TabNumPtr, UDType);
            (*TabNumPtr)++;
            break;
        case M_SPECIAL:
            if (XPos == -1 && YPos == -1) {
                if (lmip->MI_Data) {
                    ((void (*)()) lmip->MI_Data)(-1, -1, XSize, YSize, RowNum);
                } else {
                    ExitPrintf("ShowAnItem(): invalid M_SPECIAL item");
                }
            }
            /* fall through */
        default:
            if (MC_CompletedFlag || IsItNewMenu()) {
                switch (ObjectType) {
                case M_BACKGROUND_IMM:
                case M_BACKGROUND_SPTR:
                    if (IsItNewMenu()) {
                        DoBackground(Data);
                    } else if (UDType == 0) {
                        DoBGRestore(0, 0, 640, 480, ALIGN_TOPLEFT);
                    }
                    break;
                case 1:
                case 2:
                case 5:
                case 6:
                case 9:
                case 10:
                case 37:
                case 38:
                case 74:
                case 75:
                    if (AnimNum >= 0) {
                        aip = &AnimateList[AnimNum];
                        Data = aip->A_DataPtr[aip->A_FrameNum];
                        DoGraphic(XPos, YPos, Data, AlignType);
                    }
                    break;
                case M_ANIMATION:
                    if (AnimNum >= 0) {
                        aip = &AnimateList[AnimNum];
                        ((SPECIAL_ANIMATION *) aip->A_DataPtr)->Anim_FnPtr(aip->A_XPos, aip->A_YPos, aip->A_XSize, aip->A_YSize,
                                aip->A_FrameNum);
                    }
                    break;
                case 7:
                case 8:
                    if (AnimNum >= 0) {
                        aip = &AnimateList[AnimNum];
                        Data = aip->A_DataPtr[aip->A_FrameNum];
                    }
                    break;
                case M_HOTSPOT:
                case M_HOTSPOT_SPTR:
                case 35:
                case M_HOTSPOT_FOLLOWS:
                case M_HOTSPOT_NUMBER_SPTR:
                case 68:
                case 69:
                    break;
                default:
                    if (UDType == 1 && MC_CompletedFlag) {
                        DoBGRestore(0, 0, 640, 480, ALIGN_TOPLEFT);
                    }
                    if (UDType == 1 && !MC_CompletedFlag) {
                        break;
                    }
                    switch (ObjectType) {
                    case M_RECTTEXT_CPTR:
                        if (mp) {
                            XSize = mp->MI_M_Align;
                            YSize = mp->MI_M_Dummy;
                        } else if (tip) {
                            XSize = tip->MI_TI_Align;
                            YSize = tip->MI_TI_ESize;
                        }
                        XDoTextAddr(XPos, YPos, cp, sTextRectAlign, XSize, YSize);

                        break;
                    case M_RECTTEXT_SPTR:
                    case M_RECTTEXT_IMM:
                        if (mp) {
                            XSize = mp->MI_M_Align;
                            YSize = mp->MI_M_Dummy;
                        } else if (tip) {
                            XSize = tip->MI_TI_Align;
                            YSize = tip->MI_TI_ESize;
                        }
                        XDoTextAddr(XPos, YPos, GetTextAddr(Data), sTextRectAlign, XSize, YSize);

                        break;
                    case M_RECTTEXT_PTR_CPTR:
                        if (mp) {
                            XSize = mp->MI_M_Align;
                            YSize = mp->MI_M_Dummy;
                        } else if (tip) {
                            XSize = tip->MI_TI_Align;
                            YSize = tip->MI_TI_ESize;
                        }
                        XDoTextAddr(XPos, YPos, cpp, sTextRectAlign, XSize, YSize);

                        break;
                    case M_TEXT_CPTR:
                        DoTextAddr(XPos, YPos, cp, AlignType);
                        RetTextAddrSize(cp, &XSize, &YSize);
                        break;
                    case M_TEXT_PTR_CPTR:
                        DoTextAddr(XPos, YPos, cpp, AlignType);
                        RetTextAddrSize(cpp, &XSize, &YSize);
                        break;
                    case M_ICON_IMM:
                    case M_ICON_SPTR:
                        DoGraphic(XPos, YPos, Data, AlignType);
                        RetGraphicSize(Data, &XSize, &YSize);
                        break;
                    case M_NUMBER_IMM:
                    case M_NUMBER_BPTR:
                    case M_NUMBER_UBPTR:
                    case M_NUMBER_SPTR:
                    case M_NUMBER_USPTR:
                    case M_NUMBER_LPTR:
                        // GetVarsFromMI() gives this number for one that is to stay invisible
                        if ((NumData & 0xFFFFFFFF) != 0x80000000) {
                            if (RowNum != -1 && ObjectType == M_NUMBER_IMM) {
                                DoNumber(XPos, YPos, NumData + RowNum, AlignType);
                            } else {
                                DoNumber(XPos, YPos, NumData, AlignType);
                            }
                        }
                        RetLastNumSize(&XSize, &YSize);
                        break;
                    case M_TEXT_IMM:
                    case M_TEXT_SPTR:
                        DoText(XPos, YPos, Data, AlignType);
                        RetTextSize(Data, &XSize, &YSize);
                        break;
                    case M_LINE:
                    case M_LINE_SPTR:
                        DoLine(XPos, YPos, XSize, YSize);
                        break;
                    case M_BOX:
                    case M_BOX_SPTR:
                        DoBox(XPos, YPos, XSize, YSize);
                        break;
                    case M_FILL:
                    case M_FILL_SPTR:
                        DoFill(XPos, YPos, XSize, YSize);
                        break;
                    case M_SLIDER_X:
                        sbp = (struct MI_SCROLLBAR *) csp;
                        SliderColour(sbp);

                        if (sbp->SliderSize > sbp->BarSize) {
                            DoButton(XPos, YPos, XSize, YSize);
                        } else {
                            DoButton(XPos + (sbp->SliderPosition * XSize) / sbp->BarSize, YPos,
                                    (sbp->SliderSize * XSize) / sbp->BarSize, YSize);
                        }
                        break;
                    case M_SLIDER_Y:
                        sbp = (struct MI_SCROLLBAR *) csp;
                        SliderColour(sbp);

                        if (sbp->SliderSize > sbp->BarSize) {
                            DoButton(XPos, YPos, XSize, YSize);
                        } else {
                            DoButton(XPos, YPos + (sbp->SliderPosition * YSize) / sbp->BarSize,
                                    XSize, (sbp->SliderSize * YSize) / sbp->BarSize);
                        }
                        break;
                    case M_SPECIAL:
                        if (XPos >= 0 && YPos >= 0) {
                            if (lmip->MI_Data) {
                                ((void (*)()) lmip->MI_Data)(XPos, YPos, XSize, YSize, RowNum);
                            } else {
                                ExitPrintf("ShowAnItem(): invalid M_SPECIAL");
                            }
                        }
                        break;
                    default:
                        ExitPrintf("ShowAnItem(): invalid display item");
                        break;
                    }
                    break;
                }
            }
            break;
        }
    }

    if (AnimNum >= NumAnimates) {
        ExitPrintf("Error, AnimNum is greater than NumAnimates @ ActOnType()");
    }
    if (lmip->MI_FnPtr) {
        switch (ObjectType) {
        case M_TEXT_IMM:
        case M_TEXT_SPTR:
        case M_TEXT_CPTR:
        case M_TEXT_PTR_CPTR:
        case M_NUMBER_IMM:
        case M_NUMBER_BPTR:
        case M_NUMBER_UBPTR:
        case M_NUMBER_SPTR:
        case M_NUMBER_USPTR:
        case M_NUMBER_LPTR:
        case M_FILL:
        case M_FILL_SPTR:
        case M_HOTSPOT_SPTR:
        case M_SPECIAL:
        case M_RECTTEXT_SPTR:
        case M_RECTTEXT_CPTR:
        case M_RECTTEXT_PTR_CPTR:
        case M_RECTTEXT_IMM:
            AddHotspot(XPos, YPos, XSize, YSize, AnimNum, AlignType, TabNum, ColNum, RowNum, (void *) (int) Data, lmip->MI_FnPtr, 0, HS_CHOOSE);

            break;
        case EXMTP_BUTTON_IMM:
        case EXMTP_BUTTON_CPTR:
        case EXMTP_BUTTON_PTR_CPTR:
        case EXMTP_BUTTON_LPTR:
            AddHotspot(XPos, YPos, XSize, YSize, AnimNum, AlignType, TabNum, ColNum, RowNum, (void *) (int) Data, lmip->MI_FnPtr, 0, HS_CHOOSE);

            break;
        case 1:
        case 2:
        case M_ICON_IMM:
        case M_ICON_SPTR:
        case 5:
        case 6:
        case 9:
        case 10:
        case 37:
        case 38:
        case 74:
        case 75:
            AddHotspot(XPos, YPos, XSize, YSize, AnimNum, AlignType, TabNum, ColNum, RowNum, (void *) (int) Data, lmip->MI_FnPtr, 0, HS_CHOOSE);

            break;
        case M_HOTSPOT:
            AddHotspot(XPos, YPos, XSize, YSize, AnimNum, AlignType, TabNum, ColNum, RowNum, lmip->MI_Data, lmip->MI_FnPtr, 2, HS_CHOOSE);

            break;
        case M_HOTSPOT_NUMBER_SPTR:
            if (RowNum == -1) {
                short *Temp = lmip->MI_Data;

                AddHotspot(XPos, YPos, XSize, YSize, AnimNum, AlignType, TabNum, ColNum, RowNum,
                        (void *) (int) *Temp, lmip->MI_FnPtr, 2, HS_CHOOSE);
            } else {
                short *Temp = lmip->MI_Data;

                AddHotspot(XPos, YPos, XSize, YSize, AnimNum, AlignType, TabNum, ColNum, RowNum,
                        (void *) (int) Temp[RowNum], lmip->MI_FnPtr, 2, HS_CHOOSE);
            }
            break;
        case 69:
            {
                short *Temp = lmip->MI_Data;

                AddHotspot(XPos, YPos, XSize, YSize, AnimNum, AlignType, TabNum, ColNum, RowNum,
                        (void *) (int) *Temp, lmip->MI_FnPtr, 2, HS_CHOOSE);
            }
            break;
        case 68:
            if (RowNum == -1) {
                short **Temp = lmip->MI_Data;

                AddHotspot((*Temp)[0], (*Temp)[1], (*Temp)[2], (*Temp)[3], AnimNum, AlignType, TabNum, ColNum, RowNum,
                        (void *) (int) Data, lmip->MI_FnPtr, 0, HS_CHOOSE);
            } else {
                short **Temp = lmip->MI_Data;

                AddHotspot(Temp[RowNum][0], Temp[RowNum][1], Temp[RowNum][2], Temp[RowNum][3], AnimNum, AlignType, TabNum, ColNum, RowNum,
                        (void *) (int) Data, lmip->MI_FnPtr, 0, HS_CHOOSE);
            }

            break;
        case M_HOTSPOT_FOLLOWS:
            AddHotspot(XPos, YPos, XSize, YSize, AnimNum, AlignType, TabNum, ColNum, RowNum, lmip->MI_Data, lmip->MI_FnPtr, 2, HS_FOLLOWS);

            break;
        case M_SLIDER_Y:
            AddHotspot(XPos, YPos, XSize, YSize, AnimNum, AlignType, TabNum, ColNum, RowNum, lmip->MI_Data, lmip->MI_FnPtr, 0, HS_SLIDER_Y);

            break;
        case M_SLIDER_X:
            AddHotspot(XPos, YPos, XSize, YSize, AnimNum, AlignType, TabNum, ColNum, RowNum, lmip->MI_Data, lmip->MI_FnPtr, 0, HS_SLIDER_X);

            break;
        default:
            printf("\n*TabNumPtr=%d", *TabNumPtr);
            printf("\nTabNum=%d", TabNum);
            printf("\nColNum=%d", ColNum);
            printf("\nRowNum=%d", RowNum);
            printf("\nXPos=%d", XPos);
            printf("\nYPos=%d", YPos);
            printf("\nlmip->MI_Type=%d", lmip->MI_Type);
            printf("\nObjectType=%d", ObjectType);
            ExitPrintf("ActOnType(): invalid hotspot item");
            break;
        }
    }

    return 0;
}

/*
================
CheckForInvalidInTables

Ends the program when an item stands in a table that can't be repeated for each line
================
*/
unsigned short CheckForInvalidInTables(short ObjectType)
{
    char lcString[100];

    switch (ObjectType) {
    case M_BACKGROUND_IMM:
    case M_BACKGROUND_SPTR:
    case 35:
    case M_INIT:
    case M_COMPLETE:
        sprintf(lcString, "ActOnType(): invalid table item: [%u]", ObjectType);
        ExitPrintf(lcString);
        return 0xFFFF;
    }
    return 0;
}

/*
================
GetVarsFromMI

What an item shows: the number is the result, whatever MI_Data points to, and the addresses of texts, places and lists of pictures come back in cpp,
csp and spp. cp is where the item's data are, for a line of a table its own. 0x80000000 stands for a number that is the last of its type and isn't
shown.
================
*/
long GetVarsFromMI(MENU_ITEM *lmip, char *cp, char **cpp, short **csp, short **spp)
{
    long Data;
    char lcString[100];

    Data = 0;

    switch (lmip->MI_Type) {
    case EXMTP_DROPMENU:
    case EXMTP_ADDCSMTOHOTSPOT:
    case EXMTP_HOTSPOTGODIR:
    case EXMTP_COLUMNTEXT:
    case EXMTP_BUTTON_CPTR:
    case EXMTP_BUTTON_PTR_CPTR:
    case M_TEXT_CPTR:
    case M_LINE:
    case M_BOX:
    case M_FILL:
    case M_HOTSPOT:
    case M_TABLE:
    case M_TABLE_PTR:
    case M_SPECIAL:
    case M_INIT:
    case M_COMPLETE:
    case M_HTABLE:
    case M_HTABLE_PTR:
    case M_HOTSPOT_FOLLOWS:
    case M_HOTSPOT_NUMBER_SPTR:
    case 69:
    case M_RECTTEXT_CPTR:
        break;
    case M_TEXT_PTR_CPTR:
    case M_RECTTEXT_PTR_CPTR:
        *cpp = *(char **) cp;
        break;
    case M_ANIMATION:
        *csp = (short *) lmip->MI_Data;
        break;
    case M_ICON_SPTR:
    case M_BACKGROUND_SPTR:
    case M_FONT_SPTR:
    case M_TEXT_SPTR:
    case M_FONTCOLOUR_SPTR:
    case M_DRAWCOLOUR_SPTR:
    case M_NUMBERTYPE_SPTR:
    case 58:
    case M_RECTTEXT_SPTR:
    case M_BUTTONTYPE_SPTR:
    case M_TEAMPANEL_SPTR:
    case M_PANELTYPE_SPTR:
    case M_PANELTYPE7_SPTR:
    case M_PANELTYPE8_SPTR:
    case M_NOPANELTYPE_SPTR:
    case EXMTP_BUTTON_LPTR:
        Data = *(short *) cp;
        break;
    case 1:
    case 5:
    case 7:
    case 9:
    case 37:
    case 74:
        *csp = (short *) lmip->MI_Data;
        Data = (*csp)[1];
        break;
    case M_LINE_SPTR:
    case M_BOX_SPTR:
    case M_FILL_SPTR:
    case M_HOTSPOT_SPTR:
    case M_SLIDER_X:
    case M_SLIDER_Y:
        *csp = (short *) lmip->MI_Data;
        break;
    case 2:
    case 6:
    case 8:
    case 10:
    case 38:
    case 75:
        *spp = *(short **) cp;
        Data = (*spp)[1];
        break;
    case M_ICON_IMM:
    case M_BACKGROUND_IMM:
    case M_FONT_IMM:
    case M_TEXT_IMM:
    case M_NUMBER_IMM:
    case M_FONTCOLOUR_IMM:
    case M_DRAWCOLOUR_IMM:
    case M_NUMBERTYPE_IMM:
    case 57:
    case M_TABNUM:
    case M_RECTALIGN_IMM:
    case M_BUTTONTYPE_IMM:
    case M_TEAMPANEL_IMM:
    case M_PANELTYPE_IMM:
    case M_PANELTYPE7_IMM:
    case M_PANELTYPE8_IMM:
    case M_NOPANELTYPE_IMM:
    case M_RECTTEXT_IMM:
    case EXMTP_BUTTON_IMM:
        Data = (int) lmip->MI_Data;
        break;
    case M_NUMBER_UBPTR:
        Data = *(unsigned char *) cp;
        if (Data == 0xFF) {
            Data = 0x80000000;
        }
        break;
    case M_NUMBER_BPTR:
        Data = *cp;
        if ((unsigned char) Data == 0x80) {
            Data = 0x80000000;
        }
        break;
    case M_NUMBER_USPTR:
        Data = *(unsigned short *) cp;
        if (Data == 0xFFFF) {
            Data = 0x80000000;
        }
        break;
    case M_NUMBER_SPTR:
        Data = *(short *) cp;
        if ((unsigned short) Data == 0x8000) {
            Data = 0x80000000;
        }
        break;
    case M_NUMBER_LPTR:
    case 68:
        Data = *(long *) cp;
        break;
    default:
        sprintf(lcString, "GetVarsFromMI(): invalid data type encountered [%u]", lmip->MI_Type);
        ExitPrintf(lcString);
        break;
    }

    return Data;
}

/*
================
CoordsCode

Where an item is to be drawn and how large it is. For a picture or a text it is measured, for most others it stands in the item, for the _SPTR kinds
where the item points to. AlignType is set for those whose place is always that of their upper left corner.
================
*/
static void CoordsCode(MENU_ITEM *lmip, short *csp, short *spp, short Data, short *XPos, short *YPos, short *XSize, short *YSize, short *AlignType)
{
    struct MI_BOX *bp;
    char lcString[100];
    short tx;
    short ty;

    switch (lmip->MI_Type) {
    case M_BACKGROUND_IMM:
    case M_BACKGROUND_SPTR:
    case M_FONT_IMM:
    case M_FONT_SPTR:
    case M_TEXT_CPTR:
    case M_TEXT_PTR_CPTR:
    case M_NUMBER_IMM:
    case M_NUMBER_BPTR:
    case M_NUMBER_UBPTR:
    case M_NUMBER_SPTR:
    case M_NUMBER_USPTR:
    case M_NUMBER_LPTR:
    case M_TABLE:
    case M_TABLE_PTR:
    case M_FONTCOLOUR_IMM:
    case M_FONTCOLOUR_SPTR:
    case M_DRAWCOLOUR_IMM:
    case M_DRAWCOLOUR_SPTR:
    case M_NUMBERTYPE_IMM:
    case M_NUMBERTYPE_SPTR:
    case M_INIT:
    case M_COMPLETE:
    case 57:
    case 58:
    case M_HTABLE:
    case M_HTABLE_PTR:
    case 68:
    case M_TABNUM:
    case M_BUTTONTYPE_IMM:
    case M_BUTTONTYPE_SPTR:
    case M_PANELTYPE_IMM:
    case M_PANELTYPE_SPTR:
    case M_PANELTYPE7_IMM:
    case M_PANELTYPE7_SPTR:
    case M_PANELTYPE8_IMM:
    case M_PANELTYPE8_SPTR:
    case M_NOPANELTYPE_IMM:
    case M_NOPANELTYPE_SPTR:
    case EXMTP_DROPMENU:
    case EXMTP_ADDCSMTOHOTSPOT:
    case EXMTP_HOTSPOTGODIR:
        break;
    case M_RECTTEXT_SPTR:
    case M_RECTTEXT_CPTR:
    case M_RECTALIGN_IMM:
    case M_RECTTEXT_PTR_CPTR:
    case M_RECTTEXT_IMM:
        *AlignType = ALIGN_TOPLEFT;
        break;
    case 1:
    case 2:
    case M_ICON_IMM:
    case M_ICON_SPTR:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 37:
    case 38:
    case 74:
    case 75:
        RetGraphicSize(Data, XSize, YSize);
        break;
    case M_TEXT_IMM:
    case M_TEXT_SPTR:
        RetTextSize(Data, XSize, YSize);
        break;
    case M_LINE:
    case M_BOX:
    case M_FILL:
    case M_HOTSPOT:
    case M_SPECIAL:
    case M_HOTSPOT_FOLLOWS:
    case M_SLIDER_X:
    case M_SLIDER_Y:
    case M_ANIMATION:
    case M_HOTSPOT_NUMBER_SPTR:
    case 69:
    case EXMTP_COLUMNTEXT:
        *AlignType = ALIGN_TOPLEFT;
        bp = &lmip->MI_Attr.MI_Box;
        *XPos = bp->MI_B_XPos;
        *YPos = bp->MI_B_YPos;
        *XSize = bp->MI_B_XSize;
        *YSize = bp->MI_B_YSize;
        break;
    case M_TEAMPANEL_IMM:
    case M_TEAMPANEL_SPTR:
        Team_Panel_X_Offset = lmip->MI_Attr.MI_Main.MI_M_Align;
        break;
    case EXMTP_BUTTON_IMM:
    case EXMTP_BUTTON_CPTR:
    case EXMTP_BUTTON_PTR_CPTR:
    case EXMTP_BUTTON_LPTR:
        *AlignType = ALIGN_TOPLEFT;
        bp = &lmip->MI_Attr.MI_Box;
        *XPos = bp->MI_B_XPos;
        *YPos = bp->MI_B_YPos;
        *XSize = bp->MI_B_XSize;
        *YSize = bp->MI_B_YSize;
        if (*XSize <= 0) {
            RetTextSize(Data, XSize, &ty);
            *XSize += 4;
        }
        if (*YSize <= 0) {
            RetTextSize(Data, &tx, YSize);
            *YSize += 4;
        }
        break;
    case M_LINE_SPTR:
    case M_BOX_SPTR:
    case M_FILL_SPTR:
    case M_HOTSPOT_SPTR:
        bp = (struct MI_BOX *) csp;
        *XPos = bp->MI_B_XPos;
        *YPos = bp->MI_B_YPos;
        *XSize = bp->MI_B_XSize;
        *YSize = bp->MI_B_YSize;
        break;
    default:
        sprintf(lcString, "CoordsCode(): error, an unsupported case has been encountered [%u]", lmip->MI_Type);
        ExitPrintf(lcString);
        break;
    }
}

/*
================
AlignmentValid

Whether an item needs to say how it is aligned: 0 for kinds that are no picture or text of their own
================
*/
unsigned short AlignmentValid(short Type)
{
    switch (Type) {
    case M_BACKGROUND_IMM:
    case M_BACKGROUND_SPTR:
    case M_FONT_IMM:
    case M_FONT_SPTR:
    case M_LINE:
    case M_LINE_SPTR:
    case M_BOX:
    case M_BOX_SPTR:
    case M_FILL:
    case M_FILL_SPTR:
    case M_TABLE:
    case M_TABLE_PTR:
    case 35:
    case M_SPECIAL:
    case M_FONTCOLOUR_IMM:
    case M_FONTCOLOUR_SPTR:
    case M_DRAWCOLOUR_IMM:
    case M_DRAWCOLOUR_SPTR:
    case M_NUMBERTYPE_IMM:
    case M_NUMBERTYPE_SPTR:
    case M_INIT:
    case M_COMPLETE:
    case 57:
    case 58:
    case M_HTABLE:
    case M_HTABLE_PTR:
    case 68:
    case M_TABNUM:
    case M_RECTALIGN_IMM:
    case M_BUTTONTYPE_IMM:
    case M_BUTTONTYPE_SPTR:
    case M_TEAMPANEL_IMM:
    case M_TEAMPANEL_SPTR:
    case M_PANELTYPE_IMM:
    case M_PANELTYPE_SPTR:
    case M_PANELTYPE7_IMM:
    case M_PANELTYPE7_SPTR:
    case M_PANELTYPE8_IMM:
    case M_PANELTYPE8_SPTR:
    case M_NOPANELTYPE_IMM:
    case M_NOPANELTYPE_SPTR:
    case EXMTP_DROPMENU:
    case EXMTP_ADDCSMTOHOTSPOT:
    case EXMTP_HOTSPOTGODIR:
    case EXMTP_COLUMNTEXT:
    case EXMTP_BUTTON_IMM:
    case EXMTP_BUTTON_CPTR:
    case EXMTP_BUTTON_PTR_CPTR:
    case EXMTP_BUTTON_LPTR:
        return 0;
    default:
        return 1;
    }
}

/*
================
ShowTab

Draws the items of a table once for each line, from the top down. A table without a number of lines has as many as SetMenuTableRows() has said.
================
*/
static void ShowTab(struct MI_TABDEF *tdp, MENU_ITEM *mip, short *TabNumPtr, short UDType)
{
    short XOffset;
    short YOffset;
    short ColNum;
    short RowNum;
    MENU_ITEM *temp_mip;
    short NumRows;    // our name

    XOffset = tdp->MI_TD_XPos;
    YOffset = tdp->MI_TD_YPos;
    NumRows = tdp->MI_TD_Rows ? tdp->MI_TD_Rows : MenuTableRows;

    for (RowNum = 0; RowNum < NumRows; RowNum++) {
        ColNum = 0;
        temp_mip = mip;
        while (temp_mip->MI_Type != M_END) {
            ActOnType(temp_mip++, TabNumPtr, XOffset, YOffset, ColNum++, RowNum, UDType);
        }
        YOffset += tdp->MI_TD_RowHeight;
    }
}

/*
================
ShowHTab

ShowTab() from the left to the right: each line of the table is a column here, and MI_TD_RowHeight its width
================
*/
static void ShowHTab(struct MI_TABDEF *tdp, MENU_ITEM *mip, short *TabNumPtr, short UDType)
{
    short XOffset;
    short YOffset;
    short ColNum;
    short RowNum;
    MENU_ITEM *temp_mip;
    short NumRows;    // our name

    XOffset = tdp->MI_TD_XPos;
    YOffset = tdp->MI_TD_YPos;
    NumRows = tdp->MI_TD_Rows ? tdp->MI_TD_Rows : MenuTableRows;

    for (RowNum = 0; RowNum < NumRows; RowNum++) {
        ColNum = 0;
        temp_mip = mip;
        while (temp_mip->MI_Type != M_END) {
            ActOnType(temp_mip++, TabNumPtr, XOffset, YOffset, ColNum++, RowNum, UDType);
        }
        XOffset += tdp->MI_TD_RowHeight;
    }
}

/*
================
AddHotspot

Notes a rectangle that can be chosen, with the function to call then. DataPtr belongs to that function, or is the struct MI_SCROLLBAR of a scroll bar.
================
*/
unsigned short AddHotspot(short XPos, short YPos, short XSize, short YSize, short AnimNum, short AlignType, short TabNum, short TabColNum,
        short TabRowNum, void *DataPtr, short (*FnPtr)(), short HelpFlag, short Type)
{
    short x;
    short y;
    HOTSPOT_ITEM *HS_Ptr;

    HS_Ptr = &HotspotList[NumHotspots];

    switch (AlignType & 3) {
    case 1:
        x = XPos;
        break;
    case 2:
        x = XPos - XSize / 2;
        break;
    case 3:
        x = XPos - XSize;
        break;
    default:
        x = 0;
        break;
    }
    switch (AlignType & 12) {
    case 4:
        y = YPos;
        break;
    case 8:
        y = YPos - YSize / 2;
        break;
    case 12:
        y = YPos - YSize;
        break;
    default:
        y = 0;
        break;
    }
    HS_Ptr->HS_XPos = x;
    HS_Ptr->HS_XSize = XSize;
    HS_Ptr->HS_YPos = y;
    HS_Ptr->HS_YSize = YSize;
    HS_Ptr->HS_AnimNum = AnimNum;

    HS_Ptr->HS_FnPtr = FnPtr;
    HS_Ptr->HS_TabNum = TabNum;
    HS_Ptr->HS_TabRowNum = TabRowNum;
    HS_Ptr->HS_TabColNum = TabColNum;
    HS_Ptr->HS_HelpFlag = HelpFlag;

    HS_Ptr->HS_OrigXPos = XPos;
    HS_Ptr->HS_OrigYPos = YPos;

    HS_Ptr->HS_DataPtr = DataPtr;
    HS_Ptr->HS_Type = Type;

    AddHotspotListBlock();

    return 0;
}

/*
================
ToggleAnimation

Lets an item that moves only between two states go to the other one. AnimDir is 2 for forwards, 3 for backwards, or -1 for the opposite of what it did
last.
================
*/
short ToggleAnimation(short AnimNum, short AnimDir)
{
    ANIMATE_ITEM *aip;

    aip = &AnimateList[AnimNum];
    if (aip->A_Type != ANIM_TOGGLE && aip->A_Type != ANIM_TOGGLE2) {
        ExitPrintf("ToggleAnimation(): invalid aip->A_Type");
    }
    switch (AnimDir) {
    case -1:
        switch (aip->A_FrameDir) {
        case ANIM_ATEND:
        case ANIM_FORWARDS:
            aip->A_FrameDir = ANIM_BACKWARDS;
            break;
        case ANIM_ATSTART:
        case ANIM_BACKWARDS:
            aip->A_FrameDir = ANIM_FORWARDS;
            break;
        }
        break;
    case ANIM_FORWARDS:
    case ANIM_BACKWARDS:
        aip->A_FrameDir = AnimDir;
        break;
    default:
        ExitPrintf("ToggleAnimation(): invalid AnimDir");
        break;
    }
    return 1;
}

/*
================
TestAllHotspots

Which item the pointer is on, and what a held button does to it: a scroll bar is moved here. The result is the number of the item, from 1 on, when it
has been chosen, the same number as a negative one when the pointer is only on it, and 0 when there is none.
================
*/
short TestAllHotspots(MENU_ITEM *lmip, short *pAnimateNumber)
{
    short HotspotNumber;
    short OverHSNum;
    short Temp;
    short Temp2;
    HOTSPOT_ITEM *HS_Ptr;
    HOTSPOT_ITEM *tHS_Ptr;
    struct MI_SCROLLBAR *sbp;

    OverHSNum = 0;

    if (DDMMenuBarisDone || CsDDM_CurrentMenu || MouseIsHeld) {
        return 0;
    }
    if (Dragging) {
        if (INP_COMMAND & (EXINP_CMD1 | EXINP_CMD2)) {
            HS_Ptr = &HotspotList[Dragging - 1];
            sbp = HS_Ptr->HS_DataPtr;

            if (HS_Ptr->HS_Type == HS_SLIDER_Y) {
                Temp = DragValue + ((MouseY - DragOffset) * sbp->BarSize) / HS_Ptr->HS_YSize;
            } else {
                Temp = DragValue + ((MouseX - DragOffset) * sbp->BarSize) / HS_Ptr->HS_XSize;
            }
            if (Temp < 0) {
                Temp = 0;
            } else if (Temp > sbp->BarSize - sbp->SliderSize) {
                Temp = sbp->BarSize - sbp->SliderSize;
            }
            if (sbp->SliderPosition != Temp) {
                sbp->SliderPosition = Temp;
                return Dragging;
            }

            return -Dragging;
        }
        Temp = Dragging;

        Dragging = 0;
        return Temp;
    }

    for (HotspotNumber = 0; HotspotNumber < NumHotspots; HotspotNumber++) {
        if (TestHotspot(HotspotNumber) == 1) {
            tHS_Ptr = &HotspotList[HotspotNumber];
            *pAnimateNumber = tHS_Ptr->HS_AnimNum;
            OverHSNum = HotspotNumber + 1;
            break;
        }
    }

    tHS_Ptr = &HotspotList[RedHotSpot - 1];
    if ((OverHSNum != RedHotSpot || LeapBetweenDDMenusFlag == 80) && RedHotSpot > 0 && tHS_Ptr->HS_Type == HS_FOLLOWS) {
        tHS_Ptr->HS_Status = 2;    // left
        DoHelpText(0);
        Temp = RedHotSpot;
        RedHotSpot = 0;
        return Temp;
    }

    HS_Ptr = &HotspotList[OverHSNum - 1];
    if (OverHSNum > 0 && RedHotSpot == 0 && HS_Ptr->HS_Type == HS_FOLLOWS) {
        HS_Ptr->HS_Status = 1;    // entered
        DoHelpText(OverHSNum);
        RedHotSpot = OverHSNum;
        RedHotSpot_OldMouseX = MouseX;
        RedHotSpot_OldMouseY = MouseY;
        RedHotSpot_DragX = RedHotSpot_DragY = 0;
        return OverHSNum;
    }

    if (OverHSNum == RedHotSpot && HS_Ptr->HS_Type == HS_FOLLOWS) {
        RedHotSpot_DragX += MouseX - RedHotSpot_OldMouseX;
        RedHotSpot_DragY += MouseY - RedHotSpot_OldMouseY;
        RedHotSpot_OldMouseX = MouseX;
        RedHotSpot_OldMouseY = MouseY;
    }

    if (MouseNeedsDeBounce) {
        if (INP_COMMAND == 0) {
            MouseNeedsDeBounce = 0;
        }
    } else if (INP_COMMAND & (EXINP_CMD1 | EXINP_CMD2)) {
        MouseNeedsDeBounce = 1;
        if (OverHSNum > 0) {
            if (HS_Ptr->HS_Type == HS_SLIDER_Y || HS_Ptr->HS_Type == HS_SLIDER_X) {
                sbp = HS_Ptr->HS_DataPtr;

                if (sbp->SliderSize >= sbp->BarSize) {
                    return -OverHSNum;
                }
                if (HS_Ptr->HS_Type == HS_SLIDER_Y
                        && MouseY > HS_Ptr->HS_YPos + (sbp->SliderPosition * HS_Ptr->HS_YSize) / sbp->BarSize
                        && MouseY < HS_Ptr->HS_YPos + ((sbp->SliderPosition + sbp->SliderSize) * HS_Ptr->HS_YSize) / sbp->BarSize) {
                    Dragging = OverHSNum;
                    DragOffset = MouseY;
                    DragValue = sbp->SliderPosition;
                    DragPtr = sbp;
                    return OverHSNum;
                }
                if (HS_Ptr->HS_Type == HS_SLIDER_X
                        && MouseX > HS_Ptr->HS_XPos + (sbp->SliderPosition * HS_Ptr->HS_XSize) / sbp->BarSize
                        && MouseX < HS_Ptr->HS_XPos + ((sbp->SliderPosition + sbp->SliderSize) * HS_Ptr->HS_XSize) / sbp->BarSize) {
                    Dragging = OverHSNum;
                    DragOffset = MouseX;
                    DragValue = sbp->SliderPosition;
                    DragPtr = sbp;
                    return OverHSNum;
                }

                if (HS_Ptr->HS_Type == HS_SLIDER_Y) {
                    Temp = ((MouseY - HS_Ptr->HS_YPos) * sbp->BarSize) / HS_Ptr->HS_YSize;
                } else {
                    Temp = ((MouseX - HS_Ptr->HS_XPos) * sbp->BarSize) / HS_Ptr->HS_XSize;
                }
                Temp -= sbp->SliderSize / 2;

                if (sbp->SliderSize == 1) {
                    Temp2 = 1;
                } else {
                    Temp2 = sbp->SliderSize - 1;
                }
                if (Temp < sbp->SliderPosition) {
                    if (sbp->SliderPosition - Temp2 < 0) {
                        sbp->SliderPosition = 0;
                    } else {
                        sbp->SliderPosition -= Temp2;
                    }
                } else if (sbp->SliderPosition + Temp2 > sbp->BarSize - sbp->SliderSize) {
                    sbp->SliderPosition = sbp->BarSize - sbp->SliderSize;
                } else {
                    sbp->SliderPosition += Temp2;
                }
            }
            return OverHSNum;
        }
        return OverHSNum;
    }

    DoHelpText(OverHSNum);

    if (OverHSNum > 0) {
        HS_Ptr->HS_Status = 0;
    }
    return -OverHSNum;
}

/*
================
GetRelativeMouseFromRHS

How far the pointer has moved since the last call within an item that follows it
================
*/
void GetRelativeMouseFromRHS(short *RelX, short *RelY)
{
    *RelX = RedHotSpot_DragX;
    *RelY = RedHotSpot_DragY;
    RedHotSpot_DragY = 0;
    RedHotSpot_DragX = 0;
}

/*
================
TestHotspot

Whether the pointer is on an item
================
*/
short TestHotspot(short n)
{
    HOTSPOT_ITEM *HS_Ptr;

    if (EXINP_Valid == 1) {
        if (n == EXINP_CurSel) {
            return 1;
        }
        return 0;
    }

    HS_Ptr = &HotspotList[n];
    if (MouseX < HS_Ptr->HS_XPos) {
        return 0;
    }
    if (MouseX >= HS_Ptr->HS_XPos + HS_Ptr->HS_XSize) {
        return 0;
    }
    if (HS_Ptr->HS_YPos > MouseY) {
        return 0;
    }
    if (MouseY >= HS_Ptr->HS_YPos + HS_Ptr->HS_YSize) {
        return 0;
    }
    return 1;
}

/*
================
AddAnimateItem

Notes a picture that changes. dp points to the number of pictures that each of its pictures stays, and then to the pictures, with a 0 behind the last.
The result is its place in the list, or -1 without one.
================
*/
short AddAnimateItem(short XPos, short YPos, short AlignType, short AnimType, short *dp)
{
    ANIMATE_ITEM *aip;
    short XSize;
    short YSize;

    if (!IsItNewMenu()) {
        return 0;
    }
    if (!dp) {
        return -1;
    }
    aip = &AnimateList[NumAnimates];

    if (IsItNewMenu() || aip->A_OrigDataPtr != &dp[1]) {
        if (!IsItNewMenu()) {
            DoBGRestore(aip->A_XPos, aip->A_YPos, aip->A_XSize, aip->A_YSize, aip->A_Align);
        }
        RetGraphicSize(dp[1], &XSize, &YSize);

        aip->A_Type = AnimType;
        aip->A_XPos = XPos;
        aip->A_YPos = YPos;
        aip->A_XSize = XSize;
        aip->A_YSize = YSize;
        aip->A_DataPtr = &dp[1];
        aip->A_OrigDataPtr = aip->A_DataPtr;
        aip->A_InitFrameDelay = *dp;
        aip->A_CurrentFrameDelay = 1;
        aip->A_FrameNum = 0;
        if (AnimType == ANIM_TOGGLE || AnimType == ANIM_TOGGLE2) {
            aip->A_FrameDir = ANIM_ATSTART;
        } else {
            aip->A_FrameDir = ANIM_FORWARDS;
        }
        aip->A_Align = AlignType;
    }

    AddAnimateListBlock();
    return NumAnimates - 1;
}

/*
================
AddSpecialAnimation

Notes a SPECIAL_ANIMATION, a function that is called again and again to draw something. The result is its place in the list.
================
*/
short AddSpecialAnimation(short XPos, short YPos, short XSize, short YSize, short *dp)
{
    ANIMATE_ITEM *aip;

    if (!IsItNewMenu()) {
        return 0;
    }
    aip = &AnimateList[NumAnimates];

    if (IsItNewMenu()) {
        aip->A_Type = ANIM_SPECIAL;
        aip->A_XPos = XPos;
        aip->A_YPos = YPos;
        aip->A_XSize = XSize;
        aip->A_YSize = YSize;
        aip->A_DataPtr = dp;
        aip->A_InitFrameDelay = *dp;
        aip->A_CurrentFrameDelay = *dp;
        aip->A_FrameNum = 0;
        aip->A_Align = ALIGN_TOPLEFT;
        aip->A_FrameDir = ANIM_FORWARDS;
    }

    AddAnimateListBlock();
    return NumAnimates - 1;
}

/*
================
AnimateAllIcons

Moves all items on that move by themselves. A pointer that moves freely is taken away meanwhile.
================
*/
static void AnimateAllIcons(void)
{
    ANIMATE_ITEM *aip;
    short i;

    if (!UseJumpAroundInMenus) {
        RemoveCursor(0);
    }
    for (i = 0; i < NumAnimates; i++) {
        aip = &AnimateList[i];
        if (aip->A_Type == ANIM_ENDLESS || aip->A_Type == ANIM_PATH || aip->A_Type == ANIM_POINTER || aip->A_Type == ANIM_SPECIAL ||
                ((aip->A_Type == ANIM_TOGGLE || aip->A_Type == ANIM_TOGGLE2) && aip->A_FrameDir >= ANIM_FORWARDS)) {
            AnimateAnIcon(i);
        }
    }
    if (!UseJumpAroundInMenus) {
        ReplaceCursor(0, 0);
    }
}

/*
================
AnimateAnIcon

Moves an item to its next picture when it is time for that, and draws it. The result is 0 when it has come to its end.
================
*/
short AnimateAnIcon(short Number)
{
    short gfxnum;
    ANIMATE_ITEM *aip;
    short x;
    short y;

    gfxnum = 0;

    if (Number == -1) {
        return 0;
    }
    if (DDM_MenuIsActive || CsDDM_CurrentMenu || DDMMenuBarisDone) {
        return 1;
    }
    aip = &AnimateList[Number];
    aip->A_CurrentFrameDelay -= abs(FrameTime);

    if (aip->A_CurrentFrameDelay > 0) {
        return 1;
    }
    if (aip->A_Type == ANIM_POINTER) {
        switch (aip->A_Align & 3) {
        case 1:
            x = aip->A_XPos;
            break;
        case 2:
            x = aip->A_XPos - aip->A_XSize / 2;
            break;
        case 3:
            x = aip->A_XPos - aip->A_XSize;
            break;
        default:
            x = 0;
            break;
        }
        switch (aip->A_Align & 12) {
        case 4:
            y = aip->A_YPos;
            break;
        case 8:
            y = aip->A_YPos - aip->A_YSize / 2;
            break;
        case 12:
            y = aip->A_YPos - aip->A_YSize;
            break;
        default:
            y = 0;
            break;
        }
        if (MouseX < x || MouseX >= x + aip->A_XSize || MouseY < y || MouseY >= y + aip->A_YSize) {
            return 1;
        }
    }
    aip->A_CurrentFrameDelay = aip->A_InitFrameDelay;

    if (aip->A_FrameDir == ANIM_FORWARDS) {
        aip->A_FrameNum++;
        if (aip->A_Type == ANIM_PATH) {
            gfxnum = aip->A_DataPtr[aip->A_FrameNum * 3 - 1];

            if (gfxnum == 0) {
                aip->A_FrameNum = 0;
            }
            gfxnum = aip->A_DataPtr[aip->A_FrameNum * 3 - 1];
            DoBGRestore(aip->A_XPos, aip->A_YPos, aip->A_XSize, aip->A_YSize, aip->A_Align);

            aip->A_XPos = aip->A_DataPtr[aip->A_FrameNum * 3 - 3];
            aip->A_YPos = aip->A_DataPtr[aip->A_FrameNum * 3 - 2];
        } else if (aip->A_Type == ANIM_SPECIAL) {
            if (aip->A_FrameNum == ((SPECIAL_ANIMATION *) aip->A_DataPtr)->NumFrames) {
                aip->A_FrameNum = 0;
            }
        } else {
            gfxnum = aip->A_DataPtr[aip->A_FrameNum];
            if (gfxnum == 0) {
                if (aip->A_Type == ANIM_TOGGLE || aip->A_Type == ANIM_TOGGLE2) {
                    aip->A_FrameNum--;
                    aip->A_FrameDir = ANIM_ATEND;
                    return 0;
                }
                aip->A_FrameNum = 0;

                if (aip->A_Type == ANIM_ONCE) {
                    return 0;
                }
            }
        }
    } else {
        aip->A_FrameNum--;
        if (aip->A_FrameNum < 0) {
            aip->A_FrameNum = 0;
            aip->A_FrameDir = ANIM_ATSTART;
            return 0;
        }
    }

    if (aip->A_Type == ANIM_SPECIAL) {
        ((SPECIAL_ANIMATION *) aip->A_DataPtr)->Anim_FnPtr(aip->A_XPos, aip->A_YPos, aip->A_XSize, aip->A_YSize, aip->A_FrameNum);
        return 1;
    }

    if (aip->A_Type != ANIM_PATH) {
        gfxnum = aip->A_DataPtr[aip->A_FrameNum];
        DoBGRestore(aip->A_XPos, aip->A_YPos, aip->A_XSize, aip->A_YSize, aip->A_Align);
    }

    DoGraphic(aip->A_XPos, aip->A_YPos, gfxnum, aip->A_Align);
    RetGraphicSize(gfxnum, &aip->A_XSize, &aip->A_YSize);

    return 1;
}

/*
================
InitDropDownMenus

Clears the drop-down and pop-up menu state for a new menu
================
*/
unsigned short InitDropDownMenus(void)
{
    DDMCurrentMenu = NULL;
    CsDDM_CurrentMenu = NULL;
    DDM_TopOffset = NumSubMenus = 0;
    MouseIsHeld = 0;
    HeldTimer = 10;
    return 0;
}

/*
================
CloseDropDownMenus

Forgets the current drop-down and pop-up menus when a menu closes
================
*/
unsigned short CloseDropDownMenus(void)
{
    CsDDM_CurrentMenu = NULL;
    DDMCurrentMenu = NULL;
    return 0;
}

/*
================
InitExInput

Clears the chosen drop-down menu of the menu input
================
*/
unsigned short InitExInput(void)
{
    EXINP_SelMenu = 0;
    return 0;
}

/*
================
CloseExInput

Does nothing
================
*/
unsigned short CloseExInput(void)
{
    return 0;
}

/*
================
DDMGetMetrics

Works out how large the drop-down menus are and where they open. With OptionalRedirect it is a single pop-up menu, whose measures go there.
================
*/
unsigned short DDMGetMetrics(DROP_MENU_ITEM *Menu, tsMenuMetrics *OptionalRedirect)
{
    HOTSPOT_ITEM *Hit;
    DROP_MENU_ITEM *DMIPtr;
    DROP_MENU_ITEM *tDMIPtr;
    short LastStringWidth = 0;
    short i;
    short TotalXOffset = 32;
    short LargestStringWidth;
    short ThisStringWidth;
    short NoOfItemsInMenu;
    short RTASYSize;
    short EveryThingsOK;
    short RCSXSize;
    short RCSYSize;
    short mx;
    short my;
    char *textstr;
    char *textstr2;

    if (NumHotspots) {
        Hit = &HotspotList[EXINP_CurSel];
    } else {
        Hit = NULL;
    }
    if (!OptionalRedirect) {
        NoOfMenus = 0;
        for (i = 0; i < 20; i++) {
            memset(&MenuMetrics[0], 0, sizeof(tsMenuMetrics));    // BUG: clears entry 0 twenty times instead of MenuMetrics[i]
        }
    }
    DMIPtr = Menu;

    DoFont(2);
    DoColour(1, FCOL_White);

    RetCharSize('!', &RCSXSize, &RCSYSize);
    DDMFontHeight = RCSYSize;

    do {
        textstr = NULL;
        switch (DMIPtr->Type) {
        case DDMI_SETFONT:
            if ((int) DMIPtr->TextString != -1) {
                DoFont((int) DMIPtr->TextString);
            }
            if (DMIPtr->X != -1) {
                DoColour(1, DMIPtr->X);
            }
            break;
        case DDMI_HEADER_IMM:
            textstr = GetTextAddr((int) DMIPtr->TextString);
            /* fall through */
        case DDMI_HEADER_CPTR:
            if (!textstr) {
                textstr = DMIPtr->TextString;
            }
            /* fall through */
        case DDMI_HEADER_PTRCPTR:
            if (!textstr) {
                textstr = *(char **) DMIPtr->TextString;
            }
            /* fall through */
        case DDMI_HEADER_LPTR:
            if (!textstr) {
                textstr = GetTextAddr(*(short *) DMIPtr->TextString);
            }
            NoOfItemsInMenu = 0;
            LargestStringWidth = 0;
            RetTextAddrSize(textstr, &ThisStringWidth, &RTASYSize);
            if (OptionalRedirect) {
                OptionalRedirect->HeaderWidth = ThisStringWidth;
            } else {
                MenuMetrics[NoOfMenus].HeaderWidth = ThisStringWidth;
            }
            tDMIPtr = DMIPtr + 1;

            EveryThingsOK = 1;
            do {
                textstr2 = NULL;
                switch (tDMIPtr->Type) {
                case DDMI_HEADER_IMM:
                case DDMI_HEADER_CPTR:
                case DDMI_HEADER_PTRCPTR:
                case DDMI_HEADER_LPTR:
                case DDMI_END:
                    EveryThingsOK = 0;
                    break;
                case DDMI_ITEM_IMM:
                    textstr2 = GetTextAddr((int) tDMIPtr->TextString);
                    /* fall through */
                case DDMI_ITEM_CPTR:
                    if (!textstr2) {
                        textstr2 = tDMIPtr->TextString;
                    }
                    /* fall through */
                case DDMI_ITEM_PTRCPTR:
                    if (!textstr2) {
                        textstr2 = *(char **) tDMIPtr->TextString;
                    }
                    /* fall through */
                case DDMI_ITEM_LPTR:
                    if (!textstr2) {
                        textstr2 = GetTextAddr(*(short *) tDMIPtr->TextString);
                    }
                    RetTextAddrSize(textstr2, &ThisStringWidth, &RTASYSize);
                    if (ThisStringWidth > LargestStringWidth) {
                        LargestStringWidth = ThisStringWidth;
                    }
                    /* fall through */
                case DDMI_DIVIDER:
                    NoOfItemsInMenu++;
                    break;
                }
                tDMIPtr++;
            } while (EveryThingsOK);

            if (OptionalRedirect) {
                mx = MouseX;
                my = MouseY;
                if (EXINP_Valid && Hit) {
                    mx = Hit->HS_XPos;
                    my = Hit->HS_YPos;
                }

                if (OptionalRedirect->MenuX == 0) {
                    if (mx > 8) {
                        OptionalRedirect->MenuX = mx - 8;
                    } else {
                        OptionalRedirect->MenuX = mx;
                    }
                }
                if (OptionalRedirect->MenuY == 0) {
                    if (my > 8) {
                        OptionalRedirect->MenuY = my - 8;
                    } else {
                        OptionalRedirect->MenuY = my;
                    }
                }
                if (DMIPtr->W != -1) {
                    OptionalRedirect->MenuW = DMIPtr->W;
                } else {
                    OptionalRedirect->MenuW = LargestStringWidth + DDMFontHeight * 2;
                }
                if (DMIPtr->H != -1) {
                    OptionalRedirect->MenuH = DMIPtr->H;
                } else {
                    OptionalRedirect->MenuH = (DDMFontHeight + (DDMFontHeight >> 2)) * NoOfItemsInMenu;
                }

                if (OptionalRedirect->MenuX + OptionalRedirect->MenuW + 2 > 640) {
                    OptionalRedirect->MenuX = 636 - OptionalRedirect->MenuW;
                    if (OptionalRedirect->MenuX < 0) {
                        OptionalRedirect->MenuX = 0;
                    }
                }
                if (OptionalRedirect->MenuY + OptionalRedirect->MenuH + 2 > 480) {
                    OptionalRedirect->MenuY = 476 - OptionalRedirect->MenuH;
                    if (OptionalRedirect->MenuY < 0) {
                        OptionalRedirect->MenuY = 0;
                    }
                }
                if ((DDMFontHeight + (DDMFontHeight >> 2)) * NoOfItemsInMenu > 480) {
                    OptionalRedirect->NoOfItems = 480 / (DDMFontHeight + (DDMFontHeight >> 2)) - 1;
                } else {
                    OptionalRedirect->NoOfItems = NoOfItemsInMenu;
                }
                OptionalRedirect->MenuID = 0x4000;
                OptionalRedirect->DMIPtr = DMIPtr;
                OptionalRedirect->Font = CurrentFont;
                OptionalRedirect->FontColour = GetColour();
                return 0;
            }

            if (DMIPtr->X != -1) {
                MenuMetrics[NoOfMenus].MenuX = DMIPtr->X;
                TotalXOffset = DMIPtr->X;
            } else {
                MenuMetrics[NoOfMenus].MenuX = TotalXOffset;
            }
            if (DMIPtr->Y != -1) {
                MenuMetrics[NoOfMenus].MenuY = DMIPtr->Y;
            } else {
                MenuMetrics[NoOfMenus].MenuY = 0;
            }
            if (DMIPtr->W != -1) {
                MenuMetrics[NoOfMenus].MenuW = DMIPtr->W;
            } else {
                MenuMetrics[NoOfMenus].MenuW = LargestStringWidth + DDMFontHeight * 2;
            }
            if (DMIPtr->H != -1) {
                MenuMetrics[NoOfMenus].MenuH = DMIPtr->H;
            } else {
                MenuMetrics[NoOfMenus].MenuH = (DDMFontHeight + (DDMFontHeight >> 2)) * NoOfItemsInMenu;
            }

            if (MenuMetrics[NoOfMenus].MenuX + MenuMetrics[NoOfMenus].MenuW > 640) {
                MenuMetrics[NoOfMenus].MenuX -= MenuMetrics[NoOfMenus].MenuX + MenuMetrics[NoOfMenus].MenuW - 638;

                if (MenuMetrics[NoOfMenus].MenuX < 0) {
                    MenuMetrics[NoOfMenus].MenuX = 0;
                    MenuMetrics[NoOfMenus].MenuW = 639;
                }
            }
            if (MenuMetrics[NoOfMenus].MenuY + MenuMetrics[NoOfMenus].MenuH > 480) {
                MenuMetrics[NoOfMenus].MenuY -= MenuMetrics[NoOfMenus].MenuY + MenuMetrics[NoOfMenus].MenuH - 478;

                if (MenuMetrics[NoOfMenus].MenuY < 0) {
                    MenuMetrics[NoOfMenus].MenuY = 0;
                    MenuMetrics[NoOfMenus].MenuH = 479;
                }
            }

            if ((DDMFontHeight + (DDMFontHeight >> 2)) * NoOfItemsInMenu > 480) {
                MenuMetrics[NoOfMenus].NoOfItems = 480 / (DDMFontHeight + (DDMFontHeight >> 2)) - 1;
            } else {
                MenuMetrics[NoOfMenus].NoOfItems = NoOfItemsInMenu;
            }

            MenuMetrics[NoOfMenus].MenuID = NoOfMenus;
            MenuMetrics[NoOfMenus].DMIPtr = DMIPtr;
            MenuMetrics[NoOfMenus].Font = CurrentFont;
            MenuMetrics[NoOfMenus].FontColour = GetColour();

            RetTextAddrSize(textstr, &LastStringWidth, &RTASYSize);
            TotalXOffset += LastStringWidth + DDMFontHeight + (DDMFontHeight >> 2);
            NoOfMenus++;
            break;
        }

        DMIPtr++;
    } while (DMIPtr->Type != DDMI_END && NoOfMenus < 20);

    return 0;
}

/*
================
CreateSubMenuArray

Does nothing
================
*/
unsigned short CreateSubMenuArray(DROP_MENU_ITEM *lDMIPtr)
{
    return 0;
}

/*
================
SetNewDropDownMenu

Gives the current menu a bar with drop-down menus at the top of the screen
================
*/
unsigned short SetNewDropDownMenu(DROP_MENU_ITEM *DMPtr)
{
    DDMCurrentMenu = DMPtr;
    DDMGetMetrics(DMPtr, NULL);
    return 0;
}

/*
================
DisplayDropDownMenuBar

Shows the bar with the drop-down menus when the pointer comes to the upper edge of the screen, and takes it away when it leaves and none of the
menus is open
================
*/
unsigned short DisplayDropDownMenuBar(void)
{
    DROP_MENU_HEADER DMH;

    if (!DDMCurrentMenu) {
        return EXME_NOTAVAILABLE;
    }
    if (MouseY < 10 && !DDMMenuBarisDone && !CsDDM_CurrentMenu) {
        DDMMenuBarisDone = 1;
        PlaySound(0);

        if (DDMCurrentMenu && DDMCurrentMenu->InitFunctionPtr) {
            DMH.VoidPtr = DDMCurrentMenu;
            DMH.MenuID = 0;
            DMH.ItemID = 0;
            DMH.DMIPtr = NULL;
            DDMCurrentMenu->InitFunctionPtr(&DMH);
        }

        DrawDDM(DDM_MenuIsActive - 1);

        DDMDrawBar();

        OldBarSel = -1;
        ResetScreenSection(4);
    }

    if (MouseY >= 25 && DDMMenuBarisDone && !DDM_MenuIsActive) {
        DDMRemoveBar();
        DDMMenuBarisDone = 0;
    }

    return 0;
}

/*
================
DDMDrawBar

Draws the bar with the names of the drop-down menus, and keeps what was there for DDMRemoveBar()
================
*/
unsigned short DDMDrawBar(void)
{
    DROP_MENU_ITEM *DMIPtr;
    int i;
    char *textstr;

    i = 0;

    if (!DDMCurrentMenu) {
        return EXME_NOTAVAILABLE;
    }

    DMIPtr = DDMCurrentMenu;

    PreserveScreenSection(3, 0, 0, 640, 24);

    DoColour(4, 0);
    DoColour(2, 0x1C0730);

    DoButton(0, 0, 640, 24);

    DoColour(1, FCOL_White);
    do {
        textstr = NULL;
        switch (DMIPtr->Type) {
        case DDMI_HEADER_IMM:
            textstr = GetTextAddr((int) DMIPtr->TextString);
            /* fall through */
        case DDMI_HEADER_CPTR:
            if (!textstr) {
                textstr = DMIPtr->TextString;
            }
            /* fall through */
        case DDMI_HEADER_PTRCPTR:
            if (!textstr) {
                textstr = *(char **) DMIPtr->TextString;
            }
            /* fall through */
        case DDMI_HEADER_LPTR:
            if (!textstr) {
                textstr = GetTextAddr(*(short *) DMIPtr->TextString);
            }
            if (MenuMetrics[i].Font != -1) {
                DoFont(MenuMetrics[i].Font);
            }
            if (MenuMetrics[i].FontColour != -1) {
                DoColour(1, MenuMetrics[i].FontColour);
            }
            DoTextAddr(MenuMetrics[i].MenuX + 4, MenuMetrics[i].MenuY + 4, textstr, ALIGN_TOPLEFT);
            i++;
            break;
        }
        DMIPtr++;
    } while (DMIPtr->Type != DDMI_END);

    return 0;
}

/*
================
DDMRemoveBar

Takes away the drop-down menu bar at the top of the screen and puts back what was under it
================
*/
void DDMRemoveBar(void)
{
    RestoreScreenSection(3);
}

/*
================
ActOnDropDownMenu

Opens, changes and closes the drop-down menus as the pointer or the pad asks for it. The result is that of the function of a chosen line, or 0.
================
*/
unsigned short ActOnDropDownMenu(void)
{
    short i;
    short tick;
    static bool ButtonOrTopOfScreen = 0;

    if (!(INP_COMMAND & (EXINP_CMD1 | EXINP_CMD2))) {
        if (HeldTimer == 0) {
            MouseIsHeld = 0;
        } else {
            HeldTimer--;
        }
    }
    DisplayDropDownMenuBar();
    if (CsDDM_CurrentMenu) {
        return ActOnDDMInternal(0x4000);
    }
    DDM_MenuNeedsErasing = 0;
    if (!DDMCurrentMenu) {
        return 0;
    }
    if (LeapBetweenDDMenusFlag) {
        tick = 0;
        if (LeapBetweenDDMenusFlag == 80) {
            OrigJumpAroundMouseX = MouseX;
            if (MouseY < 26) {
                OrigJumpAroundMouseY = 26;
            } else {
                OrigJumpAroundMouseY = MouseY;
            }
            ButtonOrTopOfScreen = 1;
            tick = 1;
        }
        if (LeapBetweenDDMenusFlag == 20) {
            tick = DDM_MenuIsActive + 1;
            if (tick > NoOfMenus) {
                tick = 1;
            }
        }
        if (LeapBetweenDDMenusFlag == 40) {
            tick = DDM_MenuIsActive - 1;
            if (tick <= 0) {
                tick = NoOfMenus;
            }
        }
        if (LeapBetweenDDMenusFlag == 120) {
            tick = 0;
            if (ButtonOrTopOfScreen == 1) {
                ReplaceCursorAt(OrigJumpAroundMouseX, OrigJumpAroundMouseY);
            }
            ButtonOrTopOfScreen = 0;
        } else {
            EXINP_SelItem = 0;
            OldBarSel = -1;
            if (tick) {
                MouseY = MenuMetrics[tick - 1].MenuY + 8;
                ReplaceCursorAt(MenuMetrics[tick - 1].MenuX + MenuMetrics[tick - 1].HeaderWidth - 1, MouseY);
            }
        }
        LeapBetweenDDMenusFlag = 0;
    } else if (EXINP_SelMenu) {
        tick = EXINP_SelMenu;
    } else {
        tick = 0;
        if (DDMMenuBarisDone) {
            if (DDM_MenuIsActive) {
                if (MouseY < 24) {
                    for (i = 0; i < NoOfMenus; i++) {
                        if (MouseX > MenuMetrics[i].MenuX && MouseX < MenuMetrics[i].MenuX + MenuMetrics[i].HeaderWidth) {
                            if (i + 1 == DDM_MenuIsActive) {
                                tick = DDM_MenuIsActive;
                            } else {
                                tick = 0;
                            }
                        }
                    }
                } else {
                    if (MouseX < MenuMetrics[DDM_MenuIsActive - 1].MenuX
                            || MouseX > MenuMetrics[DDM_MenuIsActive - 1].MenuX + MenuMetrics[DDM_MenuIsActive - 1].MenuW
                            || MouseY > MenuMetrics[DDM_MenuIsActive - 1].MenuY + MenuMetrics[DDM_MenuIsActive - 1].MenuH + 24) {
                        tick = 0;
                    } else {
                        tick = DDM_MenuIsActive;
                    }
                }
            } else {
                for (i = 0; i < NoOfMenus; i++) {
                    if (MouseX > MenuMetrics[i].MenuX && MouseX < MenuMetrics[i].MenuX + MenuMetrics[i].HeaderWidth && MouseY < 24) {
                        tick = i + 1;
                        break;
                    }
                    tick = 0;
                }
            }
        }
        if (!DDMMenuBarisDone) {
            tick = 0;
        } else if (MouseY >= 25 && tick == 0) {
            DDM_MenuIsActive = 1;
        }
    }
    if (tick != DDM_MenuIsActive) {
        if (DDM_MenuIsActive) {
            EraseDDM();
            DDM_MenuIsActive = 0;
            JumpAroundJustRemovedDDM = 1;
        }
        if (tick) {
            DDM_MenuIsActive = tick;
            if (DDMMenuBarisDone) {
                DrawDDM(tick - 1);
            }
        }
    }
    if (tick) {
        return ActOnDDMInternal(tick - 1);
    }
    return 0;
}

/*
================
InitialisePopupMenu

Opens the pop-up menu that belongs to an item
================
*/
static void InitialisePopupMenu(short HSNum)
{
    DROP_MENU_HEADER DMH;

    PlaySound(0);

    CsDDM_CurrentMenu = HotspotList[HSNum].CsMPtr;

    if (CsDDM_CurrentMenu->InitFunctionPtr) {
        DMH.VoidPtr = &HotspotList[HSNum];
        DMH.MenuID = HSNum;
        DMH.ItemID = 0;
        DMH.DMIPtr = NULL;
        CsDDM_CurrentMenu->InitFunctionPtr(&DMH);
    }
    memset(&CsDDM_Metrics, 0, sizeof(tsMenuMetrics));
    DDMGetMetrics(CsDDM_CurrentMenu, &CsDDM_Metrics);
    DrawCsDDM(&CsDDM_Metrics);

    OldBarSel = -1;
    ResetScreenSection(4);
    OrigJumpAroundMouseX = MouseX;
    OrigJumpAroundMouseY = MouseY;
}

/*
================
ActOnDDMInternal

Lights up the line of an open menu that the pointer is on, and calls its function when a button is pressed. MenuID is the number of the drop-down
menu, or 0x4000 for the pop-up menu. The result is what the function wants (MENU_), or 0.
================
*/
unsigned short ActOnDDMInternal(short MenuID)
{
    short BarYPos;
    short Barsel;
    DROP_MENU_ITEM *DMIPtr;
    DROP_MENU_HEADER DMH;
    short result;

    Barsel = 0;
    DMIPtr = NULL;

    result = 0;

    DMCurrentFunction = NULL;

    if (MenuID < 0x4000) {
        if ((MouseY > 24 && MouseY < MenuMetrics[MenuID].MenuH + 24) || EXINP_SelMenu) {
            if (EXINP_SelMenu) {
                Barsel = EXINP_SelItem;
            } else {
                Barsel = (MouseY - 24) / (DDMFontHeight + (DDMFontHeight >> 2));
            }
            DMIPtr = &MenuMetrics[MenuID].DMIPtr[Barsel + 1];
            DMCurrentFunction = DMIPtr->FunctionPtr;

            if (Barsel != OldBarSel) {
                BarYPos = Barsel * (DDMFontHeight + (DDMFontHeight >> 2));

                if (OldBarSel != -1) {
                    RestoreScreenSection(4);
                }

                PreserveScreenSection(4, MenuMetrics[MenuID].MenuX + 2, BarYPos + 24, MenuMetrics[MenuID].MenuW - 4, DDMFontHeight);
                if (DMIPtr->Status & DDMI_ACTIVE) {
                    DoColour(2, 0x7C1E05);
                } else {
                    DoColour(2, 0x4C4C4C);
                }
                DoFill(MenuMetrics[MenuID].MenuX + 2, BarYPos + 24, MenuMetrics[MenuID].MenuW - 4, DDMFontHeight);

                DDMCursorY = MenuMetrics[MenuID].MenuY + BarYPos + DDM_TopOffset;
                DrawDDMElement(DMIPtr, MenuID, NULL);

                if (DMIPtr->DSMItemPtr) {
                    if (BarYPos != OldBarYPos) {
                        CreateSubMenuArray(DMIPtr->DSMItemPtr);
                    }
                    OldBarYPos = BarYPos;
                }
                OldBarSel = Barsel;
            }
        } else {
            DMCurrentFunction = NULL;
        }
    } else {
        if (CsDDM_CurrentMenu && MouseY >= CsDDM_Metrics.MenuY && MouseY < CsDDM_Metrics.MenuH + CsDDM_Metrics.MenuY) {
            if (EXINP_SelMenu) {
                Barsel = EXINP_SelItem;
            } else {
                Barsel = (MouseY - CsDDM_Metrics.MenuY) / (DDMFontHeight + (DDMFontHeight >> 2));
            }
            DMIPtr = &CsDDM_Metrics.DMIPtr[Barsel + 1];
            DMCurrentFunction = DMIPtr->FunctionPtr;

            if (Barsel != OldBarSel) {
                BarYPos = CsDDM_Metrics.MenuY + Barsel * (DDMFontHeight + (DDMFontHeight >> 2));

                if (OldBarSel != -1) {
                    RestoreScreenSection(4);
                }

                PreserveScreenSection(4, CsDDM_Metrics.MenuX + 2, BarYPos, CsDDM_Metrics.MenuW - 4, DDMFontHeight);

                if (DMIPtr->Status & DDMI_ACTIVE) {
                    DoColour(2, 0x7C1E05);
                } else {
                    DoColour(2, 0x4C4C4C);
                }
                DoFill(CsDDM_Metrics.MenuX + 2, BarYPos, CsDDM_Metrics.MenuW - 4, DDMFontHeight);
                DDMCursorY = BarYPos + DDM_TopOffset - CsDDM_Metrics.MenuY;
                DrawDDMElement(DMIPtr, 0, &CsDDM_Metrics);

                OldBarSel = Barsel;
            }
        } else {
            DMCurrentFunction = NULL;
        }
        if (MouseX < CsDDM_Metrics.MenuX || MouseX > CsDDM_Metrics.MenuX + CsDDM_Metrics.MenuW ||
                MouseY < CsDDM_Metrics.MenuY || MouseY > CsDDM_Metrics.MenuY + CsDDM_Metrics.MenuH ||
                LeapBetweenDDMenusFlag == 6) {
            if (CsDDM_CurrentMenu) {
                LeapBetweenDDMenusFlag = 0;
                ReplaceCursorAt(OrigJumpAroundMouseX, OrigJumpAroundMouseY);
                EraseCsDDM();
                CsDDM_CurrentMenu = NULL;
            }
        }
    }

    if (DMCurrentFunction && (INP_COMMAND & (EXINP_CMD1 | EXINP_CMD2)) && !MouseIsHeld) {
        if (!CsDDM_CurrentMenu) {
            EraseDDM();
            DDM_MenuIsActive = 0;
            DDMRemoveBar();
            DDMMenuBarisDone = 0;
        } else {
            EraseCsDDM();
        }

        DMH.MenuID = MenuID + 1;
        DMH.ItemID = Barsel;
        DMH.DMIPtr = DMIPtr;
        DMH.VoidPtr = MenuID < 0x4000 ? DDMCurrentMenu : CsDDM_CurrentMenu;
        result = DMCurrentFunction(&DMH);
        MouseIsHeld = 1;
        HeldTimer = 10;

        switch (result) {
        case MENU_DDM_STAY:
            if (!CsDDM_CurrentMenu) {
                DDMMenuBarisDone = 1;
                DDMDrawBar();

                DrawDDM(DDM_MenuIsActive - 1);
            } else {
                DrawCsDDM(&CsDDM_Metrics);
            }
            result = MENU_NOEXIT;
            break;
        case MENU_NOEXIT:
        case MENU_DDM_CLOSE:
            if (CsDDM_CurrentMenu) {
                DDM_MenuIsActive = 0;
                CsDDM_CurrentMenu = NULL;
                ReplaceCursorAt(OrigJumpAroundMouseX, OrigJumpAroundMouseY);
            } else {
                DDM_MenuIsActive = 0;
            }
            result = MENU_NOEXIT;

            break;
        case MENU_REDRAW:
        case MENU_DDM_REDRAW:
            if (CsDDM_CurrentMenu) {
                DDM_MenuIsActive = 0;
                CsDDM_CurrentMenu = NULL;
                ReplaceCursorAt(OrigJumpAroundMouseX, OrigJumpAroundMouseY);
            } else {
                DDM_MenuIsActive = 0;
            }
            result = MENU_REDRAW;
            break;
        case MENU_EXIT:
            if (CsDDM_CurrentMenu) {
                DDM_MenuIsActive = 0;
                CsDDM_CurrentMenu = NULL;
                ReplaceCursorAt(OrigJumpAroundMouseX, OrigJumpAroundMouseY);
            } else {
                DDM_MenuIsActive = 0;
            }
            result = MENU_EXIT;

            break;
        default:
            ExitPrintf("Error: unknown return value %d from menu function\n", result);
            break;
        }
    }
    return result;
}

/*
================
DrawDDM

Draws an open drop-down menu, and keeps what was there for EraseDDM()
================
*/
static unsigned short DrawDDM(short MenuID)
{
    DROP_MENU_ITEM *DMIPtr;
    int i;
    int EveryThingsOK;

    EveryThingsOK = 1;

    if (MenuID < 0) {
        return EXME_INVALID;
    }
    EraseHT();
    DoColour(4, 0);

    PreserveScreenSection(2, MenuMetrics[MenuID].MenuX, MenuMetrics[MenuID].MenuY + 24,
            MenuMetrics[MenuID].MenuW, MenuMetrics[MenuID].MenuH);

    DoColour(2, 0x1C0730);

    DoButton(MenuMetrics[MenuID].MenuX, MenuMetrics[MenuID].MenuY + 24, MenuMetrics[MenuID].MenuW, MenuMetrics[MenuID].MenuH);

    DMIPtr = MenuMetrics[MenuID].DMIPtr;

    DDM_TopOffset = DDMCursorY = MenuMetrics[MenuID].MenuH / 2 -
            ((DDMFontHeight + (DDMFontHeight >> 2)) * MenuMetrics[MenuID].NoOfItems) / 2 + 1;

    if (MenuMetrics[MenuID].Font != -1) {
        DoFont(MenuMetrics[MenuID].Font);
    }
    if (MenuMetrics[MenuID].FontColour != -1) {
        DoColour(1, MenuMetrics[MenuID].FontColour);
    }
    DMIPtr++;
    do {
        switch (DMIPtr->Type) {
        case DDMI_HEADER_IMM:
        case DDMI_HEADER_CPTR:
        case DDMI_HEADER_PTRCPTR:
        case DDMI_HEADER_LPTR:
        case DDMI_END:
            EveryThingsOK = 0;
            break;
        default:
            DrawDDMElement(DMIPtr, MenuID, NULL);
            DMIPtr++;
            break;
        }
    } while (EveryThingsOK);

    if (NumSubMenus) {
        for (i = 0; i < NumSubMenus; i++) {
            DrawCsDDM(&SubMenuMetrics[i]);
        }
    }
    return 0;
}

/*
================
EraseDDM

Takes away an open drop-down menu and puts back what was under it
================
*/
static void EraseDDM(void)
{
    ResetScreenSection(4);
    OldBarSel = -1;
    RestoreScreenSection(2);
}

/*
================
DrawHT

Shows a help text in a box next to the pointer, broken into lines, and keeps what was there for EraseHT()
================
*/
static void DrawHT(short HSNum, char *TxtAddr)
{
    char *TempStr;
    short x;
    short y;
    short w;
    short h;
    short tw;
    short cy;
    short border;
    char *LinePtrs[17];
    int NumLines;
    int i;

    RetCharSize(' ', NULL, &cy);
    border = cy / 2;

    AllocateMemory((void **) &TempStr, strlen(TxtAddr) + 2, MEMORY_MANUAL_NO_MOVE);
    strcpy(TempStr, TxtAddr);
    TempStr[strlen(TempStr) + 1] = '\0';

    NumLines = SplitTextForLayout(TempStr, LinePtrs, 320);
    h = border + cy * NumLines;
    w = 0;
    for (i = 0; i < NumLines; i++) {
        RetTextAddrSize(LinePtrs[i], &tw, NULL);
        if (tw > w) {
            w = tw;
        }
    }
    w += border;
    x = MouseX;

    y = MouseY + 36;
    if (y + h >= 480) {
        y = MouseY - 4 - h;
    }
    if (x > 608 - w) {
        x = 608 - w;
    }
    if (x < 32) {
        x = 32;
    }
    if (y > 480 - h) {
        y = 480 - h;
    }
    if (y < 0) {
        y = 0;
    }
    PreserveScreenSection(1, x, y, w, h);

    DoColour(2, 0x1C0730);

    DoColour(4, 0);
    DoButton(x, y, w, h);

    DoColour(1, FCOL_Highlight);

    for (i = 0; i < NumLines; i++) {
        DoTextAddr(x + border / 2, y + border / 2 + cy * i, LinePtrs[i], ALIGN_TOPLEFT);
    }
    FreeMemory((void **) &TempStr);
    HS_OldHSNum = HSNum;
}

/*
================
EraseHT

Takes away the help text box and puts back what was under it
================
*/
static void EraseHT(void)
{
    if (HS_OldHSNum >= 0) {
        RestoreScreenSection(1);
        HS_OldHSNum = -1;
    }
}

/*
================
DrawCsDDM

Draws a pop-up menu, and keeps what was there for EraseCsDDM()
================
*/
static unsigned short DrawCsDDM(tsMenuMetrics *CsDDMMetrics)
{
    DROP_MENU_ITEM *DMIPtr;
    short EveryThingsOK;

    EveryThingsOK = 1;

    EraseHT();
    DoColour(4, 0);

    DoColour(2, 0x1C0730);

    PreserveScreenSection(2, CsDDMMetrics->MenuX, CsDDMMetrics->MenuY, CsDDMMetrics->MenuW, CsDDMMetrics->MenuH);

    DoButton(CsDDMMetrics->MenuX, CsDDMMetrics->MenuY, CsDDMMetrics->MenuW, CsDDMMetrics->MenuH);

    DMIPtr = CsDDMMetrics->DMIPtr;

    DDM_TopOffset = DDMCursorY = CsDDMMetrics->MenuH / 2 -
            ((DDMFontHeight + (DDMFontHeight >> 2)) * CsDDMMetrics->NoOfItems) / 2 + 1;
    if (CsDDMMetrics->Font != -1) {
        DoFont(CsDDMMetrics->Font);
    }
    if (CsDDMMetrics->FontColour != -1) {
        DoColour(1, CsDDMMetrics->Font);    // BUG: passes Font instead of FontColour
    }
    DMIPtr++;

    do {
        switch (DMIPtr->Type) {
        case DDMI_HEADER_IMM:
        case DDMI_HEADER_CPTR:
        case DDMI_HEADER_PTRCPTR:
        case DDMI_HEADER_LPTR:
        case DDMI_END:
            EveryThingsOK = 0;
            break;
        default:
            DrawDDMElement(DMIPtr, 0, CsDDMMetrics);
            DMIPtr++;
            break;
        }
    } while (EveryThingsOK);

    return 0;
}

/*
================
EraseCsDDM

Takes away an open pop-up menu and puts back what was under it
================
*/
static void EraseCsDDM(void)
{
    ResetScreenSection(4);
    OldBarSel = -1;
    RestoreScreenSection(2);
}

/*
================
DrawDDMElement

Draws one line of a menu at DDMCursorY and moves that on to the next. CsDDMMet is a pop-up menu, or NULL for the drop-down menu MenuID.
================
*/
static unsigned short DrawDDMElement(DROP_MENU_ITEM *DDMItemPtr, short MenuID, tsMenuMetrics *CsDDMMet)
{
    short w;
    short h;
    short tx;
    short ty;
    char *textstr;

    textstr = NULL;

    if (MenuID != 0 || !CsDDMMet) {
        if (!DDMCurrentMenu) {
            return EXME_NOTAVAILABLE;
        }
    }

    switch (DDMItemPtr->Type) {
    case DDMI_BLANK:
        DDMCursorY += DDMFontHeight + (DDMFontHeight >> 2);
        break;
    case DDMI_DIVIDER:
        DoColour(2, 0x269999);
        if (MenuID == 0 && CsDDMMet) {
            DoFill(CsDDMMet->MenuX + 3, CsDDMMet->MenuY + DDMCursorY + (DDMFontHeight + (DDMFontHeight >> 2)) / 3,
                    CsDDMMet->MenuW - 6, 3);
        } else {
            DoFill(MenuMetrics[MenuID].MenuX + 3, MenuMetrics[MenuID].MenuY + DDMCursorY + (DDMFontHeight + (DDMFontHeight >> 2)) / 3,
                    MenuMetrics[MenuID].MenuW - 6, 3);
        }
        DDMCursorY += DDMFontHeight + (DDMFontHeight >> 2);

        break;
    case DDMI_ITEM_IMM:
        textstr = GetTextAddr((int) DDMItemPtr->TextString);
        /* fall through */
    case DDMI_ITEM_CPTR:
        if (!textstr) {
            textstr = DDMItemPtr->TextString;
        }
        /* fall through */
    case DDMI_ITEM_PTRCPTR:
        if (!textstr) {
            textstr = *(char **) DDMItemPtr->TextString;
        }
        /* fall through */
    case DDMI_ITEM_LPTR:
        if (!textstr) {
            textstr = GetTextAddr(*(short *) DDMItemPtr->TextString);
        }
        if (MenuID == 0 && CsDDMMet) {
            if (!(DDMItemPtr->Status & DDMI_ACTIVE)) {
                DoColour(1, FCOL_spare1);
            } else {
                DoColour(1, CsDDMMet->FontColour);
            }
            if (textstr) {
                DoTextAddr(DDMFontHeight - 2 + CsDDMMet->MenuX, CsDDMMet->MenuY + DDMCursorY + DDM_TopOffset, textstr, ALIGN_TOPLEFT);

                if (DDMItemPtr->Status & DDMI_TICKED) {
                    RetTextAddrSize(textstr, &w, &h);

                    tx = CsDDMMet->MenuX + 1;
                    ty = CsDDMMet->MenuY + DDMCursorY + DDM_TopOffset - 1;

                    DoColour(2, 0xCCCCCC);
                    DoLine(tx + 3, ty + 6, 1, 4);
                    DoLine(tx + 4, ty + 6, 1, 4);
                    DoLine(tx + 5, ty + 10, 4, -9);
                    DoLine(tx + 6, ty + 10, 4, -9);
                }
            }
        } else {
            if (!(DDMItemPtr->Status & DDMI_ACTIVE)) {
                DoColour(1, FCOL_spare1);
            } else {
                DoColour(1, MenuMetrics[MenuID].FontColour);
            }
            if (textstr) {
                DoTextAddr(DDMFontHeight - 2 + MenuMetrics[MenuID].MenuX, MenuMetrics[MenuID].MenuY + DDMCursorY + 24,
                        textstr, ALIGN_TOPLEFT);

                if (DDMItemPtr->Status & DDMI_TICKED) {
                    RetTextAddrSize(textstr, &w, &h);

                    tx = MenuMetrics[MenuID].MenuX + 1;
                    ty = DDM_TopOffset - 1 + MenuMetrics[MenuID].MenuY + 24 + DDMCursorY;

                    DoColour(2, 0xCCCCCC);
                    DoLine(tx + 3, ty + 6, 1, 4);
                    DoLine(tx + 4, ty + 6, 1, 4);
                    DoLine(tx + 5, ty + 10, 4, -9);
                    DoLine(tx + 6, ty + 10, 4, -9);
                }
            }
        }
        DDMCursorY += DDMFontHeight + (DDMFontHeight >> 2);
        break;
    case DDMI_SUBMENU:
    case DDMI_HEADER_IMM:
    case DDMI_HEADER_CPTR:
    case DDMI_HEADER_PTRCPTR:
    case DDMI_HEADER_LPTR:
    case DDMI_SETFONT:
        break;
    default:
        return EXME_UNSUPPORTED;
    }
    return 0;
}

/*
================
DoExInput

Asks the mouse pointer and the buttons for this picture, and turns them into a command
================
*/
static void DoExInput(void)
{
    short MouseMove;

    OldButtons = RealMouseButtons;
    OldMouseX = MouseX;
    OldMouseY = MouseY;
    DoMouse(&MouseX, &MouseY, &RealMouseButtons);

    if (OldMouseX != MouseX || OldMouseY != MouseY) {
        MouseMove = 1;
    } else {
        MouseMove = 0;
    }
    if (MouseMove && EXINP_Valid) {
        EXINP_Valid = 0;
        return;
    }

    Inp_Dir = 0;
    Inp_Cmd = 0;

    if (EXINP_Valid) {
        INP_COMMAND = 0;
    } else {
        INP_COMMAND = RealMouseButtons;
    }
}

/*
================
ProcessExInput

Moves the chosen line of a drop-down menu, or the chosen item of the menu, by the direction in Inp_Dir
================
*/
static short ProcessExInput(void)
{
    HOTSPOT_ITEM *Hit;

    Hit = &HotspotList[EXINP_CurSel];
    if (INP_COMMAND == EXINP_DDMACS || DDM_MenuIsActive || CsDDM_CurrentMenu) {
        switch (INP_COMMAND) {
        case EXINP_DDMACS:
            DDM_MenuIsActive = EXINP_SelMenu = 1;
            EXINP_SelItem = 0;
            break;
        case EXINP_CANCEL:
            DDM_MenuIsActive = EXINP_SelMenu = 0;
            break;
        }
        if (EXINP_SelMenu) {
            switch (Inp_Dir) {
            case 1:
                if (EXINP_SelItem > 0) {
                    EXINP_SelItem--;
                }
                break;
            case 3:
                if (EXINP_SelItem < MenuMetrics[EXINP_SelMenu - 1].NoOfItems - 1) {
                    EXINP_SelItem++;
                }
                break;
            case 4:
                if (EXINP_SelMenu > 1) {
                    EXINP_SelMenu--;
                    EXINP_SelItem = 0;
                }
                break;
            case 2:
                if (EXINP_SelMenu < NoOfMenus) {
                    EXINP_SelMenu++;
                    EXINP_SelItem = 0;
                }
                break;
            }
        }
    } else {
        switch (Inp_Dir) {
        case 1:
            if (Hit->HS_EXINP_DIR.Up) {
                EXINP_CurSel = Hit->HS_EXINP_DIR.Up;
            } else if (EXINP_CurSel > 0) {
                EXINP_CurSel--;
            }
            break;
        case 3:
            if (Hit->HS_EXINP_DIR.Down) {
                EXINP_CurSel = Hit->HS_EXINP_DIR.Down;
            } else if (EXINP_CurSel < NumHotspots - 1) {
                EXINP_CurSel++;
            }
            break;
        case 4:
            if (Hit->HS_EXINP_DIR.Left) {
                EXINP_CurSel = Hit->HS_EXINP_DIR.Left;
            } else if (EXINP_CurSel > 0) {
                EXINP_CurSel--;
            }
            break;
        case 2:
            if (Hit->HS_EXINP_DIR.Right) {
                EXINP_CurSel = Hit->HS_EXINP_DIR.Right;
            } else if (EXINP_CurSel < NumHotspots - 1) {
                EXINP_CurSel++;
            }
            break;
        }
        if (EXINP_CurSel < 0) {
            EXINP_CurSel = 0;
        }
        if (EXINP_CurSel > NumHotspots) {
            EXINP_CurSel = NumHotspots;
        }
    }
    if (NumHotspots && EXINP_Valid && !DDM_MenuIsActive) {
        // guess: something was done here with EXINP_OldSel, that much is proven. What it was isn't: the condition and the
        // assignment only stand for it
        if (EXINP_OldSel != -1) {
            Hit = &HotspotList[EXINP_OldSel];
        }
        EXINP_OldSel = EXINP_CurSel;
    }
    return 0;
}

/*
================
MoveCTDir

Moves a point by Xinc or Yinc, in one of the directions EXMCT_UP to EXMCT_RIGHT
================
*/
short MoveCTDir(short Direction, short *XPos, short *YPos, short Xinc, short Yinc)
{
    switch (Direction) {
    case EXMCT_UP:
        *YPos -= Yinc;
        break;
    case EXMCT_DOWN:
        *YPos += Yinc;
        break;
    case EXMCT_LEFT:
        *XPos -= Xinc;
        break;
    case EXMCT_RIGHT:
        *XPos += Xinc;
        break;
    default:
        ExitPrintf("Uh Oh!  Which way do I go { MoveCTDir() }");
        break;
    }
    return 0;
}

/*
================
EXM_DoAButton

Draws a button with a text in its middle. String may be NULL.
================
*/
unsigned short EXM_DoAButton(char *String, short X, short Y, short W, short H)
{
    DoButton(X, Y, W, H);
    if (String) {
        DoTextAddr(X + W / 2, Y + H / 2, String, ALIGN_CENTRE);
    }
    return 0;
}

/*
================
EXM_GetMenuItem

The Status of a line of a drop-down menu, DDMI_ACTIVE and DDMI_TICKED, or 0 if there is no such menu
================
*/
short EXM_GetMenuItem(short MenuID, short ItemID, tsMenuMetrics *OptionalRedirect)
{
    DROP_MENU_ITEM *DMIPtr;

    if (!DDMCurrentMenu) {
        return 0;
    }
    if (MenuID <= 0 || MenuID > NoOfMenus) {
        return 0;
    }
    DMIPtr = &OptionalRedirect->DMIPtr[ItemID];

    return DMIPtr->Status;
}

/*
================
EXM_SetMenuItem

Sets the Status of a line of a drop-down menu, DDMI_ACTIVE and DDMI_TICKED. It can't be set to 0.
================
*/
short EXM_SetMenuItem(short MenuID, short ItemID, short Flags, tsMenuMetrics *OptionalRedirect)
{
    DROP_MENU_ITEM *DMIPtr;

    if (!DDMCurrentMenu) {
        return EXME_INVALID;
    }
    if (MenuID <= 0 || MenuID > NoOfMenus) {
        return EXME_INVALID;
    }
    if (Flags == 0) {
        return EXME_INVALID;
    }
    DMIPtr = &OptionalRedirect->DMIPtr[ItemID];

    DMIPtr->Status = Flags;
    return DMIPtr[ItemID].Status;    // BUG: indexes by ItemID a second time
}

/*
================
DoHelpText

Shows the help text of an item when the pointer has stayed on it for 20 calls. n is its number, from 1 on; 0 or less takes the text away.
================
*/
void DoHelpText(short n)
{
    HOTSPOT_ITEM *HS_Ptr;
    char *HT_NewTxtAddr;

    if (n <= 0) {
        EraseHT();
        return;
    }

    HS_Ptr = &HotspotList[n - 1];

    if (n - 1 == HS_OldHSNum) {
        return;
    }
    EraseHT();

    if (HS_Ptr->HS_Type == HS_FOLLOWS) {
        return;
    }
    if (OldMouseX != MouseX || OldMouseY != MouseY) {
        FHelpTextTimer = 20;
    } else if (FHelpTextTimer) {
        FHelpTextTimer--;
    }
    if (FHelpTextTimer > 0) {
        return;
    }
    switch (HS_Ptr->HS_HelpFlag) {
    case 0:
    default:
        HT_NewTxtAddr = NULL;
        break;
    case 2:
        HT_NewTxtAddr = GetTextAddr((int) HS_Ptr->HS_DataPtr);
        break;
    }

    if (!HT_NewTxtAddr || !strlen(HT_NewTxtAddr)) {
        return;
    }
    DrawHT(n - 1, HT_NewTxtAddr);
}

/*
================
EXM_AddCSMenuToHotspot

Gives an item a pop-up menu
================
*/
unsigned short EXM_AddCSMenuToHotspot(HOTSPOT_ITEM *HSPtr, DROP_MENU_ITEM *DMIPtr)
{
    if (HSPtr) {
        HSPtr->CsMPtr = DMIPtr;
    } else {
        return 0xFFFF;
    }
    return 0;
}

/*
================
EXM_DoPopUpMenu

Opens a pop-up menu at once. X and Y may be -1: it then opens at the pointer.
================
*/
unsigned short EXM_DoPopUpMenu(DROP_MENU_ITEM *DMIPtr, short X, short Y)
{
    CsDDM_CurrentMenu = DMIPtr;

    if (!DMIPtr) {
        return 0xFFFF;
    }
    memset(&CsDDM_Metrics, 0, sizeof(tsMenuMetrics));

    if (X != -1) {
        CsDDM_Metrics.MenuX = X;
    }
    if (Y != -1) {
        CsDDM_Metrics.MenuY = Y;
    }
    DDMGetMetrics(CsDDM_CurrentMenu, &CsDDM_Metrics);

    DrawCsDDM(&CsDDM_Metrics);
    ActOnDDMInternal(0x4000);

    return 0;
}

/*
================
ApplyBounds

How far a text in columns may reach when it runs in one of the directions EXMCT_UP to EXMCT_RIGHT, but not beyond the screen
================
*/
unsigned short ApplyBounds(short Direction, short *BoundingX, short *BoundingY, short XPos, short YPos, short Xinc, short Yinc)
{
    switch (Direction) {
    case EXMCT_UP:
        *BoundingX = XPos + Xinc;
        *BoundingY = YPos - Yinc;
        break;
    case EXMCT_DOWN:
        *BoundingX = XPos + Xinc;
        *BoundingY = YPos + Yinc;
        break;
    case EXMCT_LEFT:
        *BoundingX = XPos - Xinc;
        *BoundingY = YPos + Yinc;
        break;
    case EXMCT_RIGHT:
        *BoundingX = XPos + Xinc;
        *BoundingY = YPos + Yinc;
        break;
    }

    if (*BoundingY < 0) {
        *BoundingY = 0;
    }
    if (*BoundingY > 480) {
        *BoundingY = 480;
    }
    if (*BoundingX < 0) {
        *BoundingX = 0;
    }
    if (*BoundingX > 640) {
        *BoundingX = 640;
    }
    return 0;
}

/*
================
DoColumnTextBoxes

Draws a list of texts one beside or below the other, in the direction that the item says, with boxes around them and as items that can be chosen if it
says so. A row that reaches the edge goes on in the next one. The list begins with its spacing and sizes; there can be up to 50 texts.
================
*/
unsigned short DoColumnTextBoxes(short XPos, short YPos, MENU_ITEM *lmip, short AlignType)
{
    short Direction;
    short Count;
    short w;
    short h;
    short i;
    short Xinc;
    short Yinc;
    short OrigX;
    short OrigY;
    COL_TEXT_DETAILS *Ptr2CTD;
    char *textstr;
    short BoundingX = 640;
    short BoundingY = 480;
    short GlobalSpacingX = 0;
    short GlobalSpacingY = 0;
    short GlobalSizingW = 0;
    short GlobalSizingH = 0;
    struct Temp TempBounds[50];

    Count = 0;

    OrigX = XPos;
    OrigY = YPos;

    DoFont(2);

    Direction = lmip->MI_Attr.MI_EXM_ColumnText.Flags & (EXMCT_UP | EXMCT_DOWN | EXMCT_LEFT | EXMCT_RIGHT);
    Ptr2CTD = lmip->MI_Data;

    ApplyBounds(Direction, &BoundingX, &BoundingY, XPos, YPos, 640, 480);

    do {
        textstr = NULL;
        switch (Ptr2CTD->Type) {
        case EXMCTD_SETGLOBALBOUNDS:
            ApplyBounds(Direction, &BoundingX, &BoundingY, XPos, YPos, (int) Ptr2CTD->String, (int) Ptr2CTD->FunctionPtr);

            break;
        case EXMCTD_SETGLOBALSPACING:
            GlobalSpacingX = (int) Ptr2CTD->String;
            GlobalSpacingY = (int) Ptr2CTD->FunctionPtr;
            break;
        case EXMCTD_SETGLOBALSIZING:
            GlobalSizingW = (int) Ptr2CTD->String;
            GlobalSizingH = (int) Ptr2CTD->FunctionPtr;
            break;
        case EXMCTD_IMM:
            if (Ptr2CTD->String) {
                textstr = GetTextAddr((int) Ptr2CTD->String);
            }
            /* fall through */
        case EXMCTD_CPTR:
            if (Ptr2CTD->String && !textstr) {
                textstr = Ptr2CTD->String;
            }
            /* fall through */
        case EXMCTD_LPTR:
            if (Ptr2CTD->String && !textstr) {
                textstr = GetTextAddr(*(short *) Ptr2CTD->String);
            }
            if (!textstr) {
                w = h = Xinc = Yinc = 4;
            } else {
                RetTextAddrSize(textstr, &w, &h);
                if (GlobalSizingW) {
                    w = GlobalSizingW;
                }
                if (GlobalSizingH) {
                    h = GlobalSizingH;
                }
                if (GlobalSpacingX) {
                    Xinc = GlobalSpacingX;
                } else {
                    Xinc = w + 32;
                }
                if (GlobalSpacingY) {
                    Yinc = GlobalSpacingY;
                } else {
                    Yinc = h + 32;
                }
                if (Direction == EXMCT_RIGHT && XPos + w > BoundingX) {
                    XPos = OrigX;
                    if (YPos + (Yinc + 2) < BoundingY) {
                        MoveCTDir(EXMCT_DOWN, &XPos, &YPos, Xinc, Yinc);
                    } else if (YPos - (Yinc + 2) < OrigY) {
                        YPos = OrigY;
                    } else {
                        MoveCTDir(EXMCT_UP, &XPos, &YPos, Xinc, Yinc);
                    }
                }

                if (Direction == EXMCT_LEFT && XPos < BoundingX) {
                    XPos = OrigX;
                    if (YPos + (Yinc + 2) < BoundingY) {
                        MoveCTDir(EXMCT_DOWN, &XPos, &YPos, Xinc, Yinc);
                    } else if (YPos - (Yinc + 2) < OrigY) {
                        YPos = OrigY;
                    } else {
                        MoveCTDir(EXMCT_UP, &XPos, &YPos, Xinc, Yinc);
                    }
                }
                if (Direction == EXMCT_DOWN && YPos + h > BoundingY) {
                    YPos = OrigY;
                    if (XPos + (Xinc + 2) < BoundingX) {
                        MoveCTDir(EXMCT_RIGHT, &XPos, &YPos, Xinc, Yinc);
                    } else if (XPos - (Xinc + 2) < OrigX) {
                        XPos = OrigX;
                    } else {
                        MoveCTDir(EXMCT_LEFT, &XPos, &YPos, Xinc, Yinc);
                    }
                }
                if (Direction == EXMCT_UP && YPos < BoundingY) {
                    YPos = OrigY;
                    if (XPos + (Xinc + 2) < BoundingX) {
                        MoveCTDir(EXMCT_RIGHT, &XPos, &YPos, Xinc, Yinc);
                    } else if (XPos - (Xinc + 2) < OrigX) {
                        XPos = OrigX;
                    } else {
                        MoveCTDir(EXMCT_LEFT, &XPos, &YPos, Xinc, Yinc);
                    }
                }
            }
            TempBounds[Count].X = XPos;
            TempBounds[Count].Y = YPos;
            TempBounds[Count].w = w;
            TempBounds[Count++].h = h;

            MoveCTDir(Direction, &XPos, &YPos, Xinc, Yinc);
            break;
        default:
            ExitPrintf("DoColumnTextBoxes(): invalid item.");
            break;
        }

        Ptr2CTD++;
    } while (Ptr2CTD->Type != EXMCTD_END && Count < 50);

    if (Count == 50) {
        ExitPrintf("Uh Oh!  Ran out of room at point 1. { DoColumnTextBoxes() }");
    }

    Ptr2CTD = lmip->MI_Data;
    i = 0;
    do {
        textstr = NULL;
        switch (Ptr2CTD->Type) {
        case EXMCTD_IMM:
            if (Ptr2CTD->String) {
                textstr = GetTextAddr((int) Ptr2CTD->String);
            }
            /* fall through */
        case EXMCTD_CPTR:
            if (Ptr2CTD->String && !textstr) {
                textstr = Ptr2CTD->String;
            }
            /* fall through */
        case EXMCTD_LPTR:
            if (Ptr2CTD->String && !textstr) {
                textstr = GetTextAddr(*(short *) Ptr2CTD->String);
            }
            w = TempBounds[i].w;
            h = TempBounds[i].h;
            XPos = TempBounds[i].X;
            YPos = TempBounds[i].Y;

            if (lmip->MI_Attr.MI_EXM_ColumnText.Flags & EXMCT_BOXED) {
                DoColour(2, 0x7F3333);
                DoButton(XPos, YPos, w + h, h * 2);
            }

            if (lmip->MI_Attr.MI_EXM_ColumnText.Flags & EXMCT_HOTSPOT) {
                if (lmip->MI_Attr.MI_EXM_ColumnText.Flags & EXMCT_BOXED) {
                    AddHotspot(XPos, YPos, w + h, h * 2, 0, AlignType, 0, 0, 0, lmip, Ptr2CTD->FunctionPtr, 0, HS_CHOOSE);
                } else {
                    AddHotspot(XPos, YPos, w, h, 0, AlignType, 0, 0, 0, lmip, Ptr2CTD->FunctionPtr, 0, HS_CHOOSE);
                }
            }

            if (textstr) {
                DoColour(1, FCOL_White);
                if (lmip->MI_Attr.MI_EXM_ColumnText.Flags & EXMCT_BOXED) {
                    DoTextAddr(XPos + h / 2, YPos + h / 2, textstr, ALIGN_TOPLEFT);
                } else {
                    DoTextAddr(XPos, YPos, textstr, ALIGN_TOPLEFT);
                }
            }
            i++;
            break;
        }
        Ptr2CTD++;
    } while (Ptr2CTD->Type != EXMCTD_END);

    return 0;
}

/*
================
ForceReturnValue

Makes the menu go on as if the function of an item had this result (MENU_)
================
*/
void ForceReturnValue(short RetVal)
{
    RetValForced = RetVal;
}

/*
================
SetMCNewMenu

Marks whether the current menu is new and needs to be drawn from scratch
================
*/
static void SetMCNewMenu(short Flag)
{
    if (Flag == 1) {
        RedHotSpot = 0;
    }
    MC_NewMenu = Flag;
}

/*
================
SetMCForwardNewMenu

Marks whether the menu change moves forward to a new menu or back from one that closed
================
*/
static void SetMCForwardNewMenu(short Flag)
{
    MC_ForwardNewMenu = Flag;
}

/*
================
IsItNewMenu

Whether the menu is being drawn for the first time, so that everything in it has to be drawn and noted
================
*/
short IsItNewMenu(void)
{
    return MC_NewMenu;
}

/*
================
TestInsertAnimation

Notes an item that moves, if Type is one of those kinds. The result is its place in the list, or -1.
================
*/
short TestInsertAnimation(short Type, short XPos, short YPos, short AlignType, short *sp, short *spp)
{
    switch (Type) {
    case 5:
        return AddAnimateItem(XPos, YPos, AlignType, ANIM_ENDLESS, sp);
    case 6:
        return AddAnimateItem(XPos, YPos, AlignType, ANIM_ENDLESS, spp);
    case 9:
        return AddAnimateItem(XPos, YPos, AlignType, ANIM_ONCE, sp);
    case 10:
        return AddAnimateItem(XPos, YPos, AlignType, ANIM_ONCE, spp);
    case 74:
        return AddAnimateItem(XPos, YPos, AlignType, ANIM_POINTER, sp);
    case 75:
        return AddAnimateItem(XPos, YPos, AlignType, ANIM_POINTER, spp);
    case 37:
        return AddAnimateItem(XPos, YPos, AlignType, ANIM_TOGGLE, sp);
    case 38:
        return AddAnimateItem(XPos, YPos, AlignType, ANIM_TOGGLE, spp);
    case 1:
        return AddAnimateItem(XPos, YPos, AlignType, ANIM_TOGGLE2, sp);
    case 2:
        return AddAnimateItem(XPos, YPos, AlignType, ANIM_TOGGLE2, spp);
    case 7:
        return AddAnimateItem(XPos, YPos, AlignType, ANIM_PATH, sp);
    case 8:
        return AddAnimateItem(XPos, YPos, AlignType, ANIM_PATH, spp);
    default:
        return -1;
    }
}

/*
================
SliderColour

The colour of a scroll bar's slider, another one while it is being moved
================
*/
void SliderColour(struct MI_SCROLLBAR *Ptr)
{
    if (Dragging != 0 && Ptr == DragPtr) {
        DoColour(2, 0x4C4C99);
        return;
    }
    DoColour(2, 0x666666);
}

/*
================
StrCopy

Copies a text without the zero at its end
================
*/
void StrCopy(char *dest, char *source)
{
    while (*source != '\0') {
        *dest++ = *source++;
    }
}

/*
================
RetStrPtrSize

How wide a text is. The number of its characters is added to Cnt, which may be NULL.
================
*/
short RetStrPtrSize(char *Str, short *Cnt)
{
    short Size;

    Size = 0;

    while (*Str != '\0') {
        Size += RetCharSize(*Str++, NULL, NULL);
        if (Cnt) {
            (*Cnt)++;
        }
    }
    return Size;
}

/*
================
SetMenuTableRows

How many lines the tables have that don't say it themselves
================
*/
void SetMenuTableRows(short Number)
{
    MenuTableRows = Number;
}

/*
================
GetHotspotButtons

The buttons that are pressed in the current picture (EXINP_)
================
*/
long GetHotspotButtons(void)
{
    return INP_COMMAND;
}

/*
================
SetAfterDrawingFn

Has a function called once, when the menu has been drawn the next time
================
*/
void SetAfterDrawingFn(void (*Fn)())
{
    AfterDrawingFn = Fn;
}

/*
================
DisableEscapeButton

Does nothing
================
*/
void DisableEscapeButton(void)
{
}

/*
================
EXM_TestForDDM

Whether the current menu has a bar with drop-down menus
================
*/
short EXM_TestForDDM(void)
{
    return DDMCurrentMenu != NULL;
}

static bool SlightFudge = 0;

/*
================
EXM_ReturnMenuType

What is open: 2 a drop-down menu, 1 a pop-up menu, 0 neither
================
*/
short EXM_ReturnMenuType(void)
{
    if (SlightFudge) {
        return 0;
    }
    if (DDM_MenuIsActive) {
        return 2;
    }
    return CsDDM_CurrentMenu != NULL;
}

/*
================
EXM_ForceDDMCSMENUFLAGSOff

From here on EXM_ReturnMenuType() says that neither a drop-down menu nor a pop-up menu is open
================
*/
void EXM_ForceDDMCSMENUFLAGSOff(void)
{
    SlightFudge = 1;
}

/*
================
EXM_ForceDDMCSMENUFLAGSOn

EXM_ReturnMenuType() says again what is open
================
*/
void EXM_ForceDDMCSMENUFLAGSOn(void)
{
    SlightFudge = 0;
}

/*
================
DefaultHotspot

Where the pointer stands when the menu has been drawn the next time
================
*/
void DefaultHotspot(short x, short y)
{
    DefaultHotspotX = x;
    DefaultHotspotY = y;
}

/*
================
Hey_LetsDisableTheJumpAroundHighlightJustForThisMenu

Turns off the lit highlight around the chosen item and shows the pointer for the current menu
================
*/
void Hey_LetsDisableTheJumpAroundHighlightJustForThisMenu(void)
{
    WonkyOctopus = 1;
}

/*
================
DisplayPointerConditionally

Goes back from a pointer that moves freely to one that jumps from item to item
================
*/
void DisplayPointerConditionally(void)
{
    ASmileTwoBangsAndAReligion = 0;

    RemoveCursor(0);

    if (SelectedHotspotNumber < 0 && HighlightJumpAround && !IsSavedScreenSection(0)) {
        ReplaceHighlight(HotspotList[-SelectedHotspotNumber - 1].HS_XPos,
                HotspotList[-SelectedHotspotNumber - 1].HS_YPos,
                HotspotList[-SelectedHotspotNumber - 1].HS_XSize,
                HotspotList[-SelectedHotspotNumber - 1].HS_YSize);
    }
}

/*
================
DisplayPointerUnconditionally

Shows a pointer that moves freely, instead of one that jumps from item to item
================
*/
void DisplayPointerUnconditionally(void)
{
    ASmileTwoBangsAndAReligion = 1;

    if (SelectedHotspotNumber < 0 && HighlightJumpAround) {
        RemoveHighlight();
    }
    if (UseJumpAroundInMenus) {
        ReplaceCursor(0, 0);
    }
}

/*
================
EmployButton

Has a function called when a button of the pad is pressed in the current menu. There is room for six; one more for the same button takes the place of
the first.
================
*/
void EmployButton(short Button, short (*FnPtr)())
{
    short count;

    for (count = 0; count < 6 && EmployedButtons[count].FnPtr && EmployedButtons[count].Button != Button; count++) {
    }
    if (count >= 6) {
        ExitPrintf("Too many employed buttons\n");
    }
    EmployedButtons[count].Button = Button;
    EmployedButtons[count].FnPtr = FnPtr;
}

/*
================
EXM_SetMousePosition

Moves the pointer, and from there to the nearest item if it jumps from item to item
================
*/
void EXM_SetMousePosition(short XPos, short YPos)
{
    ReplaceCursorAt(XPos, YPos);
    SelectedHotspotNumber = 0;

    if (UseJumpAroundInMenus) {
        SetWhereIRealyWantToGo(-1);
    }
}

/*
================
DoHotspotBox

Shows a message with buttons below it and waits until one is chosen. Hotspots is the list of the buttons, with a negative TxtNum behind the last. The
result is the button's number, from 0 on, or how many there are when Timeout has passed (if that isn't 0).
================
*/
short DoHotspotBox(char *Txt, long Timeout, MachineHotspotT *Hotspots)
{
    long StartTime;
    short Done;
    short MouseX;
    short MouseY;
    long MouseButtons;
    short NeedDebounce;
    MachineHotspotT *HotspotPtr;
    short ReturnValue;
    int OldButtonType;
    short GfxX;
    short GfxY;
    short GfxW;
    short GfxH;
    short xoff;
    short posoff;
    short negoff;
    short negi;
    short posi;
    short i;
    short highlitedold = -1;
    short highlitedold2 = -1;
    bool Notbeenherebefore = 1;

    MakeHighlightABox();

    RemoveCursor(0);
    GfxX = 320;
    GfxY = 240;
    RetGraphicSize(I_MessageBlock, &GfxW, &GfxH);
    AlignItem(ALIGN_CENTRE, GfxW, GfxH, &GfxX, &GfxY);
    PreserveScreenSection(5, GfxX, GfxY, GfxW, GfxH);

    DoColour(1, FCOL_White);
    OldButtonType = GetButtonType();
    DoColour(4, 0);
    DoGraphic(GfxX, GfxY, I_MessageBlock, ALIGN_TOPLEFT);

    XDoTextAddr(GfxX + 50, GfxY + 40, Txt, ALIGN_CENTRE, GfxW - 100, (GfxH - 40) / 2);

    StartTime = InterruptCounter;
    ReplaceCursorAt(Hotspots->XPos, Hotspots->YPos);
    Done = 0;
    NeedDebounce = 1;
    HotspotPtr = Hotspots;

    while (HotspotPtr->TxtNum >= 0) {
        HotspotPtr->Reserved1 = HotspotPtr->XPos;
        HotspotPtr->Reserved2 = HotspotPtr->YPos;
        AlignItem(HotspotPtr->Align, HotspotPtr->Width, HotspotPtr->Height,
                &HotspotPtr->Reserved1, &HotspotPtr->Reserved2);
        HotspotPtr++;
    }

    do {
        ReplaceCursor(0, 0);

        M_VSync();
        RemoveCursor(0);
        DoMouse(&MouseX, &MouseY, &MouseButtons);
        HotspotPtr = Hotspots;
        i = 0;
        posi = -1;
        negi = -1;
        negoff = -2000;
        posoff = 2000;
        ReturnValue = 0;
        EXM_ForceDDMCSMENUFLAGSOff();

        while (HotspotPtr->TxtNum >= 0) {
            if (MouseX >= HotspotPtr->Reserved1 && MouseX < HotspotPtr->Reserved1 + HotspotPtr->Width &&
                    MouseY >= HotspotPtr->Reserved2 && MouseY < HotspotPtr->Reserved2 + HotspotPtr->Height) {
                if (MouseButtons) {
                    if (!NeedDebounce) {
                        RestoreScreenSection(5);
                        DoColour(4, OldButtonType);
                        EXM_ForceDDMCSMENUFLAGSOn();
                        return ReturnValue;
                    }
                } else {
                    NeedDebounce = 0;
                }

                DoColour(2, 0x4C197F);
                DoButton(HotspotPtr->Reserved1, HotspotPtr->Reserved2, HotspotPtr->Width, HotspotPtr->Height);

                if (UseJumpAroundInMenus) {
                    HighlightPulsateCounter = (HighlightPulsateCounter + 1) % 28;
                } else {
                    HighlightPulsateCounter = 0;
                }
                DoColour(2, HighlightShades[HighlightPulsateCounter]);
                DoTransFill(HotspotPtr->Reserved1, HotspotPtr->Reserved2, HotspotPtr->Width, HotspotPtr->Height - 2, 25);
                DoText(HotspotPtr->XPos, HotspotPtr->YPos, HotspotPtr->TxtNum, HotspotPtr->Align);
                highlitedold2 = i;
            } else {
                if (highlitedold == i || Notbeenherebefore) {
                    DoColour(2, 0x4C197F);
                    DoButton(HotspotPtr->Reserved1, HotspotPtr->Reserved2, HotspotPtr->Width, HotspotPtr->Height);
                    DoText(HotspotPtr->XPos, HotspotPtr->YPos, HotspotPtr->TxtNum, HotspotPtr->Align);
                }

                xoff = HotspotPtr->Reserved1 - MouseX;

                if (xoff > negoff && xoff < 0) {
                    negoff = xoff;
                    negi = i;
                }

                if (xoff < posoff && xoff > 0) {
                    posoff = xoff;
                    posi = i;
                }
            }

            HotspotPtr++;
            ReturnValue++;
            i++;
        }

        if (TellMeWhereIRealyWantToGo() == 2 && posi != -1) {
            MouseX = Hotspots[posi].Reserved1 + Hotspots[posi].Width / 2;
            MouseY = Hotspots[posi].Reserved2 + Hotspots[posi].Height / 2;
            ReplaceCursorAt(MouseX, MouseY);
        } else if (TellMeWhereIRealyWantToGo() == 1 && negi != -1) {
            MouseX = Hotspots[negi].Reserved1 + Hotspots[negi].Width / 2;
            MouseY = Hotspots[negi].Reserved2 + Hotspots[negi].Height / 2;
            ReplaceCursorAt(MouseX, MouseY);
        }
        ClearWhereIRealyWantToGo();

        if (Timeout) {
            if (InterruptCounter > StartTime + Timeout) {
                Done = 1;
            }
        }
        Notbeenherebefore = 0;
        highlitedold = highlitedold2;
    } while (!Done);

    ReplaceCursor(0, 0);
    RestoreScreenSection(5);
    EXM_ForceDDMCSMENUFLAGSOn();
    DoColour(4, OldButtonType);

    return ReturnValue;
}

/*
================
ComemeHastaQueVenga

Turns the next ball of the loading bar green on every 50th call
================
*/
static void ComemeHastaQueVenga(void)
{
    int a;

    UnaNarajaDelanteDeMiAno++;
    if (UnaNarajaDelanteDeMiAno % 50 == 0) {
        a = UnaNarajaDelanteDeMiAno / 50 - 1;
        if (a < 11) {
            DoGraphic(205 + a * 23, 256, I_LoadingBarGreenBall, ALIGN_CENTRE);
            FinishedDrawing();
        }
    }
}

/*
================
BarraDeCargamiento

Shows the bar that says that something is being loaded, with eleven white balls. ComemeHastaQueVenga() lights them up one by one.
================
*/
void BarraDeCargamiento(void)
{
    int i;

    DoGraphic(320, 256, I_LoadingBarPanel, ALIGN_CENTRE);

    for (i = 0; i < 11; i++) {
        DoGraphic(205 + i * 23, 256, I_LoadingBarWhiteBall, ALIGN_CENTRE);
    }

    FinishedDrawing();

    UnaNarajaDelanteDeMiAno = 0;
    SetPollFunction(ComemeHastaQueVenga);
}

/*
================
ReplaceIconHighlight

Shows the picture of a pointer next to the item that is chosen, one of ten in turn, and keeps what was there for RemoveIconHighlight()
================
*/
void ReplaceIconHighlight(short x, short y, short w, short h)
{
    static short timer = 0;
    static short timerincrease = 1;
    short IconW;
    short IconH;

    if (!UseJumpAroundInMenus) {
        HighlightPulsateCounter = 0;
    }
    if (h % 2 == 1) {
        h++;
    }
    IconSize(I_MousePointer1, &IconW, &IconH);

    y = y + h / 2 - IconH;

    PreserveScreenSection(0, x - 3, y, IconW, IconH * 2);

    if (timerincrease >= 3) {
        timer++;
        timerincrease = 1;
    } else {
        timerincrease++;
    }

    if (timer >= 10) {
        timer = 0;
    }
    DoGraphic(x - 3, y, I_MousePointer1 + timer, ALIGN_TOPLEFT);
}

/*
================
RemoveIconHighlight

Takes away the pointer icon of ReplaceIconHighlight() and puts back what was under it
================
*/
void RemoveIconHighlight(void)
{
    if (IsSavedScreenSection(0)) {
        RestoreScreenSection(0);
    }
}

/*
================
AnimateIconHighlight

Does nothing: ReplaceIconHighlight() already moves the pointer
================
*/
void AnimateIconHighlight(short x, short y, short w, short h)
{
}

/*
================
MakeHighlightAnIcon

Uses the pointer icon instead of a lit rectangle to show the chosen item
================
*/
void MakeHighlightAnIcon(void)
{
    HighlightIsAnIcon = 1;
}

/*
================
MakeHighlightABox

Uses a lit rectangle instead of the pointer icon to show the chosen item
================
*/
void MakeHighlightABox(void)
{
    HighlightIsAnIcon = 0;
}
