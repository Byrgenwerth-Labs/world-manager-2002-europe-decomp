// disk.c -- saved games on the memory cards, and their icons

#include "common.h"

extern short DayNo;
static int ascii2sjis(unsigned char ascii_code);
static short SwapBytes(short x);
static void GetWildCardFileName(char *name, short type);
static void GetFileName(char *name, int filenum, short type);
static void GetDirectoryName(char *name, int filenum, short type);
static void GetIconSysFileName(char *name, int number, short type);
static void GetIconFileName(char *name, int number, short type);
static void CalcTotalSizeOfIconFiles(void);
static int GetFileSizeFromDescription(char *desc);
static int GetNextFilenum(int type);
static short AreWeOkayToSave(void);
static void WarningMessage(short okay);
static int SaveReplayCallback(NewDisk_CallbackInfoT *cbdata);
static void AndTheRest(uint32 size, short file_type);
static char typechars[] = { 'C', 'U' };    // for each FileTypeT, in the name of its saves
static short IconFileNumbers[2] = { 0 };
static unsigned short ascii_table[3][2] = {
    { 0x824F, '0' },
    { 0x8260, 'A' },
    { 0x8281, 'a' }
};
static unsigned char WestEuropeAscii[] = {    // the letters from 0xC0 on without their accents
    'A', 'A', 'A', 'A', 'A', 'A', ' ', 'C', 'E', 'E', 'E', 'E', 'I', 'I', 'I', 'I',
    ' ', 'N', 'O', 'O', 'O', 'O', 'O', ' ', ' ', 'U', 'U', 'U', 'U', 'Y', ' ', 'B',
    'a', 'a', 'a', 'a', 'a', 'a', ' ', 'c', 'e', 'e', 'e', 'e', 'i', 'i', 'i', 'i',
    ' ', 'n', 'o', 'o', 'o', 'o', 'o', ' ', ' ', 'u', 'u', 'u', 'u', 'y', ' ', ' '
};
static unsigned short ascii_k_table[] = {
    0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166, 0x8169, 0x816A, 0x8196,
    0x817B, 0x8143, 0x817C, 0x8144, 0x815E, 0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148,
    0x8197, 0x816D, 0x818F, 0x816E, 0x814F, 0x8151, 0x8165, 0x816F, 0x8162, 0x8170, 0x8150
};
char SaveTeam[20];
PS2CardDirectoryT PS2CardDirectory;
int CardSaveTotalSize;
int CardSaveSpaceRequired;
byte *LoadedReplayStorage;
PS2CardDirectoryT PS2CardDirectory2;
byte *CardSaveFileBuffer;
static char *IconFileNamesOnDisk[1];
static byte *AllocatedCardSaveFileBuffer;
static int CardSaveFileSize;
static int IconFileSizes[1];

/*
================
ascii2sjis

Converts a character to full-width Shift JIS, dropping accents from Western
European letters. Returns zero if the character has no mapping.
================
*/
static int ascii2sjis(unsigned char ascii_code)
{
    int sjis_code = 0;
    unsigned char stmp = 0;
    unsigned char stmp2 = 0;

    if (ascii_code >= 0xC0) {
        ascii_code = WestEuropeAscii[ascii_code - 0xC0];
    }

    // stmp: digits, capitals or small letters. stmp2, for everything else: 1 and the digits and letters in front of it
    if (ascii_code >= ' ' && ascii_code <= '/') {
        stmp2 = 1;
    } else if (ascii_code >= '0' && ascii_code <= '9') {
        stmp = 0;
    } else if (ascii_code >= ':' && ascii_code <= '@') {
        stmp2 = 11;
    } else if (ascii_code >= 'A' && ascii_code <= 'Z') {
        stmp = 1;
    } else if (ascii_code >= '[' && ascii_code <= '`') {
        stmp2 = 37;
    } else if (ascii_code >= 'a' && ascii_code <= 'z') {
        stmp = 2;
    } else if (ascii_code >= '{' && ascii_code <= '~') {
        stmp2 = 63;
    } else {
        printf("bad ASCII code 0x%x\n", ascii_code);
        return 0;
    }

    if (stmp2) {
        sjis_code = ascii_k_table[ascii_code - 0x1F - stmp2];
    } else {
        sjis_code = ascii_table[stmp][0] + ascii_code - ascii_table[stmp][1];
    }
    return sjis_code;
}

/*
================
SwapBytes

Returns the 16-bit value with its two bytes exchanged
================
*/
static short SwapBytes(short x)
{
    return ((x & 0xFF) << 8) + ((x & 0xFF00) >> 8);
}

/*
================
GetWildCardFileName

The name that stands for the directories of all saves of a type
================
*/
static void GetWildCardFileName(char *name, short type)
{
    sprintf(name, "/BESLES-50794%cN???", typechars[type]);
}

/*
================
GetFileName

The path of a save's own file. It lies in a directory with the same name.
================
*/
static void GetFileName(char *name, int filenum, short type)
{
    type = typechars[type];
    sprintf(name, "/BESLES-50794%cN%03d/BESLES-50794%cN%03d", type, filenum, type, filenum);
}

/*
================
GetDirectoryName
================
*/
static void GetDirectoryName(char *name, int filenum, short type)
{
    sprintf(name, "/BESLES-50794%cN%03d", typechars[type], filenum);
}

/*
================
GetIconSysFileName

The path of the file that tells the console a save's title and icon
================
*/
static void GetIconSysFileName(char *name, int number, short type)
{
    sprintf(name, "/BESLES-50794%cN%03d/icon.sys", typechars[type], number);
}

/*
================
GetIconFileName
================
*/
static void GetIconFileName(char *name, int number, short type)
{
    sprintf(name, "/BESLES-50794%cN%03d/icon1.ico", typechars[type], number);
}

/*
================
CalcTotalSizeOfIconFiles

Notes how many kilobytes the icon takes for each type of save. Both types have the same icon.
================
*/
static void CalcTotalSizeOfIconFiles(void)
{
    short count;
    int size;
    int fh;

    for (count = 0; count < NUM_FILE_TYPES; count++) {
        fh = OpenFile(IconFileNamesOnDisk[IconFileNumbers[count]]);
        size = FileSize(fh);
        CloseFile(fh);

        size = (size + 1023) / 1024;
        IconFileSizes[count] = size;
        printf("IconFileSizes [%d] = %d\n", count, size);
    }
}

/*
================
InitCardAccess

Starts the access to the memory cards, chooses the icon of the saves for the language of the game and works out its size
================
*/
void InitCardAccess(void)
{
    int Ret;

    Ret = sceMcInit();
    if (Ret) {
        ExitPrintf("sceMcInit failed: %d\n", Ret);
    } else {
        printf("sceMcInit succeeded!\n");
    }

    switch (Main_Lang) {
    case 0:
    default:
        IconFileNamesOnDisk[0] = "\\CARDICON\\ENGLAND.ICO;1";
        break;
    case 6:
        IconFileNamesOnDisk[0] = "\\CARDICON\\FRENCH.ICO;1";
        break;
    case 7:
        IconFileNamesOnDisk[0] = "\\CARDICON\\POR.ICO;1";
        break;
    }

    CalcTotalSizeOfIconFiles();
}

/*
================
GetFileSizeFromDescription

Reads the size in kilobytes from a save description ending in " KB"
================
*/
static int GetFileSizeFromDescription(char *desc)
{
    int here;

    here = strlen(desc) - 5;
    while (desc[here] >= '0' && desc[here] <= '9') {
        here--;
    }
    return atoi(&desc[here + 1]);
}

/*
================
ReadCardDirectory

Lists the saves on the card and records how much space they use. A negative
filetype lists every kind of save. The space totals include all kinds even
when the menu only shows one.
================
*/
void ReadCardDirectory(short slot, short filetype, PS2CardDirectoryT *dir)
{
    char search_name[64];
    char load_name[64];
    int type;
    static sceMcTblGetDir table;
    CardFileT *file;
    int ret;
    int card_type;
    int free;
    int fd;    // our name

    dir->Status = CARD_NONE;
    dir->NumberOfFiles = 0;
    dir->UsedClusters = 0;
    dir->LargestFileSize = 0;

    CardSaveSpaceRequired = CardSaveTotalSize;

    ret = sceMcGetInfo(slot, 0, &card_type, &free, NULL);
    printf("\nfrees cluster %d", free);
    if (ret) {
        printf("sceMcGetInfo failed: %d.\n", ret);
        return;
    }

    sceMcSync(0, NULL, &ret);
    if (ret != sceMcResSucceed && ret != sceMcResChangedCard && ret != sceMcResNoFormat) {
        printf("sceMcSync after sceMcGetInfo failed: %d.\n", ret);
        return;
    }

    if (card_type != sceMcTypePS2) {
        printf("Memory card type %d!=2.\n", card_type);
        return;
    }
    if (ret == sceMcResNoFormat) {
        dir->Status = CARD_UNFORMATTED;
        return;
    }

    dir->FreeClusters = free;
    printf("dir->FreeClusters = %d\n", dir->FreeClusters);
    dir->Status = CARD_READY;

    for (type = 0; type < NUM_FILE_TYPES; type++) {
        GetWildCardFileName(search_name, type);
        ret = sceMcGetDir(slot, 0, search_name, 0, 1, &table);
        if (ret) {
            printf("sceMcGetDir returned %d.\n", ret);
            return;
        }

        sceMcSync(0, NULL, &ret);
        if (ret == sceMcResNoFormat) {
            dir->Status = CARD_UNFORMATTED;
            return;
        }
        if (ret != sceMcResNoEntry && ret < 0) {
            printf("sceMcSync after sceMcGetDir returned %d.\n", ret);
            return;
        }
        printf("Good, sceMcSync after sceMcGetDir returned %d.\n", ret);

        while (ret > 0) {
            if (dir->NumberOfFiles < 128) {
                file = &dir->Files[dir->NumberOfFiles++];

                // the number behind "BESLES-50794", the letter of the type and an N
                file->Number = atoi((char *) &table.EntryName[14]);
                file->Type = type;
                file->Size = 0;
                strcpy(file->Description, GetTextAddr(88));

                GetFileName(load_name, file->Number, type);
                ret = sceMcOpen(slot, 0, load_name, SCE_RDWR);
                printf("Reading description from '%s' found.\n", load_name);
                if (ret) {
                    printf("sceMcOpen failed: %d.\n", ret);
                } else {
                    sceMcSync(0, NULL, &ret);
                    if (ret < 0) {
                        printf("sceMcSync failed after sceMcOpen: %d.\n", ret);
                    } else {
                        fd = ret;
                        ret = sceMcRead(fd, file->Description, 256);
                        if (ret) {
                            printf("sceMcRead failed: %d.\n", ret);
                        } else {
                            sceMcSync(0, NULL, &ret);
                            if (ret < 256) {
                                printf("sceMcSync failed after sceMcRead: %d < %d.\n", ret, 256);
                            }
                        }

                        ret = sceMcClose(fd);
                        if (ret) {
                            printf("sceMcClose failed: %d.\n", ret);
                        } else {
                            sceMcSync(0, NULL, &ret);
                            if (ret) {
                                printf("sceMcSync failed after sceMcClose: %d.\n", ret);
                            }
                        }

                        file->Size = GetFileSizeFromDescription(file->Description);
                        dir->UsedClusters += file->Size;
                        if (file->Size > dir->LargestFileSize) {
                            dir->LargestFileSize = file->Size;
                        }
                        if (filetype >= 0 && filetype != type) {
                            dir->NumberOfFiles--;
                        }
                    }
                }
            }

            ret = sceMcGetDir(slot, 0, search_name, 1, 1, &table);
            if (ret) {
                printf("sceMcGetDir returned %d.\n", ret);
                return;
            }

            sceMcSync(0, NULL, &ret);
            if (ret == sceMcResNoFormat) {
                dir->Status = CARD_UNFORMATTED;
                return;
            }
            if (ret != sceMcResNoEntry && ret < 0) {
                printf("sceMcSync after sceMcGetDir returned %d.\n", ret);
                return;
            }
            printf("(2) Good, sceMcSync after sceMcGetDir returned %d.\n", ret);
        }
    }

    ret = sceMcGetEntSpace(slot, 0, "/");
    if (ret) {
        printf("sceMcGetEntSpace failed: %d.\n", ret);
        return;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < 0) {
        printf("sceMcSync after sceMcGetEntSpace failed: %d.\n", ret);
        return;
    }
}

/*
================
CheckCardChanges

Tells the menu whether to leave the display alone (0), redraw it (1),
or read the directory again before redrawing (2)
================
*/
short CheckCardChanges(short slot, PS2CardDirectoryT *dir)
{
    int ret;

    ret = sceMcGetInfo(slot, 0, NULL, NULL, NULL);
    if (ret) {
        printf("sceMcGetInfo failed: %d.\n", ret);
        if (dir->Status != CARD_NONE) {
            ret = 1;
        } else {
            ret = 0;
        }
        dir->Status = CARD_NONE;
        return ret;
    }

    sceMcSync(0, NULL, &ret);
    if (ret != sceMcResSucceed && ret != sceMcResChangedCard && ret != sceMcResNoFormat) {
        printf("sceMcSync after sceMcGetInfo failed: %d.\n", ret);
        if (dir->Status != CARD_NONE) {
            ret = 1;
        } else {
            ret = 0;
        }
        dir->Status = CARD_NONE;
        return ret;
    }

    if ((ret == sceMcResSucceed && dir->Status == CARD_NONE) || ret == sceMcResChangedCard) {
        return 2;
    }
    if (ret == sceMcResNoFormat) {
        dir->Status = CARD_UNFORMATTED;
        return 1;
    }
    if (ret < -10 && dir->Status != CARD_NONE) {
        dir->Status = CARD_NONE;
        return 1;
    }
    return 0;
}

/*
================
GetNextFilenum

Finds the lowest unused save number of this type in the current directory,
starting at zero
================
*/
static int GetNextFilenum(int type)
{
    int filenum = -1;
    int i;

    do {
        filenum++;
        for (i = 0; i < PS2CardDirectory.NumberOfFiles; i++) {
            if (PS2CardDirectory.Files[i].Type == type && PS2CardDirectory.Files[i].Number == filenum) {
                break;
            }
        }
    } while (i < PS2CardDirectory.NumberOfFiles);

    return filenum;
}

/*
================
LoadDataFromCard

Reads the whole save into CardSaveFileBuffer for the caller to unpack.
Returns zero after a full read or -1 if the file could not be read.
================
*/
int LoadDataFromCard(short slot, int type, int filenum)
{
    char LoadFile[64];
    int ret;
    int fd;    // our name
    int FileSize;    // our name

    GetFileName(LoadFile, filenum, type);

    ret = sceMcOpen(slot, 0, LoadFile, SCE_RDWR);
    if (ret) {
        printf("sceMcOpen failed: %d.\n", ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < 0) {
        printf("sceMcSync failed after sceMcOpen: %d.\n", ret);
        return -1;
    }
    fd = ret;

    ret = sceMcSeek(fd, 0, SCE_SEEK_END);
    if (ret) {
        printf("sceMcSeek failed: %d.\n", ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < 0) {
        printf("sceMcSync failed after sceMcSeek: %d.\n", ret);
        return -1;
    }
    FileSize = ret;
    printf("FileSize = %d\n", FileSize);

    ret = sceMcSeek(fd, 0, SCE_SEEK_SET);
    if (ret) {
        printf("sceMcSeek (2) failed: %d.\n", ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < 0) {
        printf("sceMcSync failed after sceMcSeek (2): %d.\n", ret);
        return -1;
    }

    if (AllocatedCardSaveFileBuffer) {
        FreeMemory(&AllocatedCardSaveFileBuffer);
    }
    AllocateMemory(&AllocatedCardSaveFileBuffer, FileSize, MEMORY_MANUAL_NO_MOVE);
    CardSaveFileBuffer = AllocatedCardSaveFileBuffer;
    ret = sceMcRead(fd, CardSaveFileBuffer, FileSize);
    if (ret) {
        printf("sceMcRead failed: %d.\n", ret);
        sceMcClose(fd);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < FileSize) {
        printf("sceMcSync failed after sceMcRead: %d < %d.\n", ret, FileSize);
        sceMcClose(fd);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    ret = sceMcClose(fd);
    if (ret) {
        printf("sceMcClose failed: %d.\n", ret);
    }
    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcClose: %d.\n", ret);
    }
    return 0;
}

/*
================
DeleteDataFromCard

Removes a numbered save, its icon files and its directory. Returns zero
on success or -1 at the first failure, leaving any remaining files in place.
================
*/
int DeleteDataFromCard(short slot, int type, int filenum)
{
    char DeleteFile[64];
    int ret;

    GetFileName(DeleteFile, filenum, type);
    ret = sceMcDelete(slot, 0, DeleteFile);
    if (ret) {
        printf("sceMcDelete failed: %d.\n", ret);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcDelete: %d.\n", ret);
        return -1;
    }

    GetIconFileName(DeleteFile, filenum, type);
    ret = sceMcDelete(slot, 0, DeleteFile);
    if (ret) {
        printf("sceMcDelete failed: %d.\n", ret);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcDelete: %d.\n", ret);
        return -1;
    }

    GetIconSysFileName(DeleteFile, filenum, type);
    ret = sceMcDelete(slot, 0, DeleteFile);
    if (ret) {
        printf("sceMcDelete failed: %d.\n", ret);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcDelete: %d.\n", ret);
        return -1;
    }

    GetDirectoryName(DeleteFile, filenum, type);
    ret = sceMcDelete(slot, 0, DeleteFile);
    if (ret) {
        printf("sceMcDelete failed: %d.\n", ret);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcDelete: %d.\n", ret);
        return -1;
    }
    return 0;
}

/*
================
FormatThisMemoryCardOrDie

Formats the card in slot Num and waits for the result. Returns zero on
success or one on failure.
================
*/
int FormatThisMemoryCardOrDie(short Num)
{
    int ret;

    ret = sceMcFormat(Num, 0);
    if (ret) {
        printf("sceMcFormat failed: %d.\n", ret);
        return 1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcFormat: %d.\n", ret);
        return 1;
    }
    return 0;
}

/*
================
AreWeOkayToSave

Returns 1 if the game finds no memory card or 0 if space is short.
Returns 2 to skip the warning if either card needs formatting or has
483 KB available, including space already used by this game's saves.
================
*/
static short AreWeOkayToSave(void)
{
    if (PS2CardDirectory.Status == CARD_NONE && PS2CardDirectory2.Status == CARD_NONE) {
        return 1;
    } else if (PS2CardDirectory.Status == CARD_UNFORMATTED) {
        return 2;
    } else if (PS2CardDirectory2.Status == CARD_UNFORMATTED) {
        return 2;
    }

    if (PS2CardDirectory.Status != CARD_NONE) {
        if (PS2CardDirectory.FreeClusters + PS2CardDirectory.UsedClusters >= 483) {
            return 2;
        }
    }
    if (PS2CardDirectory2.Status != CARD_NONE) {
        if (PS2CardDirectory2.FreeClusters + PS2CardDirectory2.UsedClusters >= 483) {
            return 2;
        }
    }
    return 0;
}

/*
================
WarningMessage

Shows the warning for a missing card or too little space, with the 483 KB
that a saved game takes
================
*/
static void WarningMessage(short okay)
{
    char *Msg;
    short textnum;
    short GfxX;
    short GfxY;
    short GfxW;
    short GfxH;

    if (okay == 1) {
        textnum = 87;
    } else {
        textnum = 2009;
    }

    AllocateMemory(&Msg, 2048, MEMORY_MANUAL_FREE);
    sprintf(Msg, GetTextAddr(textnum), 483);
    strcat(Msg, "\n\n");
    sprintf(&Msg[strlen(Msg)], "\n\n\n%s ", GetTextAddr(76));

    RetGraphicSize(I_MessageBlock, &GfxW, &GfxH);
    GfxX = 320;
    GfxY = 240;
    AlignItem(ALIGN_CENTRE, GfxW, GfxH, &GfxX, &GfxY);

    DoColour(1, FCOL_White);
    DoFont(1);
    XDoTextAddr(60, 100, Msg, ALIGN_CENTRE, 520, 300);
    DoFont(2);
    BGComplete();
    FinishedDrawing();

    FreeMemory(&Msg);
}

/*
================
InsufficientSpaceWarningScreen

Warns the player if no card is found or space is short. Checks both
slots every 30 frames until the warning clears or the player presses
and releases Cross.
================
*/
void InsufficientSpaceWarningScreen(void)
{
    short MouseX;
    short MouseY;
    long MouseButtons;
    short NeedDebounce;
    short countdown;
    int volver_a_dibujar;
    short okay;

    ReadCardDirectory(0, -1, &PS2CardDirectory);
    ReadCardDirectory(1, -1, &PS2CardDirectory2);

    if ((okay = AreWeOkayToSave()) == 2) {
        return;
    }

    DoBackground(B_New2);
    BGComplete();
    WarningMessage(okay);
    FinishedDrawing();

    NeedDebounce = 2;
    countdown = 30;
    while (1) {
        M_VSync();
        DoMouse(&MouseX, &MouseY, &MouseButtons);
        MouseButtons = DoAllMouseButtons();

        // a button that is still down from the screen before doesn't count
        if (MouseButtons & BUTTON_CROSS) {
            if (NeedDebounce == 1) {
                NeedDebounce = 0;
            }
        } else {
            if (NeedDebounce == 2) {
                NeedDebounce = 1;
            } else if (NeedDebounce == 0) {
                break;
            }
        }

        if (--countdown == 0) {
            countdown = 30;
            volver_a_dibujar = 0;

            if (CheckCardChanges(0, &PS2CardDirectory) == 2) {
                ReadCardDirectory(0, -1, &PS2CardDirectory);
                volver_a_dibujar = 1;
            }
            if (CheckCardChanges(1, &PS2CardDirectory2) == 2) {
                ReadCardDirectory(1, -1, &PS2CardDirectory2);
                volver_a_dibujar = 1;
            }

            if ((okay = AreWeOkayToSave()) == 2) {
                return;
            }
            if (volver_a_dibujar) {
                DoBackground(B_New2);
                BGComplete();
                WarningMessage(okay);
                FinishedDrawing();
            }
        }
    }
}

/*
================
EndSaveProcedure

Gives back the memory of the buffer that saving and loading share
================
*/
void EndSaveProcedure(void)
{
    if (AllocatedCardSaveFileBuffer) {
        FreeMemory(&AllocatedCardSaveFileBuffer);
    }
}

NewDisk_ItemListT SaveGamePermTable[] = {
    { "1", AbilityStats, sizeof(AbilityStats), 0, NULL },
    { "2", PhysicalStats, sizeof(PhysicalStats), 0, NULL },
    { "3", PersonalityStats, sizeof(PersonalityStats), 0, NULL },
    { "4", Curves, sizeof(Curves), 0, NULL },
    { "5", AbilityCurve, sizeof(AbilityCurve), 0, NULL },
    { "6", PlayerPermanent, sizeof(PlayerPermanent), 0, NULL },
    { "8", MessUpThisPlayerNameGERMAN, sizeof(MessUpThisPlayerNameGERMAN), 0, NULL },
    { "9", MessUpThisPlayerNameDUTCH, sizeof(MessUpThisPlayerNameDUTCH), 0, NULL },
    { "11", &Base, sizeof(Base), 0, NULL },
    { "12", &Day, sizeof(Day), 0, NULL },
    { "13", &Date, sizeof(Date), 0, NULL },
    { "14", &Month, sizeof(Month), 0, NULL },
    { "15", &Year, sizeof(Year), 0, NULL },
    { "16", &PlayMonth, sizeof(PlayMonth), 0, NULL },
    { "17", &DayNo, sizeof(DayNo), 0, NULL },
    { "18", &SeasonDay, sizeof(SeasonDay), 0, NULL },
    { "19", &FirstDay, sizeof(FirstDay), 0, NULL },
    { "20", &FinalDay, sizeof(FinalDay), 0, NULL },
    { "22", &SeasonNo, sizeof(SeasonNo), 0, NULL },
    { "23", &ACTIVE_PLAYERS, sizeof(ACTIVE_PLAYERS), 0, NULL },
    { "24", &ALL_PLAYERS_TOTAL, sizeof(ALL_PLAYERS_TOTAL), 0, NULL },
    { "25", FixtureInfo, sizeof(FixtureInfo), 0, NULL },
    { "26", TeamInfo, sizeof(TeamInfo), 0, NULL },
    { "27", PlayerInfo, sizeof(PlayerInfo), 0, NULL },
    { "28", InjuryInfo, sizeof(InjuryInfo), 0, NULL },
    { "29", &ViewSquad, sizeof(ViewSquad), 0, NULL },
    { "30", ShortList, sizeof(ShortList), 0, NULL },
    { "31", HumanTactics, sizeof(HumanTactics), 0, NULL },
    { "32", &HumanTacticNumber, sizeof(HumanTacticNumber), 0, NULL },
    { "33", &HumanTacticApproach, sizeof(HumanTacticApproach), 0, NULL },
    { "34", &Captain_PlayerNo, sizeof(Captain_PlayerNo), 0, NULL },
    { "35", &FreeKick_PlayerNo, sizeof(FreeKick_PlayerNo), 0, NULL },
    { "36", &Corner_PlayerNo, sizeof(Corner_PlayerNo), 0, NULL },
    { "37", &Penalty_PlayerNo, sizeof(Penalty_PlayerNo), 0, NULL },
    { "38", DivisionTable, sizeof(DivisionTable), 0, NULL },
    { "39", PlayerManagerName, sizeof(PlayerManagerName), 0, NULL },
    { "40", &SavedSearchCriteria, sizeof(SavedSearchCriteria), 0, NULL },
    { "41", GroupMembers, sizeof(GroupMembers), 0, NULL },
    { "42", PlayOffQualifiers, sizeof(PlayOffQualifiers), 0, NULL },
    { "43", GroupInfo, sizeof(GroupInfo), 0, NULL },
    { "44", WorldCupGroup, sizeof(WorldCupGroup), 0, NULL },
    { "45", Qualifiers, sizeof(Qualifiers), 0, NULL },
    { "46", FinalistsWinners, sizeof(FinalistsWinners), 0, NULL },
    { "47", FinalistsRunners, sizeof(FinalistsRunners), 0, NULL },
    { "48", QuarterFinalists, sizeof(QuarterFinalists), 0, NULL },
    { "49", SemiFinalists, sizeof(SemiFinalists), 0, NULL },
    { "50", Finalists, sizeof(Finalists), 0, NULL },
    { "51", &SetupNumber, sizeof(SetupNumber), 0, NULL },
    { "52", &LastHumanMatchSlotNo, sizeof(LastHumanMatchSlotNo), 0, NULL },
    { "53", &IveJustLoadedANewGame, sizeof(IveJustLoadedANewGame), 0, NULL },
    { "58", &MasterVolume, sizeof(MasterVolume), 0, NULL },
    { "59", &DrLowruitsMessageLevelHouse, sizeof(DrLowruitsMessageLevelHouse), 0, NULL },
    { "60", &HelpMeSomebodyHelpMe_IWonderWhereIAm, sizeof(HelpMeSomebodyHelpMe_IWonderWhereIAm), 0, NULL },
    { "61", &UseJumpAroundInMenus, sizeof(UseJumpAroundInMenus), 0, NULL },
    { "63", Cap, sizeof(Cap), 0, NULL },
    { "64", Cor, sizeof(Cor), 0, NULL },
    { "65", Frk, sizeof(Frk), 0, NULL },
    { "66", Pen, sizeof(Pen), 0, NULL },
    { "", NULL, 0, 0, NULL }
};

NewDisk_ItemListT SaveReplayTable[] = {
    { "", NULL, 0, 0, NULL }
};

/*
================
SaveReplayCallback

Does nothing
================
*/
static int SaveReplayCallback(NewDisk_CallbackInfoT *cbdata)
{
}

/*
================
GetSizeOnMemCard

Returns the file size in bytes rounded up to a whole kilobyte
================
*/
uint32 GetSizeOnMemCard(uint32 size)
{
    return (size + 1023) / 1024 * 1024;
}

/*
================
AndTheRest

Notes how much of the buffer is save data, and how many kilobytes the whole save needs on the card: the data, the icon and 5 more
================
*/
static void AndTheRest(uint32 size, short file_type)
{
    printf("Calculating save size for file type %d (%d bytes of save data)\n", file_type, size);

    CardSaveFileSize = (size + 1023) / 1024;
    CardSaveFileBuffer = AllocatedCardSaveFileBuffer;
    CardSaveTotalSize = CardSaveFileSize;
    CardSaveTotalSize += IconFileSizes[IconFileNumbers[file_type]];
    CardSaveTotalSize += 5;
    CardSaveSpaceRequired = CardSaveTotalSize;
    printf("space required: %d k/clusters\n", CardSaveTotalSize);
}

/*
================
SaveTheGame

Packs the whole state of the manager game into the buffer that goes to the card
================
*/
void SaveTheGame(void)
{
    uint32 size;

    NewDisk_Save(SaveGamePermTable, &AllocatedCardSaveFileBuffer, &size);
    AndTheRest(size, FILE_TYPE_GAME);
}

/*
================
SaveTheReplay

Works out the space for a replay only: nothing is packed into the buffer. Nothing in the game calls it.
================
*/
void SaveTheReplay(void)
{
    uint32 size;

    AndTheRest(size, FILE_TYPE_REPLAY);    // BUG: nothing has set the size
}

/*
================
LoadTheGame

Restores the manager game from the file that LoadDataFromCard() has read
================
*/
void LoadTheGame(void)
{
    NewDisk_Load(SaveGamePermTable, &AllocatedCardSaveFileBuffer);
}

/*
================
LoadTheReplay

Does nothing
================
*/
void LoadTheReplay(void)
{
}
