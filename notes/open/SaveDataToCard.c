// SaveDataToCard (disk.c, 2360 bytes): 22 of 591 instructions differ, none with 22 unused inline functions in front of it
//
// OPEN: the source is the original's as far as the code can show it; what differs is which address goes into a register early. The compiler takes
// that from a table sorted by the names of the symbols, and the number behind the name of a static variable of a function belongs to it:
// lightdir.112, bgcolor.111, lightcol.113, icon.109 and ambient.114 in the original, bgcolor.45 here. Each function that the compiler reads raises
// that number by 3, so 22 functions are missing in front, probably the inline ones of a header of Sony's; their names aren't known. The same
// function of World Challenge is open for the same reason. Tested with unused inline functions in front: with 21, 22, 23 and 24 it matches, with 0,
// 20 and 30 it differs in 22 instructions. The records have one empty block more than ours.
/*
================
SaveDataToCard

Writes the prepared save and its icon to the card. A filenum of -1 picks
the first unused number for this type. Returns zero on success or -1 on
a card error.
================
*/
int SaveDataToCard(short slot, int type, int filenum)
{
    char SaveDirectory[64];
    char SaveFile[64];
    static sceMcIconSys icon;
    unsigned char *CPtr;
    unsigned short *SPtr;
    char SaveTitle[34];
    unsigned short OffsLF;
    static byte *AllocatedIconMem;
    int FileSize;
    int ret;
    int fd;
    static sceVu0IVECTOR bgcolor[4] = {
        { 128, 0, 0, 0 },
        { 0, 128, 0, 0 },
        { 0, 0, 128, 0 },
        { 128, 128, 128, 0 }
    };
    static sceVu0FVECTOR lightdir[3] = {
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f }
    };
    static sceVu0FVECTOR lightcol[3] = {
        { 0.4f, 0.4f, 0.4f, 0.0f },
        { 0.4f, 0.4f, 0.4f, 0.0f },
        { 0.4f, 0.4f, 0.4f, 0.0f }
    };
    static sceVu0FVECTOR ambient = { 0.4f, 0.4f, 0.4f, 0.0f };

    if (filenum == -1) {
        filenum = GetNextFilenum(type);
    }

    // the title is for the console, the long description at the start of the file for the game
    switch (type) {
    case FILE_TYPE_GAME:
        sprintf(SaveTitle, "%s %d", GetTextAddr(88), filenum + 1);
        OffsLF = strlen(SaveTitle);
        strcat(SaveTitle, SaveTeam);

        sprintf((char *) CardSaveFileBuffer, "%s. %s: %d. %s: %d KB",
                PMW_GetManagerName(), GetTextAddr(1884), filenum + 1,
                GetTextAddr(442), CardSaveTotalSize);
        break;

    case FILE_TYPE_REPLAY:
        sprintf(SaveTitle, "%s %d", GetTextAddr(88), filenum + 1);
        OffsLF = strlen(SaveTitle);
        strcat(SaveTitle, GetTextAddr(126));

        sprintf((char *) CardSaveFileBuffer, "%s. %s: %d. %s: %s: %d KB",
                PMW_GetManagerName(), GetTextAddr(1884), filenum + 1, SaveTeam,
                GetTextAddr(126), GetTextAddr(442), CardSaveTotalSize);
        break;

    default:
        ExitPrintf("Dodgy file type %d in SaveDataToCard", type);
    }

    GetDirectoryName(SaveDirectory, filenum, type);
    printf("Making directory '%s'.\n", SaveDirectory);
    printf("Slot = %d.\n", slot);
    ret = sceMcMkdir(slot, 0, SaveDirectory);
    if (ret) {
        printf("sceMcMkdir failed: %d.\n", ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret == sceMcResNoEntry) {
        printf("Directory already existed.\n");
    } else if (ret) {
        printf("sceMcSync failed after sceMcMkdir: %d.\n", ret);
        return -1;
    }

    printf("Saving icon.sys now...\n");

    memset(&icon, 0, sizeof(icon));
    strcpy((char *) icon.Head, "PS2D");

    CPtr = (unsigned char *) SaveTitle;
    SPtr = (unsigned short *) icon.TitleName;
    while (*CPtr) {
        *SPtr++ = SwapBytes(ascii2sjis(*CPtr++));
        printf("%d '%c' -> %d\n", CPtr[-1], CPtr[-1], SPtr[-1]);
    }
    while (SPtr < (unsigned short *) icon.TitleName + 34) {
        *SPtr++ = 0;
    }

    // where the title's second line begins, with two bytes for each character
    icon.OffsLF = OffsLF * 2;
    icon.TransRate = 0x60;
    memcpy(&icon.BgColor, &bgcolor, sizeof(icon.BgColor));
    memcpy(&icon.LightDir, &lightdir, sizeof(icon.LightDir));
    memcpy(&icon.LightColor, &lightcol, sizeof(icon.LightColor));
    memcpy(&icon.Ambient, &ambient, sizeof(icon.Ambient));

    strcpy((char *) icon.FnameView, "icon1.ico");
    strcpy((char *) icon.FnameCopy, "icon1.ico");
    strcpy((char *) icon.FnameDel, "icon1.ico");

    GetIconSysFileName(SaveFile, filenum, type);
    ret = sceMcOpen(slot, 0, SaveFile, SCE_RDWR | SCE_CREAT);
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

    ret = sceMcWrite(fd, &icon, sizeof(icon));
    if (ret) {
        printf("sceMcWrite failed: %d.\n", ret);
        sceMcClose(fd);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < sizeof(icon)) {
        ExitPrintf("sceMcSync failed after sceMcWrite: %d < %d.\n", ret, sizeof(icon));
        sceMcClose(fd);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    ret = sceMcClose(fd);
    if (ret) {
        printf("sceMcClose failed: %d.\n", ret);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcClose: %d.\n", ret);
        return -1;
    }

    printf("Saving icon file now...\n");

    FileSize = ReadWholeFile(IconFileNamesOnDisk[IconFileNumbers[type]], &AllocatedIconMem, MEMORY_MANUAL_NO_MOVE);
    GetIconFileName(SaveFile, filenum, type);
    printf("SaveFile = '%s'\n", SaveFile);

    ret = sceMcOpen(slot, 0, SaveFile, SCE_RDWR | SCE_CREAT);
    if (ret) {
        printf("sceMcOpen failed: %d.\n", ret);
        FreeMemory(&AllocatedIconMem);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < 0) {
        printf("sceMcSync failed after sceMcOpen: %d.\n", ret);
        FreeMemory(&AllocatedIconMem);
        return -1;
    }
    fd = ret;

    ret = sceMcWrite(fd, AllocatedIconMem, FileSize);
    if (ret) {
        printf("sceMcWrite failed: %d.\n", ret);
        sceMcClose(fd);
        sceMcSync(0, NULL, &ret);
        FreeMemory(&AllocatedIconMem);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < FileSize) {
        printf("sceMcSync failed after sceMcWrite: %d < %d.\n", ret, FileSize);
        sceMcClose(fd);
        sceMcSync(0, NULL, &ret);
        FreeMemory(&AllocatedIconMem);
        return -1;
    }

    ret = sceMcClose(fd);
    if (ret) {
        printf("sceMcClose failed: %d.\n", ret);
        sceMcSync(0, NULL, &ret);
        FreeMemory(&AllocatedIconMem);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcClose: %d.\n", ret);
        FreeMemory(&AllocatedIconMem);
        return -1;
    }
    FreeMemory(&AllocatedIconMem);

    GetFileName(SaveFile, filenum, type);
    printf("Saving save data now...\n");
    ret = sceMcOpen(slot, 0, SaveFile, SCE_RDWR | SCE_CREAT);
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

    ret = sceMcWrite(fd, CardSaveFileBuffer, CardSaveFileSize * 1024);
    if (ret) {
        printf("sceMcWrite failed: %d.\n", ret);
        sceMcClose(fd);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < CardSaveFileSize * 1024) {
        printf("sceMcSync failed after sceMcWrite: %d < %d.\n", ret, CardSaveFileSize * 1024);
        sceMcClose(fd);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    ret = sceMcClose(fd);
    if (ret) {
        printf("sceMcClose failed: %d.\n", ret);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcClose: %d.\n", ret);
        return -1;
    }
    return 0;
}
