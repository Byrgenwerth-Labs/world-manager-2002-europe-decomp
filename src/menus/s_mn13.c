// s_mn13.c -- the saved games and replays on the memory cards: load, save, delete, format

// This file has no prototype of PMW_FindHumanTeam()
#define PMW_FindHumanTeam SharedPMW_FindHumanTeam
#include "common.h"
#undef PMW_FindHumanTeam

void SetMenuTableRows(short Number);

static void Message(short textnum, short Value);
static short SaveThat(int fnum, short textnum1, short textnum2);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static void DoShadedBox(short x, short y, short w, short h, short tabrows);
static short Func_SaveNew(HOTSPOT_ITEM *HS_Ptr);
static short Func_Format(HOTSPOT_ITEM *HS_Ptr);
static short Func_Overwrite(HOTSPOT_ITEM *HS_Ptr);
static short Func_Delete(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_Slot1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Slot2(HOTSPOT_ITEM *HS_Ptr);
static void OM9CheckCards(short XPos, short YPos, short XSize, short YSize, short FrameNum);
static void GoodbyeFromS_MN13(void);
static void Spec_DisplayFile(short x, short y, short w, short h, short tabrows);
static short Func_HotspotFunction(HOTSPOT_ITEM *HS_Ptr);

static int OurSlot;
static char TopLine[128];
static char MiddleLine[128];
static char BottomLine[128];
static short SaveCompleteMenuOption[] = { 3, 3 };
static short LoadCompleteMenuOption[] = { 3, 3 };
static short LoadQuitMenuOption[] = { 24, 24 };
static uint32 FileTypeTextColours[2] = { 0 };
static int SaveSeconds[] = { 2, 4 };
static int LoadSeconds[] = { 1, 1 };
static funct LoadedFns[] = { LoadTheGame, LoadTheReplay };
static MachineHotspotT SiONoPrompt[] = {
    { 248, 296, 140, 30, 248, ALIGN_CENTRE, 0, 0 },
    { 392, 296, 140, 30, 249, ALIGN_CENTRE, 0, 0 },
    { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
};
LoadSaveFlagT S_MN13_LoadSaveFlag;
FileTypeT S_MN13_FileType;
short S_MN13_ReturnMenu;
static int Scroll;
static int OverwriteDelete;
static int ReadCardDirectoryParameter;

static MENU_ITEM JustOneButtonTableNew[];
static MENU_ITEM JustOneButtonTableDelete[];
static MENU_ITEM JustOneButtonTableFormat[];
static MENU_ITEM TwoButtonsTable[];
static MENU_ITEM ThreeButtonsTable[];
static MENU_ITEM ScrollTable[];
static SPECIAL_ANIMATION LoadGameAnim;
static MENU_ITEM MesaDeMuerte[];

/*
================
Message

Shows the text textnum in a box while the memory card is busy. Value, the number of the slot or of the kilobytes, goes into the text when it is above
0.
================
*/
static void Message(short textnum, short Value)
{
    char message[256];

    if (Value > 0) {
        sprintf(message, GetTextAddr(textnum), Value);
    } else {
        sprintf(message, GetTextAddr(textnum));
    }
    DoGraphic(320, 240, I_MessageBlock, ALIGN_CENTRE);
    XDoTextAddr(130, 160, message, ALIGN_CENTRE, 380, 160);
}

/*
================
SaveThat

Saves over file fnum, or as a new one for -1, and leaves the menu. textnum1 is the message when it went well, textnum2 the one when it didn't.
================
*/
static short SaveThat(int fnum, short textnum1, short textnum2)
{
    int ret;
    char message[256];

    HourGlass(TRUE);
    ret = SaveDataToCard(OurSlot, S_MN13_FileType, fnum);
    StopAutomaticTimerBar();
    HourGlass(FALSE);
    if (ret == 0) {
        DoMessageBox(GetTextAddr(textnum1), 0);
        MenuOption = SaveCompleteMenuOption[S_MN13_ReturnMenu];
        return MENU_EXIT;
    }
    sprintf(message, GetTextAddr(textnum2), OurSlot + 1);
    DoMessageBox(message, 0);
    ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
    return MENU_REDRAW;
}

/*
================
Func_SaveNew

Saves as a new file
================
*/
static short Func_SaveNew(HOTSPOT_ITEM *HS_Ptr)
{
    Message(2532, OurSlot + 1);
    StartAutomaticTimerBar(SaveSeconds[S_MN13_FileType]);
    return SaveThat(-1, 2528, 1632);
}

/*
================
Func_Format

Formats the card after a question, and saves on it
================
*/
static short Func_Format(HOTSPOT_ITEM *HS_Ptr)
{
    int ret;
    char message[256];

    sprintf(message, GetTextAddr(2000), OurSlot + 1);
    if (DoHotspotBox(message, 0, SiONoPrompt) == 0) {
        return MENU_REDRAW;
    }
    Message(1863, OurSlot + 1);
    HourGlass(TRUE);
    StartAutomaticTimerBar(4);
    ret = FormatThisMemoryCardOrDie(OurSlot);
    StopAutomaticTimerBar();
    HourGlass(FALSE);
    if (ret == 0) {
        DoMessageBox(GetTextAddr(24), 0);
        Message(2532, OurSlot + 1);
        StartAutomaticTimerBar(SaveSeconds[S_MN13_FileType]);
        return SaveThat(-1, 2528, 1632);
    }
    sprintf(message, GetTextAddr(1862), OurSlot + 1);
    DoMessageBox(message, 0);
    ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

Scrolls down by a line
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (Scroll + 3 < PS2CardDirectory.NumberOfFiles) {
        Scroll++;
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
Func_ScrollUp

Scrolls up by a line
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (Scroll > 0) {
        Scroll--;
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
Func_Overwrite

A file that is chosen will be overwritten from now on, not deleted
================
*/
static short Func_Overwrite(HOTSPOT_ITEM *HS_Ptr)
{
    if (OverwriteDelete == TRUE) {
        OverwriteDelete = FALSE;
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
Func_Delete

A file that is chosen will be deleted from now on, not overwritten
================
*/
static short Func_Delete(HOTSPOT_ITEM *HS_Ptr)
{
    if (OverwriteDelete == FALSE) {
        OverwriteDelete = TRUE;
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

static MENU_ITEM JustOneButtonTableNew[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 240, 0, ALIGN_LEFT, 0 } }, (void *) I_MemIcon, Func_SaveNew },
    { M_TEXT_IMM, { { 270, 0, ALIGN_LEFT, 0 } }, (void *) 84, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM JustOneButtonTableDelete[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[3], NULL },
    { M_ICON_IMM, { { 240, 0, ALIGN_LEFT, 0 } }, (void *) I_MemIcon, Func_Delete },
    { M_TEXT_IMM, { { 270, 0, ALIGN_LEFT, 0 } }, (void *) 870, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM JustOneButtonTableFormat[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 240, 0, ALIGN_LEFT, 0 } }, (void *) I_MemIcon, Func_Format },
    { M_TEXT_IMM, { { 270, 0, ALIGN_LEFT, 0 } }, (void *) 155, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM TwoButtonsTable[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[2], NULL },
    { M_ICON_IMM, { { 95, 0, ALIGN_LEFT, 0 } }, (void *) I_MemIcon, Func_Overwrite },
    { M_TEXT_IMM, { { 125, 0, ALIGN_LEFT, 0 } }, (void *) 156, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[3], NULL },
    { M_ICON_IMM, { { 335, 0, ALIGN_LEFT, 0 } }, (void *) I_MemIcon, Func_Delete },
    { M_TEXT_IMM, { { 365, 0, ALIGN_LEFT, 0 } }, (void *) 870, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM ThreeButtonsTable[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[2], NULL },
    { M_ICON_IMM, { { 65, 0, ALIGN_LEFT, 0 } }, (void *) I_MemIcon, Func_Overwrite },
    { M_TEXT_IMM, { { 95, 0, ALIGN_LEFT, 0 } }, (void *) 156, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[3], NULL },
    { M_ICON_IMM, { { 240, 0, ALIGN_LEFT, 0 } }, (void *) I_MemIcon, Func_Delete },
    { M_TEXT_IMM, { { 270, 0, ALIGN_LEFT, 0 } }, (void *) 870, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 365, 0, ALIGN_LEFT, 0 } }, (void *) I_MemIcon, Func_SaveNew },
    { M_TEXT_IMM, { { 395, 0, ALIGN_LEFT, 0 } }, (void *) 84, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM ScrollTable[] = {
    { M_ICON_IMM, { { 319, 406, ALIGN_TOPLEFT, 0 } }, (void *) I_R2, NULL },
    { M_ICON_IMM, { { 321, 406, ALIGN_TOPRIGHT, 0 } }, (void *) I_R1, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
Init_S_MN13

The files on one of the two memory cards, for S_MN13_LoadSaveFlag and files of the kind S_MN13_FileType. Var2[0] is the message below the title: what
is wrong with the card, or what the player can do.
================
*/
void Init_S_MN13(void)
{
    static int NoFilesFoundMessage[] = { 2015, 26 };
    static int LoadTitles[] = { 863, 466 };
    static int SaveTitles[] = { 864, 295 };

    MakeHighlightAnIcon();

    if (IsItNewMenu()) {
        OurSlot = -1;
        Scroll = 0;
        OverwriteDelete = FALSE;

        if (S_MN13_LoadSaveFlag == S_MN13_LOAD) {
            ReadCardDirectoryParameter = S_MN13_FileType;
            Var4[0] = LoadTitles[S_MN13_FileType];
        } else {
            Var4[0] = SaveTitles[S_MN13_FileType];
            ReadCardDirectoryParameter = -1;
        }

        EmployButton(BUTTON_TRIANGLE, Func_Done);
        EmployButton(BUTTON_R1, Func_ScrollUp);
        EmployButton(BUTTON_R2, Func_ScrollDown);
    }

    Var1[0] = Var1[1] = 0;
    if (OurSlot >= 0) {
        Var1[OurSlot] = 1;
        if (Scroll > PS2CardDirectory.NumberOfFiles - 3) {
            Scroll = PS2CardDirectory.NumberOfFiles - 3;
        }
        if (Scroll < 0) {
            Scroll = 0;
        }
    }

    if (OurSlot < 0) {
        Var2[0] = 182;
    } else if (PS2CardDirectory.Status == CARD_NONE) {
        Var2[0] = OurSlot + 1860;
    } else if (PS2CardDirectory.Status == CARD_UNFORMATTED) {
        Var2[0] = 2002;
    } else if (S_MN13_LoadSaveFlag == S_MN13_LOAD) {
        if (PS2CardDirectory.NumberOfFiles != 0) {
            Var2[0] = 183;
        } else {
            Var2[0] = NoFilesFoundMessage[S_MN13_FileType];
        }
    } else if (S_MN13_LoadSaveFlag == S_MN13_SAVE) {
        if (OverwriteDelete == FALSE) {
            Var2[0] = 2013;
        } else if (OverwriteDelete == TRUE) {
            Var2[0] = 2417;
        }
        if (PS2CardDirectory.NumberOfFiles == 0) {
            Var2[0] = -1;
        }
    } else {
        Var2[0] = -1;
    }

    TopLine[0] = MiddleLine[0] = BottomLine[0] = '\0';

    TablePtr1 = TablePtr2 = EmptyTable;
    SetMenuTableRows(0);
    if (OurSlot >= 0) {
        if (PS2CardDirectory.Status == CARD_READY) {
            int displayfreespace;

            displayfreespace = PS2CardDirectory.FreeClusters - 2;
            if (displayfreespace < 0) {
                displayfreespace = 0;
            }
            sprintf(TopLine, "%s: %d KB", GetTextAddr(184), displayfreespace);
            sprintf(MiddleLine, "%s: %d KB", GetTextAddr(186), PS2CardDirectory.UsedClusters);

            if (S_MN13_LoadSaveFlag == S_MN13_SAVE) {
                if (PS2CardDirectory.FreeClusters >= CardSaveSpaceRequired) {
                    if (PS2CardDirectory.NumberOfFiles != 0) {
                        TablePtr1 = ThreeButtonsTable;
                    } else {
                        TablePtr1 = JustOneButtonTableNew;
                    }
                } else if (PS2CardDirectory.FreeClusters + PS2CardDirectory.LargestFileSize >= CardSaveSpaceRequired) {
                    TablePtr1 = TwoButtonsTable;
                    Var2[0] = 194;
                } else {
                    if (PS2CardDirectory.NumberOfFiles != 0) {
                        TablePtr1 = JustOneButtonTableDelete;
                        OverwriteDelete = TRUE;
                    }
                    if (PS2CardDirectory.FreeClusters + PS2CardDirectory.UsedClusters >= CardSaveSpaceRequired) {
                        Var2[0] = 195;
                    } else {
                        Var2[0] = 242;
                    }
                }
            }

            if (PS2CardDirectory.NumberOfFiles >= 4) {
                TablePtr2 = ScrollTable;
                SetMenuTableRows(3);
            } else {
                SetMenuTableRows(PS2CardDirectory.NumberOfFiles);
            }
        } else if (PS2CardDirectory.Status == CARD_UNFORMATTED && S_MN13_LoadSaveFlag == S_MN13_SAVE) {
            TablePtr1 = JustOneButtonTableFormat;
        }
    }

    if (S_MN13_LoadSaveFlag == S_MN13_SAVE) {
        sprintf(BottomLine, "%s: %d KB", GetTextAddr(419), CardSaveSpaceRequired);
    }

    if (OverwriteDelete) {
        Var1[2] = 0;
        Var1[3] = 1;
    } else {
        Var1[2] = 1;
        Var1[3] = 0;
    }
}

/*
================
DoShadedBox

A frame with a transparent filling. The menu's items call it with their place and size.
================
*/
static void DoShadedBox(short x, short y, short w, short h, short tabrows)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
    DoBox(x, y, w, h);
}

/*
================
Func_Done

Back to the menu that the files were opened from
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    if (S_MN13_LoadSaveFlag == S_MN13_SAVE) {
        MenuOption = SaveCompleteMenuOption[S_MN13_ReturnMenu];
    } else {
        MenuOption = LoadQuitMenuOption[S_MN13_FileType];
    }
    return MENU_EXIT;
}

/*
================
Func_Slot1

Shows the files of the first card
================
*/
static short Func_Slot1(HOTSPOT_ITEM *HS_Ptr)
{
    if (OurSlot == 0) {
        return MENU_NOEXIT;
    }
    OurSlot = 0;
    ReadCardDirectory(0, ReadCardDirectoryParameter, &PS2CardDirectory);
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Slot2

Shows the files of the second card
================
*/
static short Func_Slot2(HOTSPOT_ITEM *HS_Ptr)
{
    if (OurSlot == 1) {
        return MENU_NOEXIT;
    }
    OurSlot = 1;
    ReadCardDirectory(1, ReadCardDirectoryParameter, &PS2CardDirectory);
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
OM9CheckCards

Reads the card again, and starts the menu anew, when somebody has changed it. It does that at every second of its pictures.
================
*/
static void OM9CheckCards(short XPos, short YPos, short XSize, short YSize, short FrameNum)
{
    short ret;

    if (FrameNum != 2) {
        return;
    }
    if (OurSlot < 0) {
        return;
    }

    ret = CheckCardChanges(OurSlot, &PS2CardDirectory);
    if (ret == 2) {
        ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
    }
    if (ret) {
        ForceReturnValue(MENU_REDRAW);
    }
}

static SPECIAL_ANIMATION LoadGameAnim = { 1, 30, OM9CheckCards };

/*
================
GoodbyeFromS_MN13

Called when the menu ends
================
*/
static void GoodbyeFromS_MN13(void)
{
    EndSaveProcedure();
}

/*
================
Spec_DisplayFile

Draws a line of the list: a picture and what the file is called
================
*/
static void Spec_DisplayFile(short x, short y, short w, short h, short tabrows)
{
    printf("tabrows = %d\n", tabrows);
    DoGraphic(x, y + 11, I_MemIcon, ALIGN_TOPLEFT);
    DoColour(1, FileTypeTextColours[PS2CardDirectory.Files[Scroll + tabrows].Type]);
    XDoTextAddr(x + 29, y + 4, PS2CardDirectory.Files[Scroll + tabrows].Description, 5, w - 37, h - 4);
}

/*
================
Func_HotspotFunction

A file was chosen: loads it, deletes it or overwrites it, after a question
================
*/
static short Func_HotspotFunction(HOTSPOT_ITEM *HS_Ptr)
{
    static MachineHotspotT OverwritePrompt[] = {
        { 248, 296, 140, 30, 248, ALIGN_CENTRE, 0, 0 },
        { 392, 296, 140, 30, 249, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };
    int ret;
    char message[256];
    CardFileT *file;

    file = &PS2CardDirectory.Files[Scroll + HS_Ptr->HS_TabRowNum];
    if (S_MN13_LoadSaveFlag == S_MN13_LOAD) {
        if (!DoHotspotBox(GetTextAddr(2533), 0, OverwritePrompt)) {
            return MENU_REDRAW;
        }

        Message(420, -1);
        HourGlass(TRUE);
        StartAutomaticTimerBar(LoadSeconds[S_MN13_FileType]);
        ret = LoadDataFromCard(OurSlot, S_MN13_FileType, file->Number);
        StopAutomaticTimerBar();
        HourGlass(FALSE);

        if (ret == 0) {
            LoadedFns[S_MN13_FileType]();
            DoMessageBox(GetTextAddr(23), 0);
            MenuOption = LoadCompleteMenuOption[0];
            SetNation(Main_Lang);
            ViewSquad = PMW_FindHumanTeam();
            return MENU_EXIT;
        }

        sprintf(message, GetTextAddr(1633), OurSlot + 1);
        DoMessageBox(message, 0);
        ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
        return MENU_REDRAW;
    } else {
        if (OverwriteDelete) {
            if (DoHotspotBox(GetTextAddr(443), 0, SiONoPrompt)) {
                Message(493, OurSlot + 1);
                HourGlass(TRUE);
                StartAutomaticTimerBar(1);
                ret = DeleteDataFromCard(OurSlot, file->Type, file->Number);
                StopAutomaticTimerBar();
                HourGlass(FALSE);

                if (ret == 0) {
                    DoMessageBox(GetTextAddr(421), 0);
                    ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
                    return MENU_REDRAW;
                }

                sprintf(message, GetTextAddr(421), OurSlot + 1);
                DoMessageBox(message, 0);
                ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
                return MENU_REDRAW;
            }
        } else {
            if (PS2CardDirectory.FreeClusters + file->Size < CardSaveSpaceRequired) {
                sprintf(message, GetTextAddr(2001), OurSlot + 1, CardSaveSpaceRequired - PS2CardDirectory.FreeClusters - 2);
                DoMessageBox(message, 0);
                ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
                return MENU_REDRAW;
            }

            if (DoHotspotBox(GetTextAddr(441), 0, SiONoPrompt)) {
                Message(27, OurSlot + 1);
                HourGlass(TRUE);
                StartAutomaticTimerBar(SaveSeconds[S_MN13_FileType] + 1);
                ret = DeleteDataFromCard(OurSlot, file->Type, file->Number);
                HourGlass(FALSE);

                if (ret == 0) {
                    return SaveThat(file->Type == S_MN13_FileType ? file->Number : -1, 2528, 1632);
                }

                sprintf(message, GetTextAddr(1676), OurSlot + 1);
                DoMessageBox(message, 0);
                ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
                return MENU_REDRAW;
            }
        }
    }
    return MENU_NOEXIT;
}

static MENU_ITEM MesaDeMuerte[] = {
    { M_SPECIAL, { { 0, 0, 440, 44 } }, Spec_DisplayFile, Func_HotspotFunction },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_S_MN13[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_S_MN13, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, Var4, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var1, NULL },
    { M_ICON_IMM, { { 30, 406, ALIGN_TOPLEFT, 0 } }, (void *) I_MemIcon, Func_Slot1 },
    { M_TEXT_IMM, { { 58, 420, ALIGN_LEFT, 0 } }, (void *) 2006, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[1], NULL },
    { M_ICON_IMM, { { 392, 406, ALIGN_TOPLEFT, 0 } }, (void *) I_MemIcon, Func_Slot2 },
    { M_TEXT_IMM, { { 421, 420, ALIGN_LEFT, 0 } }, (void *) 2007, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_RECTALIGN_IMM, { { 0, 0, 0, 0 } }, (void *) 5, NULL },
    { M_RECTTEXT_CPTR, { { 50, 80, 540, 30 } }, TopLine, NULL },
    { M_TEXT_CPTR, { { 50, 120, ALIGN_LEFT, 0 } }, MiddleLine, NULL },
    { M_TEXT_CPTR, { { 50, 150, ALIGN_LEFT, 0 } }, BottomLine, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_RECTALIGN_IMM, { { 0, 0, 0, 0 } }, (void *) 5, NULL },
    { M_RECTTEXT_SPTR, { { 50, 180, 540, 50 } }, Var2, NULL },
    { M_TABLE, { { 100, 204, 0, 48 } }, MesaDeMuerte, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE_PTR, { { 0, 385, 1, 0 } }, &TablePtr1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr2, NULL },
    { M_ANIMATION, { { 160, 300, 320, 12 } }, &LoadGameAnim, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, GoodbyeFromS_MN13, Func_NoExit }
};
