// outmenu.c -- buttons and other places to choose for the menus that the menu system of exmenu.c doesn't run

#include "common.h"

short IsMousePointerNotOnVSync = 1;
static bool highlighttoremove = 0;
static NonMenuSysHotspotT *HighlightedHotspot = NULL;
short MouseButton_Press;
short MouseDebounced;

/*
================
RefreshScreen

Shows the finished picture, waits for the next one, and asks for the pointer and the buttons
================
*/
void RefreshScreen(short *MouseX, short *MouseY, long *MouseButtons)
{
    if (!UseJumpAroundInMenus) {
        ReplaceCursor(0, 0);
    } else {
        FinishedDrawing();
    }

    M_VSync();

    if (!UseJumpAroundInMenus) {
        RemoveCursor(0);
    }

    if (UseJumpAroundInMenus && HighlightedHotspot && HighlightJumpAround) {
        AnimateHighlight(HighlightedHotspot->XPos, HighlightedHotspot->YPos,
                HighlightedHotspot->XSize, HighlightedHotspot->YSize);
    }

    if (HighlightJumpAround == 1 && highlighttoremove == 1) {
        RemoveHighlight();
        highlighttoremove = 0;
    }

    DoMouse(MouseX, MouseY, MouseButtons);
}

/*
================
CheckNonMenuSysHotspots

Moves the pointer to the next hotspot in the direction that the pad asks for, lights up the one that it is on, and gives its Option if a button is
pressed, or else -1. Upwards and downwards only hotspots count that are no more than 100 to the side.
================
*/
short CheckNonMenuSysHotspots(NonMenuSysHotspotT *HotSpot, short MouseX, short MouseY, long MouseButtons)
{
    short i;
    short t;

    t = TellMeWhereIRealyWantToGo();

    if (t == 1 || t == 2) {
        short xoff;
        short posoff;
        short negoff;
        short negi;
        short posi;

        posi = -1;
        negi = -1;
        negoff = -2000;
        posoff = 2000;

        for (i = 0; HotSpot[i].Type != 0; i++) {
            if (MouseX > HotSpot[i].XPos && MouseX < HotSpot[i].XPos + HotSpot[i].XSize &&
                    MouseY > HotSpot[i].YPos && MouseY < HotSpot[i].YPos + HotSpot[i].YSize) {
                continue;
            }

            xoff = HotSpot[i].XPos - MouseX;

            if (xoff > negoff && xoff < 0) {
                negoff = xoff;
                negi = i;
            }
            if (xoff < posoff && xoff > 0) {
                posoff = xoff;
                posi = i;
            }
        }

        if (t == 2 && posi != -1) {
            MouseX = HotSpot[posi].XPos + HotSpot[posi].XSize / 2;
            MouseY = HotSpot[posi].YPos + HotSpot[posi].YSize / 2;
            ReplaceCursorAt(MouseX, MouseY);
        } else if (t == 1 && negi != -1) {
            MouseX = HotSpot[negi].XPos + HotSpot[negi].XSize / 2;
            MouseY = HotSpot[negi].YPos + HotSpot[negi].YSize / 2;
            ReplaceCursorAt(MouseX, MouseY);
        }

        ClearWhereIRealyWantToGo();
    } else if (t == 3 || t == 4) {
        short xoff;
        short posoff;
        short negoff;
        short negi;
        short posi;

        posi = -1;
        negi = -1;
        negoff = -2000;
        posoff = 2000;

        for (i = 0; HotSpot[i].Type != 0; i++) {
            if (MouseX > HotSpot[i].XPos && MouseX < HotSpot[i].XPos + HotSpot[i].XSize &&
                    MouseY > HotSpot[i].YPos && MouseY < HotSpot[i].YPos + HotSpot[i].YSize) {
                continue;
            }

            xoff = HotSpot[i].YPos - MouseY;
            if (abs(HotSpot[i].XPos - MouseX) > 100) {
                continue;
            }

            if (xoff > negoff && xoff < 0) {
                negoff = xoff;
                negi = i;
            }
            if (xoff < posoff && xoff > 0) {
                posoff = xoff;
                posi = i;
            }
        }

        if (t == 4 && posi != -1) {
            MouseX = HotSpot[posi].XPos + HotSpot[posi].XSize / 2;
            MouseY = HotSpot[posi].YPos + HotSpot[posi].YSize / 2;
            ReplaceCursorAt(MouseX, MouseY);
        } else if (t == 3 && negi != -1) {
            MouseX = HotSpot[negi].XPos + HotSpot[negi].XSize / 2;
            MouseY = HotSpot[negi].YPos + HotSpot[negi].YSize / 2;
            ReplaceCursorAt(MouseX, MouseY);
        }

        ClearWhereIRealyWantToGo();
    }

    for (i = 0; HotSpot[i].Type != 0; i++) {
        if (MouseX > HotSpot[i].XPos && MouseX < HotSpot[i].XPos + HotSpot[i].XSize &&
                MouseY > HotSpot[i].YPos && MouseY < HotSpot[i].YPos + HotSpot[i].YSize) {
            if (HighlightJumpAround == 1 && !highlighttoremove) {
                ReplaceHighlight(HotSpot[i].XPos, HotSpot[i].YPos, HotSpot[i].XSize, HotSpot[i].YSize);
                HighlightedHotspot = &HotSpot[i];
                highlighttoremove = 1;
            }

            if (MouseButtons == 1) {
                MouseButton_Press = 1;
                return HotSpot[i].Option;
            }
        }
    }

    return -1;
}

/*
================
ShowHotspots

Shows nothing: it only goes through the list
================
*/
void ShowHotspots(NonMenuSysHotspotT *HotSpot)
{
    short i;    // our name

    for (i = 0; HotSpot[i].Type != 0; i++) {
    }
}

/*
================
ClearHotspotList

Empties a list of hotspots
================
*/
void ClearHotspotList(NonMenuSysHotspotT *hotspot_list)
{
    NonMenuSysHotspotT hs_stop;

    memset(&hs_stop, 0, sizeof(NonMenuSysHotspotT));
    *hotspot_list = hs_stop;
}

/*
================
AddSetOfHotspotsToList

Puts the hotspots of new_hotspots behind those of hotspot_list, each moved by x_offset and y_offset. The end of both lists is one of Type 0. The
result is 0 if there is no room for all: a list has 30 at most, the end included.
================
*/
short AddSetOfHotspotsToList(NonMenuSysHotspotT *hotspot_list, NonMenuSysHotspotT *new_hotspots, short x_offset, short y_offset)
{
    short i;
    short j;    // our name

    i = 0;
    j = 0;
    while (i < 30 && hotspot_list[i].Type != 0) {
        i++;
    }

    if (i < 29) {
        j = -1;
        do {
            j++;
            hotspot_list[i + j] = new_hotspots[j];
            hotspot_list[i + j].XPos += x_offset;
            hotspot_list[i + j].YPos += y_offset;
        } while (i + j < 30 && new_hotspots[j].Type != 0);
    }

    return i + j < 30;
}

/*
================
DoNonMenuSysButtonText

Writes the text of a hotspot into its rectangle, at the place that Align says. Text is a number for Type 1, points to a number for 2, and to the
address of a text for 3; 501 to 503 are the same for a button.
================
*/
void DoNonMenuSysButtonText(NonMenuSysHotspotT *hotspot)
{
    short text_x;
    short text_y;
    short dummy;
    char *textstr;    // our name

    text_x = hotspot->XPos;
    text_y = hotspot->YPos;

    switch (hotspot->Align & 3) {
    case 1:
        text_x += 2;
        break;
    case 2:
        SetXYtoCentreOfBox(&text_x, &dummy, hotspot->XSize, hotspot->YSize);
        break;
    case 3:
        text_x += hotspot->XSize - 2;
        break;
    default:
        text_x += 2;
        break;
    }

    switch (hotspot->Align & 12) {
    case 4:
        text_y += 2;
        break;
    case 8:
        SetXYtoCentreOfBox(&dummy, &text_y, hotspot->XSize, hotspot->YSize);
        break;
    case 12:
        text_y += hotspot->YSize - 2;
        break;
    default:
        text_y += 2;
        break;
    }

    DoFont(hotspot->Font);
    DoColour(1, *hotspot->FontCol);

    switch (hotspot->Type) {
    case 1:
    case 501:
        DoText(text_x, text_y, (short) (int) hotspot->Text, hotspot->Align);
        break;
    case 2:
    case 502:
        DoText(text_x, text_y, *(short *) hotspot->Text, hotspot->Align);
        break;
    case 3:
    case 503:
        textstr = *(char **) hotspot->Text;
        DoTextAddr(text_x, text_y, textstr, hotspot->Align);
        break;
    }
}

/*
================
SetXYtoCentreOfBox

Moves a point from the upper left corner of a box to its middle. A width or height of -1 leaves x or y as it is.
================
*/
void SetXYtoCentreOfBox(short *x, short *y, short width, short height)
{
    if (width != -1) {
        *x += width / 2;
    }
    if (height != -1) {
        *y += height / 2;
    }
}

/*
================
DoNonMenuSysButton

Draws the button and the text of the hotspot that has this Option. One with a Type below 500 is no button.
================
*/
void DoNonMenuSysButton(NonMenuSysHotspotT *hotspot_list, short option)
{
    short index;    // our name

    index = GetHotspotIndex(hotspot_list, option);
    if (index != -1 && hotspot_list[index].Type >= 500) {
            DoColour(2, 0x1C0730);
            DoButton(hotspot_list[index].XPos, hotspot_list[index].YPos,
                    hotspot_list[index].XSize, hotspot_list[index].YSize);
            DoNonMenuSysButtonText(&hotspot_list[index]);
    }
}

/*
================
GetHotspotIndex

The place in the list of the hotspot that has this Option, or -1
================
*/
short GetHotspotIndex(NonMenuSysHotspotT *hotspot_list, short option)
{
    short i = 0;
    short found = 0;
    short hs_index = -1;

    while (hotspot_list[i].Type != 0 && !found) {
        if (hotspot_list[i].Option == option) {
            hs_index = i;
            found = 1;
        }
        i++;
    }

    return hs_index;
}

/*
================
MousePointerNotOnVSync

Does nothing
================
*/
void MousePointerNotOnVSync(void)
{
}

/*
================
MousePointerOnVSync

Does nothing
================
*/
void MousePointerOnVSync(void)
{
}
