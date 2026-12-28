// pmenusys.c -- the menus in the pause of a match: their tables, what can be chosen in them, and the loop that waits for the player

#include "common.h"

#define MAP_DRAW 1             // DisplayPMMap, Flags: draws the items with PMA_DRAW
#define MAP_STATIC 2           // ... with PMA_STATIC
#define MAP_HOTSPOTS 4         // makes the list of what can be chosen
#define ITEM_NOHOTSPOT 1       // the numbers of a PMI_FLAGS
#define ITEM_HIDDEN 2
#define LOOP_EXIT 1            // LoopFlags of PM_MenuLoop
#define LOOP_REDRAW 2
#define DONE_X 590             // a point on the button that ends a menu
#define DONE_Y 456

static short PM_SetMenuLoopFlags(short RetVal);
static void PM_CallDoneHotspot(short *LoopFlags);
static void PMenuSysDoJumpAroundProcessing(void);
static PM_HotspotItemT *CreateHotspot(void);
static void GetPosnForBoxAndAlignment(int16 XPos, int16 YPos, int16 XSize, int16 YSize, PMAlignT Align, int16 *pAlignX, int16 *pAlignY);
static void InitHotspotList(void);
static void UninitHotspotList(void);
static void ClearHotspotList(void);
static PM_HotspotItemT *TestHotspots(short XPos, short YPos);
static short CallHotspot(PM_HotspotItemT *hspot, PM_HotspotInfoT *hsinfo);
static void DisplayPMMap(PM_MenuItemT *Map, uint16 Flags);

static short (*SpecialAnimation)() = NULL;
static PM_MenuInfoT PM_MenuInfo;

/*
================
PM_MenuInit

Starts the menu with the table Map: draws what stays as it is and makes the list of what can be chosen
================
*/
void PM_MenuInit(PM_MenuItemT *Map)
{
    if (PM_MenuInfo.Menu) {
        ExitPrintf("PM_MenuInit(): already initialised");
    }

    memset(&PM_MenuInfo, 0, sizeof(PM_MenuInfo));

    PM_MenuInfo.Menu = Map;
    PM_StartMenu();
    InitHotspotList();

    ClearHotspotList();

    PM_StartStaticItems();
    DisplayPMMap(PM_MenuInfo.Menu, MAP_STATIC | MAP_HOTSPOTS);
    PM_EndStaticItems();

    SpecialAnimation = NULL;
}

/*
================
PM_MenuUninit
================
*/
void PM_MenuUninit(void)
{
    UninitHotspotList();

    PM_EndMenu();

    PM_MenuInfo.Menu = NULL;
}

/*
================
PM_MenuDraw

Draws the part of the menu that changes, and the highlight around the item under the pointer
================
*/
void PM_MenuDraw(void)
{
    if (HighlightJumpAround) {
        PM_RemoveHighlight();
    }
    PM_StartDrawing();
    DisplayPMMap(PM_MenuInfo.Menu, MAP_DRAW);
    PM_EndDrawing();

    if (HighlightJumpAround && PM_MenuInfo.HighlightedHotspot) {
        PM_DrawHighlight(PM_MenuInfo.HighlightedHotspot->XPos, PM_MenuInfo.HighlightedHotspot->YPos,
                PM_MenuInfo.HighlightedHotspot->XSize, PM_MenuInfo.HighlightedHotspot->YSize);
    }
}

/*
================
PM_SetMenuLoopFlags

What an item's function has returned as a flag for the loop: LOOP_EXIT, LOOP_REDRAW, or 0 to go on
================
*/
static short PM_SetMenuLoopFlags(short RetVal)
{
    switch (RetVal) {
    case PMR_REDRAW:
        return LOOP_REDRAW;
    case PMR_EXIT:
        return LOOP_EXIT;
    }
    return 0;
}

/*
================
PM_CallDoneHotspot

Escape was pressed: chooses the item in the lower right corner, where the menus have their "done"
================
*/
static void PM_CallDoneHotspot(short *LoopFlags)
{
    PM_HotspotItemT *item;
    int i;
    PM_HotspotInfoT hsinfo;
    short Ret;    // our name

    for (i = 0; i < PM_MenuInfo.NumHotspots; i++) {
        item = &PM_MenuInfo.Hotspots[i];

        if (item->XPos <= DONE_X && item->YPos <= DONE_Y && item->XPos + item->XSize >= DONE_X && item->YPos + item->YSize >= DONE_Y) {
            memset(&hsinfo, 0, sizeof(hsinfo));
            hsinfo.Status = PMHS_RELEASE;

            Ret = CallHotspot(item, &hsinfo);
            *LoopFlags |= PM_SetMenuLoopFlags(Ret);
            break;
        }
    }
}

/*
================
PMenuSysDoJumpAroundProcessing

Moves the pointer from the item that it is on to the next one in the direction that was asked for. An item straight in that direction comes first,
then one that lies less than 45 degrees to the side, then any other on that side; of each kind the nearest.
================
*/
static void PMenuSysDoJumpAroundProcessing(void)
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
    short MouseX;
    short MouseY;
    PM_HotspotInfoT hsinfo;
    short Ret;    // our name

    bestfitdis = 0xFFFFFFF;
    bestfitdis2 = 0xFFFFFFF;
    bestfitdis3 = 0xFFFFFFF;
    bestfit = -1;
    bestfit2 = -1;
    bestfit3 = -1;
    i = 0;

    if (TellMeWhereIRealyWantToGo() > 0) {
        PM_GetPointerPosition(&MouseX, &MouseY);
        fromx = MouseX;
        fromy = MouseY;

        if (PM_MenuInfo.HighlightedHotspot) {
            fromx = PM_MenuInfo.HighlightedHotspot->XPos;
            fromy = PM_MenuInfo.HighlightedHotspot->YPos;
        }

        while (i < PM_MenuInfo.NumHotspots) {
            memset(&hsinfo, 0, sizeof(hsinfo));
            hsinfo.Status = PMHS_ASK;
            Ret = CallHotspot(&PM_MenuInfo.Hotspots[i], &hsinfo);

            if (Ret != PMR_NOHOTSPOT && PM_MenuInfo.Hotspots[i].XSize && PM_MenuInfo.Hotspots[i].YSize) {
                xoff = PM_MenuInfo.Hotspots[i].XPos - fromx;
                yoff = PM_MenuInfo.Hotspots[i].YPos - fromy;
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
                }
            }

            i++;
        }

        if (bestfit3 != -1) {
            PM_SetPointerPosition(PM_MenuInfo.Hotspots[bestfit3].XPos + PM_MenuInfo.Hotspots[bestfit3].XSize / 2,
                    PM_MenuInfo.Hotspots[bestfit3].YPos + PM_MenuInfo.Hotspots[bestfit3].YSize / 2);
        } else if (bestfit != -1) {
            PM_SetPointerPosition(PM_MenuInfo.Hotspots[bestfit].XPos + PM_MenuInfo.Hotspots[bestfit].XSize / 2,
                    PM_MenuInfo.Hotspots[bestfit].YPos + PM_MenuInfo.Hotspots[bestfit].YSize / 2);
        } else if (bestfit2 != -1) {
            PM_SetPointerPosition(PM_MenuInfo.Hotspots[bestfit2].XPos + PM_MenuInfo.Hotspots[bestfit2].XSize / 2,
                    PM_MenuInfo.Hotspots[bestfit2].YPos + PM_MenuInfo.Hotspots[bestfit2].YSize / 2);
        }

        ClearWhereIRealyWantToGo();
    }
}

/*
================
PM_MenuLoop

Lets the player use the menu until one of its functions ends it. 1 if the menu is to be left; 0 if it is to be built anew, also when the controller
was pulled out.
================
*/
int PM_MenuLoop(void)
{
    short MouseX, MouseY;
    long Buttons;
    short Ret;
    PM_HotspotInfoT hsinfo;
    short LoopFlags;

    LoopFlags = 0;
    do {
        if (PM_ControllerWent()) {
            LoopFlags = LOOP_REDRAW;
            continue;
        }

        if (PM_MenuInfo.HighlightedHotspot) {
            if (UseJumpAroundInMenus) {
                PM_AnimateHighlight();
            }
        }
        if (SpecialAnimation) {
            if (SpecialAnimation() == PMR_REDRAW) {
                LoopFlags = LOOP_REDRAW;
            }
        }

        PM_Sync();
        PM_GetPointerPosition(&MouseX, &MouseY);
        Buttons = PM_GetButtons();
        memset(&hsinfo, 0, sizeof(hsinfo));

        PM_MenuInfo.HighlightedHotspot = TestHotspots(MouseX, MouseY);
        if (UseJumpAroundInMenus) {
            PMenuSysDoJumpAroundProcessing();
        }

        if (PM_MenuInfo.HighlightedHotspot != PM_MenuInfo.LastHotspot) {
            hsinfo.Status = PMHS_LEAVE;
            if (HighlightJumpAround) {
                PM_RemoveHighlight();
            }
            Ret = CallHotspot(PM_MenuInfo.LastHotspot, &hsinfo);
            LoopFlags |= PM_SetMenuLoopFlags(Ret);

            PM_MenuInfo.LastHotspot = NULL;
            hsinfo.Status = PMHS_ENTER;
            Ret = CallHotspot(PM_MenuInfo.HighlightedHotspot, &hsinfo);
            if (PM_MenuInfo.HighlightedHotspot) {
                if (HighlightJumpAround) {
                    PM_DrawHighlight(PM_MenuInfo.HighlightedHotspot->XPos, PM_MenuInfo.HighlightedHotspot->YPos,
                            PM_MenuInfo.HighlightedHotspot->XSize, PM_MenuInfo.HighlightedHotspot->YSize);
                }
            }
            LoopFlags |= PM_SetMenuLoopFlags(Ret);
            PM_MenuInfo.LastHotspot = PM_MenuInfo.HighlightedHotspot;
        }

        if (Buttons != PM_MenuInfo.LastButtons) {
            if (PM_MenuInfo.LastButtons) {
                hsinfo.Status = PMHS_RELEASE;
                Ret = CallHotspot(PM_MenuInfo.HighlightedHotspot, &hsinfo);
                LoopFlags |= PM_SetMenuLoopFlags(Ret);
                PM_MenuInfo.LastButtons = 0;
            }
            if (Buttons) {
                hsinfo.Status = PMHS_PRESS;
                Ret = CallHotspot(PM_MenuInfo.HighlightedHotspot, &hsinfo);
                LoopFlags |= PM_SetMenuLoopFlags(Ret);
                PM_MenuInfo.LastButtons = Buttons;
            }
        }

        if (PM_TestEsc()) {
            PM_CallDoneHotspot(&LoopFlags);
        }
    } while (!(LoopFlags & (LOOP_EXIT | LOOP_REDRAW)));

    if (LoopFlags & LOOP_EXIT) {
        return 1;
    } else if (LoopFlags & LOOP_REDRAW) {
        return 0;
    }

    ExitPrintf("PM_MenuLoop(): unknown breakout optionm hit");
    return -1;
}

/*
================
InitHotspotList
================
*/
static void InitHotspotList(void)
{
    PM_MenuInfo.NumHotspots = 0;
    AllocateMemory((void **) &PM_MenuInfo.Hotspots, 0, MEMORY_MANUAL_NO_MOVE);
}

/*
================
UninitHotspotList
================
*/
static void UninitHotspotList(void)
{
    FreeMemory((void **) &PM_MenuInfo.Hotspots);
}

/*
================
ClearHotspotList
================
*/
static void ClearHotspotList(void)
{
    PM_MenuInfo.NumHotspots = 0;
    ResizeMemory((void **) &PM_MenuInfo.Hotspots, 0);
}

/*
================
CreateHotspot

Adds an empty entry to the list of what can be chosen
================
*/
static PM_HotspotItemT *CreateHotspot(void)
{
    PM_HotspotItemT *newitem;

    PM_MenuInfo.NumHotspots++;
    ResizeMemory((void **) &PM_MenuInfo.Hotspots, PM_MenuInfo.NumHotspots * sizeof(PM_HotspotItemT));

    newitem = &PM_MenuInfo.Hotspots[PM_MenuInfo.NumHotspots - 1];
    memset(newitem, 0, sizeof(*newitem));
    return newitem;
}

/*
================
TestHotspots

What can be chosen at this place; NULL if there is nothing
================
*/
static PM_HotspotItemT *TestHotspots(short XPos, short YPos)
{
    PM_HotspotItemT *item;
    int i;
    PM_HotspotInfoT hsinfo;
    short Ret;    // our name

    for (i = 0; i < PM_MenuInfo.NumHotspots; i++) {
        item = &PM_MenuInfo.Hotspots[i];

        if (XPos >= item->XPos && YPos >= item->YPos && XPos < item->XPos + item->XSize && YPos < item->YPos + item->YSize) {
            memset(&hsinfo, 0, sizeof(hsinfo));
            hsinfo.Status = PMHS_ASK;
            Ret = CallHotspot(&PM_MenuInfo.Hotspots[i], &hsinfo);

            if (Ret != PMR_NOHOTSPOT && PM_MenuInfo.Hotspots[i].XSize && PM_MenuInfo.Hotspots[i].YSize) {
                return item;
            }
        }
    }
    return NULL;
}

/*
================
CallHotspot

Calls the function of an item for the reason that stands in hsinfo->Status, and tells it where the item and the pointer are
================
*/
static short CallHotspot(PM_HotspotItemT *hspot, PM_HotspotInfoT *hsinfo)
{
    short MouseX, MouseY;

    if (!hspot) {
        return PMR_NOHOTSPOT;
    }

    PM_GetPointerPosition(&MouseX, &MouseY);

    hsinfo->ID = hspot->Id;
    hsinfo->HSXPos = hspot->XPos;
    hsinfo->HSYPos = hspot->YPos;
    hsinfo->OffsMouseX = MouseX - hspot->XPos;
    hsinfo->OffsMouseY = MouseY - hspot->YPos;

    return hspot->HSFunc(hsinfo);
}

/*
================
GetPosnForBoxAndAlignment

The point of a rectangle to which a text or picture with this alignment belongs
================
*/
static void GetPosnForBoxAndAlignment(int16 XPos, int16 YPos, int16 XSize, int16 YSize, PMAlignT Align, int16 *pAlignX, int16 *pAlignY)
{
    switch (Align & 0xF) {
    case PM_CENTRE:
        XPos += XSize / 2;
        break;
    case PM_RIGHT:
        XPos += XSize;
        break;
    }

    switch (Align & 0xF0) {
    case PM_MIDDLE:
        YPos += YSize / 2;
        break;
    case PM_BOTTOM:
        YPos += YSize;
        break;
    }

    *pAlignX = XPos;
    *pAlignY = YPos;
}

/*
================
DisplayPMMap

Draws the items of a menu's table, the static ones or those that change, and with MAP_HOTSPOTS notes what can be chosen
================
*/
static void DisplayPMMap(PM_MenuItemT *Map, uint16 Flags)
{
    char *DataText;
    int DataVal;
    void (*DataFunc)();
    int16 dispx, dispy;
    PMAlignT align;
    PM_HotspotItemT *hspot;
    int16 HSpotID;
    uint16 ItemFlags;
    uint16 ActionFlags;

    ActionFlags = 0;
    if (Flags & MAP_DRAW) {
        ActionFlags |= PMA_DRAW;
    }
    if (Flags & MAP_STATIC) {
        ActionFlags |= PMA_STATIC;
    }

    HSpotID = -1;
    ItemFlags = 0;

    for (; Map->ItemType != PMI_END; Map++) {
        if (Map->ActionFlags & ActionFlags) {
            DataText = NULL;
            DataVal = -1;
            align = PM_MenuInfo.CurrentAlign;

            switch (Map->DataType) {
            case PMD_NONE:
                break;
            case PMD_IMM:
                DataVal = (short) (int) Map->Data;
                break;
            case PMD_SPTR:
                DataVal = *(short *) Map->Data;
                break;
            case PMD_TEXT_IMM:
                DataVal = (short) (int) Map->Data;
                DataText = GetTextAddr(DataVal);
                break;
            case PMD_TEXT_SPTR:
                DataVal = *(short *) Map->Data;
                DataText = GetTextAddr(DataVal);
                break;
            case PMD_TEXT_CPTR:
                DataText = Map->Data;
                break;
            case PMD_TEXT_PTR_CPTR:
                DataText = *(char **) Map->Data;
                break;
            case PMD_FUNCTION:
                DataFunc = Map->Data;
                break;
            default:
                ExitPrintf("DisplayPMMap(): unknown data type");
                break;
            }

            GetPosnForBoxAndAlignment(Map->XPos, Map->YPos, Map->XSize, Map->YSize, align, &dispx, &dispy);

            if ((Flags & MAP_DRAW) && PM_MenuInfo.ButtonStyle != PM_BTN_NONE) {
                if (!(ItemFlags & ITEM_HIDDEN)) {
                    if (Map->XSize >= 8 && Map->YSize >= 8) {
                        PM_DrawButton(Map->XPos, Map->YPos, Map->XSize, Map->YSize, PM_MenuInfo.ButtonStyle);
                    }
                }
            }

            switch (Map->ItemType) {
            case PMI_TEXT:
                if (ItemFlags & ITEM_HIDDEN) {
                    break;
                }
                PM_DrawTextAddr(dispx, dispy, align, DataText);
                break;
            case PMI_NUMBER:
                if (ItemFlags & ITEM_HIDDEN) {
                    break;
                }
                if (DataVal == -32768) {
                    break;
                }
                PM_DrawNumber(dispx, dispy, align, DataVal);
                break;
            case PMI_GRAPHIC:
                if (ItemFlags & ITEM_HIDDEN) {
                    break;
                }
                PM_DrawGraphic(dispx, dispy, align, DataVal);
                break;
            case PMI_TITLE:
                if (ItemFlags & ITEM_HIDDEN) {
                    break;
                }
                PM_SetStaticTitle(DataText);
                break;
            case PMI_BACKGROUND:
                if (ItemFlags & ITEM_HIDDEN) {
                    break;
                }
                PM_SetStaticBackground(DataVal);
                break;
            case PMI_HOTSPOT:
                break;
            case PMI_HOTSPOTID:
                HSpotID = DataVal;
                break;
            case PMI_ALIGN:
                PM_MenuInfo.CurrentAlign = DataVal;
                break;
            case 8:
                break;
            case PMI_FONTCOLOUR:
                PM_SetFontColour(DataVal);
                break;
            case PMI_BUTTONSTYLE:
                PM_MenuInfo.ButtonStyle = DataVal;
                break;
            case PMI_BUTTON:
                if (ItemFlags & ITEM_HIDDEN) {
                    break;
                }
                PM_DrawButton(Map->XPos, Map->YPos, Map->XSize, Map->YSize, DataVal);
                break;
            case PMI_PLAYERPANEL:
                if (ItemFlags & ITEM_HIDDEN) {
                    break;
                }
                PM_DrawPlayerPanel_Special(Map->XPos, Map->YPos, Map->XSize, Map->YSize, DataVal);
                break;
            case PMI_PLAYERPANEL_LTOR:
                if (ItemFlags & ITEM_HIDDEN) {
                    break;
                }
                PM_DrawPlayerNonPanel_Special_LtoR(Map->XPos, Map->YPos, Map->XSize, Map->YSize, DataVal);
                break;
            case PMI_PLAYERPANEL_RTOL:
                if (ItemFlags & ITEM_HIDDEN) {
                    break;
                }
                PM_DrawPlayerNonPanel_Special_RtoL(Map->XPos, Map->YPos, Map->XSize, Map->YSize, DataVal);
                break;
            case PMI_LCR:
                if (ItemFlags & ITEM_HIDDEN) {
                    break;
                }
                PM_DrawLCR_Special(Map->XPos, Map->YPos, Map->XSize, Map->YSize, DataVal);
                break;
            case PMI_SPECIAL:
                if (ItemFlags & ITEM_HIDDEN) {
                    break;
                }
                if (!(Flags & MAP_DRAW)) {
                    break;
                }
                DataFunc(Map->XPos, Map->YPos, Map->XSize, Map->YSize);
                break;
            case PMI_FLAGS:
                ItemFlags = DataVal;
                break;
            default:
                ExitPrintf("DisplayPMMap(): unknown type");
                break;
            }
        }

        if ((Flags & MAP_HOTSPOTS) && !(ItemFlags & ITEM_NOHOTSPOT)) {
            if (Map->HSFunc) {
                if (Map->XSize && Map->YSize) {
                    hspot = CreateHotspot();
                    hspot->XPos = Map->XPos;
                    hspot->YPos = Map->YPos;
                    hspot->XSize = Map->XSize;
                    hspot->YSize = Map->YSize;
                    hspot->HSFunc = Map->HSFunc;
                    hspot->Id = HSpotID;
                }
            }
        }
    }
}

/*
================
PM_SetSpecialAnimation

A function that is called again and again while the menu is there. PM_MenuInit() clears it.
================
*/
void PM_SetSpecialAnimation(short (*Fn)())
{
    SpecialAnimation = Fn;
}
